#!/bin/bash
# startmode_test.sh <agent> [case...] -- VR or flat screen at the start (Quake/vr/vr_startmode.cpp, LAUNCH_FLAGS.md),
# headless: the question forced in a test run (+vr_startmode_test 1), answered with the menu's own keys; no real OpenXR
# runtime is ever loaded (vr_xr_test 1, the fake runtime of Misc/quakevr/fakexr). Cases (default: all):
#   ask        the question is up and holds the VR start and the start map; Enter on Play in VR starts both
#   flat       Play on Flat Screen: flat play, no VR start
#   none       no answer: VR (vr_startmode_seconds 1)
#   remember   Remember My Choice + Flat Screen sets Start Game In; a start with it asks nothing
#   quiet      the starts that never ask: -vrmode, -flatscreenmode, both (flat), a test run as it is
#   fail       VR can't start: flat play on, the page and its reason; flat play's own checks then pass: what the hands hold
#              and shoot, pickups walked over, the mouse by what the hands hold, a punch; a save and its load, a level change
#   record     the Quake folder in Setup's record (install.json): there, absent, broken, without the folder, a folder gone
#   reasons    startup errors from real calls to fake runtimes, including retries and fallback
#   again      Try VR Again: fails again (the page is back), then works (the fake headset): VR on, flat play off
#   stop       the countdown stops at a key, a pad's button, a mouse moved; it doesn't by itself
#   look       pictures of both pages (scratch/startmode/look_*.png): 1920x1080, and 640x480 (the narrowest menu canvas)
# Prints PASS/FAIL, ends with `startmode: N passed, M failed`.
AGENT=${1:?agent}
shift
CASES=" ${*:-ask flat none remember quiet record fail reasons again stop look} "
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/startmode
mkdir -p "$S"
F="$TREE/scratch/fakexr"
ASK="+vr_startmode_test 1"
FILTER="^Start: |^basedir record|^RECORD|^startmode:|^VR: started|^Flat-screen play|VR start failed|failed to start|flatitems: [0-9]+|FAIL|^sm_|\"vr_start_in\"|no VR backend|^melee event|Host_Error|ENGINE CRASH|flatscreen play:"
want() { [[ "$CASES" == *" $1 "* ]]; }
run() { # run <tag> <extra args> <quit on> <script>
    bash $KIT/run.sh $AGENT -ExtraArgs "$2" -Script "$4" -QuitOn "$3" -Timeout 180 -Filter "$FILTER" ${OUT:+-Out "$OUT"} > "$S/$1.log" 2>&1
}
has() { check $(grep -aqE -- "$2" "$S/$1.log" && echo 1 || echo 0) "$1: $3"; }
hasnot() { check $(grep -aqE -- "$2" "$S/$1.log" && echo 0 || echo 1) "$1: $3"; }
# VR that can't start: the OpenXR backend with no runtime installed (the test environment).
NOVR="vr_xr_test 1; vr_xr_runtime 4; vr_xr_test_runtimes \"\"; vr_xr_test_active \"\"; vr_xr_test_processes \"\"; vr_backend openxr; wait20"

if want ask; then
    # (the key is the script's last line: vr_startgame, queued again by the answer, runs after it)
    run ask "$ASK" "^sm_done" "vr_startgame; wait20; vr_startmode_status; vr_mock_key escape; wait5; vr_startmode_status; echo sm_answer; vr_mock_key enter; wait10; vr_startmode_status; echo sm_done"
    has ask "^startmode: asking, flat play off, VR off, page question, start map held" "the question is up; VR and the start map wait"
    check $([ "$(grep -ac "^startmode: asking.*page question" "$S/ask.log")" = 2 ] && echo 1 || echo 0) "ask: Escape leaves it up"
    check $([ "$(grep -anE "^VR: started" "$S/ask.log" | head -1 | cut -d: -f1)" -gt "$(grep -an "^sm_answer" "$S/ask.log" | head -1 | cut -d: -f1)" ] 2>/dev/null && echo 1 || echo 0) "ask: VR starts after the answer, not before"
    has ask "^startmode: settled, flat play off, VR on, page none" "Play in VR: VR on, the page gone"
fi
if want flat; then
    run flat "$ASK" "^sm_done" "wait20; vr_mock_key downarrow; vr_mock_key enter; wait10; vr_startmode_status; vr_start_in; echo sm_done"
    has flat "^startmode: settled, flat play on, VR off, page none.*remembered 0" "Play on Flat Screen: flat play, nothing remembered"
    hasnot flat "^VR: started" "no VR start"
