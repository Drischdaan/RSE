param (
  [Parameter(Mandatory = $true)] [String] $BuildDir,
  [String] $BaseRef = ""
)

$ErrorActionPreference = 'Stop'

Push-Location (Join-Path $PSScriptRoot "../../..")
try {
  $Sources = @(git ls-files -- 'Engine/Source/*.cpp')

  if ($BaseRef) {
    $Changed = @(git diff --name-only --diff-filter=ACMR "$BaseRef...HEAD" -- 'Engine/Source/*.hpp' 'Engine/Source/*.cpp' 'Engine/Source/*.inl' '.clang-tidy')
    if ($LASTEXITCODE -ne 0) {
      exit $LASTEXITCODE
    }
    if (@($Changed | Where-Object { $_ -notlike '*.cpp' }).Count -eq 0) {
      $Sources = $Changed
    }
  }

  if ($Sources.Count -eq 0) {
    Write-Host "No sources to check."
    exit 0
  }

  Write-Host "Running clang-tidy on $($Sources.Count) files with $(clang-tidy --version | Select-String 'version')"
  clang-tidy -p $BuildDir --quiet @Sources
  exit $LASTEXITCODE
}
finally {
  Pop-Location
}
