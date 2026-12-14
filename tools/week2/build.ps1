param(
    [string]$Compiler = "g++",
    [string]$BuildDirectory = "build/week2",
    [string]$BenchmarkOutputDirectory = "build/week2/benchmark-smoke",
    [ValidateSet("smoke", "all", "none")][string]$BenchmarkMode = "smoke"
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
    } catch {
        try {
            $cpuDescription = (Get-ItemProperty `
                -LiteralPath 'HKLM:\HARDWARE\DESCRIPTION\System\CentralProcessor\0' `
                -Name ProcessorNameString -ErrorAction Stop).ProcessorNameString
        } catch { }
    }
    $powerSource = "unavailable"
    try {
        if (-not ("CodexPowerSourceProbe" -as [type])) {
            Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class CodexPowerSourceProbe {
    [StructLayout(LayoutKind.Sequential)]
    private struct SYSTEM_POWER_STATUS {
        public byte ACLineStatus;
        public byte BatteryFlag;
        public byte BatteryLifePercent;
        public byte SystemStatusFlag;
        public uint BatteryLifeTime;
        public uint BatteryFullLifeTime;
    }
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool GetSystemPowerStatus(out SYSTEM_POWER_STATUS status);
    public static string GetStatus() {
        SYSTEM_POWER_STATUS status;
        if (!GetSystemPowerStatus(out status)) return "unavailable";
        if (status.ACLineStatus == 1) return "AC online";
        if (status.ACLineStatus == 0) return "AC offline/battery";
        return "unavailable";
    }
}
"@ | Out-Null
        }
        $powerSource = [CodexPowerSourceProbe]::GetStatus()
    } catch { }

    if ($BenchmarkMode -ne "none") {
        $modeLabel = if ($BenchmarkMode -eq "all") { "full 93-cell Week 2 Phase 3" } else { "representative smoke" }
        Write-Output "=== Run $modeLabel benchmark ==="
        & $benchmarkRunner --mode $BenchmarkMode --out-dir $smokePath `
            --compiler $compilerDescription `
            --build-flags "-std=c++17 -O2 -Wall -Wextra" `
            --commit-sha $commitSha --os $osDescription --cpu $cpuDescription `
            --power-source $powerSource
        if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
        Write-Output "=== Validate $BenchmarkMode benchmark CSV outputs ==="
        & $benchmarkOutputTests $smokePath
        if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    } else {
        Write-Output "=== Benchmark execution skipped by request ==="
    }

    Write-Output "All requested Week 2 validation suites passed; benchmark mode=$BenchmarkMode."
}
finally {
    Pop-Location
    $totalStopwatch.Stop()
    Write-Output "BUILD_TOTAL_ELAPSED_MS=$($totalStopwatch.ElapsedMilliseconds)"
}
