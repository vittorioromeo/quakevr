#!/usr/bin/env python3
"""Read back live and baked decals, including a growing array, and exercise moving, cut brushes.
Run after building the port and vkref. One game at a time, with validation and the core's checker.

SLOTS=6 python Misc/quakevr/vulkan/decals_check.py --tree vkf3 --lane 5
"""
import argparse
import os
from pathlib import Path
import re

import numpy as np

import golden
from golden_scenes import HALL
import world_buffers as buffers

PRE = ("vr_retro 0;vr_detail 0;vr_rain 0;crosshair 0;r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0;"
       "developer 1;vr_permdecal_atlas 1024;vr_decal_max 1024;")
# Six of the first 500 rays miss a markable face in the hall. Check the actual number baked.
MARKS = HALL + ";wait40;vr_mock_look 50 0;" + "vr_decal_stress 50 32;wait2;" * 10 + "vr_decal_stress 6 32;wait90;vr_permdecal_info"
ARENA = "map vrarena;wait30;god;vr_arena_test 16;wait600;vr_arena_xray_shown"


def run(side, name, script):
    log = side.run(name, PRE + script, draw=True)
    if not side.ref:
        buffers.check("PIPELINE MISSED" not in log and "write after" not in log.lower(), f"{name}, {side.form}: pipelines and upload order")
    return log


def marks(side, dense):
    name = "grown" if dense else "marks"
    who = f"{name}, {'reference' if side.ref else side.form}"
    out = Path(side.out)
    files = [out / f"{name}{i}.bin" for i in range(4)]
    live = out / f"{name}_live.bin"
    script = ("vr_permdecal_density 0.25;" if dense else "") + MARKS
    script += "".join(f";vr_dump image vr_permanent_decals {i} {p.as_posix()}" for i, p in enumerate(files))
    script += f";vr_dump image decal_atlas 0 {live.as_posix()}"
    log = run(side, name, script)
    buffers.check("permdecals: 500 stamps kept" in log and "baked 500 stamps" in log and "0 dropped" in log,
                  f"{who}: 500 marks baked")
    buffers.check("same as the table" in log, f"{who}: table readback")
    if dense:
        buffers.check(re.search(r"grown [1-9]\d* times", log), f"{who}: grew the atlas")
    images = []
    for path in [live] + files:
        if not buffers.check(path.is_file() and "written to " + path.as_posix() in log, f"{who}: wrote {path.name}"):
            return []
        pixels = np.fromfile(path, dtype="<u4")
        if not buffers.check(pixels.size and pixels.min() < pixels.max(), f"{who}: nonuniform {path.name}"):
            return []
        images.append(pixels)
    return images


def motion(side):
    # 500 + 12 * (30 + 100) fixed frames in addition to the time taken by the blasts.
    doors = ("vr_geomod 1;vr_geomod_protect 0;vr_permdecal_density 0.25;vr_permdecal_bake_max 512;vr_blastmat 0;"
             "map e1m1;wait30;god;notarget;vr_geomoddoors_test before;vr_geomoddoors warm *1;"
             "vr_waitprint 900 geomoddoors: pieces' models ready;vr_geomoddoors_test blast;wait500;"
             "vr_geomoddoors_test rest;vr_decal_stress 64 48;impulse 9;wait40;vr_geomodx_test find 12;vr_geomodx_test body on;")
    walls = "".join(f"vr_geomodx_test blastat {i};vr_geomodx_test settle;wait30;vr_decal_stress 48 48;wait100;" for i in range(12))
    finish = ("vr_geomodx_test body;vr_permdecal_info;vr_permdecal_table_ring 0;"
              "vr_geomodx_test capfill 30;wait50;vr_permdecal_info")
    log = run(side, "motion", doors + walls + finish)
    for check in ("geomoddoors_before", "geomoddoors_blast", "geomoddoors_rest", "geomodx_body", "geomodx_capfill_30"):
        buffers.check(re.search(rf"^{check}: [1-9]\d* passed, 0 failed", log, re.M), f"{side.form}: {check}")
    buffers.check(log.count("geomodx: settle -- 1 carved, 0 refused") == 12, f"{side.form}: 12 wall cuts")
    for mode in ("ring", "in place"):
        buffers.check(re.search(rf"table buffer \({mode} \d+\) same as the table", log), f"{side.form}: {mode} table")


def compare(ref, images, who, exact):
    for i, (a, b) in enumerate(zip(ref, images)):
        tag = f"{who}, " + ("source atlas" if not i else f"baked mip {i - 1}")
        if not buffers.check(a.shape == b.shape, f"{tag}: length {b.size} vs {a.size}"):
            continue
        mask = a != b
        different = int(np.count_nonzero(mask))
        if not i or not different:
            buffers.check(not different, f"{tag}: {different} differing texels of {b.size}")
            continue
        # The source must be byte-identical. For the filtered bakes measure all four channels
        # and the worst RGB error (in 10-bit units). --exact also requires all packed words equal.
        rgb = np.array([0, 10, 20])
        err = np.abs(((a[mask, None] >> rgb) & 1023) - ((b[mask, None] >> rgb) & 1023))
        buffers.check(not exact and different <= b.size * 0.002 and err.max() <= 32,
                      f"{tag}: {different} differing texels of {b.size}, worst RGB {err.max()}/1023")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tree", default=Path(__file__).resolve().parents[3].name)
    parser.add_argument("--ref", default="vkref")
    parser.add_argument("--exact", action="store_true", help="require bitwise equality of the filtered bakes too")
    parser.add_argument("--lane", type=int, default=5)
    parser.add_argument("--only", default="", help="regex of marks, grown, motion or arena")
    args = parser.parse_args()
    args.no_validation = False
    tree = Path(golden.AGENTS) / args.tree
    args.out = (tree / "scratch" / "decal_checks").as_posix()
    cases = [name for name in ("marks", "grown", "arena", "motion") if re.search(args.only, name)]
    if not cases:
        parser.error("no matching cases")
    for name in cases:
        if name in ("marks", "grown"):
            os.environ["QVR_REF_FILES"] = "@" + (tree / "Quake/ported.txt").as_posix()
            ref = marks(buffers.Side(args, "pc", True, args.lane), name == "grown")
            os.environ.pop("QVR_REF_FILES")
        for form in ("pc", "quest"):
            side = buffers.Side(args, form, False, args.lane)
            if name == "arena":
                log = run(side, name, ARENA)
                buffers.check("arena: test 16 over: 9 passed, 0 failed" in log, f"{form}: arena outlines")
            elif name == "motion":
                motion(side)
            else:
                images = marks(side, name == "grown")
                compare(ref, images, f"{form} {name}", args.exact)
    print(f"decals: {buffers.passed} passed, {buffers.failed} failed")
    return int(buffers.failed != 0)


if __name__ == "__main__":
    raise SystemExit(main())
