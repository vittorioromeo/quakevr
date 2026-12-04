#!/bin/bash
# ctrlicons_test.sh <agent> -- control icons in texts (vr_ctrlicons.cpp; ROUND26 "ctrlicons"): "{btn:<id>}" drawn as the
# button's glyph for the controller in use, the bindings reminder's files (bindsetup::buttonGlyph).
# VR (the mock headset), a Quest 3's controllers (vr_bindpanel_device quest3): the tutorial's first board and tip (their
# CRT images), Floor Calibration's panel (an overlay text), the menu's bindings reminder; then an Index's: the same
# texts with its glyphs; vr_ctrlicons 0: the text alone. vr_ctrlicons_test (its checks: the names' glyphs on both
# families, none on a pad or the keyboard, the layout, the fallback; `drawn`: icons drawn in an overlay text and in a
# board's or tip's image). Flat (-flatscreenmode, the keyboard): the tutorial's boards and tips in their flat wording,
# no icons (the text alone), vr_ctrlicons_test's no-controller fallback.
# Screenshots: scratch/ctrlicons/vr.png (Quest 3: the board, the calibration panel; Index: the board and the panel;
# vr_ctrlicons 0: both, the text alone; the menu's bindings reminder, an Index's), scratch/ctrlicons/flat.png. Ends "ctrlicons_test: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=ctrlicons_test
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/ctrlicons
mkdir -p "$S"
# (wait30 after a map or a change: the boards' and tips' images are drawn a frame after their text is laid out; the
# tip waits vr_tips_delay to show, counted in frames at the fixed 72 a second.)
SCRIPT="developer 1; vr_bindpanel_device quest3; map vrtutorial; wait30; setpos 470 416 40 0 0 0; wait60; screenshot; echo ctrlicons_board; vr_floorcal; wait30; screenshot; vr_bindpanel_device index; wait30; screenshot; vr_ctrlicons 0; wait10; screenshot; vr_ctrlicons 1; vr_ctrlicons_test drawn; togglemenu; wait30; screenshot; echo ctrlicons_vr_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$SCRIPT" -QuitOn "^ctrlicons_vr_end" -Timeout 180 -Filter "^(ctrlicons)" -Out "$S/vr.png" \
    > "$S/run_vr.log" 2>&1
V=$(cat "$S/run_vr.log")
expect_verdict "$V" "ctrlicons_test" "VR: vr_ctrlicons_test (glyphs on a Quest 3 and an Index, layout, fallback, drawn)"
check $(grep -q "^ctrlicons: ok icons drawn in an overlay text" <<<"$V" && echo 1 || echo 0) "VR: icons in Floor Calibration's panel"
check $(grep -q "^ctrlicons: ok icons drawn in a board's or a tip's image" <<<"$V" && echo 1 || echo 0) "VR: icons in the tutorial's board or tip"
check $(grep -q "^ctrlicons: controller in use index" <<<"$V" && echo 1 || echo 0) "VR: the controller forced (an Index)"

SCRIPT="developer 1; map vrtutorial; wait60; screenshot; vr_ctrlicons_test; echo ctrlicons_flat_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$SCRIPT" -QuitOn "^ctrlicons_flat_end" -Timeout 120 \
    -Filter "^(ctrlicons)" -Out "$S/flat.png" > "$S/run_flat.log" 2>&1
F=$(cat "$S/run_flat.log")
expect_verdict "$F" "ctrlicons_test" "flat: vr_ctrlicons_test (the keyboard: the text alone)"
check $(grep -q "^ctrlicons: ok no VR controller: the text alone" <<<"$F" && echo 1 || echo 0) "flat: no VR controller, no icons"
verdict
exit $fail
