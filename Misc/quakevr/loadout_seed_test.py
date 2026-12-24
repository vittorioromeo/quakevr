#!/usr/bin/env python3
"""The loadout rules' seed (ARMED_MONSTERS.md, "Loadout rules"), over whole maps: python loadout_seed_test.py <kit> <agent>

One game of e1m2 and e1m3 with the ogres armed (vr_agogre 1): each map's armed humanoids and their weapons
(vr_loadouts_map's hash) the same after a save and its load, after a restart, and when the next map is reached again;
another in a new game. Ends on `loadout_seed_test: N passed, M failed`."""
import os
import re
import subprocess
import sys

# Git's bash on Windows (a plain "bash" may be WSL's, which cannot run the kit).
BASH = os.environ.get("KIT_BASH", "C:/Program Files/Git/bin/bash.exe" if os.name == "nt" else "bash")
STEPS = [  # (what, the commands before the census, the step whose hash it must have, or -(step + 1): must not have)
    ("e1m2, a new game", "map e1m2", None),
    ("... saved and loaded", "save loadoutseed;wait30;load loadoutseed", 0),
    ("... on to e1m3", "changelevel e1m3", None),
    ("... e1m2 loaded again, on to e1m3 again", "load loadoutseed;wait60;changelevel e1m3", 2),
    ("... e1m3 restarted", "restart", 2),
    ("e1m2, another new game", "map e1m2", -1),
]


def main():
    kit, agent = sys.argv[1], sys.argv[2]
    script = "sv_random_seed 0;vr_map_seed -1;vr_fresh_map_seeds 1;vr_agogre 1;skill 2"
    for _, commands, _ in STEPS:
        script += ";" + commands + ";wait90;vr_loadouts_map;wait2"
    out = subprocess.run([BASH, kit + "/run.sh", agent, "-Script", script + ";echo seed steps over;wait2;quit", "-Filter",
                          "armed, hash|seed steps|Host_Error", "-QuitOn", "^seed steps over", "-Timeout", "170"],
                         capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout
    seen = re.findall(r"loadouts: .*?(\d+)\s+armed,\s+hash\s+([0-9a-f]{8})", out)
    passed = failed = 0
    if len(seen) != len(STEPS):
        print(out[-2000:])
        print("FAIL %d of %d steps answered" % (len(seen), len(STEPS)))
        failed += 1
    for i, ((count, digest), (what, _, want)) in enumerate(zip(seen, STEPS)):
        ok = int(count) > 0 and (want is None or (digest == seen[want][1] if want >= 0 else digest != seen[-want - 1][1]))
        passed += ok
        failed += not ok
        print("%s %s: %s armed, %s" % ("PASS" if ok else "FAIL", what, count, digest))
    print("loadout_seed_test: %d passed, %d failed" % (passed, failed))
    return failed > 0


if __name__ == "__main__":
    sys.exit(main())
