#!/bin/bash
# seat_menupad_test.sh <agent> -- splitmenu2 (docs/vr-port/SPLITSCREEN.md section 42; Quake/vr/vr_seatmenupad_test.cpp
# vr_seat_menupad_test): his item 3 of 2026-11-30, headless, fast mode, flatscreen, coop e1m1, maxplayers 4: seat 2's
# own menu driven by its pad alone: its stick's cursor hovers and selects rows and the corner's shortcut buttons, A
# operates a switch, a choice, a slider, a link and a shortcut; the d-pad and A too.
# Pictures: scratch/splitmenu2_menupad.png (seat 2's cursor on a row, then on the VR Settings shortcut).
# Prints the PASS/FAIL lines and "seat_menupad_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/seat_menupad_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "seat_menupad_test: [0-9]+ passed" -Timeout 240 -Clean \
    -Out "$S/splitmenu2_menupad.png" -Filter "^seat_menupad_test|^menu pad cursor|Host_Error|SV_Error|Sys_Error" \
    -Script "deathmatch 0; coop 1; maxplayers 4; vr_seat_menupad_test; map e1m1" > "$LOG" 2>&1
grep -a "seat_menupad_test\|menu pad cursor\|Host_Error\|SV_Error\|Sys_Error" "$LOG"
V=$(grep -a "seat_menupad_test: [0-9]* passed" "$LOG" | tail -1)
if [ -z "$V" ]; then echo "seat_menupad_test: FAIL no verdict (see $LOG)"; exit 1; fi
echo "$V" | grep -q " 0 failed"
