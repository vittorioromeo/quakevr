#!/usr/bin/env python3
# vrbody_neck_test.py -- the body's neck stays closed onto the torso however the neck bends (neckgap, his note
# 2026-12-03: "Player neck geometry seems to have some gaps in some positions": climbing a pole, seen from behind and
# below, the wall showed between the neck and the collar).
#
# The body's meshes (make_vrbody.py's build_mesh, every build, with and without the bracers) skinned as the engine skins
# them (linear blend: each vertex the weighted sum of its joints' moves), the chest held and the neck (the head riding
# on it) turned about its joint by a sweep of pitches, yaws and rolls well past what a pose asks of it. Checked:
#   - the neck's open bottom edge (the boundary of the neck's lofts: its skirt's lower ring) stays inside the torso
#     (a closed loft, skinned): an edge out of it is a slit the wall behind shows through from behind and below (the
#     torso's top and the inside of the neck face away from such a view);
#   - no triangle of the neck seen outside the torso turns inside out (faces the other way round the neck than in the
#     bind pose: culled, a hole).
# Before the fix the neck's bottom ring was weighted wholly to the neck and ended on the torso's top: a 40-degree bend
# lifted its back edge about 1.5 cm off the collar.
#
# Usage: python Misc/quakevr/vrbody_neck_test.py        (no game run; a few seconds)
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import make_vrbody as B  # noqa: E402
from qvrtest import Tally  # noqa: E402

T = Tally("vrbody_neck_test")
GAP_MAX = 0.0005  # m: the most the neck's open edge may stand out of the torso
PITCHES = range(-75, 76, 15)
YAWS = range(-75, 76, 25)
ROLLS = range(-45, 46, 15)
RAY = np.array([0.1234, 0.2345, 0.9643])  # the inside test's ray (off every axis: no grazing a seam)

# Each loft's vertex and triangle ranges, as build_mesh makes them (block, (v0, v1), (t0, t1)).
LOFTS = []
_loft = B.loft


def _recording_loft(rings, block, *args, **kwargs):
    v0, t0 = len(B.verts), len(B.tris)
    _loft(rings, block, *args, **kwargs)
    LOFTS.append((block, (v0, len(B.verts)), (t0, len(B.tris))))


B.loft = _recording_loft


def rot(axis, deg):
    x, y, z = axis
    c, s = np.cos(np.radians(deg)), np.sin(np.radians(deg))
    t = 1 - c
    return np.array([[t * x * x + c, t * x * y - s * z, t * x * z + s * y],
                     [t * x * y + s * z, t * y * y + c, t * y * z - s * x],
                     [t * x * z - s * y, t * y * z + s * x, t * z * z + c]])


def inside(points, tris):
    """Which points are inside the closed triangle soup `tris` (n, 3, 3): odd crossings of RAY."""
    a, b, c = tris[:, 0], tris[:, 1], tris[:, 2]
    e1, e2 = b - a, c - a
    pv = np.cross(RAY, e2)
    det = np.einsum("ij,ij->i", e1, pv)
    ok = np.abs(det) > 1e-12
    inv = np.where(ok, 1.0 / np.where(ok, det, 1.0), 0.0)
    tv = points[:, None, :] - a[None]
    u = np.einsum("pij,ij->pi", tv, pv) * inv
    qv = np.cross(tv, e1[None])
    v = np.einsum("j,pij->pi", RAY, qv) * inv
    t = np.einsum("ij,pij->pi", e2, qv) * inv
    hit = ok & (u >= 0) & (v >= 0) & (u + v <= 1) & (t > 0)
    return hit.sum(axis=1) % 2 == 1


def surface_samples(tris, n=12):
    """Points over each triangle (a barycentric grid): the distance to the surface, roughly (to a few mm)."""
    g = [(i / n, j / n) for i in range(n + 1) for j in range(n + 1 - i)]
    u = np.array([p[0] for p in g])
    v = np.array([p[1] for p in g])
    pts = tris[:, 0, None] * (1 - u - v)[None, :, None] + tris[:, 1, None] * u[None, :, None] + tris[:, 2, None] * v[None, :, None]
    return pts.reshape(-1, 3)


