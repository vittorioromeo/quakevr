#!/usr/bin/env bash
# split_shadow_test.sh <agent> -- splitshadow (archive/ROUND26.md "splitshadow"): two splitscreen seats in different rooms of
# e1m1; each seat's map-light shadows steady (no slot freed, no world depth drawn again) and at full strength
# (vr_splitshadow_test.cpp). Verdict "split_shadow_test: N passed, M failed".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/split_shadow_test.log
OUT=${2:-$S/split_shadow_test.png} # both seats' views at the end
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "split_shadow_test: [0-9]+ passed" -Timeout 300 \
    -Clean -Out "$OUT" \
    -Filter "^split_shadow_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" \
    -Script "volume 0; bgmvolume 0; deathmatch 0; coop 1; maxplayers 2; vr_split_shadow_test; map e1m1" > "$LOG" 2>&1
grep -a -E "split_shadow_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" "$LOG"
V=$(grep -a "split_shadow_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "split_shadow_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
