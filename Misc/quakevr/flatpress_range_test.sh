#!/bin/bash
# flatpress_range_test.sh <agent> [step] -- flathandpress2 (his flat notes 2026-12-05): flat play in vrfiringrange's row of
# hand buttons (Quake/vr/vr_flatpress.cpp vr_flatpress_range_test): the palm's middle off the button face's middle with
# the old aim and the auto centre (his offsets on top, then none); the view swept along the row (the hand never moves more
# than [step] units, default 6, in a frame; a near-snap switch first, for the before); the choice held between two
# buttons with the view jittered; the shotgun's off hand back from a button to the grip, nearer it every frame (the
# regrip wait off first, for the before). Screenshots at each. Prints "flatpress_range_test: N passed, M failed";
# exits 1 on a failure.
AGENT=${1:?agent}
STEP=${2:-6}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/flatpress_range_test.log
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -QuitOn "flatpress_range_test: [0-9]+ passed" -Timeout 300 \
    -Filter "^flatpress_range_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Out "flatpress_range.png" -Script "map vrfiringrange; wait60; vr_flatpress_range_test $STEP" > "$LOG" 2>&1
grep -a "flatpress_range_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "flatpress_range_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "flatpress_range_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
