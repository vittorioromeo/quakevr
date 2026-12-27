#!/usr/bin/env python3
# vrbody_knee_test.py -- the body's knee bends like a knee (legknee, his VR note 2026-12-27: "it looks more like the leg
# is making a smooth curve"). Every build's leg (make_vrbody.py's build_mesh) skinned as the engine skins it, bent from
# straight to 140 degrees. Checked:
#   - the bend is done within a few cm of the joint: every vertex further off turns wholly with the thigh or the calf;
#   - no thinning: from the joint to the front of the knee, along the bend's middle, stays most of the straight leg's
#     depth (a plain half-and-half joint: 0.71 of it at 90 degrees, 0.34 at 140);
#   - no triangle in front of the knee turns inside out;
#   - the builds share their weights (vrbody.blend holds them as shape keys of one mesh).
#
# Usage: python Misc/quakevr/vrbody_knee_test.py        (no game run; about a second)
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import make_vrbody as B  # noqa: E402
from qvrtest import Tally  # noqa: E402

T = Tally("vrbody_knee_test")
REACH = 0.09        # m from the joint: past it a vertex is the thigh's or the calf's alone (the boot's top)
# Of the straight knee's depth in front of the joint: the least up to a right angle, and at 140 degrees.
DEPTH_LEAST = ((90, 0.90), (140, 0.50))


def leg(side):
    """The trousers' leg: its vertices, their shares of the calf, its triangles."""
    want = {B.index["thigh_" + side], B.index["calf_" + side], B.index["foot_" + side]}
    u0, v0, u1, v1 = B.BLOCKS["cloth"]
    ids = [i for i, (_, ws, (s, t)) in enumerate(B.verts)
           if {j for j, _ in ws} <= want and u0 <= s < u1 and v0 <= t < v1]
    at = {i: k for k, i in enumerate(ids)}
    pos = np.array([B.verts[i][0] for i in ids])
    calf = np.array([1 - sum(b for j, b in B.verts[i][1] if j == B.index["thigh_" + side]) /
                     sum(b for _, b in B.verts[i][1]) for i in ids])
    return pos, calf, np.array([[at[i] for i in t] for t in B.tris if all(i in at for i in t)])


def front(p, tris, along):
    """How far the leg's outline (in the plane of the bend, the joint at 0) reaches from the joint along `along`."""
    best = 0.0
    side = np.array([-along[1], along[0]])
    q = p[:, [0, 2]]
    for t in tris:
        for a, b in ((0, 1), (1, 2), (2, 0)):
            pa, pb = q[t[a]], q[t[b]]
            sa, sb = pa @ side, pb @ side
            if sa * sb <= 0 and sa != sb:
                best = max(best, (pa + (pb - pa) * (sa / (sa - sb))) @ along)
    return best


def main():
    shared = None
    for suffix, muscle, shape in B.BUILDS:
        B.build_mesh(muscle, False, shape)
        name = "vrbody" + suffix
        weights = [[(j, round(b, 6)) for j, b in ws] for _, ws, _ in B.verts]
        shared = shared or weights
        T.check(weights == shared, "%s: the same weights as the other builds" % name)
        for side in ("l", "r"):
            pos, calf, tris = leg(side)
            knee = np.array(B.joints[B.index["calf_" + side]][2])
            off = np.abs(pos[:, 2] - knee[2])
            mixed = off[(calf > 1e-6) & (calf < 1 - 1e-6)]
            T.check(len(mixed) and mixed.max() <= REACH, "%s %s: the knee's bend within %.1f cm of the joint (%.1f)"
                    % (name, side, REACH * 100, mixed.max() * 100))
            straight = front(pos - knee, tris, np.array([1.0, 0.0]))
            depths, flips = {}, 0
            for bend in range(0, 141, 10):
                c, s = np.cos(np.radians(bend)), np.sin(np.radians(bend))
                turn = np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
                q = pos - knee
                p = q * (1 - calf)[:, None] + (q @ turn.T) * calf[:, None]
                h = np.radians(bend / 2)
                depths[bend] = front(p, tris, np.array([np.cos(h), -np.sin(h)])) / straight
                n = np.cross(p[tris[:, 2]] - p[tris[:, 0]], p[tris[:, 1]] - p[tris[:, 0]])
                m = p[tris].mean(axis=1)
                ahead = (q[tris][:, :, 0].min(axis=1) > 0.02) & (np.abs(q[tris][:, :, 2]).max(axis=1) < 0.15)
                flips += int((np.einsum("ij,ij->i", n, m)[ahead & (np.linalg.norm(m, axis=1) < 0.12)] < 0).sum())
            for upto, wanted in DEPTH_LEAST:
                worst = min((b for b in depths if b <= upto), key=depths.get)
                T.check(depths[worst] >= wanted, "%s %s: bent up to %d degrees the knee keeps %.2f of its depth (%.2f, at %d)"
                        % (name, side, upto, wanted, depths[worst], worst))
            T.check(flips == 0, "%s %s: nothing inside out in front of the knee (%d)" % (name, side, flips))
    return T.verdict()


if __name__ == "__main__":
    sys.exit(main())
