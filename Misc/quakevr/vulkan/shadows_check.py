#!/usr/bin/env python3
"""Compare shadow depth, texel by texel. Run after building the port and vkref.

SLOTS=6 python Misc/quakevr/vulkan/shadows_check.py --tree vke6 --lane 6
One game at a time. The PC uses viewport indexing, -vkmobile draws a face at a time.
vr_shadow_layered_check also compares the two paths within a frame on the PC.
"""
import argparse
import os
from pathlib import Path
import re

import numpy as np

import golden
from golden_scenes import LIGHTS, ROOM
import world_buffers as buffers

PRE = ("vr_retro 0;vr_detail 0;vr_rain 0;crosshair 0;r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0;"
       "vr_shadow_atlas 2048;vr_shadow_maplights 4;vr_shadow_maplight_size 128;vr_shadow_stats 1;")
CASES = {
    "lights": (ROOM + ";wait60" + LIGHTS, r"3 dynamic \(1 spot\)"),
    # Build this cache after joining the map. Earlier cameras can leave unused tiles with old depths.
    "maplights": ("vr_shadow_maplights 0;map e2m1;wait15;god 1;notarget 1;vr_ao_finish;vr_shadow_maplights 4;wait80", r"[1-4] map lights"),
    # The reference shadows use the previous frame of gust animation. Hold its phase fixed for
    # the depth comparison. Keep wind, bending and grass shadows enabled in both renderers.
    "portal": ("vr_grass_gust 0;map start;wait15;god 1;notarget 1;setpos 544 1320 24 0 90 0;wait100;vr_light_test 60 60 50;wait12",
               r"[1-9] portal"),
    "ropes": ("map vrropesdemo;wait60;vr_rope_shadows 2;vr_rope_shadow_light;wait15;vr_rope_shadow_info",
              r"vr_rope_shadow_info: .* [1-9]\d* ropes made"),
}
ATLASES = ("shadow_atlas", "shadow_static_atlas")


def capture(side, name):
    script, evidence = CASES[name]
    who = f"{name}, {'reference' if side.ref else side.form}"
    files = [Path(side.out) / f"{name}_{a}.bin" for a in ATLASES]
    dumps = "".join(f";vr_dump image {a} 0 {p.as_posix()}" for a, p in zip(ATLASES, files))
    # Compare identical layered draws with and without the instance cache. The three
    # lights in this room share enough casters to exercise indirect draw grouping.
    grouped = not side.ref and side.form == "pc" and name == "lights"
    checks = ";vr_shadow_layered_check;wait8"
    if grouped:
        checks += ";developer 1;vr_shadow_layered 1;vr_shadow_layered_check 1 cache;wait8"
    log = side.run(name, PRE + script + dumps + checks, draw=True)
    buffers.check(re.search(evidence, log) is not None, f"{who}: light or rope reached the atlas")
    if not side.ref:
        buffers.check("PIPELINE MISSED" not in log, f"{who}: all pipelines ready")
        if side.form == "pc":
            comparisons = re.findall(r"^  (?:static )?atlas \d+x\d+: (\d+) texels differ", log, re.M)
            buffers.check(comparisons == ["0", "0"] * (2 if grouped else 1) and "no viewport indexing" not in log,
                          f"{who}: face and layered depth, differing texels {comparisons}")
            if grouped:
                counts = re.findall(r"shadow group .*instance rows (\d+) -> (\d+).*draws (\d+) -> (\d+)", log)
                buffers.check(any(0 < int(b) < int(a) and 0 < int(d) < int(c) for a, b, c, d in counts),
                              f"{who}: cached rows and grouped draws both used")
    result = {}
    for atlas, path in zip(ATLASES, files):
        if not buffers.check(path.is_file() and "written to " + path.as_posix() in log, f"{who}: wrote {atlas}"):
            continue
        d = np.fromfile(path, dtype="<f4")
        if buffers.check(d.size and np.any(d > 0) and np.all((d >= 0) & (d <= 1)),
                         f"{who}: {atlas}, {np.count_nonzero(d)} nonzero depths"):
            result[atlas] = d.view("<u4")
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tree", default=Path(__file__).resolve().parents[3].name)
    parser.add_argument("--ref", default="vkref")
    parser.add_argument("--lane", type=int, default=6)
    parser.add_argument("--only", default="", help="regular expression of cases")
    args = parser.parse_args()
    tree = Path(golden.AGENTS) / args.tree
    args.out = (tree / "scratch" / "shadow_depth").as_posix()
    args.no_validation = False
    cases = [name for name in CASES if re.search(args.only, name)]
    if not cases:
        parser.error("no shadow cases matched")
    for name in cases:
        os.environ["QVR_REF_FILES"] = "@" + (tree / "Quake/ported.txt").as_posix()
        ref = capture(buffers.Side(args, "pc", True, args.lane), name)
        os.environ.pop("QVR_REF_FILES")
        for form in ("pc", "quest"):
            depths = capture(buffers.Side(args, form, False, args.lane), name)
            for atlas in ATLASES:
                if atlas in depths and atlas in ref:
                    a, b = depths[atlas], ref[atlas]
                    diff = int(np.count_nonzero(a != b)) if a.shape == b.shape else "different sizes"
                    buffers.check(diff == 0, f"{name}, {form}: {atlas}, {diff} of {b.size} texels differ")
    print(f"shadow depth: {buffers.passed} passed, {buffers.failed} failed")
    return int(buffers.failed != 0)


if __name__ == "__main__":
    raise SystemExit(main())
