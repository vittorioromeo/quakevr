#!/bin/bash
# water_ui_test.sh <agent> -- uwmenu: the underwater warp leaves the menu and HUD alone, on a flat screen and in
# 2-seat splitscreen (e1m1, coop; each view forced wet by vr_water_ui_test, the main menu open). Prints
# "water_ui_test: N passed, M failed" per run, then "water_ui_test.sh: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
run() {
    NAME=$1; SCRIPT=$2
    LOG=$S/water_ui_test_$NAME.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "water_ui_test: [0-9]+ passed" -Timeout 240 \
        -Filter "^water_ui_test|Error|ENGINE CRASH" -Script "$SCRIPT" > "$LOG" 2>&1
    grep -a "water_ui_test" "$LOG"
    V=$(grep -a "water_ui_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "water_ui_test: FAIL $NAME: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
run flat "map e1m1; wait60; togglemenu; wait30; vr_water_ui_test; wait200; toggleconsole; quit"
run split "wait20; deathmatch 0; coop 1; maxplayers 4; wait5; map e1m1; wait90; seat_join 1; wait120; togglemenu; wait30; vr_water_ui_test; wait200; toggleconsole; quit"
echo "water_ui_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
