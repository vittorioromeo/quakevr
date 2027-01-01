# Packages Quake VR into dist\QuakeVR (and dist\QuakeVR.zip): the engine from the CMake preset release-dist (ThinLTO,
# QVR_RELEASE, its game code built in without the tests: Quake/game; build\win-release-dist, Misc\quakevr\qvr_paths.py),
# its DLLs, and the quakevr game folder (and the relighting scripts in quakevr\tools; never the relit id maps). Copy the
# contents of dist\QuakeVR into a Quake folder (the one with id1) and run QuakeVR.bat.
#
#   Windows\package-quakevr.ps1 [-Build] [-DryRun] [-Root <checkout>]
#                                [-Dist <folder>] [-NoZip] [-Version <text>]
#
# -Build builds that preset first (CMake + Ninja; -WithTests: release-lto, the tests built in). -DryRun builds, copies and writes nothing: it prints the
# package's file list, one path per line. -Root packages (or lists) another checkout.
# -Dist writes the package folder there instead of dist\QuakeVR (the zip beside it, as <Dist>.zip), -NoZip skips
# the zip, and -Version is manifest.json's version (default: the build's own, write-package-manifest.ps1):
# Misc\release\make_release.ps1 uses all three.
#
# The game folder is an allowlist: the files git tracks under quakevr\, less those that
# Misc\release\not_shipped.txt names. Nothing untracked ever ships: custom
# maps, mod folders, saves, configs, screenshots, notes, caches and test dumps stay out however
# they got into the folder. Tracked binaries ship the same way: quakevr\xr_layers is Khronos' OpenXR core validation
# layer (loaded in diagnostics mode only; its LICENSE.txt and NOTICE.txt beside it).

param(
    [switch]$Build,
    [switch]$DryRun,
    [string]$Root = "",
    [string]$Dist = "",
    [switch]$NoZip,
    [string]$Version = "",
    # The tests (Quake/game, QVR_TESTS) are left out of the shipped game code (its release flavour, QVR_NO_TESTS: the
    # preset release-dist; checked below) unless this is given (then the preset release-lto, the tests built in).
    [switch]$WithTests,
    # Leave out our DLSS module qvr_dlss.dll (shipped by default since his decision of 2026-12-01; see $dlssNever below).
    [switch]$NoDlssModule,
    # The engine's folder (default: the preset's build folder above); Misc/quakevr/package_dlss_test.sh lists another.
    [string]$Bin = ""
)

$ErrorActionPreference = "Stop"
$root = if ($Root) { (Resolve-Path $Root).Path } else { Split-Path -Parent $PSScriptRoot }
# The release package's build (ThinLTO; the preset release is the quicker-to-build development one).
$preset = if ($WithTests) { "release-lto" } else { "release-dist" }
$paths = Join-Path $root "Misc\quakevr\qvr_paths.py"
$bin = if ($Bin) { (Resolve-Path $Bin).Path } else { "$(& python $paths bindir $preset)".Trim() }
if (-not $bin) { throw "no build folder for the preset $preset (python Misc\quakevr\qvr_paths.py bindir $preset)" }
$dist = if ($Dist) { [System.IO.Path]::GetFullPath($Dist) } else { Join-Path $root "dist\QuakeVR" }

if ($Build -and -not $DryRun) {
    & python $paths build $preset
    if ($LASTEXITCODE -ne 0) { throw "build failed (preset $preset)" }
}

if (-not $DryRun) {
    # TrenchBroom's entity definitions must cover every spawn function (docs/vr-port/MAPPING.md).
    if (Get-Command python -ErrorAction SilentlyContinue) {
        & python (Join-Path $root "Misc\trenchbroom\fgdgen.py") --check
        if ($LASTEXITCODE -ne 0) { throw "Misc\trenchbroom\quakevr.fgd is out of date with the game code" }
    }
}

