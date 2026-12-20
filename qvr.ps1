<#
.SYNOPSIS
Quake VR from the command line: build, run, or build and run any configuration with CMake + Ninja, no Visual Studio.

.DESCRIPTION
qvr.ps1 drives CMakePresets.json's Windows presets (release, debug, release-lto, release-tracy, release-tracyfull) with
Visual Studio's own CMake, Ninja and clang-cl, found by vswhere: a plain PowerShell (5.1 or 7) is enough, no developer
prompt, nothing to install beyond Visual Studio's "C++ Clang tools for Windows" (docs/vr-port/BUILD_SPEED.md,
"Command line (no Visual Studio)").

  qvr build   [config]                      build (configures on first use, and again when CMakePresets.json or the
                                            toolchain file changed; Ninja reconfigures by itself on a CMakeLists change)
  qvr run     [config] [-Flat|-VR] [-- args] run build/win-<config>/ironwail.exe as Visual Studio's debugger settings did
  qvr br      [config] [-Flat|-VR] [-- args] build, then run if the build succeeded
  qvr rebuild [config]                      clean, then build
  qvr clean   [config]                      remove the configuration's build outputs (Ninja's clean; stays configured)
  qvr configure [config] [-Fresh]           configure now (-Fresh: from scratch)
  qvr configs                               the configurations: built or not, which is the default
  qvr format  [-All] [-Fix] [files]         clang-format check of the changed first-party files (-All: every file in
                                            Misc/quakevr/clang_scope.txt; -Fix: format them in place)
  qvr tidy    [-All] [-Fix] [files]         clang-tidy of the changed first-party .c/.cpp files (and the headers in
                                            scope they include) against Misc/quakevr/clang_tidy_baseline.txt
  qvr mode    [flat|vr]                     show or set the default mode for run and br
  qvr default [config]                      show or set the default configuration (release unless set)
  qvr basedir [path]                        show or set the game folder (default: Steam's Quake folder)
  qvr compdb [config]                       compile_commands.json at the repository root for clangd (VS Code) and
                                            clang-tidy: every source file its own entry (the preset compdb: no unity
                                            groups, no precompiled header); with a config, that preset's own export.
                                            configure, build and rebuild refresh it too (QVR_COMPDB=0: not them)

A run: in the game folder, "-basedir <it> -game quakevr", -flatscreenmode in flat mode
(none in VR mode), the console log (-condebug into build/win-<config>/qconsole.log) streamed here until the game exits,
then its exit code (the script's own exit code too). Arguments after "--" go to the game as they are
(qvr run -- -window +map e1m1). The log lines are the script's output: qvr run | Select-String vr_ filters them.

-Headless runs the way the tests do: hidden window, no error dialogs, and in VR mode the mock headset
(+vr_backend mock): no headset needed.

Settings (build/qvr.json: per checkout, git-ignored): the default mode, the default configuration and the game folder.
The game folder: -BaseDir, else "qvr basedir", else QVR_BASEDIR, else Steam's Quake folder (from the registry).
QVR_CMAKE: a cmake.exe to use instead of Visual Studio's.

Shorter commands: dot-source Misc/quakevr/qvr_profile.ps1 in your $PROFILE (the qvr alias with tab completion of the
commands and configurations, and qb, qr, qbr).

.PARAMETER Command
build, run, br, rebuild, clean, configure, configs, compdb, mode, default, basedir, help.

.PARAMETER Config
A CMakePresets.json preset (tab completes). The default: "qvr default", else release. For mode: flat or vr; for
basedir: the folder.

.PARAMETER Flat
Run flat-screen (-flatscreenmode), whatever the default mode.

.PARAMETER VR
Run in VR (no -flatscreenmode), whatever the default mode.

.PARAMETER Headless
As the tests: hidden window, no error dialogs, the mock headset in VR mode.

.PARAMETER NoWait
Start the game and return at once (no log, no exit code).

.PARAMETER Fresh
configure: from scratch (cmake --fresh).

.PARAMETER BaseDir
The game folder for this run (the one with id1).

.PARAMETER Game
The game folder's mod (-game); quakevr by default.

.PARAMETER GameArgs
Everything after "--": passed to the game.

.EXAMPLE
qvr build
Builds the default configuration (release).

.EXAMPLE
qvr br release -Flat -- +map e1m1
Builds release, then runs it flat-screen on e1m1.

.EXAMPLE
qvr mode vr; qvr br
Makes VR the default mode, then builds and runs the default configuration in VR.

.EXAMPLE
qvr br release-tracy
Builds the Tracy configuration (ThinLTO) and runs it.

.EXAMPLE
qvr run debug -VR -Headless -- +map e1m1 +quit
The debug build in VR on the mock headset, hidden, quitting once e1m1 has loaded.
#>
[CmdletBinding(PositionalBinding = $false)]
param(
    [Parameter(Position = 0)]
    [ValidateSet('build', 'run', 'br', 'rebuild', 'clean', 'configure', 'configs', 'compdb', 'format', 'tidy', 'mode', 'default', 'basedir', 'help')]
    [string]$Command = 'help',

    [Parameter(Position = 1)]
    [ArgumentCompleter({
        param($commandName, $parameterName, $wordToComplete, $commandAst, $fakeBoundParameters)
        $cmd = $fakeBoundParameters['Command']
        if ($cmd -eq 'basedir') { return } # (the usual path completion)
        if ($cmd -eq 'mode') { $items = @('flat', 'vr') }
        else {
            $items = @('release', 'debug', 'release-lto', 'release-tracy', 'release-tracyfull')
            try {
                $c = Get-Command $commandName -ErrorAction Stop
                if ($c.CommandType -eq 'Alias') { $c = $c.ResolvedCommand }
                $presets = Join-Path (Split-Path -Parent $c.Source) 'CMakePresets.json'
                $items = @((Get-Content -Raw $presets | ConvertFrom-Json).configurePresets |
                    Where-Object { $_.name -notlike 'linux-*' } | ForEach-Object { $_.name })
            } catch {}
        }
        $items | Where-Object { $_ -like "$wordToComplete*" } |
            ForEach-Object { New-Object System.Management.Automation.CompletionResult $_, $_, 'ParameterValue', $_ }
    })]
    [string]$Config,

    [switch]$Flat,
    [switch]$VR,
    [switch]$Headless,
    [switch]$NoWait,
    [switch]$Fresh,
    [switch]$All,
    [switch]$Fix,
    [string]$BaseDir,
    [string]$Game = 'quakevr',

    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]]$GameArgs
)

