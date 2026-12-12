"""drill_measure.py -- the drill's bit and handles measured on quakevr/progs/v_drill.mdl (as the engine draws it).

    python Misc/quakevr/models_src/drill/drill_measure.py [--check] [--profile]

Reads frame 0 of the exported model (its vertices as the engine has them: bytes times the header's scale plus its
origin) and finds:
  - the bit's slices (a spiral cone since drillfeel: no steps): SLICE units of it at a time about its axis (y 0, z -3,
    along +x), back from its point to the collar's sleeve, each with its widest vertex's radius (its lands': the
    flutes are cut into it);
  - the handlebar's top bar and the rear grip (the points weapons.txt's hotspots and anchors name), for reference.
--check: the table in Quake/vr/vr_drill.cpp (`steps[]`) must match the model (0.35 units along, 0.12 in radius): its
length and widest radius are the bit's (a foe's grind, the walls' hold letting it in). Exits 1 on a mismatch.
--profile: every ring of vertices found (x, radius), before they are grouped into slices.
"""
import math
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", "..", ".."))
MDL = os.path.join(ROOT, "quakevr", "progs", "v_drill.mdl")
CPP = os.path.join(ROOT, "Quake", "vr", "vr_drill.cpp")
AXIS_Y, AXIS_Z = 0.0, -3.0
BIT_FROM_X = 44.4  # the bit past the chuck's sleeve (README: sleeve x 40.4..44.3)
SLICE, SLICES = 5.0, 5  # (a slice's length back from the point; the last goes on to BIT_FROM_X)


def frame0(path):
    data = open(path, "rb").read()
    ident, version = struct.unpack_from("<4si", data, 0)
    if ident != b"IDPO":
        raise SystemExit("%s: not a Quake model" % path)
    scale = struct.unpack_from("<3f", data, 8)
    origin = struct.unpack_from("<3f", data, 20)
    numskins, sw, sh, numverts, numtris, numframes = struct.unpack_from("<6i", data, 48)
    off = 84
    for _ in range(numskins):
        group = struct.unpack_from("<i", data, off)[0]
        off += 4
        if group == 0:
            off += sw * sh
        else:
            nb = struct.unpack_from("<i", data, off)[0]
            off += 4 + 4 * nb + nb * sw * sh
    off += numverts * 12 + numtris * 16
    ftype = struct.unpack_from("<i", data, off)[0]
    if ftype != 0:
        raise SystemExit("%s: frame 0 is a group" % path)
    off += 4 + 4 + 4 + 16
    verts = []
    for i in range(numverts):
        b = struct.unpack_from("<4B", data, off + i * 4)
        verts.append(tuple(b[k] * scale[k] + origin[k] for k in range(3)))
    return verts, scale


def rings(verts, scale):
    """The bit's rings: vertices past the sleeve near the axis, grouped by x (within a byte's step), each ring's
    widest radius."""
    tol = scale[0] * 0.75
    pts = []
    for x, y, z in verts:
        r = math.hypot(y - AXIS_Y, z - AXIS_Z)
        if x >= BIT_FROM_X and r < 6.2:
            pts.append((x, r))
    pts.sort()
    out = []
    for x, r in pts:
        if out and x - out[-1][0] <= tol:
            out[-1][1] = max(out[-1][1], r)
            out[-1][2].append(x)
        else:
            out.append([x, r, [x]])
    return [(sum(xs) / len(xs), r) for _, r, xs in out], max(x for x, _ in pts)


def steps_of(profile, tip):
    """The slices: (from, to) back from the tip and the widest radius there (its ends' between two rings included)."""
    def radius_at(x):
        for (xa, ra), (xb, rb) in zip(profile, profile[1:]):
            if xa <= x <= xb:
                return ra + (rb - ra) * (x - xa) / max(1e-6, xb - xa)
        return 0.0
    out = []
    for i in range(SLICES):
        a, b = i * SLICE, (i + 1) * SLICE if i + 1 < SLICES else tip - BIT_FROM_X
        inside = [r for x, r in profile if a <= tip - x <= b]
        out.append((round(a, 2), round(b, 2), round(max(inside + [radius_at(tip - a), radius_at(tip - b)]), 2)))
    return out


def table_of_cpp():
    text = open(CPP, encoding="utf-8").read()
    body = re.search(r"constexpr BitStep steps\[\] = \{(.*?)\};", text, re.S)
    if not body:
        raise SystemExit("%s: no steps[] table" % CPP)
    return [tuple(float(v) for v in m) for m in re.findall(r"\{\s*([\d.]+)f,\s*([\d.]+)f,\s*([\d.]+)f\}", body.group(1))]


def main():
    verts, scale = frame0(MDL)
    profile, tip = rings(verts, scale)
    if "--profile" in sys.argv:
        for x, r in profile:
            print("ring x %.2f radius %.2f" % (x, r))
    steps = steps_of(profile, tip)
    print("drill_measure: the bit's point at x %.2f; %d slices (back from the tip, model units):" % (tip, len(steps)))
    for a, b, r in steps:
        print("  %.2f .. %.2f  radius %.2f" % (a, b, r))
    if "--check" in sys.argv:
        cpp = table_of_cpp()
        ok = len(cpp) == len(steps) and all(
            abs(c[0] - s[0]) <= 0.35 and abs(c[1] - s[1]) <= 0.35 and abs(c[2] - s[2]) <= 0.12 for c, s in zip(cpp, steps))
        print("drill_measure: vr_drill.cpp's steps %s the model's" % ("match" if ok else "DO NOT match"))
        if not ok:
            for c in cpp:
                print("  cpp %.2f .. %.2f  radius %.2f" % c)
            sys.exit(1)


if __name__ == "__main__":
    main()
