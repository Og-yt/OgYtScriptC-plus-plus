#!/usr/bin/env python3
"""Generate a C-interoperable Fortran math function and its C header."""

import argparse
import re
import sys
from pathlib import Path


IDENTIFIER = re.compile(r"^[A-Za-z][A-Za-z0-9_]*$")
MAX_FORTRAN_IDENTIFIER_LENGTH = 63


def parse_arguments(value):
    if not value.strip():
        return []

    arguments = [argument.strip() for argument in value.split(",")]
    if any(not IDENTIFIER.fullmatch(argument) for argument in arguments):
        raise ValueError("arguments must be comma-separated Fortran identifiers")
    if any(len(argument) > MAX_FORTRAN_IDENTIFIER_LENGTH for argument in arguments):
        raise ValueError("Fortran identifiers must be at most 63 characters long")

    lowered = [argument.lower() for argument in arguments]
    if len(set(lowered)) != len(lowered):
        raise ValueError("argument names must be unique")
    return arguments


def build_function_header(function_name, arguments):
    suffix = f') BIND(C, NAME="{function_name}") RESULT(answer)'
    argument_list = ", ".join(arguments)
    single_line = f"    FUNCTION {function_name}({argument_list}{suffix}"
    if len(single_line) <= 120:
        return single_line

    lines = [f"    FUNCTION {function_name}( &"]
    chunks = []
    current = []
    current_length = 8
    for argument in arguments:
        added_length = len(argument) + (2 if current else 0)
        if current and current_length + added_length > 100:
            chunks.append(current)
            current = []
            current_length = 8
            added_length = len(argument)
        current.append(argument)
        current_length += added_length
    if current:
        chunks.append(current)

    for index, chunk in enumerate(chunks):
        line = "        " + ", ".join(chunk)
        lines.append(line + (", &" if index < len(chunks) - 1 else ") &"))
    lines.append(f'        BIND(C, NAME="{function_name}") RESULT(answer)')
    return "\n".join(lines)


def build_fortran_source(name, arguments, expression):
    function_name = f"fortran_{name.lower()}_func"
    module_name = f"fortran_{name.lower()}_module"
    function_line = build_function_header(function_name, arguments)

    declarations = [
        f"        REAL(C_FLOAT), INTENT(IN) :: {argument}" for argument in arguments
    ]
    declarations.append("        REAL(C_FLOAT) :: answer")
    body = "\n".join(declarations)

    return (
        f"MODULE {module_name}\n"
        "    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT\n"
        "    IMPLICIT NONE\n\n"
        "CONTAINS\n"
        f"{function_line}\n"
        f"{body}\n\n"
        f"        answer = {expression}\n"
        f"    END FUNCTION {function_name}\n"
        f"END MODULE {module_name}\n"
    )


def build_c_header(name, arguments):
    function_name = f"fortran_{name.lower()}_func"
    guard = f"FORTRAN_{name.upper()}_H"
    parameters = ", ".join(f"float *{argument}" for argument in arguments) or "void"
    return (
        f"#ifndef {guard}\n"
        f"#define {guard}\n\n"
        "#ifdef __cplusplus\n"
        'extern "C" {\n'
        "#endif\n\n"
        f"float {function_name}({parameters});\n\n"
        "#ifdef __cplusplus\n"
        "}\n"
        "#endif\n\n"
        f"#endif /* {guard} */\n"
    )


def main():
    parser = argparse.ArgumentParser(
        description="Generate a C-callable Fortran function and its C header."
    )
    parser.add_argument(
        "--name",
        required=True,
        help="short function name, e.g. multiply (exports fortran_multiply_func)",
    )
    parser.add_argument(
        "--arguments",
        default="a,b",
        help="comma-separated argument names (default: a,b; use --arguments= for none)",
    )
    parser.add_argument(
        "--expression",
        required=True,
        help='Fortran expression for the result, e.g. "a * b"',
    )
    parser.add_argument(
        "--output",
        type=Path,
        help="Fortran output path (default: FORTRAN_<NAME>.f90 in the current directory)",
    )
    parser.add_argument(
        "--force",
        action="store_true",
        help="overwrite existing Fortran or header files",
    )
    options = parser.parse_args()

    name = options.name
    if (
        not IDENTIFIER.fullmatch(name)
        or len(name) + len("fortran__module") > MAX_FORTRAN_IDENTIFIER_LENGTH
    ):
        parser.error("--name must produce Fortran identifiers no longer than 63 characters")
    if name.lower() in {"answer", "c_float"}:
        parser.error("--name cannot be 'answer' or 'c_float'")

    try:
        arguments = parse_arguments(options.arguments)
    except ValueError as error:
        parser.error(str(error))

    reserved_arguments = {"answer", "c_float", f"fortran_{name.lower()}_func"}
    if any(argument.lower() in reserved_arguments for argument in arguments):
        parser.error("arguments cannot shadow the generated function or result variables")

    expression = options.expression.strip()
    if not expression or any(character in expression for character in "\r\n;!"):
        parser.error("--expression must be a single Fortran expression")

    output = options.output or Path(f"FORTRAN_{name.upper()}.f90")
    header = output.with_suffix(".h")
    existing = [path for path in (output, header) if path.exists()]
    if existing and not options.force:
        parser.error(
            "output already exists: "
            + ", ".join(str(path) for path in existing)
            + " (use --force to overwrite)"
        )

    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(build_fortran_source(name, arguments, expression), encoding="utf-8")
    header.write_text(build_c_header(name, arguments), encoding="utf-8")
    print(f"Generated {output}")
    print(f"Generated {header}")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except OSError as error:
        print(f"error: {error}", file=sys.stderr)
        raise SystemExit(1)
