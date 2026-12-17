param(
    [string]$Compiler = "g++",
    [string]$Python = "python",
    [string]$OutputDirectory = "docs/evidence/week-3/research-full"
)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$compilerPath = (Get-Command $Compiler -ErrorAction Stop).Source
$pythonPath = (Get-Command $Python -ErrorAction Stop).Source
$env:PATH = (Split-Path $compilerPath) + ";" + $env:PATH
$build = Join-Path $root "build/week3"
$output = Join-Path $root $OutputDirectory
if (Test-Path -LiteralPath $output) { throw "Output directory already exists" }
New-Item -ItemType Directory -Force -Path $build | Out-Null
Push-Location $root
try {
    $sha = (& git rev-parse HEAD).Trim()
    $flags = @("-std=c++17", "-O2", "-Wall", "-Wextra", "-Wpedantic", "-Iinclude")
    $runner = Join-Path $build "research-runner.exe"
    $tests = Join-Path $build "research-tests.exe"
    & $compilerPath @flags src/symbol_search.cpp src/research_data.cpp tools/week3/research_runner.cpp -o $runner
    if ($LASTEXITCODE -ne 0) { throw "Runner build failed" }
    & $compilerPath @flags src/symbol_search.cpp src/research_data.cpp tests/week3_research_tests.cpp -o $tests
    if ($LASTEXITCODE -ne 0) { throw "Test build failed" }
    $testOutput = @(& $tests)
    if ($LASTEXITCODE -ne 0) { throw "Research tests failed" }
    $testOutput | Write-Output

    $cpu = "unavailable"
    $ram = "unavailable"
    try {
        $cpu = (Get-ItemProperty 'HKLM:\HARDWARE\DESCRIPTION\System\CentralProcessor\0').ProcessorNameString
    } catch {
        try {
            $entry = (& reg.exe query 'HKLM\HARDWARE\DESCRIPTION\System\CentralProcessor\0' /v ProcessorNameString) -match 'ProcessorNameString'
            if ($entry -match 'REG_SZ\s+(.+)$') { $cpu = $Matches[1].Trim() }
        } catch { }
    }
    try {
        Add-Type -AssemblyName Microsoft.VisualBasic
        $ram = [Microsoft.VisualBasic.Devices.ComputerInfo]::new().TotalPhysicalMemory
    } catch { }
    $started = [DateTime]::UtcNow.ToString("o")
    $runOutput = @(& $runner $output 600)
    if ($LASTEXITCODE -ne 0) { throw "Research runner failed" }
    $ended = [DateTime]::UtcNow.ToString("o")
    $runOutput | Write-Output
    $validation = @(& $pythonPath tools/week3/validate_research.py $output --summarize --runner $runner)
    if ($LASTEXITCODE -ne 0) { throw "Research validation failed" }
    $validation | Write-Output
    $metadata = [ordered]@{
        source_commit = $sha
        compiler = (& $compilerPath --version | Select-Object -First 1).Trim()
        flags = ($flags -join " ")
        cpu = $cpu
        ram_bytes = $ram
        os = [System.Runtime.InteropServices.RuntimeInformation]::OSDescription
        utc_start = $started
        utc_end = $ended
        cases = 600
        text_symbols = 1000000
        warmups_per_algorithm = 1
        timed_runs_per_algorithm = 9
        hash_base = 65537
        seed_base_hex = "0x4B4D505F50415045"
        timing = "steady_clock; search including preprocessing and output allocation"
        order = "rotated per case and round"
    }
    $utf8 = [System.Text.UTF8Encoding]::new($false)
    [System.IO.File]::WriteAllText((Join-Path $output "metadata.json"), ($metadata | ConvertTo-Json), $utf8)
    $log = @("Source: $sha", "UTC start: $started", "UTC end: $ended") + $testOutput + $runOutput + $validation
    [System.IO.File]::WriteAllLines((Join-Path $output "validation.txt"), [string[]]$log, $utf8)
} finally {
    Pop-Location
}
