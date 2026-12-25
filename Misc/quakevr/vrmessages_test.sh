#!/bin/bash
# vrmessages_test.sh <agent> -- the game's messages show in the headset, whatever the window shows (his notes
# start/vrarena_2026-12-11_01-56: "no holographic message on the wrist gadget", "nothing in the center"; ROUND28
# "vrmessages"). With vr_window_view 0 and 2: a server's print on the wrist gadget's hologram (the gadget in view), and
# a centre print on the headset's centre panel (vr_messages_hologram_only 0, the gadget out of view); then Recording
# Mode (vr_recording_clean 1) leaving the hologram out with its reminder shown in the headset instead. Each a pair of
# eye images (vr_eyeshot 3, as the headset shows them) before and after the message, compared by vrmessages_check.py.
# Prints "vrmessages_test: N passed, M failed".
source "$(dirname "$0")/vulkan/not_drawn.sh"
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WRIST="vr_mock_hand off -0.1 1.3 -0.4 0 0 -90;vr_mock_look 40 0"
AWAY="vr_mock_hand off -0.3 0.9 -0.1 0 0 0;vr_mock_look 0 0"
SHOT="vr_eyeshot 3;wait5"
phase() { # <window view>
    echo "vr_window_view $1;$WRIST;wait150;$SHOT;vr_message_test print WRIST TEST;wait30;$SHOT;vr_gadget_info;vr_messages_hologram_only 0;$AWAY;wait200;$SHOT;vr_message_test center VISOR TEST;wait30;$SHOT;vr_center_panel_info;vr_messages_hologram_only 1"
}
CLEAN="vr_window_view 0;$WRIST;vr_recording_clean 1;wait300;$SHOT;vr_message_test print CLEAN TEST;wait30;$SHOT;vr_recording_clean 0"
OUT=$(bash $KIT/run.sh $AGENT -Clean -Timeout 300 -Filter "Wrote eyeshots|ENGINE|exit=|TIMEOUT" \
    -Script "vr_particle_seed 7;sv_random_seed 7;map start;wait15;god;vr_messages_hologram_time 1;$(phase 0);$(phase 2);$CLEAN;wait5;toggleconsole;quit" 2>&1)
echo "$OUT" | grep -E "ENGINE|TIMEOUT|exit=[1-9]"
python "$(dirname "$0")/vrmessages_check.py" "$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/eyeshots"
