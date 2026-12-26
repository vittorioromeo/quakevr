#!/bin/bash
# Local desktop swapchain recovery with native DLSS and frame generation enabled.
# Usage: vkpresent_test.sh <worktree>. Only the game's test window is resized.
set -eu
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
export QVR_LANE=${QVR_LANE:-1}
run() {
    local mode=$1 play=$2 log=$S/vkpresent_$1.log script
    script="volume 0; bgmvolume 0; vid_fsaa 0; vr_flat_upscale 4; vr_flat_dlss_mode 0; vr_flat_dlss_fg 1; vr_flat_reflex 2; vr_flat_taa 0; vr_flat_render_scale 1; $play; map e1m1; wait180; vk_window_count;"
    for size in "1280 720" "960 540"; do
        script+="vk_window_lose; wait50; vk_window_count; vid_window_resize $size; wait50; vr_flat_dlss_fg 0; wait30; vr_flat_dlss_fg 1; wait30; vk_window_count;"
    done
    bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode -noudp -vkdebug -vkgoon" -Timeout 210 -Full \
        -Script "$script vr_dlssfg_stats; echo VKP_END; toggleconsole; quit" > "$log" 2>&1
    python - "$mode" "$log" <<'PY'
import re, sys, pathlib
mode, log = sys.argv[1:]
text = pathlib.Path(log).read_text(encoding="utf-8", errors="replace")
counts = [tuple(map(int, row)) for row in re.findall(
    r"^vk_window_test: (\d+) swapchains, the last (\d+)x(\d+) .*? (\d+) frames shown, \d+ left out, (\d+) surfaces lost", text, re.M)]
checks = {"five samples": len(counts) == 5,
          "completion": "VKP_END" in text and "exit=0" in text,
          "no Vulkan errors": "vk validation: 0 errors" in text,
          "no failures": not re.search(r"^PIPELINE MISSED|^vk validation: ERROR|^dlss(?:fg)?: .*failed|^ENGINE CRASH", text, re.M | re.I)}
if mode == "single":
    checks["frames generated"] = re.search(r"^Frame Generation: 2x, [1-9]\d+ frames", text, re.M) is not None
if len(counts) == 5:
    checks["shown after every change"] = all(a[3] < b[3] for a, b in zip(counts, counts[1:]))
    checks["two lost surfaces"] = counts[-1][4] - counts[0][4] == 2
    checks["both swapchains remade"] = all(counts[i][0] > counts[i-1][0] for i in (1, 3))
    checks["sizes"] = counts[2][1:3] == (1280,720) and counts[4][1:3] == (960,540)
bad = [name for name, ok in checks.items() if not ok]
print(f"vkpresent_test: {mode} {len(checks)-len(bad)} passed, {len(bad)} failed", bad or "")
if bad:
    print(counts, log)
    sys.exit(1)
PY
}
run single "maxplayers 1"
run split "scr_splitlayout 4; deathmatch 0; coop 1; maxplayers 4; seat_fill 2"
