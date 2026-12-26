#!/bin/bash
# flathdr_test.sh <agent> -- flat-screen HDR output (Quake/vr/vr_flathdr.cpp, vr_d3dbridge.cpp; ROUND28 "flathdr"). Each
# run checks the mapping first (the present's shader against the CPU's: the scene's and the UI's 1.0 at paper white, the
# brightest just under the peak, gamma 2.2's decode, an orange kept orange), then:
#  1. Auto on the hidden test window: HDR output stays off, no float target, no D3D12 present (today's path);
#  2. vr_flat_hdr_force 2 (any card): the GL chain: the window's RGBA16F target, the scene's highlights kept past 1, the
#     back buffer its SDR picture pixel for pixel;
#  3. vr_flat_hdr_force 1 (NVIDIA: the D3D12 bridge): 2, then the scRGB swapchain's presented image against GL's target
#     mapped on the CPU, pixel for pixel; then HDR turned off: the swapchain back to SDR, GL's image presented.
# Each run ends on "flathdr_test: N passed, M failed".
source "$(dirname "$0")/vulkan/not_drawn.sh"
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fails=0
one() { # <script>
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$1" -QuitOn "^flathdr_test: [0-9]+ passed" \
        -Timeout 120 -Filter "^flathdr|^d3dbridge|rror|CRASH|TIMEOUT" 2>&1 | grep -v "^$" | tee >(cat >&2) \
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
