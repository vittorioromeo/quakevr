#!/bin/bash
# xr_runtime_test.sh <agent> -- headless tests of vr_xr_runtime's choice (Auto) and its fallback, without the real
# runtimes: fake installed runtimes, active runtime and processes (vr_xr_test_*), the fake runtime DLL
# (Misc/quakevr/fakexr, built first) for the loader's reload. Prints PASS/FAIL per check (docs/vr-port/TESTING.md,
# "OpenXR runtime choice").
#   [sections]: the numbered sections to run, comma-separated, ranges allowed ("1", "2-3", "4,5"; 2b and 2c are 2's;
#   default all): run_baseline.py runs it as parts in parallel lanes (each lane's own game folder and logs; the parts'
#   files in scratch/xrtest are each section's own). Sections 2, 2b, 2c and 3 share the fake runtime's log.
NAME="${1:?usage: xr_runtime_test.sh <agent> [sections]}"
SECTIONS="${2:-all}"
want() { # want <n>: section n is one of SECTIONS
    local spec
    for spec in ${SECTIONS//,/ }; do
        case "$spec" in
            all) return 0 ;;
            *-*) [ "$1" -ge "${spec%-*}" ] && [ "$1" -le "${spec#*-}" ] && return 0 ;;
            *) [ "$1" = "$spec" ] && return 0 ;;
        esac
    done
    return 1
}
KIT=C:/OHWorkspace/qvr-kit
TREE="C:/OHWorkspace/qvr-agents/$NAME"
OUT="$TREE/scratch/xrtest"
mkdir -p "$OUT"
F="$TREE/scratch/fakexr"
# The fake runtime built once: parts started at once wait for the first one's build (a lock folder), and a build newer
# than its sources is not made again (a copy over a DLL another part's game has loaded would fail).
for i in $(seq 1 240); do mkdir "$F.lock" 2>/dev/null && break; sleep 0.5; done
if [ -f "$F/fakexr_other.dll" ] && [ -f "$F/other/other_openxr.json" ] && [ -z "$(find "$TREE/Misc/quakevr/fakexr" -newer "$F/fakexr_other.dll" -type f)" ]; then
    echo "fakexr up to date: $F"
else
    bash "$TREE/Misc/quakevr/fakexr/build.sh" "$TREE" | tail -1
fi
rmdir "$F.lock" 2>/dev/null
XRLOG="$KIT/bases/$NAME/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/qvr_openxr.txt"
VD="$F/vd/virtualdesktop-openxr.json"; ST="$F/steam/steamxr_win64.json"; ME="$F/meta/oculus_openxr_64.json"
OT="$F/other/other_openxr.json"; NOPE="$F/nope/virtualdesktop-openxr.json"
ALL="$VD,$ST,$ME,$OT"
# Fake StreamerSettings.json files (Virtual Desktop's runtime setting; the real one's layout, other keys trimmed).
VDJ="$OUT/vdsettings"; mkdir -p "$VDJ"
printf '{\n  "SelectedTab": 2,\n  "OpenXRRuntime": 1,\n  "MonitorCount": 1\n}\n' > "$VDJ/steam.json"
printf '{\r\n  "OpenXRRuntime" : "VDXR",\r\n  "MonitorCount": 1\r\n}\r\n' > "$VDJ/named.json"
printf '{\n  "SelectedTab": 2\n}\n' > "$VDJ/nokey.json"
# Never the real runtimes' implicit layers in these runs.
export DISABLE_XR_APILAYER_VIRTUALDESKTOP_OCULUS_COMPATIBILITY=1
unset XR_RUNTIME_JSON
fails=0
check() { # check <log> <description> <regex>...: each regex in order, on lines after the previous match
    local log="$1" what="$2"; shift 2
    local from=1 ok=1
    for re in "$@"; do
        local n
        n=$(tail -n +$from "$log" | grep -n -E -m1 -- "$re" | cut -d: -f1)
        if [ -z "$n" ]; then ok=0; echo "FAIL: $what: no '$re'"; break; fi
        from=$((from + n))
    done
    [ $ok -eq 1 ] && echo "PASS: $what" || fails=$((fails + 1))
}
explain() { # explain <tag> <processes> <active> [runtimes]: one vr_xr_runtime_explain in Auto
    echo "echo CASE $1;vr_xr_test_processes \"$2\";vr_xr_test_active \"$3\";vr_xr_test_runtimes \"${4-$ALL}\";vr_xr_runtime_explain"
}

