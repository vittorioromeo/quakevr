#!/bin/bash
# seat_opts_test.sh <agent> [seat counts] -- splitopts (docs/vr-port/SPLITSCREEN.md section 41; Quake/vr/vr_seatopts_test.cpp
# vr_seat_opts_test): his splitscreen items 2 and 5 of 2026-11-29, headless, fast mode, flatscreen, coop e1m1, maxplayers
# 4, for each seat count (default "2 3 4"): seat 2 opens the game's own Player Appearance and Colours pages (its tile, its
# pad) and changes Body Build and the Player Effects Hue: seat 2's alone; every seat its own hue, each tile drawn in it.
# Pictures: scratch/splitopts_<N>.png (seat 2's tile with the page, then the tiles in their hues).
# Prints the PASS/FAIL lines, "seat_opts_test: N passed, M failed" per run and "seat_opts_test.sh: N passed, M failed".
AGENT=${1:?agent}
COUNTS=${2:-2 3 4}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
P=0
F=0
for N in $COUNTS; do
    LOG=$S/seat_opts_test_$N.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "seat_opts_test: [0-9]+ passed" -Timeout 240 -Clean \
        -Out "$S/splitopts_$N.png" -Filter "^seat_opts_test|Host_Error|SV_Error|Sys_Error" \
        -Script "deathmatch 0; coop 1; maxplayers 4; vr_seat_opts_test $N; map e1m1" > "$LOG" 2>&1
    grep -a "seat_opts_test\|Host_Error\|SV_Error\|Sys_Error" "$LOG"
    V=$(grep -a "seat_opts_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then echo "seat_opts_test: FAIL no verdict ($N seats; see $LOG)"; F=$((F + 1)); continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
done
echo "seat_opts_test.sh: $P passed, $F failed"
[ "$F" -eq 0 ]
