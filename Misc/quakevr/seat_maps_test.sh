#!/bin/bash
# seat_maps_test.sh <agent> [runs: 1 2 3 4 desk] -- splitcrash (docs/vr-port/archive/ROUND28.md; Quake/vr/vr_seatmaps_test.cpp
# vr_seat_maps_test): the level changed every way there is with the world carved and 1-4 seats in the game (default: 1 2 4
# and desk; desk: seat 1 in the mock headset, seat 2 the flat seat beside it): changelevel (done carving, and a crater
# under way), map, restart, a save's load, disconnect, a demo, the game folders mounted again, and quit at the end.
# Every freed block is made unreadable (QVR_MEMGUARD: zone.c), so a reset that reads the old world crashes every time (the
# crash of 2026-12-12). Prints the failures and "seat_maps_test: N passed, M failed" per run, then "seat_maps_test.sh: N
# passed, M failed"; exits 1 on a failure. A crash, or no verdict, is a failure.
# SEAT_MAPS_WATER=<n> (watercrash): instead, n level changes per run, each as the water's mesh is made on the pool.
AGENT=${1:?agent}
shift
RUNS=${*:-1 2 4 desk}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
export QVR_MEMGUARD=1
P=0; F=0
for N in $RUNS; do
    LOG=$S/seat_maps_test_$N.log
    ARGS="-flatscreenmode -noudp"; TEST="$N"
    if [ "$N" = desk ]; then ARGS="-noudp"; TEST="2 desk"; fi
    if [ -n "$SEAT_MAPS_WATER" ]; then TEST="$TEST water $SEAT_MAPS_WATER"; fi
    # (no -QuitOn: the test quits the game itself after its verdict, the last level change there is)
    bash $KIT/run.sh $AGENT -ExtraArgs "$ARGS" -Timeout 500 \
        -Filter "^seat_maps_test|^seat |Host_Error|SV_Error|Sys_Error|ENGINE CRASH|^Exception|^  #" \
        -Script "deathmatch 0; coop 1; skill 1; maxplayers 4; vr_geomod 1; vr_seat_maps_test $TEST; map e1m1" > "$LOG" 2>&1
    echo "== $N"
    grep -a "seat_maps_test: FAIL\|seat_maps_test: [0-9]* passed\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH\|^Exception\|^  #0" "$LOG"
    V=$(grep -a "seat_maps_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "seat_maps_test: FAIL $N: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
    if grep -aq "ENGINE CRASH\|Sys_Error" "$LOG"; then F=$((F + 1)); echo "seat_maps_test: FAIL $N: crashed after its verdict (quit)"; fi
done
echo "seat_maps_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
