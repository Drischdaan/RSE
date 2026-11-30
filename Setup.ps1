$ErrorActionPreference = 'Stop'

$LogFilePath = ".\Engine\Build\Logs\SetupLog.txt"

function CreateLogFile {
  if (Test-Path -Path $LogFilePath -PathType Leaf) {
    Remove-Item -Path $LogFilePath -Force
  } else {
    New-Item -Path $LogFilePath -ItemType File -Force | Out-Null
  }
}

function LogError {
  param (
    [Parameter(Mandatory = $true)] [String] $Message
  )
  Write-Host -ForegroundColor Red "❌ $Message"
}

function LogSuccess {
  param (
    [Parameter(Mandatory = $true)] [String] $Message
  )
  Write-Host -ForegroundColor Green "✔️  $Message"
}

CreateLogFile

cmake --preset vs2026 2>&1 | Out-File -FilePath $LogFilePath -Encoding utf8
if ($LASTEXITCODE -ne 0)
{
  LogError "Failed to configure cmake with preset 'vs2026'. Check 'Engine/Build/Logs/SetupLog.txt' for more information."
  Write-Host -ForegroundColor Red "❌ Failed to configure cmake with preset 'vs2026'. Check 'Engine/Build/Logs/SetupLog.txt' for more information."
  exit $LASTEXITCODE
}

LogSuccess "Generated Visual Studio solution"