fi
if want none; then
    run none "$ASK" "^VR: started" "vr_startmode_seconds 1; wait9000; echo sm_never"
    has none "^Start: VR \(no answer\)" "VR without an answer"
    has none "^VR: started" "it starts"
fi
if want remember; then
    run remember "$ASK" "^sm_done" "wait20; vr_mock_key downarrow; vr_mock_key downarrow; vr_mock_key enter; wait5; vr_mock_key uparrow; vr_mock_key enter; wait10; vr_startmode_status; echo sm_done"
    has remember "^startmode: settled, flat play on, VR off, page none.*remembered 2" "Remember My Choice: Start Game In is Flat Screen"
    run remembered "$ASK" "^sm_done" "vr_start_in 2; wait20; vr_startmode_status; echo sm_done"
    has remembered "^Start: flat screen \(remembered" "a start with it says so"
    has remembered "^startmode: settled, flat play on, VR off, page none" "... and asks nothing"
    run remembervr "$ASK" "^sm_done" "vr_start_in 1; wait20; vr_startmode_status; echo sm_done"
    has remembervr "^startmode: settled, flat play off, VR on, page none" "VR remembered: VR, nothing asked"
fi
if want quiet; then
    Q="wait20; vr_startmode_status; echo sm_done"
    run quiet_vr "$ASK -vrmode" "^sm_done" "vr_start_in 2; $Q"
    has quiet_vr "^startmode: settled, flat play off, VR on, page none" "-vrmode: VR, whatever is remembered"
    run quiet_flat "$ASK -flatscreenmode" "^sm_done" "$Q"
    has quiet_flat "^startmode: settled, flat play on, VR off, page none" "-flatscreenmode: flat"
    run quiet_both "$ASK -vrmode -flatscreenmode" "^sm_done" "$Q"
    has quiet_both "^startmode: settled, flat play on, VR off, page none" "both: flat"
    run quiet_test "" "^sm_done" "$Q"
    has quiet_test "^startmode: settled, flat play off, VR on, page none" "a test run as it is: not asked"
fi
if want record; then
    W="$S/record"
    mkdir -p "$W/there" "$W/none" "$W/broken" "$W/nokey" "$W/gone" "$W/noquake" "$W/emptyquake"
    Q=$(cygpath -m "$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}")
    printf '{\n  "Schema": 1,\n  "QuakeDir": "%s"\n}\n' "$Q" > "$W/there/install.json"
    printf '{\n  "Schema": 1,\n  "QuakeDir": "%s' "$Q" > "$W/broken/install.json"
    printf '{\n  "Schema": 1\n}\n' > "$W/nokey/install.json"
    printf '{\n  "QuakeDir": "%s"\n}\n' "C:/no_such_folder_qvr/Quake" > "$W/gone/install.json"
    printf '{\n  "QuakeDir": "%s"\n}\n' "$W/emptyquake" > "$W/noquake/install.json"
    RS=""
    for c in there none broken nokey gone noquake; do RS="$RS; echo RECORD $c; vr_basedir_record \"$W/$c\""; done
    run record "" "^sm_done" "wait5$RS; echo sm_done"
    after() { grep -a -A1 "^RECORD $1 *$" "$S/record.log" | tail -1; }
    check $([[ "$(after there)" == "basedir record: $Q"* ]] && echo 1 || echo 0) "record: the folder Setup recorded"
    for c in none broken nokey; do check $([[ "$(after $c)" == "basedir record: none, the search"* ]] && echo 1 || echo 0) "record: $c: the engine's own search"; done
    for c in gone noquake; do check $([[ "$(after $c)" == "basedir record: no Quake there, the search"* ]] && echo 1 || echo 0) "record: $c: the engine's own search"; done
