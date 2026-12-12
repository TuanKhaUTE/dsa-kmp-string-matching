param(
    [string]$Compiler = "g++",
    [string]$BuildDirectory = "build/week2"
)

$ErrorActionPreference = "Stop"
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$compilerCommand = Get-Command $Compiler -ErrorAction Stop
$compilerPath = $compilerCommand.Source
$compilerDirectory = Split-Path -Parent $compilerPath
$env:PATH = $compilerDirectory + ";" + $env:PATH
$buildPath = Join-Path $repoRoot $BuildDirectory
New-Item -ItemType Directory -Force -Path $buildPath | Out-Null

Push-Location $repoRoot
try {
    $originalTests = Join-Path $buildPath "baseline-tests.exe"
    Write-Output "=== Build original baseline tests ==="
    & $compilerPath -std=c++17 -O2 -Wall -Wextra `
        -Ibaseline/include `
        baseline/tests/test_cases.cpp baseline/src/naive.cpp baseline/src/kmp.cpp `
        -o $originalTests
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Output "=== Run original baseline tests ==="
    & $originalTests
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    $benchmarkValidation = Join-Path $buildPath "baseline-benchmark-validation.exe"
    Write-Output "=== Build baseline benchmark validation ==="
    & $compilerPath -std=c++17 -O2 -Wall -Wextra `
        -Ibaseline/include `
        baseline/tests/benchmark_validation.cpp baseline/src/naive.cpp baseline/src/kmp.cpp `
        -o $benchmarkValidation
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Output "=== Run baseline benchmark validation (not timing) ==="
    & $benchmarkValidation
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    $coreTests = Join-Path $buildPath "week2-core-tests.exe"
    Write-Output "=== Build Week 2 core tests ==="
    & $compilerPath -std=c++17 -O2 -Wall -Wextra `
        -Iinclude -Isrc `
        baseline/src/naive.cpp baseline/src/kmp.cpp src/rabin_karp.cpp tests/week2_core_tests.cpp `
        -o $coreTests
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Output "=== Run Week 2 core tests ==="
    & $coreTests
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Output "All requested test suites passed. No timing benchmark was run."
}
finally {
    Pop-Location
}
