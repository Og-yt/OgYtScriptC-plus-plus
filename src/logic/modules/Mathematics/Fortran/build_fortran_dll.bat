@echo off
REM Build Fortran DLL script
REM Intel Fortran Compiler (ifort) or gfortran is required

cd /d "%~dp0..\..\..\..\.." || exit /b 1

echo Building Fortran DLL for addition function...

REM Using gfortran (MinGW)
REM Uncomment below lines if using gfortran
REM gfortran -shared -fPIC -o dll\fortran_add.dll src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90

REM Using Intel Fortran Compiler (ifort) - more reliable for Windows
REM First check if ifort is available
where ifort >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ifort not found in PATH. Trying gfortran...
    goto :USE_GFORTRAN
)

REM Use ifort if available
ifort /dll /o "dll\fortran_add.dll" src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
if %ERRORLEVEL% EQU 0 (
    echo Successfully built fortran_add.dll with ifort
    echo DLL created at: dll\fortran_add.dll
    exit /b 0
)

:USE_GFORTRAN
REM Try gfortran as fallback
gfortran -shared -fPIC -o dll\fortran_add.dll src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
if %ERRORLEVEL% EQU 0 (
    echo Successfully built fortran_add.dll with gfortran
    echo DLL created at: dll\fortran_add.dll
    exit /b 0
) else (
    echo Error: Neither ifort nor gfortran compiled successfully
    exit /b 1
)
