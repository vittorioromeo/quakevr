#!/bin/bash
# flatpress_test.sh <agent> [vr] -- flathandpress (his words 2026-12-05): flat play on e1m1, its hand buttons each pressed
# by the hand Quake/vr/vr_flathand.cpp gives: the main hand free (a fist), the main hand busy (the axe, one-handed: the
# off hand presses), the shotgun in both hands (the off hand lets go of its grip, presses, takes the grip again); the
# button fires on the hand's touch (the server's touching hand), not the body's; a shot button gets no hand
# (Quake/vr/vr_flatpress.cpp vr_flatpress_test). With "vr": the headset mock, where nothing reaches.
# Screenshots: each case reaching, pressed, back. Prints "flatpress_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
MODE=${2:-flat}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/flatpress_test_$MODE.log
EXTRA="-ExtraArgs -flatscreenmode"
[ "$MODE" = "vr" ] && EXTRA=""
bash $KIT/run.sh $AGENT $EXTRA -QuitOn "flatpress_test: [0-9]+ passed" -Timeout 240 \
    -Filter "^flatpress_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Out "flatpress_$MODE.png" -Script "map e1m1; wait60; vr_flatpress_test" > "$LOG" 2>&1
grep -a "flatpress_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "flatpress_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "flatpress_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