Set-StrictMode -Version 2
$Root = $PSScriptRoot
$SettingsFile = Join-Path $Root 'build\qvr.json'

function Write-Qvr([string]$msg, [string]$color = 'Cyan') { Write-Host "qvr: $msg" -ForegroundColor $color }
function Stop-Qvr([string]$msg, [int]$code = 2) { Write-Host "qvr: $msg" -ForegroundColor Red; exit $code }

# --- settings (build/qvr.json) ---
function Read-Settings {
    $s = @{ mode = 'flat'; config = 'release'; basedir = '' }
    if (Test-Path $SettingsFile) {
        try {
            $j = Get-Content -Raw $SettingsFile | ConvertFrom-Json
            foreach ($k in @('mode', 'config', 'basedir')) {
                if ($j.PSObject.Properties[$k] -and $j.$k) { $s[$k] = [string]$j.$k }
            }
        } catch { Write-Qvr "ignoring an unreadable $SettingsFile ($_)" 'Yellow' }
    }
    return $s
}
function Save-Settings($s) {
    New-Item -ItemType Directory -Force (Split-Path -Parent $SettingsFile) | Out-Null
    (New-Object psobject -Property $s) | ConvertTo-Json | Set-Content -Encoding UTF8 $SettingsFile
}

# --- the presets (CMakePresets.json: the Windows ones) ---
function Get-Presets {
    $j = Get-Content -Raw (Join-Path $Root 'CMakePresets.json') | ConvertFrom-Json
    return @($j.configurePresets | Where-Object {
        $_.name -notlike 'linux-*' -and -not ($_.PSObject.Properties['hidden'] -and $_.hidden) })
}
function Resolve-Config([string]$name, $settings) {
    if (-not $name) { $name = $settings.config }
    $names = @(Get-Presets | ForEach-Object { $_.name })
    if ($names -notcontains $name) { Stop-Qvr "no configuration '$name' (CMakePresets.json has: $($names -join ', '))" }
    return $name
}
function Get-BinDir([string]$cfg) { return (Join-Path $Root "build\win-$cfg") } # (the presets' binaryDir)

