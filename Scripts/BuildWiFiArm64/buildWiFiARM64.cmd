@echo off
setlocal

set "PROJECT_ROOT=%~dp0..\.."
set "MODULE_ROOT=%PROJECT_ROOT%\src\logic\modules\WindowsAPIs\NetWorkController"
set "OUTPUT_PATH=%MODULE_ROOT%\WiFiController\Go\WiFiMonitor.dll"
set "CC=C:\msys64\ucrt64\llvm-mingw-20261104-ucrt-aarch64\bin\aarch64-w64-mingw32-gcc.exe"
set "GO111MODULE=on"
set "GOOS=windows"
set "GOARCH=arm64"
set "CGO_ENABLED=1"

if not exist "%CC%" (
    echo ARM64 C compiler not found: %CC% 1>&2
    exit /b 1
)

set "GO_EXE="
if exist "C:\Program Files\Go\bin\go.exe" (
    set "GO_EXE=C:\Program Files\Go\bin\go.exe"
) else if exist "C:\Go\bin\go.exe" (
    set "GO_EXE=C:\Go\bin\go.exe"
) else (
    pushd "%PROJECT_ROOT%" || exit /b 1
    for /f "delims=" %%G in ('where go.exe 2^>nul') do if not defined GO_EXE set "GO_EXE=%%G"
    popd
)

if not defined GO_EXE (
    echo Go compiler not found. Install Go or add go.exe to PATH. 1>&2
    exit /b 1
)

if not exist "%MODULE_ROOT%\vendor\modules.txt" (
    echo Vendored Go dependencies not found: %MODULE_ROOT%\vendor\modules.txt 1>&2
    exit /b 1
)

pushd "%MODULE_ROOT%" || exit /b 1
call "%GO_EXE%" build -a -trimpath -mod=vendor -buildmode=c-shared -o "%OUTPUT_PATH%" ".\WiFiController\Go"
set "BUILD_EXIT=%ERRORLEVEL%"
popd

exit /b %BUILD_EXIT%
