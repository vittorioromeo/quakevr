# vrmantle: the upward speed a down stroke of both hands gives in water (his words: "a fast hand motion going downwards
# in water should still give the player upwards momentum"), slow / medium / fast, under water, at the surface in open
# water, at a pool's edge (the hands in the water beside the bank) and with the hands coming down on the bank's top.
#   python vrmantle_strokes.py <tag> <map> [extra console commands]
# Prints a row per place and speed: the body's upward speed before the stroke, its peak during and after it, the rise.
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import qvrtest  # noqa: E402

AGENT = os.path.basename(qvrtest.TREE)   # (the worktree this file is in)
OUT = qvrtest.TREE + "/scratch/vrmantle/strokes"
PALM = {"main": "0 0 90", "off": "0 0 -90"}
SURF, POOL_X = 16, 1 * 192 + 64          # pool 1: the edge 16 over the water, 96 deep
TOP = (SURF + 32.2) / 37.8               # the bank's top as a mock hand's height (a swimmer afloat at the surface)
SPEEDS = (("slow", 0.8), ("medium", 1.5), ("fast", 2.5))
PLACES = {  # y, z, the jump held, the stick forward, the stroke's start (s), hands: from, to (m up), ahead (m)
    "under": (-592, -SURF - 34, False, False, 0.3, 0.8, 0.1, 0.3),
    "open": (-592, -SURF - 10, False, False, 0.3, 0.8, 0.1, 0.3),
    "edge": (-548, -SURF - 10, False, False, 0.3, 0.8, 0.1, 0.3),
    "wall": (-548, -SURF - 10, False, False, 0.3, 0.8, 0.1, 0.7),
    "bank": (-548, -SURF - 10, False, False, 0.3, TOP + 0.25, TOP - 0.45, 0.9),
}


def play(place, speed):
    y, z, jump, stick, t0, a, b, ahead = PLACES[place]
    dur = (a - b) / speed
    L = ["0.000 head 0 1.646 0"]
    for h, x in (("off", -0.25), ("main", 0.25)):
        L += [f"0.000 {h} {x} {a:.3f} -{ahead} {PALM[h]}", f"{t0:.3f} {h} {x} {a:.3f} -{ahead} {PALM[h]}",
              f"{t0 + dur:.3f} {h} {x} {b:.3f} -{ahead} {PALM[h]}", f"{t0 + dur + 3:.3f} {h} {x} {b:.3f} -{ahead} {PALM[h]}"]
    if jump:
        L.append("0.000 cmd +jump")
    if stick:
        L.append("0.000 cmd vr_mock_stick off 0 1")
    L += [f"{t0:.3f} cmd echo VM_STROKE", f"{t0 + dur:.3f} cmd echo VM_STROKE_END", f"{t0 + dur + 1.2:.3f} cmd echo VM_DONE"]
    return L


def main():
    tag, level = sys.argv[1], sys.argv[2]
    extra = sys.argv[3] if len(sys.argv) > 3 else ""
    os.makedirs(OUT, exist_ok=True)
    print("%s (%s): place speed | up speed before, peak in the stroke, peak after it (u/s) | rise (units) | pushes" % (tag, level))
    for place in PLACES:
        for name, speed in SPEEDS:
            path = "%s/%s_%s.txt" % (OUT, place, name)
            with open(path, "w", newline="\n") as f:
                f.write("\n".join(play(place, speed)) + "\n")
            y, z = PLACES[place][0], PLACES[place][1]
            script = ("map %s; wait15; god; notarget; vr_water_jump 0; vr_weapon_grip_mode 0; vr_climb_debug 2; vr_swim_debug 1; %s; "
                      "setpos %d %d %d 0 90 0; noclip; wait20; vr_mock_play %s" % (level, extra, POOL_X, y, z, path))
            text = qvrtest.run_sh(AGENT, ["-Script", script, "-QuitOn", "VM_DONE", "-Timeout", "120",
                                "-Filter", "^climbtrace|VM_|^climb:|^swim|waterclimb|water climb"])
            phase, before, z0, zmax = 0, None, None, None
            peak = [None, None, None]
            notes = []
            for line in text.splitlines():
                if "VM_STROKE_END" in line:
                    phase = 2
                elif "VM_STROKE" in line:
                    phase = 1
                m = re.match(r"climbtrace \S+ (\S+) org \S+ \S+ (\S+) vel \S+ \S+ (\S+)", line)
                if m:
                    zz, vz = float(m.group(2)), float(m.group(3))
                    if phase == 0:
                        before, z0 = vz, zz
                    else:
                        peak[phase] = vz if peak[phase] is None else max(peak[phase], vz)
                        zmax = zz if zmax is None else max(zmax, zz)
                    if m.group(1) != "free" and m.group(1) not in notes:
                        notes.append(m.group(1))
                elif line.startswith("swim ") and "push" in line:
                    notes.append(line.split(":")[0] + " " + line[line.index("push"):].strip()[:24])
                elif phase and (line.startswith("climb:") or "waterclimb" in line.lower() or "water climb" in line.lower()):
                    notes.append(line.strip()[:70])
            fmt = lambda v: "   n/a" if v is None else "%6.1f" % v
            print("%-6s %-6s | %s %s %s | %s | %s" % (place, name, fmt(before), fmt(peak[1]), fmt(peak[2]),
                                                    fmt(None if zmax is None or z0 is None else zmax - z0), "; ".join(notes[:3])))
            sys.stdout.flush()


main()
