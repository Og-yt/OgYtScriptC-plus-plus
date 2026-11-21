@echo off
setlocal

set "MODULE_ROOT=%~dp0..\.."
set "VENDOR_HOME=%LOCALAPPDATA%\OgYtScriptC++\NetWorkController\vendor"
set "ARM64_PATCH=%MODULE_ROOT%\tools\vendor-patches\gopacket\pcap\defs_windows_arm64.go"
set "CC=C:\msys64\ucrt64\llvm-mingw-20261104-ucrt-aarch64\bin\aarch64-w64-mingw32-gcc.exe"
set "GO111MODULE=on"
set "GOOS=windows"
set "GOARCH=arm64"
set "CGO_ENABLED=1"

where go.exe >nul 2>nul
if errorlevel 1 (
    if exist "C:\Go\bin\go.exe" (
        set "PATH=C:\Go\bin;%PATH%"
    ) else if exist "C:\Program Files\Go\bin\go.exe" (
        set "PATH=C:\Program Files\Go\bin;%PATH%"
    )
)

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
if not exist "%VENDOR_HOME%\modules.txt" (
    if exist "%VENDOR_HOME%" (
        echo Incomplete AppData vendor directory: %VENDOR_HOME% 1>&2
        set "BUILD_EXIT=1"
        goto finish
    )
    if not exist "%LOCALAPPDATA%\OgYtScriptC++\NetWorkController" mkdir "%LOCALAPPDATA%\OgYtScriptC++\NetWorkController"
    go mod vendor -o "%VENDOR_HOME%"
    if errorlevel 1 goto finish
)

if not exist "%VENDOR_HOME%\github.com\google\gopacket\pcap\defs_windows_arm64.go" (
    copy /Y "%ARM64_PATCH%" "%VENDOR_HOME%\github.com\google\gopacket\pcap\defs_windows_arm64.go" >nul
    if errorlevel 1 goto finish
)

if not exist "%MODULE_ROOT%\vendor\modules.txt" (
    if exist "%MODULE_ROOT%\vendor" (
        echo Cannot create AppData vendor junction: %MODULE_ROOT%\vendor already exists 1>&2
        set "BUILD_EXIT=1"
        goto finish
    )
    mklink /J "%MODULE_ROOT%\vendor" "%VENDOR_HOME%" >nul
    if errorlevel 1 goto finish
)

go build -a -trimpath -mod=vendor -buildmode=c-shared -o "%OUTPUT_PATH%" .\WiFiController\Go
set "BUILD_EXIT=%ERRORLEVEL%"

:finish
if not defined BUILD_EXIT set "BUILD_EXIT=%ERRORLEVEL%"
popd
exit /b %BUILD_EXIT%
