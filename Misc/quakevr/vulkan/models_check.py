"""Check model culling and instance preparation with a mock headset and a flat window.

Run from any worktree after a developer build. One game at a time, validation and
synchronization checks on. The flat test redraws each eye alone and compares the
pixels to both eyes in one pass. The headset test recomputes worker results
on the main thread (vr_alias_jobs 2) and compares the transforms and lighting.
The item test draws with and without joining skins, then reuploads the meshes
with and without pools.
"""
import argparse
from pathlib import Path
import re

import golden_scenes
import world_buffers as buf


def check_form(args, form):
    side = buf.Side(args, form, False, args.lane)
    scene = "vr_retro 0;vr_hud_mode 0;vr_detail 0;vr_rain 0;vr_dynres 0;vr_weapon_reflections 0;" + golden_scenes.LINE

    def record(name):
        return " -vkrecordpipelines %s/%s.txt" % (side.out, name) if args.record else ""

    flat = side.run("eyes", scene + ";vr_alias_eyes;wait5", extra="-flatscreenmode" + record("eyes"), draw=True)
    buf.check(re.search(r"^ALIASEYES OK: .* [1-9]\d* triangles for both", flat, re.M),
              form + " two eyes in one pass match the separate eyes")
    buf.check(re.search(r"^ALIASEYES near: [1-9]\d* models asked, 0 answers wrong", flat, re.M),
              form + " near-eye culling agrees for both, left, right and neither")

    vr = side.run("jobs", "vr_alias_jobs 2;" + scene + ";vr_alias_rows_hash;wait15;vr_alias_rows_hash", extra=record("jobs"), draw=True)
    parts = re.findall(r"^vr_alias_rows_hash: (.+?) taken \d+, checked (\d+), differ (\d+)", vr, re.M)
    buf.check(re.search(r"^vr_alias_rows_hash: [1-9]\d* batches, [1-9]\d* rows, hash \w+; [1-9]\d* of", vr, re.M),
              form + " worker lists used to prepare models")
    buf.check(len(parts) == 3 and all(int(n) and not int(bad) for _, n, bad in parts),
              form + " workers agree with the main thread " + str(parts))

    items = next(s["script"].split(";@")[0] for s in golden_scenes.SCENES if s["name"] == "alias_items")
    # Keep one frame between changing r_perf_off (1048576 = one batch per skin)
    # and hashing the draws. Make sure a smaller batch count kept every row.
    run = "vr_shadow_dlights 0;vr_shadow_maplights 0;" + items
    run += ";r_perf_off 1048576;wait5;vr_alias_rows_hash;wait10;vr_alias_rows_hash"
    run += ";r_perf_off 0;wait5;vr_alias_rows_hash;wait10;vr_alias_rows_hash"
    run += ";r_alias_pool 0;wait5;r_alias_pool_info;r_alias_pool 1;wait5;r_alias_pool_info"
    log = side.run("skins", run, extra=record("skins"), draw=True)
    counts = re.findall(r"^vr_alias_rows_hash: (\d+) batches, (\d+) rows,", log, re.M)
    buf.check(len(counts) == 3 and int(counts[0][0]) > int(counts[2][0]) and counts[0][1] == counts[2][1],
              form + " joining skins reduces batches with every row drawn " + str(counts[::2]))
    pools = re.findall(r"^alias mesh pools: r_alias_pool ([01]), \d+ pools, this map's (\d+) models, (\d+) pooled", log, re.M)
    buf.check(len(pools) >= 2 and pools[-2][0] == "0" and pools[-2][2] == "0" and
              pools[-1][0] == "1" and int(pools[-1][2]) > 0 and pools[-1][1] == pools[-2][1],
              form + " pools disabled then restored with the same models " + str(pools[-2:]))
    if not args.record:
        buf.check("PIPELINE MISSED" not in flat + vr + log, form + " all model test pipelines ready")


def main():
    root = Path(__file__).resolve().parents[3]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--lane", type=int, default=5)
    parser.add_argument("--forms", nargs="+", choices=("pc", "quest"), default=["pc", "quest"])
    parser.add_argument("--record", action="store_true", help="collect pipeline records in scratch/models")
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
