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

## Go editor support

Install the recommended Go extension (`golang.go`) in VS Code. Go completion
suggestions are enabled for Go files, and the workspace uses the Go
installation at `C:\Program Files\Go`. If Go is installed elsewhere, update `go.goroot` in
`.vscode/settings.json`.

## OgYtScriptC++ manual

A searchable Japanese language guide is available as a local Flask app. See
[docs/README/README.md](./docs/README/README.md) for Conda setup and launch
instructions.