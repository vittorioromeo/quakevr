# map_framed.py -- how a map's framed pictures (a lantern's glass, a target, a button...) lie on their faces, worked out
# from the .map's numbers: for each brush face with one of the textures, the part of the picture it shows (in copies:
# 0..1 across and down is the whole picture once, centred; 0..3 three whole ones side by side). A face is wrong when it
# cuts its picture. The hub's buttons (BANDS): their sides, top and bottom show the picture's outer frame only, the
# front's picture folded round them (vrstart_gen.py button_tex).
#
#   python Misc/quakevr/maps/map_framed.py <map> [texture=WxH ...] [--all] [--hidden]
#
# Without textures: the hub's (FRAMED). --all: the good faces too. Faces flat against another brush's, wholly covered by
# it, are never seen: skipped, unless --hidden. Ends on "map_framed: N faces, M wrong".
import re
import sys

FRAMED = {"qvr_lantern": (32, 32), "qvr_target": (64, 64), "+0hubstone": (32, 32), "hubstoneoff": (32, 32)}
BANDS = {"+0hubstone": 3 / 32}
NUM = r"(-?[\d.]+(?:e-?\d+)?)"
FACE = re.compile(r"^\( %s %s %s \) \( %s %s %s \) \( %s %s %s \) (\S+) \[ %s %s %s %s \] \[ %s %s %s %s \] \S+ %s %s" % ((NUM,) * 19))
EPS = 0.02  # copies: half a texel of a 32-texel picture is 0.016


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def brushes(path):
    """[(line, [(normal, distance, texture, u, v, uoff, voff, su, sv)])] of a Valve 220 .map."""
    cur, start = None, 0
    with open(path, encoding="latin-1") as f:
        for i, line in enumerate(f, 1):
            if line[0] == "{":
                cur, start = [], i
            elif line[0] == "}":
                if cur:
                    yield start, cur
                cur = None
            elif line[0] == "(" and cur is not None:
                m = FACE.match(line)
                if not m:
                    raise SystemExit("%s:%d: not a Valve 220 face" % (path, i))
                g = m.groups()
                p = [float(x) for x in g[:9]]
                a, b, c = p[0:3], p[3:6], p[6:9]
                n = cross([a[k] - b[k] for k in range(3)], [c[k] - b[k] for k in range(3)])
                size = dot(n, n) ** 0.5
                n = tuple(x / size for x in n)
                q = [float(x) for x in g[10:]]
                cur.append((n, dot(n, b), g[9], tuple(q[0:3]), tuple(q[4:7]), q[3], q[7], q[8], q[9]))


def corners(faces):
    """The brush's corners."""
    out = []
    for i in range(len(faces)):
        for j in range(i + 1, len(faces)):
            for k in range(j + 1, len(faces)):
                a, b, c = faces[i], faces[j], faces[k]
                bc = cross(b[0], c[0])
                det = dot(a[0], bc)
                if abs(det) < 1e-6:
                    continue
                ca, ab = cross(c[0], a[0]), cross(a[0], b[0])
                p = tuple((a[1] * bc[x] + b[1] * ca[x] + c[1] * ab[x]) / det for x in range(3))
                if all(dot(f[0], p) <= f[1] + 0.01 for f in faces):
                    out.append(p)
    return out


def covered(n, d, on, others):
    """Is the face (its plane, its corners) inside a face of another brush that looks back at it?"""
    for faces in others:
        if any(abs(f[1] + d) < 0.01 and dot(f[0], n) < -0.9999 for f in faces) \
                and all(dot(f[0], p) <= f[1] + 0.01 for f in faces for p in on):
            return True
    return False


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    framed = {}
    for a in args[1:]:
        name, size = a.rsplit("=", 1)
        framed[name] = tuple(int(x) for x in size.split("x"))
    framed = framed or FRAMED
    every = list(brushes(args[0]))
    total = wrong = 0
    for line, faces in every:
        if not any(f[2] in framed for f in faces):
            continue
        pts = corners(faces)
        mid = [sum(p[x] for p in pts) / len(pts) for x in range(3)]
        others = [f for at, f in every if at != line and all(dot(g[0], mid) - g[1] < 64 for g in f)]
        for n, d, tex, u, v, uo, vo, su, sv in faces:
            if tex not in framed:
                continue
            on = [p for p in pts if abs(dot(n, p) - d) < 0.02]
            if "--hidden" not in sys.argv and covered(n, d, on, others):
                continue
            w, h = framed[tex]
            us = [(dot(p, u) / su + uo) / w for p in on]
            vs = [(dot(p, v) / sv + vo) / h for p in on]
            u0, v0 = round(min(us)), round(min(vs))
            got = (min(us) - u0, max(us) - u0, min(vs) - v0, max(vs) - v0)
            whole = [abs(lo) < EPS and round(hi) >= 1 and abs(hi - round(hi)) < EPS for lo, hi in (got[:2], got[2:])]
            band = [tex in BANDS and abs(lo) < EPS and abs(hi - BANDS[tex]) < EPS for lo, hi in (got[:2], got[2:])]
            good = all(whole) or whole[0] and band[1] or band[0] and whole[1]
            total += 1
            wrong += not good
            if not good or "--all" in sys.argv:
                print("%-5s %-12s brush at line %d, middle (%g %g %g), facing (%.2f %.2f %.2f), %g x %g: shows %.2f..%.2f "
                      "across, %.2f..%.2f down" % (("ok" if good else "WRONG", tex, line) + tuple(round(m, 1) for m in mid) + n + (
                          round((max(us) - min(us)) * w * su, 2), round((max(vs) - min(vs)) * h * sv, 2)) + got))
    print("map_framed: %d faces, %d wrong" % (total, wrong))
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