# --- CMake: Visual Studio's (vswhere), else QVR_CMAKE, else the PATH's ---
function Find-CMake {
    if ($env:QVR_CMAKE -and (Test-Path $env:QVR_CMAKE)) { return $env:QVR_CMAKE }
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path $vswhere) {
        $vs = & $vswhere -latest -prerelease -products '*' -requires Microsoft.VisualStudio.Component.VC.Llvm.Clang -property installationPath
        foreach ($dir in @($vs)) {
            if (-not $dir) { continue }
            $c = Join-Path $dir 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
            if (Test-Path $c) { return $c }
        }
    }
    $c = Get-Command cmake.exe -ErrorAction SilentlyContinue
    if ($c) { return $c.Source }
    Stop-Qvr "no CMake: Visual Studio's (its C++ CMake tools and C++ Clang tools components) or QVR_CMAKE=<cmake.exe>"
}

function Invoke-CMake([string[]]$cmakeArgs) {
    # (from the source folder: cmake --preset reads CMakePresets.json there)
    Push-Location $Root
    try { & $script:CMake @cmakeArgs } finally { Pop-Location }
}

# Ninja's output, its "[n/N] ..." progress lines on one line (when this is a console), everything else as it comes.
function Invoke-NinjaBuild([string[]]$cmakeArgs) {
    $script:sawUnity = $false
    $console = $false
    $width = 120
    try { if (-not [Console]::IsOutputRedirected) { $console = $true; $width = [Math]::Max(20, [Console]::WindowWidth - 1) } } catch {}
    $script:progress = $false
    Push-Location $Root
    try {
        & $script:CMake @cmakeArgs | ForEach-Object {
            $line = [string]$_
            if ($line -match '^\[\d+/\d+\] ') {
                if ($console) {
                    if ($line.Length -gt $width) { $line = $line.Substring(0, $width) }
                    [Console]::Write("`r" + $line.PadRight($width))
                    $script:progress = $true
                }
                return
            }
            if ($script:progress) { [Console]::Write("`r" + (' ' * $width) + "`r"); $script:progress = $false }
            if ($line -match 'QVR-GAMEUNITY') { $script:sawUnity = $true }
            Write-Host $line
        }
        $rc = $LASTEXITCODE
    } finally { Pop-Location }
    if ($script:progress) { [Console]::Write("`r" + (' ' * $width) + "`r"); $script:progress = $false }
    $script:buildRc = $rc
}

function Test-NeedsConfigure([string]$cfg) {
    $bin = Get-BinDir $cfg
    $cache = Join-Path $bin 'CMakeCache.txt'
    if (-not (Test-Path $cache) -or -not (Test-Path (Join-Path $bin 'build.ninja'))) { return $true }
    $t = (Get-Item $cache).LastWriteTimeUtc
    foreach ($f in @('CMakePresets.json', 'Windows\cmake\clangcl-toolchain.cmake')) {
        $p = Join-Path $Root $f
        if ((Test-Path $p) -and (Get-Item $p).LastWriteTimeUtc -gt $t) { return $true }
    }
    return $false
}

function Invoke-Configure([string]$cfg, [bool]$fresh) {
    Write-Qvr "configuring $cfg (build\win-$cfg)"
    $a = @('--preset', $cfg)
    if ($fresh) { $a += '--fresh' }
    $out = @(Invoke-CMake $a) # (its errors, on stderr, show as they come)
    if ($LASTEXITCODE -ne 0) {
        $out | Out-Host
        Stop-Qvr "CONFIGURE FAILED ($cfg)" 1
    }
    $out | Where-Object { $_ -match 'warning|QVR' } | Out-Host
}

