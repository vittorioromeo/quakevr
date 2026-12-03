#!/usr/bin/env bash
# seat_blood_test.sh <agent>: sysseat's vr_seat_blood_test (Quake/vr/vr_seatblood_test.cpp): the blood on you for every
# splitscreen seat, four mock seats in a local coop game on e1m1 at skill 2 (seeded). Prints the test's lines and the
# verdict "seat_blood_test: N passed, M failed"; exits 1 without a verdict.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/seat_blood_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "seat_blood_test: [0-9]+ passed" -Timeout 400 \
    -Filter "^seat_blood_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" \
    -Script "deathmatch 0; coop 1; skill 2; maxplayers 4; vr_bench_seed 1; vr_seat_blood_test; map e1m1" > "$LOG" 2>&1
grep -a -E "seat_blood_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" "$LOG"
V=$(grep -a "seat_blood_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "seat_blood_test: FAIL no verdict (see $LOG)"; exit 1; }
