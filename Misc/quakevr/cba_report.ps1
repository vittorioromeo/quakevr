# cba_report.ps1 [-NoPch] [-Configuration Release] [-OutDir <dir>] [-Open]
# A timed full rebuild of this checkout's ironwail.sln with clang -ftime-trace, then ClangBuildAnalyzer: writes
# build/cba/<date_time>/ (gitignored): trace.cba (raw), analyze.txt (full --analyze), cpu.txt, report.md (wall time,
# compile CPU-s, top files by frontend/backend, top headers, templates, functions, and the delta against the previous
# run in build/cba). -NoPch passes -p:QvrNoPch=1 (no precompiled headers). No kit CPU pool, no ccache.
# ClangBuildAnalyzer: $env:QVR_CBA, else C:\OHWorkspace\tools\ClangBuildAnalyzer\build\Release\ClangBuildAnalyzer.exe.
# Parsing is in Misc/quakevr/includes/ (cpu_sum.py, top_headers.py, cba_report.py), shared with profile_build.sh.
param([switch]$NoPch, [string]$Configuration = "Release", [string]$OutDir = "", [switch]$Open)
$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$inc = Join-Path $PSScriptRoot "includes"
$cba = if ($env:QVR_CBA) { $env:QVR_CBA } else { "C:\OHWorkspace\tools\ClangBuildAnalyzer\build\Release\ClangBuildAnalyzer.exe" }
if (-not (Test-Path $cba)) { throw "ClangBuildAnalyzer not found at $cba (set `$env:QVR_CBA to its ClangBuildAnalyzer.exe)" }
$msb = "F:\VS2026\MSBuild\Current\Bin\MSBuild.exe"
if (-not (Test-Path $msb)) {
    $vw = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    $msb = if (Test-Path $vw) { & $vw -latest -find "MSBuild\**\Bin\MSBuild.exe" | Select-Object -First 1 } else { "" }
    if (-not $msb) { throw "MSBuild.exe not found (expected F:\VS2026\MSBuild\Current\Bin\MSBuild.exe)" }
}
$base = if ($OutDir) { $OutDir } else { Join-Path $root "build\cba" }
$run = Join-Path $base (Get-Date -Format "yyyy-MM-dd_HHmmss")
New-Item -ItemType Directory -Force "$run" | Out-Null
$extra = @(); if ($NoPch) { $extra += "-p:QvrNoPch=1" }
$env:_CL_ = "/clang:-ftime-trace /clang:-ftime-trace-granularity=500"
$since = [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()
$sw = [Diagnostics.Stopwatch]::StartNew()
& $msb (Join-Path $root "Windows\VisualStudio\ironwail.sln") -t:Rebuild "-p:Configuration=$Configuration" -p:Platform=x64 -p:QvrStableDate=1 `
    -m -nr:false -nologo -v:m @extra *> (Join-Path $run "build.log")
$rc = $LASTEXITCODE
$wall = [math]::Round($sw.Elapsed.TotalSeconds, 1)
$env:_CL_ = $null
if ($rc -ne 0) { Get-Content (Join-Path $run "build.log") | Select-String " error " | Select-Object -First 5; throw "build failed (rc=$rc), see $run\build.log" }
python (Join-Path $inc "cpu_sum.py") $root $since (Join-Path $run "traces") | Set-Content -Encoding utf8 (Join-Path $run "cpu.txt")
& $cba --all (Join-Path $run "traces") (Join-Path $run "trace.cba") | Out-Null
& $cba --analyze (Join-Path $run "trace.cba") | Set-Content -Encoding utf8 (Join-Path $run "analyze.txt")
python (Join-Path $inc "cba_report.py") $run --wall $wall --args "$Configuration $($extra -join ' ')"
"wall ${wall}s; report: $run\report.md"
if ($Open) { Invoke-Item (Join-Path $run "report.md") }
