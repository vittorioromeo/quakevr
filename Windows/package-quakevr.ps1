# Packages Quake VR into dist\QuakeVR (and dist\QuakeVR.zip): the engine from a ReleaseLTO x64
# build, its DLLs, and the quakevr game folder with freshly compiled progs (and the relighting
# scripts in quakevr\tools; never the relit id maps). Copy the contents of
# dist\QuakeVR into a Quake folder (the one with id1) and run QuakeVR.bat.
#
#   Windows\package-quakevr.ps1 [-Build] [-Fteqcc <path to fteqcc64.exe>] [-DryRun] [-Root <checkout>]
#                                [-Dist <folder>] [-NoZip] [-Version <text>]
#
# -Build builds ironwail.sln (Release|x64) first; FTEQCC (or -Fteqcc, or fteqcc64 on PATH)
# compiles QC\progs.src. -DryRun builds, compiles, copies and writes nothing: it prints the
# package's file list, one path per line. -Root packages (or lists) another checkout.
# -Dist writes the package folder there instead of dist\QuakeVR (the zip beside it, as <Dist>.zip), -NoZip skips
# the zip, and -Version is manifest.json's version (default: the build's own, write-package-manifest.ps1):
# Misc\release\make_release.ps1 uses all three.
#
# The game folder is an allowlist: the files git tracks under quakevr\ (less the development
# data in $devOnly) plus the build outputs in $generated. Nothing untracked ever ships: custom
# maps, mod folders, saves, configs, screenshots, notes, caches and test dumps stay out however
# they got into the folder. Tracked binaries ship the same way: quakevr\xr_layers is Khronos' OpenXR core validation
# layer (loaded in diagnostics mode only; its LICENSE.txt and NOTICE.txt beside it).

param(
    [switch]$Build,
    [string]$Fteqcc = $env:FTEQCC,
    [switch]$DryRun,
    [string]$Root = "",
    [string]$Dist = "",
    [switch]$NoZip,
    [string]$Version = "",
    # The QC tests (QC/vr_macros.qc, QVR_TESTS) are left out of the shipped game code (fteqcc -DQVR_NO_TESTS) unless
    # this is given. The C++ build (the default): the exe carries the game code, built from that flavour (a release
    # build's /p:QvrReleaseVersion, or /p:QvrQcNoTests=1: checked below), no progs.dat shipped. -Interpreter: the
    # interpreter build's package (/p:QvrQcCpp=0), with a progs.dat compiled here; either way the checkout's
    # quakevr\progs.dat is the development flavour again afterwards.
    [switch]$WithTests,
    [switch]$Interpreter
)

$ErrorActionPreference = "Stop"
$root = if ($Root) { (Resolve-Path $Root).Path } else { Split-Path -Parent $PSScriptRoot }
# The ThinLTO build (ReleaseLTO; Release is the quicker-to-build dev configuration).
$bin = Join-Path $root "Windows\VisualStudio\Build-ironwail\bin\x64\ReleaseLTO"
$dist = if ($Dist) { [System.IO.Path]::GetFullPath($Dist) } else { Join-Path $root "dist\QuakeVR" }

if ($Build -and -not $DryRun) {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    $msbuild = & $vswhere -latest -requires Microsoft.Component.MSBuild -find "MSBuild\**\Bin\MSBuild.exe" | Select-Object -First 1
    & $msbuild (Join-Path $root "Windows\VisualStudio\ironwail.sln") -p:Configuration=ReleaseLTO -p:Platform=x64 -m -v:m -nologo
    if ($LASTEXITCODE -ne 0) { throw "build failed" }
}

if (-not $Fteqcc) { $Fteqcc = "fteqcc64" }
if (-not $DryRun) {
    Push-Location (Join-Path $root "QC")
    try {
        # fteqcc prints its banner on stderr, which PowerShell would turn into an error.
        $ErrorActionPreference = "Continue"
        if ($Interpreter) {
            [string[]]$qcDefs = @()
            if (-not $WithTests) { $qcDefs = @("-DQVR_NO_TESTS") }
            & $Fteqcc @qcDefs -O3 -Fautoproto -Olo -Fiffloat -Fifvector -Fvectorlogic -Flo -Fsubscope -Wall -Wextra -Wno-F209 -Wno-F208 2>&1 | Out-Null
            $qcResult = $LASTEXITCODE
            $ErrorActionPreference = "Stop"
            if ($qcResult -ne 0) { throw "QC compilation failed" }
        }
        $ErrorActionPreference = "Stop"
        # TrenchBroom's entity definitions must cover every spawn function (docs/vr-port/MAPPING.md).
        if (Get-Command python -ErrorAction SilentlyContinue) {
            & python (Join-Path $root "Misc\trenchbroom\fgdgen.py") --check
            if ($LASTEXITCODE -ne 0) { throw "Misc\trenchbroom\quakevr.fgd is out of date with the QuakeC" }
        }
    } finally {
        Pop-Location
    }
}

