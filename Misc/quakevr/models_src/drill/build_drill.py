# build_drill.py -- makes drill.blend from nothing: Quake VR's two-handed drill (a huge Quake-styled step drill, held
# like a chainsaw: a rear D-handle with a red throttle, a leather-wrapped handlebar arching over the top), after
# Vittorio's mockup (qvr-kit/scratch/his_drill_mockup_1211.webp, 2026-12-11): its shapes, their UVs, and a skin painted
# procedurally in Quake's palette (rusty brown-grey housing, bright worn steel step edges, brown leather, yellow/black
# hazard stripes, an amber light, a brass fuel cap), then exports the MDL (export_mdl.py). README.md says how to edit it
# by hand instead.
#
#   blender -b --factory-startup -P Misc/quakevr/models_src/drill/build_drill.py -- --from-scratch
#
# It OVERWRITES drill.blend and the skin: once they have been edited by hand, edit those and run export_mdl.py.
#
# Units are Quake model units, +X forward (along the bit, towards its tip), +Y left, +Z up; the origin the middle of the
# rear D-handle's grip bar (the main hand's grip, the red throttle in front of its fingers). From the grip's back to the
# pilot tip 71.2 units (the chainsaw's rear handle to bar tip: 68).
#
# Objects: Body (everything still), Bit (what turns: the chuck sleeve, five steps and the pilot tip, two flutes: a turn of
# 180 degrees looks the same), Ripcord (the pull-start's T-handle and its stub of cord, on the left side near the rear
# handle: export_mdl.py collapses it onto the cord's hole in the "pulled" frame and shows it alone in the "handle" one).

import math
import os
import random
import sys

import bmesh
import bpy
from mathutils import Vector, noise
from mathutils.bvhtree import BVHTree

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import export_mdl  # noqa: E402

SKIN_W, SKIN_H = 512, 512

# Parts (a face's material index while building, then its dr_part attribute): what the skin paints there.
(HOUSING, IRON, COLLAR, COVER, STEEL, EDGE, GROOVE, LEATHER, TUBE, HAZARD, LIGHT, BRASS, RED, WOOD, ROPE,
 DARK) = range(16)
PART_NAMES = ["housing", "iron", "collar", "cover", "bit steel", "bit edges", "bit grooves", "leather", "tube",
              "hazard", "light", "brass", "red", "wood", "rope", "dark"]
CHAMFER = 16  # added to a part: a chamfer of it

BIT_Z = export_mdl.BIT_Z
# The housing: a long box, its edges chamfered (more on top), from behind the D-handle's front to the collar.
W = 6.0
HX0, HX1, HZ0, HZ1 = 8.0, 35.5, -11.5, 5.5
TOP_X0, TOP_X1, TOP_W, TOP_H = 9.0, 24.0, 4.4, 1.3  # the raised block on top (the fuel cap and the exhaust on it)
TOP_Z = HZ1 + TOP_H
CH_TOP, CH_BOT = 2.0, 1.2


def housing_poly(out=0.0):
    w, z0, z1 = W + out, HZ0 - out, HZ1 + out
    return [(-w, z0 + CH_BOT), (-w + CH_BOT, z0), (w - CH_BOT, z0), (w, z0 + CH_BOT), (w, z1 - CH_TOP),
            (w - CH_TOP, z1), (-w + CH_TOP, z1), (-w, z1 - CH_TOP)]


# The collar (still, riveted octagon) and the bit (turns): a chuck sleeve, five steps (x from, x to, radius), the pilot.
COLLAR_X0, COLLAR_X1, COLLAR_AP, LIP_R = 35.5, 40.0, 7.4, 6.5
SLEEVE_X0, SLEEVE_X1, SLEEVE_R = 40.2, 44.2, 6.0
TIERS = [(44.8, 48.8, 5.2), (48.8, 52.6, 4.45), (52.6, 56.2, 3.7), (56.2, 59.6, 2.95), (59.6, 62.8, 2.2)]
PILOT_X0, PILOT_R, PILOT_X1, TIP_X = 62.8, 1.45, 65.2, 69.4
GROOVE_D, STEP_RISE, EDGE_LEN = 0.42, 0.4, 0.9
BIT_SIDES, FLUTE_K = 14, 0.66  # two flutes: the vertices at angle 90 and 270 degrees pulled in to FLUTE_K
# The rear D-handle: a round bar from the housing's back over the top, down the grip (its middle the origin), forward
# under it back into the housing.
DHANDLE = [(9.0, 4.6), (1.4, 6.2), (0.45, 4.4), (-0.45, -4.4), (0.6, -6.2), (9.0, -6.0)]
DHANDLE_R = 1.4
# The front handlebar: a tube from a foot on the left side, up and over the top (diagonally, as a chainsaw's wrap
# handle), down to a foot on the right side; its top (the other hand's grip) leather-wrapped.
BAR = [(24.6, W, -3.6), (24.6, W + 1.4, -3.0), (24.6, 7.8, 3.5), (25.6, 7.2, 11.6), (26.8, 5.4, 14.2),
       (31.2, -5.4, 14.2), (32.4, -7.2, 11.6), (33.4, -7.8, 3.5), (33.4, -W - 1.4, -1.0), (33.4, -W, -1.6)]
