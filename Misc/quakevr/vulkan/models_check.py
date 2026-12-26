"""Check model culling and instance preparation with a mock headset and a flat window.

Run from any worktree after a developer build. One game at a time, validation and
synchronization checks on. The flat test redraws each eye alone and compares the
model pixels to both eyes in one pass. The headset test recomputes worker results
on the main thread (vr_alias_jobs 2) and compares the transforms and cull results.
"""
import argparse
from pathlib import Path
import re

import golden_scenes
import world_buffers as buf


def check_form(args, form):
    side = buf.Side(args, form, False, args.lane)
    scene = "vr_retro 0;vr_hud_mode 0;vr_detail 0;vr_rain 0;vr_dynres 0;vr_weapon_reflections 0;" + golden_scenes.LINE
    flat = side.run("eyes", scene + ";vr_alias_eyes;wait5", extra="-flatscreenmode", draw=True)
    buf.check(re.search(r"^ALIASEYES OK: .* [1-9]\d* triangles for both", flat, re.M),
              form + " two eyes in one pass match the separate eyes")
    buf.check(re.search(r"^ALIASEYES near: [1-9]\d* models asked, 0 answers wrong", flat, re.M),
              form + " near-eye culling agrees for both, left, right and neither")

    vr = side.run("jobs", "vr_alias_jobs 2;" + scene + ";vr_alias_rows_hash;wait15;vr_alias_rows_hash", draw=True)
    parts = re.findall(r"^vr_alias_rows_hash: (.+?) taken \d+, checked (\d+), differ (\d+)", vr, re.M)
    buf.check(re.search(r"^vr_alias_rows_hash: [1-9]\d* batches, [1-9]\d* rows, hash \w+; [1-9]\d* of", vr, re.M),
              form + " worker lists used to prepare models")
    buf.check(parts and all(int(n) and not int(bad) for _, n, bad in parts),
              form + " workers agree with the main thread " + str(parts))


def main():
    root = Path(__file__).resolve().parents[3]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--lane", type=int, default=5)
    parser.add_argument("--forms", nargs="+", choices=("pc", "quest"), default=["pc", "quest"])
    args = parser.parse_args()
    args.tree = root.name
    args.out = (root / "scratch" / "models").as_posix()
    args.no_validation = False
    for form in args.forms:
        check_form(args, form)
    print("models: %d passed, %d failed" % (buf.passed, buf.failed))
    return bool(buf.failed)


if __name__ == "__main__":
    raise SystemExit(main())
