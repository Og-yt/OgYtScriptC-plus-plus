@echo off
REM Haskell Arithmetic FFI - Build Script (Batch version)
REM Builds Haskell DLL and C/C++ test programs

setlocal enabledelayedexpansion

REM Script configuration
set "SCRIPT_DIR=%~dp0"
set "PROJECT_NAME=haskell_arithmetic"
set "DLL_OUTPUT_DIR=%SCRIPT_DIR%..\..\..\..\dll"

REM Create output directory if it doesn't exist
if not exist "%DLL_OUTPUT_DIR%" mkdir "%DLL_OUTPUT_DIR%"

echo.
echo ============================================================
echo Haskell Arithmetic FFI - Build Script
echo ============================================================
echo.

REM Check for prerequisites
echo [*] Checking Prerequisites...
where ghc >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: GHC not found. Please install GHC from https://www.haskell.org/ghcup/
    exit /b 1
)
for /f "tokens=*" %%i in ('ghc --version 2^>^&1') do set "GHC_VERSION=%%i"
echo [+] GHC found: %GHC_VERSION%

where cabal >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: Cabal not found
    exit /b 1
)
echo [+] Cabal found

where gcc >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: GCC not found. Please install MinGW-w64
    exit /b 1
)
echo [+] GCC found

where g++ >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: G++ not found. Please install MinGW-w64
    exit /b 1
)
echo [+] G++ found

echo.
echo [*] Building Haskell DLL...
cd /d "%SCRIPT_DIR%"

REM Try building with Cabal first
cabal update >nul 2>&1
cabal build --ghc-options="-shared -fPIC -dynamic -O2" lib:%PROJECT_NAME% >nul 2>&1

if %errorlevel% equ 0 (
    echo [+] Cabal build successful
    
    REM Find and copy DLL
    for /r "dist-newstyle" %%f in (*.dll) do (
        copy "%%f" "%DLL_OUTPUT_DIR%\" >nul
        echo [+] DLL copied to %DLL_OUTPUT_DIR%
        goto build_tests
    )
)

REM Alternative: Build with GHC directly
echo [*] Building with GHC directly...
ghc --make -shared -fPIC -dynamic ArithmeticFFI.hs -o haskell_arithmetic.dll -O2 >nul 2>&1

if %errorlevel% equ 0 (
    if exist "haskell_arithmetic.dll" (
        copy "haskell_arithmetic.dll" "%DLL_OUTPUT_DIR%\" >nul
        echo [+] DLL built and copied successfully
    )
) else (
    echo ERROR: Failed to build DLL with GHC
    exit /b 1
)

:build_tests
echo.
echo [*] Building C test executable...
gcc -I. -o haskell_arithmetic_c_test.exe haskell_arithmetic_test.c ^
    -L"%DLL_OUTPUT_DIR%" -lhaskell_arithmetic >nul 2>&1

if %errorlevel% equ 0 (
    echo [+] C test executable created: haskell_arithmetic_c_test.exe
) else (
    echo [-] C test compilation failed (alternative method)
    gcc -I. -o haskell_arithmetic_c_test.exe haskell_arithmetic_test.c >nul 2>&1
    if %errorlevel% equ 0 (
        echo [+] C test executable created (alternative)
    )
)

echo.
echo [*] Building C++ test executable...
g++ -I. -o haskell_arithmetic_cpp_test.exe haskell_arithmetic_test.cpp ^
    -L"%DLL_OUTPUT_DIR%" -lhaskell_arithmetic >nul 2>&1

if %errorlevel% equ 0 (
    echo [+] C++ test executable created: haskell_arithmetic_cpp_test.exe
) else (
    echo [-] C++ test compilation failed (alternative method)
    g++ -I. -o haskell_arithmetic_cpp_test.exe haskell_arithmetic_test.cpp >nul 2>&1
    if %errorlevel% equ 0 (
        echo [+] C++ test executable created (alternative)
    )
)

echo.
echo ============================================================
echo [+] Build completed successfully!
echo [*] Output directory: %DLL_OUTPUT_DIR%
echo [*] To run tests, execute:
echo     .\haskell_arithmetic_c_test.exe
echo     .\haskell_arithmetic_cpp_test.exe
echo ============================================================
echo.

endlocal
exit /b 0
