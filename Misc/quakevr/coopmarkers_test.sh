#!/bin/bash
# coopmarkers_test.sh <agent> [flat|vr|both] [shots folder] -- the other players' markers (vr_coop_markers; Quake/vr/
# vr_coopmarkers.cpp, vr_coopmarkers_test.inc; docs/vr-port/SPLITSCREEN.md section 37), headless, fast mode, coop e1m1
# with maxplayers 4.
#   flat  -flatscreenmode: seat 2 joins by a mock pad; seat 1's marker for him seen, behind a wall (dimmed; an edge arrow
#         with vr_coop_markers_hidden 0), behind seat 1 (an edge arrow); the server's places; vr_coop_markers 0 and the
#         deathmatch gates (client and server); seats 3 and 4 join: every tile draws 3 markers.
#   vr    the mock headset: seat 2 joins headless, the other player: seen, hidden, edge over the eye's image; the gates.
# Pictures: <shots folder>/coopmarkers_flat.png, coopmarkers_vr.png (default: scratch), each state's screenshot composed.
# Prints the PASS/FAIL lines and "coop_markers_test: N passed, M failed" per run, then "coopmarkers_test.sh: N passed,
# M failed" over the runs; exits 1 on a failure.
AGENT=${1:?agent}
WHICH=${2:-both}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
SHOTS=${3:-$S}
mkdir -p "$S"
P=0; F=0
MODES="flat vr"
[ "$WHICH" != both ] && MODES=$WHICH
for MODE in $MODES; do
    LOG=$S/coopmarkers_test_$MODE.log
    # (-noudp: maxplayers 4 opens no network port, so a parallel run's game holding 26000 doesn't stop this one)
    if [ $MODE = flat ]; then EXTRA="-flatscreenmode -noudp"; ARG=""; else EXTRA="-noudp"; ARG=" vr"; fi
    bash $KIT/run.sh $AGENT -ExtraArgs "$EXTRA" -QuitOn "coop_markers_test: [0-9]+ passed" -Timeout 300 -Clean \
        -Out $SHOTS/coopmarkers_$MODE.png -Filter "^coop_markers_test|^coopmarkers:|seat_join|Host_Error|SV_Error|Sys_Error" \
        -Script "deathmatch 0; coop 1; maxplayers 4; vr_coop_markers_test$ARG; map e1m1" > "$LOG" 2>&1
    echo "== $MODE"
    grep -a "coop_markers_test\|coopmarkers:\|Host_Error\|SV_Error\|Sys_Error" "$LOG"
    V=$(grep -a "coop_markers_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "coop_markers_test: FAIL $MODE: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
done
echo "coopmarkers_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