if want 1; then
# 1. Auto's choice, case by case (no runtime loaded).
S="vr_xr_test 1;vr_xr_runtime 4"
S="$S;$(explain none "" "$ST")"
S="$S;$(explain vd VirtualDesktop.Streamer.exe "$ST")"
S="$S;$(explain steam vrserver.exe "$VD")"
S="$S;$(explain steammon vrmonitor.exe "$VD")"
S="$S;$(explain meta OVRServer_x64.exe "$ST")"
S="$S;$(explain vdsteam "VirtualDesktop.Streamer.exe,vrserver.exe" "$ST")"
S="$S;$(explain tieactivemeta "vrserver.exe,OVRServer_x64.exe" "$ME")"
S="$S;$(explain tieactivesteam "vrserver.exe,OVRServer_x64.exe" "$ST")"
S="$S;$(explain missing VirtualDesktop.Streamer.exe "$ST" "$NOPE,$ST,$ME")"
S="$S;$(explain empty "" "" "")"
S="$S;vr_xr_test_fail \"virtualdesktop,steamxr\";$(explain simfail "VirtualDesktop.Streamer.exe,vrserver.exe" "$ST");vr_xr_test_fail \"\""
S="$S;vr_xr_runtime_fallback 0;$(explain nofallback "VirtualDesktop.Streamer.exe" "$ST");vr_xr_runtime_fallback 1"
S="$S;$(explain idlesteam VirtualDesktop.Streamer.exe "$VD");vr_xr_runtime_fallback 2;$(explain idlesteam2 VirtualDesktop.Streamer.exe "$VD");vr_xr_runtime_fallback 1"
# SteamVR not running: started only as the system's active runtime (none above), the last that worked, or the only one.
S="$S;$(explain idlenone "" "$ME")"
S="$S;vr_xr_last_runtime \"$ST\";$(explain idlelast "" "$ME")"
S="$S;$(explain idlelastvd VirtualDesktop.Streamer.exe "$ST");vr_xr_last_runtime \"\""
S="$S;$(explain idleonly "" "" "$ST")"
S="$S;$(explain vdnovdxr VirtualDesktop.Streamer.exe "$ST" "$ST")"
# Virtual Desktop's own runtime setting (vr_xr_test_vd_runtime: VD's enum, or a StreamerSettings.json to read).
S="$S;vr_xr_test_vd_runtime 1;$(explain vdsteam1 VirtualDesktop.Streamer.exe "$VD")"
S="$S;$(explain vdsteam1run "VirtualDesktop.Streamer.exe,vrserver.exe" "$VD")"
S="$S;$(explain vdsteam1nostreamer "" "$ME")"
S="$S;$(explain vdsteam1missing VirtualDesktop.Streamer.exe "$VD" "$VD,$ME")"
S="$S;vr_xr_test_vd_runtime 2;$(explain vdvdxr2 "VirtualDesktop.Streamer.exe,vrserver.exe" "$ST")"
S="$S;vr_xr_test_vd_runtime 0;$(explain vdauto0 VirtualDesktop.Streamer.exe "$ST")"
S="$S;vr_xr_test_vd_runtime 7;$(explain vdodd7 VirtualDesktop.Streamer.exe "$ST")"
S="$S;vr_xr_test_vd_runtime \"$VDJ/steam.json\";$(explain vdfilesteam VirtualDesktop.Streamer.exe "$VD")"
S="$S;vr_xr_test_vd_runtime \"$VDJ/named.json\";$(explain vdfilenamed "VirtualDesktop.Streamer.exe,vrserver.exe" "$ST")"
S="$S;vr_xr_test_vd_runtime \"$VDJ/nokey.json\";$(explain vdfilenokey VirtualDesktop.Streamer.exe "$ST")"
S="$S;vr_xr_test_vd_runtime \"$VDJ/nope.json\";$(explain vdfilenone VirtualDesktop.Streamer.exe "$ST")"
S="$S;vr_xr_test_vd_runtime \"\";$(explain vdtestenv VirtualDesktop.Streamer.exe "$ST")"
# The manual choices: that runtime only.
S="$S;vr_xr_runtime 0;$(explain manual0 VirtualDesktop.Streamer.exe "$ME")"
S="$S;vr_xr_runtime 1;$(explain manual1 vrserver.exe "$ME")"
S="$S;vr_xr_runtime 2;$(explain manual2 VirtualDesktop.Streamer.exe "$ME")"
S="$S;vr_xr_runtime 3;vr_xr_runtime_json \"$OT\";$(explain manual3 "" "$ME");vr_xr_runtime_json \"\""
S="$S;vr_xr_runtime 1;$(explain manual1missing "" "$ME" "$ST,$ME")"
# The migration: a config of version 107 at the old default (0) takes Auto; one with VDXR (1) keeps it.
S="$S;vr_cfg_version 107;vr_xr_runtime 0;vr_migrate_config;echo MIGRATED0;vr_xr_runtime"
S="$S;vr_cfg_version 107;vr_xr_runtime 1;vr_migrate_config;echo MIGRATED1;vr_xr_runtime"
S="$S;vr_xr_runtime 4;wait5;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "CASE|choice:|^  [0-9]\.|outcome:|fallback:|NOT FOUND|left out|MIGRATED|\"vr_xr_runtime\" is|runtime setting|OpenXRRuntime|vr_xr_test_vd_runtime|not read" > "$OUT/explain.log"
L="$OUT/explain.log"
check $L "nothing running: the active runtime first" "CASE none" "choice: Auto: SteamVR - nothing running: the system's active" "1\. SteamVR" "2\. Virtual Desktop" "3\. Meta" "4\. other_openxr.json" "outcome: 1\. SteamVR"
check $L "Streamer running: VDXR" "CASE vd" "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running" "2\. Meta" "3\. other" "outcome"
check $L "vrserver running: SteamVR" "CASE steam" "choice: Auto: SteamVR - running" "2\. Virtual Desktop \(VDXR\) \(the system's active"
check $L "vrmonitor running: SteamVR" "CASE steammon" "choice: Auto: SteamVR - running"
check $L "OVRServer running: Meta" "CASE meta" "choice: Auto: Meta \(Oculus\) - OVRServer running" "2\. SteamVR"
check $L "VD and SteamVR running: VDXR, then SteamVR" "CASE vdsteam" "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running" "2\. SteamVR \(running\)"
check $L "SteamVR and Meta running, Meta active: Meta first" "CASE tieactivemeta" "choice: Auto: Meta" "2\. SteamVR \(running\)"
check $L "SteamVR and Meta running, SteamVR active: SteamVR first" "CASE tieactivesteam" "choice: Auto: SteamVR" "2\. Meta \(Oculus\) \(OVRServer running\)"
check $L "a missing manifest is left out" "CASE missing" "NOT FOUND" "choice: Auto: SteamVR" "outcome"
check $L "nothing installed" "CASE empty" "choice: Auto: none - no runtime installed" "outcome: flat"
check $L "simulated failures: on to Meta" "CASE simfail" "1\. Virtual Desktop.*fails: simulated" "2\. SteamVR.*fails: simulated" "3\. Meta" "outcome: 3\. Meta"
check $L "fallback off" "CASE nofallback" "fallback: off" "outcome: 1\."
check $L "an idle SteamVR, not active, left out" "CASE idlesteam" "SteamVR, not running: left out" "1. Virtual Desktop" "2. Meta" "3. other_openxr" "outcome" "CASE idlesteam2"
if sed -n '/CASE idlesteam $/,/CASE idlesteam2/p' $L | grep -q "4\. "; then echo "FAIL: idle SteamVR tried"; fails=$((fails + 1)); else echo "PASS: idle SteamVR not in the order"; fi
none_steam() { # none_steam <case> <next case> <what>: no numbered SteamVR line in the case
    if sed -n "/CASE $1 *\$/,/CASE $2 *\$/p" $L | grep -qE "^  [0-9]\. SteamVR"; then echo "FAIL: $3"; fails=$((fails + 1)); else echo "PASS: $3"; fi
}
none_steam vd steam "Streamer running: an idle SteamVR is not started, the system's active runtime or not"
none_steam idlenone idlelast "nothing running, SteamVR not the system's: not started"
check $L "... it worked the last time: first" "CASE idlelast" "1\. SteamVR \(nothing running: it worked the last time\)"
none_steam idlelastvd idleonly "Streamer running: not started, the last that worked or not"
check $L "the only runtime installed: started" "CASE idleonly" "1\. SteamVR \(installed, not running\)"
check $L "Streamer running without VDXR installed: SteamVR" "CASE vdnovdxr" "1\. SteamVR"
check $L "an idle SteamVR tried last with fallback 2" "CASE idlesteam2" "1. Virtual Desktop" "2. Meta" "3. other_openxr" "4. SteamVR \(installed, not running\)"
check $L "VD set to SteamVR: SteamVR first, VDXR next" "CASE vdsteam1 $" "runtime setting: SteamVR: SteamVR first" "vr_xr_test_vd_runtime 1"     "choice: Auto: SteamVR - Virtual Desktop set to SteamVR$" "1\. SteamVR \(Virtual Desktop set to SteamVR\)"     "2\. Virtual Desktop \(VDXR\) \(Streamer running, set to SteamVR\)" "3\. Meta" "outcome: 1\. SteamVR"
check $L "VD set to SteamVR, SteamVR running" "CASE vdsteam1run" "choice: Auto: SteamVR - Virtual Desktop set to SteamVR, running" "2\. Virtual Desktop"
check $L "VD set to SteamVR, no Streamer: ignored" "CASE vdsteam1nostreamer" "runtime setting: SteamVR \(ignored: the Streamer isn't running\)"     "choice: Auto: Meta \(Oculus\) - nothing running"
check $L "VD set to SteamVR, SteamVR not installed: VDXR" "CASE vdsteam1missing"     "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running, set to SteamVR \(not installed\)" "2\. Meta" "outcome: 1\. Virtual"
check $L "VD set to VDXR: VDXR, SteamVR running next" "CASE vdvdxr2" "runtime setting: VDXR: VDXR first"     "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running, set to VDXR" "2\. SteamVR \(running\)"
check $L "VD Automatic: VDXR" "CASE vdauto0" "runtime setting: Automatic: VDXR first" "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running, set to Automatic"
check $L "VD's unknown value: as without it" "CASE vdodd7" "runtime setting: unknown: Auto as without it" "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running$"
check $L "StreamerSettings.json: OpenXRRuntime 1" "CASE vdfilesteam" "runtime setting: SteamVR: SteamVR first" "OpenXRRuntime 1 in .*steam\.json"     "choice: Auto: SteamVR - Virtual Desktop set to SteamVR$"
check $L "StreamerSettings.json: a name (CRLF)" "CASE vdfilenamed" "runtime setting: VDXR: VDXR first" "OpenXRRuntime \"VDXR\" in"     "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running, set to VDXR"
check $L "StreamerSettings.json without the key" "CASE vdfilenokey" "runtime setting: unknown" "nokey\.json: no OpenXRRuntime in it"     "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running$"
check $L "StreamerSettings.json missing" "CASE vdfilenone" "runtime setting: unknown" "nope\.json: not found" "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running$"
check $L "the test environment reads no StreamerSettings.json" "CASE vdtestenv" "runtime setting: unknown" "not read \(test environment"
check $L "manual 0: the system's active only" "CASE manual0" "choice: System default: Meta \(Oculus\) - the system's active runtime" "1\. Meta" "outcome: 1\. Meta"
check $L "manual 1: VDXR whatever runs" "CASE manual1" "choice: Virtual Desktop \(VDXR\): Virtual Desktop \(VDXR\) - chosen in the menu" "outcome: 1\. Virtual"
check $L "manual 2: SteamVR" "CASE manual2" "choice: SteamVR: SteamVR - chosen in the menu"
check $L "manual 3: the manifest" "CASE manual3" "choice: Manifest: other_openxr.json - chosen in the menu"
check $L "manual 1, VDXR not installed: the system's" "CASE manual1missing" "choice: Virtual Desktop \(VDXR\): Meta \(Oculus\) - Virtual Desktop \(VDXR\) not found"
# (A version-107 config is pre-1.0.0: since 2026-10-16 resetOldConfig resets it, but the runtime is a personal setting
# and is kept as it was, 0 too.)
check $L "migration: pre-1.0.0 0 kept (personal)" "MIGRATED0" "\"vr_xr_runtime\" is \"0\""
check $L "migration: 1 kept" "MIGRATED1" "\"vr_xr_runtime\" is \"1\""

fi
if want 2; then
# 2. The fallback for real, through the loader: the fake runtimes, VD's and Meta's without a headset (xrGetSystem fails),
# SteamVR's xrCreateInstance failing, the other one simulated. Each loaded and unloaded in turn in one process.
LOG="$OUT/fakexr.log"; : > "$LOG"
export FAKEXR_LOG="$(cygpath -w "$LOG")" FAKEXR_FAIL_INSTANCE=fakexr_steam FAKEXR_D3D11=fakexr_vd
S="vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$ALL\";vr_xr_test_active \"$ST\";vr_xr_test_processes \"VirtualDesktop.Streamer.exe,vrserver.exe\";vr_xr_test_fail other;vr_backend openxr;wait20;echo MENULINE;vr_xr_runtime_explain;wait5;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "OpenXR|VR:|last start|MENULINE|graphics DLLs" > "$OUT/fallback.log"
L="$OUT/fallback.log"
check $L "fallback order through the loader" "OpenXR runtime choice: Auto: Virtual Desktop \(VDXR\) - Streamer running" \
    "trying Virtual Desktop" "OpenXR runtime: FakeXR fakexr_vd" "xrGetSystem" "Virtual Desktop \(VDXR\) failed to start" \
    "trying SteamVR" "xrCreateInstance failed" "SteamVR failed to start" \
    "trying Meta" "OpenXR runtime: FakeXR fakexr_meta" "xrGetSystem" "Meta \(Oculus\) failed to start" \
    "trying other_openxr.json" "other_openxr.json failed \(simulated" "no runtime started \(4 tried\)" "failed to start openxr backend" \
    "last start: Auto: none started \(flat\)"
check "$LOG" "the loader loads and unloads each runtime in turn" "fakexr_vd loaded" "fakexr_vd xrCreateInstance" \
    "fakexr_vd xrGetSystem" "fakexr_vd xrDestroyInstance" "fakexr_vd unloaded" "fakexr_steam loaded" "fakexr_steam xrCreateInstance failed" \
    "fakexr_steam unloaded" "fakexr_meta loaded" "fakexr_meta xrDestroyInstance" "fakexr_meta unloaded"
