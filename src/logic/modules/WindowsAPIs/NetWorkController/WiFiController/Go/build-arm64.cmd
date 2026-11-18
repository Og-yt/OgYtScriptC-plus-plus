@echo off
setlocal

set "MODULE_ROOT=%~dp0..\.."
set "CC=C:\msys64\ucrt64\llvm-mingw-20261104-ucrt-aarch64\bin\aarch64-w64-mingw32-gcc.exe"
set "GO111MODULE=on"
set "GOOS=windows"
set "GOARCH=arm64"
set "CGO_ENABLED=1"

if not exist "%CC%" (
    echo ARM64 C compiler not found: %CC% 1>&2
    exit /b 1
)

if "%~1"=="" (
    set "OUTPUT_PATH=%~dp0WiFiMonitor.dll"
) else (
    set "OUTPUT_PATH=%~f1"
)

pushd "%MODULE_ROOT%" || exit /b 1
go build -mod=vendor -buildmode=c-shared -o "%OUTPUT_PATH%" .\WiFiController\Go
set "BUILD_EXIT=%ERRORLEVEL%"
popd
exit /b %BUILD_EXIT%
