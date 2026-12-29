#!/bin/bash
# seat_view_test.sh <agent> [shots folder] -- splitview (docs/vr-port/SPLITSCREEN.md section 36; Quake/vr/vr_seatview.cpp):
# a coop game on vrteleporters (maxplayers 4, flatscreen, fast mode): each seat's client has the other's calibration and
# draws him at one eye height (item 5), draws the other's ammo pouch (item 6), seat 2 sees a teleporter's view as seat 1
# does from the same place (item 2), and the visor-styled lines between the tiles in every layout (item 12). The
# screenshots (the gate from seat 1, then seat 2; side by side, stacked, one wide on top, grid) composed into
# <shots folder>/splitview_shots.png (default: the worktree's scratch folder).
# Prints "seat_view_test: N passed, M failed"; exits 1 on a failure or no verdict.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
SHOTS=${2:-$S}
mkdir -p "$S"
LOG=$S/seat_view_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "seat_view_test: [0-9]+ passed" -Timeout 300 -Clean \
    -Out "$SHOTS/splitview_shots.png" \
    -Filter "^seat_view_test|^seat [0-9]|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "deathmatch 0; coop 1; maxplayers 4; vr_seat_view_test; map vrteleporters" > "$LOG" 2>&1
grep -a "seat_view_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "seat_view_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "seat_view_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
