#!/usr/bin/env bash
# worldui_seats_test.sh <agent> -- two splitscreen players back to back in the hub's hut: both walls of menu panels are
# drawn and kept up to date, a wall nobody faces costs nothing; player 2's fire never clicks the panel player 1 points
# at (vr_worldui_seats_test, vr_worldui.cpp).
# Both views: scratch/worldui_seats.png. Verdict "worldui_seats_test: N passed, M failed".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/worldui_seats_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "worldui_seats_test: [0-9]+ passed" -Timeout 200 -Clean \
    -Out "${2:-$S/worldui_seats.png}" -Filter "^worldui_seats_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" \
    -Script "volume 0; bgmvolume 0; deathmatch 0; coop 1; maxplayers 2; vr_worldui_seats_test; map vrstart" > "$LOG" 2>&1
grep -a -E "worldui_seats_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion|TIMEOUT" "$LOG"
V=$(grep -a "^worldui_seats_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "worldui_seats_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
