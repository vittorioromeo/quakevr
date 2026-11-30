#!/bin/bash
# voicemic_test.sh <agent> -- voicemic (his words 2026-11-30): Voice Chat's Microphone picker and Test Microphone
# (Quake/vr/vr_voicechat.cpp, vr_menu_voicechat.inc). No map, headless, fast mode:
#   vr_voicechat_mic_check, VR and flat-screen: the capture devices listed after Default (system), Default kept as an empty
#     vr_note_device, a missing device falling back to Default, a pick kept by its name and opened; Test Microphone on a
#     440 Hz test tone (no real microphone): played back, the meter at about -15 dB, peak -12 dB, nothing sent, the meter
#     falling on silence, off by itself with its page not shown (`vr_voicechat_mic_check: N passed, M failed`);
#   the page itself (VR): menu_vr title Voice Chat, Test Microphone on stays on while the page is shown, off once the menu
#     closes.
# Prints `voicemic: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/voicemic; mkdir -p "$S"
FILTER='^vr_voicechat_mic_check|^"vr_voicechat_mic_test"|^voicemic|rror'
VERDICT='^vr_voicechat_mic_check: [0-9]+ passed'
bash $KIT/run.sh $AGENT -Timeout 120 -Script "wait5; vr_voicechat_mic_check" -QuitOn "$VERDICT" -Filter "$FILTER" > "$S/vr.log" 2>&1
bash $KIT/run.sh $AGENT -Timeout 120 -ExtraArgs "-flatscreenmode" -Script "wait5; vr_voicechat_mic_check" -QuitOn "$VERDICT" \
    -Filter "$FILTER" > "$S/flat.log" 2>&1
for L in "$S/vr.log" "$S/flat.log"; do
    grep -a "vr_voicechat_mic_check: .*FAIL\|vr_voicechat_mic_check: [0-9]* passed" "$L"
    check $(grep -aqE "^vr_voicechat_mic_check: [0-9]+ passed, 0 failed" "$L" && echo 1 || echo 0) "$(basename $L .log): vr_voicechat_mic_check passes"
done
PAGE="menu_vr title Voice Chat; wait5; vr_voicechat_test_tone 440; vr_voicechat_mic_test 1; wait40; echo voicemic: shown; vr_voicechat_mic_test"
CLOSE="togglemenu; wait5; echo voicemic: closed; vr_voicechat_mic_test; echo voicemic: done"
bash $KIT/run.sh $AGENT -Timeout 120 -Script "wait5; $PAGE; $CLOSE" -QuitOn "^voicemic: done" -Filter "$FILTER" > "$S/page.log" 2>&1
L=$S/page.log
check $(grep -aA1 "^voicemic: shown" "$L" | grep -aq '"vr_voicechat_mic_test" is "1"' && echo 1 || echo 0) "page shown: Test Microphone stays on"
check $(grep -aA1 "^voicemic: closed" "$L" | grep -aq '"vr_voicechat_mic_test" is "0"' && echo 1 || echo 0) "menu closed: Test Microphone off"
verdict
