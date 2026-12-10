#!/bin/bash
# dlssfg_test.sh <agent> -- NVIDIA DLSS Frame Generation in flat-screen play (Quake/vr/vr_dlssfg.cpp, the D3D12 bridge
# Quake/vr/vr_d3dbridge.cpp, the module Quake/vr/dlss; TEMPORAL.md 9b):
#  1. forced unavailable (any machine): Frame Generation chosen, vr_nvidia_force_unavailable 7 (no nvngx_dlssg.dll): off,
#     nothing generated, each forced reason (7, 8, 5) reads back;
#  2. Upscaling not DLSS: off with "Needs Upscaling: DLSS";
#  3. 2x while turning (fixed frames): every frame of play generated (the test starts at the first generated frame),
#     one generated present per real one, Reflex on with latency reports, and the HUD not smeared on the presented
#     generated frame (its pixels the real frame's);
#  4. the same on the real clock with host_maxfps 120 (-RealTime: pacing is real time): the generated and real presents
#     evenly spaced (the two gaps within 35% of each other), and the frame rates (fgperf): presented >= (multiplier -
#     0.2) x real, real >= 80% of the FPS limit (the cap is the real frames'; it used to fall to ~10-25 fps).
#  5. 3 with HDR output on (vr_flat_hdr_force 1: the scRGB swapchain; ROUND28 "flathdr2"): the images scRGB, the same
#     checks (and in every run with frames: the HUD-less copy is this frame's view, the HUD a part of the window);
#  6. 3 with vr_flat_hdr_force 2 (the GL-only HDR chain, an SDR present): the HUD-less copy from its float target;
#  7. walking up to vrstart's lit stairs and grass (fixed frames), and 8. the same under HDR output at his paper white
#     with a 1000-nit peak (flathdr3: the stairs warped into waves): each generated frame between its two real
#     neighbours (in every fixed-frame run: the warp error, the worst band of rows' |G - R1| + |G - R0| over |R1 - R0|,
#     at most 2 on average; good frames 1-1.6, the HDR waves were 2.7-5).
# 3-8 need an RTX 40-series card, the module and nvngx_dlss.dll + nvngx_dlssg.dll next to the exe
# (copied from the SDK into the build folder for tests; never shipped). Each run ends on "dlssfg_test: N passed, M failed".
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fails=0
one() { # <settings> [run.sh options]
    local script=$1
    shift
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" "$@" -Script "vid_fsaa 0; vid_vsync 0; vr_flat_dlss_mode 1; vr_flat_dlss_fg 1; $script" \
        -QuitOn "^dlssfg_test: [0-9]+ passed" -Timeout 150 -Filter "^dlssfg|rror|CRASH" > scratch/dlssfg_one.log 2>&1
    tr '\r' '\n' < scratch/dlssfg_one.log | grep -v "^$"
    grep -q "^dlssfg_test: [1-9][0-9]* passed, 0 failed" scratch/dlssfg_one.log || fails=$((fails + 1))
}
mkdir -p scratch
one "vr_flat_upscale 4; vr_nvidia_force_unavailable 7; map e1m1; vr_dlssfg_test 30"
one "vr_flat_upscale 1; map e1m1; vr_dlssfg_test 30"
one "vr_flat_upscale 4; map e1m1; +left; vr_dlssfg_test 120"
one "vr_flat_upscale 4; host_maxfps 120; map e1m1; +left; vr_dlssfg_test 240" -RealTime
one "vr_flat_upscale 4; vr_flat_hdr_force 1; map e1m1; +left; vr_dlssfg_test 120"
one "vr_flat_upscale 4; vr_flat_hdr_force 2; map e1m1; +left; vr_dlssfg_test 120"
one "vr_flat_upscale 4; map vrstart; +forward; vr_dlssfg_test 240"
one "vr_flat_upscale 4; vr_flat_hdr_force 1; vr_flat_hdr_paperwhite 290; vr_flat_hdr_peak 1000; map vrstart; +forward; vr_dlssfg_test 240"
echo "dlssfg_test.sh: $((8 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
