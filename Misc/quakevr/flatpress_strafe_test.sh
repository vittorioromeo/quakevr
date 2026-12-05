#!/bin/bash
# flatpress_strafe_test.sh <agent> [back] [old] -- flathand3 (his flat note 2026-12-05): flat play, vrstart's campaign
# row of hand buttons strafed along and back with the strafe keys, walking then running, the view square to the wall
# (Quake/vr/vr_flatpress.cpp vr_flatpress_strafe_test): over the row the reaching hand stays all the way out (never
# back to the chest between two buttons) and never moves more than 3 units in a frame against the eye. [back]: units
# out from the row (36); [old] 1: the grace and glide off (the before; no checks). Each frame's line
# ("flatpress_strafe_log ...") is in the game's qconsole.log. Prints "flatpress_strafe_test: N passed, M failed";
# exits 1 on a failure.
AGENT=${1:?agent}
BACK=${2:-36}
OLD=${3:-0}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/flatpress_strafe_test.log
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -QuitOn "flatpress_strafe_test: [0-9]+ passed" -Timeout 300 \
    -Filter "^flatpress_strafe_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "map vrstart; wait60; vr_flatpress_strafe_test $BACK $OLD" > "$LOG" 2>&1
grep -a "flatpress_strafe_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "flatpress_strafe_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "flatpress_strafe_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