unset FAKEXR_FAIL_INSTANCE FAKEXR_D3D11
check "$LOG" "d3d11.dll kept loaded after VDXR's unload (the NVIDIA crash)" "fakexr_vd d3d11.dll loaded"     "fakexr_vd xrDestroyInstance" "fakexr_vd d3d11.dll freed: still loaded" "fakexr_vd unloaded"
check "$OUT/fallback.log" "the game says it keeps d3d11.dll" "keeping d3d11.dll loaded for good" "MENULINE" "graphics DLLs: d3d11\.dll kept"
check "$XRLOG" "qvr_openxr.txt: the start's log" "=== OpenXR start" "command line: .*ironwail" "XR_RUNTIME_JSON when the game started: not set" \
    "choice: Auto: Virtual Desktop" "trying Virtual Desktop" "the loader loaded FakeXR fakexr_vd" \
    "Virtual Desktop \(VDXR\)'s library is the one loaded: .*fakexr_vd\.dll" "WARNING: OpenXR: xrGetSystem.*failed" "keeping d3d11.dll" \
    "stopping FakeXR fakexr_vd" "trying SteamVR" "WARNING: OpenXR: xrCreateInstance" "trying Meta" "WARNING: OpenXR: no runtime started"
# The same without keeping them (vr_xr_keep_graphics_dlls 0, the old way): d3d11.dll gone once the runtimes unloaded, unless
# the Vulkan driver had loaded it for itself before any runtime (NVIDIA's does: the first line says so).
export FAKEXR_D3D11=fakexr_vd
S="vr_xr_test 1;vr_xr_runtime 4;vr_xr_keep_graphics_dlls 0;vr_xr_test_runtimes \"$VD\";vr_xr_test_active \"$VD\";vr_xr_test_processes VirtualDesktop.Streamer.exe;vr_backend openxr;wait20;echo MENULINE;vr_xr_runtime_explain;wait5;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "OpenXR|MENULINE|graphics DLLs" > "$OUT/nokeep.log"
unset FAKEXR_D3D11
after="d3d11\.dll not loaded"
grep -m1 "graphics DLLs" "$OUT/nokeep.log" | grep -q "d3d11.dll loaded" && after="d3d11\.dll loaded"
check "$OUT/nokeep.log" "without vr_xr_keep_graphics_dlls, d3d11.dll is as it was before the runtime" "trying Virtual Desktop" "MENULINE" "graphics DLLs: $after"
if grep -q "keeping d3d11" "$OUT/nokeep.log"; then echo "FAIL: kept with vr_xr_keep_graphics_dlls 0"; fails=$((fails + 1)); else echo "PASS: nothing kept with vr_xr_keep_graphics_dlls 0"; fi

# 2b. Virtual Desktop set to SteamVR, through the loader: SteamVR's fake first (no headset), then VDXR's.
: > "$LOG"
S="vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$ALL\";vr_xr_test_active \"$VD\";vr_xr_test_processes VirtualDesktop.Streamer.exe;vr_xr_test_vd_runtime 1;vr_xr_test_fail other;vr_xr_steamvr_cold 1;vr_backend openxr;wait20;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "OpenXR|VR:" > "$OUT/vdsteam.log"
check "$OUT/vdsteam.log" "VD set to SteamVR through the loader" "OpenXR runtime choice: Auto: SteamVR - Virtual Desktop set to SteamVR"     "trying SteamVR \(Virtual Desktop set to SteamVR\)" "OpenXR runtime: FakeXR fakexr_steam" "SteamVR failed to start"     "trying Virtual Desktop \(VDXR\) \(Streamer running, set to SteamVR\)" "OpenXR runtime: FakeXR fakexr_vd"
check "$LOG" "SteamVR's runtime loaded before VDXR's" "fakexr_steam loaded" "fakexr_steam unloaded" "fakexr_vd loaded"
check "$OUT/vdsteam.log" "the SteamVR the game starts asked again for the headset (vr_xr_steamvr_cold 1)" "SteamVR has no headset yet: asking again for up to 1 s"     "SteamVR still has no headset after 1\.[0-9] s \([4-6] tries\)" "SteamVR failed to start"
n=$(grep -c "fakexr_steam xrGetSystem" "$LOG"); if [ "$n" -ge 4 ]; then echo "PASS: SteamVR's xrGetSystem asked $n times"; else echo "FAIL: SteamVR's xrGetSystem asked $n times"; fails=$((fails + 1)); fi
n=$(grep -c "fakexr_vd xrGetSystem" "$LOG"); if [ "$n" -eq 1 ]; then echo "PASS: VDXR's asked once (no wait)"; else echo "FAIL: VDXR's xrGetSystem asked $n times"; fails=$((fails + 1)); fi

# 2c. vr_xr_runtime on the command line (the author's debugger arguments had +vr_xr_runtime 1): said so; a manifest
# with a relative library_path (the real ones' way) resolved.
mkdir -p "$F/rel"
cat > "$F/rel/other_openxr.json" <<'JSON'
{
  "file_format_version": "1.0.0",
  "runtime": {
    "library_path": "./../fakexr_other.dll",
    "name": "FakeXR rel"
  }
}
JSON
# (vr_xr_runtime 1 first: the kit's script is the autoexec, before quake.rc's stuffcmds sets the command line's value,
# and the test baseline config is the shipped defaults (Auto). The old baseline carried the author's own 1.)
S="vr_xr_test 1;vr_xr_test_runtimes \"$ALL\";vr_xr_test_active \"$ST\";vr_xr_test_processes VirtualDesktop.Streamer.exe;vr_xr_runtime 1;echo CMDLINE1;vr_xr_runtime_explain;vr_xr_runtime 4;echo CMDLINE4;vr_xr_runtime_explain"
S="$S;vr_xr_runtime 3;vr_xr_runtime_json \"$F/rel/other_openxr.json\";vr_backend openxr;wait20;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -ExtraArgs "+vr_xr_runtime 1" -Filter "CMDLINE|choice:|command line|OpenXR|^  [0-9]\." > "$OUT/cmdline.log"
cp -f "$XRLOG" "$OUT/cmdline_openxr.txt"
L="$OUT/cmdline.log"
check $L "+vr_xr_runtime 1 on the command line: said so" "CMDLINE1" "set on the command line \(\+vr_xr_runtime 1\): set again at every start"     "choice: Virtual Desktop \(VDXR\): Virtual Desktop \(VDXR\) - chosen on the command line$"     "CMDLINE4" "the command line's \+vr_xr_runtime 1 is set again at the next start" "choice: Auto: Virtual Desktop \(VDXR\) - Streamer running$"
# (In qvr_openxr.txt, not the console: the console wraps a line past its width, and the path's length goes with the
# worktree's name: a longer one split it, and this check failed in some worktrees only.)
check "$OUT/cmdline_openxr.txt" "a relative library_path resolved" "trying other_openxr.json" "the loader loaded FakeXR fakexr_other"     "other_openxr.json's library is the one loaded: .*scratch.fakexr.fakexr_other\.dll"

fi
if want 8; then
# 8. SteamVR started by the game, its headset found late (FAKEXR_HEADSET_AFTER), given up on, or the wait stopped.
ONLY="vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes \"\""
export FAKEXR_LOG="$(cygpath -w "$OUT/cold_fake.log")" FAKEXR_HEADSET=fakexr_steam FAKEXR_HEADSET_AFTER=6
CF="OpenXR|VR:|^startmode|^Flat"
bash "$KIT/run.sh" "$NAME" -Script "$ONLY;vr_backend openxr;wait20;vr_startmode_status;echo cold_done" -QuitOn "^cold_done" -Full -Filter "$CF" > "$OUT/cold_late.log"
check "$OUT/cold_late.log" "started by the game, the headset late: waited for" "SteamVR isn't running: the game starts it" "up to 30 s \(the game started it\)" "SteamVR found the headset after 1\.[0-9] s" "VR: started openxr" "startmode: settled, flat play off, VR on"
export FAKEXR_HEADSET_AFTER=9999
bash "$KIT/run.sh" "$NAME" -Script "$ONLY;vr_xr_steamvr_cold 1;vr_backend openxr;wait20;vr_startmode_status;echo cold_done" -QuitOn "^cold_done" -Full -Filter "$CF" > "$OUT/cold_none.log"
check "$OUT/cold_none.log" "... no headset: the flat screen, and why" "still has no headset after 1\." "Flat-screen play on" "reason: SteamVR found no headset"
bash "$KIT/run.sh" "$NAME" -Script "$ONLY;vr_xr_test_processes vrcompositor.exe;vr_xr_steamvr_cold 1;vr_xr_steamvr_cold_headset 3;vr_backend openxr;wait20;echo cold_done" -QuitOn "^cold_done" -Full -Filter "$CF" > "$OUT/cold_compositor.log"
check "$OUT/cold_compositor.log" "... its compositor runs: waited for longer" "SteamVR starts a headset: waiting for up to 3 s" "still has no headset after 3\."
bash "$KIT/run.sh" "$NAME" -ExtraArgs "+vr_startmode_test 2 -vrmode" -Script "$ONLY;vr_backend openxr;wait20;vr_startmode_status;echo cold_done" -QuitOn "^cold_done" -Full -Filter "$CF" > "$OUT/cold_stop.log"
check "$OUT/cold_stop.log" "... stopped by the player: the flat screen at once" "the player stopped waiting for SteamVR" "after 0\.[0-9] s" "Flat-screen play on" "page failure" "reason: You stopped waiting for SteamVR"
unset FAKEXR_HEADSET FAKEXR_HEADSET_AFTER

