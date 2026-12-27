#!/usr/bin/env python3
"""holsterstrap_test.py <agent> -- the holsters' straps and the arms (make_holster.py's loop frames, vr_view.cpp sheathFrame).

One undrawn run in vrtesthall: weapons 1 to 31 in every holster (vr_embed_test 200+id), the arms hanging and the forearms
level, and the other three body builds with a gun and with the axe. vr_holster_dump writes the posed arms and the holsters'
places; the straps of the frame drawn are laid there from legholster.mdl. Checked:
  - no strap out on the arm's far side, in both chest holsters (with the stiff loops, frame 0: about 1.1 cm hanging);
    what lies on the plate doesn't count: the plate itself reaches out behind a thin arm;
  - the frames: 1 empty, 0 on the hip, 2 a gun on the chest, 3 a melee weapon there;
  - the holsters and their zones stay where they are when empty, whatever is in them.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "blender", "addons", "quakevr_models"))
import numpy as np

import make_holster
import mdl
import qvrtest

ARMS = {"down": "0.22 0.87 -0.19 0 0 0", "level": "0.22 1.28 -0.19 70 0 0"}
BUILDS = {"down": 0, "level": 0, "build1": 1, "build2": 2, "build3": 3}
MELEE, GUN = (2, 3, 17), (4, 10, 29)   # (axe, hammer, crowbar; shotgun, rocket launcher, nail pistol)
ON_PLATE = 2.0  # model units: a strap's points further in than this (y) lie on the plate
OUT = 0.05     # cm: a strap this far out of the arm is one coming through
AROUND = 0.12  # m: how far round an arm's bone its skin is looked for


def read(path):
    """A vr_holster_dump: arm bones, holster places (h: frame, matrix), zones, the arms' triangles."""
    d = {"arm": {}, "slot": {}, "zone": {}}
    verts, tris = [], []
    with open(path) as f:
        for w in map(str.split, f):
            if w[0] == "v":
                verts.append([float(x) for x in w[1:]])
            elif w[0] == "t":
                tris.append([int(x) for x in w[1:]])
            elif w[0] == "m2w":
                d["m2w"] = float(w[1])
            elif w[0] == "arm":
                d["arm"][int(w[1])] = np.array(w[2:], float).reshape(3, 3)
            elif w[0] == "gear" and "legholster" in w[2]:
                d["slot"][int(w[1])] = (int(w[3]), np.array(w[4:], float).reshape(4, 3))
            elif w[0] == "zone":
                d["zone"][int(w[1])] = np.array(w[2:], float)
    d["skin"] = np.array(verts)[np.array(tris)]
    return d


def straps(root):
    """Per frame of legholster.mdl: points spread over its two loops, off the plate (byte coordinates, as the dump's
    matrices take)."""
    m = mdl.Model.read(root + "/quakevr/progs/legholster.mdl")
    poses = [np.array([v[:3] for v in map(list, p)], float) for p in m.pose_bytes()]
    at = np.array([m.place(v) for v in m.pose_bytes()[0]])
    st = np.array([s[1:3] for s in m.st])
    strap = np.zeros(len(at), bool)
    for z, width in make_holster.LOOPS:
        band = (np.abs(at[:, 0]) < 2.3) & (np.abs(np.abs(at[:, 2] - z) - width / 2) < 0.05) & ((at[:, 1] < 2.0) | (np.abs(at[:, 0]) > 1.85))
        rivet = (np.abs(at[:, 0]) < 0.3) & (at[:, 1] < -0.8) & (np.abs(at[:, 2] - z) < 0.35)
        strap |= (rivet | band) & (st[:, 0] >= 64) & (st[:, 1] >= 40)
    tris = np.array([t[1:] for t in m.tris if strap[list(t[1:])].all()])
    out = []
    for pose in poses:
        points = []
        for p, q, r in pose[tris]:
            n = max(1, int(np.ceil(max(np.linalg.norm(q - p), np.linalg.norm(r - p), np.linalg.norm(r - q)) / 8)))
            points += [p + (q - p) * i / n + (r - p) * j / n for i in range(n + 1) for j in range(n + 1 - i)]
        points = np.unique(np.round(points, 2), axis=0)
        out.append(points[points[:, 1] * m.scale[1] + m.origin[1] < ON_PLATE])
    return out


def skin_at(tris, o, d, most):
    """How far from o along d the skin is (the furthest within `most`, 0: none)."""
    a, e1, e2 = tris[:, 0], tris[:, 1] - tris[:, 0], tris[:, 2] - tris[:, 0]
    p = np.cross(d, e2)
    det = (e1 * p).sum(1)
    ok = np.abs(det) > 1e-9
    inv = np.where(ok, 1 / np.where(ok, det, 1), 0)
    u = ((o - a) * p).sum(1) * inv
    q = np.cross(o - a, e1)
    v, x = (q @ d) * inv, (e2 * q).sum(1) * inv
    hit = ok & (u >= -1e-6) & (v >= -1e-6) & (u + v <= 1 + 1e-6) & (x > 0) & (x < most)
    return x[hit].max() if hit.any() else 0.0