# compile_commands.json at the repository root, where clangd finds it for every file (Misc/quakevr/compile_db.py: the
# preset compdb's per-file entries, or $preset's own export). A failure only warns: the build itself is what counts.
function Update-CompileDb([string]$preset = 'compdb') {
    $out = @(& python (Join-Path $Root 'Misc\quakevr\compile_db.py') --preset $preset 2>&1)
    if ($LASTEXITCODE -ne 0) { $out | Out-Host; Write-Qvr "compile_commands.json not refreshed ($preset)" 'Yellow'; return $false }
    Write-Qvr "$($out[-1])"
    return $true
}
function Update-CompileDbAfter() { if ($env:QVR_COMPDB -ne '0') { [void](Update-CompileDb) } }

function Invoke-Build([string]$cfg, [bool]$cleanFirst) {
    if (Test-NeedsConfigure $cfg) { Invoke-Configure $cfg $false }
    $sw = [Diagnostics.Stopwatch]::StartNew()
    Write-Qvr "building $cfg"
    $a = @('--build', '--preset', $cfg)
    if ($cleanFirst) { $a += '--clean-first' }
    Invoke-NinjaBuild $a
    if ($script:buildRc -ne 0 -and $script:sawUnity) {
        # (the game's or the engine's unity groups changed: that build stops once, the next configures anew:
        # Quake/vr/qvr_game_unity.cmake, qvr_engine_unity.cmake)
        Write-Qvr "the unity groups changed: building again" 'Yellow'
        Invoke-NinjaBuild $a
    }
    $secs = '{0:N1}' -f $sw.Elapsed.TotalSeconds
    if ($script:buildRc -ne 0) { Stop-Qvr "BUILD FAILED ($cfg, exit $($script:buildRc), $secs s)" 1 }
    Write-Qvr "built $cfg in $secs s: build\win-$cfg\ironwail.exe" 'Green'
    Update-CompileDbAfter
}

# --- the game folder ---
function Resolve-BaseDir($settings) {
    $b = $BaseDir
    if (-not $b) { $b = $settings.basedir }
    if (-not $b) { $b = $env:QVR_BASEDIR }
    if (-not $b) {
        $steam = $null
        try { $steam = (Get-ItemProperty 'HKCU:\Software\Valve\Steam' -ErrorAction Stop).SteamPath } catch {}
        if (-not $steam) { $steam = Join-Path ${env:ProgramFiles(x86)} 'Steam' }
        $b = Join-Path $steam 'steamapps\common\Quake'
    }
    $b = [IO.Path]::GetFullPath($b)
    if (-not (Test-Path (Join-Path $b 'id1'))) { Stop-Qvr "no game folder at $b (no id1 there): qvr basedir <your Quake folder>, or -BaseDir" }
    return $b
}

function Format-Arg([string]$a) {
    if ($a -match '[\s"]' -or $a -eq '') { return '"' + ($a -replace '"', '\"') + '"' }
    return $a
}

