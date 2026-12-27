#!/usr/bin/env python3
# vrbody_elbow_test.py -- the body's elbow bends like an elbow (elbowbend, 2026-12-27: "Sharpen the elbow"; the knee's:
# vrbody_knee_test.py). Every build's arm (make_vrbody.py's build_mesh, with the bracers and bare) skinned as the engine
# skins it, bent from straight to 140 degrees, the hand unrolled and rolled 90 degrees both ways. Checked:
#   - the bend is done within a few cm of the joint: every vertex further off turns wholly with one side of it;
#   - no thinning: from the joint to the point of the elbow, along the bend's middle, stays most of the straight arm's;
#   - no triangle on the outside of the elbow turns inside out;
#   - the hand's roll: none of it above the joint, and past the bend the forearm's share alone (fore_w);
#   - the builds share their weights (vrbody.blend holds them as shape keys of one mesh).
#
# Usage: python Misc/quakevr/vrbody_elbow_test.py        (no game run; a few seconds)
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import make_vrbody as B  # noqa: E402
from qvrtest import Tally  # noqa: E402
from vrbody_knee_test import front  # noqa: E402

T = Tally("vrbody_elbow_test")
REACH = 0.07        # m from the joint: past it a vertex is the upper arm's or the forearm's alone
# Of the straight elbow's depth outside the joint: the least up to a right angle, and at 140 degrees (the brawny arm's,
# the thickest for the same weights; a plain half-and-half joint: 0.71 and 0.34).
DEPTH_LEAST = ((90, 0.82), (140, 0.42))


def about_z(deg):
    c, s = np.cos(np.radians(deg)), np.sin(np.radians(deg))
    return np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])


def arm(side):
    """The arm: its vertices (from the elbow: x to its outside, y across, z up the upper arm), their shares of each joint
    (the upper arm, then along the forearm with each one's part of the hand's roll), its triangles."""
    along, across, outside = (np.array(a) for a in B.bases["forearm_" + side])
    joints = [("clavicle_", None), ("upperarm_", None), ("forearm_", 0.0)]
    joints += [("foretwist%d_" % (k + 1), at) for k, at in enumerate(B.TWISTS)] + [("wrist_", 1.0), ("hand_", 1.0)]
    column = {B.index[n + side]: k for k, (n, _) in enumerate(joints)}
    u0, v0, u1, v1 = B.BLOCKS["skin"]
    ids = [i for i, (_, ws, (s, t)) in enumerate(B.verts)
           if all(j in column for j, _ in ws) and u0 <= s < u1 and v0 <= t < v1]
    at = {i: k for k, i in enumerate(ids)}
    pos = np.array([B.verts[i][0] for i in ids]) - np.array(B.joints[B.index["forearm_" + side]][2])
    share = np.zeros((len(ids), len(joints)))
    for k, i in enumerate(ids):
        for j, b in B.verts[i][1]:
            share[k, column[j]] += b
    share /= share.sum(axis=1)[:, None]
    tris = np.array([[at[i] for i in t] for t in B.tris if all(i in at for i in t)])
    local = np.stack([pos @ outside, pos @ across, -(pos @ along)], axis=1)
    if np.linalg.det(np.stack([outside, across, -along])) < 0:
        tris = tris[:, ::-1]
    return local, share, [r for _, r in joints], tris


def posed(pos, share, rolls, bend, roll):
    c, s = np.cos(np.radians(bend)), np.sin(np.radians(bend))
    turn = np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
    out = np.zeros_like(pos)
    for k, r in enumerate(rolls):
        q = pos if r is None else pos @ (turn @ about_z(roll * r)).T
        out += q * share[:, k:k + 1]
    return out


def main():
    for bare in (False, True):
        shared = None
        for suffix, muscle, shape in B.BUILDS:
            B.build_mesh(muscle, bare, shape)
            name = "vrbody" + suffix + ("_bare" if bare else "")
            weights = [[(j, round(b, 6)) for j, b in ws] for _, ws, _ in B.verts]
            shared = shared or weights
            T.check(weights == shared, "%s: the same weights as the other builds" % name)
            for side in ("l", "r"):
                pos, share, rolls, tris = arm(side)
                upper = share[:, 0] + share[:, 1]
                mixed = np.abs(pos[(upper > 1e-6) & (upper < 1 - 1e-6), 2])
                T.check(len(mixed) and mixed.max() <= REACH, "%s %s: the elbow's bend within %.1f cm of the joint (%.1f)"
                        % (name, side, REACH * 100, mixed.max() * 100))
                rolled = share[:, 3:].sum(axis=1)
                T.check(rolled[pos[:, 2] > -1e-4].max() < 1e-6, "%s %s: no roll of the hand above the joint" % (name, side))
                length = np.linalg.norm(np.subtract(B.joints[B.index["hand_" + side]][2], B.joints[B.index["forearm_" + side]][2]))
                fore = (upper < 1e-6) & (pos[:, 2] < -0.026) & (pos[:, 2] > -length + 1e-4)
                got = share[fore] @ np.array([r or 0.0 for r in rolls])
                T.check(np.abs(got + pos[fore, 2] / length).max() < 0.02,
                        "%s %s: past the bend the forearm rolls evenly (%.3f off)" %
                        (name, side, np.abs(got + pos[fore, 2] / length).max()))
                straight = front(pos, tris, np.array([1.0, 0.0]))
                depths, flips = {}, 0
                for roll in (0, 90, -90):
                    for bend in range(0, 141, 10):
                        p = posed(pos, share, rolls, bend, roll)
                        h = np.radians(bend / 2)
                        depth = front(p, tris, np.array([np.cos(h), -np.sin(h)])) / straight
                        depths[bend] = min(depth, depths.get(bend, 9.0))
                        n = np.cross(p[tris[:, 2]] - p[tris[:, 0]], p[tris[:, 1]] - p[tris[:, 0]])
                        m = p[tris].mean(axis=1)
                        outside = (pos[tris][:, :, 0].min(axis=1) > 0.02) & (np.abs(pos[tris][:, :, 2]).max(axis=1) < 0.09)
                        flips += int((np.einsum("ij,ij->i", n, m)[outside] < 0).sum())
                for upto, wanted in DEPTH_LEAST:
                    worst = min((b for b in depths if b <= upto), key=depths.get)
                    T.check(depths[worst] >= wanted, "%s %s: bent up to %d degrees the elbow keeps %.2f of its depth (%.2f, at %d)"
                            % (name, side, upto, wanted, depths[worst], worst))
                T.check(flips == 0, "%s %s: nothing inside out outside the elbow (%d)" % (name, side, flips))
    return T.verdict()


if __name__ == "__main__":
    sys.exit(main())