def through(d, h, points):
    """The most (cm) a point of the straps is out of the arm beside holster h, on the side away from the chest."""
    arm, mat, most = d["arm"][h % 2], d["slot"][h][1], AROUND * d["m2w"]
    out = -mat[1] / np.linalg.norm(mat[1])
    away = np.cross(out, [0, 0, 1.0])
    away /= np.linalg.norm(away)
    if away @ (arm[0] - d["arm"][1 - h % 2][0]) < 0:
        away = -away
    skin = d["skin"][np.linalg.norm(d["skin"].mean(1) - arm[1], axis=1) < np.linalg.norm(d["skin"].mean(1) - d["arm"][1 - h % 2][1], axis=1)]
    worst = 0.0
    for a, b, first in ((arm[0], arm[1], 0.25), (arm[1], arm[2], 0.0)):
        axis = b - a
        for p in points @ mat[:3] + mat[3]:
            t = (p - a) @ axis / (axis @ axis)
            v = p - a - axis * t
            off = np.linalg.norm(v)
            if first <= t <= 1 and 1e-3 < off < most and v @ away > 0.2 * off:
                s = skin_at(skin, a + axis * t, v / off, most)
                if 0 < s < off:
                    worst = max(worst, (off - s) * 100 / d["m2w"])
    return worst


def script():
    s = "map vrtesthall;god;notarget;wait30;"
    for name, build in BUILDS.items():
        pose = ARMS.get(name, ARMS["down"])
        s += "vr_body_build %d;vr_mock_hand off -%s;vr_mock_hand main %s;wait60;" % (build, pose, pose)
        for wid in range(32) if name in ARMS else (0, 2, 29):
            s += "vr_embed_test %d;wait24;vr_holster_dump %s_%d;" % (200 + wid, name, wid)
    return s + "vr_body_build 0;echo holsterstrap done;toggleconsole;quit"


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "groundshots"
    t = qvrtest.Tally("holsterstrap")
    out = qvrtest.run_sh(agent, ["-NoDraw", "-Timeout", "150", "-Script", script(), "-Filter", "^holsterstrap|holster_dump|nknown command|ENGINE",
                                 "-QuitOn", "^holsterstrap done"])
    if not t.check("holsterstrap done" in out and "no body" not in out and "nknown" not in out, "the run"):
        print(out[-2000:])
        return t.verdict()
    shape, seen = straps(qvrtest.tree(agent)), {}
    t.check(len(shape) == 4 and len(shape[1]) < 0.1 * len(shape[0]),
            "the empty holster's loops lie on the plate (points off it: %s)" % [len(p) for p in shape])
    for name in BUILDS:
        ids = range(32) if name in ARMS else (0, 2, 29)
        dumps = {w: read("%s/quakevr/holster_%s_%d.txt" % (qvrtest.game_dir(agent), name, w)) for w in ids}
        frames = {w: [d["slot"][h][0] for h in range(4)] for w, d in dumps.items()}
        t.check(frames[0] == [1] * 4, "%s: empty: flat (%s)" % (name, frames[0]))
        t.check(all(f[:2] == [0, 0] and f[2] == f[3] and f[2] in (2, 3) for w, f in frames.items() if w), "%s: hips 0, chest drawn in" % name)
        t.check(all(frames[w][2] == 3 for w in MELEE if w in frames) and all(frames[w][2] == 2 for w in GUN if w in frames),
                "%s: a haft's loops for the melee weapons, a gun's for the guns" % name)
        moved = max(np.abs(d["slot"][h][1] - dumps[0]["slot"][h][1]).max() for d in dumps.values() for h in range(4))
        zones = max(np.abs(d["zone"][h] - dumps[0]["zone"][h]).max() for d in dumps.values() for h in dumps[0]["zone"])
        t.check(moved < 0.01 and zones < 0.01, "%s: the holsters and zones stay (%.4f, %.4f)" % (name, moved, zones))
        for h in (2, 3):
            worst = [0.0, 0]
            for w, d in dumps.items():
                key = (frames[w][h], h, d["slot"][h][1].tobytes(), d["skin"].tobytes())
                if key not in seen:
                    seen[key] = through(d, h, shape[frames[w][h]])
                worst = max(worst, [seen[key], w])
            stiff = through(dumps[0], h, shape[0])
            t.check(worst[0] <= OUT, "%s, %s: a strap at most %.2f cm out through the arm (weapon %d; stiff %.2f)"
                    % (name, ("left", "right")[h % 2], worst[0], worst[1], stiff))
    return t.verdict()


if __name__ == "__main__":
    sys.exit(main())
