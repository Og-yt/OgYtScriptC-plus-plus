# OgYtScriptC++ GoFileAPI

### Build Command
```ps1
$env:CGO_ENABLED = "1"
```

```powershell
$env:GOOS = "windows"
$env:GOARCH = "arm64"
$env:CGO_ENABLED = "1"
$env:GO111MODULE = "off"
$env:CC = "C:\msys64\ucrt64\llvm-mingw-20261104-ucrt-aarch64\bin\aarch64-w64-mingw32-gcc.exe"

& $env:CC -dumpmachine
Set-Location "C:\MyProject\OgYtScriptC++\src\logic\modules\WindowsAPIs\FileController\API\Go"
go build -trimpath -buildmode=c-shared -o gofile.dll file.go file_chtimes.go file_create_temp.go file_open_file.go file_open_file_append.go file_open_in_root.go file_expand_env.go
```