#!/bin/bash
# Check the Vulkan mapping at paper white, highlights and peak. Exercise the
# hidden window, the off-screen float target, the real HDR swapchain and a
# transition back to SDR, followed by two paused SDR/HDR colour comparisons.
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fails=0
one() { # <script>
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$1" -QuitOn "^flathdr_test: [0-9]+ passed" \
        -Timeout 120 -Filter "^flathdr|^VK_WINDOW|rror|CRASH|TIMEOUT" 2>&1 | grep -v "^$" | tee >(cat >&2) \
        | grep -q "^flathdr_test: [1-9][0-9]* passed, 0 failed" || fails=$((fails + 1))
}
one "map e1m1; wait15; god; vr_flathdr_test off"
one "map e1m1; wait15; god; vr_flat_hdr_force 2; vr_flathdr_test"
one "map e1m1; wait15; god; vr_flat_hdr_force 1; vr_flathdr_test switch"
# 4. the colour match (vr_flathdr_test match [name]; ROUND28 "flathdr2"): the same paused view SDR (HDR off), then HDR
#    (force 2) mapped back to SDR at paper white: what is under paper white keeps the SDR picture's colours (8-bit error,
#    hue), the near-white isn't washed out (saturation). His vrstart view (the Continue button, the flashlight on, his
#    contrast 1.2, paper white 240, peak 400), then e1m1's start. (The visor and the
#    rain off: the visor sways, and the rain's wet ground changes, between the two frames, paused too.)
one "vr_flat_visor 0; vr_rain 0; contrast 1.2; vr_flat_hdr_paperwhite 240; vr_flat_hdr_peak 400; map vrstart; wait15; god; setpos -1140 -800 30 12 82 0; vr_flashlight_toggle; wait5; pause; vr_flathdr_test match"
one "vr_flat_visor 0; map e1m1; wait15; god; pause; vr_flathdr_test match"
echo "flathdr_test.sh: $((5 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
