#!/usr/bin/env python3
"""Read back wound, burn and foreign-blood masks, including hand washing and held brushes.
Run after building the port and vkref. One game at a time, with validation and the core's checker.

SLOTS=6 python Misc/quakevr/vulkan/wounds_check.py --tree vkf4 --lane 5
"""
import argparse
import os
from pathlib import Path
import re

import numpy as np

import golden
from golden_scenes import HALL, spawn
import world_buffers as buffers

PRE = ("vr_retro 0;vr_detail 0;vr_rain 0;crosshair 0;r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0;"
       "developer 1;vr_hud_mode 0;vr_weapon_reflections 0;vr_wounds_pool 12;vr_wounds_own_res 512;vr_wounds_body_res 512;")
FINE = ("slots", "fine_slots", "blood_slots")
CHUNKY = ("slots", "blood_slots")


def sample(side):
    who = "reference" if side.ref else side.form
    paths = {}

    def dump(tag, images):
        commands = ""
        for image in images:
            key = tag + "_" + image
            path = Path(side.out) / (key + ".bin")
            paths[key] = path
            commands += f";vr_dump image wound_{image} 0 {path.as_posix()}"
        return commands

    script = (HALL + ";vr_physics_spawn monster_ogre 100 0;wait30;vr_wounds_test nearest 1 30;wait8;vr_wounds_info;"
              "vr_wrist_blood_test arm;vr_gore_hands_test main;vr_gore_hands_test off;wait3;vr_gore_hands_info" +
              dump("paint", FINE) + ";vr_gore_wash_test 0.25;vr_gore_hands_info" + dump("wash", FINE) +
              ";vr_body_head_wound_test;wait4;vr_wounds_own_res 0;vr_wounds_body_res 0;wait4;"
              "vr_wrist_blood_test hand;vr_gore_hands_test main;vr_gore_hands_info" + dump("chunky", CHUNKY) +
              ";vr_gore_wash_test 1;vr_gore_hands_info" + dump("clean", CHUNKY))
    log = side.run("masks", PRE + script, draw=True)
    buffers.check("PIPELINE MISSED" not in log and "head_wound_test: 11 passed, 0 failed" in log,
                  f"{who}: head and chest painted separately, no missing pipeline")
    buffers.check(log.count("washed off 3 of your masks (each texel once)") == 2,
                  f"{who}: both hands and body washed")

    box = (HALL + ";wait30;vr_test_spawn_dist 48;vr_test_spawn_hold 1;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;"
           "wait5;+grabmain;vr_mock_button main grip 1;wait2;vr_test_spawn 101;impulse 241;wait10;" +
           "vr_gore_spatter_test prop;wait2;" * 4 + "vr_gore_hands_info;vr_wounds_info" + dump("box", ("slots",)) +
           ";vr_wounds 0;wait5;vr_wounds 1;wait5;vr_gore_hands_info")
    log = side.run("box", PRE + box, draw=True)
    seen = re.findall(r"maps/b_shell0.bsp in the main hand: blood on (\d+) texels", log)
    buffers.check(len(seen) == 2 and int(seen[0]) > 0 and seen[1] == "0" and "PIPELINE MISSED" not in log,
                  f"{who}: held brush painted and cleared ({seen}), no missing pipeline")

    # Synthetic shotgun and melee injuries on every model in a two-monster fight, followed by a burning ogre.
    # Zero drains the burst on the same pose in both renderers. Even a
    # 100 ms allowance can split it during an instrumented pipeline build.
    fight = ("vr_wounds_pool 32;vr_wounds_budget 0;vr_wounds_splash_budget 0;" + HALL + ";" +
             spawn(("monster_ogre", 90, 35), ("monster_shambler", 130, -40)) +
             ";wait30;vr_wounds_test all 1 30;wait8;vr_wounds_test all 3 35 4 2;wait10;vr_wounds_info" +
             dump("hurt", ("slots",)) + ";vr_burn_test 1;wait40;vr_wounds_info" + dump("burn", ("slots",)))
    log = side.run("fight", PRE + fight, draw=True)
    buffers.check(log.count("vr_wounds_test: 11 models") == 2 and "monster_ogre lit" in log and "PIPELINE MISSED" not in log,
                  f"{who}: both hits and fire on the ogre, no missing pipeline")

    images = {}
    for key, path in paths.items():
        if not path.exists():
            buffers.check(False, f"{who}: missing {key}")
            continue
        row = np.fromfile(path, dtype=np.uint8)
        channels = 1 if "blood" in key else 4
        size = 512 if ("fine" in key or ("blood" in key and key.startswith(("paint", "wash")))) else 256
        images[key] = row.reshape((-1, size, size, channels))
        buffers.check(bool(row.any()) == (not key.startswith("clean")), f"{who}: {key} {np.count_nonzero(row)} nonzero bytes")
    for kind in ("fine_slots", "blood_slots"):
        before = images.get("paint_" + kind)
        after = images.get("wash_" + kind)
        if before is None or after is None:
            continue
        # A quarter of a full red channel, clamped to zero, once even on shared edges and the extra wire draw.
        delta = np.maximum(0, before[..., 0].astype(np.int16) - 64) - after[..., 0]
        buffers.check(np.max(np.abs(delta)) <= 1, f"{who}: {kind} quarter wash, worst error {np.max(np.abs(delta))}")
    return images, "Bresenham wound edges" in log