fi
if want 3; then
# 3. An XR_RUNTIME_JSON the game was started with wins (and is left as it is).
export XR_RUNTIME_JSON="$(cygpath -w "$ME")"
S="vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$ALL\";vr_xr_test_processes VirtualDesktop.Streamer.exe;vr_xr_runtime_explain;vr_backend openxr;wait20;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "OpenXR|choice:|^  [0-9]\.|outcome:" > "$OUT/outside.log"
unset XR_RUNTIME_JSON
L="$OUT/outside.log"
check $L "outside XR_RUNTIME_JSON wins" "choice: Meta \(Oculus\) - XR_RUNTIME_JSON set outside the game" "1\. Meta \(Oculus\) \(XR_RUNTIME_JSON set outside" \
    "is set outside the game" "OpenXR runtime: FakeXR fakexr_meta"

fi
if want 4; then
# 4. A session on the fake headset (FAKEXR_HEADSET): the log's formats, layers, sizes, the session's states and a timing
# line a second; the focus lost for frames 150-250 (FAKEXR_UNFOCUS, as SteamVR's dashboard does): the last frame shown
# again, no projection layer without a released image (the runtime's XR_ERROR_LAYER_INVALID); vr_xr_eye_scale 0.8.
LOG="$OUT/headset.log"; : > "$LOG"
export FAKEXR_LOG="$(cygpath -w "$LOG")" FAKEXR_HEADSET=fakexr_steam FAKEXR_EYE=600x640 FAKEXR_UNFOCUS=150-250
unset FAKEXR_FAIL_INSTANCE FAKEXR_D3D11
# (vr_xr_log_timing 1: the timing line is off by default since configVersion 202, 9ac8f0dbf.)
S="vr_xr_test 1;vr_xr_log_timing 1;vr_xr_runtime 0;vr_xr_runtime_fallback 0;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_xr_eye_scale 0.8;vr_stereo_single 0;vr_backend openxr;map start;wait400;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "OpenXR|VR:" > "$OUT/headset_game.log"
unset FAKEXR_HEADSET FAKEXR_EYE FAKEXR_UNFOCUS
cp -f "$XRLOG" "$OUT/headset_openxr.txt"
L="$OUT/headset_openxr.txt"
check $L "the fake headset's session logged" "extensions enabled: .*XR_KHR_vulkan_enable" "system \"FakeXR headset\"" \
    "layers: a projection layer in stage space" "eyes: recommended 600x640" "formats offered .*: VK_FORMAT_R8G8B8A8_UNORM VK_FORMAT_R8G8B8A8_SRGB" \
    "format chosen: VK_FORMAT_R8G8B8A8_SRGB" "xrCreateSwapchain \(left eye\): 480x512 VK_FORMAT_R8G8B8A8_SRGB, 3 images" "eye images 480x512 .*vr_xr_eye_scale 0.8" \
    "session FOCUSED" "session VISIBLE \(no input focus" "session FOCUSED"
# (The first timing line may come after the focus is lost: the fake headset's frames aren't paced, frame 150 can come
# before a second has passed; the second's, with the frames shown again, before or after the focus is back.)
check $L "a timing line a second" "session FOCUSED" "xr 1\.[0-9]s: [0-9]+ frames \([0-9]+ rendered"
check $L "the last frame shown again while unfocused" "session VISIBLE \(no input focus" "[1-9][0-9]* last again"
check "$LOG" "unfocused: the last frame shown again, valid layers" "the focus lost" "the focus back" \
    "xrDestroySession: [0-9]+ frames: [0-9]+ projection layers \((9[0-9]|10[0-9]) without an image released"
if grep -q "LAYER_INVALID" "$LOG"; then echo "FAIL: a layer without a released image"; fails=$((fails + 1)); else echo "PASS: no invalid layer"; fi

fi
if want 5; then
# 5. The runtime's menu pausing a single player game (vr_xr_unfocused_pause 1): the focus lost for xrWaitFrame 200-300
# (FAKEXR_UNFOCUS): paused, the game's time still, resumed as it comes back (and running on: vr_debug_runtime_menu
# pauses it again later; with sound: faded to vr_xr_unfocused_volume 0); vr_xr_unfocused_pause 0: the game runs on.
LOG="$OUT/pause_fake.log"; : > "$LOG"
export FAKEXR_LOG="$(cygpath -w "$LOG")" FAKEXR_HEADSET=fakexr_steam FAKEXR_UNFOCUS=200-300
unset FAKEXR_FAIL_INSTANCE FAKEXR_D3D11 FAKEXR_EYE
P="vr_xr_test 1;vr_xr_runtime 0;vr_xr_runtime_fallback 0;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_backend openxr;map start"
S="$P;vr_xr_unfocused_pause 1;wait500;vr_debug_runtime_menu 1;wait5;vr_debug_runtime_menu 0;wait5;toggleconsole;quit"
# The mix fades over 100 ms of real audio samples. An unpaced mock can
# finish all 100 unfocused frames sooner than that on a fast machine.
FAKEXR_PERIOD_MS=3 bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Sound -Filter "VR: the|session lost" > "$OUT/pause_on.log"
S="$P;vr_xr_unfocused_pause 0;wait500;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "VR: the|session lost" > "$OUT/pause_off.log"
unset FAKEXR_HEADSET FAKEXR_UNFOCUS
L="$OUT/pause_on.log"
check $L "the runtime's menu pauses the game, resumes it" "VR: the runtime's menu has the focus$" "VR: the game paused at [0-9.]+ s" \
    "VR: the runtime's menu gave the focus back" "VR: the game resumed after [0-9.]+ s, [0-9]+ frames: game time [0-9.]+ -> [0-9.]+; the sounds down to 0\.0" \
    "VR: the game paused at" "VR: the game resumed"
# The game's time still while paused, on after: the second pause (vr_debug_runtime_menu) later than the first.
T=( $(grep -oE "game time [0-9.]+ -> [0-9.]+" $L | grep -oE "[0-9.]+") )
if [ "${#T[@]}" -ge 4 ] && [ "${T[0]}" = "${T[1]}" ] && [ "${T[2]}" = "${T[3]}" ] && awk "BEGIN{exit !(${T[2]} > ${T[1]} + 0.05)}"; then
    echo "PASS: the game's time still while paused (${T[0]} -> ${T[1]}), on after (${T[2]})"
else echo "FAIL: the game's time while paused: ${T[*]}"; fails=$((fails + 1)); fi
L="$OUT/pause_off.log"
check $L "vr_xr_unfocused_pause 0: the game runs on" "VR: the runtime's menu has the focus \(vr_xr_unfocused_pause 0: the game runs on\)" \
    "VR: the runtime's menu gave the focus back"
if grep -q "VR: the game paused" $L; then echo "FAIL: paused with vr_xr_unfocused_pause 0"; fails=$((fails + 1)); else echo "PASS: not paused with vr_xr_unfocused_pause 0"; fi

fi
if want 6; then
# 6. The menu's status box's eye lines (vr_status prints them): a Quest 3 by its name (FAKEXR_SYSTEM) at 150% each side
# (2.25 times the panel's pixels): the panel, the runtime's share, the warning and its hint; Eye Image Size 0.66: none.
export FAKEXR_LOG="$(cygpath -w "$OUT/status_fake.log")" FAKEXR_HEADSET=fakexr_steam FAKEXR_SYSTEM="Meta Quest 3" FAKEXR_EYE=3096x3312
P="vr_xr_test 1;vr_xr_runtime 0;vr_xr_runtime_fallback 0;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_backend openxr;wait30;vr_status"
S="vr_xr_panel \"\";vr_render_scale 1;vr_xr_eye_scale 1;$P;vr_restart;vr_xr_eye_scale 0.66;wait5;vr_restart;wait30;echo SCALED;vr_status;vr_xr_eye_scale 1;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "status:|SCALED" > "$OUT/status.log"
unset FAKEXR_HEADSET FAKEXR_SYSTEM FAKEXR_EYE
L="$OUT/status.log"
check $L "the status box: a Quest 3's panel, the eyes too large" "status: Eyes 3096x3312 \(10\.3 Mpx\)" "status: = runtime's 3096x3312 x1\.00 x1\.00" \
    "status: Panel 2064x2208: runtime 225%, eyes 225%" "status: ! Eyes 2\.2x the panel's pixels: lower" "status: ! Eye Image Size" \
    "status: ! or the runtime's resolution"
check $L "Eye Image Size 0.66: the eyes at the panel's size, no warning" "SCALED" "status: = runtime's 3096x3312 x0\.66 x1\.00" \
    "status: Panel 2064x2208: runtime 225%, eyes 98%"
if sed -n '/SCALED/,$p' $L | grep -q "status: !"; then echo "FAIL: a warning at Eye Image Size 0.66"; fails=$((fails + 1)); else echo "PASS: no warning at 0.66"; fi
fi
if want 7; then
# 7. A crash inside the runtime (VDXR 1.1.0's null read in xrEnumerateSwapchainImages, 1.0.1), caught (vr_xr_guard 1).
# a: only VDXR's sRGB swapchains crash (FAKEXR_FAULT_SRGB): Retrying VK_FORMAT_R8G8B8A8_UNORM, VR on with it; each request logged
# before its call; vr_xr_runtime_explain lists the API layers and the other programs' DLLs.
LOG="$OUT/fault_fake.log"; : > "$LOG"
export FAKEXR_LOG="$(cygpath -w "$LOG")" FAKEXR_HEADSET=fakexr_vd,fakexr_steam FAKEXR_FAULT_SRGB=fakexr_vd
unset FAKEXR_FAIL_INSTANCE FAKEXR_D3D11 FAKEXR_EYE FAKEXR_UNFOCUS FAKEXR_SYSTEM
P="vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$VD,$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes \"VirtualDesktop.Streamer.exe,vrserver.exe\";vr_stereo_single 0;vr_backend openxr;map start;wait60"
bash "$KIT/run.sh" "$NAME" -Script "$P;echo FAULTSTATUS;vr_xr_runtime_explain;toggleconsole;quit" -Full \
    -Filter "OpenXR|VR:|FAULTSTATUS|last start|API layers|DLLs" > "$OUT/fault_srgb.log"
