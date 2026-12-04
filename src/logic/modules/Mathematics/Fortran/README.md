# OgYtScriptC++ Fortran Mathematics modules

The main application links `FORTRAN_ADD.f90`, `FORTRAN_SUCTRACT.f90` (subtraction),
and `FORTRAN_POWER.f90` as architecture-specific objects. The default ARM64 build uses MSYS2 clangarm64 Flang
(`C:\msys64\clangarm64\bin\flang.exe`); `ARCH=x86_64` uses `gfortran`.
The compiler must match the application's architecture. The separate
`fortran-add` target builds a DLL and is not required by the main application.

`F90MathPower` and `F90MathSin` accept integer or floating-point arguments;
the Fortran functions calculate using single-precision floats. `F90MathSin`
takes an angle in radians. For example:

```text
double root = F90MathPower(9, 0.5);
double sine = F90MathSin(0.5);
```

Run `mingw32-make fortran-math-handler-test` to test their argument handling.

`fortran_linear_equation_func` solves `a*x + d = c*x + b` using
`(b - d) / (a - c)`, following the existing linear-equation convention.
Its C interface in `Fortran.h` takes pointers to four `float` values and
returns a `float`. When `a == c`, it returns a quiet NaN for both no solution
and infinitely many solutions. Run `mingw32-make fortran-linear-equation-test`
to verify it.

`fortran_aimag_func` returns the imaginary part of a `complex(C_FLOAT_COMPLEX)`
argument. Its C interface accepts a pointer to `float _Complex` and returns
`float`; run `mingw32-make fortran-aimag-test` to test it.

`fortran_quadratic_equation_func` solves `a*x*x + b*x + c = 0` for real
roots. Its C interface is declared in `Fortran.h`: three input `float` pointers,
two distinct output `float` pointers, and an `int` status. Roots are ordered
from smallest to largest. `FORTRAN_QUADRATIC_TWO_ROOTS` and
`FORTRAN_QUADRATIC_DOUBLE_ROOT` indicate success (both outputs are equal for
a double root). Other statuses distinguish no real roots, `a == 0`, non-finite
input, and roots outside the `float` range; both outputs are NaN in these cases.
Coefficients and outputs must not alias. Computation uses double-precision
intermediates, then rounds the roots to `float`.
Run `mingw32-make fortran-quadratic-equation-test` to test it. This function
is not yet exposed as an OgYtScript language function.

`fortran_cubic_equation_func` applies Newton's method to
`a*x^3 + b*x^2 + c*x + d = 0`, starting at `initial_x`. Its C interface in
`Fortran.h` takes pointers to five `double` inputs and writes the current
`double` estimate and the number of completed iterations. The returned status
distinguishes convergence, a derivative smaller than `1e-12`, failure to
converge within 100 iterations, and non-finite inputs or intermediate values.
Convergence uses the original step-size threshold of `1e-9`; it does not
guarantee a small residual or find all roots. Inputs and outputs must not
alias. Run `mingw32-make fortran-cubic-equation-test` to test it.
This function is not yet exposed as an OgYtScript language function.

`fortran_integral_func` approximates the integral of `sin(x)` from `a` to `b`
using the composite trapezoidal rule with `n` positive subintervals. Its C
interface in `Fortran.h` takes pointers to two `double` bounds and an `int`
count, and returns a `double`. It returns NaN for nonpositive `n`, non-finite
bounds, or non-finite intermediate or final results. The function can be
built and tested using `mingw32-make fortran-integral-test`; it is not linked
into the main application or exposed as an OgYtScript language function.

`fortran_triple_integral_func` integrates `x*y*z` over the supplied bounds
using a three-dimensional composite trapezoidal rule with `n` subintervals
per axis. Reversed bounds reverse the sign for each reversed axis. It returns
NaN for nonpositive `n`, non-finite bounds, or non-finite intermediate or
final results. Its C interface is declared in `Fortran.h`; the function is
linked into the main application and exposed as `F90MathTripleIntegral`.
Run `mingw32-make fortran-triple-integral-test` to test it.

`fortran_differentiate_func` approximates the derivative of a C callback
`double f(double x, double x1, double x2)` at `x` using a central difference
with step `h`. The callback must be valid and `h` must be nonzero. Its C
interface takes the callback and all four `double` arguments by value.
In OgYtScript, import `math` and use
`F90MathDifferentiate(quadratic, x, h, x1, x2)` to differentiate
`x*x + x1*x + x2`. The arguments after `quadratic` can be numbers or numeric
variables. For example, `double slope = F90MathDifferentiate(quadratic, 1.25, 0.01, 0.5, 2);`
produces approximately `3.0`. The step must be nonzero and large enough to
change `x` in floating-point arithmetic; cancellation may reduce accuracy.

## Generate a C-callable Fortran function

From the repository root, run:

```powershell
python Scripts\generate_fortran_function.py `
  --name multiply `
  --arguments a,b `
  --expression "a * b" `
  --output src\logic\modules\Mathematics\Fortran\FORTRAN_MULTIPLY.f90
```

The generator creates `FORTRAN_MULTIPLY.f90` and the matching
`FORTRAN_MULTIPLY.h`. The exported C function is `fortran_multiply_func` and
takes pointers to `float`, matching the existing Fortran C interface. Output
files are not overwritten unless `--force` is specified. Compile the generated
source with the same architecture-matched compiler used for the application.
For a function with no arguments, pass `--arguments=`.