def neighbors(a, b, where):
    # Same channel and layer, including at the borders.
    layer, y, x, channel = where
    pixel = a[where].astype(np.int16)
    return np.minimum.reduce([np.abs(pixel - b[layer, np.clip(y + dy, 0, b.shape[1] - 1),
                                             np.clip(x + dx, 0, b.shape[2] - 1), channel])
                              for dx in (-1, 0, 1) for dy in (-1, 0, 1)])


def compare(ref, images, form, bresenham):
    for name, a in ref.items():
        b = images.get(name)
        tag = f"{form} {name}"
        if b is None or a.shape != b.shape:
            buffers.check(False, f"{tag}: missing or wrong dimensions")
            continue
        d = np.abs(a.astype(np.int16) - b)
        count = np.count_nonzero(d)
        worse = np.where(d > 1)
        n = len(worse[0])
        if n and bresenham:
            # Patchy blood uses a hard threshold. An edge can move to the next texel, in either direction.
            match = np.maximum(neighbors(a, b, worse), neighbors(b, a, worse))
            if "blood" in name:
                passed = n <= 0.0001 * a.size and np.max(match) <= 1
            else:
                passed = n <= 2 and np.max(match) <= 8
        else:
            # The core's fallback uses the device's ordinary rasterization rules on the wire pass.
            passed = n <= max(8, 0.0003 * a.size)
        buffers.check(passed, f"{tag}: {count} of {a.size} bytes differ, {n} by more than 1")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tree", default=Path(__file__).resolve().parents[3].name)
    parser.add_argument("--ref", default="vkref")
    parser.add_argument("--lane", type=int, default=5)
    args = parser.parse_args()
    args.no_validation = False
    tree = Path(golden.AGENTS) / args.tree
    args.out = (tree / "scratch" / "wound_checks").as_posix()
    os.environ["QVR_REF_FILES"] = "@" + (tree / "Quake/ported.txt").as_posix()
    ref, _ = sample(buffers.Side(args, "pc", True, args.lane))
    os.environ.pop("QVR_REF_FILES")
    for form in ("pc", "quest"):
        images, bresenham = sample(buffers.Side(args, form, False, args.lane))
        compare(ref, images, form, bresenham)
    print(f"wounds: {buffers.passed} passed, {buffers.failed} failed")
    return int(buffers.failed != 0)


if __name__ == "__main__":
    raise SystemExit(main())