BAR_LEATHER = (3, 4, 5)  # the bar's segments wrapped in leather
BAR_R = 1.15
# The ripcord (left side, +y): the cord's hole on a brass boss, the T-handle hanging below it, beside the housing.
HOLE = Vector((12.8, W + 0.45, -3.6))
HANDLE_MID = Vector((11.8, W + 1.7, -9.0))
HANDLE_HALF, HANDLE_R = 3.2, 0.85
# The exhaust (top rear, right of the middle): up, bent back, its outlet facing backwards.
EXHAUST = [(12.5, -2.6, TOP_Z - 0.3), (12.5, -2.6, 11.6), (11.9, -2.6, 13.4), (10.6, -2.6, 14.2), (9.0, -2.6, 14.2)]
EXHAUST_OUT = Vector((8.3, -2.6, 14.2))
CAP = Vector((20.5, 0.0, TOP_Z))
COVER_C, COVER_AP = (19.6, -6.7), 3.2
VENT_X0, VENT_X1, VENT_Z0, VENT_Z1 = 17.0, 23.4, -2.4, 3.2
STRIPE_X0, STRIPE_X1, STRIPE_Z0, STRIPE_Z1 = 10.4, 15.8, -1.4, 3.2
# The deflectors: a plate on each side of the housing's front, in front of the handlebar, leaning forward (x, z).
FIN = [(0.0, 3.2), (10.4, 0.6), (11.8, 10.0), (10.2, 11.2), (5.0, 8.0)]  # (along the plate from FIN_X, z)
FIN_X, FIN_FLARE = 28.6, math.radians(7)  # its back on the housing's side, its front flared out this much
FIN_T = 0.35

XZ = (Vector((1, 0, 0)), Vector((0, 0, 1)))   # side profiles (x, z), extruded across y (a = -y)
YZ = (Vector((0, 1, 0)), Vector((0, 0, 1)))   # sections across x (a = x)
XY = (Vector((1, 0, 0)), Vector((0, 1, 0)))   # plans (x, y), extruded up (a = z)


def ccw(poly):
    n = len(poly)
    area = sum(poly[i][0] * poly[(i + 1) % n][1] - poly[(i + 1) % n][0] * poly[i][1] for i in range(n))
    return poly if area > 0 else poly[::-1]


def prism(bm, poly, a0, a1, frame, part, origin=Vector()):
    """poly (2D, in the frame's U V) from a0 to a1 along U x V, closed. Returns [cap0, cap1, sides...]."""
    U, V = frame
    A = U.cross(V)
    poly = ccw(poly)
    v0 = [bm.verts.new(origin + U * u + V * v + A * a0) for u, v in poly]
    v1 = [bm.verts.new(origin + U * u + V * v + A * a1) for u, v in poly]
    faces = [bm.faces.new(list(reversed(v0))), bm.faces.new(v1)]
    n = len(poly)
    for i in range(n):
        j = (i + 1) % n
        faces.append(bm.faces.new((v0[i], v0[j], v1[j], v1[i])))
    for f in faces:
        f.material_index = part
    return faces


def section(bm, poly, x0, x1, part):
    return prism(bm, poly, x0, x1, YZ, part)


def bevel_caps(bm, faces, offset):
    """Chamfers the outline of a prism's two end faces (faces[0], faces[1])."""
    edges = list({e for f in faces[:2] for e in f.edges})
    verts = list({v for e in edges for v in e.verts})
    part = faces[0].material_index % CHAMFER
    ret = bmesh.ops.bevel(bm, geom=edges + verts, offset=offset, offset_type="OFFSET", segments=1, profile=0.5,
                          affect="EDGES", clamp_overlap=True)
    for f in ret["faces"]:
        f.material_index = part + CHAMFER
    return ret["faces"]


def box(bm, lo, hi, part, bevel=0.0):
    faces = section(bm, [(lo[1], lo[2]), (hi[1], lo[2]), (hi[1], hi[2]), (lo[1], hi[2])], lo[0], hi[0], part)
    if bevel > 0.0:
        bevel_caps(bm, faces, bevel)
    return faces


def lathe(bm, rings, sides, centre, parts, rot=0.0, caps=None, pinch=None, tip=None):
    """Rings [(x, r)] around the x axis through centre, band k painted parts[k]; capped at both ends (caps None: no
    cap there), or ending in a point at x = tip. pinch(ring index, vertex index) -> radius factor (the flutes)."""
    vs = []
    for k, (x, r) in enumerate(rings):
        ring = []
        for i in range(sides):
            a = rot + i * 2 * math.pi / sides
            rr = r * (pinch(k, i) if pinch else 1.0)
            ring.append(bm.verts.new(centre + Vector((x, rr * math.cos(a), rr * math.sin(a)))))
        vs.append(ring)
    for k in range(len(rings) - 1):
        for i in range(sides):
            j = (i + 1) % sides
            bm.faces.new((vs[k][i], vs[k][j], vs[k + 1][j], vs[k + 1][i])).material_index = parts[k]
    caps = caps or (parts[0], parts[-1])
    if caps[0] is not None:
        bm.faces.new(list(reversed(vs[0]))).material_index = caps[0]
    if tip is not None:
        apex = bm.verts.new(centre + Vector((tip, 0.0, 0.0)))
        for i in range(sides):
            bm.faces.new((vs[-1][i], vs[-1][(i + 1) % sides], apex)).material_index = caps[1]
    elif caps[1] is not None:
        bm.faces.new(vs[-1]).material_index = caps[1]


