[CmdletBinding()]
param(
    [ValidateSet('basic', 'vec3', 'ray', 'all')]
    [string]$Suite = 'all',
    [string]$Compiler = ''
)

$ErrorActionPreference = 'Stop'
# Native test failures are handled explicitly using LASTEXITCODE below.
if (Test-Path variable:PSNativeCommandUseErrorActionPreference) {
    $PSNativeCommandUseErrorActionPreference = $false
}

try {
    $root = Split-Path -Parent $PSScriptRoot
    $src = Join-Path $root 'src'
    $output = Join-Path $root 'output\stage2-tests'
    $selected = switch ($Suite) {
        'basic' { @('vec3_basic_tests') }
        'vec3'  { @('vec3_basic_tests', 'vec3_tests') }
        'ray'   { @('ray_tests') }
        'all'   { @('vec3_basic_tests', 'vec3_tests', 'ray_tests') }
    }

    $required = @('vec3.h')
    if ($Suite -eq 'ray' -or $Suite -eq 'all') { $required += 'ray.h' }
    $missing = @($required | Where-Object { -not (Test-Path -LiteralPath (Join-Path $src $_) -PathType Leaf) })
    if ($missing.Count -gt 0) {
        Write-Host ('[NOT READY] Missing source headers: ' + ($missing -join ', '))
        Write-Host ('Create your implementation in: ' + $src)
        Write-Host 'Start with: .\tests\run_stage2.ps1 -Suite basic'
        exit 2
    }

    if (-not $Compiler) {
        $found = Get-Command 'g++' -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($found) { $Compiler = $found.Source }
        elseif (Test-Path -LiteralPath 'C:\Program Files\Mingw\bin\g++.exe') {
            $Compiler = 'C:\Program Files\Mingw\bin\g++.exe'
        } else {
            throw 'g++ not found. Pass -Compiler with its full path.'
        }
    }

    New-Item -ItemType Directory -Force -Path $output | Out-Null
    $failedSuites = 0
    foreach ($test in $selected) {
        Write-Host "`n=== $test ==="
        # A fresh executable name means an old passing build can never be run by mistake.
        $exe = Join-Path $output ($test + '-' + [Guid]::NewGuid().ToString('N').Substring(0, 8) + '.exe')
        $sources = @((Join-Path $PSScriptRoot ($test + '.cpp')))
        $vec3Impl = Join-Path $src 'vec3.cpp'
        $rayImpl = Join-Path $src 'ray.cpp'
        if (Test-Path -LiteralPath $vec3Impl -PathType Leaf) { $sources += $vec3Impl }
        if ($test -eq 'ray_tests' -and (Test-Path -LiteralPath $rayImpl -PathType Leaf)) { $sources += $rayImpl }
        & $Compiler '-std=c++11' '-Wall' '-Wextra' '-pedantic' '-I' $src @sources '-o' $exe
        if ($LASTEXITCODE -ne 0) {
            Write-Host '[COMPILE ERROR] Fix the compiler errors above. Tests did not run.'
            $failedSuites++
            continue
        }
        & $exe
        if ($LASTEXITCODE -ne 0) { $failedSuites++ }
    }

    if ($failedSuites -gt 0) {
        Write-Host "`n[FAILED] $failedSuites suite(s) failed to compile or run."
        exit 1
    }
    Write-Host "`n[PASS] All selected suites passed."
    exit 0
} catch {
    Write-Host ('[ERROR] ' + $_.Exception.Message)
    exit 2
}
