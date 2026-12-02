#!/bin/bash
# water_ui_test.sh <agent> [name regex] -- uwmenu: the underwater warp leaves the menu and HUD alone, on a flat screen
# and in 2-seat splitscreen (e1m1, coop; each view forced wet by vr_water_ui_test, the main menu open). uwseat: in
# 2-seat splitscreen each seat's tile is warped by its own view only (vr_water_seat_test: seat 1 wet and seat 2 dry,
# seat 2 wet and seat 1 dry, both wet, both dry). Prints each run's "water_ui_test: N passed, M failed" (or
# water_seat_test's), then "water_ui_test.sh: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
ONLY=${2:-.}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
run() {
    NAME=$1; T=$2; SCRIPT=$3
    echo "$NAME" | grep -Eq "$ONLY" || return
    LOG=$S/water_ui_test_$NAME.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "$T: [0-9]+ passed" -Timeout 240 \
        -Filter "^$T|Error|ENGINE CRASH" -Script "$SCRIPT" > "$LOG" 2>&1
    grep -a "$T" "$LOG"
    V=$(grep -a "$T: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "$T: FAIL $NAME: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
SPLIT="wait20; deathmatch 0; coop 1; maxplayers 4; wait5; map e1m1; wait90; seat_join 1; wait120"
run flat water_ui_test "map e1m1; wait60; togglemenu; wait30; vr_water_ui_test; wait200; toggleconsole; quit"
run split water_ui_test "$SPLIT; togglemenu; wait30; vr_water_ui_test; wait200; toggleconsole; quit"
run seat1wet water_seat_test "$SPLIT; vr_water_seat_test 1; wait200; toggleconsole; quit"
run seat2wet water_seat_test "$SPLIT; vr_water_seat_test 2; wait200; toggleconsole; quit"
run bothwet water_seat_test "$SPLIT; vr_water_seat_test 3; wait200; toggleconsole; quit"
run bothdry water_seat_test "$SPLIT; vr_water_seat_test 0; wait200; toggleconsole; quit"
echo "water_ui_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
