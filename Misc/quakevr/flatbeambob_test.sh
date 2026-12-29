#!/bin/bash
# flatbeambob_test.sh <agent> -- flatscreen play's torch worn at the eyes, its beam's bob against the view while running
# (flatfix 2026-12-01, his words item 13: the beam "annoyingly bobs up and down extremely ... By default it should be 2% of
# what it is now"; vr_flat_flashlight_bob, Quake/vr/vr_flashlight.cpp headPose). Headless, -flatscreenmode, fast frames.
# Running in a circle on vrtesthall, the lamp lit: vr_flashlight_bobtrace 144 (2 s) with vr_flat_flashlight_bob 1 (the old
# bob: the lamp stood still while the view bobbed past it) and with the shipped default (0.02). flatbeambob_check.py: the old
# bob is there (the lens moved at least 0.5 units against the view), the new one is at most 5% of it (lens and beam).
# Ends on the check's verdict line "flatbeambob: N passed, M failed"; the game run ends on its own "flatbeambob: runs done".
# Then run, turn and strafe with both Thunderbolts firing. The first segment should track each drawn muzzle.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/flatbeambob
mkdir -p "$S"
HERE=$(cd "$(dirname "$0")" && pwd -W)
TRACE="vr_flashlight_bobtrace 144; wait150"
SCRIPT="map vrtesthall; god; notarget; wait5; setpos 0 300 25 0 90 0; noclip 0; wait5; vr_flashlight_toggle; +forward; +right; wait40; \
vr_flat_flashlight_bob 1; $TRACE; vr_flat_flashlight_bob 0.5; $TRACE; vr_flat_flashlight_bob 0.02; $TRACE; -forward; -right; \
setpos 0 -340 24 0 90 0; noclip 0; impulse 161; wait18; impulse 48; wait16; impulse 161; wait20; give c 100; \
vr_flatplay_debug 2; +attack; +offhandattack; wait15; +forward; wait37; +right; wait27; -right; -forward; \
+moveleft; wait40; -moveleft; -attack; -offhandattack; wait20; echo flatbeambob: runs done; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$SCRIPT" -QuitOn "^flatbeambob: runs done" -Timeout 120 \
    -Filter "^(flashlight bobtrace|flatbeambob|flatbolt:)" > "$S/run.log" 2>&1
grep "^flashlight bobtrace" "$S/run.log"
python "$HERE/flatbeambob_check.py" "$S/run.log"