fi
if want fail; then
    run fail_page "$ASK -vrmode" "^sm_done" "$NOVR; vr_startmode_status; vr_flatplay_status; vr_mock_key escape; wait10; vr_startmode_status; echo sm_done"
    has fail_page "^startmode: settled, flat play on, VR failed, page failure" "flat play on, the page up"
    has fail_page "^startmode: reason: No VR app was found" "... with its reason"
    has fail_page "^startmode: settled, flat play on, VR failed, page none" "Escape: on with flat play"
    run fail_quiet "" "^sm_done" "$NOVR; vr_startmode_status; echo sm_done"
    has fail_quiet "^startmode: settled, flat play on, VR failed, page none" "a test run: flat play, no page"
    P="$NOVR; map e1m1; wait60; developer 1; god; notarget; vr_flat_autoreload 1"
    for t in 1 2 10; do
        run fail_items$t "" "flatitems: [0-9]+ passed" "$P; vr_flatitems_test $t"
        expect_verdict "$(cat "$S/fail_items$t.log")" flatitems "fail: flat play's own checks (flatitems $t)"
    done
    G="vr_test_spawn 0; vr_test_spawn_dist 16; impulse 241; wait5"
    run fail_punch "" "^sm_done" "$NOVR; map vrtesthall; god; notarget; developer 1; wait5; setpos 0 300 25 0 90 0; wait5; $G; vr_flat_punch main; wait40; echo sm_done"
    has fail_punch "^melee event" "the punch key's blow lands"
    run fail_save "" "^sm_done" "$NOVR; map e1m1; wait60; echo sm_saving; save qvr_startmode_test; wait10; load qvr_startmode_test; wait60; vr_startmode_status; changelevel e1m2; wait90; vr_startmode_status; vr_flatplay_status; echo sm_done"
    check $([ "$(grep -ac "^startmode: settled, flat play on" "$S/fail_save.log")" = 2 ] && echo 1 || echo 0) "fail: flat play goes on over a save and its load, and a level change"
    hasnot fail_save "Host_Error|ENGINE CRASH" "no error"
fi
if want reasons; then
    bash "$TREE/Misc/quakevr/fakexr/build.sh" "$TREE" || exit 1
    VD="$F/vd/virtualdesktop-openxr.json"
    ST="$F/steam/steamxr_win64.json"
    export FAKEXR_LOG="$(cygpath -w "$S/reasons.log")"
    unset FAKEXR_HEADSET FAKEXR_FAIL_INSTANCE
    VDONLY="vr_xr_test 1;vr_xr_runtime 1;vr_xr_test_runtimes \"$VD\";vr_xr_test_active \"$VD\";vr_xr_test_processes VirtualDesktop.Streamer.exe;vr_backend openxr;wait20;vr_startmode_status"
    run missing "$ASK -vrmode" "^sm_done" "$NOVR;vr_startmode_status;echo sm_done"
    has missing '^startmode: reason: No VR app was found.*OpenXR / Runtime selection' "no simulated manifest, no invented result"
    run headset "$ASK -vrmode" "^sm_done" "$VDONLY;echo sm_done"
    has headset '^startmode: reason: Headset unavailable.*VDXR / system / XR -35' "VDXR found no headset"
    has headset '^startmode: advice: Connect your headset in Virtual Desktop' "connection advice for actual VDXR headset failure"
    export FAKEXR_FAIL_INSTANCE=fakexr_vd
    OUT="$S/reason_vd.png" run instance "$ASK -vrmode" "^sm_done" "vid_width 640;vid_height 480;vid_restart;wait30;$VDONLY;screenshot;wait5;echo sm_done"
    has instance '^startmode: reason: OpenXR runtime unavailable.*VDXR / instance / XR -51' "VDXR runtime failed before headset detection"
    hasnot instance '^startmode: (reason|advice): .*headset' "the Streamer alone is no evidence about the headset"
    run fallback "$ASK -vrmode" "^sm_done" "vr_xr_test 1;vr_xr_runtime 4;vr_xr_test_runtimes \"$VD,$ST\";vr_xr_test_active \"$VD\";vr_xr_test_processes \"VirtualDesktop.Streamer.exe,vrserver.exe\";vr_xr_test_vd_runtime 2;vr_xr_steamvr_wait 0;vr_backend openxr;wait20;vr_startmode_status;echo sm_done"
    has fallback 'SteamVR failed to start' "fallback runtime attempted"
    has fallback '^startmode: reason: .*VDXR / instance / XR -51' "fallback headset failure preserves primary error"
    unset FAKEXR_FAIL_INSTANCE
    export FAKEXR_HEADSET=fakexr_vd FAKEXR_FAIL_GRAPHICS=fakexr_vd
    run graphics "$ASK -vrmode" "^sm_done" "$VDONLY;vr_xr_test_fail *;vr_mock_key enter;wait20;vr_startmode_status;echo sm_done"
    has graphics '^startmode: reason: VR rejected the graphics device.*VDXR / session / XR -38' "device error after finding headset"
    has graphics '^startmode: reason: Simulated runtime failure.*VDXR / Test' "new attempt replaces previous diagnostic"
    unset FAKEXR_FAIL_GRAPHICS
    export FAKEXR_FAULT_IMAGES=fakexr_vd
    run fault "$ASK -vrmode" "^sm_done" "vr_xr_guard 1;$VDONLY;echo sm_done"
    has fault '^startmode: reason: The VR runtime crashed.*VDXR / swapchains / 0x' "guarded runtime fault shows the exception code"
    unset FAKEXR_LOG FAKEXR_HEADSET FAKEXR_FAULT_IMAGES
