#!/usr/bin/env python3
"""Exercise the moving grass maps, their uploads and the strided shadow casters.

SLOTS=6 python Misc/quakevr/vulkan/grass_check.py --tree vkf1 --lane 15
"""
import argparse
from pathlib import Path
import re

import golden
import world_buffers as buffers

# Keep the bend map moving long enough for 600 updates even when a quiet frame skips a splat.
# A cut changes the CPU's cells. Let the next view send them before checking the GPU's tiles.
BURST = ("vr_grass_blast_ring 145;wait60;" * 4 +
         "vr_grass_burn_here;vr_grass_walk;vr_grass_cut_here;wait3;vr_grass_burn_verify;")
SCRIPT = ("vr_preset_revert_fps 0;vr_standalone_preset 0;wait30;vr_dynres 0;vr_stereo_single 1;vr_eye_subimage 1;"
          "vid_fsaa 0;r_oit 0;vr_bloom 0;vr_heat_haze 0;vr_dither 0;vr_grade 0;vr_upscale 0;vr_taa 0;"
          "vr_mirror_hz 0;vr_render_scale 0.75;vr_grass 1;vr_grass_shadows 2;vr_shadow_dlights 1;vr_grass_interact 1;"
          "vr_scenario grass_e1m1;wait120;vr_grass_shadow_testlights 3 260 48 90;tune vr_grass_shadow_fraction 0.33;"
          "vr_grass_probe 2;vr_grass_burn_here;vr_grass_walk;vr_grass_bend_verify 600;wait10;"
          "vr_grass_info;vr_grass_fire_info;" + BURST * 6 + "vr_stereo_single_info;wait6")

# Look down into e2m3's kelp. A cut used to reach the GPU texture while the
# vertex shader ignored it. Keep bending and loose clippings out of the counts.
KELP = ("vr_grass 1;vr_grass_wind 0;vr_grass_interact 0;tune vr_grass_cut_clippings 0;"
        "map e2m3;wait35;god;notarget;setpos -66 588 -359 59 0 0;wait60;vr_grass_probe 2;wait10;"
        "vr_grass_cut_here;wait8;vr_grass_probe 2;wait10;vr_grass_burn_verify;"
        "vr_grass_cut_clear;wait10;vr_grass_probe 2;wait10")


def check_kelp(form, log):
    samples = [int(n) for n in re.findall(r"vr_grass_probe: 1 eyes .*? (\d+) samples", log)]
    buffers.check(bool(re.search(r"vr_grass_cut_here: [1-9]\d* cells cut", log)), f"{form}: cut kelp")
    buffers.check(bool(re.search(r"vr_grass_burn_verify: seat 1 .*? [1-9]\d* populated tiles, 0 differ, UBO matches", log)),
                  f"{form}: kelp cuts reached the GPU")
    buffers.check(len(samples) == 6 and 0 < min(samples[2:4]) and
                  max(samples[2:4]) < 0.9 * min(samples[:2] + samples[4:]),
                  f"{form}: kelp covers less of the view until cuts clear {samples}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tree", default=Path(__file__).resolve().parents[3].name)
    parser.add_argument("--lane", type=int, default=15)
    args = parser.parse_args()
    args.out = (Path(golden.AGENTS) / args.tree / "scratch" / "grass_check").as_posix()
    args.no_validation = False
    for form in ("pc", "quest"):
        side = buffers.Side(args, form, False, args.lane)
        log = side.run("grass", SCRIPT, extra="+vr_mock_eye_size 768", draw=True)
        checks = (
            (r"vr_grass_bend_verify: 600 frames, [1-9]\d* texels .* 0 differ .*: PASS", "600 bend updates"),
            (r"vr_grass_cut_here: [1-9]\d* cells cut", "cut blades"),
            (r"vr_grass_fire_info: .* [1-9]\d* alight now", "burning blades"),
            (r'vr_grass_shadow_fraction = "0.33"', "every third blade selected"),
            (r"vr_grass_info: grass shadows all lights: .* [1-9]\d* blades sent", "shadow casters"),
            (r"vr_stereo_single 1: multiview available; [1-9]\d* of \d+ frames single-pass", "multiview"),
        )
        for pattern, what in checks:
            buffers.check(re.search(pattern, log) is not None, f"{form}: {what}")
        counters = re.findall(r"vr_grass_probe: 2 eyes .*? (\d+) samples", log)
        buffers.check(len(counters) == 2 and all(int(n) > 0 for n in counters), f"{form}: visible samples {counters}")
        reads = re.findall(r"vr_grass_burn_verify: seat 1 .*? ([1-9]\d*) populated tiles, 0 differ, UBO matches", log)
        buffers.check(len(reads) == 6, f"{form}: {len(reads)}/6 burn windows match the tiles and uniforms")
        buffers.check(not re.search(r"^qvk:|^PIPELINE MISSED\s+\w+\s+grass", log, re.M), f"{form}: no scheduling or grass pipeline errors")
        check_kelp(form, side.run("kelp", KELP, extra="-flatscreenmode", draw=True))
    print(f"grass: {buffers.passed} passed, {buffers.failed} failed")
    return int(buffers.failed != 0)


if __name__ == "__main__":
    raise SystemExit(main())
