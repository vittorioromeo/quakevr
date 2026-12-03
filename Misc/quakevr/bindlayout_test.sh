#!/bin/bash
# bindlayout_test.sh <agent> -- the Controller Bindings screen's layout (ROUND26 "vrbinds"), in the headset and on a flat
# screen (-flatscreenmode): vr_bindsetup_layout_test opens every controller's page in turn (a page a frame) and checks
# its labels, title, model arrows, hint and buttons lie within the VR menu style's content column, centred on it.
# Screenshots: scratch/bindlayout/{vr,flat}.png (Quest 3, Xbox pad, Options > Controls' keyboard list).
# Ends "bindlayout_test: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=bindlayout_test
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/bindlayout
mkdir -p "$S"
SCRIPT="developer 1; map vrtesthall; wait30; vr_bindsetup_layout_test"
bash $KIT/run.sh $AGENT -Script "$SCRIPT" -QuitOn "^bindsetup_layout_test: [0-9]+ passed" -Timeout 120 \
    -Filter "^bindsetup_layout_test" > "$S/run_vr.log" 2>&1
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$SCRIPT" -QuitOn "^bindsetup_layout_test: [0-9]+ passed" \
    -Timeout 120 -Filter "^bindsetup_layout_test" > "$S/run_flat.log" 2>&1
check $(grep -qE "^bindsetup_layout_test: [1-9][0-9]* passed, 0 failed" "$S/run_vr.log" && echo 1 || echo 0) \
    "headset: every controller's page within the content column, centred"
check $(grep -qE "^bindsetup_layout_test: [1-9][0-9]* passed, 0 failed" "$S/run_flat.log" && echo 1 || echo 0) \
    "flat screen: every controller's page within the content column, centred"
grep -hE "FAIL" "$S/run_vr.log" "$S/run_flat.log" | head -12
if [ "${SHOTS:-1}" = 1 ]; then
    SHOT="developer 1; map vrtesthall; wait30; menu_bindsetup quest3; wait20; screenshot; menu_bindsetup xboxone; wait20; screenshot; menu_keys; wait20; screenshot; echo bindlayout_shot_end; toggleconsole; quit"
    bash $KIT/run.sh $AGENT -Clean -Script "$SHOT" -QuitOn "^bindlayout_shot_end" -Timeout 120 -Filter "^(bindlayout)" \
        -Out "$S/vr.png" > "$S/run_shot_vr.log" 2>&1
    bash $KIT/run.sh $AGENT -Clean -ExtraArgs -flatscreenmode -Script "$SHOT" -QuitOn "^bindlayout_shot_end" -Timeout 120 \
        -Filter "^(bindlayout)" -Out "$S/flat.png" > "$S/run_shot_flat.log" 2>&1
    check $([ -s "$S/vr.png" ] && [ -s "$S/flat.png" ] && echo 1 || echo 0) "the screenshots"
fi
verdict
exit $fail
