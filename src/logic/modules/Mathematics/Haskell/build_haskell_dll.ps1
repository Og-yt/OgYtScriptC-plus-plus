#!/usr/bin/env pwsh

<#
.SYNOPSIS
    Build script for Haskell arithmetic DLL with C/C++ interoperability

.DESCRIPTION
    Compiles Haskell FFI module into a DLL and creates test executables
    for both C and C++ that call the Haskell functions

.PARAMETER RunTests
    If specified, runs the compiled test executables after building

.PARAMETER Clean
    If specified, removes all build artifacts and DLLs

.EXAMPLE
    .\build_haskell_dll.ps1
    .\build_haskell_dll.ps1 -RunTests
    .\build_haskell_dll.ps1 -Clean
#>

param(
    [switch]$RunTests,
    [switch]$Clean
)

# Error handling
$ErrorActionPreference = "Stop"
$WarningPreference = "Continue"

# Script configuration
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$ProjectName = "haskell_arithmetic"
$DllOutputDir = Join-Path (Split-Path -Parent $ScriptDir) "..\..\..\..\dll"
$TestDir = $ScriptDir

# Color output helpers
function Write-Title {
    param([string]$Message)
    Write-Host "`n$('=' * 60)" -ForegroundColor Cyan
    Write-Host $Message -ForegroundColor Cyan
    Write-Host "$('=' * 60)`n" -ForegroundColor Cyan
}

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
    Write-Host "→ $Message" -ForegroundColor Yellow
}

# Verify prerequisites
function Test-Prerequisites {
    Write-Title "Checking Prerequisites"
    
    # Check for GHC (Glasgow Haskell Compiler)
    try {
        $ghcVersion = & ghc --version 2>&1
        Write-Success "GHC found: $ghcVersion"
    } catch {
        Write-Error-Custom "GHC not found. Please install GHC from https://www.haskell.org/ghcup/"
        exit 1
    }
    
    # Check for Cabal
    try {
        $cabalVersion = & cabal --version 2>&1
        Write-Success "Cabal found: $cabalVersion"
    } catch {
        Write-Error-Custom "Cabal not found. Please install Cabal (usually comes with GHC)"
        exit 1
    }
    
    # Check for C compiler (GCC)
    try {
        $gccVersion = & gcc --version 2>&1
        $gccVersion = $gccVersion.Split("`n")[0]
        Write-Success "GCC found: $gccVersion"
    } catch {
        Write-Error-Custom "GCC not found. Please install MinGW-w64 from https://www.mingw-w64.org/"
        exit 1
    }
    
    # Check for C++ compiler (G++)
    try {
        $gppVersion = & g++ --version 2>&1
        $gppVersion = $gppVersion.Split("`n")[0]
        Write-Success "G++ found: $gppVersion"
    } catch {
        Write-Error-Custom "G++ not found. Please install MinGW-w64 from https://www.mingw-w64.org/"
        exit 1
    }
}

# Clean build artifacts
function Invoke-Clean {
    Write-Title "Cleaning Build Artifacts"
    
    $filesToRemove = @(
        "dist-newstyle",
        "*.hi",
        "*.o",
        "*.dyn_o",
        "*.dyn_hi",
        "*.p_hi",
        "*.p_o",
        "*.dll",
        "*.exe",
        "*.a",
        "*.lib",
        "*.exp"
    )
    
    foreach ($pattern in $filesToRemove) {
        $files = Get-ChildItem -Path $ScriptDir -Filter $pattern -Recurse -ErrorAction SilentlyContinue
        foreach ($file in $files) {
            Remove-Item $file -Force -ErrorAction SilentlyContinue
            Write-Info "Removed: $($file.Name)"
        }
    }
    
    # Remove from DLL directory
    $dllFile = Join-Path $DllOutputDir "$ProjectName.dll"
    if (Test-Path $dllFile) {
        Remove-Item $dllFile -Force
        Write-Info "Removed: $(Split-Path -Leaf $dllFile)"
    }
    
    Write-Success "Clean completed"
}

# Build Haskell DLL
function Invoke-BuildHaskell {
    Write-Title "Building Haskell DLL"
    
    Push-Location $ScriptDir
    
    try {
        # Initialize cabal project
        Write-Info "Initializing Cabal project..."
        & cabal update 2>&1 | Select-Object -Last 1
        
        # Build with Cabal
        Write-Info "Building with Cabal (this may take a while)..."
        & cabal build --ghc-options="-shared -fPIC -dynamic -O2" lib:$ProjectName 2>&1 | Tee-Object -Variable buildOutput | Write-Host
        
        if ($LASTEXITCODE -ne 0) {
            Write-Error-Custom "Cabal build failed"
            exit 1
        }
        
        # Find the generated DLL
        $buildDir = Join-Path $ScriptDir "dist-newstyle"
        $dllFiles = Get-ChildItem -Path $buildDir -Filter "*.dll" -Recurse
        
        if ($dllFiles.Count -eq 0) {
            # Try alternative: use GHC directly
            Write-Info "DLL not found in dist-newstyle, building with GHC directly..."
            Invoke-BuildWithGHC
        } else {
            foreach ($dll in $dllFiles) {
                Write-Success "DLL created: $($dll.FullName)"
                
                # Copy to output directory
                if (-not (Test-Path $DllOutputDir)) {
                    New-Item -ItemType Directory -Path $DllOutputDir | Out-Null
                }
                Copy-Item $dll.FullName -Destination (Join-Path $DllOutputDir $dll.Name) -Force
                Write-Success "Copied to: $DllOutputDir"
            }
        }
    } finally {
        Pop-Location
    }
}

