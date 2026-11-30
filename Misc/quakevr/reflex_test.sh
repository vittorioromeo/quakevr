#!/bin/bash
# reflex_test.sh <agent> -- NVIDIA Reflex in flat-screen play (Quake/vr/vr_reflex.cpp, vr_d3dbridge.cpp; TEMPORAL.md 9a):
#  1. forced unavailable (any machine): vr_nvidia_force_unavailable 3, Reflex stays off with its reason, the window keeps
#     GL's present, and each of the four forced reasons reads back (vr_reflex_test's forced branch);
#  2. On, with the window resized while it runs (NVIDIA only): the D3D11 bridge presents, the driver's sleep mode reads
#     back, the markers are taken, NvAPI_D3D_GetLatency reports our frames, and the presented image is GL's (pixel for
#     pixel, vr_d3dbridge_check);
#  3. On + Boost, the same.
# 2 and 3 measure real latency: real clock (-RealTime). Each run ends on "reflex_test: N passed, M failed".
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fails=0
one() { # <script> [run.sh options]
    local script=$1
    shift
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" "$@" -Script "$script" -QuitOn "^reflex_test: [0-9]+ passed" \
        -Timeout 120 -Filter "^reflex|^d3dbridge|rror|CRASH" 2>&1 | grep -v "^$" | tee /dev/stderr \
        | grep -q "^reflex_test: [1-9][0-9]* passed, 0 failed" || fails=$((fails + 1))
}
one "vr_nvidia_force_unavailable 3; vr_flat_reflex 1; map e1m1; vr_reflex_test 60"
one "map e1m1; vr_flat_reflex 1; wait; wait; vr_d3dbridge_resize 800 600; vr_reflex_test 120" -RealTime
one "map e1m1; vr_flat_reflex 2; vr_reflex_test 120" -RealTime
echo "reflex_test.sh: $((3 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