# The game folder's files, relative to quakevr\ with forward slashes: what git tracks, less the
# development data, plus the build's outputs.
$game = Join-Path $root "quakevr"
# Tracked but for development only: git's own file, and the motion recorder's verdicts for the
# author's archived melee takes (docs/vr-port/MOTIONS.md).
$devOnly = @(".gitignore", "motions/*")
# Made by the build, not tracked: the compiled QuakeC (the interpreter build's; the C++ build's is in the exe).
$generated = if ($Interpreter) { @("progs.dat") } else { @() }
$tracked = & git -C $root -c core.quotepath=off ls-files -z -- quakevr
if ($LASTEXITCODE -ne 0) { throw "git ls-files failed in $root (packaging needs a git checkout)" }
$gameFiles = New-Object System.Collections.Generic.List[string]
foreach ($path in ($tracked -split "`0")) {
    if (-not $path) { continue }
    $rel = $path.Substring("quakevr/".Length)
    if ($devOnly | Where-Object { $rel -like $_ }) { continue }
    if (-not (Test-Path -LiteralPath (Join-Path $game $rel) -PathType Leaf)) { throw "tracked file missing from the working tree: quakevr/$rel" }
    $gameFiles.Add($rel)
}
foreach ($rel in $generated) {
    if (-not $DryRun -and -not (Test-Path -LiteralPath (Join-Path $game $rel) -PathType Leaf)) { throw "build output missing: quakevr/$rel" }
    $gameFiles.Add($rel)
}
$modified = & git -C $root --no-optional-locks status --porcelain --untracked-files=no -- quakevr
if ($modified) { Write-Warning "tracked game files differ from the commit; their working-tree content ships:`n$($modified -join "`n")" }

# Engine: the build's executable, its DLLs and ironwail.pak, and the exe's full .pdb: a player's crash report
# (quakevr\crash\<date>_<time>.txt) names the functions on the stack only with it beside the exe, and its .dmp opens in a
# debugger with it. The build names itself (VR_BuildVersion: the console, the VR Settings page, the report).
$engineFiles = @(Get-ChildItem $bin -File -ErrorAction SilentlyContinue | Where-Object { $_.Extension -in ".exe", ".dll", ".pak" -or $_.Name -eq "ironwail.pdb" })
$toolFiles = @("relight_maps.py", "vis_maps.py", "quakepak.py", "quakeimage.py", "relight_probe.py")
# ericw-tools' light (below): Quake VR's fork, committed in Tools\ericw-tools (its README.md: source, patches,
# hashes), or QVR_ERICW_TOOLS (a folder laid out the same: an extracted ericw-tools Windows zip).
$ericw = if ($env:QVR_ERICW_TOOLS) { $env:QVR_ERICW_TOOLS } else { Join-Path $root "Tools\ericw-tools" }
$ericwFiles = @("light.exe", "embree4.dll", "tbb12.dll", "tbbmalloc.dll", "gpl_v3.txt", "LICENSE-embree.txt", "README.md")
$haveEricw = Test-Path (Join-Path $ericw "light.exe")
# The licences of the libraries linked into the engine whose licences ask for their notice beside a binary (BSD-3: Opus
# and RNNoise, voice chat; MIT or public domain: stb_vorbis, the fake-Android mode's Ogg decoder; docs/vr-port/CREDITS.md),
# as licenses/<name>.txt.
$licenseFiles = [ordered]@{ "opus.txt" = "Quake\vr\external\opus\COPYING"; "rnnoise.txt" = "Quake\vr\external\rnnoise\COPYING"
    "stb_vorbis.txt" = "Quake\vr\external\stb_vorbis\LICENSE" }

if ($DryRun) {
    $engineFiles | ForEach-Object { $_.Name }
    $gameFiles | ForEach-Object { "quakevr/$_" }
    $toolFiles | ForEach-Object { "quakevr/tools/$_" }
    if ($haveEricw) { $ericwFiles + "NOTICE.txt" | ForEach-Object { "quakevr/tools/ericw-tools/$_" } }
    $licenseFiles.Keys | ForEach-Object { "licenses/$_" }
    "QuakeVR.bat"
    "README-QuakeVR.txt"
    "manifest.json"
    return
}

if (Test-Path $dist) { Remove-Item -Recurse -Force $dist }
New-Item -ItemType Directory -Force $dist | Out-Null

# Engine.
if (-not ($engineFiles | Where-Object { $_.Name -eq "ironwail.exe" })) { throw "no Release build in $bin (use -Build)" }
if (-not ($engineFiles | Where-Object { $_.Name -eq "ironwail.pdb" })) { throw "no ironwail.pdb in ${bin}: crash reports would have no function names" }
# The C++ build's exe carries the game code (the built-in progs image's flavour string, qc_image.py): the flavour asked
# for, as no progs.dat ships beside it.
if (-not $Interpreter) {
    $exeText = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Join-Path $bin "ironwail.exe")))
    $want = if ($WithTests) { "qvr-qc-flavour:tests" } else { "qvr-qc-flavour:release" }
    if (-not $exeText.Contains("qvr-qc-flavour:")) { throw "ironwail.exe has no game code built in (an interpreter build, /p:QvrQcCpp=0: package it with -Interpreter)" }
    if (-not $exeText.Contains($want)) { throw "ironwail.exe's built-in game code is not the $($want.Split(':')[1]) flavour (build with /p:QvrQcNoTests=1 or /p:QvrReleaseVersion, or package -WithTests)" }
}
foreach ($f in $engineFiles) { Copy-Item $f.FullName $dist }

# Game folder: the allowlist above.
foreach ($rel in $gameFiles) {
    $target = Join-Path (Join-Path $dist "quakevr") $rel
    New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
    Copy-Item -LiteralPath (Join-Path $game $rel) $target
}

# The progs.dat just shipped has no tests (unless -WithTests): the checkout gets its development progs.dat back (the
# engine build's QvrCompileQC skips a progs.dat newer than the QC, so the release flavour would stay for the author).
if ($Interpreter -and -not $WithTests) {
    Push-Location (Join-Path $root "QC")
    try {
        $ErrorActionPreference = "Continue"
        & $Fteqcc -O3 -Fautoproto -Olo -Fiffloat -Fifvector -Fvectorlogic -Flo -Fsubscope -Wall -Wextra -Wno-F209 -Wno-F208 2>&1 | Out-Null
        $qcResult = $LASTEXITCODE
        $ErrorActionPreference = "Stop"
        if ($qcResult -ne 0) { throw "QC compilation (development flavour, restoring progs.dat) failed" }
    } finally {
        Pop-Location
    }
}

# The libraries' licences (above).
$licenses = Join-Path $dist "licenses"
New-Item -ItemType Directory -Force $licenses | Out-Null
foreach ($name in $licenseFiles.Keys) {
    Copy-Item (Join-Path $root $licenseFiles[$name]) (Join-Path $licenses $name)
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
# (2.0.0-alpha11-qvr1: -bounceextra, about twice as fast with bounced light), shipped unchanged from Tools\ericw-tools
# with its licence texts, its README and a notice saying where its source is; the release notes link ericw-tools-2.0.0-alpha11-qvr1-src.zip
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

Set-Content -Encoding ascii (Join-Path $dist "QuakeVR.bat") "@echo off`r`nstart `"`" `"%~dp0ironwail.exe`" -game quakevr %*`r`n"

Set-Content -Encoding ascii (Join-Path $dist "README-QuakeVR.txt") @"
Quake VR (Ironwail + OpenXR)

Installed with QuakeVR-Setup.exe? Start Quake VR from the shortcut it made (Start menu or desktop):
it tells the game where Quake is. The steps below are for the zip.

1. Copy everything here into your Quake folder (the one containing id1). Scourge of Armagon
   (hipnotic) and Dissolution of Eternity (rogue) are used automatically if installed.
2. Start your OpenXR runtime (SteamVR, Oculus, Virtual Desktop...) and put the headset on.
3. Run QuakeVR.bat (or ironwail.exe: a shortcut of your own to it works too; mods go after it
   as -game <mod>).

If the game crashes, it writes a crash report in quakevr\crash (a .txt and a .dmp; its message
names them): please attach both to the bug report, with the build named at the bottom of VR Settings
(ironwail.pdb, beside the exe, is what lets the report name the functions; keep it there).

Options > VR Settings has the comfort, body, weapon and display settings. The controller
buttons are ordinary keys (RTRIGGER, LSHOULDER, ABUTTON...) that can be rebound in
Options > Key Setup or with "bind" in the console. "vr_enabled 0" plays on the monitor.

Optional: relit maps and see-through water. id Software's maps can't be distributed, so
you relight your own copy once, with quakevr\tools\relight_maps.py (Python 3) and
ericw-tools. The steps are in docs/RELIGHTING.md in the Quake VR repository.
"@

# Every file's size and SHA-256, for the installer (Installer/; it refuses a package whose files do not match).
& (Join-Path $PSScriptRoot "write-package-manifest.ps1") -Dir $dist -Version $Version

if ($NoZip) { "Packaged $dist"; return }
$zip = "$dist.zip"
if (Test-Path $zip) { Remove-Item $zip }
Compress-Archive -Path (Join-Path $dist "*") -DestinationPath $zip
"Packaged $dist and $zip"
