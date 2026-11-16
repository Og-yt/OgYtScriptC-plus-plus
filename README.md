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