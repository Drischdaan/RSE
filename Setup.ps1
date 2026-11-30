$ErrorActionPreference = 'Stop'

$RootDir = $PSScriptRoot
$LogFilePath = Join-Path $RootDir "Engine\Build\Logs\SetupLog.txt"

function CreateLogFile {
  New-Item -Path $LogFilePath -ItemType File -Force | Out-Null
}

function LogError {
  param (
    [Parameter(Mandatory = $true)] [String] $Message
  )
  Write-Host -ForegroundColor Red "❌ $Message"
}

function LogWarning {
  param (
    [Parameter(Mandatory = $true)] [String] $Message
  )
  Write-Host -ForegroundColor Yellow "⚠️  $Message"
}

function LogSuccess {
  param (
    [Parameter(Mandatory = $true)] [String] $Message
  )
  Write-Host -ForegroundColor Green "✔️  $Message"
}

function GetToolVersion {
  param (
    [Parameter(Mandatory = $true)] [String] $Command,
    [Parameter(Mandatory = $true)] [String[]] $Arguments
  )
  if (-not (Get-Command $Command -ErrorAction SilentlyContinue)) {
    return $null
  }
  $Output = & $Command @Arguments 2>&1 | Out-String
  if ($Output -match '(\d+\.\d+(\.\d+)?)') {
    return [Version] $Matches[1]
  }
  return $null
}

function GetMsvcVersion {
  $VsWhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
  if (-not (Test-Path -Path $VsWhere -PathType Leaf)) {
    return $null
  }
  $Version = & $VsWhere -latest -prerelease -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationVersion
  if (-not $Version) {
    return $null
  }
  return [Version] ($Version | Select-Object -First 1)
}

function CheckTool {
  param (
    [Parameter(Mandatory = $true)] [String] $Name,
    [Parameter(Mandatory = $true)] [AllowNull()] [Version] $Version,
    [Parameter(Mandatory = $true)] [Version] $MinimumVersion,
    [Parameter(Mandatory = $true)] [String] $InstallHint,
    [Switch] $Optional
  )
  if ($null -eq $Version) {
    if ($Optional) {
      LogWarning "$Name is not installed (optional). $InstallHint"
      return $true
    }
    LogError "$Name is not installed. $InstallHint"
    return $false
  }
  if ($Version -lt $MinimumVersion) {
    if ($Optional) {
      LogWarning "$Name $Version is older than $MinimumVersion (optional). $InstallHint"
      return $true
    }
    LogError "$Name $Version is older than $MinimumVersion. $InstallHint"
    return $false
  }
  LogSuccess "$Name $Version"
  return $true
}

$Results = @(
  CheckTool -Name "Visual Studio 2026 with MSVC" -Version (GetMsvcVersion) -MinimumVersion "18.0" -InstallHint "Install the 'Desktop development with C++' workload."
  CheckTool -Name "CMake" -Version (GetToolVersion "cmake" "--version") -MinimumVersion "4.5" -InstallHint "Download it from https://cmake.org/download/."
  CheckTool -Name "Ninja" -Version (GetToolVersion "ninja" "--version") -MinimumVersion "1.11" -InstallHint "Run 'winget install Ninja-build.Ninja'."
  CheckTool -Name "clang-format" -Version (GetToolVersion "clang-format" "--version") -MinimumVersion "22.0" -InstallHint "Run 'winget install LLVM.LLVM'."
  CheckTool -Name "Git" -Version (GetToolVersion "git" "--version") -MinimumVersion "2.40" -InstallHint "Run 'winget install Git.Git'."
  CheckTool -Name "clang-tidy" -Version (GetToolVersion "clang-tidy" "--version") -MinimumVersion "22.0" -InstallHint "Run 'winget install LLVM.LLVM'." -Optional
  CheckTool -Name "sccache" -Version (GetToolVersion "sccache" "--version") -MinimumVersion "0.0" -InstallHint "Run 'winget install Mozilla.sccache' for faster rebuilds." -Optional
)

if ($Results -contains $false) {
  LogError "Install or update the tools above and run Setup.ps1 again."
  exit 1
}

git -C $RootDir config core.hooksPath .githooks
if ($LASTEXITCODE -ne 0) {
  LogError "Failed to turn on the git hooks."
  exit $LASTEXITCODE
}

LogSuccess "Git hooks turned on"

CreateLogFile

Push-Location $RootDir
cmake --preset vs2026 2>&1 | Out-File -FilePath $LogFilePath -Encoding utf8
$ExitCode = $LASTEXITCODE
Pop-Location

if ($ExitCode -ne 0) {
  LogError "Failed to configure cmake with preset 'vs2026'. Check 'Engine/Build/Logs/SetupLog.txt' for more information."
  exit $ExitCode
}

LogSuccess "Generated Visual Studio solution"