cp -f "$XRLOG" "$OUT/fault_srgb_openxr.txt"
L="$OUT/fault_srgb.log"
check $L "a crash in the runtime's sRGB swapchain: caught, Retrying VK_FORMAT_R8G8B8A8_UNORM" "trying Virtual Desktop" \
    "FakeXR fakexr_vd [0-9.]+ crashed inside xrEnumerateSwapchainImages: an access violation reading 0x0 in" \
    "^fakexr_vd\.dll\+0x[0-9a-f]+; caught \(vr_xr_guard 1\)" \
    "Retrying VK_FORMAT_R8G8B8A8_UNORM" "OpenXR: using VK_FORMAT_R8G8B8A8_UNORM" \
    "FAULTSTATUS" "implicit OpenXR API layers: [0-9]+ installed" "other programs' DLLs in the game" "last start: .*Virtual Desktop"
check "$OUT/fault_srgb_openxr.txt" "the requests logged before each call, the retry's too" "API layers: [0-9]+ on" "Vulkan 1.1 to 1.3, XR_KHR_vulkan_enable" \
    "xrCreateSession \(Vulkan" "xrCreateSwapchain \(left eye\): requesting 400x440 VK_FORMAT_R8G8B8A8_SRGB \(0x2b\), usage 0xe9, 1 sample" \
    "xrCreateSwapchain \(left eye\): xrEnumerateSwapchainImages \(3 Vulkan images\)" "crashed inside xrEnumerateSwapchainImages" \
    "xrCreateSwapchain \(left eye\): requesting 400x440 VK_FORMAT_R8G8B8A8_UNORM" "xrCreateSwapchain \(right eye\): 400x440 VK_FORMAT_R8G8B8A8_UNORM, 3 images" "OpenXR: started"
check "$LOG" "the fake runtime crashed once, then made the VK_FORMAT_R8G8B8A8_UNORM swapchains" "fakexr_vd xrEnumerateSwapchainImages: crashing" \
    "fakexr_vd xrCreateSwapchain 400x440 format 0x25" "fakexr_vd xrCreateSwapchain 400x440 format 0x25"
# b: every VDXR swapchain crashes (FAKEXR_FAULT_IMAGES): VDXR given up (destroyed, guarded), Auto on to SteamVR's fake; a
# crash later: the report's VR line names the runtime, the headset and the layers.
: > "$LOG"
unset FAKEXR_FAULT_SRGB
export FAKEXR_FAULT_IMAGES=fakexr_vd
bash "$KIT/run.sh" "$NAME" -Script "$P;vr_crash_test av" -Full -Filter "OpenXR|VR:|ENGINE CRASH|crash" > "$OUT/fault_all.log"
unset FAKEXR_FAULT_IMAGES FAKEXR_HEADSET
L="$OUT/fault_all.log"
check $L "every swapchain crashing: that runtime given up, the next one started" "trying Virtual Desktop" \
    "crashed inside xrEnumerateSwapchainImages" "Retrying VK_FORMAT_R8G8B8A8_UNORM" "crashed inside xrEnumerateSwapchainImages" \
    "Virtual Desktop \(VDXR\) failed to start" "VR: FakeXR fakexr_vd [0-9.]+ crashed \(xrEnumerateSwapchainImages: an access violation" \
    "the game caught it and tries the next runtime" \
    "trying SteamVR" "OpenXR runtime: FakeXR fakexr_steam"
check $L "the crash report's VR line" "ENGINE CRASH" "VR: OpenXR FakeXR fakexr_steam [0-9.]+ \(SteamVR\); API layers: [0-9]+ on; overlays/hooks: .*headset \"FakeXR headset\""
check "$LOG" "VDXR's fake destroyed after its crashes, SteamVR's made" "fakexr_vd xrEnumerateSwapchainImages: crashing" \
    "fakexr_vd xrEnumerateSwapchainImages: crashing" "fakexr_vd xrDestroySession" "fakexr_vd xrDestroyInstance" "fakexr_steam xrCreateInstance"
# c: a session started after Vulkan cannot use an extension the device was not created with.
: > "$LOG"
export FAKEXR_HEADSET=fakexr_steam FAKEXR_MISSING_EXTENSION=fakexr_steam
S="vr_xr_test 1;vr_xr_runtime 2;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_backend openxr;wait30;toggleconsole;quit"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "OpenXR|VR:" > "$OUT/missingvk.log"
unset FAKEXR_HEADSET FAKEXR_MISSING_EXTENSION
cp -f "$XRLOG" "$OUT/missingvk_openxr.txt"
check "$OUT/missingvk_openxr.txt" "late start: explain the missing Vulkan extension" "Vulkan instance lacks VK_FAKE_unavailable. Restart the game with the headset on"
if grep -q "xrCreateSession" "$LOG"; then echo "FAIL: a session with missing extensions"; fails=$((fails + 1)); else echo "PASS: an incompatible Vulkan device refused before xrCreateSession"; fi
fi
if want 8; then
# 8. Diagnostics mode (-diagnostics): <game folder>/diagnostics/<date>_<time> gets the console, Vulkan validation (a
# message of the game's own first), the OpenXR debug messenger's messages (the fake runtime's with FAKEXR_DEBUG_UTILS,
# and the loader's), what is said to a debugger, the crash report, the logs copied; off by default: no folder.
export FAKEXR_LOG="$(cygpath -w "$OUT/diag_fake.log")" FAKEXR_HEADSET=fakexr_steam FAKEXR_DEBUG_UTILS=fakexr_steam
DIAGS="C:/OHWorkspace/qvr-kit/bases/$NAME/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/diagnostics"
before=$(ls "$DIAGS" 2>/dev/null | wc -l)
S="vr_xr_test 1;vr_xr_runtime 2;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_backend openxr;map start;wait60;vr_diagnostics_status;vr_crash_test av"
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -ExtraArgs "-diagnostics" -Filter "iagnostics|ENGINE CRASH" > "$OUT/diag.log"
unset FAKEXR_HEADSET FAKEXR_DEBUG_UTILS
DIAG="$DIAGS/$(ls "$DIAGS" | tail -1)"
check "$DIAG/console.log" "diagnostics: the console" "Diagnostics mode \(-diagnostics\): logs go to .*diagnostics" "Diagnostics mode on"
check "$DIAG/vulkan_debug.log" "diagnostics: validation status" "Vulkan: Validation (enabled|layer unavailable)"
check "$DIAG/openxr_debug.log" "diagnostics: the OpenXR messenger" "debug messenger: on \(XR_EXT_debug_utils\)" \
    "\[info\] FAKEXR-hello xrCreateDebugUtilsMessengerEXT \(1 so far\)" "OpenXR-Loader" "step: xrCreateSession"
check "$DIAG/diagnostics.txt" "diagnostics: the summary, the logs copied after the crash" "diagnostics \(-diagnostics\)" \
    "debug_output.log: OutputDebugString .*: caught" "Ended: a crash" "Logs copied:" "startup_steps.log -> startup_steps.log"
