param([string]$Compiler = "g++")

$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$compilerPath = (Get-Command $Compiler -ErrorAction Stop).Source
$env:PATH = (Split-Path $compilerPath) + ";" + $env:PATH
$build = Join-Path $root "build/week3"
New-Item -ItemType Directory -Force -Path $build | Out-Null

Push-Location $root
try {
    Write-Output "UTC start: $([DateTime]::UtcNow.ToString('o'))"
    Write-Output "Source HEAD: $((& git rev-parse HEAD).Trim())"
    Write-Output "Compiler: $((& $compilerPath --version | Select-Object -First 1).Trim())"
    Write-Output "Command: g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude src/symbol_search.cpp tests/week3_symbol_tests.cpp -o build/week3/symbol-tests.exe"
    & $compilerPath -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude `
        src/symbol_search.cpp tests/week3_symbol_tests.cpp -o (Join-Path $build "symbol-tests.exe")
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $LASTEXITCODE" }
    & (Join-Path $build "symbol-tests.exe")
    if ($LASTEXITCODE -ne 0) { throw "Symbol tests failed: $LASTEXITCODE" }
    Write-Output "UTC end: $([DateTime]::UtcNow.ToString('o'))"
    Write-Output "Phase 1 symbol validation PASS"
} finally {
    Pop-Location
}
