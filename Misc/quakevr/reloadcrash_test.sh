#!/bin/bash
# reloadcrash_test.sh <agent> [case...] -- a map change while flatscreen play's procedural reload runs (reloadcrash,
# 2026-12-05, his words: "Got this crash when I was leaving the tutorial via the final portal, I was reloading as well").
# The crash: between the old map's end (Host_ClearMemory: cl_entities NULL) and the new map's signon, flatplay::frame
# kept the reload's trip running and its pose sample read cl_entities[cl.viewentity] (vr_flatprocreload.cpp poseSample).
# Headless, -flatscreenmode, fast frames. The shotgun fired empty, R, then N frames into the trip the map changes
# (case <cmd>:<N>, cmd changelevel or map, as the tutorial's portal does). On the new map, 30 frames on: the trip is
# over (key 0; the server's reload ended with the level, VR_Reload_LevelEnd: a round in the hand back to the reserve),
# then the shotgun again, fired empty, R: a new trip starts there (trips 1). Each case's run must reach its end line (a
# crash ends it before). Prints "reloadcrash: N passed, M failed".
AGENT=${1:?agent}
shift
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/reloadcrash
mkdir -p "$S"
GUN="impulse 154; wait20; +attack; wait300; -attack; wait10"
BASE="vr_flat_holsters 0; map vrtesthall; god; notarget; developer 1; vr_flat_proc_reload_debug 1; vr_flat_reload_debug 1; vr_flat_autoreload 0; \
vr_flat_proc_reload 1; vr_flat_prl_posetrace 0; wait5; setpos 0 300 25 0 90 0; noclip 0; wait5; $GUN"
R="vr_mock_key r down; wait2; vr_mock_key r up"
AFTER="god; notarget; wait5; setpos 0 300 25 0 90 0; wait5"
FILTER=${RLC_FILTER:-"^(flatprocreload: (key|trips)|rlc:)"}
CASES=${*:-changelevel:0 changelevel:1 changelevel:3 changelevel:10 changelevel:30 changelevel:60 map:0 map:2 map:20}
pass=0
fail=0
for c in $CASES; do
    cmd=${c%%:*}
    n=${c##*:}
    tag="${cmd}_$n"
    log="$S/$tag.log"
    bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode \
        -Script "$BASE; $R; wait$n; echo rlc: $tag change; $cmd vrtesthall; wait30; echo rlc: $tag after; vr_flatprocreload_report; \
$AFTER; $GUN; $R; wait20; echo rlc: $tag again; vr_flatprocreload_report; echo rlc: $tag end; toggleconsole; quit" \
        -QuitOn "^rlc: $tag end" -Timeout 120 -Filter "$FILTER" > "$log" 2>&1
    # After the change: no trip (key 0). After the new R: one trip on the new map, under way.
    after=$(sed -n "/rlc: $tag after/,/rlc: $tag again/p" "$log" | grep -m1 "flatprocreload: key")
    again=$(sed -n "/rlc: $tag again/,/rlc: $tag end/p" "$log" | grep -m1 "flatprocreload: trips")
    why=""
    grep -q "rlc: $tag end" "$log" || why="no end line (crashed or timed out)"
    [ -z "$why" ] && ! echo "$after" | grep -q "flatprocreload: key 0 " && why="a trip after the change: $after"
    [ -z "$why" ] && ! echo "$again" | grep -q "trips 1 " && why="no new trip on the new map: $again"
    if [ -z "$why" ]; then
        pass=$((pass + 1))
        echo "reloadcrash: $tag PASS"
    else
        fail=$((fail + 1))
        echo "reloadcrash: $tag FAIL: $why"
    fi
done
echo "reloadcrash: $pass passed, $fail failed"
