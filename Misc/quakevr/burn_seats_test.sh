#!/bin/bash
# burn_seats_test.sh <agent> -- burncost (docs/vr-port/archive/ROUND28.md "burncost"; Quake/vr/vr_burnfx_test.cpp,
# vr_burnfx_seats_test): two splitscreen seats see the same fire on the hanging moss and the cobwebs. A local coop game
# on vrstart, flat screen, seat 2 joined by a mock pad, headless, in fast mode.
# Prints the PASS/FAIL lines and "vr_burnfx_seats_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/burn_seats_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "vr_burnfx_seats_test: [0-9]+ passed" -Timeout 300 \
    -Filter "^reset client(-world)? begin|^vr_burnfx_seats_test|vr_moss_burn_here|vr_amb_webs_burn_nearest|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "vr_resets trace 1; deathmatch 0; coop 1; skill 1; maxplayers 4; vr_burnfx_seats_test; map vrstart" > "$LOG" 2>&1
grep -a -E "vr_burnfx_seats_test|vr_moss_burn_here|vr_amb_webs_burn_nearest|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" "$LOG"
V=$(grep -a "vr_burnfx_seats_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "vr_burnfx_seats_test: FAIL no verdict (see $LOG)"; exit 1; }
# Every primary clear runs both events. The joining pad clears only its client.
clients=$(grep -ac "^reset client begin" "$LOG")
worlds=$(grep -ac "^reset client-world begin" "$LOG")
if (( worlds == 0 || clients != worlds + 1 )); then
    echo "FAIL secondary signon: $clients client clears, $worlds shared world clears"
    exit 1
fi
echo "PASS secondary signon: $clients client clears, $worlds shared world clears"
echo "$V" | grep -q " 0 failed"
