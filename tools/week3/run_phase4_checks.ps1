param([Parameter(Mandatory=$true)][string]$Compiler)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$compilerPath = (Get-Command $Compiler -ErrorAction Stop).Source
$env:PATH = (Split-Path $compilerPath) + ";" + $env:PATH
$env:PYTHONDONTWRITEBYTECODE = "1"
$build = Join-Path $root "build/week3"
New-Item -ItemType Directory -Force -Path $build | Out-Null
Push-Location $root
try {
    Write-Output "UTC start: $([DateTime]::UtcNow.ToString('o'))"
    Write-Output "Source HEAD: $((& git rev-parse HEAD).Trim())"
    Write-Output "Working source blobs:"
    & git hash-object src/rabin_karp.cpp src/research_data.cpp
    Write-Output "Compiler: $((& $compilerPath --version | Select-Object -First 1).Trim())"
    & .\tools\week3\prepare_optimization.ps1 -Compiler $compilerPath -StudentSource src/student_kmp.cpp -Regression
    if ($LASTEXITCODE -ne 0) { throw "Regression failed" }
    $flags = @("-std=c++17", "-O1", "-Wall", "-Wextra", "-Wpedantic", "-D_GLIBCXX_ASSERTIONS", "-Iinclude", "-Itools/week3")
    Write-Output "Build and run research unit tests with _GLIBCXX_ASSERTIONS"
    & $compilerPath @flags src/symbol_search.cpp src/research_data.cpp tests/week3_research_tests.cpp -o (Join-Path $build "audit-research-tests.exe")
    if ($LASTEXITCODE -ne 0) { throw "Research build failed" }
    & (Join-Path $build "audit-research-tests.exe")
    if ($LASTEXITCODE -ne 0) { throw "Research tests failed" }
    & $compilerPath @flags -Isrc src/rabin_karp.cpp src/research_data.cpp tests/week3_audit_edge_tests.cpp -o (Join-Path $build "audit-edge-tests.exe")
    if ($LASTEXITCODE -ne 0) { throw "Audit edge build failed" }
    & (Join-Path $build "audit-edge-tests.exe")
    if ($LASTEXITCODE -ne 0) { throw "Audit edge tests failed" }
    Write-Output "Build sanitizer probe: -fsanitize=address,undefined"
    & $compilerPath -std=c++17 '-fsanitize=address,undefined' -Iinclude src/symbol_search.cpp tests/week3_symbol_tests.cpp -o (Join-Path $build "audit-sanitizer.exe")
    $sanitizerBuild = $LASTEXITCODE
    Write-Output "Sanitizer build exit: $sanitizerBuild"
    if ($sanitizerBuild -eq 0) {
        & (Join-Path $build "audit-sanitizer.exe")
        Write-Output "Sanitizer run exit: $LASTEXITCODE"
        if ($LASTEXITCODE -ne 0) { throw "Sanitizer test failed" }
    }
    $clang = Get-Command clang++, clang-cl -ErrorAction SilentlyContinue
    if ($clang) { $clang | Select-Object Name, Source | Write-Output }
    else { Write-Output "No clang++ or clang-cl in PATH" }
    Write-Output "WSL distribution query:"
    & wsl.exe --list --quiet
    Write-Output "WSL query exit: $LASTEXITCODE"
    Write-Output "UTC end: $([DateTime]::UtcNow.ToString('o'))"
} finally {
    Pop-Location
}
exit 0