def check_mesh(name):
    lofts = LOFTS[:]
    verts = np.array([p for p, _, _ in B.verts])
    tris = np.array(B.tris)
    ji = B.index
    share = np.array([sum(b for j, b in ws if j in (ji["neck"], ji["head"])) / sum(b for _, b in ws)
                      for _, ws, _ in B.verts])  # each vertex's share of the neck's move
    head_only = np.array([sum(b for j, b in ws if j == ji["head"]) / sum(b for _, b in ws) > 0.999
                          for _, ws, _ in B.verts])
    neck_c = np.array(B.joints[ji["neck"]][2])
    torso = tris[lofts[0][2][0]:lofts[0][2][1]]  # build_mesh's first loft: the torso (capped at both ends)
    necks = [l for l in lofts if l[0] == "head"]  # the neck and head, and the neck's skirt
    neck_tris = np.concatenate([tris[t0:t1] for _, _, (t0, t1) in necks])
    # Weld by position (each ring repeats its first vertex at u = 1; the skirt's top is the neck's bottom ring).
    key, weld = {}, []
    for i, p in enumerate(verts):
        weld.append(key.setdefault(tuple(np.round(p, 5)), i))
    weld = np.array(weld)

    def boundary(ts):
        uses = {}
        for t in weld[ts]:
            for e in ((t[0], t[1]), (t[1], t[2]), (t[2], t[0])):
                k = (min(e), max(e))
                uses[k] = uses.get(k, 0) + 1
        return [e for e, n in uses.items() if n == 1]

    closed = not boundary(torso)
    edges = [e for e in boundary(neck_tris) if not head_only[e[0]] and not head_only[e[1]]]
    T.check(closed and len(edges) >= 8, "%s: the torso closed and the neck's open edge found (%d edges)"
            % (name, len(edges)))
    if not closed or len(edges) < 8:
        return
    probe_a = np.array([e[0] for e in edges] + [e[0] for e in edges])
    probe_b = np.array([e[0] for e in edges] + [e[1] for e in edges])  # the edge's vertices and its midpoints
    body = neck_tris[~head_only[neck_tris].all(axis=1)]

    def skin(m):
        moved = (verts - neck_c) @ m.T + neck_c
        return verts * (1 - share)[:, None] + moved * share[:, None]

    def facing(p, m, ts):
        a, b, c = p[ts[:, 0]], p[ts[:, 1]], p[ts[:, 2]]
        n = np.cross(b - a, c - a)
        axis = m @ np.array([0.0, 0.0, 1.0])
        d = (a + b + c) / 3 - neck_c
        radial = d - np.outer(d @ axis, axis)
        return np.einsum("ij,ij->i", n, radial), (a + b + c) / 3

    bind_facing, _ = facing(verts, np.eye(3), body)
    worst, worst_at, flips, flip_at = 0.0, None, 0, None
    for pitch in PITCHES:
        for yaw in YAWS:
            for roll in ROLLS:
                m = rot((0, 0, 1), yaw) @ rot((0, 1, 0), pitch) @ rot((1, 0, 0), roll)
                p = skin(m)
                tor = p[torso]
                probes = (p[probe_a] + p[probe_b]) / 2
                out = ~inside(probes, tor)
                if out.any():
                    s = surface_samples(tor)
                    d = np.sqrt(((probes[out][:, None, :] - s[None]) ** 2).sum(axis=2)).min(axis=1).max()
                    if d > worst:
                        worst, worst_at = d, (pitch, yaw, roll)
                f, centres = facing(p, m, body)
                bad = (f * bind_facing < 0) & (np.abs(bind_facing) > 1e-12)
                if bad.any():
                    seen = bad & ~inside(centres, tor)
                    if seen.any():
                        flips += int(seen.sum())
                        flip_at = flip_at or (pitch, yaw, roll)
    T.check(worst <= GAP_MAX, "%s: the neck's open edge inside the torso (at most %.2f cm out of it: worst %.2f cm, "
            "neck pitch/yaw/roll %s)" % (name, GAP_MAX * 100, worst * 100, worst_at))
    T.check(flips == 0, "%s: no triangle of the neck outside the torso turned inside out (%d over the sweep%s)"
            % (name, flips, ", first at %s" % (flip_at,) if flip_at else ""))


def main():
    for suffix, muscle, shape in B.BUILDS:
        for bare in (False, True):
            LOFTS.clear()
            B.build_mesh(muscle, bare, shape)
            check_mesh("vrbody" + suffix + ("_bare" if bare else ""))
    return T.verdict()


if __name__ == "__main__":
    sys.exit(main())
