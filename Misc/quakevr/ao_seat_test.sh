#!/bin/bash
# ao_seat_test.sh <agent> [desk] -- aoseat (docs/vr-port/archive/ROUND26.md "aoseat"; Quake/vr/vr_ao_seat_test.cpp): each
# splitscreen seat's ambient occlusion occluders are chosen round its own view, in a local coop game on e1m1 at skill 2,
# headless, in fast mode. Default: flatscreen, seat 2 joined by a mock pad, then seat 1 alone on seat 2's spot (the same
# view in single player). `desk`: the mock headset's seat 1 and seat 2 as the desk seat (vr_coop_flatseat 1).
# Prints the PASS/FAIL lines, each seat's vr_ao_hash, vr_ao_show's cost line, and "ao_seat_test: N passed, M failed";
# exits 1 on a failure.
AGENT=${1:?agent}
MODE=${2:-}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/ao_seat_test${MODE:+_$MODE}.log
if [ "$MODE" = "desk" ]; then
    ARGS="-noudp"
    PLAYERS=2
else
    ARGS="-flatscreenmode -noudp"
    PLAYERS=4
fi
bash $KIT/run.sh $AGENT -ExtraArgs "$ARGS" -QuitOn "ao_seat_test: [0-9]+ passed" -Timeout 300 \
    -Filter "^ao_seat_test|vr_ao_hash|^vr_ao: [0-9]|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "deathmatch 0; coop 1; skill 2; maxplayers $PLAYERS; vr_ao_seat_test $MODE; map e1m1" > "$LOG" 2>&1
grep -a -E "ao_seat_test|vr_ao_hash|^vr_ao: [0-9]|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" "$LOG"
V=$(grep -a "ao_seat_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "ao_seat_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