# Alternative: Build with GHC directly
function Invoke-BuildWithGHC {
    Write-Title "Building with GHC (Direct compilation)"
    
    Push-Location $ScriptDir
    
    try {
        # Compile Haskell to object file
        Write-Info "Compiling Haskell module..."
        & ghc --make -shared -fPIC -dynamic ArithmeticFFI.hs -o haskell_arithmetic.dll -O2 2>&1
        
        if ($LASTEXITCODE -eq 0) {
            Write-Success "GHC compilation successful"
            
            if (Test-Path "haskell_arithmetic.dll") {
                # Copy to output directory
                if (-not (Test-Path $DllOutputDir)) {
                    New-Item -ItemType Directory -Path $DllOutputDir | Out-Null
                }
                Copy-Item "haskell_arithmetic.dll" -Destination $DllOutputDir -Force
                Write-Success "DLL copied to: $DllOutputDir"
            }
        } else {
            Write-Error-Custom "GHC compilation failed"
            exit 1
        }
    } finally {
        Pop-Location
    }
}

# Build C test executable
function Invoke-BuildCTest {
    Write-Title "Building C Test Executable"
    
    Push-Location $ScriptDir
    
    try {
        $cTestFile = "haskell_arithmetic_test.c"
        $cTestExe = "haskell_arithmetic_c_test.exe"
        $dllPath = Join-Path $DllOutputDir "haskell_arithmetic.dll"
        
        Write-Info "Compiling C test program..."
        
        # Build with static linking and DLL reference
        & gcc -I. -o $cTestExe $cTestFile `
            -L$DllOutputDir -lhaskell_arithmetic `
            -Wl,--out-implib,libhaskell_arithmetic.a 2>&1
        
        if ($LASTEXITCODE -eq 0) {
            Write-Success "C test executable created: $cTestExe"
        } else {
            Write-Error-Custom "C test compilation failed"
            # Try alternative compilation
            Write-Info "Attempting alternative compilation method..."
            & gcc -I. -o $cTestExe $cTestFile 2>&1
            if ($LASTEXITCODE -eq 0) {
                Write-Success "C test executable created (alternative): $cTestExe"
            }
        }
    } finally {
        Pop-Location
    }
}

# Build C++ test executable
function Invoke-BuildCppTest {
    Write-Title "Building C++ Test Executable"
    
    Push-Location $ScriptDir
    
    try {
        $cppTestFile = "haskell_arithmetic_test.cpp"
        $cppTestExe = "haskell_arithmetic_cpp_test.exe"
        $dllPath = Join-Path $DllOutputDir "haskell_arithmetic.dll"
        
        Write-Info "Compiling C++ test program..."
        
        & g++ -I. -o $cppTestExe $cppTestFile `
            -L$DllOutputDir -lhaskell_arithmetic 2>&1
        
        if ($LASTEXITCODE -eq 0) {
            Write-Success "C++ test executable created: $cppTestExe"
        } else {
            Write-Error-Custom "C++ test compilation failed"
            # Try alternative
            Write-Info "Attempting alternative compilation method..."
            & g++ -I. -o $cppTestExe $cppTestFile 2>&1
            if ($LASTEXITCODE -eq 0) {
                Write-Success "C++ test executable created (alternative): $cppTestExe"
            }
        }
    } finally {
        Pop-Location
    }
}

# Run tests
function Invoke-Tests {
    Write-Title "Running Tests"
    
    Push-Location $ScriptDir
    
    try {
        $cTestExe = "haskell_arithmetic_c_test.exe"
        $cppTestExe = "haskell_arithmetic_cpp_test.exe"
        
        # Set DLL path
        $env:PATH = "$DllOutputDir;$env:PATH"
        
        # Run C test
        if (Test-Path $cTestExe) {
            Write-Info "Running C test..."
            Write-Host "`n--- C Test Output ---`n" -ForegroundColor Cyan
            & ".\$cTestExe" 2>&1
            Write-Host "`n--- End C Test ---`n" -ForegroundColor Cyan
        } else {
            Write-Error-Custom "C test executable not found: $cTestExe"
        }
        
        # Run C++ test
        if (Test-Path $cppTestExe) {
            Write-Info "Running C++ test..."
            Write-Host "`n--- C++ Test Output ---`n" -ForegroundColor Cyan
            & ".\$cppTestExe" 2>&1
            Write-Host "`n--- End C++ Test ---`n" -ForegroundColor Cyan
        } else {
            Write-Error-Custom "C++ test executable not found: $cppTestExe"
        }
    } finally {
        Pop-Location
    }
}

# Main execution
Write-Host ""
Write-Host "Haskell Arithmetic FFI - Build Script" -ForegroundColor Magenta
Write-Host "=======================================" -ForegroundColor Magenta

try {
    if ($Clean) {
        Invoke-Clean
    } else {
        Test-Prerequisites
        Invoke-BuildHaskell
        Invoke-BuildCTest
        Invoke-BuildCppTest
        
        if ($RunTests) {
            Invoke-Tests
        }
        
        Write-Title "Build Summary"
        Write-Success "Build completed successfully!"
        Write-Info "Output directory: $DllOutputDir"
        Write-Info "To run tests: .\build_haskell_dll.ps1 -RunTests"
    }
} catch {
    Write-Error-Custom "Build failed: $_"
    exit 1
}

Write-Host ""
