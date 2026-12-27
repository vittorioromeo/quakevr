"""Judge the tracked-leg strike detector on recorded takes, without a headset or a map.

  python Misc/quakevr/slimelegs_replay.py <kit tree>           every take through the game's own detector: a table
  python Misc/quakevr/slimelegs_replay.py --cut <csv or folder>...   add recorder takes (foot_*.csv) to the kept ones

The kept takes are Misc/quakevr/slimelegs/takes.txt, cut down to what the detector reads. The game's side is the console
command vr_slime_replay (Quake/vr/vr_legstrike_replay.cpp): it also plays each take mirrored, slower, faster, at other
rates, with noise, glued together and with the calves only."""
import csv
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
TAKES = HERE / "slimelegs" / "takes.txt"
# What each kind of take should give: the attack impulses (kick 19, sweep 113, stomp 114). "no": foot_no_<strike>, a
# movement that is not that strike, nor any other.
WANTED = dict(front=[19], side=[19], thai=[19], shin=[113], sweep=[113], stomp=[114], nudge=[], step=[], pose=[], no=[])
# Takes that hold something else than their name says.
WANTED_TAKE = {"stomp_2026-12-27_16-51-27": [114, 114]}  # (two stomps in one take)

HEADER = """# Leg takes for vr_slime_replay, cut from the motion recorder's files by Misc/quakevr/slimelegs_replay.py --cut.
# take <name> <the attack impulses it should give>
# then a line an update: sender time ms, arrival time ms, height loss mm, headset yaw in the room (1/100 degree), and for the
# left and the right leg: thigh xyz, shin xyz, toes xy (directions x1000, headset frame: forward, left, up)
"""


def cut(path):
    name = path.stem.removeprefix("foot_")
    with path.open(encoding="utf-8-sig") as src:
        rows = list(csv.DictReader(line for line in src if not line.startswith("#")))
    out, seq, first = [], None, None
    for r in rows:
        if r["sl_seq"] == seq or r["sl_live"] != "1" or r["sl_aligned"] != "1":
            continue
        seq = r["sl_seq"]
        stamp, arrival = float(r["sl_stamp"]), float(r["realtime"]) - float(r["sl_age"])
        first = first or (stamp, arrival)
        yaw = (float(r["yaw"]) - float(r["play_yaw"]) + 180) % 360 - 180
        v = [(stamp - first[0]) * 1000, (arrival - first[1]) * 1000, float(r["sl_drop"]) * 1000, yaw * 100]
        for leg in "lr":
            v += [float(r[f"sl_{leg}_{part}_{a}"]) * 1000 for part, axes in (("thigh", "xyz"), ("shin", "xyz"), ("toes", "xy")) for a in axes]
        out.append(" ".join(str(round(x)) for x in v))
    wanted = WANTED_TAKE.get(name, WANTED[name.split("_")[0]])
    return name, "\n".join([" ".join(["take", name, *map(str, wanted)]), *out]) + "\n"


def cut_all(paths):
    kept = {}
    if TAKES.exists():
        for part in TAKES.read_text().split("\ntake ")[1:]:
            kept[part.split()[0]] = "take " + part.rstrip("\n") + "\n"
    for p in paths:
        for f in sorted(p.glob("foot_*.csv")) if p.is_dir() else [p]:
            name, text = cut(f)
            kept[name] = text
    TAKES.parent.mkdir(exist_ok=True)
    TAKES.write_text(HEADER + "".join(kept[k] for k in sorted(kept)), newline="\n")
    print(f"{len(kept)} takes in {TAKES}, {TAKES.stat().st_size // 1024} KB")


def play(tree):
    run = HERE.parents[3] / "qvr-kit" / "run.sh"
    return subprocess.call(["C:/Program Files/Git/bin/bash.exe", str(run), tree, "-Timeout", "60",
                            "-Script", f'vr_slime_replay "{TAKES.as_posix()}";quit',
                            "-Filter", "vr_slime_replay|slime take|slime rate", "-QuitOn", r"vr_slime_replay: \d+ passed"])


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    sys.exit(cut_all([Path(p) for p in sys.argv[2:]]) if sys.argv[1] == "--cut" else play(sys.argv[1]))