function Invoke-Run([string]$cfg, $settings) {
    $bin = Get-BinDir $cfg
    $exe = Join-Path $bin 'ironwail.exe'
    if (-not (Test-Path $exe)) { Stop-Qvr "no $cfg build at $exe (qvr build $cfg, or qvr br $cfg)" }
    if ($Flat -and $VR) { Stop-Qvr "-Flat or -VR, not both" }
    $mode = $settings.mode
    if ($Flat) { $mode = 'flat' } elseif ($VR) { $mode = 'vr' }
    $base = Resolve-BaseDir $settings
    $gameDir = Join-Path $base $Game
    if (-not (Test-Path $gameDir)) {
        Write-Qvr "no $Game folder in ${base}: link it to the checkout's ($Root\$Game) or pass -BaseDir" 'Yellow'
    } else {
        try {
            $item = Get-Item $gameDir
            if ($item.PSObject.Properties['Target'] -and $item.Target) {
                $target = [IO.Path]::GetFullPath(@($item.Target)[0]).TrimEnd('\')
                $mine = [IO.Path]::GetFullPath((Join-Path $Root $Game)).TrimEnd('\')
                if ($target -ne $mine) { Write-Qvr "note: $gameDir is $target, not this checkout's $mine" 'Yellow' }
            }
        } catch {}
    }
    $log = Join-Path $bin 'qconsole.log'
    $argv = @('-basedir', $base, '-game', $Game)
    $argv += if ($mode -eq 'flat') { '-flatscreenmode' } else { '-vrmode' }
    if (-not $NoWait) { $argv += @('-condebug', '-condebugfile', $log) }
    if ($Headless -and $mode -eq 'vr') { $argv += @('+vr_backend', 'mock') }
    if ($GameArgs) { $argv += $GameArgs }
    $argLine = ($argv | ForEach-Object { Format-Arg $_ }) -join ' '
    Write-Qvr "run $cfg ($mode$(if ($Headless) { ', headless' })): $exe $argLine"

    $envNames = @('QVR_TEST_HIDDEN', 'QVR_NO_ERROR_DIALOG', 'QVR_TEST_BACKGROUND', 'SDL_ASSERT')
    $saved = @{}
    foreach ($n in $envNames) { $saved[$n] = [Environment]::GetEnvironmentVariable($n, 'Process') }
    if (-not $NoWait) { [IO.File]::WriteAllText($log, '') } # (the game truncates it too; no old lines shown meanwhile)
    try {
        if ($Headless) {
            # (as the kit's run.ps1: hidden window, errors to the log not a dialog, SDL asserts abort)
            $env:QVR_TEST_HIDDEN = '1'; $env:QVR_NO_ERROR_DIALOG = '1'; $env:QVR_TEST_BACKGROUND = '1'; $env:SDL_ASSERT = 'abort'
        }
        $p = Start-Process -FilePath $exe -WorkingDirectory $base -ArgumentList $argLine -PassThru
    } finally {
        foreach ($n in $envNames) { [Environment]::SetEnvironmentVariable($n, $saved[$n], 'Process') }
    }
    $script:runCode = 0
    if ($NoWait) { Write-Qvr "started (pid $($p.Id))"; return }
    $null = $p.Handle # (keeps the exit code readable after the process ends)
    $sw = [Diagnostics.Stopwatch]::StartNew()
    $enc = [Text.Encoding]::GetEncoding(28591) # (Quake's text: bytes, not UTF-8)
    $pos = [long]0
    $carry = ''
    while ($true) {
        $exited = $p.HasExited
        try {
            $fs = [IO.File]::Open($log, 'Open', 'Read', 'ReadWrite, Delete')
            try {
                if ($fs.Length -lt $pos) { $pos = 0; $carry = '' }
                if ($fs.Length -gt $pos) {
                    $null = $fs.Seek($pos, 'Begin')
                    $buf = New-Object byte[] ([int]($fs.Length - $pos))
                    $n = $fs.Read($buf, 0, $buf.Length)
                    $pos += $n
                    $text = $carry + $enc.GetString($buf, 0, $n)
                    $parts = $text -split "`r?`n"
                    $carry = $parts[-1]
                    if ($parts.Length -gt 1) { $parts[0..($parts.Length - 2)] }
                }
            } finally { $fs.Dispose() }
        } catch [IO.IOException] {}
        if ($exited) { break }
        Start-Sleep -Milliseconds 200
    }
    if ($carry) { $carry }
    $p.WaitForExit()
    $code = $p.ExitCode
    $color = 'Green'; if ($code -ne 0) { $color = 'Red' }
    Write-Qvr ("ironwail.exe ($cfg, $mode) exited with code $code after {0:N1} s (log: $log)" -f $sw.Elapsed.TotalSeconds) $color
    $script:runCode = $code
}

# --- the commands ---
$settings = Read-Settings
switch ($Command) {
    'help' {
        Get-Help $PSCommandPath -Detailed | Out-Host
        exit 0
    }
    'configs' {
        $default = $settings.config
        Write-Host ("{0,-20} {1,-22} {2}" -f 'configuration', 'built', 'what')
        foreach ($p in Get-Presets) {
            $exe = Join-Path (Get-BinDir $p.name) 'ironwail.exe'
            $built = 'no'
            if (Test-Path $exe) { $built = (Get-Item $exe).LastWriteTime.ToString('yyyy-MM-dd HH:mm') }
            $name = $p.name; if ($name -eq $default) { $name = "$name *" }
            $what = ''; if ($p.PSObject.Properties['displayName']) { $what = $p.displayName -replace '^Windows x64, ', '' }
            Write-Host ("{0,-20} {1,-22} {2}" -f $name, $built, $what)
        }
        Write-Host "(* the default: qvr default <config>; run mode: $($settings.mode), qvr mode flat|vr)"
        exit 0
    }
    'mode' {
        if ($Config) {
            if ($Config -notin @('flat', 'vr')) { Stop-Qvr "mode: flat or vr" }
            $settings.mode = $Config.ToLower()
            Save-Settings $settings
        }
        Write-Qvr "mode: $($settings.mode) (qvr run and qvr br; -Flat or -VR for one run)"
        exit 0
    }
    'default' {
        if ($Config) {
            $settings.config = Resolve-Config $Config $settings
            Save-Settings $settings
        }
        Write-Qvr "default configuration: $($settings.config)"
        exit 0
    }
    'basedir' {
        if ($Config) {
            if (-not (Test-Path (Join-Path $Config 'id1'))) { Stop-Qvr "no id1 in ${Config}: not a Quake folder" }
            $settings.basedir = [IO.Path]::GetFullPath($Config)
            Save-Settings $settings
        }
        $b = $settings.basedir; if (-not $b) { $b = '(not set: QVR_BASEDIR, else Steam''s Quake folder)' }
        Write-Qvr "game folder: $b"
        exit 0
    }
}

if ($Command -eq 'compdb') {
    $p = 'compdb'; if ($Config) { $p = Resolve-Config $Config $settings }
    if (Update-CompileDb $p) { exit 0 } else { exit 1 }
}
if ($Command -eq 'format' -or $Command -eq 'tidy') {
    # Misc/quakevr/clang_checks.py (docs/vr-port/CODE_STYLE.md, "Formatting and clang-tidy"); a file as the config
    # argument or after "--" checks those files only.
    $a = @((Join-Path $Root 'Misc\quakevr\clang_checks.py'), $Command)
    if ($All) { $a += '--all' }
    if ($Fix) { $a += '--fix' }
    if ($Config) { $a += $Config }
    if ($GameArgs) { $a += $GameArgs }
    & python @a
    exit $LASTEXITCODE
}
$cfg = Resolve-Config $Config $settings
$script:CMake = Find-CMake
switch ($Command) {
    'configure' { Invoke-Configure $cfg ([bool]$Fresh); Write-Qvr "configured $cfg" 'Green'; Update-CompileDbAfter; exit 0 }
    'build' { Invoke-Build $cfg $false; exit 0 }
    'rebuild' { Invoke-Build $cfg $true; exit 0 }
    'clean' {
        if (-not (Test-Path (Join-Path (Get-BinDir $cfg) 'build.ninja'))) {
            Write-Qvr "$cfg is not configured: nothing to clean"; exit 0
        }
        Invoke-NinjaBuild @('--build', '--preset', $cfg, '--target', 'clean')
        if ($script:buildRc -ne 0) { Stop-Qvr "clean failed ($cfg)" 1 }
        Write-Qvr "cleaned $cfg" 'Green'
        exit 0
    }
    'run' { Invoke-Run $cfg $settings; exit $script:runCode }
    'br' { Invoke-Build $cfg $false; Invoke-Run $cfg $settings; exit $script:runCode }
}
