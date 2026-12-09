# cba_report.ps1 [-NoPch] [-Preset release] [-OutDir <dir>] [-Open]
# A timed full rebuild of this checkout (CMake + Ninja, the preset's settings in a folder of its own: build/cba/obj-
# <preset>) with clang -ftime-trace, then ClangBuildAnalyzer: writes build/cba/<date_time>/ (gitignored): trace.cba
# (raw), analyze.txt (full --analyze), cpu.txt, report.md (wall time, compile CPU-s, top files by frontend/backend, top
# headers, templates, functions, and the delta against the previous run in build/cba). -NoPch configures QVR_PCH=OFF
# (no precompiled headers). No kit CPU pool, no ccache.
# ClangBuildAnalyzer: $env:QVR_CBA, else C:\OHWorkspace\tools\ClangBuildAnalyzer\build\Release\ClangBuildAnalyzer.exe.
# Parsing is in Misc/quakevr/includes/ (cpu_sum.py, top_headers.py, cba_report.py), shared with profile_build.sh.
param([switch]$NoPch, [string]$Preset = "release", [string]$OutDir = "", [switch]$Open)
# PS 5.1 wraps a native command's stderr lines in ErrorRecords; with Stop, the first warning cmake prints (a CMake
# Deprecation Warning, say) kills the script mid-configure. Every call's exit code is checked below, and the throws
# are explicit, so Continue keeps the failure behaviour without the stderr trap.
$ErrorActionPreference = "Continue"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$inc = Join-Path $PSScriptRoot "includes"
$cba = if ($env:QVR_CBA) { $env:QVR_CBA } else { "C:\OHWorkspace\tools\ClangBuildAnalyzer\build\Release\ClangBuildAnalyzer.exe" }
if (-not (Test-Path $cba)) { throw "ClangBuildAnalyzer not found at $cba (set `$env:QVR_CBA to its ClangBuildAnalyzer.exe)" }
$cmake = & python (Join-Path $PSScriptRoot "qvr_paths.py") cmake
if ($LASTEXITCODE -ne 0 -or -not $cmake) { throw "no CMake (Misc/quakevr/qvr_paths.py cmake)" }
$base = if ($OutDir) { $OutDir } else { Join-Path $root "build\cba" }
$run = Join-Path $base (Get-Date -Format "yyyy-MM-dd_HHmmss")
New-Item -ItemType Directory -Force "$run" | Out-Null
$extra = @(); if ($NoPch) { $extra += "-DQVR_PCH=OFF" }
# The trace flags go on the command line, not through _CL_: with this LLVM under ninja, clang-cl reads _CL_ and takes
# its tokens for input files ("no such file or directory: '/clang:-ftime-trace'"), while a direct clang-cl call applies
# them fine; inline /clang: flags work everywhere. The defines repeat CMake's MSVC-like defaults (the cache's values).
$extra += "-DCMAKE_CXX_FLAGS=/DWIN32 /D_WINDOWS /W3 /GR /EHsc /clang:-ftime-trace /clang:-ftime-trace-granularity=500"
$extra += "-DCMAKE_C_FLAGS=/DWIN32 /D_WINDOWS /W3 /clang:-ftime-trace /clang:-ftime-trace-granularity=500"
$obj = Join-Path $base ("obj-$Preset" + $(if ($NoPch) { "-nopch" } else { "" }))
Push-Location $root
try { & $cmake --preset $Preset -B $obj @extra *> (Join-Path $run "configure.log") } finally { Pop-Location }
if ($LASTEXITCODE -ne 0) { throw "configure failed, see $run\configure.log" }
$env:QVR_STABLE_DATE = "1"
$since = [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()
$sw = [Diagnostics.Stopwatch]::StartNew()
& $cmake --build $obj --clean-first *> (Join-Path $run "build.log")
$rc = $LASTEXITCODE
$wall = [math]::Round($sw.Elapsed.TotalSeconds, 1)
$env:_CL_ = $null
if ($rc -ne 0) { Get-Content (Join-Path $run "build.log") | Select-String " error |FAILED" | Select-Object -First 5; throw "build failed (rc=$rc), see $run\build.log" }
python (Join-Path $inc "cpu_sum.py") $obj $since (Join-Path $run "traces") | Set-Content -Encoding utf8 (Join-Path $run "cpu.txt")
& $cba --all (Join-Path $run "traces") (Join-Path $run "trace.cba") | Out-Null
& $cba --analyze (Join-Path $run "trace.cba") | Set-Content -Encoding utf8 (Join-Path $run "analyze.txt")
python (Join-Path $inc "cba_report.py") $run --wall $wall --args "$Preset $($extra -join ' ')"
"wall ${wall}s; report: $run\report.md"
if ($Open) { Invoke-Item (Join-Path $run "report.md") }
