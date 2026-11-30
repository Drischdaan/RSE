param (
  [Parameter(Mandatory = $true)] [String] $BinariesDir,
  [Parameter(Mandatory = $true)] [String] $ResultsDir
)

$ErrorActionPreference = 'Stop'

$TestExecutablesDir = Join-Path $BinariesDir "TestExecutables"
$Benchmarks = @(Get-ChildItem -Path $TestExecutablesDir -Filter "*Benchmarks.exe" -ErrorAction SilentlyContinue)

New-Item -ItemType Directory -Force -Path $ResultsDir | Out-Null

if ($Benchmarks.Count -eq 0) {
  Write-Host "No benchmarks found in '$TestExecutablesDir'."
  exit 0
}

foreach ($Benchmark in $Benchmarks) {
  Write-Host "Running $($Benchmark.BaseName)"
  $ResultFile = Join-Path $ResultsDir "$($Benchmark.BaseName).json"
  & $Benchmark.FullName "--benchmark_out=$ResultFile" "--benchmark_out_format=json"
  if ($LASTEXITCODE -ne 0) {
    Write-Host -ForegroundColor Red "$($Benchmark.BaseName) failed with exit code $LASTEXITCODE."
    exit $LASTEXITCODE
  }
}
