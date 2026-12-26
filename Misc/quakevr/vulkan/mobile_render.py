"""Compare the desktop and Quest Vulkan profiles in a drawn mock headset.

The two eyes, the six reflection faces and the complete texture inventory come
from fresh frames under synchronization validation. --record collects missing
pipeline combinations for development. Normal runs require every one prewarmed.
"""
import argparse
from collections import Counter
import os
from pathlib import Path
import re
import shutil
import subprocess

import numpy as np
from PIL import Image

import golden
import window_check


def pixels(path):
    with Image.open(path) as im:
        return np.asarray(im.convert("RGB"), dtype=np.int16)


def capture(args, name, mobile, settings, shot=1, assets=False):
    lane = Path(golden.KIT) / "bases" / args.tree / f"qbase.lane{args.lane}/quakevr"
    dest = Path(golden.AGENTS) / args.tree / "scratch/mobile_render" / name
    dest.mkdir(parents=True, exist_ok=True)
    env, extra = window_check.layer("mobile" if mobile else "plain", args.lane)
    if args.record:
        extra += " -vkrecordpipelines " + (dest / "pipelines.txt").as_posix()
    script = ("sv_random_seed 7;vr_particle_seed 7;vr_map_seed 7;vr_setup_pending 0;" + settings +
              ";vr_dynres 0;map e1m1;wait120;vr_ao_finish;vr_stereo_single_info;vr_eyeshot " + str(shot) +
              ";wait3;vr_stereo_single_info;vr_world_texarrays_report;" +
              ("vr_envmap_dump;imagehash;" if assets else "") + "echo MOBILE_DONE;toggleconsole;quit")
    cmd = [golden.BASH, golden.KIT + "/run.sh", args.tree, "-Draw", "-Full", "-Timeout", "360",
           "-ExtraArgs", extra, "-Script", script]
    result = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    log = result.stdout + result.stderr
    (dest / "console.log").write_text(log, encoding="utf-8")
    files = re.findall(r"^Wrote (eyeshots/[\w-]+_[LR]\.png)", log, re.M)
    valid = (not result.returncode and "MOBILE_DONE" in log and "validation on" in log
             and "vk validation: 0 errors" in log and len(files) == 2 and "PIPELINE MISSED" not in log)
    if assets:
        valid &= bool(re.search(r"Wrote .*envmap\.tga", log) and re.search(r"^imagehash: \d+ textures", log, re.M))
    if not valid:
        for line in log.splitlines():
            if re.search(r"PIPELINE MISSED|TIMEOUT|Sys_Error|Host_Error|vk validation: [1-9]", line):
                print(line)
        raise RuntimeError(f"{name} did not finish cleanly, see {dest}/console.log")
    for f in files:
        shutil.copyfile(lane / f, dest / (f[-5] + ".png"))
    if assets:
        for f in ("envmap.tga", "imagehash.txt"):
            shutil.copyfile(lane / f, dest / f)
    print(f"  {name} drew both eyes, all pipelines ready and zero validation errors", flush=True)
    return dest, log


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tree", nargs="?", default=Path(__file__).resolve().parents[3].name)
    parser.add_argument("--lane", type=int, default=int(os.environ.get("QVR_LANE") or 225))
    parser.add_argument("--record", action="store_true")
    args = parser.parse_args()
    golden.prepare_lane(args.tree, "qbase", args.lane)
    tests = []

    def check(ok, text):
        print("mobile_render:", "PASS" if ok else "FAIL", text, flush=True)
        tests.append(bool(ok))

    def compare(a, b, suffix, moved=.02, diff=3., exact=False):
        for file in suffix:
            x, y = pixels(a / file), pixels(b / file)
            desc = f"{a.name} and {b.name}, {file}"
            if x.shape != y.shape:
                check(False, f"{desc} size mismatch {x.shape} {y.shape}")
                continue
            if file.endswith(".png"):
                check(min((im.max(axis=2) > 8).mean() for im in (x, y)) >= .1, desc + " have lit pixels")
            delta = np.abs(x - y)
            changed = int((delta.max(axis=2) > 0).sum())
            share, mean = (delta.sum(axis=2) > 60).mean(), delta.mean()
            check(changed == 0 if exact else share < moved and mean < diff,
                  f"{desc} {changed} pixels differ, {share:.6%} over 60, mean {mean:.4f}")

    def textures(a, b):
        x, y = [Counter((folder / "imagehash.txt").read_text(encoding="utf-8", errors="replace").splitlines())
                for folder in (a, b)]
        check(x == y and x.total() > 100, f"{a.name} and {b.name} texture checksums, "
              f"{x.total()} and {y.total()}, {max((x-y).total(), (y-x).total())} different")

    eyes = ("L.png", "R.png")
    base = "vr_stereo_single 0;vr_taa 1;vid_fsaa 0"
    pc, _ = capture(args, "pc", False, base, assets=True)
    quest, log = capture(args, "quest", True, base, assets=True)
    compare(pc, quest, (*eyes, "envmap.tga"))
    textures(pc, quest)
    counts = re.search(r"^world arrays last frame: (\d+) draws of many, (\d+) calls in them, (\d+) alone, (\d+) on", log, re.M)
    check(counts and int(counts[1]) > 0 and int(counts[2]) >= 50 and int(counts[4]) <= 10,
          counts[0] if counts else "array report missing")
    off, log = capture(args, "individual", True, base + ";vr_world_texarrays 0", assets=True)
    check("0 draws of many, 0 calls in them, 0 alone" in log, "individual textures with arrays off")
    compare(quest, off, eyes, .0001, .1)
    textures(quest, off)

    # Check the models' affine coordinates, including interpolation with the
    # multiview index in the vertex shader. Both use native noperspective.
    affine = "r_softemu_mdl_warp 1;vid_fsaa 0;vr_stereo_single "
    two, log = capture(args, "affine_two", True, affine + "0")
    check("0 of 3 frames single-pass" in log, "separate affine draws")
    one, log = capture(args, "affine_one", True, affine + "1")
    check("3 of 3 frames single-pass" in log, "multiview affine draws")
    compare(two, one, eyes, .0001, .1)

    preset = "vr_standalone_preset 0;vr_render_scale 0.9;vr_upscale 0"
    # Isolate addressing from the direct path's different color format.
    # Both intermediate views must agree exactly. Compare the shipped direct
    # path separately against the same view through post processing.
    post = preset + ";vr_tile_grade -1"
    before, _ = capture(args, "before_resample", True, post + ";vr_eye_subimage 0", 2)
    sub, _ = capture(args, "subimage", True, post + ";vr_eye_subimage 1")
    direct, _ = capture(args, "tile", True, preset)
    full, _ = capture(args, "full", False, "vr_render_scale 0.9;vr_upscale 0")
    compare(before, sub, eyes, exact=True)
    compare(direct, sub, eyes)
    for eye in eyes:
        h, w = pixels(sub / eye).shape[:2]
        fh, fw = pixels(full / eye).shape[:2]
        check(fw > w and fh > h, f"{eye} desktop fills its image {fw}x{fh}, mobile uses {w}x{h}")
    print(f"mobile_render: {sum(tests)} passed, {tests.count(False)} failed")
    return int(not all(tests))


if __name__ == "__main__":
    raise SystemExit(main())
