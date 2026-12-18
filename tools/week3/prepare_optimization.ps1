param(
    [string]$Compiler = "g++",
    [string]$Python = "python",
    [string]$StudentSource = "",
    [switch]$Run,
    [switch]$Regression,
    [string]$OutputDirectory = "build/week3/optimization-run"
)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$compilerPath = (Get-Command $Compiler -ErrorAction Stop).Source
$pythonPath = (Get-Command $Python -ErrorAction Stop).Source
$env:PATH = (Split-Path $compilerPath) + ";" + $env:PATH
$env:PYTHONDONTWRITEBYTECODE = "1"
if ($Run -and -not $StudentSource) { throw "Run requires the student's After source" }
if ($StudentSource -and -not (Test-Path -LiteralPath $StudentSource -PathType Leaf)) {
    throw "Student source does not exist"
}
if ($StudentSource) { $StudentSource = (Resolve-Path -LiteralPath $StudentSource).Path }
$build = Join-Path $root "build/week3"
$output = Join-Path $root $OutputDirectory
if ($Run -and (Test-Path -LiteralPath $output)) { throw "Output directory already exists" }
New-Item -ItemType Directory -Force -Path $build | Out-Null
Push-Location $root
try {
    $flags = @("-std=c++17", "-O2", "-Wall", "-Wextra", "-Wpedantic", "-Iinclude", "-Itools/week3")
    $extra = @()
    if ($StudentSource) { $extra = @("-DSTUDENT_KMP_READY", $StudentSource) }
    $runner = Join-Path $build "optimization-runner.exe"
    $tests = Join-Path $build "optimization-tests.exe"
    & $compilerPath @flags @extra src/symbol_search.cpp src/research_data.cpp tools/week3/optimization_runner.cpp -o $runner
    if ($LASTEXITCODE -ne 0) { throw "Runner build failed" }
    & $compilerPath @flags @extra src/symbol_search.cpp src/research_data.cpp tests/week3_optimization_tests.cpp -o $tests
    if ($LASTEXITCODE -ne 0) { throw "Tests build failed" }
    & $runner --self-test
    if ($LASTEXITCODE -ne 0) { throw "Runner self-test failed" }
    & $tests
    if ($LASTEXITCODE -ne 0) { throw "Differential tests failed" }
    & $pythonPath tools/week3/test_optimization_validator.py
    if ($LASTEXITCODE -ne 0) { throw "Validator tests failed" }
    if ($Regression) {
        & .\tools\week3\validate_phase1.ps1 -Compiler $compilerPath
        if ($LASTEXITCODE -ne 0) { throw "Phase 1 regression failed" }
        & .\tools\week2\build.ps1 -Compiler $compilerPath -BenchmarkMode none
        if ($LASTEXITCODE -ne 0) { throw "Week 2 regression failed" }
        & $pythonPath tools/week3/validate_research.py docs/evidence/week-3/research-full
        if ($LASTEXITCODE -ne 0) { throw "Phase 2 evidence validation failed" }
    }
    if ($Run) {
        $sha = (& git rev-parse HEAD).Trim()
        $sourceHash = (& git hash-object -- $StudentSource).Trim()
        $start = [DateTime]::UtcNow.ToString("o")
        & $runner --run $output
        if ($LASTEXITCODE -ne 0) { throw "Paired run failed" }
        $end = [DateTime]::UtcNow.ToString("o")
        & $pythonPath tools/week3/validate_optimization.py $output --summarize --research-manifest docs/evidence/week-3/research-full/manifest.csv
        if ($LASTEXITCODE -ne 0) { throw "Paired validation failed" }
        $cpu = "unavailable"
        try {
            $entry = (& reg.exe query 'HKLM\HARDWARE\DESCRIPTION\System\CentralProcessor\0' /v ProcessorNameString) -match 'ProcessorNameString'
            if ($entry -match 'REG_SZ\s+(.+)$') { $cpu = $Matches[1].Trim() }
        } catch { }
        $metadata = [ordered]@{
            source_commit = $sha
            student_source_git_blob = $sourceHash
            compiler = (& $compilerPath --version | Select-Object -First 1).Trim()
            flags = ($flags -join " ") + " -DSTUDENT_KMP_READY"
            cpu = $cpu
            os = [System.Runtime.InteropServices.RuntimeInformation]::OSDescription
            utc_start = $start
            utc_end = $end
            timed_runs = 9
            warmups = 1
            near_threshold_pct = 2
            timing = "steady_clock; preprocessing and output allocation included; small cases batched"
        }
        [System.IO.File]::WriteAllText((Join-Path $output "metadata.json"),
            ($metadata | ConvertTo-Json), [System.Text.UTF8Encoding]::new($false))
    } else {
        Write-Output "Paired timing skipped. After is required with -StudentSource and -Run."
    }
} finally {
    Pop-Location
}