def tube(bm, pts, r, sides, parts, rot=0.0, cap_parts=None):
    """A tube of `sides` sides along the polyline pts (mitred at its corners), segment k painted parts[k] (or one part
    for all), capped at both ends (cap_parts: their parts)."""
    pts = [Vector(p) for p in pts]
    n = len(pts)
    parts = parts if isinstance(parts, (list, tuple)) else [parts] * (n - 1)
    d = [(pts[i + 1] - pts[i]).normalized() for i in range(n - 1)]
    up = Vector((0, 0, 1)) if abs(d[0].z) < 0.9 else Vector((0, 1, 0))
    u = (up - d[0] * up.dot(d[0])).normalized()
    rings = []
    for i in range(n):
        if i == 0:
            t, bend, k = d[0], None, 1.0
        elif i == n - 1:
            t, bend, k = d[-1], None, 1.0
        else:
            t = (d[i - 1] + d[i]).normalized()
            bend = d[i] - d[i - 1]
            bend = bend.normalized() if bend.length > 1e-6 else None
            k = 1.0 / max(0.3, d[i].dot(t))
        u = (u - t * u.dot(t)).normalized()
        v = t.cross(u)
        ring = []
        for j in range(sides):
            a = rot + j * 2 * math.pi / sides
            o = (u * math.cos(a) + v * math.sin(a)) * r
            if bend is not None:
                o = o + bend * (o.dot(bend) * (k - 1.0))
            ring.append(bm.verts.new(pts[i] + o))
        rings.append(ring)
    for i in range(n - 1):
        for j in range(sides):
            jj = (j + 1) % sides
            bm.faces.new((rings[i][j], rings[i][jj], rings[i + 1][jj], rings[i + 1][j])).material_index = parts[i]
    cp = cap_parts or (parts[0], parts[-1])
    bm.faces.new(list(reversed(rings[0]))).material_index = cp[0]
    bm.faces.new(rings[-1]).material_index = cp[1]


def polygon(r, n, cx=0.0, cz=0.0, rot=None):
    rot = math.pi / n if rot is None else rot
    return [(cx + r * math.cos(rot + i * 2 * math.pi / n), cz + r * math.sin(rot + i * 2 * math.pi / n))
            for i in range(n)]


def octagon(apothem, cy=0.0, cz=0.0):
    return polygon(apothem / math.cos(math.pi / 8), 8, cy, cz, math.pi / 8)


def finish(bm, name):
    bmesh.ops.remove_doubles(bm, verts=bm.verts[:], dist=1e-5)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces[:])
    bmesh.ops.dissolve_limit(bm, angle_limit=math.radians(0.5), use_dissolve_boundaries=False, verts=bm.verts[:],
                             edges=bm.edges[:], delimit={"MATERIAL"})
    bmesh.ops.dissolve_degenerate(bm, dist=1e-4, edges=bm.edges[:])
    layer = bm.faces.layers.int.new("dr_part")
    for f in bm.faces:
        f[layer] = f.material_index
        f.material_index = 0
    me = bpy.data.meshes.new(name)
    bm.to_mesh(me)
    bm.free()
    for p in me.polygons:
        p.use_smooth = False
    ob = bpy.data.objects.new(name, me)
    bpy.context.scene.collection.objects.link(ob)
    return ob


