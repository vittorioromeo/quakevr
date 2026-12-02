#!/bin/bash
# toolsync_split_test.sh <agent> -- toolsync2 (docs/vr-port/TOOLGUN.md, "Sync: tool actions"; Quake/vr/vr_toolsync_test.cpp
# vr_toolsync_split_test): the toolgun on two splitscreen seats. Coop e1m1, flat-screen, headless, fast mode, seat 2
# joined by a mock pad: both seats hold the toolgun, each its own tool at once; seat 2 spawns a crate, seat 1 lifts it
# with the physgun and lets go, seat 2 removes it; each step on the server and in both seats' views.
# Prints the PASS/FAIL lines and "toolsync_split_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/toolsync_split_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "toolsync_split_test: [0-9]+ passed" -Timeout 300 \
    -Filter "^toolsync_split_test|toolgun: |toolact|seat_join|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "deathmatch 0; coop 1; skill 1; maxplayers 4; vr_toolsync_split_test; map e1m1" > "$LOG" 2>&1
grep -a "toolsync_split_test\|toolgun: \|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "toolsync_split_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "toolsync_split_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
