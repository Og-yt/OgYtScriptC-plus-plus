# Build Fortran DLL - PowerShell Script
# Usage: .\build_fortran_dll.ps1

param(
    [string]$Compiler = "auto",    # "gfortran", "ifort", or "auto"
    [string]$Architecture = "x64",  # "x86" or "x64"
    [switch]$Rebuild = $false,
    [switch]$RunTests = $false
)

# Color output functions
function Write-Success {
    param([string]$Message)
    Write-Host "✓ $Message" -ForegroundColor Green
}

function Write-Error-Custom {
    param([string]$Message)
    Write-Host "✗ $Message" -ForegroundColor Red
}

function Write-Info {
    param([string]$Message)
    Write-Host "• $Message" -ForegroundColor Cyan
}

# Script root directory
$ScriptRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$ProjectRoot = (Resolve-Path (Join-Path $ScriptRoot "..\..\..\..\..")).Path
$FortranSrc = Join-Path $ScriptRoot "FORTRAN_ADD.f90"
$DllDir = Join-Path $ProjectRoot "dll"
$OutputDll = Join-Path $DllDir "fortran_add.dll"

Write-Info "Fortran DLL Build Script"
Write-Info "Script Root: $ScriptRoot"
Write-Info "Fortran Source: $FortranSrc"
Write-Info "Output DLL: $OutputDll"

# Check if source file exists
if (-not (Test-Path $FortranSrc)) {
    Write-Error-Custom "Fortran source file not found: $FortranSrc"
    exit 1
}

# Create dll directory if it doesn't exist
if (-not (Test-Path $DllDir)) {
    Write-Info "Creating dll directory..."
    New-Item -ItemType Directory -Path $DllDir | Out-Null
}

# Clean if rebuild is requested
if ($Rebuild -and (Test-Path $OutputDll)) {
    Write-Info "Cleaning previous build..."
    Remove-Item $OutputDll -Force
}

# Determine which compiler to use
$UseCompiler = $null

if ($Compiler -eq "auto") {
    # Try to find available compiler
    Write-Info "Detecting available Fortran compilers..."
    
    $gfortranPath = (Get-Command gfortran -ErrorAction SilentlyContinue).Source
    $ifortPath = (Get-Command ifort -ErrorAction SilentlyContinue).Source
    
    if ($ifortPath) {
        $UseCompiler = "ifort"
        Write-Success "Found Intel Fortran Compiler: $ifortPath"
    } elseif ($gfortranPath) {
        $UseCompiler = "gfortran"
        Write-Success "Found GNU Fortran Compiler: $gfortranPath"
    } else {
        Write-Error-Custom "No Fortran compiler found!"
        Write-Info "Please install one of:"
        Write-Info "  - MinGW-w64 (includes gfortran): https://www.mingw-w64.org/"
        Write-Info "  - Intel OneAPI (includes ifort): https://www.intel.com/developer/tools/oneapi"
        exit 1
    }
} else {
    $UseCompiler = $Compiler
}

# Build with selected compiler
Write-Info "Building with $UseCompiler..."

if ($UseCompiler -eq "gfortran") {
    $ArchFlag = if ($Architecture -eq "x86") { "-m32" } else { "-m64" }
    $Command = "gfortran -shared -fPIC $ArchFlag -o `"$OutputDll`" `"$FortranSrc`""
} elseif ($UseCompiler -eq "ifort") {
    $ArchFlag = if ($Architecture -eq "x86") { "/arch:SSE2" } else { "/arch:AVX2" }
    $Command = "ifort /dll $ArchFlag /o `"$OutputDll`" `"$FortranSrc`""
} else {
    Write-Error-Custom "Unknown compiler: $UseCompiler"
    exit 1
}

Write-Info "Executing: $Command"
Invoke-Expression $Command

# Check build result
if ($LASTEXITCODE -eq 0 -and (Test-Path $OutputDll)) {
    Write-Success "DLL successfully created!"
    $FileSize = (Get-Item $OutputDll).Length
    Write-Info "DLL size: $('{0:F2}' -f ($FileSize / 1024)) KB"
    
    # Run tests if requested
    if ($RunTests) {
        Write-Info "Running tests..."
        $TestExe = Join-Path $ProjectRoot "fortran_add_test.exe"
        
        if (Test-Path $TestExe) {
            & $TestExe
            if ($LASTEXITCODE -eq 0) {
                Write-Success "All tests passed!"
            } else {
                Write-Error-Custom "Some tests failed"
                exit 1
            }
        } else {
            Write-Info "Test executable not found. Build test first:"
            Write-Info "  make fortran-test"
        }
    }
    
    exit 0
} else {
    Write-Error-Custom "Build failed!"
    exit 1
}