def build_body():
    bm = bmesh.new()
    # The housing, a raised band round it (a panel line), the skid under it.
    hf = section(bm, housing_poly(), HX0, HX1, HOUSING)
    bevel_caps(bm, hf, 0.5)
    box(bm, (17.0, -4.5, HZ0 - 1.0), (32.0, 4.5, HZ0 + 0.2), IRON)
    box(bm, (15.8, -5.4, HZ0 - 2.0), (33.4, 5.4, HZ0 - 1.0), IRON, 0.3)
    # The collar: a riveted octagon on the housing's front, a lip round the turning sleeve.
    bevel_caps(bm, section(bm, octagon(COLLAR_AP, 0.0, BIT_Z), COLLAR_X0, COLLAR_X1, COLLAR), 0.45)
    lathe(bm, [(COLLAR_X1 - 0.1, LIP_R), (COLLAR_X1 + 0.5, LIP_R)], 10, Vector((0, 0, BIT_Z)), [IRON],
          caps=(IRON, IRON))
    for s in (1.0, -1.0):
        # The louvred vents: a dark recess, five slanted slats, an iron frame.
        y = s * W
        box(bm, (VENT_X0, min(y - s * 0.25, y + s * 0.02), VENT_Z0), (VENT_X1, max(y - s * 0.25, y + s * 0.02), VENT_Z1),
            DARK)
        for k in range(4):
            z0 = VENT_Z0 + 0.2 + (VENT_Z1 - VENT_Z0) / 4 * k
            section(bm, [(y - s * 0.1, z0), (y + s * 0.6, z0 + 0.15), (y - s * 0.1, z0 + 1.0)], VENT_X0 + 0.15,
                    VENT_X1 - 0.15, HOUSING)
        # The deflector (fin) on this side.
        fu = Vector((math.cos(FIN_FLARE), s * math.sin(FIN_FLARE), 0.0))
        bevel_caps(bm, prism(bm, FIN, -FIN_T, FIN_T, (fu, Vector((0, 0, 1))), HOUSING, Vector((FIN_X, y, 0.0))), 0.18)
        # The round (octagonal) bolted side cover.
        a0, a1 = sorted((-(y + s * 0.7), -(y - s * 0.05)))
        bevel_caps(bm, prism(bm, octagon(COVER_AP), a0, a1, XZ, COVER, Vector((COVER_C[0], 0, COVER_C[1]))), 0.25)
        # The hazard-striped panel.
        box(bm, (STRIPE_X0, min(y - s * 0.05, y + s * 0.3), STRIPE_Z0), (STRIPE_X1, max(y - s * 0.05, y + s * 0.3),
                                                                           STRIPE_Z1), HAZARD)
    # The amber light (left side, at the back) in an iron bezel.
    box(bm, (8.4, W - 0.05, 0.6), (10.0, W + 0.5, 2.6), LIGHT, 0.2)
    # The cord's hole: a brass boss on the left side.
    prism(bm, polygon(0.8, 8), -(HOLE.y), -(W - 0.05), XZ, BRASS, Vector((HOLE.x, 0, HOLE.z)))
    # The fuel cap (brass, knurled) on its iron ring.
    bevel_caps(bm, prism(bm, [(TOP_X0, -TOP_W), (TOP_X1, -TOP_W), (TOP_X1, TOP_W), (TOP_X0, TOP_W)], HZ1 - 0.3, TOP_Z,
                         XY, HOUSING), 0.5)
    prism(bm, polygon(2.0, 8), TOP_Z - 0.1, TOP_Z + 0.35, XY, IRON, Vector((CAP.x, CAP.y, 0)))
    knurl = [((1.75 if i % 2 else 1.95) * math.cos(i * math.pi / 6), (1.75 if i % 2 else 1.95) * math.sin(i * math.pi / 6))
             for i in range(12)]
    prism(bm, knurl, TOP_Z + 0.35, TOP_Z + 1.5, XY, BRASS, Vector((CAP.x, CAP.y, 0)))
    # The exhaust: a base, a bent pipe, a wider outlet facing back.
    box(bm, (11.2, -3.9, TOP_Z - 0.4), (13.8, -1.3, TOP_Z + 0.8), IRON, 0.25)
    tube(bm, EXHAUST, 1.1, 6, TUBE)
    lathe(bm, [(EXHAUST_OUT.x, 0.95), (EXHAUST_OUT.x, 1.4), (EXHAUST_OUT.x + 1.4, 1.4), (EXHAUST_OUT.x + 1.4, 1.1)], 6,
          Vector((0, EXHAUST_OUT.y, EXHAUST_OUT.z)), [TUBE + CHAMFER, TUBE, TUBE + CHAMFER], rot=math.pi / 6,
          caps=(DARK, TUBE))
    # The front handlebar, its feet's brackets.
    parts = [LEATHER if k in BAR_LEATHER else TUBE for k in range(len(BAR) - 1)]
    tube(bm, BAR, BAR_R, 6, parts, rot=math.pi / 6)
    box(bm, (23.4, W - 0.05, -5.0), (25.8, W + 0.6, -2.2), IRON)
    box(bm, (32.2, -W - 0.6, -3.0), (34.6, -W + 0.05, -0.2), IRON)
    # The rear D-handle, its corner bracket, the red throttle trigger in front of the grip.
    tube(bm, [(x, 0.0, z) for x, z in DHANDLE], DHANDLE_R, 8, IRON, rot=math.pi / 8)
    box(bm, (-0.8, -1.5, 4.6), (2.6, 1.5, 7.4), IRON, 0.3)
    trig = [(2.0, 5.2), (3.9, 5.2), (3.8, 3.8), (3.4, 2.2), (2.8, 1.6), (2.5, 2.4), (2.3, 3.8)]
    prism(bm, trig, -0.4, 0.4, XZ, RED)
    return finish(bm, "Body")


