# OgYtScriptC++

My Programming language

## Windows build

The default build targets ARM64 using MSYS2 CLANGARM64 and GTKmm:

```sh
mingw32-make
```

To select the target explicitly:

```sh
mingw32-make ARCH=arm64
```

The ARM64 build uses the ARM64 `ipv4.lib` and architecture-specific assembly
sources. Architecture-specific object files prevent stale objects from another
target being reused.

## Numerical differentiation

After importing `math`, `MathDifferentiate(a, b, c)` approximates the derivative
of `f(x) = x*x + b*x + c` at `x = a` using a central difference with
`h = 0.01`. Arguments may be numbers or numeric variables. As with numerical
differentiation generally, floating-point cancellation can reduce accuracy.

```text
double slope = MathDifferentiate(1.25, 0.5, 2);
```

The resulting slope is approximately `3.0`.

`MathDoubleDifferentiate(cubic, x, h)` approximates the second derivative of
`f(x) = x*x*x` at `x` using a central difference with nonzero step `h`.
For example, `double curvature = MathDoubleDifferentiate(cubic, 1.5, 0.01);`
produces approximately `9.0`. Floating-point cancellation can reduce accuracy.

## Go editor support

Install the recommended Go extension (`golang.go`) in VS Code. Go completion
suggestions are enabled for Go files, and the workspace uses the Go
installation at `C:\Program Files\Go`. If Go is installed elsewhere, update `go.goroot` in
`.vscode/settings.json`.

## Rust editor support

## Fortran editor support

## NASM editor support

## OgYtScriptC++ manual

A searchable Japanese language guide is available as a local Flask app. See
[docs/README/README.md](./docs/README/README.md) for Conda setup and launch
instructions.