# The Tracy build (docs/vr-port/TRACY.md): CMake + Ninja, the preset release-tracy (ThinLTO + Tracy's client) into its
# own folder, build\win-release-tracy (Misc/quakevr/qvr_paths.py); the other presets' outputs are untouched.
# -CallstackDepth N (zones' call stacks) and -SystemTracing (sampling, context switches: needs admin) configure it with
# those values (QVR_TRACY_CALLSTACK, QVR_TRACY_SYSTEM_TRACING); without them it goes back to the defaults (0, off).
# The preset release-tracyfull has both (depth 8, system tracing) without ThinLTO: qvr build release-tracyfull.
param([ValidateRange(0, 32)][int]$CallstackDepth = 0, [switch]$SystemTracing)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
New-Item -ItemType Directory -Force (Join-Path $repo 'scratch') | Out-Null
$log = Join-Path $repo 'scratch/build_tracy.log'
$tracing = if ($SystemTracing) { 'ON' } else { 'OFF' }
# (Windows PowerShell 5.1 turns a native command's stderr line, such as CMake's deprecation warning, into an error
# record that 'Stop' throws on: the build's own exit code decides instead)
$ErrorActionPreference = 'Continue'
& python (Join-Path $repo 'Misc/quakevr/qvr_paths.py') build release-tracy "-DQVR_TRACY_CALLSTACK=$CallstackDepth" "-DQVR_TRACY_SYSTEM_TRACING=$tracing" *> $log
$buildExit = $LASTEXITCODE
$ErrorActionPreference = 'Stop'
Get-Content $log | Select-String ' error |warning:|BUILD FAILED' | Select-Object -First 20
if ($buildExit -ne 0) { throw "Tracy build failed ($buildExit), see $log" }
Write-Output 'built release-tracy: build/win-release-tracy/ironwail.exe'
