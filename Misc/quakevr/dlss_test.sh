#!/bin/bash
# dlss_test.sh <agent> -- NVIDIA DLSS in flat-screen play (Quake/vr/vr_dlss.cpp, the module Quake/vr/dlss; TEMPORAL.md 9a.7):
#  1. forced unavailable (any machine): Upscaling DLSS chosen, vr_nvidia_force_unavailable 5 (no nvngx_dlss.dll): DLSS
#     off, nothing evaluated (Upscaling acts as FSR), and each forced reason (1, 2, 5, 6) reads back; with Antialiasing
#     4x, the window keeps its MSAA (dlssopts: nothing else smooths then);
#  2.-4. DLAA, Quality, Ultra Performance (needs an RTX card, the module and nvngx_dlss.dll next to
#     the exe; the build only copies the module): every frame's view through DLSS, the output at the view's size, the
#     render size the mode's, no failure; no MSAA under it and no TAA resolve on top (Quality with Antialiasing 4x, Full
#     shading and flat TAA on: DLSS does the antialiasing in their place, TEMPORAL.md 9a.8).
#  Sharpening (vr_flat_upscale_sharpness, dlsssharpen): RCAS on DLSS's output every frame above 0 (Quality, Ultra
#  Performance at the default 0.5), never at 0 (DLAA).
# Each run ends on "dlss_test: N passed, M failed".
source "$(dirname "$0")/vulkan/not_drawn.sh"
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fails=0
one() { # <settings>
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "vid_fsaa 0; vr_flat_upscale 4; $1; map e1m1; vr_dlss_test 90" \
        -QuitOn "^dlss_test: [0-9]+ passed" -Timeout 120 -Filter "^dlss|rror|CRASH" 2>&1 | grep -v "^$" | tee >(cat >&2) \
        | grep -q "^dlss_test: [1-9][0-9]* passed, 0 failed" || fails=$((fails + 1))
}
one "vr_nvidia_force_unavailable 5; vid_fsaa 4"
one "vr_flat_dlss_mode 0; vr_flat_upscale_sharpness 0"
one "vr_flat_dlss_mode 1; vid_fsaa 4; vid_fsaamode 1; vr_flat_taa 1"
one "vr_flat_dlss_mode 4"
echo "dlss_test.sh: $((4 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
