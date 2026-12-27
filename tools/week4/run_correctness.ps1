param(
    [string]$Compiler = "tmp/msys2-toolchain/msys64/ucrt64/bin/g++.exe",
    [Parameter(Mandatory=$true)][string]$Python
)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
Push-Location $root
$writer = $null
try {
    $compilerPath = (Resolve-Path -LiteralPath $Compiler).Path
    $pythonPath = (Resolve-Path -LiteralPath $Python).Path
    $env:PATH = (Split-Path $compilerPath) + ";" + $env:PATH
    $stamp = [DateTime]::UtcNow.ToString("yyyyMMddTHHmmssZ")
    $build = Join-Path $root ("build/week4-clean-" + $stamp)
    $evidence = Join-Path $root "docs/evidence/week-4"
    if (Test-Path -LiteralPath $build) { throw "Build directory already exists" }
    New-Item -ItemType Directory -Path $build | Out-Null
    New-Item -ItemType Directory -Force -Path $evidence | Out-Null
    $logPath = Join-Path $evidence ("correctness-clean-" + $stamp + ".txt")
    $auditPath = Join-Path $evidence ("benchmark-audit-" + $stamp + ".json")
    $stream = [System.IO.File]::Open($logPath, [System.IO.FileMode]::CreateNew)
    $writer = [System.IO.StreamWriter]::new($stream, [System.Text.UTF8Encoding]::new($false))
    $writer.AutoFlush = $true

    function Write-AuditLine([string]$Line) {
        $writer.WriteLine($Line)
        Write-Host $Line
    }
    function Invoke-AuditCommand {
        param([string]$Program, [string[]]$Arguments, [switch]$Quiet)
        Write-AuditLine ("COMMAND " + $Program + " " + ($Arguments -join " "))
        $output = @(& $Program @Arguments 2>&1)
        $status = $LASTEXITCODE
        if (-not $Quiet) {
            foreach ($line in $output) { Write-AuditLine ([string]$line) }
        } else {
            Write-AuditLine ("OUTPUT_LINES=" + $output.Count)
        }
        Write-AuditLine ("EXIT_CODE=" + $status)
        if ($status -ne 0) { throw "Command failed with exit $status" }
    }
    $flags = @("-std=c++17", "-O2", "-Wall", "-Wextra", "-Wpedantic",
               "-Iinclude", "-Isrc", "-Itools/week3", "-Ibaseline/include")
    function Build-AuditTest {
        param([string]$Name, [string[]]$Sources, [string[]]$Extra = @())
        $target = Join-Path $build ($Name + ".exe")
        Invoke-AuditCommand $compilerPath ($flags + $Extra + $Sources + @("-o", $target))
    }
    function Run-AuditTest {
        param([string]$Name, [string[]]$Arguments = @())
        Invoke-AuditCommand (Join-Path $build ($Name + ".exe")) $Arguments
    }

    Write-AuditLine ("UTC_START=" + [DateTime]::UtcNow.ToString("o"))
    Write-AuditLine ("SOURCE_HEAD=" + (& git rev-parse HEAD))
    Write-AuditLine ("BUILD_DIRECTORY=" + $build)
    Invoke-AuditCommand $compilerPath @("--version")
    Invoke-AuditCommand $pythonPath @("--version")

    Build-AuditTest "baseline" @("baseline/tests/test_cases.cpp","baseline/src/naive.cpp","baseline/src/kmp.cpp")
    Run-AuditTest "baseline"
    Build-AuditTest "baseline-validation" @("baseline/tests/benchmark_validation.cpp","baseline/src/naive.cpp","baseline/src/kmp.cpp")
    Run-AuditTest "baseline-validation"
    Build-AuditTest "week2-core" @("baseline/src/naive.cpp","baseline/src/kmp.cpp","src/rabin_karp.cpp","tests/week2_core_tests.cpp")
    Run-AuditTest "week2-core"
    Build-AuditTest "week2-benchmark-unit" @("src/week2_benchmark.cpp","baseline/src/naive.cpp","baseline/src/kmp.cpp","src/rabin_karp.cpp","tests/week2_benchmark_tests.cpp")
    Run-AuditTest "week2-benchmark-unit"
    Build-AuditTest "week2-benchmark-output" @("src/week2_benchmark.cpp","tests/week2_benchmark_output_tests.cpp")
    Run-AuditTest "week2-benchmark-output" @("docs/evidence/week-2/benchmark-full")
    Build-AuditTest "symbol" @("src/symbol_search.cpp","tests/week3_symbol_tests.cpp")
    Run-AuditTest "symbol"
    Build-AuditTest "research-unit" @("src/symbol_search.cpp","src/research_data.cpp","tests/week3_research_tests.cpp")
    Run-AuditTest "research-unit"
    Build-AuditTest "after" @("src/symbol_search.cpp","src/student_kmp.cpp","src/research_data.cpp","tests/week3_optimization_tests.cpp") @("-DSTUDENT_KMP_READY")
    Run-AuditTest "after"
    Build-AuditTest "audit-edge" @("src/rabin_karp.cpp","src/research_data.cpp","tests/week3_audit_edge_tests.cpp")
    Run-AuditTest "audit-edge"

    Invoke-AuditCommand $pythonPath @("-B","tools/week3/test_optimization_validator.py")
    Invoke-AuditCommand $pythonPath @("-B","tools/week3/validate_research.py","docs/evidence/week-3/research-full")
    Invoke-AuditCommand $pythonPath @("-B","tools/week3/validate_optimization.py","docs/evidence/week-3/optimization-full","--research-manifest","docs/evidence/week-3/research-full/manifest.csv")
    Build-AuditTest "fingerprints" @("src/research_data.cpp","src/week2_benchmark.cpp","tools/week3/audit_fingerprints.cpp")
    $fingerprintExe = Join-Path $build "fingerprints.exe"
    $fingerprintPath = Join-Path $build "fingerprints.csv"
    Write-AuditLine ("COMMAND " + $fingerprintExe + " > " + $fingerprintPath)
    $fingerprints = @(& $fingerprintExe)
    $fingerprintStatus = $LASTEXITCODE
    Write-AuditLine ("EXIT_CODE=" + $fingerprintStatus + " ROWS=" + $fingerprints.Count)
    if ($fingerprintStatus -ne 0) { throw "Fingerprint generation failed" }
    [System.IO.File]::WriteAllLines($fingerprintPath, [string[]]$fingerprints, [System.Text.UTF8Encoding]::new($false))
    Invoke-AuditCommand $pythonPath @("-B","tools/week3/audit_benchmarks_independent.py","--fingerprints",$fingerprintPath,"--output",$auditPath) -Quiet
    Write-AuditLine ("AUDIT_JSON=" + $auditPath)
    Invoke-AuditCommand $pythonPath @("-B","tools/week3/validate_phase3_docs.py")
    Write-AuditLine "RESULT=PASS"
    Write-AuditLine ("UTC_END=" + [DateTime]::UtcNow.ToString("o"))
    Write-Host ("EVIDENCE_LOG=" + $logPath)
} catch {
    if ($null -ne $writer) { $writer.WriteLine("RESULT=FAIL " + $_.Exception.Message) }
    throw
} finally {
    if ($null -ne $writer) { $writer.Dispose() }
    Pop-Location
}