#!/bin/bash
# flat_feet_test.sh <agent> -- flatfeet (his feedback 2026-11-29: flat-screen players' feet sank a little into the floor,
# noticeable in splitscreen; Quake/vr/vr_flatfeet.cpp, vr_avatar.cpp solveTorso): a coop game on vrtesthall (maxplayers
# 4, flatscreen, fast mode), seat 2 joined by a mock pad. Each case places both seats' players and samples every drawn
# frame each seat's own body (its lowest foot vertex, skinned as drawn) and its copy of the other seat's (its posed sole)
# against the floor traced under it: standing and crouched within 0.5 units, walking none sunk past 0.5; up the stairs and
# the ramp printed (INFO).
# Screenshots (standing, crouched; both tiles) composed into scratch/flatfeet_split.png.
# Prints "flat_feet_test: N passed, M failed"; exits 1 on a failure or no verdict.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/flat_feet_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "flat_feet_test: [0-9]+ passed" -Timeout 300 \
    -Out "$S/flatfeet_split.png" -Filter "^flat_feet_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "deathmatch 0; coop 1; maxplayers 4; vr_flat_feet_test; map vrtesthall" > "$LOG" 2>&1
grep -a "flat_feet_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "flat_feet_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "flat_feet_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