if ls "$DIAG"/crash/*.txt > /dev/null 2>&1 && [ -f "$DIAG/debug_output.log" ]; then echo "PASS: diagnostics: the crash report and debug_output.log in the folder"
else echo "FAIL: diagnostics: no crash report or debug_output.log in $DIAG"; fails=$((fails + 1)); fi
# Khronos' core validation layer (quakevr/xr_layers): loaded in diagnostics mode, its log written; a normal run that starts
# VR and crashes has no such module in its report.
check "$DIAG/openxr_debug.log" "diagnostics: the core validation layer on" "core validation: ON \(openxr_validation.log\)"
check "$DIAG/openxr_validation.log" "diagnostics: openxr_validation.log" "Known false positive" "Core Validation Layer is initialized"
if grep -q -i "xr_layers.XrApiLayer_core_validation.dll" "$DIAG"/crash/*.txt; then echo "PASS: diagnostics: the validation layer's DLL in the crash report's modules"
else echo "FAIL: diagnostics: no XrApiLayer_core_validation.dll in $DIAG/crash"; fails=$((fails + 1)); fi
CRASHES="$KIT/bases/$NAME/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/crash"
export FAKEXR_HEADSET=fakexr_steam
bash "$KIT/run.sh" "$NAME" -Script "$S" -Full -Filter "ENGINE CRASH" > "$OUT/diag_normal.log"
unset FAKEXR_HEADSET
R=$(ls -t "$CRASHES"/*.txt | head -1)
if grep -q -i "openxr_loader.dll" "$R" && ! grep -q -i "XrApiLayer_core_validation" "$R"; then echo "PASS: no validation layer outside diagnostics mode"
else echo "FAIL: the normal run's report $R: the loader missing or the validation layer loaded"; fails=$((fails + 1)); fi
mid=$(ls "$DIAGS" | wc -l)
bash "$KIT/run.sh" "$NAME" -Script "wait5;toggleconsole;quit" -Filter "iagnostics" > /dev/null
after=$(ls "$DIAGS" | wc -l)
if [ "$mid" -eq $((before + 1)) ] && [ "$after" -eq "$mid" ]; then echo "PASS: diagnostics: one folder for -diagnostics, none without"
else echo "FAIL: diagnostics folders: $before -> $mid -> $after"; fails=$((fails + 1)); fi
fi
if want 9; then
# 9. The vendors' controller profiles (vr_xr_vendor_profiles, archive/ROUND22.md "Menu on any controller"): offered, each
# extension enabled and its profile's bindings suggested (with its menu button); vr_xr_vendor_profiles 0: none asked;
# a runtime turning a path down (FAKEXR_REJECT_PATH): the profile's basic bindings, without the menu button.
VEXT="XR_BD_controller_interaction,XR_HTC_vive_cosmos_controller_interaction,XR_HTC_vive_focus3_controller_interaction"
VEXT="$VEXT,XR_EXT_hp_mixed_reality_controller,XR_EXT_samsung_odyssey_controller,XR_VALVE_frame_controller_interaction"
LOG="$OUT/vendor_fake.log"; : > "$LOG"
# (The hands played as the Steam Frame's controllers: the Frame's profile is a full one, no limited-controls warning.)
export FAKEXR_LOG="$(cygpath -w "$LOG")" FAKEXR_HEADSET=fakexr_steam FAKEXR_EXTENSIONS="$VEXT" FAKEXR_PROFILE=frame_controller_valve
S="vr_xr_test 1;vr_xr_runtime 2;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe"
bash "$KIT/run.sh" "$NAME" -Script "$S;vr_backend openxr;wait30;toggleconsole;quit" -Full -Filter "OpenXR: started" > "$OUT/vendor.log"
unset FAKEXR_PROFILE
cp -f "$XRLOG" "$OUT/vendor_openxr.txt"
check "$OUT/vendor_openxr.txt" "vendor profiles: each extension enabled" "XR_BD_controller_interaction controller profile enabled" \
    "XR_HTC_vive_cosmos_controller_interaction controller profile enabled" "XR_HTC_vive_focus3_controller_interaction controller profile enabled" \
    "XR_EXT_hp_mixed_reality_controller controller profile enabled" "XR_EXT_samsung_odyssey_controller controller profile enabled" \
    "XR_VALVE_frame_controller_interaction controller profile enabled"
check "$OUT/vendor_openxr.txt" "vendor profiles: each one's bindings suggested" "bindings suggested for /interaction_profiles/bytedance/pico_neo3_controller" \
    "bindings suggested for /interaction_profiles/bytedance/pico4_controller" "bindings suggested for /interaction_profiles/htc/vive_cosmos_controller" \
    "bindings suggested for /interaction_profiles/htc/vive_focus3_controller" "bindings suggested for /interaction_profiles/hp/mixed_reality_controller" \
    "bindings suggested for /interaction_profiles/samsung/odyssey_controller" "bindings suggested for /interaction_profiles/valve/frame_controller_valve" \
    "OpenXR: started"
check "$LOG" "vendor profiles: the runtime got them" "pico_neo3_controller: 29 bindings" "pico4_controller: 29 bindings" \
    "vive_cosmos_controller: 23 bindings" "vive_focus3_controller: 27 bindings" "hp/mixed_reality_controller: 22 bindings" \
    "samsung/odyssey_controller: 22 bindings" "valve/frame_controller_valve: 30 bindings"
# The Steam Frame's (from PR #75, by Kasper Olesen): its buttons as the game's, the menu on the left view button.
check "$LOG" "Steam Frame: played as its own profile, its buttons bound" \
    "played as /interaction_profiles/valve/frame_controller_valve, bound: .*left/input/dpad_down/click.*right/input/a/click.*left/input/view/click"
check "$OUT/vendor_openxr.txt" "Steam Frame: the hands' profile said" "hand's controller profile: /interaction_profiles/valve/frame_controller_valve"
if grep -q "WARNING: OpenXR: the runtime plays" "$OUT/vendor_openxr.txt"; then echo "FAIL: Steam Frame: the limited-controls warning"; fails=$((fails + 1))
else echo "PASS: Steam Frame: a full profile, no limited-controls warning"; fi
: > "$LOG"
bash "$KIT/run.sh" "$NAME" -Script "$S;vr_xr_vendor_profiles 0;vr_backend openxr;wait30;toggleconsole;quit" -Full -Filter "OpenXR: started" > "$OUT/vendor0.log"
if grep -q "bytedance\|vive_cosmos\|vive_focus3\|hp/mixed\|samsung\|frame_controller" "$LOG"; then echo "FAIL: vr_xr_vendor_profiles 0 still asked for a vendor profile"; fails=$((fails + 1))
else echo "PASS: vr_xr_vendor_profiles 0: no vendor profile asked"; fi
: > "$LOG"
export FAKEXR_EXTENSIONS=XR_BD_controller_interaction FAKEXR_REJECT_PATH=left/input/menu/click
bash "$KIT/run.sh" "$NAME" -Script "$S;vr_backend openxr;wait30;toggleconsole;quit" -Full -Filter "OpenXR: started" > "$OUT/vendorreject.log"
cp -f "$XRLOG" "$OUT/vendorreject_openxr.txt"
check "$OUT/vendorreject_openxr.txt" "vendor profiles: a path turned down, only that one dropped" \
    "pico_neo3_controller: /user/hand/left/input/menu/click turned down by the runtime" \
    "bindings suggested for /interaction_profiles/bytedance/pico_neo3_controller \(28 of 29: 1 turned down\)" "OpenXR: started"
check "$LOG" "vendor profiles: every binding but the menu button" "pico_neo3_controller: /user/hand/left/input/menu/click turned down" \
    "pico_neo3_controller: 28 bindings"
unset FAKEXR_EXTENSIONS
# 9b. A runtime turning down some of Touch's paths (1.0.1, archive/ROUND22.md "Controls as if another controller": one bad path
# lost the whole profile, and the runtime played Quest controllers as another): the finger sensors turned down, the
# rest of Touch kept (grips, A/B/X/Y, triggers), the runtime plays the hands as Touch, the game logs the profile and the
# controller keys. Then every full profile turned down: the simple controller, and the limited-controls warning.
: > "$LOG"
export FAKEXR_REJECT_PATH="oculus/touch=thumbstick/touch;oculus/touch=trigger/touch"
bash "$KIT/run.sh" "$NAME" -Script "$S;vr_backend openxr;wait30;toggleconsole;quit" -Full -Filter "OpenXR: started" > "$OUT/touchreject.log"
cp -f "$XRLOG" "$OUT/touchreject_openxr.txt"
check "$OUT/touchreject_openxr.txt" "Touch: its finger sensors turned down, the rest kept" \
    "touch_controller: /user/hand/left/input/thumbstick/touch turned down by the runtime" \
    "bindings suggested for /interaction_profiles/oculus/touch_controller \(25 of 29: 4 turned down\)" \
    "the (left|right) hand's controller profile: /interaction_profiles/oculus/touch_controller" \
    "the controller keys: LTRIGGER \"\+offhandattack\".*LSHOULDER \"\+graboff\".*ABUTTON \"\+jump\""
check "$LOG" "Touch: the runtime holds grips, triggers, A/B/X/Y" \
    "played as /interaction_profiles/oculus/touch_controller, bound: .*right/input/trigger/value.*left/input/squeeze/value.*right/input/squeeze/value.*left/input/x/click.*right/input/a/click.*right/input/b/click"
if grep "played as /interaction_profiles/oculus/touch_controller" "$LOG" | grep -q "thumbstick/touch\|trigger/touch"; then
    echo "FAIL: Touch: a turned-down path still bound"; fails=$((fails + 1))
else echo "PASS: Touch: the turned-down paths left out"; fi
: > "$LOG"
export FAKEXR_REJECT_PATH="oculus/touch=/user;microsoft=/user;index=/user;vive_controller=/user"
bash "$KIT/run.sh" "$NAME" -Script "$S;vr_backend openxr;wait30;toggleconsole;quit" -Full -Filter "OpenXR: started" > "$OUT/simple.log"
cp -f "$XRLOG" "$OUT/simple_openxr.txt"
check "$OUT/simple_openxr.txt" "every full profile turned down: the simple controller, said" \
    "no bindings for /interaction_profiles/oculus/touch_controller: the runtime does not have it" \
    "WARNING: OpenXR: the runtime plays the (left|right) controller as /interaction_profiles/khr/simple_controller"
unset FAKEXR_HEADSET FAKEXR_REJECT_PATH
# 9c. Gamepad bindings over the VR ones (Ironwail's own: the grips weapon cycling, no grab on any controller key):
# vr_startgame's check (vr_bindings_check here) sets vr_bindings.cfg again.
bash "$KIT/run.sh" "$NAME" -Script "bind LTRIGGER +jump;unbind LSHOULDER;unbind RSHOULDER;vr_bindings_check;wait5;bind LSHOULDER;bind RSHOULDER;bind LTRIGGER;toggleconsole;quit" \
    -Filter "grab on any controller key|LSHOULDER|RSHOULDER|LTRIGGER" > "$OUT/guard.log"
check "$OUT/guard.log" "gamepad bindings: the VR ones set again" "no grab on (any controller key|either controller's keys) \(LTRIGGER \"\+jump\"" \
    "\"LSHOULDER\" = \"\+graboff\"" "\"RSHOULDER\" = \"\+grabmain\"" "\"LTRIGGER\" = \"\+offhandattack\""
fi
if want 10; then
# 10. The runtime ending the session (FAKEXR_END at xrWaitFrame 150, archive/ROUND22.md "Exit from the runtime's menu"): exit (the
# player quit the game from SteamVR's dashboard: STOPPING, then EXITING after xrEndSession): the game quits at once
# (vr_xr_exit_quits 1; the script's own echo never comes), the session and instance destroyed; vr_xr_exit_quits 0: flat;
# restart (READY again after IDLE): the session begun again, the game in VR; loss and instanceloss: flat, said why.
P="vr_xr_test 1;vr_xr_runtime 2;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_backend openxr;map start"
export FAKEXR_HEADSET=fakexr_steam
for kind in exit exit0 restart loss instanceloss; do
    LOG="$OUT/end_${kind}_fake.log"; : > "$LOG"
    export FAKEXR_LOG="$(cygpath -w "$LOG")" FAKEXR_END="150:${kind%0}"
    q=1; [ "$kind" = exit0 ] && q=0
    bash "$KIT/run.sh" "$NAME" -Script "$P;vr_xr_exit_quits $q;wait400;echo STILLRUNNING;vr_xr_exit_quits 1;toggleconsole;quit" -Full         -Filter "VR: |STILLRUNNING|^exit=|TIMEOUT|ENGINE" > "$OUT/end_$kind.log"
    cp -f "$XRLOG" "$OUT/end_${kind}_openxr.txt"
done
unset FAKEXR_HEADSET FAKEXR_END
# (The states in qvr_openxr.txt: the console wraps the long line.)
L="$OUT/end_exit.log"
check $L "exit from the runtime's menu: the game quits" "^exit=0" "VR: the runtime asked the game to exit: quitting \(vr_xr_exit_quits 1\)" \
    "VR: stopping openxr backend"
if grep -q "STILLRUNNING" $L; then echo "FAIL: the game ran on after the runtime's exit"; fails=$((fails + 1)); else echo "PASS: quit at the runtime's exit, not the script's"; fi
check "$OUT/end_exit_fake.log" "exit: the session ended, then destroyed with the instance" "the session ends: exit" "xrEndSession$" \
    "xrDestroySession" "xrDestroyInstance"
if grep -q "NOT_STOPPING" "$OUT"/end_*_fake.log; then echo "FAIL: xrEndSession outside STOPPING"; fails=$((fails + 1)); else echo "PASS: xrEndSession only when STOPPING"; fi
check "$OUT/end_exit_openxr.txt" "exit: qvr_openxr.txt names the states" "session STOPPING" "session ended \(xrEndSession\): waiting for the runtime" \
    "session IDLE" "session EXITING" "the runtime asks the game to exit \(states: .*STOPPING > IDLE > EXITING\)" \
    "VR: the runtime asked the game to exit: quitting" "VR: the session's last states: .*FOCUSED > VISIBLE > SYNCHRONIZED > STOPPING > IDLE > EXITING$"
check "$OUT/end_exit0.log" "vr_xr_exit_quits 0: flat" "VR: the runtime asked the game to exit: playing flat \(vr_xr_exit_quits 0" \
    "VR: stopping openxr backend" "STILLRUNNING"
check "$OUT/end_restart_openxr.txt" "restart: the session begun again" "session STOPPING" "session ended \(xrEndSession\)" "session IDLE" \
    "session READY" "session SYNCHRONIZED" "session FOCUSED"
check "$OUT/end_restart.log" "restart: the game plays on in VR" "STILLRUNNING" "VR: stopping openxr backend"
if grep -q "session lost\|asked the game to exit" "$OUT/end_restart.log"; then echo "FAIL: restart taken for an end"; fails=$((fails + 1)); else echo "PASS: restart: no end said"; fi
check "$OUT/end_loss.log" "loss: flat, said why" "VR: openxr session lost: playing flat" "VR: stopping openxr backend" "STILLRUNNING"
check "$OUT/end_loss_openxr.txt" "loss: the states" "session loss pending" "VR: the session's last states: .*FOCUSED > LOSS_PENDING$"
check "$OUT/end_instanceloss.log" "instance loss: flat, said why" "VR: openxr session lost: playing flat" "VR: stopping openxr backend" "STILLRUNNING"
check "$OUT/end_instanceloss_openxr.txt" "instance loss: the states" "instance loss pending" "VR: the session's last states: .*FOCUSED > INSTANCE_LOSS_PENDING$"
fi
if want 11; then
# 11. The headset taken off (XR_EXT_user_presence, vr_xr_user_presence; from PR #75, by Kasper Olesen): the runtime
# offers the extension, its system the sensor; the headset off for xrWaitFrame 200-300 (FAKEXR_UNWORN): a single player
# game paused as by the runtime's menu, the frames held, resumed once it is back on (the run ends there: -QuitOn);
# vr_xr_user_presence 0: the game plays on (ends at its own quit, wait1000 after the map: the headset back on by then).
# The paused run is a player's session: vr_fixed_frames 0 (a scripted run's vr_fixed_frames 1 ignores the sensor).
# Unmanned runs (a headset on a desk) play on with vr_xr_user_presence 1: a scripted test (run.sh's vr_fixed_frames 1)
# and -unattended (the Quest's perf scripts) with vr_fixed_frames 0; each logs why it ignored the sensor.
LOG="$OUT/presence_fake.log"; : > "$LOG"
export FAKEXR_LOG="$(cygpath -w "$LOG")" FAKEXR_HEADSET=fakexr_steam FAKEXR_EXTENSIONS=XR_EXT_user_presence FAKEXR_UNWORN=200-300
unset FAKEXR_FAIL_INSTANCE FAKEXR_D3D11 FAKEXR_EYE FAKEXR_UNFOCUS FAKEXR_REJECT_PATH FAKEXR_PROFILE
P="vr_xr_test 1;vr_xr_runtime 0;vr_xr_runtime_fallback 0;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_xr_unfocused_pause 1;vr_xr_unfocused 1"
bash "$KIT/run.sh" "$NAME" -Script "$P;vr_fixed_frames 0;vr_xr_user_presence 1;vr_backend openxr;map start;wait3000;echo presence: timed out;toggleconsole;quit" \
    -Full -QuitOn "VR: the game resumed|presence: timed out" -Filter "VR: the|session lost|presence" > "$OUT/presence_on.log"
cp -f "$XRLOG" "$OUT/presence_on_openxr.txt"
bash "$KIT/run.sh" "$NAME" -Script "$P;vr_xr_user_presence 1;vr_backend openxr;map start;wait1000;toggleconsole;quit" \
    -Full -Filter "VR: the|session lost|presence" > "$OUT/presence_scripted.log"
cp -f "$XRLOG" "$OUT/presence_scripted_openxr.txt"
bash "$KIT/run.sh" "$NAME" -Script "$P;vr_fixed_frames 0;vr_xr_user_presence 1;vr_backend openxr;map start;wait1000;toggleconsole;quit" \
    -ExtraArgs "-unattended" -Full -Filter "VR: the|session lost|presence" > "$OUT/presence_unattended.log"
cp -f "$XRLOG" "$OUT/presence_unattended_openxr.txt"
for run in scripted:"a scripted run, vr_fixed_frames 1" unattended:"-unattended, an unmanned run"; do
    tag=${run%%:*} why=${run#*:}
    check "$OUT/presence_${tag}.log" "user presence: $why: ignored, the game plays on" \
        "VR: the headset was taken off, ignored \($why\)"
    if grep -q "VR: the game paused\|VR: the headset was taken off$" "$OUT/presence_${tag}.log"; then
        echo "FAIL: user presence: $why: paused"; fails=$((fails + 1))
    fi
done
check "$OUT/presence_unattended_openxr.txt" "user presence: -unattended logged at the start" \
    "OpenXR: user presence \(XR_EXT_user_presence\): on: .*; ignored for this run \(-unattended\)"
bash "$KIT/run.sh" "$NAME" -Script "$P;vr_xr_user_presence 0;vr_backend openxr;map start;wait1000;toggleconsole;quit" \
    -Full -Filter "VR: the|session lost|presence" > "$OUT/presence_off.log"
cp -f "$XRLOG" "$OUT/presence_off_openxr.txt"
unset FAKEXR_HEADSET FAKEXR_EXTENSIONS FAKEXR_UNWORN
check "$OUT/presence_on_openxr.txt" "user presence: the extension and the sensor" "OpenXR: user presence \(XR_EXT_user_presence\): on"
check "$OUT/presence_on.log" "user presence: the headset off pauses the game, back on resumes it" "VR: the headset was taken off$" \
    "VR: the game paused at [0-9.]+ s" "VR: the headset is back on" "VR: the game resumed after [0-9.]+ s, [0-9]+ frames: game time ([0-9.]+) -> \1;"
check "$OUT/presence_on_openxr.txt" "user presence: the frames held while off" "user presence: the headset taken off$" \
    "user presence: the headset back on \((9[0-9]|10[0-9]) frames held while off\)"
if grep -q "^presence: timed out" "$OUT/presence_on.log"; then echo "FAIL: user presence: timed out"; fails=$((fails + 1)); fi
check "$OUT/presence_off_openxr.txt" "vr_xr_user_presence 0: the event logged, ignored" \
    "user presence: the headset taken off \(ignored: vr_xr_user_presence 0" "user presence: the headset back on \(0 frames held"
if grep -q "VR: the game paused\|VR: the headset was taken off$" "$OUT/presence_off.log"; then echo "FAIL: vr_xr_user_presence 0: paused"; fails=$((fails + 1))
else echo "PASS: vr_xr_user_presence 0: the game plays on"; fi
fi
if want 12; then
# 12. An implicit API layer that stops VR (a player's VDXR: xrCreateSession gave -6): the same runtime once more without the
# layers, that start only. Fake manifests (vr_xr_test_layers: the loader never sees them), the fake runtime failing until the
# layer's own variable is set (FAKEXR_LAYER_SWITCH). The games run side by side, each with its fake runtime's log.
W="$OUT/layers"; mkdir -p "$W"
layer() { # layer <file> <name> [disable_environment]
    printf '{\n  "file_format_version": "1.0.0",\n  "api_layer": {\n    "name": "%s",\n    "library_path": "./%s.dll"%s\n  }\n}\n' \
        "$2" "$1" "${3:+,
    \"disable_environment\": \"$3\"}" > "$W/$1.json"
}
layer bad XR_APILAYER_TEST_bad DISABLE_QVR_TEST_BAD
layer good XR_APILAYER_TEST_good DISABLE_QVR_TEST_GOOD
layer fixed XR_APILAYER_TEST_fixed
unset FAKEXR_FAIL_INSTANCE FAKEXR_D3D11 FAKEXR_EYE FAKEXR_UNFOCUS FAKEXR_SYSTEM FAKEXR_EXTENSIONS FAKEXR_REJECT_PATH FAKEXR_PROFILE
P="vr_xr_test 1;vr_xr_runtime 1;vr_xr_test_runtimes \"$VD\";vr_xr_test_active \"$VD\";vr_xr_test_processes VirtualDesktop.Streamer.exe"
layered() { # layered <tag> <layers> <script before the start> <script after it> [VAR=value...]
    local tag="$1" list="$2" before="$3" after="$4"; shift 4
    : > "$W/${tag}_fake.log"
    env FAKEXR_LOG="$(cygpath -w "$W/${tag}_fake.log")" "$@" bash "$KIT/run.sh" "$NAME" -QuitOn "^layers_done" -Timeout 120 -Full \
        -Script "$P;vr_xr_test_layers \"$list\";${before}vr_backend openxr;wait20;vr_startmode_status;${after}echo layers_done" \
        -Filter "OpenXR|VR|^startmode|LAYERS|vr_xr_api_layers|XR_APILAYER|one of them" > "$W/$tag.log" 2>&1
}
made() { # made <tag> <n> <what>: the fake runtime's instances
    local n; n=$(grep -c "xrCreateInstance" "$W/$1_fake.log")
    if [ "$n" -eq "$2" ]; then echo "PASS: $3: $n"; else echo "FAIL: $3: $n, not $2"; fails=$((fails + 1)); fi
}
BAD="FAKEXR_HEADSET=fakexr_vd FAKEXR_FAIL_SESSION=fakexr_vd"
OFF="FAKEXR_LAYER_SWITCH=DISABLE_QVR_TEST_BAD"
layered works "$W/good.json,$W/bad.json,$W/fixed.json" "" "vr_xr_api_layers;echo LAYERS2;vr_restart;wait20;" $BAD $OFF &
layered one "$W/bad.json" "" "" $BAD $OFF &
layered fails "$W/bad.json" "" "" $BAD &
layered crash "$W/bad.json" "" "" FAKEXR_HEADSET=fakexr_vd FAKEXR_FAULT_IMAGES=fakexr_vd $OFF &
wait
# The instance itself: a layer stops it (the runtime is there, it lists its extensions); then no runtime there at all (its
# manifest names a library that doesn't exist): the same -51, one try.
mkdir -p "$W/gone"
printf '{\n  "file_format_version": "1.0.0",\n  "runtime": {\n    "library_path": "./no_such_runtime.dll"\n  }\n}\n' > "$W/gone/virtualdesktop-openxr.json"
layered instance "$W/bad.json" "" "" FAKEXR_HEADSET=fakexr_vd FAKEXR_FAIL_INSTANCE=fakexr_vd $OFF &
layered gone "$W/bad.json" "vr_xr_test_runtimes \"$W/gone/virtualdesktop-openxr.json\";vr_xr_test_active \"\";" "" $OFF &
layered none "" "" "" $BAD &
layered switched "$W/bad.json" "vr_xr_api_layers 0;" "vr_xr_api_layers 1;" $BAD &
layered fixed "$W/fixed.json" "" "" $BAD &
layered nohmd "$W/bad.json" "" "" FAKEXR_EYE=400x440 &
wait
L="$W/works.log"
check $L "a layer stops the session: VR starts without the layers, said" "xrCreateSession failed: XR_ERROR_INITIALIZATION_FAILED \(-6\)" \
    "can't turn off .*: XR_APILAYER_TEST_fixed" "once more without the API layers" "API layer XR_APILAYER_TEST_good off for this start" \
    "API layer XR_APILAYER_TEST_bad off for this start" "VR started without the add-on layers XR_APILAYER_TEST_good" "VR: started openxr" \
    "^startmode: settled, flat play off, VR on" "\"vr_xr_api_layers\" is \"1\""
check $L "... that start only: on again at the next one" "LAYERS2" "xrCreateSession failed" "once more without the API layers" "VR: started openxr"
made works 4 "... two tries a start, two starts"
check "$W/one.log" "one layer: named as the one" "VR started without the add-on layer XR_APILAYER_TEST_bad: it stopped VR"
check "$W/fails.log" "it fails both ways: the flat screen, the first try's reason" "once more without the API layers" "failed without the API layers too" \
    "failed to start openxr" "^startmode: reason: VR session setup failed.*VDXR / session / XR -6"
made fails 2 "... two tries, no more"
check "$W/crash.log" "a crash in the swapchains: the same" "crashed inside xrEnumerateSwapchainImages" "tries it again without the API" "VR started without the add-on layer"
check "$W/instance.log" "a layer stops the instance: the same" "xrCreateInstance failed: XR_ERROR_RUNTIME_UNAVAILABLE" "once more without the API layers" \
    "VR started without the add-on layer XR_APILAYER_TEST_bad" "VR: started openxr"
# (The first start calls xrCreateInstance twice: its own retry without the debug messenger; the second start once.)
made instance 3 "... two calls in the first start, one in the second"
check "$W/gone.log" "no runtime there: the flat screen" "xrCreateInstance failed: XR_ERROR_RUNTIME_UNAVAILABLE" "failed to start openxr"
if grep -q "once more without" "$W/gone.log"; then echo "FAIL: no runtime there: tried again"; fails=$((fails + 1)); else echo "PASS: ... one try"; fi
for t in none:"no layers" switched:"the layers off already (vr_xr_api_layers 0)" fixed:"a layer without a switch" nohmd:"no headset"; do
    made "${t%%:*}" 1 "${t#*:}: one try"
done
check "$W/fixed.log" "a layer without a switch: named" "can't turn off .*: XR_APILAYER_TEST_fixed" "failed to start openxr"
fi
if want 13; then
# 13. A failed image wait leaves one acquired image. Wait again for that image before its release.
# Use asymmetric eye recommendations. The two eyes must agree on one size within both maxima.
for test in timeout:0:1 error:1:2; do
    kind="${test%%:*}"; rest="${test#*:}"; multi="${rest%:*}"; layers="${rest#*:}"
    tag="$OUT/wait_$kind"
    : > "$tag.fake"
    script="vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes \"vrserver.exe\""
    script="$script;vr_multiview $multi;vr_backend openxr;vr_enabled 1;sv_autosave 0;vr_dynres 0;vr_setup_pending 0;vr_render_scale 1"
    XR_RUNTIME_JSON="$(cygpath -w "$ST")" FAKEXR_HEADSET=fakexr_steam FAKEXR_LOG="$(cygpath -w "$tag.fake")" \
        FAKEXR_EYE=320x352 FAKEXR_RIGHT_EYE=400x304 FAKEXR_WAIT_RETRY="$kind" \
        bash "$KIT/run.sh" "$NAME" -Draw -RealTime -Script "$script;wait25;map e1m1;wait60;echo RETRY_DONE;quit" \
        -Timeout 120 -Filter "VR:|OpenXR:|RETRY_DONE|Sys_Error|Host_Error|exit=" > "$tag.log" 2>&1
    check "$tag.log" "image wait $kind, asymmetric views" "OpenXR: recommended 400x352 per eye, largest 640x608" "RETRY_DONE"
    check "$tag.fake" "image wait $kind, $layers layer(s)" "xrCreateSwapchain 400x352 .*layers $layers" \
        "image wait (timed out|failed)" "retried wait on the same acquisition" "released after wait retry" \
        "xrDestroySession: .* [1-9][0-9]* projection layers \\(0 without"
    if grep -qE 'bad acquire|bad release|LAYER_INVALID' "$tag.fake" || grep -qE 'Sys_Error|Host_Error|XR_ERROR_CALL_ORDER_INVALID' "$tag.log"; then
        echo "FAIL: image wait $kind, invalid call order or failed frame"
        fails=$((fails + 1))
    fi
done
fi
if want 14; then
# 14. With only Vulkan enable2, the runtime must have created both Vulkan objects.
# The same fake headset is available at launch and when switching from the mock later.
tag="$OUT/enable2"
script="vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$OT\";vr_xr_test_active \"$OT\";vr_xr_test_processes \"\";vr_backend openxr;vr_enabled 1;wait30;echo ENABLE2_DONE;quit"
vk2case() {
    local log="$tag-$1" mode="$1"
    shift
    : > "$log.fake"
    XR_RUNTIME_JSON="$OT" FAKEXR_HEADSET=fakexr_other FAKEXR_ONLY_VK2=fakexr_other FAKEXR_LOG="$log.fake" \
        bash "$KIT/run.sh" "$NAME" -Draw -Script "$script" "$@" -Timeout 90 -Filter "VR:|OpenXR:|ENABLE2_DONE|Sys_Error|Host_Error|exit=" > "$log.log" 2>&1
    check "$log.log" "enable2 $mode completes" "ENABLE2_DONE"
}
vk2case late
check "$XRLOG" "enable2 only, late start explains restart" "requires Vulkan creation through OpenXR.*Restart"
if grep -q "xrCreateSession" "$tag-late.fake"; then
    echo "FAIL: an enable2-only session used a pre-existing non-XR device"
    ((fails+=1))
else
    echo "PASS: no session on a pre-existing non-XR device"
fi
vk2case early -ExtraArgs "+vr_backend openxr"
check "$tag-early.fake" "enable2 startup creates both objects before the session" "xrCreateVulkanInstanceKHR" "xrCreateVulkanDeviceKHR" "xrCreateSession"
fi
echo "xr_runtime_test: $fails failed"
exit $((fails > 0))