fi
if want again; then
    [ -f "$F/fakexr_other.dll" ] || bash "$TREE/Misc/quakevr/fakexr/build.sh" "$TREE" | tail -1
    ST="$F/steam/steamxr_win64.json"
    export FAKEXR_LOG="$(cygpath -w "$S/fakexr.log")" FAKEXR_HEADSET=fakexr_steam
    run again "$ASK -vrmode" "^sm_done" "vr_xr_test 1; vr_xr_runtime 4; vr_xr_test_runtimes \"$ST\"; vr_xr_test_active \"$ST\"; vr_xr_test_processes vrserver.exe; vr_xr_test_fail *; vr_backend openxr; wait20; vr_startmode_status; vr_mock_key enter; wait20; echo sm_second; vr_startmode_status; vr_xr_test_fail \"\"; vr_mock_key enter; wait30; echo sm_third; vr_startmode_status; map e1m1; wait60; vr_startmode_status; echo sm_done"
    unset FAKEXR_HEADSET FAKEXR_LOG
    has again "^startmode: reason: Simulated runtime failure" "a forced failure is identified as a test"
    check $(sed -n '/^sm_second/,/^sm_third/p' "$S/again.log" | grep -aq "^startmode: settled, flat play on, VR failed, page failure" && echo 1 || echo 0) "again: it fails again: the page is back"
    check $([ "$(sed -n '/^sm_third/,$p' "$S/again.log" | grep -ac "^startmode: settled, flat play off, VR on, page none")" = 2 ] && echo 1 || echo 0) "again: it works: VR on, flat play off, on a map too"
fi
if want stop; then
    C="vr_startmode_status; wait5"
    run stop "$ASK" "^sm_done" "wait20; $C; echo sm_key; vr_mock_key downarrow; $C; echo sm_pad; vr_startmode_seconds 15; wait1; vr_mock_key dpad_up; $C; echo sm_mouse; vr_mock_mouse window 40 40; wait2; vr_mock_mouse window 600 400; $C; echo sm_done"
    has stop "^startmode: countdown: VR starts in 1[0-9] seconds" "the countdown runs"
    for s in key pad mouse; do
        n=$(sed -n "/^sm_$s/,/^sm_/p" "$S/stop.log" | grep -ac "^startmode: countdown: Choose where to play")
        check $([ "$n" -ge 1 ] && echo 1 || echo 0) "stop: $s: the countdown stops"
    done
fi
if want look; then
    L="$NOVR; wait10; vr_startmode_status"
    OUT="$S/look_q.png" run look_q "$ASK" "^sm_done" "vid_width 1920; vid_height 1080; vid_restart; wait30; vr_startmode_status; screenshot; wait3; echo sm_done"
    OUT="$S/look_f.png" run look_f "$ASK -vrmode" "^sm_done" "vid_width 1920; vid_height 1080; vid_restart; $L; screenshot; wait3; echo sm_done"
    OUT="$S/look_qs.png" run look_qs "$ASK" "^sm_done" "vid_width 640; vid_height 480; vid_restart; wait30; screenshot; wait3; echo sm_done"
    OUT="$S/look_fs.png" run look_fs "$ASK -vrmode" "^sm_done" "vid_width 640; vid_height 480; vid_restart; $L; screenshot; wait3; echo sm_done"
    has look_q "^startmode: asking.*page question" "the question for its picture"
    has look_f "^startmode: settled, flat play on, VR failed, page failure" "VR Didn't Start for its picture"
fi
verdict
exit $fail
