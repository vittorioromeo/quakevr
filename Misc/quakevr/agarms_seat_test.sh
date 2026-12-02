#!/bin/bash
# agarms_seat_test.sh <agent> [shots folder] -- splitscreen poses the armed humanoids' arms once a frame for both seats
# (vr_agarms_seat_share; Quake/vr/vr_hitreact.cpp vr_agarms_seat_test, ROUND26.md "armedarms"). Headless, fast mode,
# flat (-flatscreenmode), coop vrtesthall with maxplayers 4, scene bench_armed16 (16 armed humanoids); the test joins
# seat 2 itself. Two runs: vr_agarms_seat_share 1 (every pose shared, both seats' weapons placed alike) and 0 (each seat
# posing its own: before); each prints "agarms_seat_test: N passed, M failed" and the drawn arms' hash. The hashes are
# printed side by side (alike: the shared pose is the one the seats drew before).
# Prints "agarms_seat_test.sh: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
SHOTS=${2:-$S}
mkdir -p "$S"
P=0; F=0
for SHARE in 1 0; do
    LOG=$S/agarms_seat_test_$SHARE.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "agarms_seat_test: [0-9]+ passed" -Timeout 300 \
        -Out $SHOTS/agarms_seat_$SHARE.png -Filter "^agarms_seat_test|seat_join|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "deathmatch 0; coop 1; maxplayers 4; vr_agarms_seat_share $SHARE; vr_scenario_hint_time 0; vr_scenario bench_armed16; vr_agarms_seat_test" \
        > "$LOG" 2>&1
    echo "== vr_agarms_seat_share $SHARE"
    grep -a "agarms_seat_test\|seat_join\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "agarms_seat_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "agarms_seat_test: FAIL share $SHARE: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
done
echo "agarms_seat_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
