#!/bin/bash
# Vulkan Reflex in flat-screen play. Verify refusal reasons, normal low latency
# across a swapchain resize, and Boost. Capture and compare an actual present.
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fails=0
one() { # <script> [run.sh options]
    local script=$1
    shift
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" "$@" -Script "$script" -QuitOn "^reflex_test: [0-9]+ passed" \
        -Timeout 120 -Filter "^reflex|^VK_WINDOW|rror|CRASH" 2>&1 | grep -v "^$" | tee >(cat >&2) \
        | grep -q "^reflex_test: [1-9][0-9]* passed, 0 failed" || fails=$((fails + 1))
}
one "vr_nvidia_force_unavailable 3; vr_flat_reflex 1; map e1m1; vr_reflex_test 60"
one "vr_flat_hdr 0; map e1m1; vr_flat_reflex 1; wait; wait; vid_unlock; vid_width 800; vid_height 600; vid_restart; vr_reflex_test 120" -RealTime
one "vr_flat_hdr 0; map e1m1; vr_flat_reflex 2; vr_reflex_test 120" -RealTime
# Loading panels can present in the middle of simulation. They must not
# end the host's Reflex markers. Also replace the swapchain during the run.
one "vr_flat_hdr 0; vr_flat_reflex 2; map e1m1; wait24; vr_reflex_test 240; wait30; map e1m2; wait44; vid_unlock; vid_width 800; vid_height 600; vid_restart; wait30; map e1m1" -RealTime
echo "reflex_test.sh: $((4 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
