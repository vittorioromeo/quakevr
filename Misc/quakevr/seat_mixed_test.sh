#!/bin/bash
# seat_mixed_test.sh <agent> -- mixedseats (docs/vr-port/SPLITSCREEN.md, "Mixed VR + flat seats"; Quake/vr/vr_seatmixed_test.cpp
# vr_seat_mixed_test): the mock headset (no -flatscreenmode) hosting coop e1m1, maxplayers 2: vr_coop_flatseat 1 brings the
# desk seat in (seat 2, flat, on the desktop's keyboard, mouse and spare pads), it walks and turns by them, picks up, switches,
# fires and reloads a weapon, is hurt, opens and shuts its own menu and console (phase 3) while seat 1
# stays in the headset, vr_coop_flatseat 0 takes it out. Prints the PASS/FAIL lines and "seat_mixed_test: N passed, M
# failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/seat_mixed_test.log
bash $KIT/run.sh $AGENT -ExtraArgs "-noudp" -QuitOn "seat_mixed_test: [0-9]+ passed" -Timeout 300 -Out "$S/seat_mixed_test.png" \
    -Filter "^seat_mixed_test|Local co-op|seat [0-9] (joins|leaves)|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "volume 0; bgmvolume 0; deathmatch 0; coop 1; skill 1; maxplayers 2; vr_seat_mixed_test; map e1m1" > "$LOG" 2>&1
grep -a "seat_mixed_test\|Local co-op\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
grep -aq "seat_mixed_test: [0-9]* passed, 0 failed" "$LOG"
