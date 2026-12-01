#!/bin/bash
# coop_spawn_test.sh <agent> [map:seats ...] -- coopspawn (2026-12-01; beta7: on vrtesthall, one info_player_start and no
# coop start, a joining seat telefragged the host). Coop, flatscreen, headless, fast mode; for each case (default
# vrtesthall:2 vrtesthall:4 e1m1:2 e1m1:4) the local seats join one by one (Quake/vr/vr_seatlocal.cpp vr_coop_spawn_test):
# nobody telefragged, each within 160 units of a start, no two overlapping. The remote client: mp_test.py coopspawn.
# Prints the PASS/FAIL lines and "coop_spawn_test: N passed, M failed" per case, then "coop_spawn_test.sh: N passed, M
# failed" over them; exits 1 on a failure.
AGENT=${1:?agent}
shift
CASES=${*:-vrtesthall:2 vrtesthall:4 e1m1:2 e1m1:4}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
for C in $CASES; do
    MAP=${C%%:*}
    N=${C##*:}
    LOG=$S/coop_spawn_test_${MAP}_$N.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "coop_spawn_test: [0-9]+ passed" -Timeout 300 \
        -Filter "^coop_spawn_test|telefrag|every start taken|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "developer 1; deathmatch 0; coop 1; skill 1; maxplayers 4; vr_coop_spawn_test $N; map $MAP" > "$LOG" 2>&1
    echo "== $MAP, $N seats"
    grep -a "coop_spawn_test: FAIL\|coop_spawn_test: [0-9]* passed\|telefrag\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "coop_spawn_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "coop_spawn_test: FAIL $MAP $N seats: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
done
echo "coop_spawn_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
