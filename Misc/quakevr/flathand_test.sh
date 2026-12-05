#!/bin/bash
# flathand_test.sh <agent> [vr] -- flathand2 (his answer 2026-12-05: "Yes, route them"): E's force grab, the quick
# grenade's guiding hand and the swim strokes take their hands from Quake/vr/vr_flathand.cpp, each with the main hand free
# (a fist), busy (the axe, one-handed) and the shotgun in both hands (the off hand lets go of its grip smoothly and takes
# it again after); a hand the panels hold is never given to the grab (Quake/vr/vr_flathand_test.cpp vr_flathand_test,
# vrtesthall). With "vr": the headset mock, where no hand is ever picked.
# Screenshots: each case at its height. Prints "flathand_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
MODE=${2:-flat}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/flathand_test_$MODE.log
EXTRA="-ExtraArgs -flatscreenmode"
[ "$MODE" = "vr" ] && EXTRA=""
bash $KIT/run.sh $AGENT $EXTRA -QuitOn "flathand_test: [0-9]+ passed" -Timeout 300 \
    -Filter "^flathand_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Out "flathand_$MODE.png" -Script "map vrtesthall; wait60; vr_flathand_test" > "$LOG" 2>&1
grep -a "flathand_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "flathand_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "flathand_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
