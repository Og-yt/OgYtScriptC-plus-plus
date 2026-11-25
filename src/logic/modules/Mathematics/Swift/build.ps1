$ErrorActionPreference = 'Stop'

$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..\..')).Path
$swiftc = 'F:\Program\Swift\Toolchains\6.4.3+Asserts\usr\bin\swiftc.exe'
$sdkRoot = [Environment]::GetEnvironmentVariable('SDKROOT', 'Process')
if ([string]::IsNullOrWhiteSpace($sdkRoot)) {
    $sdkRoot = [Environment]::GetEnvironmentVariable('SDKROOT', 'User')
}

if (!(Test-Path -LiteralPath $swiftc)) {
    throw "Swift compiler not found: $swiftc"
}
if ([string]::IsNullOrWhiteSpace($sdkRoot) -or !(Test-Path -LiteralPath $sdkRoot)) {
    throw 'SDKROOT is not set to an existing Swift Windows SDK.'
}

$env:SDKROOT = $sdkRoot
$outputDirectory = Join-Path $projectRoot 'dll'
$outputDll = Join-Path $outputDirectory 'swift_math.dll'
$outputImportLibrary = Join-Path $outputDirectory 'swift_math.lib'
$outputExportFile = Join-Path $outputDirectory 'swift_math.exp'
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null

& $swiftc `
    -target aarch64-unknown-windows-msvc `
    -emit-library `
    -module-name SwiftMath `
    -o $outputDll `
    (Join-Path $PSScriptRoot 'main.swift')

if ($LASTEXITCODE -ne 0) {
    throw "Swift DLL build failed with exit code $LASTEXITCODE"
}
if (!(Test-Path -LiteralPath $outputDll)) {
    throw "Swift compiler did not create the expected DLL: $outputDll"
}
if (!(Test-Path -LiteralPath $outputImportLibrary)) {
    throw "Swift compiler did not create the C import library: $outputImportLibrary"
}
Remove-Item -LiteralPath $outputExportFile -Force -ErrorAction SilentlyContinue

Write-Output "Built $outputDll and $outputImportLibrary"
