#!/usr/bin/env python3
"""occlusion_check.py -- does the world hide only what can't be seen? (vr/vr_occlusion.cpp)

  python occlusion_check.py --tree vulkan [--jobs 3] [--first-lane 30] [--label occl]

Places spread over maps full of models (their monsters' and items' origins, any direction), both eyes, drawn by the tree's
build twice: with the culling and without it (r_perf_off 4194304, not in release builds). golden.py compares the two sets:
the same clock and random numbers, so any picture that differs has something missing. Exit 1 then.
"""
import argparse
import os
import subprocess
import sys

import golden
import golden_scenes as scenes

AD = "vr_campaign_native ad;wait30;"
LIT = "con_logcenterprint 0;r_fullbright 1;"
MAPS = (
    ("magna", AD + "map ad_magna", "-game ad -game quakevr",
     [(2256, 944, -328, 90), (-2272, 2208, 208, 45), (-592, -960, -1112, 180), (736, 3760, -144, 90), (-144, 248, 976, 90),
      (-2784, -480, 176, 315), (-376, 2328, 672, 270), (1888, 3087, 1434, 270), (992, 1968, 0, 45), (1968, 2992, -48, 225),
      (384, -1184, 748, 225), (-1536, 712, 200, 315), (1248, 64, 725, 135), (-2768, 1056, 424, 315)]),
    ("tfuma", AD + "map ad_tfuma", "-game ad -game quakevr",
     [(-360, -104, 488, 135), (1816, -1728, -408, 180), (-1328, 1360, 80, 90), (984, 992, 40, 135),
      (-1720, -1136, 632, 225), (-2736, 0, 56, 315), (1232, -608, 494, 270), (-560, -1552, -336, 90), (664, -1312, -400, 90)]),
    ("e1m3", "skill 3;map e1m3", "",
     [(-1048, -752, -80, 0), (1008, -656, -192, 180), (32, -1544, 72, 180), (24, 152, -192, 225),
      (1592, 112, -120, 180), (-960, -1664, 80, 0), (-224, -656, -312, 315)]),
    ("hub", "map start", "", [(544, 288, 50, 90), (544, 700, 50, 45), (544, 1200, 50, 180), (200, 1500, 50, 270), (900, 1500, 50, 135)]),
)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tree", required=True)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--first-lane", type=int, default=30)
    ap.add_argument("--label", default="occl")
    args = ap.parse_args()
    if os.environ.get("QVR_OCCLUSION_SCENES") != "1": # a run of golden.py each, with these scenes (below)
        env = dict(os.environ, QVR_OCCLUSION_SCENES="1")
        runs = []
        for k, (what, pre) in enumerate((("with", []), ("without", ["--pre", "r_perf_off 4194304"]))):
            cmd = [sys.executable, "-B", os.path.abspath(__file__), "--tree", args.tree, "record", "--tree", args.tree,
                   "--label", "%s_%s" % (args.label, what), "--jobs", str(args.jobs), "--first-lane", str(args.first_lane + 10 * k)] + pre
            runs.append(subprocess.Popen(cmd, env=env))
        bad = [r.wait() for r in runs]
        cmd = [sys.executable, "-B", os.path.abspath(__file__), "--tree", args.tree, "compare", args.label + "_without", args.label + "_with"]
        sys.exit(subprocess.call(cmd, env=env) or max(bad))


if __name__ == "__main__":
    if os.environ.get("QVR_OCCLUSION_SCENES") == "1":
        scenes.SCENES[:] = []
        for name, start, games, places in MAPS:
            shots = ";".join("setpos %d %d %d 0 %d 0;wait40;@shot p%02d" % (p + (i,)) for i, p in enumerate(places))
            scenes.add("occlusion_" + name, "models behind the world's walls", LIT + start + ";" + scenes.CALM + ";noclip;wait100;" + shots, timeout=300, games=games)
        # A hole carved through a wall by the game's own test, five soldiers behind it, seen from both sides.
        hole = "vr_geomod_test find;wait10;vr_geomod_test placeback;wait20;%s;wait30;vr_geomod_test place;wait30;@shot before;vr_geomod_test carve;wait150;" \
               "vr_geomod_test place;wait40;@shot hole;vr_geomod_test placeback;wait40;@shot back" % scenes.spawn(*(("monster_army", ahead, 0) for ahead in (-200, -130, -70, 70, 130)))
        for name, start, games in (("magna", MAPS[0][1], MAPS[0][2]), ("e1m3", MAPS[2][1], "")):
            scenes.add("occlusion_hole_" + name, "a wall with a hole", LIT + "vr_geomod 1;" + start + ";" + scenes.CALM + ";wait100;" + hole, timeout=300, games=games)
        del sys.argv[1:3]
        sys.exit(golden.main())
    main()
