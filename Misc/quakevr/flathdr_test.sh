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
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fails=0
one() { # <script>
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$1" -QuitOn "^flathdr_test: [0-9]+ passed" \
        -Timeout 120 -Filter "^flathdr|^d3dbridge|rror|CRASH|TIMEOUT" 2>&1 | grep -v "^$" | tee /dev/stderr \
        | grep -q "^flathdr_test: [1-9][0-9]* passed, 0 failed" || fails=$((fails + 1))
}
one "map e1m1; wait15; god; vr_flathdr_test off"
one "map e1m1; wait15; god; vr_flat_hdr_force 2; vr_flathdr_test"
one "map e1m1; wait15; god; vr_flat_hdr_force 1; vr_flathdr_test switch"
echo "flathdr_test.sh: $((3 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
