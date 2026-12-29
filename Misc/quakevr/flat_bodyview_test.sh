#!/bin/bash
# flat_bodyview_test.sh <agent> [trace] -- crouchview (his note 2026-12-12: "Crouching and looking straight up sometimes
# results in the player's torso blocking the camera view completely, seems related to the torso bobbing up and down"):
# single-player flat play on vrtesthall, the drawn view against his own body's trunk as posed for it, every drawn frame
# (Quake/vr/vr_flatfeet.cpp vr_flat_bodyview_test): looking up (30, 60, 85 and 90 degrees), crouched and standing, still,
# walking and strafing over several steps each way, no trunk triangle is in the view; looking down, it is (the test's
# rays find it), from outside. "trace" prints every sampled frame (flatbodyview: ...).
# Prints "flat_bodyview_test: N passed, M failed"; exits 1 on a failure or no verdict.
AGENT=${1:?agent}
TRACE=${2:-}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/flat_bodyview_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "flat_bodyview_test: [0-9]+ passed" -Timeout 180 \
    -Filter "^flat_bodyview_test|^flatbodyview|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "map vrtesthall; god; notarget; wait15; vr_flat_bodyview_test $TRACE" > "$LOG" 2>&1
grep -a "^flat_bodyview_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "flat_bodyview_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "flat_bodyview_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
