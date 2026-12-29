#!/bin/bash
# Native Vulkan frame generation, pacing and HUD restoration in flat-screen play.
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
#  6. 3 with vr_flat_hdr_force 2 (the offscreen HDR chain, an SDR present): the HUD-less copy from its float target;
#  7. walking up to vrstart's lit stairs and grass (fixed frames), and 8. the same under HDR output at his paper white
#     with a 1000-nit peak (flathdr3: the stairs warped into waves): each generated frame between its two real
#     neighbours (in every fixed-frame run: the warp error, the worst band of rows' |G - R1| + |G - R0| over |R1 - R0|,
#     at most 2 on average; good frames 1-1.6, the HDR waves were 2.7-5).
#  9. after a slow stretch (vr_dlssfg_bench's second number: 40 frames 22 ms longer; the real clock) the next 30 frames run
#     at 80% or more of their usual rate. Compare medians of three short launches per condition.
# 10. the same HDR turn with and without a crosshair. Check for the reticle outside the real HUD as well.
# 3-10 need an RTX 40-series card, the module and nvngx_dlss.dll + nvngx_dlssg.dll next to the exe
# (copied from the SDK into the build folder for tests; never shipped). Each run ends on "dlssfg_test: N passed, M failed".
source "$(dirname "$0")/vulkan/not_drawn.sh"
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
slow() { # <slow ms>
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -RealTime -Script "vr_fixed_frames 0; host_maxfps 0; vid_fsaa 0; \
vid_vsync 0; vr_flat_upscale 4; vr_flat_dlss_mode 1; vr_flat_dlss_fg 1; map e1m1; vr_dlssfg_bench 30 $1" \
        -QuitOn "^dlssfg_bench: done" -Timeout 150 -Filter "^dlssfg_bench: (fg|present thread gaps|simulation to real present)|rror|CRASH" 2>&1
}
# Alternate launch order. Keep the 30-frame recovery window short enough to expose stale pacing.
{ slow 22; slow 0; slow 0; slow 22; slow 22; slow 0; } > scratch/dlssfg_one.log
tr '\r' '\n' < scratch/dlssfg_one.log | awk '
    function median(a, b, c) {
        if ((a <= b && b <= c) || (a >= b && b >= c)) return b
        if ((b <= a && a <= c) || (b >= a && a >= c)) return a
        return c
    }
    /^dlssfg_bench: fg/ {
        ++n
        for (i = 1; i < NF; i++) {
            value = i + 1
            if ($i == "real") fps[n] = $value + 0
            if ($i == "presented") shown[n] = $value + 0
        }
    }
    # 30 real frames, each paired with one generated frame, give 59 successive gaps.
    /^dlssfg_bench: present thread gaps/ {
        if ($NF == "(59)" && $7 > 0 && $7 <= $9 && $9 <= $11 && $11 <= $13) gaps++
    }
    # Simulation latency is measured once per real frame, after its final present returns.
    /^dlssfg_bench: simulation to real present/ {
        if ($NF == "(30)" && $8 > 0 && $8 <= $10 && $10 <= $12 && $12 <= $14) latencies++
    }
    END {
        pairs = n == 6
        for (i = 1; i <= n; i++) {
            if (fps[i] <= 0 || shown[i] < 1.8 * fps[i]) {
                printf "dlssfg_test: sample %d expected 2x, got %.1f / %.1f presented / real fps\n", i, shown[i], fps[i]
                pairs = 0
            }
        }
        if (n != 6) printf "dlssfg_test: expected six samples, got %d\n", n
        after = median(fps[1], fps[4], fps[5])
        normal = median(fps[2], fps[3], fps[6])
        if (gaps != 6) printf "dlssfg_test: expected six gap distributions, got %d\n", gaps
        if (latencies != 6) printf "dlssfg_test: expected six latency distributions, got %d\n", latencies
        ok = pairs && gaps == 6 && latencies == 6 && after >= 0.8 * normal
        printf "dlssfg_test: after a slow stretch: %.1f real fps, without one %.1f: %s\n", after, normal,
            ok ? "1 passed, 0 failed" : "0 passed, 1 failed"
        exit !ok
    }' || fails=$((fails + 1))
python "$(dirname "$0")/dlssfg_crosshair_test.py" "$AGENT" || fails=$((fails + 1))
echo "dlssfg_test.sh: $((10 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
