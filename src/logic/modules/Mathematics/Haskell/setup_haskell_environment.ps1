#!/usr/bin/env pwsh

<#
.SYNOPSIS
    Haskell環境セットアップと自動インストール

.DESCRIPTION
    このスクリプトはGHCup経由でGHC、Cabal、HLSをインストールします。

.PARAMETER Mode
    'install': Haskellツールをインストール
    'check': インストール状況を確認
    'build': ビルドを実行

.EXAMPLE
    .\setup_haskell_environment.ps1 -Mode install
    .\setup_haskell_environment.ps1 -Mode check
#>

param(
    [ValidateSet('install', 'check', 'build')]
    [string]$Mode = 'check'
)

$ErrorActionPreference = "Continue"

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

function Write-Error-Custom {
    param([string]$Message)
    Write-Host "✗ $Message" -ForegroundColor Red
}

function Test-GhcInstalled {
    try {
        $version = & ghc --version 2>&1
        return $true, $version
    } catch {
        return $false, $null
    }
}

function Test-CabalInstalled {
    try {
        $version = & cabal --version 2>&1
        return $true, $version
    } catch {
        return $false, $null
    }
}

function Install-Haskell {
    Write-Title "Haskell 環境インストール"
    
    Write-Info "このスクリプトはGHCupをダウンロードしてインストールします。"
    Write-Info "GHCup: https://www.haskell.org/ghcup/"
    
    # GHCupのダウンロードURLを取得
    $ghcupUrl = "https://www.haskell.org/ghcup/sh/bootstrap-haskell.ps1"
    
    Write-Info "GHCupをダウンロード中..."
    try {
        # 一時ファイルにダウンロード
        $tempFile = Join-Path $env:TEMP "bootstrap-haskell.ps1"
        Invoke-WebRequest -Uri $ghcupUrl -OutFile $tempFile
        
        Write-Success "GHCupのダウンロード完了"
        Write-Info "インストーラーを実行しています..."
        
        # インストーラーを実行
        & powershell -ExecutionPolicy Bypass -File $tempFile
        
        # 一時ファイルを削除
        Remove-Item $tempFile -Force -ErrorAction SilentlyContinue
        
        Write-Success "インストール完了！"
        Write-Info "PowerShellを再起動して変更を反映させてください。"
        
    } catch {
        Write-Error-Custom "インストール失敗: $_"
        Write-Info "手動インストール: https://www.haskell.org/ghcup/"
        return $false
    }
    
    return $true
}

function Check-Installation {
    Write-Title "Haskell 環境確認"
    
    # GHCの確認
    $ghcInstalled, $ghcVersion = Test-GhcInstalled
    if ($ghcInstalled) {
        Write-Success "GHC がインストール済みです"
        Write-Info "バージョン: $ghcVersion"
    } else {
        Write-Error-Custom "GHC がインストールされていません"
        return $false
    }
    
    # Cabalの確認
    $cabalInstalled, $cabalVersion = Test-CabalInstalled
    if ($cabalInstalled) {
        Write-Success "Cabal がインストール済みです"
        Write-Info "バージョン: $cabalVersion"
    } else {
        Write-Error-Custom "Cabal がインストールされていません"
        return $false
    }
    
    # GCCの確認
    try {
        $gccVersion = & gcc --version 2>&1 | Select-Object -First 1
        Write-Success "GCC がインストール済みです"
        Write-Info "バージョン: $gccVersion"
    } catch {
        Write-Error-Custom "GCC がインストールされていません"
        return $false
    }
    
    # G++の確認
    try {
        $gppVersion = & g++ --version 2>&1 | Select-Object -First 1
        Write-Success "G++ がインストール済みです"
        Write-Info "バージョン: $gppVersion"
    } catch {
        Write-Error-Custom "G++ がインストールされていません"
        return $false
    }
    
    Write-Success "すべてのツールがインストール済みです！"
    return $true
}

function Invoke-Build {
    Write-Title "Haskell DLL ビルド実行"
    
    # まず環境をチェック
    if (-not (Check-Installation)) {
        Write-Error-Custom "必要なツールがインストールされていません。先に install を実行してください。"
        return $false
    }
    
    # ビルドスクリプトを実行
    $buildScript = Join-Path $PSScriptRoot "build_haskell_dll.ps1"
    if (Test-Path $buildScript) {
        Write-Info "ビルドスクリプトを実行中..."
        & $buildScript -RunTests
    } else {
        Write-Error-Custom "ビルドスクリプトが見つかりません: $buildScript"
        return $false
    }
}

# Main
Write-Host ""
Write-Host "Haskell Environment Setup" -ForegroundColor Magenta
Write-Host "=========================" -ForegroundColor Magenta

switch ($Mode) {
    'install' {
        Install-Haskell
    }
    'check' {
        Check-Installation | Out-Null
    }
    'build' {
        Invoke-Build
    }
}

Write-Host ""
