param(
    [string]$Compiler = "g++",
    [string]$BuildDirectory = "build/week2",
    [string]$BenchmarkOutputDirectory = "build/week2/benchmark-smoke"
)

$ErrorActionPreference = "Stop"
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$compilerCommand = Get-Command $Compiler -ErrorAction Stop
$compilerPath = $compilerCommand.Source
$compilerDirectory = Split-Path -Parent $compilerPath
$env:PATH = $compilerDirectory + ";" + $env:PATH
$buildPath = Join-Path $repoRoot $BuildDirectory
New-Item -ItemType Directory -Force -Path $buildPath | Out-Null
$totalStopwatch = [System.Diagnostics.Stopwatch]::StartNew()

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

    $benchmarkTests = Join-Path $buildPath "week2-benchmark-tests.exe"
    Write-Output "=== Build Week 2 benchmark generator/tests ==="
    & $compilerPath -std=c++17 -O2 -Wall -Wextra `
        -Iinclude -Ibaseline/include `
        src/week2_benchmark.cpp baseline/src/naive.cpp baseline/src/kmp.cpp `
        src/rabin_karp.cpp tests/week2_benchmark_tests.cpp `
        -o $benchmarkTests
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Output "=== Run Week 2 benchmark generator/tests ==="
    & $benchmarkTests
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    $benchmarkRunner = Join-Path $buildPath "week2-benchmark-runner.exe"
    Write-Output "=== Build three-algorithm benchmark runner ==="
    & $compilerPath -std=c++17 -O2 -Wall -Wextra `
        -Iinclude -Ibaseline/include -Isrc `
        src/week2_benchmark.cpp baseline/src/naive.cpp baseline/src/kmp.cpp `
        src/rabin_karp.cpp tools/week2/benchmark_runner.cpp `
        -o $benchmarkRunner
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    $benchmarkOutputTests = Join-Path $buildPath "week2-benchmark-output-tests.exe"
    & $compilerPath -std=c++17 -O2 -Wall -Wextra -Iinclude `
        src/week2_benchmark.cpp tests/week2_benchmark_output_tests.cpp `
        -o $benchmarkOutputTests
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    $smokePath = Join-Path $repoRoot $BenchmarkOutputDirectory
    $compilerDescription = (& $compilerPath --version | Select-Object -First 1).Trim()
    $commitSha = (& git -C $repoRoot rev-parse HEAD).Trim()
    $osDescription = [System.Runtime.InteropServices.RuntimeInformation]::OSDescription
    $cpuDescription = "unavailable"
    try {
        $cpuDescription = (Get-CimInstance Win32_Processor -ErrorAction Stop |
            Select-Object -First 1 -ExpandProperty Name)
    } catch { }
    Write-Output "=== Run representative Phase 2 benchmark smoke ==="
    & $benchmarkRunner --mode smoke --out-dir $smokePath `
        --compiler $compilerDescription `
        --build-flags "-std=c++17 -O2 -Wall -Wextra" `
        --commit-sha $commitSha --os $osDescription --cpu $cpuDescription
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Output "=== Validate smoke CSV outputs ==="
    & $benchmarkOutputTests $smokePath
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Output "All Phase 2 validation suites passed; only representative smoke cells ran."
}
finally {
    Pop-Location
    $totalStopwatch.Stop()
    Write-Output "BUILD_TOTAL_ELAPSED_MS=$($totalStopwatch.ElapsedMilliseconds)"
}
