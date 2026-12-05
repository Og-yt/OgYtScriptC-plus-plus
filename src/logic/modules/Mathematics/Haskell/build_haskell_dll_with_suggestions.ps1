#!/usr/bin/env pwsh

<#
.SYNOPSIS
    Build script for Haskell arithmetic DLL with Suggestion Engine

.DESCRIPTION
    Compiles Haskell FFI module with SuggestionEngine into a DLL
    and creates test executables

.PARAMETER RunTests
    If specified, runs the compiled test executables after building

.PARAMETER RunSuggestionDemo
    If specified, runs the suggestion engine demo

.PARAMETER Clean
    If specified, removes all build artifacts and DLLs

.EXAMPLE
    .\build_haskell_dll.ps1
    .\build_haskell_dll.ps1 -RunTests
    .\build_haskell_dll.ps1 -RunSuggestionDemo
#>

param(
    [switch]$RunTests,
    [switch]$RunSuggestionDemo,
    [switch]$Clean
)

$ErrorActionPreference = "Stop"
$WarningPreference = "Continue"

$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$ProjectName = "haskell_arithmetic"
$DllOutputDir = Join-Path (Split-Path -Parent $ScriptDir) "..\..\..\..\dll"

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

function Write-Info {
    param([string]$Message)
    Write-Host "→ $Message" -ForegroundColor Yellow
}

# Test prerequisites
function Test-Prerequisites {
    Write-Title "Checking Prerequisites"
    
    try {
        $ghcVersion = & ghc --version 2>&1
        Write-Success "GHC found: $ghcVersion"
    } catch {
        Write-Error "GHC not found. Please install GHC."
        exit 1
    }
}

# Clean build artifacts
function Invoke-Clean {
    Write-Title "Cleaning Build Artifacts"
    
    $filesToRemove = @("*.hi", "*.o", "*.dyn_o", "*.dyn_hi", "*.exe", "*.dll", "dist-newstyle")
    
    foreach ($pattern in $filesToRemove) {
        $files = Get-ChildItem -Path $ScriptDir -Filter $pattern -Recurse -ErrorAction SilentlyContinue
        foreach ($file in $files) {
            Remove-Item $file -Force -ErrorAction SilentlyContinue
            Write-Info "Removed: $($file.Name)"
        }
    }
    
    Write-Success "Clean completed"
}

# Build with GHC
function Invoke-BuildWithGHC {
    Write-Title "Building Haskell DLL with GHC"
    
    Push-Location $ScriptDir
    
    try {
        Write-Info "Compiling modules..."
        & ghc --make -shared -fPIC -dynamic ArithmeticFFI.hs SuggestionEngine.hs main.hs -o haskell_arithmetic.dll -O2 2>&1
        
        if ($LASTEXITCODE -eq 0) {
            Write-Success "GHC compilation successful"
            
            if (Test-Path "haskell_arithmetic.dll") {
                if (-not (Test-Path $DllOutputDir)) {
                    New-Item -ItemType Directory -Path $DllOutputDir | Out-Null
                }
                Copy-Item "haskell_arithmetic.dll" -Destination $DllOutputDir -Force
                Write-Success "DLL copied to: $DllOutputDir"
            }
        } else {
            Write-Error "GHC compilation failed"
            exit 1
        }
    } finally {
        Pop-Location
    }
}

# Build C test
function Invoke-BuildCTest {
    Write-Title "Building C Test Executable"
    
    Push-Location $ScriptDir
    
    try {
        Write-Info "Compiling C test program..."
        & gcc -I. -o haskell_arithmetic_c_test.exe haskell_arithmetic_test.c 2>&1
        
        if ($LASTEXITCODE -eq 0) {
            Write-Success "C test executable created"
        } else {
            Write-Error "C test compilation failed"
        }
    } finally {
        Pop-Location
    }
}

# Build C++ test
function Invoke-BuildCppTest {
    Write-Title "Building C++ Test Executable"
    
    Push-Location $ScriptDir
    
    try {
        Write-Info "Compiling C++ test program..."
        & g++ -I. -o haskell_arithmetic_cpp_test.exe haskell_arithmetic_test.cpp 2>&1
        
        if ($LASTEXITCODE -eq 0) {
            Write-Success "C++ test executable created"
        } else {
            Write-Error "C++ test compilation failed"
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
        $env:PATH = "$DllOutputDir;$env:PATH"
        
        if (Test-Path "haskell_arithmetic_c_test.exe") {
            Write-Info "Running C test..."
            Write-Host "`n--- C Test Output ---`n" -ForegroundColor Cyan
            & ".\haskell_arithmetic_c_test.exe" 2>&1
            Write-Host "`n--- End C Test ---`n" -ForegroundColor Cyan
        }
        
        if (Test-Path "haskell_arithmetic_cpp_test.exe") {
            Write-Info "Running C++ test..."
            Write-Host "`n--- C++ Test Output ---`n" -ForegroundColor Cyan
            & ".\haskell_arithmetic_cpp_test.exe" 2>&1
            Write-Host "`n--- End C++ Test ---`n" -ForegroundColor Cyan
        }
    } finally {
        Pop-Location
    }
}

# Run suggestion demo
function Invoke-SuggestionDemo {
    Write-Title "Running Suggestion Engine Demo"
    
    Push-Location $ScriptDir
    
    try {
        Write-Info "Starting interactive demo..."
        Write-Host ""
        & runhaskell suggestion_test.hs demo 2>&1
    } catch {
        Write-Error "Could not run suggestion demo: $_"
        Write-Info "Make sure GHC is installed and runhaskell is available"
    } finally {
        Pop-Location
    }
}

# Main execution
Write-Host ""
Write-Host "Haskell Arithmetic with Suggestion Engine - Build Script" -ForegroundColor Magenta

try {
    if ($Clean) {
        Invoke-Clean
    } else {
        Test-Prerequisites
        Invoke-BuildWithGHC
        Invoke-BuildCTest
        Invoke-BuildCppTest
        
        if ($RunTests) {
            Invoke-Tests
        }
        
        if ($RunSuggestionDemo) {
            Invoke-SuggestionDemo
        }
        
        Write-Title "Build Summary"
        Write-Success "Build completed successfully!"
        Write-Info "Output directory: $DllOutputDir"
        Write-Info "To run tests: .\build_haskell_dll.ps1 -RunTests"
        Write-Info "To run suggestion demo: .\build_haskell_dll.ps1 -RunSuggestionDemo"
    }
} catch {
    Write-Error "Build failed: $_"
    exit 1
}

Write-Host ""
