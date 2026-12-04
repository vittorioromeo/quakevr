# make_vrcontroller.py -- writes quakevr/progs/vrcontroller.mdl: a VR controller (a Touch-like one: a handle, a head
# with its tracking ring, a thumbstick and a trigger) for the calibration's demonstration figure to hold (vr_caldemo.cpp;
# the author, 2026-12-04: "it would be cool if this player model was holding controllers in their hands").
#
#   python Misc/quakevr/make_vrcontroller.py
#
# Its frame is the controller's grip pose as the engine has it (hands::State::gripPos and gripRot): x along the handle
# to the head, y left, z up; the shapes are Weapon Offsets' Show Controller's (vr_view.cpp drawControllerPreview), a
# right-hand controller (the left hand's is drawn mirrored). One model unit is a centimetre: the game scales it to the
# world (units::metresToUnits / 100). Skin 0 the controller; skin 1 the same with its trigger lit red (fullbright: the
# figure holds the trigger).
import math
import os

import mdlgen

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "quakevr", "progs", "vrcontroller.mdl")

REGIONS = {"shell": (0, 0, 32, 32), "ring": (32, 0, 48, 32), "trigger": (48, 0, 56, 32), "stick": (56, 0, 64, 32)}
RAMPS = {"shell": [2, 3, 4], "ring": [5, 6, 7, 8], "trigger": [3, 4, 5], "stick": [1, 2]}
LIT = dict(RAMPS, trigger=[250, 251])


def outward(mesh, pts, out, region):
    """A quad of `pts` (in either order) facing `out`."""
    n = mdlgen.cross(mdlgen.sub(pts[1], pts[0]), mdlgen.sub(pts[3], pts[0]))
    if mdlgen.dot(n, out) < 0.0:
        pts = list(reversed(pts))
    mesh.quad(*pts, region)


def triangle(mesh, pts, out, region):
    """A triangle of `pts` (in either order) facing `out` (its texture the region's middle)."""
    n = mdlgen.norm(mdlgen.cross(mdlgen.sub(pts[1], pts[0]), mdlgen.sub(pts[2], pts[0])))
    if mdlgen.dot(n, out) < 0.0:
        pts, n = list(reversed(pts)), mdlgen.mul(n, -1.0)
    s0, t0, s1, t1 = mesh.regions[region]
    base = len(mesh.verts)
    for p in pts:
        mesh.verts.append((p, n, ((s0 + s1) // 2, (t0 + t1) // 2)))
    mesh.tris.append((base, base + 2, base + 1))


def cylinder(mesh, centre, axis, ra, a, rl, l, depth, region, cap_region, sides=16):
    """An elliptic cylinder: its top face at `centre` (normal `axis`), radii `ra` along `a` and `rl` along `l`, `depth`
    down along -axis. The caps as quads from the middle (a fan of thin quads)."""
    bottom = mdlgen.sub(centre, mdlgen.mul(axis, depth))
    ring = []
    for i in range(sides):
        t = 2.0 * math.pi * i / sides
        ring.append(mdlgen.add(mdlgen.mul(a, ra * math.cos(t)), mdlgen.mul(l, rl * math.sin(t))))
    for i in range(sides):
        p, q = ring[i], ring[(i + 1) % sides]
        mid = mdlgen.add(p, q)
        outward(mesh, [mdlgen.add(centre, p), mdlgen.add(centre, q), mdlgen.add(bottom, q), mdlgen.add(bottom, p)],
                mid, region)
        for c, n in ((centre, axis), (bottom, mdlgen.mul(axis, -1.0))):
            triangle(mesh, [c, mdlgen.add(c, p), mdlgen.add(c, q)], n, cap_region)


def build():
    mesh = mdlgen.Mesh(64, 32, REGIONS)
    # The handle: a box along x (x -4.8 .. 3.2, y -1.6 .. 1.6, z -1.9 .. 1.7), as Show Controller's.
    lo, hi = (-4.8, -1.6, -1.9), (3.2, 1.6, 1.7)
    c = [(x, y, z) for z in (lo[2], hi[2]) for y in (lo[1], hi[1]) for x in (lo[0], hi[0])]
    mid = tuple((lo[k] + hi[k]) * 0.5 for k in range(3))
    for face in ((0, 1, 3, 2), (4, 5, 7, 6), (0, 1, 5, 4), (2, 3, 7, 6), (0, 2, 6, 4), (1, 3, 7, 5)):
        pts = [c[i] for i in face]
        centre = tuple(sum(p[k] for p in pts) / 4.0 for k in range(3))
        outward(mesh, pts, mdlgen.sub(centre, mid), "shell")
    # The head: its face level when the controller points ahead; the ring's ellipse, 1.4 deep.
    n = mdlgen.norm((0.87, 0.0, 0.5))
    a = mdlgen.norm((0.5, 0.0, -0.87))
    left = (0.0, 1.0, 0.0)
    face = mdlgen.add(mdlgen.add((3.2, 0.0, 0.0), mdlgen.mul(n, 1.0)), mdlgen.mul(a, 1.2))
    cylinder(mesh, face, n, 3.3, a, 2.6, left, 1.4, "ring", "shell")
    # The thumbstick on the thumb's side (a right hand's left), a little knob over the face.
    stick = mdlgen.add(mdlgen.add(face, mdlgen.mul(a, -0.6)), mdlgen.mul(left, 0.9))
    cylinder(mesh, mdlgen.add(stick, mdlgen.mul(n, 0.6)), n, 0.7, a, 0.7, left, 0.6, "stick", "stick", sides=8)
    # The trigger: a curved paddle in front under the head (three slabs along Show Controller's line).
    line = [(3.0, -2.0), (2.2, -3.2), (1.0, -3.0)]
    for (x0, z0), (x1, z1) in zip(line, line[1:]):
        d = mdlgen.norm((x1 - x0, 0.0, z1 - z0))
        o = (-d[2] * 0.35, 0.0, d[0] * 0.35)  # its thickness, across the line in x-z
        for y0, y1 in ((-0.7, 0.7),):
            p = [(x0 - o[0], y0, z0 - o[2]), (x1 - o[0], y0, z1 - o[2]), (x1 + o[0], y0, z1 + o[2]), (x0 + o[0], y0, z0 + o[2])]
            q = [(x, y1, z) for x, _, z in p]
            ctr = ((x0 + x1) * 0.5, 0.0, (z0 + z1) * 0.5)
            for i in range(4):
                j = (i + 1) % 4
                quad = [p[i], p[j], q[j], q[i]]
                cen = tuple(sum(v[k] for v in quad) / 4.0 for k in range(3))
                outward(mesh, quad, mdlgen.sub(cen, ctr), "trigger")
            outward(mesh, p, (0.0, -1.0, 0.0), "trigger")
            outward(mesh, q, (0.0, 1.0, 0.0), "trigger")
    return mesh


def main():
    mesh = build()
    skins = [mdlgen.dithered_skin(64, 32, REGIONS, RAMPS, 4242), mdlgen.dithered_skin(64, 32, REGIONS, LIT, 4243)]
    mdlgen.write_mdl(OUT, mesh, skins, "controller")
    print(f"wrote {os.path.normpath(OUT)}: {len(mesh.verts)} vertices, {len(mesh.tris)} triangles")


if __name__ == "__main__":
    main()
