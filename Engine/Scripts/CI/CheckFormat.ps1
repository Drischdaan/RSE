param (
  [String[]] $Files
)

$ErrorActionPreference = 'Stop'

Push-Location (Join-Path $PSScriptRoot "../../..")
try {
  if (-not $Files) {
    $Files = @(git ls-files -- 'Engine/Source/*.hpp' 'Engine/Source/*.cpp' 'Engine/Source/*.inl')
  }

  if ($Files.Count -eq 0) {
    Write-Host "No sources to check."
    exit 0
  }

  Write-Host "Checking the format of $($Files.Count) files with $(clang-format --version)"
  clang-format --dry-run --Werror @Files
  if ($LASTEXITCODE -ne 0) {
    Write-Host -ForegroundColor Red "Some files are not formatted. Run 'clang-format -i' on them."
    exit $LASTEXITCODE
  }
}
finally {
  Pop-Location
}
