#!/bin/bash
# seat_mixed_test.sh <agent> -- mixedseats (docs/vr-port/SPLITSCREEN.md, "Mixed VR + flat seats"; Quake/vr/vr_seatmixed_test.cpp
# vr_seat_mixed_test): the mock headset (no -flatscreenmode) hosting coop e1m1, maxplayers 2: vr_coop_flatseat 1 brings the
# desk seat in (seat 2, flat, on the desktop's keyboard, mouse and spare pads); the headset's controllers (sticks, hand, buttons)
# move seat 1 alone, seat 2's move and arms untouched (flatseatleak); it walks and turns by them, force-grabs a nail gun, switches,
# fires and reloads a weapon, is hurt, opens and shuts its own menu and console (phase 3) while seat 1
# stays in the headset; seat 1 fires and is hurt; the two listeners' sound, shared and on his own output, each output
# measured (phase 4: sound on, SDL's dummy driver, the volume at 0.5); its menu's Quit and vr_coop_flatseat 0 take it out.
# Prints the PASS/FAIL lines and "seat_mixed_test: N passed, M failed"; exits 1 on a failure.
source "$(dirname "$0")/vulkan/not_drawn.sh"
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/seat_mixed_test.log
export SDL_AUDIODRIVER=dummy
bash $KIT/run.sh $AGENT -Sound -ExtraArgs "-noudp" -QuitOn "seat_mixed_test: [0-9]+ passed" -Timeout 300 -Out "$S/seat_mixed_test.png" \
    -Filter "^seat_mixed_test|Local co-op|seat [0-9] (joins|leaves)|audio driver|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "volume 0.5; bgmvolume 0; deathmatch 0; coop 1; skill 1; maxplayers 2; vr_seat_mixed_test; map e1m1" > "$LOG" 2>&1
grep -a "seat_mixed_test\|Local co-op\|audio driver\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
grep -aq "seat_mixed_test: [0-9]* passed, 0 failed" "$LOG"
