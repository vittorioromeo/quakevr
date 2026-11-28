#!/bin/bash
# seat_look_test.sh <agent> [shots folder] [prefix] -- splitmenu (docs/vr-port/SPLITSCREEN.md section 35;
# Quake/vr/vr_seatmenu.cpp vr_seat_look_test, vr_seatlook.cpp): his splitscreen items 4, 7, 8 and 11 of 2026-11-28,
# headless, in fast mode, flatscreen, coop e1m1 with maxplayers 4, seat 2 joined by a mock pad: each seat's prints in its
# own tile; seat 2's open menu swallows its d-pad; its menu in the menus' look; its own name, colours and body build
# (its Customize page) sent as its player's, seat 1's untouched, the config's seat_look lines.
# A picture of seat 2's Customize page: <shots folder>/<prefix>.png (default: scratch, splitmenu_look).
# Prints the PASS/FAIL lines and "seat_look_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
SHOTS=${2:-$S}
PREFIX=${3:-splitmenu_look}
mkdir -p "$S"
LOG=$S/seat_look_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "seat_look_test: [0-9]+ passed" -Timeout 240 -Clean \
    -Out "$SHOTS/$PREFIX.png" \
    -Filter "^seat_look_test|vr_notify_info|  view:|Host_Error|SV_Error|Sys_Error" \
    -Script "deathmatch 0; coop 1; maxplayers 4; vr_seat_look_test; map e1m1" > "$LOG" 2>&1
grep -a "seat_look_test\|Host_Error\|SV_Error\|Sys_Error" "$LOG"
V=$(grep -a "seat_look_test: [0-9]* passed" "$LOG" | tail -1)
if [ -z "$V" ]; then echo "seat_look_test: FAIL no verdict (see $LOG)"; exit 1; fi
F=$(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')
[ "$F" -eq 0 ]
