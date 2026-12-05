#!/bin/bash
# seatviews_test.sh <agent> -- vr_debug_views_test (vr_viewtrace.cpp, ROUND26 "seatviews") in each way of drawing a
# frame: flat (1 seat), flat splitscreen (2 seats), the headset (mock), single-pass stereo, and the headset with the
# spectator camera; on e1m2 (no gate in view) and start (its teleporters in view: views through gates first). Each
# frame must draw its own views once each (no view twice, none through a gate for a camera not drawn), and the
# once-a-frame work's camera within a gate's view must be the camera's (portals::cameraOrigin).
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
one() { # <name> <own views> <extra args> <script before the map> <map> <after the map>
    LOG=$S/seatviews_test_$1.log
    bash $KIT/run.sh $AGENT -ExtraArgs "$3" -QuitOn "vr_debug_views_test: [0-9]+ passed" -Timeout 240 \
        -Filter "^vr_debug_views_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "volume 0; bgmvolume 0; $4; map $5; wait60; $6; wait60; vr_debug_views_test $2" > "$LOG" 2>&1
    echo "== $1"
    grep -a "vr_debug_views_test: FAIL\|vr_debug_views_test: frame\|vr_debug_views_test: [0-9]* passed\|Host_Error\|Sys_Error\|ENGINE CRASH" "$LOG" | tail -3
    V=$(grep -a "vr_debug_views_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "seatviews_test: FAIL $1: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
for MAP in e1m2 start; do
    one flat1_$MAP 1 "-flatscreenmode -noudp" "deathmatch 0" $MAP "echo"
    one flat2_$MAP 2 "-flatscreenmode -noudp" "deathmatch 0; coop 1; maxplayers 4" $MAP "seat_fill 2"
    one vr_$MAP 2 "" "vr_stereo_single 0; vr_window_view 1" $MAP "echo"
    one vrsingle_$MAP 2 "" "vr_stereo_single 1; vr_window_view 1" $MAP "echo"
    one vrspect_$MAP 3 "" "vr_stereo_single 0; vr_window_view 2" $MAP "echo"
done
echo "seatviews_test: $P passed, $F failed"
[ $F -eq 0 ]
