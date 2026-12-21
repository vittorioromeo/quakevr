#!/bin/bash
# split_bough_test.sh <agent> [picture] -- splitbough (Astra's review of next, follow-up 1; Quake/vr/vr_splitbough_test.cpp):
# the hub's tree boughs pushed by a falling gun only splitscreen seat 2 sees, and told once when both seats see it.
# Headless, flat screen, a local coop game of two seats on vrstart. Verdict "split_bough_test: N passed, M failed".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/split_bough_test.log
OUT=${2:-$S/split_bough_test.png}
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "split_bough_test: [0-9]+ passed" -Timeout 300 \
    -Clean -Out "$OUT" \
    -Filter "^split_bough_test|^vr_physics_spawn|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" \
    -Script "volume 0; bgmvolume 0; deathmatch 0; coop 1; maxplayers 2; vr_split_bough_test; map vrstart" > "$LOG" 2>&1
grep -a -E "split_bough_test|vr_physics_spawn|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" "$LOG"
V=$(grep -a "split_bough_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "split_bough_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
