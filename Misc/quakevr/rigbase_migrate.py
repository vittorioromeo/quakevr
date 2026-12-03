#!/usr/bin/env python3
"""rigbase_migrate.py: what a kind's shipped pose keys would become on the rig-derived base pose (vr_agpose_rigbase 1,
rigauto3), the pose drawn unchanged. Reads, never writes, Quake/vr/vr_agpose.cpp.

A key's places (RPos, LPos) are added to the base pose's hand goals after its torso turn, so the same drawn goal on the
new base is the key's place plus (old base goal - new base goal). Both are measured by the Rig Studio's Problems scan
with its per-key dump, once with each base (his keys as shipped, every kind's Compare grid):

  run.sh <tree> -ExtraArgs -flatscreenmode -Script "vr_agpose_rigbase 0;vr_rigstudio monster_vr_grunt 4;wait 300;
      vr_rigstudio_qol scandump" -QuitOn "rigqol scan:"     (its qconsole.log: old.log; again with rigbase 1: new.log)

  python Misc/quakevr/rigbase_migrate.py <kind 0-5> old.log new.log [out.txt]

Prints how big the kind's key places are now and would be (RMS, units), and writes the would-be rows (vr_agpose.cpp's
shipped[] format, each with its old places in a comment) to out.txt. Only codes with a shipped row of the kind's own and
measured in both scans move; a hand whose goal is a second grip (it follows the right weapon) keeps its LPos.
"""
import math
import os
import re
import sys

KIND, CLASS, POSE = 100000, 1000, 10
PARTS = 11
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def scan(path):
    rows = {}
    for line in open(path, encoding="utf-8", errors="replace"):
        if "rigqol key:" not in line or " goal " not in line:
            continue
        h, t = line.split("rigqol key:")[1].split(":", 1)
        kind, klass, pose, phase = (int(x) for x in h.split())
        w = t.split()
        i = w.index("goal")
        g = w[i + 1:i + 10]
        rows[kind * KIND + klass * CLASS + pose * POSE + phase] = dict(
            gr=int(g[0]), pr=[float(x) for x in g[1:4]], gl=int(g[4]), sec=int(g[5]), pl=[float(x) for x in g[6:9]])
    return rows


def shipped():
    text = open(os.path.join(ROOT, "Quake", "vr", "vr_agpose.cpp"), encoding="utf-8").read()
    body = text[text.index("constexpr ShippedRow shipped[]"):]
    body = body[:body.index("};")]
    rows = []
    for m in re.finditer(r"^\s*(// .*)\n\s*\{(\d+), \{([^}]*)\}\}", body, re.M):
        v = [float(x.rstrip("f")) for x in m.group(3).split(",") if x.strip()]
        rows.append((int(m.group(2)), m.group(1).strip(), v + [0.0] * (PARTS * 3 - len(v)), len(v)))
    return rows


def fmt(x):
    s = ("%.2f" % x).rstrip("0").rstrip(".")
    s = "0" if s in ("-0", "") else s
    return s + ("f" if "." in s else ".f")


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 1
    kind = int(sys.argv[1])
    old, new = scan(sys.argv[2]), scan(sys.argv[3])
    out = open(sys.argv[4], "w", encoding="utf-8") if len(sys.argv) > 4 else None
    n = moved = unmeasured = 0
    before, after = [], []
    smaller = 0
    for code, title, v, length in shipped():
        if code // KIND != kind:
            continue
        n += 1
        o, w = old.get(code), new.get(code)
        if not o or not w:
            unmeasured += 1
            continue
        nv = list(v)
        for part, (gk, pk, own) in ((0, ("gr", "pr", True)), (6, ("gl", "pl", not o["sec"] and not w["sec"]))):
            if own and o[gk] in (1, 2) and w[gk] == o[gk]:
                for c in range(3):
                    nv[part + c] = v[part + c] + o[pk][c] - w[pk][c]
                b = math.sqrt(sum(v[part + c] ** 2 for c in range(3)))
                a = math.sqrt(sum(nv[part + c] ** 2 for c in range(3)))
                before.append(b)
                after.append(a)
                smaller += 1 if a < b - 0.05 else 0
        moved += 1
        if out:
            print("    // %s (was RPos %s, LPos %s)" % (title.lstrip("/ "), " ".join(fmt(x) for x in v[0:3]),
                                                       " ".join(fmt(x) for x in v[6:9])), file=out)
            print("    {%d, {%s}}," % (code, ", ".join(fmt(x) for x in nv[:length])), file=out)
    rms = lambda xs: math.sqrt(sum(x * x for x in xs) / len(xs)) if xs else 0.0
    print("rigbase_migrate kind %d: %d shipped rows, %d migrated (%d not measured by the scan); %d hand places: RMS %.2f -> %.2f "
          "units, mean %.2f -> %.2f, %d smaller" % (kind, n, moved, unmeasured, len(before), rms(before), rms(after),
                                                 sum(before) / max(1, len(before)), sum(after) / max(1, len(after)), smaller))
    return 0


if __name__ == "__main__":
    sys.exit(main())
