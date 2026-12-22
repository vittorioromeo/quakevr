#!/bin/bash
# spawn_spread_test.sh <agent> [runs: 1 2 3 4 desk] -- spawnspread (docs/vr-port/archive/ROUND28.md; Quake/vr/vr_spawnspread_test.cpp
# vr_spawn_spread_test; Quake/game/vr_spawnplace.cpp): players arriving where another stands, with 1-4 seats (default:
# 2 3 4 and desk; desk: seat 1 in the mock headset, seat 2 the flat seat beside it). The seats join one by one, then
# arrive together by changelevel on the hub, start, e1m1, the destruction and tutorial maps, the test hall and
# vrspawntest, and are respawned there among hazards and in a closet: alive, apart (the closet: through each other), on
# the floor, stuck in nothing, in sight of a map's only start and in no trigger of their own. Prints the failures and
# "spawn_spread_test: N passed, M failed" per run, then "spawn_spread_test.sh: N passed, M failed"; exits 1 on a
# failure. A crash, or no verdict, is a failure.
AGENT=${1:?agent}
shift
RUNS=${*:-2 3 4 desk}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
for N in $RUNS; do
    LOG=$S/spawn_spread_test_$N.log
    ARGS="-flatscreenmode -noudp"; TEST="$N"
    if [ "$N" = desk ]; then ARGS="-noudp"; TEST="2 desk"; fi
    # (no -QuitOn: the test quits the game itself after its verdict)
    bash $KIT/run.sh $AGENT -ExtraArgs "$ARGS" -Timeout 400 \
        -Filter "^spawn_spread_test|^spawn: |Host_Error|SV_Error|Sys_Error|ENGINE CRASH|^Exception|^  #" \
        -Script "deathmatch 0; coop 1; skill 1; maxplayers 4; developer 1; vr_spawn_spread_test $TEST; map vrspawntest" > "$LOG" 2>&1
    echo "== $N"
    grep -a "spawn_spread_test: FAIL\|spawn_spread_test: seat\|spawn_spread_test: [0-9]* passed\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH\|^Exception\|^  #0" "$LOG"
    V=$(grep -a "spawn_spread_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "spawn_spread_test: FAIL $N: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
    if grep -aq "ENGINE CRASH\|Sys_Error" "$LOG"; then F=$((F + 1)); echo "spawn_spread_test: FAIL $N: crashed after its verdict (quit)"; fi
done
echo "spawn_spread_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