# The game folder's files, relative to quakevr\ with forward slashes: what git tracks, less what
# Misc\release\not_shipped.txt names (git's ignore patterns; it says why each stays out).
$game = Join-Path $root "quakevr"
$tracked = & git -C $root -c core.quotepath=off ls-files -z -- quakevr
if ($LASTEXITCODE -ne 0) { throw "git ls-files failed in $root (packaging needs a git checkout)" }
$listed = & git -C $root -c core.quotepath=off ls-files -z -ci -X Misc/release/not_shipped.txt -- quakevr
if ($LASTEXITCODE -ne 0 -or -not $listed) { throw "Misc\release\not_shipped.txt in $root is missing or names no tracked file" }
$notShipped = [System.Collections.Generic.HashSet[string]]::new([string[]]($listed -split "`0"))
$gameFiles = New-Object System.Collections.Generic.List[string]
foreach ($path in ($tracked -split "`0")) {
    if (-not $path -or $notShipped.Contains($path)) { continue }
    $rel = $path.Substring("quakevr/".Length)
    if (-not (Test-Path -LiteralPath (Join-Path $game $rel) -PathType Leaf)) { throw "tracked file missing from the working tree: quakevr/$rel" }
    $gameFiles.Add($rel)
}
$modified = & git -C $root --no-optional-locks status --porcelain --untracked-files=no -- quakevr
if ($modified) { Write-Warning "tracked game files differ from the commit; their working-tree content ships:`n$($modified -join "`n")" }

# Engine: the build's executable, its DLLs and ironwail.pak, and the exe's full .pdb: a player's crash report
# (quakevr\crash\<date>_<time>.txt) names the functions on the stack only with it beside the exe, and its .dmp opens in a
# debugger with it. The build names itself (VR_BuildVersion: the console, the VR Settings page, the report).
# DLSS (TEMPORAL.md 9a.3 and section 12 question 9; his decision 2026-12-01: "Fetched by the installer, optionally"):
# our module qvr_dlss.dll (only our MIT code since dlssgpl, TEMPORAL.md 3.3: no NVIDIA library linked; it loads the
# driver's NGX core at run time) ships beside the exe, with licenses/nvidia-dlss.txt (a notice: where NVIDIA's runtime
# comes from, and the trademarks); NVIDIA's nvngx_dlss*.dll never does (a machine with the SDK may have them in $bin):
# Setup's optional "NVIDIA DLSS" component downloads nvngx_dlss.dll from NVIDIA's GitHub (Installer/README.md).
$dlssNever = @("nvngx_dlss.dll", "nvngx_dlssd.dll", "nvngx_dlssg.dll", "qvr_dlss.lib", "qvr_dlss.pdb", "qvr_dlss.exp")
if ($NoDlssModule) { $dlssNever += "qvr_dlss.dll" }
# The DLLs the engine uses, by name: an older build's DLLs stay in the build folder (nothing takes them away), and must
# not ship. A new one is added here and in docs/vr-port/INSTALLER.md.
$engineDlls = @("SDL2.dll", "openxr_loader.dll", "phonon.dll", "qvr_dlss.dll", "qvr_doom.dll")
$engineFiles = @(Get-ChildItem $bin -File -ErrorAction SilentlyContinue | Where-Object { ($_.Extension -in ".exe", ".pak" -or $_.Name -in $engineDlls -or $_.Name -eq "ironwail.pdb") -and $_.Name -notin $dlssNever -and $_.Name -notlike "nvngx_*" })
$haveDlssModule = [bool]($engineFiles | Where-Object { $_.Name -eq "qvr_dlss.dll" })
$toolFiles = @("relight_maps.py", "vis_maps.py", "quakepak.py", "quakeimage.py", "relight_probe.py")
# ericw-tools' light (below): Quake VR's fork, committed in Tools\ericw-tools (its README.md: source, patches,
# hashes), or QVR_ERICW_TOOLS (a folder laid out the same: an extracted ericw-tools Windows zip).
$ericw = if ($env:QVR_ERICW_TOOLS) { $env:QVR_ERICW_TOOLS } else { Join-Path $root "Tools\ericw-tools" }
$ericwFiles = @("light.exe", "embree4.dll", "tbb12.dll", "tbbmalloc.dll", "gpl_v3.txt", "LICENSE-embree.txt", "README.md")
$haveEricw = Test-Path (Join-Path $ericw "light.exe")
# The licences of the libraries linked into the engine whose licences ask for their notice beside a binary (BSD-3: Opus
# and RNNoise, voice chat; curl's own, MIT-like: downloads; Xiph's, BSD-like: FLAC; the LGPL 2.1: mpg123, MP3; BSD-3: libogg and opusfile, Opus music; MIT (in its README): libxmp-lite, tracker music; MIT or public domain: stb_vorbis, the fake-Android mode's Ogg decoder; docs/vr-port/CREDITS.md),
# as licenses/<name>.txt.
$licenseFiles = [ordered]@{ "opus.txt" = "Quake\vr\external\opus\COPYING"; "rnnoise.txt" = "Quake\vr\external\rnnoise\COPYING"
    "stb_vorbis.txt" = "Quake\vr\external\stb_vorbis\LICENSE"; "curl.txt" = "Quake\vr\external\curl\COPYING"
    "flac.txt" = "Quake\vr\external\flac\COPYING.Xiph"; "mpg123.txt" = "Quake\vr\external\mpg123\COPYING"
    "ogg.txt" = "Quake\vr\external\ogg\COPYING"; "opusfile.txt" = "Quake\vr\external\opusfile\COPYING"
    "libxmp-lite.txt" = "Quake\vr\external\libxmp-lite\README" }

if ($DryRun) {
    $engineFiles | ForEach-Object { $_.Name }
    $gameFiles | ForEach-Object { "quakevr/$_" }
    $toolFiles | ForEach-Object { "quakevr/tools/$_" }
    if ($haveEricw) { $ericwFiles + "NOTICE.txt" | ForEach-Object { "quakevr/tools/ericw-tools/$_" } }
    $licenseFiles.Keys | ForEach-Object { "licenses/$_" }
    if ($haveDlssModule) { "licenses/nvidia-dlss.txt" }
    "QuakeVR.bat"
    "QuakeVR Flat Screen.bat"
    "QuakeVR-VR.ico"
    "QuakeVR-Flat.ico"
    "README-QuakeVR.txt"
    "manifest.json"
    return
}

if (Test-Path $dist) { Remove-Item -Recurse -Force $dist }
New-Item -ItemType Directory -Force $dist | Out-Null

# Engine.
if (-not ($engineFiles | Where-Object { $_.Name -eq "ironwail.exe" })) { throw "no $preset build in $bin (use -Build)" }
if (-not ($engineFiles | Where-Object { $_.Name -eq "ironwail.pdb" })) { throw "no ironwail.pdb in ${bin}: crash reports would have no function names" }
# The exe carries the game code (game_image.cpp's flavour string): the flavour asked for.
$exeText = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Join-Path $bin "ironwail.exe")))
$want = if ($WithTests) { "qvr-qc-flavour:tests" } else { "qvr-qc-flavour:release" }
if (-not $exeText.Contains("qvr-qc-flavour:")) { throw "ironwail.exe has no game code built in" }
if (-not $exeText.Contains($want)) { throw "ironwail.exe's built-in game code is not the $($want.Split(':')[1]) flavour (the preset release-dist builds it: -Build; or package -WithTests)" }
foreach ($f in $engineFiles) { Copy-Item $f.FullName $dist }

# Game folder: the allowlist above.
foreach ($rel in $gameFiles) {
    $target = Join-Path (Join-Path $dist "quakevr") $rel
    New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
    Copy-Item -LiteralPath (Join-Path $game $rel) $target
}

# The libraries' licences (above).
$licenses = Join-Path $dist "licenses"
New-Item -ItemType Directory -Force $licenses | Out-Null
foreach ($name in $licenseFiles.Keys) {
    Copy-Item (Join-Path $root $licenseFiles[$name]) (Join-Path $licenses $name)
}
# The DLSS module's notice (above: NVIDIA's own DLL is never in the package). The module must be our code only: a
# stale build linked with NVIDIA's NGX library (before dlssgpl) carries its source paths, and never ships.
if ($haveDlssModule) {
    $modText = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Join-Path $bin "qvr_dlss.dll")))
    if ($modText.Contains("nvsdk_ngx_d3d12_lib") -or $modText.Contains("NGXCore not found")) { throw "qvr_dlss.dll in $bin has NVIDIA's NGX library linked in (an old build): rebuild it" }
    Set-Content -Encoding ascii (Join-Path $licenses "nvidia-dlss.txt") @"
qvr_dlss.dll: Quake VR's optional NVIDIA DLSS module (source: Quake/vr/dlss in the Quake VR repository, MIT licence:
Quake VR's own code, not the engine's GPL). It contains no NVIDIA code: it calls the NVIDIA NGX runtime that the NVIDIA
display driver installs, at run time. The game runs without it; it is loaded only when DLSS is chosen in flat-screen play.

NVIDIA's DLSS runtime, nvngx_dlss.dll, is not included: Quake VR's Setup downloads it from NVIDIA's GitHub when its
optional "NVIDIA DLSS" component is ticked (accepting NVIDIA's licence terms), or put it next to ironwail.exe yourself
from github.com/NVIDIA/DLSS (lib/Windows_x86_64/rel/nvngx_dlss.dll, release 310.9.16).

NVIDIA, the NVIDIA logo and DLSS are trademarks and/or registered trademarks of NVIDIA Corporation in the U.S. and
other countries.
"@
} elseif (-not $NoDlssModule) {
    Write-Warning "no qvr_dlss.dll in ${bin} (built by every x64 engine build: rebuild): the package has no DLSS"
}

# The relighting scripts (docs/RELIGHTING.md), so players can relight their own maps without the
# repository. From quakevr\tools, relight_maps.py's default output is <Quake>\quakevr\relit. Its texture rules
# (relight_textures.cfg) are game data, in quakevr itself, where the in-game relighting reads them too.
$tools = Join-Path $dist "quakevr\tools"
New-Item -ItemType Directory -Force $tools | Out-Null
foreach ($f in $toolFiles) {
    Copy-Item (Join-Path $root "Misc\quakevr\$f") $tools
}

# ericw-tools' light, for the in-game relighting (vr_relight.cpp, which looks in quakevr\tools\ericw-tools first):
# GPL-3, run as a separate program, never linked (docs/RELIGHTING.md, "ericw-tools' licence"). Quake VR's fork
# (2.0.0-alpha11-qvr2: -bounceextra, several times faster with bounced light), shipped unchanged from Tools\ericw-tools
# with its licence texts, its README and a notice saying where its source is; the release notes link ericw-tools-2.0.0-alpha11-qvr2-src.zip
# (the support release's: support_assets.json's ericw_source). QVR_ERICW_TOOLS: the extracted zip's folder.
if ($haveEricw) {
    # (the fork's light has its option's name in it; stock ericw-tools' still works, at the full cost of the bounce)
    if (-not (Select-String -LiteralPath (Join-Path $ericw "light.exe") -Pattern "bounceextra" -SimpleMatch -Quiet)) {
        Write-Warning "$ericw\light.exe is not Quake VR's ericw-tools fork (no -bounceextra): relighting with bounced light is about twice as slow"
    }
    $ericwDist = Join-Path $tools "ericw-tools"
    New-Item -ItemType Directory -Force $ericwDist | Out-Null
    foreach ($f in $ericwFiles) {
        Copy-Item (Join-Path $ericw $f) $ericwDist
    }
    Copy-Item (Join-Path $root "Misc\quakevr\ericw-tools-NOTICE.txt") (Join-Path $ericwDist "NOTICE.txt")
} else {
    Write-Warning "ericw-tools not found in $ericw (QVR_ERICW_TOOLS): the package has no light.exe, so the in-game relighting needs the player's own (vr_relight_tool)"
}

Set-Content -Encoding ascii (Join-Path $dist "QuakeVR.bat") "@echo off`r`nstart `"`" `"%~dp0ironwail.exe`" -game quakevr -vrmode %*`r`n"
Set-Content -Encoding ascii (Join-Path $dist "QuakeVR Flat Screen.bat") "@echo off`r`nstart `"`" `"%~dp0ironwail.exe`" -game quakevr -flatscreenmode %*`r`n"

# The shortcuts' icons (Misc/quakevr/make_mode_icons.py; Setup sets them).
Copy-Item (Join-Path $PSScriptRoot "QuakeVR-VR.ico"), (Join-Path $PSScriptRoot "QuakeVR-Flat.ico") $dist

Set-Content -Encoding ascii (Join-Path $dist "README-QuakeVR.txt") @"
Quake VR (Ironwail + OpenXR)

Installed with QuakeVR-Setup.exe? Start Quake VR from the shortcut it made (Start menu or desktop):
it tells the game where Quake is. The steps below are for the zip.

1. Copy everything here into your Quake folder (the one containing id1). Scourge of Armagon
   (hipnotic) and Dissolution of Eternity (rogue) are used automatically if installed.
2. In VR: connect your headset (SteamVR, Virtual Desktop, Link...), then run QuakeVR.bat.
   Without a headset: run "QuakeVR Flat Screen.bat".
3. Custom maps: the main menu's map browser downloads and plays them (a mod with its own
   progs.dat doesn't run). A shortcut of your own to ironwail.exe works too: with
   neither -vrmode nor -flatscreenmode on it, the game asks, and can remember your answer.

If the game crashes, it writes a crash report in quakevr\crash (a .txt and a .dmp; its message
names them): please attach both to the bug report, with the build named at the bottom of Options
(ironwail.pdb, beside the exe, is what lets the report name the functions; keep it there).

Options has the comfort, body, weapon and display settings. The controller
buttons are ordinary keys (RTRIGGER, LSHOULDER, ABUTTON...) that can be rebound in
Options > Locomotion and Controls > Controller Bindings or with "bind" in the console.

Optional: relit maps and see-through water. id Software's maps can't be distributed, so
you relight your own copy once, with quakevr\tools\relight_maps.py (Python 3) and
ericw-tools. The steps are in docs/RELIGHTING.md in the Quake VR repository.

Optional: NVIDIA DLSS for flat-screen play (RTX cards; Options > Display and Graphics >
Upscaling > DLSS). Quake VR can't include NVIDIA's DLSS file: QuakeVR-Setup.exe's optional
"NVIDIA DLSS" component downloads it from NVIDIA. With the zip, download nvngx_dlss.dll yourself
from NVIDIA's GitHub (github.com/NVIDIA/DLSS, release 310.9.16, lib/Windows_x86_64/rel/) and put
it next to ironwail.exe (licenses\nvidia-dlss.txt). Without it, Upscaling DLSS uses FSR.
"@

# Every file's size and SHA-256, for the installer (Installer/; it refuses a package whose files do not match).
& (Join-Path $PSScriptRoot "write-package-manifest.ps1") -Dir $dist -Version $Version

if ($NoZip) { "Packaged $dist"; return }
$zip = "$dist.zip"
if (Test-Path $zip) { Remove-Item $zip }
Compress-Archive -Path (Join-Path $dist "*") -DestinationPath $zip
"Packaged $dist and $zip"