def build_bit():
    bm = bmesh.new()
    rings = [(SLEEVE_X0, SLEEVE_R), (SLEEVE_X1, SLEEVE_R), (SLEEVE_X1 + 0.3, SLEEVE_R - 0.4)]
    parts = [COLLAR, COLLAR + CHAMFER]
    radii = [r for _, _, r in TIERS] + [PILOT_R]
    rings.append((TIERS[0][0], radii[0] - GROOVE_D))
    parts.append(GROOVE)
    for k, (xa, xb, r) in enumerate(TIERS):
        rings += [(xa + STEP_RISE, r), (xb - EDGE_LEN, r), (xb, radii[k + 1] - GROOVE_D)]
        parts += [GROOVE, STEEL, EDGE]
    rings += [(PILOT_X0 + STEP_RISE, PILOT_R), (PILOT_X1, PILOT_R)]
    parts += [GROOVE, STEEL]
    first_fluted = 3  # the flutes run from the first groove to the tip

    def pinch(k, i):
        return FLUTE_K if k >= first_fluted and i % (BIT_SIDES // 2) == 0 else 1.0
    lathe(bm, rings, BIT_SIDES, Vector((0, 0, BIT_Z)), parts, rot=math.pi / 2, caps=(COLLAR, EDGE), pinch=pinch,
          tip=TIP_X)
    return finish(bm, "Bit")


def build_ripcord():
    bm = bmesh.new()
    lathe(bm, [(-HANDLE_HALF, HANDLE_R - 0.25), (-HANDLE_HALF + 0.3, HANDLE_R), (HANDLE_HALF - 0.3, HANDLE_R),
               (HANDLE_HALF, HANDLE_R - 0.25)], 6, HANDLE_MID, [WOOD + CHAMFER, WOOD, WOOD + CHAMFER], rot=math.pi / 6)
    tube(bm, [HOLE - Vector((0, 0.3, 0)), HANDLE_MID + Vector((0.1, -0.05, 0.6))], 0.2, 4, ROPE)
    return finish(bm, "Ripcord")


# ----------------------------------------------------------------------------------------------------------------------
# The skin

def rgb(*c):
    return Vector(c)


HOUSING_C, HOUSING_DARK, HOUSING_GREY = rgb(114, 99, 76), rgb(58, 50, 40), rgb(120, 114, 102)
OCHRE = rgb(134, 112, 60)
RUST, RUST_DARK, STAIN = rgb(112, 78, 50), rgb(74, 50, 34), rgb(128, 104, 62)
IRON_C, IRON_DARK = rgb(88, 80, 72), rgb(44, 38, 34)
STEEL_C, STEEL_DARK, STEEL_LIGHT = rgb(102, 95, 84), rgb(52, 48, 42), rgb(216, 210, 192)
GROOVE_C = rgb(40, 36, 32)
LEATHER_C, LEATHER_DARK, LEATHER_LIGHT = rgb(124, 72, 42), rgb(72, 40, 24), rgb(160, 102, 62)
TUBE_C, TUBE_DARK = rgb(116, 112, 104), rgb(62, 58, 54)
YELLOW, BLACK = rgb(196, 156, 40), rgb(30, 28, 24)
AMBER, AMBER_HOT = rgb(232, 132, 28), rgb(255, 210, 90)
BRASS_C, BRASS_DARK, BRASS_LIGHT = rgb(150, 116, 52), rgb(92, 70, 34), rgb(196, 160, 80)
RED_C, RED_DARK = rgb(168, 34, 22), rgb(96, 20, 14)
WOOD_C, WOOD_DARK = rgb(132, 84, 52), rgb(80, 48, 28)
ROPE_C = rgb(176, 156, 116)
DARK_C = rgb(26, 24, 22)
EDGE_LIGHT = rgb(176, 168, 150)
SKIN_SHADE = 0.9  # every painted colour scaled by this (after the light from above)


def rivets():
    """Painted bolts and rivets: (centre, normal, radius)."""
    out = []
    for i in range(8):  # the collar's front: a bolt at each corner; its sides: a big bolt on each face
        a = math.pi / 8 + i * math.pi / 4
        out.append((Vector((COLLAR_X1, 5.75 * math.cos(a), BIT_Z + 5.75 * math.sin(a))), Vector((1, 0, 0)), 0.42))
        b = i * math.pi / 4
        n = Vector((0, math.cos(b), math.sin(b)))
        out.append((Vector((0.5 * (COLLAR_X0 + COLLAR_X1), 0, BIT_Z)) + n * COLLAR_AP, n, 0.55))
    for s in (1.0, -1.0):
        y = s * W
        for i in range(8):  # the side cover's bolts
            a = math.pi / 8 + i * math.pi / 4
            out.append((Vector((COVER_C[0] + 2.75 * math.cos(a), y + s * 0.7, COVER_C[1] + 2.75 * math.sin(a))),
                        Vector((0, s, 0)), 0.33))
        for x in (9.0, 23.0, 34.4):  # the housing's sides
            for z in (HZ0 + 2.0, HZ1 - CH_TOP - 0.6):
                if not (s > 0 and x < 10.0 and z > 0):
                    out.append((Vector((x, y, z)), Vector((0, s, 0)), 0.32))
        for x in (STRIPE_X0 + 0.35, STRIPE_X1 - 0.35):  # the stripe panel's corners
            for z in (STRIPE_Z0 + 0.35, STRIPE_Z1 - 0.35):
                out.append((Vector((x, y + s * 0.3, z)), Vector((0, s, 0)), 0.2))
        for x in (16.4, 24.6, 32.8):  # the skid plate's edges
            out.append((Vector((x, s * 5.4, HZ0 - 1.5)), Vector((0, s, 0)), 0.22))
        for x in (9.5, 14.5, 23.0, 31.0):  # the top
            out.append((Vector((x, s * 3.3, HZ1 if x > TOP_X1 else TOP_Z)), Vector((0, 0, 1)), 0.3))
        out.append((Vector((0.9, s * 1.5, 6.0)), Vector((0, s, 0)), 0.35))  # the D-handle's corner bracket
    out.append((Vector((24.6, W + 0.6, -4.3)), Vector((0, 1, 0)), 0.42))  # the handlebar's feet
    out.append((Vector((33.4, -W - 0.6, -2.2)), Vector((0, -1, 0)), 0.42))
    for s in (1.0, -1.0):
        fu = Vector((math.cos(FIN_FLARE), s * math.sin(FIN_FLARE), 0.0))
        fn = fu.cross(Vector((0, 0, 1)))
        fn = fn if fn.y * s > 0 else -fn
        for u, z in ((3.0, 4.2), (9.8, 2.0), (10.6, 9.6)):  # the deflectors
            out.append((Vector((FIN_X, s * W, 0.0)) + fu * u + Vector((0, 0, z)) + fn * FIN_T, fn, 0.32))
    return out


def hemisphere(n):
    rng = random.Random(7)
    out = []
    for i in range(n):
        u1, u2 = (i + rng.random()) / n, rng.random()
        r, phi = math.sqrt(u1), 2 * math.pi * u2
        out.append((r * math.cos(phi), r * math.sin(phi), math.sqrt(max(0.0, 1.0 - u1))))
    return out


AO_DIRS = hemisphere(16)
AO_DIST = 3.0


def occlusion(bvh, p, n):
    t1 = n.orthogonal().normalized()
    t2 = n.cross(t1)
    o = p + n * 0.012
    occ = 0.0
    for a, b, c in AO_DIRS:
        hit, _, _, dist = bvh.ray_cast(o, t1 * a + t2 * b + n * c, AO_DIST)
        if hit is not None:
            occ += 1.0 - (dist / AO_DIST) ** 0.7
    return 1.0 - occ / len(AO_DIRS)


def seg_dist(p, a, b):
    ab = b - a
    if ab.length_squared < 1e-12:
        return (a - p).length
    t = max(0.0, min(1.0, (p - a).dot(ab) / ab.length_squared))
    return (a + ab * t - p).length


def mix(a, b, k):
    return a + (b - a) * max(0.0, min(1.0, k))


def smooth(e0, e1, x):
    t = max(0.0, min(1.0, (x - e0) / (e1 - e0)))
    return t * t * (3 - 2 * t)


def bar_param(p):
    """Along the handlebar's leather (its length from the first wrapped corner) and the distance off its axis."""
    best, along, acc = 1e9, 0.0, 0.0
    for k in BAR_LEATHER:
        a, b = Vector(BAR[k]), Vector(BAR[k + 1])
        ab = b - a
        t = max(0.0, min(1.0, (p - a).dot(ab) / ab.length_squared))
        d = (a + ab * t - p).length
        if d < best:
            best, along = d, acc + t * ab.length
        acc += ab.length
    return along


def rusty_metal(p, base, dark, grey, mid, fine, big):
    col = mix(dark, base, 0.62 + 0.6 * mid + 0.3 * fine)
    col = mix(col, grey, 0.55 * smooth(0.1, 0.5, -big + 0.3 * fine))
    col = mix(col, RUST, 0.45 * smooth(0.2, 0.55, big + 0.35 * fine))
    col = mix(col, OCHRE, 0.5 * smooth(0.15, 0.45, noise.noise(p * 0.5 + Vector((4.0, 4.0, 9.0))) + 0.3 * fine))
    col = mix(col, RUST_DARK, 0.5 * smooth(0.35, 0.6, noise.noise(p * 2.1 + Vector((1.0, 8.0, 3.0)))))
    # Rust running down.
    drip = noise.noise(Vector((p.x * 2.2, p.y * 2.2, p.z * 0.3)) + Vector((7.0, 1.0, 2.0)))
    return mix(col, STAIN, 0.35 * smooth(0.3, 0.5, drip + 0.2 * fine))


def paint_texel(p, n, part, chamfer, edges, rvts, ao, rnd):
    big = noise.noise(p * 0.22)
    mid = noise.noise(p * 0.9 + Vector((3.1, 7.7, 1.3)))
    fine = noise.noise(p * 3.0 + Vector((9.2, 1.4, 5.5)))
    speck = (rnd[0] - 0.5) * 0.34
    region = PART_NAMES[part]
    flute = 0.0
    if part in (STEEL, EDGE, GROOVE):
        a = math.atan2(p.z - BIT_Z, p.y)
        flute = smooth(0.5, 0.2, min(abs(a - math.pi / 2), abs(a + math.pi / 2)))
    if part == HOUSING:
        col = rusty_metal(p, HOUSING_C, HOUSING_DARK, HOUSING_GREY, mid, fine, big)
        if (n.z > 0.3 and abs(n.y) > 0.3 and STRIPE_X0 < p.x < STRIPE_X1):
            part = HAZARD  # the stripes carried up the upper chamfers (seen from behind, over the handle)
    if part == HAZARD:
        k = math.floor((p.x + p.z * (1.0 if n.y >= 0 else -1.0) + (p.y if abs(n.z) > 0.3 else 0.0)) / 0.95)
        col = (YELLOW if k % 2 else BLACK) * (0.85 + 0.25 * mid)
        col = mix(col, RUST_DARK, 0.45 * smooth(0.2, 0.55, big + 0.4 * fine))
        region = "hazard"
    elif part == IRON:
        col = rusty_metal(p, IRON_C, IRON_DARK, HOUSING_GREY * 0.8, mid, fine, big)
    elif part == COLLAR:
        col = rusty_metal(p, IRON_C * 1.1, IRON_DARK, HOUSING_GREY * 0.9, mid, fine, big + 0.1)
    elif part == COVER:
        col = mix(IRON_DARK, HOUSING_GREY * 0.85, 0.55 + 0.4 * mid + 0.3 * fine)
        col = mix(col, RUST, 0.4 * smooth(0.25, 0.55, big + 0.3 * fine))
    elif part == STEEL:
        col = mix(STEEL_DARK, STEEL_C, 0.6 + 0.6 * mid + 0.3 * fine)
        col = mix(col, RUST_DARK, 0.45 * smooth(0.2, 0.6, big + 0.4 * fine))
    elif part == EDGE:
        col = mix(STEEL_C, STEEL_LIGHT, 0.8 + 0.3 * fine)
    elif part == GROOVE:
        col = GROOVE_C * (0.9 + 0.3 * fine)
    elif part == LEATHER:
        t = bar_param(p)
        f = (t / 0.7) % 1.0
        col = mix(LEATHER_DARK, LEATHER_C, 0.65 + 0.5 * mid + 0.3 * fine)
        if f < 0.18:
            col = mix(col, LEATHER_DARK, 0.75)  # the wrap's seams
        elif f > 0.75:
            col = mix(col, LEATHER_LIGHT, 0.5)  # each turn's worn top
    elif part == TUBE:
        col = mix(TUBE_DARK, TUBE_C, 0.55 + 0.6 * mid + 0.3 * fine)
        col = mix(col, RUST, 0.45 * smooth(0.2, 0.55, big + 0.4 * fine))
    elif part == LIGHT:
        q = Vector((p.x - 9.15, 0.0, p.z - 1.5))
        col = mix(AMBER_HOT, AMBER, smooth(0.1, 0.7, q.length)) if n.y > 0.5 else AMBER * 0.6
        region = "light"
    elif part == BRASS:
        col = mix(BRASS_DARK, BRASS_C, 0.6 + 0.6 * mid + 0.3 * fine)
        if n.y > 0.5 and (p - HOLE).length < 0.45:
            col = DARK_C  # the cord's hole
        elif abs(n.z) < 0.5 and p.z > TOP_Z:
            col = mix(col, BRASS_DARK, 0.5) if rnd[1] < 0.5 else col  # the knurling
    elif part == RED:
        col = mix(RED_DARK, RED_C, 0.6 + 0.5 * mid + 0.3 * fine)
    elif part == WOOD:
        grain = noise.noise(Vector((p.x * 0.6, p.y * 6.0, p.z * 6.0)))
        col = mix(WOOD_DARK, WOOD_C, 0.6 + 0.6 * grain + 0.2 * fine)
    elif part == ROPE:
        col = ROPE_C * (0.8 + 0.3 * ((p.z * 3.0 + p.x) % 1.0))
    elif part == DARK:
        col = DARK_C * (0.9 + 0.2 * fine)
    if flute > 0.0:
        col = mix(col, GROOVE_C * 1.4, 0.7 * flute)
    if part not in (DARK, LIGHT):
        col *= 1.0 + speck
    # Worn, brighter convex edges; darker concave ones.
    wear = smooth(-0.35, 0.35, noise.noise(p * 1.7 + Vector((5.0, 2.0, 8.0))))
    edge_col = {LEATHER: LEATHER_LIGHT, BRASS: BRASS_LIGHT, RED: rgb(200, 70, 50), WOOD: rgb(160, 110, 70),
                EDGE: STEEL_LIGHT, STEEL: STEEL_LIGHT, HAZARD: col * 1.2}.get(part) or col * 0.9 + EDGE_LIGHT * 0.45
    if chamfer:
        col = mix(col, edge_col, 0.25 + 0.35 * wear)
    for a, b, convex in edges:
        dist = seg_dist(p, a, b)
        if convex and dist < 0.16 and not chamfer and part not in (DARK, LIGHT, GROOVE):
            col = mix(col, edge_col, (0.3 + 0.45 * wear) * (1.0 - dist / 0.16) + 0.12)
        elif not convex and dist < 0.25:
            col *= 0.55 + 0.45 * dist / 0.25
    # Painted bolts and rivets: domes lit from above, a shadow below.
    for c, rn, r in rvts:
        if n.dot(rn) < 0.95:
            continue
        v = p - c
        if abs(v.dot(rn)) > 0.15:
            continue
        v -= rn * v.dot(rn)
        k = v.length / r
        if k < 0.85:
            kk = k / 0.85
            dome = (rn * math.sqrt(1.0 - kk * kk) + v / r).normalized()
            light = (rn * 0.5 + Vector((-0.2, 0.2, 0.8))).normalized()
            d = max(0.0, dome.dot(light))
            col = mix(rgb(50, 42, 34), rgb(156, 142, 122), d ** 1.2)
            if d > 0.93:
                col = rgb(214, 200, 176)
            region = "bolts"
        elif k < 1.1:
            col *= 0.45
        elif k < 1.7 and v.z < -0.15 * r:
            col *= 0.6
    if part == LIGHT:
        return col, region  # it glows: no shading
    col *= ao
    col *= (0.92 + 0.12 * n.z) * SKIN_SHADE
    return col, region


def bake(objs, w, h):
    """Paints the skin (every object's UV islands) procedurally; returns its RGB texels (top row first)."""
    tex = [None] * (w * h)
    regions = [None] * (w * h)
    rvts = rivets()
    rng = random.Random(1)
    verts, polys = [], []
    for oc in objs:
        m = oc.matrix_world
        base = len(verts)
        verts += [m @ v.co for v in oc.data.vertices]
        polys += [[base + i for i in p.vertices] for p in oc.data.polygons]
    bvh = BVHTree.FromPolygons(verts, polys)
    for ob in objs:
        bm = bmesh.new()
        bm.from_mesh(ob.data)
        bm.transform(ob.matrix_world)
        bm.normal_update()
        uv = bm.loops.layers.uv.active
        part_layer = bm.faces.layers.int.get("dr_part")
        face_edges = {}
        for f in bm.faces:
            es = []
            for e in f.edges:
                if len(e.link_faces) == 2 and e.calc_face_angle(0.0) > math.radians(25):
                    es.append((e.verts[0].co.copy(), e.verts[1].co.copy(), e.is_convex))
            face_edges[f.index] = es
        for tri in bm.calc_loop_triangles():
            f = tri[0].face
            part, chamfer = f[part_layer] % CHAMFER, f[part_layer] >= CHAMFER
            n = f.normal.copy()
            st = [Vector((l[uv].uv.x * w, (1.0 - l[uv].uv.y) * h)) for l in tri]
            ps = [l.vert.co.copy() for l in tri]
            area = (st[1] - st[0]).cross(st[2] - st[0])
            if abs(area) < 1e-9:
                continue
            s0 = max(0, int(math.floor(min(q.x for q in st) - 0.5)))
            s1 = min(w - 1, int(math.ceil(max(q.x for q in st))))
            t0 = max(0, int(math.floor(min(q.y for q in st) - 0.5)))
            t1 = min(h - 1, int(math.ceil(max(q.y for q in st))))
            for t in range(t0, t1 + 1):
                for s in range(s0, s1 + 1):
                    c = Vector((s + 0.5, t + 0.5))
                    b0 = (st[1] - c).cross(st[2] - c) / area
                    b1 = (st[2] - c).cross(st[0] - c) / area
                    b2 = 1.0 - b0 - b1
                    if min(b0, b1, b2) < -1e-4:
                        continue
                    p = ps[0] * b0 + ps[1] * b1 + ps[2] * b2
                    ao = occlusion(bvh, p, n)
                    rnd = (rng.random(), rng.random())
                    tex[t * w + s], regions[t * w + s] = paint_texel(p, n, part, chamfer, face_edges[f.index], rvts,
                                                                     0.4 + 0.6 * ao, rnd)
        bm.free()
    # Bleed each island's edge texels outward (filtered and mipmapped, no dark seams), the rest dark.
    for _ in range(4):
        grown = list(tex)
        for i in range(w * h):
            if tex[i] is None:
                s, t = i % w, i // w
                nb = [tex[j] for j in (i - 1 if s > 0 else -1, i + 1 if s < w - 1 else -1, i - w if t > 0 else -1,
                                       i + w if t < h - 1 else -1) if j >= 0 and tex[j] is not None]
                if nb:
                    grown[i] = sum(nb, Vector()) / len(nb)
        tex = grown
    return [tuple(max(0, min(255, int(round(c[k])))) for k in range(3)) if c is not None else (40, 34, 28)
            for c in tex], regions


def save_image(name, baked):
    texels, regions = baked
    q = export_mdl.qpal.Quantizer()
    pal = export_mdl.qpal.PALETTE
    img = bpy.data.images.new(name, SKIN_W, SKIN_H, alpha=False)
    px = [0.0] * (SKIN_W * SKIN_H * 4)
    stats = {}
    for t in range(SKIN_H):
        for s in range(SKIN_W):
            c = pal[q.nearest(texels[t * SKIN_W + s], False)]
            i = ((SKIN_H - 1 - t) * SKIN_W + s) * 4
            px[i:i + 4] = [c[0] / 255.0, c[1] / 255.0, c[2] / 255.0, 1.0]
            r = regions[t * SKIN_W + s]
            if r is not None:
                y = 0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2]
                for key in (r, "all painted"):
                    e = stats.setdefault(key, [0, 0.0])
                    e[0] += 1
                    e[1] += y
    print("skin %dx%d, mean luma (8-bit sRGB) by region: %s" % (SKIN_W, SKIN_H, ", ".join(
        "%s %.1f (%d)" % (k, e[1] / e[0], e[0]) for k, e in sorted(stats.items()))))
    img.pixels = px
    img.filepath_raw = os.path.join(HERE, name + ".png")
    img.file_format = "PNG"
    img.save()
    img.filepath = "//" + name + ".png"
    return img


