#!/bin/bash
# menu_backloop_test.sh <agent> -- Back from Key Setup, Controller (and its calibration) and Controller Bindings walks
# down a stack and never loops (Quake/vr/vr_menu.cpp backLoopTest, `menu_vr backlooptest`; ROUND26 "backloop"): every way
# in (the main menu's Setup Bindings, keyboard and pad; Options' rows; Locomotion's Flat Keys; VR Settings' Controller
# Bindings; menu_keys from the game; a corner jump out of Key Setup), then Escape / B until the main menu or closed:
# within 8 presses, nothing twice, the first Back where it was opened from. Run flat (-flatscreenmode) and with the
# mock headset. Headless, fast mode; each run ends on the test's verdict line. Ends "menu_backloop_test: N passed, M
# failed" per run.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/menu_backloop
mkdir -p "$S"
SCRIPT="menu_vr backlooptest; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$SCRIPT" -QuitOn "^menu_backloop_test: [0-9]+ passed" \
    -Timeout 120 -Filter "^menu_backloop_test" > "$S/flat.log" 2>&1
bash $KIT/run.sh $AGENT -Script "$SCRIPT" -QuitOn "^menu_backloop_test: [0-9]+ passed" -Timeout 120 \
    -Filter "^menu_backloop_test" > "$S/vr.log" 2>&1
echo "flat:"
grep -E "^menu_backloop_test" "$S/flat.log" | grep -v ": PASS " | tail -20
echo "vr:"
grep -E "^menu_backloop_test" "$S/vr.log" | grep -v ": PASS " | tail -20