def main():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    sc = bpy.context.scene
    sc.unit_settings.system = "NONE"
    body = build_body()
    bit = build_bit()
    cord = build_ripcord()
    body["note"] = ("Quake axes: +X forward (the bit), +Y left, +Z up. Origin: the middle of the rear D-handle's grip "
                    "bar. Bit turns about y 0, z %.1f in the spin frames; Ripcord is the pull-start's T-handle." % BIT_Z)
    bit["note"] = "Turns about the bit's axis (y 0, z %.1f, along x) in the spin frames: keep it centred there." % BIT_Z
    cord["note"] = "The T-handle (and its stub of cord): collapsed onto _CordHole when pulled, shown alone in 'handle'."
    # Markers (not exported: names starting with _).
    bar_top = (Vector(BAR[4]) + Vector(BAR[5])) / 2
    marks = (("_Muzzle", (TIP_X, 0, BIT_Z)), ("_RearGrip", (0, 0, 0)), ("_BarTop", bar_top),
             ("_BarEndL", BAR[4]), ("_BarEndR", BAR[5]), ("_BarFootL", BAR[0]), ("_BarFootR", BAR[-1]),
             ("_CordHole", HOLE), ("_HandleMid", HANDLE_MID), ("_Exhaust", EXHAUST_OUT),
             ("_ExhaustDir", EXHAUST_OUT + Vector((-1.0, 0.0, 0.0))))
    for name, pt in marks:
        e = bpy.data.objects.new(name, None)
        e.empty_display_type = "PLAIN_AXES"
        e.empty_display_size = 1.0
        sc.collection.objects.link(e)
        e.parent = body
        e.location = Vector(pt)
    objs = [body, bit, cord]
    bpy.ops.object.select_all(action="DESELECT")
    for ob in objs:
        ob.select_set(True)
    bpy.context.view_layer.objects.active = body
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.smart_project(angle_limit=math.radians(50), island_margin=0.005, area_weight=0.0, correct_aspect=True,
                             scale_to_bounds=False)
    bpy.ops.object.mode_set(mode="OBJECT")
    for ob in objs:
        for d in ob.data.uv_layers.active.data:
            s = min(SKIN_W - 1, max(0, math.floor(d.uv.x * SKIN_W)))
            t = min(SKIN_H - 1, max(0, math.floor((1.0 - d.uv.y) * SKIN_H)))
            d.uv = ((s + 0.5) / SKIN_W, 1.0 - (t + 0.5) / SKIN_H)
    bpy.context.view_layer.update()
    img = save_image("drill_skin", bake(objs, SKIN_W, SKIN_H))
    mat = bpy.data.materials.new("DrillSkin")
    nodes = mat.node_tree.nodes
    bsdf = nodes.get("Principled BSDF")
    tex = nodes.new("ShaderNodeTexImage")
    tex.image = img
    tex.interpolation = "Closest"
    mat.node_tree.links.new(tex.outputs["Color"], bsdf.inputs["Base Color"])
    bsdf.inputs["Roughness"].default_value = 0.9
    for ob in objs:
        ob.data.materials.append(mat)
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(HERE, "drill.blend"), relative_remap=True)
    export_mdl.export()


if __name__ == "__main__":
    if "--from-scratch" not in sys.argv:
        sys.exit("build_drill.py: it overwrites drill.blend and drill_skin.png: pass --from-scratch to make them anew.")
    main()
