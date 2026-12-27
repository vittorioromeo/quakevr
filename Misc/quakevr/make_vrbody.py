#!/usr/bin/env python3
# make_vrbody.py -- generates the prototype skinned body of Quake VR's avatar (Quake/vr/vr_avatar.cpp),
# in four builds (vrbody_lean, vrbody (athletic), vrbody_brawny, vrbody_fem (feminine: FEMININE); vr_body_build
# 0..3 picks one; the same skeleton, vertices, triangles and texture coordinates in each, so one skin set serves all):
#   quakevr/progs/<build>.md5mesh, .md5anim  the skeleton and a low-poly body, in the bind pose
#   quakevr/progs/<build>.mdl                a placeholder: Ironwail loads MD5 only as the
#                                            "enhanced" replacement of an existing .mdl
#   quakevr/progs/vrbody_NN_00.png           clothes, green, yellow, red (0..3)
#
# Usage: python Misc/quakevr/make_vrbody.py [output progs folder]
#        python Misc/quakevr/make_vrbody.py --armor-colors <output folder>
#
# Conventions the engine relies on (vr_avatar.cpp):
# - Units are Quake units at vr_world_scale 1 (1 m = 1 / 0.0381 units), feet at z = 0, facing +x,
#   +y is the body's left. The bind pose is a person whose eyes are at 1.646 m.
# - Each bone's local +x points along the bone towards its child (up the spine, down the limbs,
#   forward along the foot). Its local +z is the bone's "hint": forward for the spine and legs (knees
#   bend forward), back for the arms (elbows bend back), up for the clavicles and feet.
# - The engine finds bones by name.
# - The forearm's twist and the wrist's bend are spread over helper joints (after the legs, children of the
#   forearm, turned as it is in the bind pose): foretwist1..4_<side> on the forearm's axis at its rings (TWISTS),
#   turning with the hand's roll by a share growing along it (the engine: vr_body_forearm_twist), and
#   wrist_<side> at the wrist, with all of the roll and half of the wrist's bend,
#   stretched across the bend (a mitre), so that neither a turned nor a bent wrist thins. forearm_<side> itself
#   does not roll; hand_<side> carries only the bracer's lip over the base of the hand.

import math
import os
import struct
import sys

import genguard
from mdlgen import HEADER, add, cross, dot, mul, norm, sub
from mdlpolish import palette

UNITS = 1.0 / 0.0381  # Quake units per metre at vr_world_scale 1

# ----------------------------------------------------------------------------
# Bases and quaternions


def frame(direction, hint):
    """Orthonormal basis (x, y, z): x along `direction`, z towards `hint`."""
    x = norm(direction)
    z = norm(sub(hint, mul(x, dot(hint, x))))
    y = cross(z, x)
    return (x, y, z)


def to_local(basis, v):  # basis^T v
    return (dot(basis[0], v), dot(basis[1], v), dot(basis[2], v))


def quat_from_basis(basis):
    # Rotation matrix with the basis vectors as columns.
    (xx, xy, xz), (yx, yy, yz), (zx, zy, zz) = basis
    m00, m01, m02 = xx, yx, zx
    m10, m11, m12 = xy, yy, zy
    m20, m21, m22 = xz, yz, zz
    tr = m00 + m11 + m22
    if tr > 0:
        s = math.sqrt(tr + 1.0) * 2
        w, x, y, z = 0.25 * s, (m21 - m12) / s, (m02 - m20) / s, (m10 - m01) / s
    elif m00 > m11 and m00 > m22:
        s = math.sqrt(1.0 + m00 - m11 - m22) * 2
        w, x, y, z = (m21 - m12) / s, 0.25 * s, (m01 + m10) / s, (m02 + m20) / s
    elif m11 > m22:
        s = math.sqrt(1.0 + m11 - m00 - m22) * 2
        w, x, y, z = (m02 - m20) / s, (m01 + m10) / s, 0.25 * s, (m12 + m21) / s
    else:
        s = math.sqrt(1.0 + m22 - m00 - m11) * 2
        w, x, y, z = (m10 - m01) / s, (m02 + m20) / s, (m12 + m21) / s, 0.25 * s
    n = math.sqrt(w * w + x * x + y * y + z * z)
    w, x, y, z = w / n, x / n, y / n, z / n
    if w > 0:  # MD5 stores x y z and rebuilds w as -sqrt(1 - x^2 - y^2 - z^2)
        w, x, y, z = -w, -x, -y, -z
    return (x, y, z)


def mat_mul_basis(parent, child):
    """parent^T * child, as a basis (the child's rotation in the parent's space)."""
    return tuple(to_local(parent, axis) for axis in child)

# ----------------------------------------------------------------------------
# Skeleton (metres)


UP = (0.0, 0.0, 1.0)
FWD = (1.0, 0.0, 0.0)
BACK = (-1.0, 0.0, 0.0)

joints = []  # (name, parent index, position)
index = {}


def joint(name, parent, pos):
    index[name] = len(joints)
    joints.append([name, index[parent] if parent else -1, pos])


joint("pelvis", None, (0.0, 0.0, 0.95))
joint("spine", "pelvis", (-0.01, 0.0, 1.10))
joint("chest", "spine", (-0.01, 0.0, 1.28))
joint("neck", "chest", (-0.01, 0.0, 1.47))
joint("head", "neck", (0.0, 0.0, 1.57))
for side, sy in (("l", 1.0), ("r", -1.0)):
    # A-pose: arms 30 degrees out from vertical.
    shoulder = (-0.01, 0.19 * sy, 1.42)
    elbow = add(shoulder, (0.0, 0.29 * math.sin(math.radians(30)) * sy, -0.29 * math.cos(math.radians(30))))
    wrist = add(elbow, (0.0, 0.26 * math.sin(math.radians(30)) * sy, -0.26 * math.cos(math.radians(30))))
    joint("clavicle_" + side, "chest", (0.0, 0.03 * sy, 1.43))
    joint("upperarm_" + side, "clavicle_" + side, shoulder)
    joint("forearm_" + side, "upperarm_" + side, elbow)
    joint("hand_" + side, "forearm_" + side, wrist)
for side, sy in (("l", 1.0), ("r", -1.0)):
    joint("thigh_" + side, "pelvis", (0.0, 0.09 * sy, 0.92))
    joint("calf_" + side, "thigh_" + side, (0.0, 0.09 * sy, 0.50))
    joint("foot_" + side, "calf_" + side, (-0.02, 0.09 * sy, 0.08))
# The foretwist joints' places along the forearm (0 the elbow, 1 the wrist): at its rings (build_mesh), so that each ring
# turns rigidly with one; vr_avatar.cpp's twistPlaces the same.
TWISTS = (0.05 / 0.26, 0.12 / 0.26, 0.19 / 0.26, 0.225 / 0.26)
for side in ("l", "r"):
    elbow = joints[index["forearm_" + side]][2]
    wrist = joints[index["hand_" + side]][2]
    for k, f in enumerate(TWISTS):
        joint("foretwist%d_%s" % (k + 1, side), "forearm_" + side, add(elbow, mul(sub(wrist, elbow), f)))
    joint("wrist_" + side, "forearm_" + side, wrist)

TOE = {"l": (0.15, 0.09, 0.02), "r": (0.15, -0.09, 0.02)}


def bone_basis(name):
    pos = joints[index[name]][2]
    child = {
        "pelvis": "spine", "spine": "chest", "chest": "neck", "neck": "head",
        "clavicle_l": "upperarm_l", "upperarm_l": "forearm_l", "forearm_l": "hand_l",
        "clavicle_r": "upperarm_r", "upperarm_r": "forearm_r", "forearm_r": "hand_r",
        "thigh_l": "calf_l", "calf_l": "foot_l", "thigh_r": "calf_r", "calf_r": "foot_r",
    }
    if name == "head":
        return frame(UP, FWD)
    if name.startswith(("hand_", "foretwist", "wrist_")):
        forearm = joints[index["forearm_" + name[-1]]][2]
        return frame(sub(joints[index["hand_" + name[-1]]][2], forearm), BACK)
    if name.startswith("foot_"):
        return frame(sub(TOE[name[-1]], pos), UP)
    direction = sub(joints[index[child[name]]][2], pos)
    if name.startswith("clavicle_"):
        return frame(direction, UP)
    if name.startswith(("upperarm_", "forearm_")):
        return frame(direction, BACK)
    return frame(direction, FWD)  # spine chain and legs


bases = {name: bone_basis(name) for name, _, _ in joints}

# ----------------------------------------------------------------------------
# Mesh: lofted rings of 8 vertices, with caps

SIDES = 8
PAD = 2.0 / 128  # normalized margin inherited from the authored 256-square atlas

# Skin blocks (u0, v0, u1, v1): skin (the arms), the head, the torso ("leather": the ranger's vest, belt and the top of
# his trousers), the legs ("cloth": trousers and thigh pads), the feet and the boots' shafts, the
# bracers.
BLOCKS = {
    "skin": (0.0, 0.0, 0.5, 0.4),
    "head": (0.0, 0.4, 0.5, 0.5),
    "leather": (0.5, 0.0, 1.0, 0.5),
    "cloth": (0.0, 0.5, 0.5, 1.0),
    "boots": (0.5, 0.65, 0.75, 1.0),
    "shaft": (0.75, 0.65, 1.0, 1.0),
    "bracer": (0.5, 0.5, 1.0, 0.65),
}

verts = []  # (position, [(joint index, bias)], (s, t))
tris = []


def add_vert(pos, weights, st):
    verts.append((pos, weights, st))
    return len(verts) - 1


def loft(rings, block, cap_start=True, cap_end=True, sides=SIDES, per=1, power=2.0, vrange=(0.0, 1.0), vpos=None,
         hi_sides=None, hi_from=None, weigh=None):
    """rings: list of (centre, u axis, v axis, radius along u, radius along v, weights). `per`: the loft is drawn
    with that many spans between each two rings given (a number, or one per gap), the rings in between on a smooth
    curve through them (refine()); the texture runs along the rings given as it would without them. `power`: the
    rings' shape, 2 an ellipse, more a fuller, squarer one (a superellipse through the same extremes). `vrange`: the
    part of the block's height the texture runs along (a band painted from one row of the torso's). `vpos`: the
    rings' places along the texture (0 .. 1, one per ring given; evenly spaced if not given). A ring may have a seventh
    element, its shape: a function of the angle round it giving the point (along u, along v), in place of the
    ellipse (the bare forearm's end, fitted to the hand: hand_slice()). `hi_sides`, `hi_from`: the rings from the gap
    before the ring given at index `hi_from` on (its rings in between and it) have hi_sides sides, the rest `sides`,
    the two joined by a band of triangles stitching the coarse ring to the fine one (C5c: the bare forearm 144 sides
    only where it is fitted round the hand, the arm up to it 24; 10874 -> 4900 triangles, the same look). `weigh`: a
    function of a ring's middle, a vertex's angle round it (0 along u) and the ring's weights giving the vertex's own
    (the knee: knee_weights(); the elbow: elbow_weights())."""
    gaps = len(rings) - 1
    counts = [len(spans(c)) for c in (per if isinstance(per, (list, tuple)) else [per] * gaps)]
    rings, vs = refine(rings, per, vpos, power)
    # The last coarse ring (the given ring before hi_from), in the refined rings; past it all fine
    last_lo = sum(counts[:hi_from - 1]) if hi_sides else len(rings) - 1
    ring_sides = [sides if r <= last_lo else hi_sides for r in range(len(rings))]
    u0, v0, u1, v1 = BLOCKS[block]
    # Keep away from the block edges so filtering does not bleed into the next block.
    u0, v0, u1, v1 = u0 + PAD, v0 + PAD, u1 - PAD, v1 - PAD
    # Front faces are clockwise seen from outside (Ironwail: glFrontFace(GL_CW)), which the
    # triangles below are when the loft runs along u x v (the direction the rings go around);
    # otherwise go around the other way.
    along = sub(rings[-1][0], rings[0][0])
    if dot(cross(rings[0][1], rings[0][2]), along) < 0:
        rings = [(c, ua, mul(va, -1.0), ru, rv, ws) + ((flipped(r[6]),) if len(r) > 6 else ())
                 for r in rings for c, ua, va, ru, rv, ws in [r[:6]]]
    # Each ring has one vertex more than it has sides: the last is the first again, at u = 1, so that
    # the texture wraps round once (the engine's normals weld vertices by position).
    first = len(verts)
    starts = []  # each ring's first vertex
    for r, ring in enumerate(rings):
        centre, ua, va, ru, rv, weights = ring[:6]
        sides = ring_sides[r]
        starts.append(len(verts))
        for k in range(sides + 1):
            a = 2 * math.pi * (k % sides) / sides
            if len(ring) > 6:
                x, y = ring[6](a)
                p = add(centre, add(mul(ua, x), mul(va, y)))
            else:
                ca, sa = math.cos(a), math.sin(a)
                if power != 2.0:
                    ca = math.copysign(abs(ca) ** (2.0 / power), ca)
                    sa = math.copysign(abs(sa) ** (2.0 / power), sa)
                p = add(centre, add(mul(ua, ca * ru), mul(va, sa * rv)))
            st = (u0 + (u1 - u0) * k / sides, v0 + (v1 - v0) * (vrange[0] + (vrange[1] - vrange[0]) * vs[r]))
            add_vert(p, weigh(centre, a, weights) if weigh else weights, st)
    for r in range(len(rings) - 1):
        lo, hi = ring_sides[r], ring_sides[r + 1]
        if lo == hi:
            for k in range(lo):
                a = starts[r] + k
                b = starts[r] + k + 1
                c = starts[r + 1] + k
                d = starts[r + 1] + k + 1
                tris.append((a, c, b))
                tris.append((b, c, d))
            continue
        # The stitch: round both rings by the texture's u, the next vertex taken from whichever comes first, each
        # triangle wound as the quads' two are (an advance on this ring as (a, c, b), on the next as (b, c, d))
        i = j = 0
        while i < lo or j < hi:
            if j >= hi or (i < lo and (i + 1) * hi <= (j + 1) * lo):
                tris.append((starts[r] + i, starts[r + 1] + j, starts[r] + i + 1))
                i += 1
            else:
                tris.append((starts[r] + i, starts[r + 1] + j, starts[r + 1] + j + 1))
                j += 1
    mid = ((u0 + u1) / 2, (v0 + v1) / 2)
    if cap_start:
        centre, _, _, _, _, weights = rings[0][:6]
        c = add_vert(centre, weights, mid)
        sides = ring_sides[0]
        for k in range(sides):
            tris.append((c, first + k, first + (k + 1) % sides))
    if cap_end:
        centre, _, _, _, _, weights = rings[-1][:6]
        c = add_vert(centre, weights, mid)
        base = starts[-1]
        sides = ring_sides[-1]
        for k in range(sides):
            tris.append((c, base + (k + 1) % sides, base + k))


def flipped(shape):
    """A ring's shape for a loft that turns its v axis round (loft()): the point at -a, its v the other way."""
    return lambda a: (shape(-a)[0], -shape(-a)[1])


def ring_point(ring, a, power=2.0):
    """A ring's point at angle `a` (along its u axis, along its v): its shape's, or its ellipse's."""
    if len(ring) > 6:
        return ring[6](a)
    ca, sa = math.cos(a), math.sin(a)
    if power != 2.0:
        ca = math.copysign(abs(ca) ** (2.0 / power), ca)
        sa = math.copysign(abs(sa) ** (2.0 / power), sa)
    return (ca * ring[3], sa * ring[4])


def spans(count):
    """Where a gap's rings are along it (0 .. 1): `count` even spans, or the places themselves (a tuple, from 0)."""
    return count if isinstance(count, tuple) else [j / count for j in range(count)]


def refine(rings, per, vpos=None, power=2.0):
    """The rings with more between each two (`per` spans a gap: a number or one per gap; spans()): centres and radii on
    Catmull-Rom curves through the rings given (so they keep their places and sizes: the holster plates and the
    flashlight clip are worked out from them), axes and weights blended. Also each ring's place along the texture
    (0 .. 1: `vpos`, one per ring given, or the rings given evenly spaced as before)."""
    gaps = len(rings) - 1
    counts = per if isinstance(per, (list, tuple)) else [per] * gaps
    assert len(counts) == gaps
    out, vs = [], []

    def cr(p0, p1, p2, p3, t):
        return tuple(0.5 * (2 * b + (-a + c) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (-a + 3 * b - 3 * c + d) * t ** 3)
                     for a, b, c, d in zip(p0, p1, p2, p3))

    for i in range(gaps):
        r0 = rings[max(0, i - 1)]
        r1, r2 = rings[i], rings[i + 1]
        r3 = rings[min(gaps, i + 2)]
        for t in spans(counts[i]):
            if t == 0:
                out.append(r1)
            else:
                c = cr(r0[0], r1[0], r2[0], r3[0], t)
                ru, rv = cr((r0[3], r0[4]), (r1[3], r1[4]), (r2[3], r2[4]), (r3[3], r3[4]), t)
                ua = norm(add(mul(r1[1], 1 - t), mul(r2[1], t)))
                va = add(mul(r1[2], 1 - t), mul(r2[2], t))
                va = norm(sub(va, mul(ua, dot(va, ua))))
                ws = {}
                for (jn, b) in r1[5]:
                    ws[jn] = ws.get(jn, 0.0) + b * (1 - t)
                for (jn, b) in r2[5]:
                    ws[jn] = ws.get(jn, 0.0) + b * t
                ring = (c, ua, va, ru, rv, sorted(ws.items()))
                if any(len(r) > 6 for r in (r0, r1, r2, r3)):
                    # A shaped ring between: each point on the curve through the four rings' points at its angle.
                    ring += ((lambda a, q=(r0, r1, r2, r3), t=t: cr(*[ring_point(r, a, power) for r in q], t)),)
                out.append(ring)
            vs.append(vpos[i] + (vpos[i + 1] - vpos[i]) * t if vpos else (i + t) / gaps if gaps else 0.0)
    out.append(rings[-1])
    vs.append(vpos[-1] if vpos else 1.0)
    return out, vs


def lerp(a, b, t):
    return a + (b - a) * t


def w(*pairs):
    return [(index[n], b) for n, b in pairs]


def fore_w(side, f):
    """The weights of a ring `f` of the way from the elbow (0) to the wrist (1): shared between the two nearest of
    the forearm, its twist joints and the wrist joint, so that the forearm's roll grows smoothly along it."""
    stations = [(0.0, "forearm_")] + [(t, "foretwist%d_" % (k + 1)) for k, t in enumerate(TWISTS)] + [(1.0, "wrist_")]
    for (f0, n0), (f1, n1) in zip(stations, stations[1:]):
        if f <= f1 + 1e-9:
            t = min(1.0, max(0.0, (f - f0) / (f1 - f0)))
            return w(*[(n + side, b) for n, b in ((n0, 1 - t), (n1, t)) if b > 1e-6])
    return w(("wrist_" + side, 1.0))


# The knee (legknee, 2026-12-27: "it looks more like the leg is making a smooth curve", "a little bit more sharp and more
# human-like"): the leg's rings used to share the thigh's and the calf's turns over the 39 cm between the thigh's middle
# and the calf's, a hose. Now over a few cm, and not at one height all round (knee_weights): in front the cloth stays the
# thigh's on past the joint, down to the kneecap's lower edge, so that a bent knee keeps its full thickness (a joint's
# plain half and half pulls its front in: 0.7 of it at 90 degrees, 0.34 at 140), the shin starting under it; behind it
# changes at the joint, where the two fold into a crease.
KNEE_MIDDLE = (-0.010, 0.020, 0.054)  # metres below the joint the change is half done: behind, beside, in front
KNEE_SPAN = 0.030                     # ... and to either side of that until it is done
# The rings near it: their places between the thigh's middle and the knee, and between the knee and the calf's fullest.
KNEE_ABOVE = (0, 0.45, 0.72, 0.86, 0.94)
KNEE_BELOW = (0, 0.11, 0.21, 0.31, 0.42, 0.54, 0.74)


def knee_weights(side, knee):
    """loft()'s `weigh` for the leg: each vertex's share of the thigh and the calf by its ring's height and its angle (0
    in front), so the same in every build (vrbody.blend's shape keys share the weights)."""
    behind, beside, front = KNEE_MIDDLE

    def weigh(centre, a, ws):
        down = knee[2] - centre[2]
        if down > 0.15:  # the calf's fullest on: the ring's own (the ankle's)
            return ws
        f = math.cos(a)
        middle = lerp(beside, front if f > 0 else behind, abs(f))
        t = max(0.0, min(1.0, (down - middle) / (2 * KNEE_SPAN) + 0.5))
        t = t * t * (3 - 2 * t)
        return w(*[(n + side, b) for n, b in (("thigh_", 1 - t), ("calf_", t)) if b > 1e-6])
    return weigh


# The elbow (elbowbend, 2026-12-27: "Sharpen the elbow"): the knee's way. Behind, on the outside of the bend, the skin is
# the forearm's from well above the joint on, as the ulna's point is, so that the point of a bent elbow stands out full;
# in the crook it changes at the joint, where the two fold. Above the joint, so the forearm's roll (fore_w: none at the
# elbow) has no part in it. The outside is the bones' hint, the rings' u axis: the engine turns both arm bones' hint into
# the bend's plane (solveArm), so it stays there however the elbow swings.
ELBOW_MIDDLE = (-0.037, -0.010, 0.004)  # metres past the joint the change is half done: outside, beside, in the crook
ELBOW_SPAN = 0.025                     # ... and to either side of that until it is done
# The rings near it: their places between the upper arm's last ring and the joint, and the joint and the forearm's first.
ELBOW_ABOVE = (0, 0.23, 0.38, 0.53, 0.68, 0.84)
ELBOW_BELOW = (0, 0.26, 0.54)


def elbow_weights(side, elbow, fd, fl):
    """loft()'s `weigh` for the arm: each vertex's share of the upper arm and the forearm by its ring's place along the
    arm (`fd` its direction, `fl` the forearm's length) and its angle (0 outside), so the same in every build."""
    outside, beside, crook = ELBOW_MIDDLE

    def weigh(centre, a, ws):
        past = dot(sub(centre, elbow), fd)
        if not -0.079 < past < 0.049:  # the shoulder's and the forearm's own rings
            return ws
        f = math.cos(a)
        middle = lerp(beside, outside if f > 0 else crook, abs(f))
        t = max(0.0, min(1.0, (past - middle) / (2 * ELBOW_SPAN) + 0.5))
        t = t * t * (3 - 2 * t)
        fore = [(j, b * t) for j, b in fore_w(side, max(0.0, past) / fl)]
        return [(j, b) for j, b in w(("upperarm_" + side, 1 - t)) + fore if b > 1e-6]
    return weigh


# The bare forearms (vrbody*_bare: vr_body_bracers 0) end on the jointed hand (progs/hand_rig.md5mesh, make_hand_rig.py),
# fitted to it: its wrist's cross-section and a little way up the heel of the hand, a hair outside it. Hand units
# (rig space: +x the fingers, +y the palm's side, +z the thumb's) to metres of this body: HAND_UNIT, the drawn hand's
# size against the body at the default sizes (vr_body_wrist_info; vr_avatar.cpp's handUnit: the engine scales the
# wrist and the lip by the drawn hand's size against it). HAND_WRIST: the wrist's middle (vr_handrig_data.inc's wrist,
# the hand bone's place). The lip runs HAND_LIP hand units past it, HAND_MARGIN metres off the hand's skin.
HAND_UNIT = 0.01286
HAND_WRIST = (-4.487973, -1.05, 1.447346)
HAND_LIP = 1.1
HAND_MARGIN = 0.00015
HAND_FOLD_BEHIND = 0.2  # hand units behind the wrist the hand's end is folded in (vr_view.cpp skinTint's foldBehind)
hand_mesh = None  # (positions, triangles) of the hand in its bind pose, read once


def read_hand():
    import re
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "quakevr", "progs", "hand_rig.md5mesh")
    txt = open(path).read()
    jpos = [tuple(map(float, m.groups())) for m in
            re.finditer(r'^\s*"\w+"\s+-?\d+\s+\(\s*(\S+)\s+(\S+)\s+(\S+)\s*\)', txt, re.M)]
    vinfo = {int(m.group(1)): (int(m.group(2)), int(m.group(3)))
             for m in re.finditer(r'vert (\d+) \( \S+ \S+ \) (\d+) (\d+)', txt)}
    wts = {int(m.group(1)): (int(m.group(2)), float(m.group(3)), tuple(map(float, m.group(4, 5, 6))))
           for m in re.finditer(r'weight (\d+) (\d+) (\S+) \( (\S+) (\S+) (\S+) \)', txt)}
    tris_h = [tuple(map(int, m.groups())) for m in re.finditer(r'tri \d+ (\d+) (\d+) (\d+)', txt)]
    pos = {}
    for v, (first, count) in vinfo.items():
        p = (0.0, 0.0, 0.0)
        for i in range(first, first + count):
            j, b, o = wts[i]  # (the hand's joints are unturned in its bind pose: the offset is in rig space)
            p = add(p, mul(add(jpos[j], o), b))
        pos[v] = p
    return pos, tris_h


def hand_slice(x, dz, dy):
    """How far from the wrist's middle line (rig units) the hand's skin is at rig x = `x`, in the direction (dz, dy)
    across it (rig z, rig y): the furthest the cross-section reaches along that ray."""
    global hand_mesh
    if hand_mesh is None:
        # as the engine draws it with bare forearms: its end more than HAND_FOLD_BEHIND behind the wrist folded onto
        # the wrist's middle line (the alias shader's QVR_ALIAS_VS_HANDFOLD), which narrows the thumb's base just past
        # the lip (armseams2: fitted to the unfolded hand, the lip's end stood ~1.2 mm proud of it there, an edge)
        pos, tris_h = read_hand()
        pos = {v: ((p[0], HAND_WRIST[1], HAND_WRIST[2]) if p[0] < HAND_WRIST[0] - HAND_FOLD_BEHIND else p)
               for v, p in pos.items()}
        hand_mesh = (pos, tris_h)
    pos, tris_h = hand_mesh
    best = 0.0
    for t in tris_h:
        pts = []
        for a, b in ((t[0], t[1]), (t[1], t[2]), (t[2], t[0])):
            pa, pb = pos[a], pos[b]
            if (pa[0] - x) * (pb[0] - x) < 0:
                s = (x - pa[0]) / (pb[0] - pa[0])
                pts.append((pa[2] + (pb[2] - pa[2]) * s - HAND_WRIST[2], pa[1] + (pb[1] - pa[1]) * s - HAND_WRIST[1]))
        if len(pts) == 2:
            (z0, y0), (z1, y1) = pts
            ex, ey = z1 - z0, y1 - y0
            den = dz * ey - dy * ex
            if abs(den) > 1e-12:
                along = (z0 * ey - y0 * ex) / den
                on = (z0 * dy - y0 * dz) / den
                if 0.0 <= on <= 1.0:
                    best = max(best, along)
    return best


def hand_ring(side, past, ref_u, ref_v, sides=12):
    """A ring's shape (loft()) fitted round the hand `past` hand units beyond the wrist, HAND_MARGIN out: its `sides`
    points at the angles a = 2 pi k / sides, each in the direction of an ellipse of semi-axes (ref_u, ref_v)'s, so that
    it lines up with the forearm's rings, pushed out where the hand's skin would come within HAND_MARGIN of a side of
    the polygon between two of them (the skin bulging between two rays). The forearm's ring axes: u its hint (the
    little finger's side: rig -z), v the bone's y (the back of the hand on the right arm: rig -y; its palm on the
    left: rig +y)."""
    sy = -1.0 if side == "r" else 1.0
    x = HAND_WRIST[0] + past

    def direction(a):
        cu, cv = ref_u * math.cos(a), ref_v * math.sin(a)
        n = math.hypot(cu, cv)
        return cu / n, cv / n

    def skin(d):  # metres from the middle line to the hand's skin along direction d (u, v)
        return hand_slice(x, -d[0], sy * d[1]) * HAND_UNIT

    dirs = [direction(2 * math.pi * k / sides) for k in range(sides)]
    radii = [skin(d) + HAND_MARGIN for d in dirs]
    for _ in range(3):
        grow = [1.0] * sides
        for k in range(sides):
            k1 = (k + 1) % sides
            p0 = (dirs[k][0] * radii[k], dirs[k][1] * radii[k])
            p1 = (dirs[k1][0] * radii[k1], dirs[k1][1] * radii[k1])
            a0 = 2 * math.pi * k / sides
            for j in range(1, 8):  # rays between the two: where they cross the side, against the skin there
                d = direction(a0 + 2 * math.pi / sides * j / 8)
                ex, ey = p1[0] - p0[0], p1[1] - p0[1]
                den = d[0] * ey - d[1] * ex
                if abs(den) < 1e-12:
                    continue
                at = (p0[0] * ey - p0[1] * ex) / den
                need = (skin(d) + HAND_MARGIN) / max(at, 1e-9)
                grow[k] = max(grow[k], need)
                grow[k1] = max(grow[k1], need)
        radii = [r * g for r, g in zip(radii, grow)]
    table = [(dx * r, dy * r) for (dx, dy), r in zip(dirs, radii)]

    def shape(a):
        return table[int(round(a / (2 * math.pi / sides))) % sides]
    return shape


def wrist_tint(progs):
    """The bare forearms' tint at the wrist (vr_view.cpp's bareTint): the jointed hand's clean skin (hand_rig_00_00.lmp,
    over its triangles within 1.2 hand units past the wrist) over the arms' skin (vrbody_00_00.png, the skin block's
    last tenth: the wrist), channel by channel. Read only: neither skin is written here."""
    import re
    txt = open(os.path.join(progs, "hand_rig.md5mesh")).read()
    sts = {int(m.group(1)): (float(m.group(2)), float(m.group(3)))
           for m in re.finditer(r'vert (\d+) \( (\S+) (\S+) \)', txt)}
    pos, tris_h = read_hand()
    with open(os.path.join(progs, "hand_rig_00_00.lmp"), "rb") as f:
        data = f.read()
    hw, hh = struct.unpack("<ii", data[:8])
    hand, n = [0.0, 0.0, 0.0], 0
    for t in tris_h:
        if not HAND_WRIST[0] <= sum(pos[v][0] for v in t) / 3 <= HAND_WRIST[0] + 1.2:
            continue
        for i in range(1, 10):
            for j in range(1, 10 - i):
                bary = (i / 10, j / 10, 1 - i / 10 - j / 10)
                s = sum(b * sts[v][0] for b, v in zip(bary, t))
                tt = sum(b * sts[v][1] for b, v in zip(bary, t))
                c = PALETTE[data[8 + min(hh - 1, int(tt * hh)) * hw + min(hw - 1, int(s * hw))]]
                hand = [a + b for a, b in zip(hand, c)]
                n += 1
    hand = [a / n for a in hand]
    from PIL import Image
    image = Image.open(os.path.join(progs, "vrbody_00_00.png")).convert("RGB")
    w_, h_ = image.size
    arm, n = [0.0, 0.0, 0.0], 0
    u0, v0, u1, v1 = BLOCKS["skin"]
    for row in range(h_):
        t = (row + 0.5) / h_  # from the top
        bv = (t - v0 - PAD) / (v1 - v0 - 2 * PAD)
        if not 0.9 <= bv <= 1.0:
            continue
        for col in range(int((u0 + PAD) * w_), int((u1 - PAD) * w_)):
            r_, g_, b_ = image.getpixel((col, row))
            arm = [a + c for a, c in zip(arm, (r_, g_, b_))]
            n += 1
    arm = [a / n for a in arm]
    return tuple(h / a for h, a in zip(hand, arm)), tuple(h / 255.0 for h in hand)


# The wrist's seam (armseams, ROUND26): the bare forearm's lip covers the hand from its wrist to HAND_LIP past it, and
# there both models are drawn in one shared look, the hand's clean skin's colour round its wrist (wrist_tint's
# second value) with no painted detail and no relief, so that it does not matter which of the two shows (the hand
# pokes out through the lip here and there as the wrist bends) and no edge is seen where the lip ends. The arm fades
# into it along its skin block's rows (vr_view.cpp skinTint); the hand out of it by how far past the wrist each point
# is in its rest pose (armseams2: rig x, so that the thumb's island, whose base comes out of the palm just past the
# lip, fades with the palm's loft round it), from HAND_LIP + HAND_SEAM_IN to HAND_LIP + HAND_SEAM_OUT hand units past
# the wrist.
HAND_SEAM_IN = 0.1
HAND_SEAM_OUT = 1.5


# Builds (make_vrbody.py writes one model each): muscularity scales the arms' girth (the forearms
# a little more, the wrists much less: bones do not grow), and some of it the chest and thighs. A build may also have
# a shape (FEMININE): its own torso, neck, upper-arm, leg and foot rings, as ratios of the same skeleton, the
# vertices, triangles and texture coordinates the same as every other build's (one skin set, one normal map).
# (suffix, muscularity, shape); vr_body_build is the index (0 lean, 1 athletic, 2 brawny, 3 feminine).
#
# The feminine build (vrbody_fem, vr_body_build 3): lean arms (muscularity 0.9: its forearms, bracers, wrists and
# so the wrist gadget, blood and contact are the lean build's) with a softer upper arm, against the athletic build:
# shoulders 0.90 as wide (the deltoid 0.62 as thick, the upper arm 0.66-0.71), the ribcage 0.76 as wide and 0.72 as
# deep under a modest bust (two cups on the front of the chest rings, standing 7 cm out of the ring at their fullest,
# 1.28 m up: their front 5.8 cm before the ring under them, at 1.19 m; a lame's rolled edge of the armour runs 3 cm
# over that fold, on the bust's lower slope, the next two lames over the bust, so the plates step over it as fitted
# lames would), the waist 0.81 as wide and 0.84 as deep (1.06 m), the hips
# 1.12-1.27 as wide (0.19 m to each side from 0.86 to 0.95 m), the thighs 0.87-0.91 and calves 0.88 as thick, the neck
# 0.84, the feet 0.92 as long and wide. The same height: calibration sizes it as it does the others. The torso's rings
# may sit at other heights than the athletic build's (the waist, the fold under the bust): their texture rows don't
# move, only the mesh between them.
FEMININE = {
    # The torso's rings (as build_mesh's, the same count): (z, depth, half width, bust: the cups' standing out).
    "torso": [(0.86, 0.108, 0.190, 0.0), (0.95, 0.116, 0.190, 0.0), (1.06, 0.092, 0.126, 0.0),
              (1.19, 0.090, 0.132, 0.0), (1.28, 0.095, 0.146, 0.070), (1.36, 0.100, 0.155, 0.026),
              (1.43, 0.092, 0.140, 0.0), (1.47, 0.052, 0.060, 0.0)],
    "neck": (0.045, 0.049),
    # The upper arm's rings (build_mesh's six, from above the shoulder to the elbow) times the build's muscularity:
    # a slimmer deltoid, the arm tapering smoothly to the elbow, fuller behind (the triceps' side, u) than in front.
    "arm": [(0.052, 0.052), (0.058, 0.055), (0.058, 0.054), (0.056, 0.049), (0.050, 0.045), (0.046, 0.046)],
    # The legs' rings: the thigh's top and middle, the knee, the calf's fullest, the ankle; the boot shaft's four.
    "leg": [(0.094, 0.094), (0.084, 0.078), (0.058, 0.056), (0.062, 0.057), (0.042, 0.041)],
    "shaft": [(0.054, 0.051), (0.056, 0.053), (0.066, 0.061), (0.072, 0.067)],
    "foot": 0.92,
}
BUILDS = (("_lean", 0.9, None), ("", 1.2, None), ("_brawny", 1.5, None), ("_fem", 0.9, FEMININE))


def bust_ring(depth, half, bust):
    """A chest ring's shape with the bust on it (loft()'s seventh element): the ellipse (depth forward, half width to
    the side), its front pushed forward by two cups either side of the middle (fullest 34 degrees round, falling off
    over 25 degrees; a shallow dip between them)."""
    def shape(a):
        x, y = depth * math.cos(a), half * math.sin(a)
        if math.cos(a) > 0.0:
            off = abs(math.atan2(math.sin(a), math.cos(a)))
            x += bust * math.exp(-((off - 0.6) / 0.43) ** 2)
        return x, y
    return shape


def bare_wrist(side="r"):
    """The hand's wrist's semi-axes (u across, v through: the back's and the palm's sides averaged), metres, as the
    fitted ring has them (the same on either side)."""
    probe = hand_ring(side, 0.0, 1.0, 1.0)
    return ((abs(probe(0.0)[0]) + abs(probe(math.pi)[0])) / 2,
            (abs(probe(math.pi / 2)[1]) + abs(probe(-math.pi / 2)[1])) / 2)


def bare_rings(m, side):
    """The bare forearm's rings between its thick half and the wrist (vrbody*_bare): [(metres from the elbow, (u, v)
    semi-axes)] at 0.19 and 0.225 m (the twist joints'), easing from the 0.15 m ring (the arm's, as the bracer
    covered it) down to the hand's wrist (its fitted ring's extents); and the semi-axes (u, v) the fitted rings'
    angles follow. The same table as vr_avatar.cpp's forearmGirth (bare), where the wrist gadget rests on it."""
    fm = m * 1.08
    wm = 1.0 + (m - 1.0) * 0.3
    u15, v15 = lerp(0.046 * fm, 0.037 * wm, 3 / 7), lerp(0.040 * fm, 0.029 * wm, 3 / 7)
    hu, hv = bare_wrist(side)
    out = []
    for d in (0.19, 0.225):
        t = (d - 0.15) / (0.26 - 0.15)
        k = 1.0 - t * t * (3.0 - 2.0 * t)
        out.append((d, (hu + (u15 - hu) * k, hv + (v15 - hv) * k)))
    return out, out[-1][1]


def build_mesh(m, bare=False, shape=None):
    verts.clear()
    tris.clear()
    torso = 1.0 + (m - 1.0) * 0.35
    fm = m * 1.08               # forearms
    wm = 1.0 + (m - 1.0) * 0.3  # wrists

    # Torso: vertical rings (u forward, v left).
    X, Y = (1.0, 0.0, 0.0), (0.0, 1.0, 0.0)
    rings_t = [
        (0.86, 0.10, 0.15, 0.0), (0.95, 0.115, 0.17, 0.0), (1.05, 0.11, 0.155, 0.0),
        (1.15, 0.105 * torso, 0.15 * torso, 0.0), (1.25, 0.12 * torso, 0.17 * torso, 0.0),
        (1.35, 0.13 * torso, 0.19 * torso, 0.0), (1.43, 0.11 * torso, 0.17 * torso, 0.0), (1.47, 0.06, 0.07, 0.0),
    ] if shape is None else shape["torso"]
    weights_t = [w(("pelvis", 1.0)), w(("pelvis", 1.0)), w(("pelvis", 0.5), ("spine", 0.5)), w(("spine", 1.0)),
                 w(("spine", 0.4), ("chest", 0.6)), w(("chest", 1.0)), w(("chest", 1.0)),
                 w(("chest", 0.5), ("neck", 0.5))]
    loft([((-0.01, 0.0, z), X, Y, rx, ry, ws) + ((bust_ring(rx, ry, b),) if b else ())
          for (z, rx, ry, b), ws in zip(rings_t, weights_t)], "leather", sides=16, per=[1, 1, 2, 2, 2, 2, 1])
    # The belt: a band standing out of the torso where the belt is painted (10-20% up the torso's texture: the
    # rings from 0.925 to 0.99 m), its outside painted from the belt's row.
    (z0, x0, y0, _), (z1, x1, y1, _), (z2, x2, y2, _) = rings_t[:3]

    def belt_ring(z, out, weights):
        # The torso's ellipse at z (between its rings at 0.86, 0.95 and 1.05 m), `out` further out.
        k = (z - z0) / (z1 - z0) if z < z1 else (z - z1) / (z2 - z1)
        rx = x0 + (x1 - x0) * k if z < z1 else x1 + (x2 - x1) * k
        ry = y0 + (y1 - y0) * k if z < z1 else y1 + (y2 - y1) * k
        return ((-0.01, 0.0, z), X, Y, rx + out, ry + out, weights)
    loft([
        belt_ring(0.925, -0.004, w(("pelvis", 1.0))),  # its edges tucked into the torso: no slit under them
        belt_ring(0.93, 0.008, w(("pelvis", 1.0))),
        belt_ring(0.985, 0.008, w(("pelvis", 0.83), ("spine", 0.17))),
        belt_ring(0.99, -0.004, w(("pelvis", 0.8), ("spine", 0.2))),
    ], "leather", cap_start=False, cap_end=False, sides=16, vrange=(0.125, 0.175))
    # Neck and head.
    nu, nv = (0.05 * torso, 0.055 * torso) if shape is None else shape["neck"]
    loft([
        ((-0.01, 0.0, 1.47), X, Y, nu, nv, w(("neck", 1.0))),
        ((-0.01, 0.0, 1.55), X, Y, nu, nv, w(("neck", 0.5), ("head", 0.5))),
        ((0.0, 0.0, 1.60), X, Y, 0.095, 0.085, w(("head", 1.0))),
        ((0.0, 0.0, 1.68), X, Y, 0.10, 0.09, w(("head", 1.0))),
        ((-0.01, 0.0, 1.75), X, Y, 0.08, 0.07, w(("head", 1.0))),
    ], "head", cap_start=False, sides=10, per=2)

    for side, sy in (("l", 1.0), ("r", -1.0)):
        shoulder = joints[index["upperarm_" + side]][2]
        elbow = joints[index["forearm_" + side]][2]
        wrist = joints[index["hand_" + side]][2]
        upper = bases["upperarm_" + side]
        fore = bases["forearm_" + side]
        # Ring axes: u towards the bone's hint (back of the upper arm; the little finger's side
        # of the forearm, the palms facing the thighs), v the other way round. A deltoid over the
        # shoulder, biceps and triceps (front to back), forearms thick below the elbow and flat
        # at the wrist (wider across than through). The forearm's rings turn with the hand's roll
        # by their place along it (fore_w: 0 at the elbow, all of it at the wrist); the wrist's
        # ring takes half of the wrist's bend (the wrist joint), and the bracer ends in a lip over
        # the base of the hand (the hand bone), so that a bent wrist neither thins nor opens a gap
        # between the arm and the hand, and the hand stays inside the cuff.
        ua, va = upper[2], upper[1]
        fa, fv = fore[2], fore[1]
        ud, fd = upper[0], fore[0]
        ua_, cl_ = "upperarm_" + side, "clavicle_" + side
        fo_, ha_, wr_ = "forearm_" + side, "hand_" + side, "wrist_" + side
        fl = math.dist(elbow, wrist)
        up_r = ([(0.055, 0.055), (0.070, 0.066), (0.068, 0.062), (0.064, 0.052), (0.054, 0.047), (0.046, 0.046)]
                if shape is None else shape["arm"])
        up_r = [(ru * m, rv * m) for ru, rv in up_r]
        arm = [
            (sub(shoulder, mul(ud, 0.05)), ua, va, up_r[0][0], up_r[0][1], w((cl_, 0.6), (ua_, 0.4))),
            (add(shoulder, mul(ud, 0.00)), ua, va, up_r[1][0], up_r[1][1], w((cl_, 0.25), (ua_, 0.75))),
            (add(shoulder, mul(ud, 0.06)), ua, va, up_r[2][0], up_r[2][1], w((ua_, 1.0))),
            (add(shoulder, mul(ud, 0.13)), ua, va, up_r[3][0], up_r[3][1], w((ua_, 1.0))),
            (add(shoulder, mul(ud, 0.21)), ua, va, up_r[4][0], up_r[4][1], w((ua_, 1.0))),
            (elbow, ua, va, up_r[5][0], up_r[5][1], w((ua_, 0.5), (fo_, 0.5))),
            (add(elbow, mul(fd, 0.05)), fa, fv, 0.052 * fm, 0.050 * fm, fore_w(side, 0.05 / fl)),
            (add(elbow, mul(fd, 0.12)), fa, fv, 0.046 * fm, 0.040 * fm, fore_w(side, 0.12 / fl)),
            # Ends inside the bracer (which covers it from 0.13 m on, closed at both ends), 2 cm into it: a skin
            # under it could only come out through it where the two bend differently. Its texture as before (the
            # rings given 1/9 apart, the wrist at 1).
            (add(elbow, mul(fd, 0.15)), fa, fv, lerp(0.046 * fm, 0.037 * wm, 3 / 7),
             lerp(0.040 * fm, 0.029 * wm, 3 / 7), fore_w(side, 0.15 / fl)),
        ]
        per = [2, 1, 1, 1, ELBOW_ABOVE, ELBOW_BELOW, 1, 1]
        vpos = [i / 9 for i in range(8)] + [(7 + 3 / 7) / 9]
        if bare:
            # Bare (vrbody*_bare): the skin goes on to the wrist, narrowing from the forearm's thick half to the
            # hand's wrist (bare_rings), and on over the base of the hand: the wrist's ring (all of the roll, half
            # the bend) fitted round the hand's wrist, the lip (the hand bone: the whole bend) round the heel of
            # the hand HAND_LIP past it, a hair off the hand's skin, so that the hand comes out of the arm with no
            # step and no gap however the wrist turns. Open at the end (the hand fills it): its last ring's normals
            # those of the skin, not of a cap. The texture as the arm's (the rings 1/9 apart, the wrist at 1).
            rings_b, ref = bare_rings(m, side)
            lip_m = HAND_LIP * HAND_UNIT
            for d, (ru, rv) in rings_b:
                arm.append((add(elbow, mul(fd, d)), fa, fv, ru, rv, fore_w(side, d / fl)))
            arm.append((wrist, fa, fv, ref[0], ref[1], w((wr_, 1.0)), hand_ring(side, 0.0, *ref, sides=144)))
            arm.append((add(wrist, mul(fd, lip_m)), fa, fv, ref[0], ref[1], w((ha_, 1.0)), hand_ring(side, HAND_LIP, *ref, sides=144)))
            per += [1, 1, 2, 1]
            vpos += [(7 + 2 * (d - 0.12) / 0.14) / 9 for d, _ in rings_b] + [1.0 - 2 * lip_m / 0.14 / 9, 1.0]
        # (bare: 144 sides only from the last forearm ring on, where the arm is fitted round the hand; 24 up to it)
        loft(arm, "skin", sides=24 if bare else 12, per=per, vpos=vpos, cap_end=not bare,
             hi_sides=144 if bare else None, hi_from=len(arm) - 2 if bare else None,
             weigh=elbow_weights(side, elbow, fd, fl))
        # A leather bracer over the forearm's lower half (its straps show how the forearm turns),
        # ending at the wrist in a flared lip over the base of the hand. The arm meets make_hand_rig.py's
        # hand at its wrist: the wrist's ring holds the hand's wrist with a few millimetres to spare,
        # and the lip, turning with the hand, the base of the palm as it widens. Near the wrist the
        # rings are at least an athletic build's (the hand is the same for every build), a little
        # fuller through the forearm than the wrist itself, where the hand's end inside the arm swings
        # out as the wrist bends. Each ring but the lip turns with one joint (fore_w: the twist
        # joints are at these rings; the wrist joint), so that none thins as the forearm turns. Its
        # texture runs along it by length: the straps behind the wrist, the rim at the end.
        lip = 0.007
        ring_u, ring_v = max(0.036 * wm, 0.037), max(0.027 * wm, 0.0295)
        brac = [0.13, 0.19, 0.225, fl, fl + lip]
        if not bare:
            loft([
                (add(elbow, mul(fd, 0.13)), fa, fv, 0.049 * fm, 0.043 * fm, fore_w(side, 0.13 / fl)),
                (add(elbow, mul(fd, 0.19)), fa, fv, max(0.041 * wm, 0.040), max(0.033 * wm, 0.0335),
                 fore_w(side, 0.19 / fl)),
                (add(elbow, mul(fd, 0.225)), fa, fv, max(0.0385 * wm, 0.039), max(0.030 * wm, 0.0325),
                 fore_w(side, 0.225 / fl)),
                (wrist, fa, fv, ring_u, ring_v, w((wr_, 1.0))),
                (add(wrist, mul(fd, lip)), fa, fv, ring_u + 0.0025, ring_v + 0.0025, w((ha_, 1.0))),
            ], "bracer", sides=12, vpos=[(b - brac[0]) / (brac[-1] - brac[0]) for b in brac])

        hip = joints[index["thigh_" + side]][2]
        knee = joints[index["calf_" + side]][2]
        ankle = joints[index["foot_" + side]][2]
        thigh = bases["thigh_" + side]
        calf = bases["calf_" + side]
        # Sturdy legs, as Quake's models have (u front to back, v across: the thighs just clear
        # each other).
        leg_r = ([(0.100 * torso, 0.088 * torso), (0.090 * torso, 0.080 * torso), (0.064, 0.062),
                  (0.066 * torso, 0.060 * torso), (0.047, 0.046)] if shape is None else shape["leg"])
        loft([
            (add(hip, (0.0, 0.0, 0.03)), thigh[2], thigh[1], leg_r[0][0], leg_r[0][1], w(("thigh_" + side, 1.0))),
            (add(hip, (0.0, 0.0, -0.18)), thigh[2], thigh[1], leg_r[1][0], leg_r[1][1], w(("thigh_" + side, 1.0))),
            (knee, thigh[2], thigh[1], leg_r[2][0], leg_r[2][1], w(("thigh_" + side, 0.5), ("calf_" + side, 0.5))),
            (add(knee, (0.0, 0.0, -0.15)), calf[2], calf[1], leg_r[3][0], leg_r[3][1], w(("calf_" + side, 1.0))),
            (add(ankle, (0.0, 0.0, 0.04)), calf[2], calf[1], leg_r[4][0], leg_r[4][1],
             w(("calf_" + side, 0.5), ("foot_" + side, 0.5))),
        ], "cloth", sides=12, per=[1, KNEE_ABOVE, KNEE_BELOW, 1], weigh=knee_weights(side, knee))
        # The ranger's tall boots: a shaft over the calf, from the ankle to below the knee, flared at
        # its top.
        sh_r = ([(0.060, 0.057), (0.062 * torso, 0.059 * torso), (0.075 * torso, 0.069 * torso),
                 (0.081 * torso, 0.075 * torso)] if shape is None else shape["shaft"])
        loft([
            (add(ankle, (0.0, 0.0, 0.01)), calf[2], calf[1], sh_r[0][0], sh_r[0][1],
             w(("calf_" + side, 0.4), ("foot_" + side, 0.6))),
            (add(ankle, (0.0, 0.0, 0.12)), calf[2], calf[1], sh_r[1][0], sh_r[1][1], w(("calf_" + side, 1.0))),
            (add(knee, (0.0, 0.0, -0.13)), calf[2], calf[1], sh_r[2][0], sh_r[2][1], w(("calf_" + side, 1.0))),
            (add(knee, (0.0, 0.0, -0.09)), calf[2], calf[1], sh_r[3][0], sh_r[3][1], w(("calf_" + side, 1.0))),
        ], "shaft", cap_start=False, cap_end=False, sides=12)
        # Foot: rings along x (u up, v left), squarer than ellipses (a boot's flat sole and upright sides): the heel,
        # the instep, the ball of the foot, a rounded toe cap. A shape's foot is scaled about the ankle's line and
        # the ground (smaller feet).
        Z = (0.0, 0.0, 1.0)
        fs = 1.0 if shape is None else shape["foot"]
        loft([((-0.02 + (x + 0.02) * fs if fs != 1.0 else x, 0.09 * sy, z * fs), Z, Y, ru * fs, rv * fs,
               w(("foot_" + side, 1.0))) for x, z, ru, rv in (
            (-0.075, 0.05, 0.045, 0.042), (-0.062, 0.055, 0.055, 0.05), (0.03, 0.05, 0.05, 0.056),
            (0.12, 0.036, 0.036, 0.052), (0.17, 0.03, 0.028, 0.045), (0.19, 0.027, 0.02, 0.03))], "boots", sides=10,
            power=2.6)

    # The neck's skirt (neckgap, his note 2026-12-03: "Player neck geometry seems to have some gaps in some positions"):
    # the neck carried on down into the torso, from its bottom ring (the neck's, the same vertices) to a ring 8 cm
    # lower held by the chest, so that a neck bent off the chest (climbing, leaning, looking about) stretches it instead
    # of lifting its open bottom off the torso's top: the wall showed through that slit from behind and below (the cap
    # and the inside of the neck face away from such a view). Hidden inside the torso with the neck straight, and in the
    # eye views (the neck collapsed to the base of the neck: a cone under the torso's top). The neck's bottom row of
    # texels (its skin), and last of the mesh, so that every other vertex keeps its index (vrbody_neck_test.py).
    loft([
        ((-0.01, 0.0, 1.39), X, Y, nu, nv, w(("chest", 1.0))),
        ((-0.01, 0.0, 1.47), X, Y, nu, nv, w(("neck", 1.0))),
    ], "head", cap_start=False, cap_end=False, sides=10, vrange=(0.0, 0.0))


# ----------------------------------------------------------------------------
# Output


def fmt(v):
    return " ".join("%.6f" % c for c in v)


def write_md5mesh(path):
    weights = []  # (joint, bias, local position)
    vert_lines = []
    for i, (pos, ws, st) in enumerate(verts):
        start = len(weights)
        total = sum(b for _, b in ws)
        for j, b in ws:
            jp = joints[j][2]
            local = to_local(bases[joints[j][0]], sub(pos, jp))
            weights.append((j, b / total, mul(local, UNITS)))
        vert_lines.append("\tvert %d ( %.6f %.6f ) %d %d" % (i, st[0], st[1], start, len(ws)))

    with open(path, "w", newline="\n") as f:
        f.write("MD5Version 10\ncommandline \"Misc/quakevr/make_vrbody.py\"\n\n")
        f.write("numJoints %d\nnumMeshes 1\n\njoints {\n" % len(joints))
        for name, parent, pos in joints:
            f.write("\t\"%s\"\t%d ( %s ) ( %s )\n" % (name, parent, fmt(mul(pos, UNITS)), fmt(quat_from_basis(bases[name]))))
        f.write("}\n\nmesh {\n\tshader \"vrbody\"\n\n")
        f.write("\tnumverts %d\n%s\n\n" % (len(verts), "\n".join(vert_lines)))
        f.write("\tnumtris %d\n" % len(tris))
        for i, t in enumerate(tris):
            f.write("\ttri %d %d %d %d\n" % (i, t[0], t[1], t[2]))
        f.write("\n\tnumweights %d\n" % len(weights))
        for i, (j, b, p) in enumerate(weights):
            f.write("\tweight %d %d %.6f ( %s )\n" % (i, j, b, fmt(p)))
        f.write("}\n")


def write_md5anim(path):
    # One frame holding the bind pose. Ironwail reads only the animated components, so every
    # component is animated.
    lines = []
    for name, parent, pos in joints:
        if parent < 0:
            lp, lq = mul(pos, UNITS), quat_from_basis(bases[name])
        else:
            pname, _, ppos = joints[parent]
            lp = mul(to_local(bases[pname], sub(pos, ppos)), UNITS)
            lq = quat_from_basis(mat_mul_basis(bases[pname], bases[name]))
        lines.append((lp, lq))

    mins = [min(v[0][k] for v in verts) * UNITS for k in range(3)]
    maxs = [max(v[0][k] for v in verts) * UNITS for k in range(3)]
    with open(path, "w", newline="\n") as f:
        f.write("MD5Version 10\ncommandline \"Misc/quakevr/make_vrbody.py\"\n\n")
        f.write("numFrames 1\nnumJoints %d\nframeRate 24\nnumAnimatedComponents %d\n\n" % (len(joints), 6 * len(joints)))
        f.write("hierarchy {\n")
        for i, (name, parent, _) in enumerate(joints):
            f.write("\t\"%s\"\t%d 63 %d\n" % (name, parent, 6 * i))
        f.write("}\n\nbounds {\n\t( %s ) ( %s )\n}\n\nbaseframe {\n" % (fmt(mins), fmt(maxs)))
        for lp, lq in lines:
            f.write("\t( %s ) ( %s )\n" % (fmt(lp), fmt(lq)))
        f.write("}\n\nframe 0 {\n")
        for lp, lq in lines:
            f.write("\t%s %s\n" % (fmt(lp), fmt(lq)))
        f.write("}\n")


# The skins, painted texel by texel in Quake's palette (every texel one of its colours, never a fullbright one): the
# ranger's clothes (progs/player.mdl's skin: his arms 116-123, the olive vest 19-27, red-brown camouflage trousers
# 97-104, olive thigh pads, dark brown belt, boots and bracers 171-174), the worn armour in the armour's colours
# (progs/armor.mdl's skins). Each block is painted as it is wrapped round the body
# (loft(): u round the ring from its first axis, v along the loft), with the light from above painted in as Quake's
# skins have it: folds and quilting lit on their upper side, seams, stitches and the shadows where parts meet.

SKIN_SIZE = 512
SKIN_HEIGHT = 2048  # long arm unwrap: near the hand's texel density in both directions
PALETTE = [tuple(int(c) for c in p) for p in palette()]

SKIN = [116, 117, 118, 119, 120, 121, 122, 123]             # the arms (and the face), dark to light
HAIR = [0, 16, 17, 18, 19, 97]
LEATHER = [16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27]  # the olive vest
CLOTH = [96, 97, 98, 99, 100, 101, 102, 103, 104]            # the red-brown trousers
BROWN = [0, 175, 174, 173, 114, 172, 171, 170]               # dark leather: belt, boots, bracers
METAL = [2, 4, 6, 8, 10, 12]                                 # buckles, rivets

# The armour's colours (progs/armor.mdl's skins 0-2): green, yellow, red, dark to light.
ARMOR_RAMPS = {
    1: [189, 188, 187, 186, 185, 184, 183, 182, 181, 180],
    2: [207, 206, 205, 204, 203, 202, 201, 200, 199, 198],
    3: [67, 69, 70, 71, 72, 73, 74, 76, 77, 79],
}


def h01(x, y, seed=0):
    """A hash of integer (x, y) in 0..1."""
    n = (x * 374761393 + y * 668265263 + seed * 2147483647) & 0xFFFFFFFF
    n = ((n ^ (n >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((n ^ (n >> 16)) & 0xFFFF) / 65535.0


def vnoise(x, y, seed=0):
    """Smooth value noise (a lattice of hashes, smoothly blended)."""
    xi, yi = math.floor(x), math.floor(y)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b = h01(xi, yi, seed), h01(xi + 1, yi, seed)
    c, d = h01(xi, yi + 1, seed), h01(xi + 1, yi + 1, seed)
    return (a + (b - a) * fx) * (1 - fy) + (c + (d - c) * fx) * fy


def pick(ramp, x, dither):
    """The ramp's index at x (0 dark .. 1 light), dithered: `dither` (0..1, per texel) nudges it a step."""
    f = max(0.0, min(1.0, x)) * (len(ramp) - 1)
    k = int(f)
    k += 1 if dither < f - k else 0
    return ramp[max(0, min(len(ramp) - 1, k))]


def block_uv(block, s, t):
    u0, v0, u1, v1 = BLOCKS[block]
    return (s - u0 - PAD) / (u1 - u0 - 2 * PAD), (t - v0 - PAD) / (v1 - v0 - 2 * PAD)


def camo(s, t):
    """The trousers' camouflage: -1 (dark) .. 1 (light) blotches, in whole-skin coordinates."""
    n = (math.sin(s * 41.0 + 1.3 * math.sin(t * 29.0)) + math.sin(t * 37.0 + 1.7 * math.sin(s * 23.0)) +
         0.6 * math.sin((s + t) * 67.0))
    return n / 2.6


def around(bu, at):
    """How far round the ring (0 .. 0.5) bu is from `at`."""
    d = abs(bu - at) % 1.0
    return min(d, 1.0 - d)


def arm_texel(bu, bv, d, s, t):
    # u: 0 the back of the upper arm (the elbow's side), 0.5 its front; v: the shoulder (0) to the wrist (1), the elbow
    # at 5/9. Muscles lit where they bulge (the deltoid, biceps and triceps, the forearm's top), shadowed between
    # them and in the elbow's crook.
    x = 0.52 + 0.08 * (vnoise(s * 60, t * 60, 3) - 0.5)
    if bv < 0.12:
        x += 0.12 * (1 - bv / 0.12)                                  # the shoulder's cap
    if bv < 0.5:
        k = math.sin(math.pi * bv / 0.5)
        x += 0.1 * k * (1 - around(bu, 0.5) * 4) if around(bu, 0.5) < 0.25 else 0.0  # biceps
        x += 0.08 * k * (1 - around(bu, 0.0) * 4) if around(bu, 0.0) < 0.25 else 0.0  # triceps
        x -= 0.1 * k if abs(around(bu, 0.25) - 0.0) < 0.03 or around(bu, 0.75) < 0.03 else 0.0
    if 0.5 < bv < 0.62:
        e = 1 - abs(bv - 0.556) / 0.06
        if around(bu, 0.5) < 0.15:
            x -= 0.25 * e                                            # the crook of the elbow
        elif around(bu, 0.0) < 0.1:
            x += 0.12 * e                                            # the elbow's point
    if bv > 0.62:
        x += 0.08 * (1 - around(bu, 0.25) * 4) if around(bu, 0.25) < 0.25 else 0.0  # the forearm's top
    return pick(SKIN, x, d)


def head_texel(bu, bv, d, s, t):
    # u: 0 the face's middle (forward), v: the base of the neck (0) to the crown (1): the jaw at 0.5, the eyes 0.75.
    f = around(bu, 0.0)
    if bv > 0.86 or (bv > 0.62 and f > 0.2) or (bv > 0.8 and f > 0.12):
        return pick(HAIR, 0.45 + 0.35 * vnoise(s * 90, t * 30, 5) - (0.25 if bv < 0.7 else 0.0), d)  # short hair
    x = 0.5 + 0.06 * (vnoise(s * 60, t * 60, 4) - 0.5)
    if bv < 0.4:
        x -= 0.12 * (1 - bv / 0.4) + (0.1 if f < 0.08 and bv > 0.3 else 0.0)  # the neck, the shadow under the jaw
    if f < 0.16:
        if 0.73 < bv < 0.77 and 0.03 < f < 0.062:
            return SKIN[0] if 0.04 < f < 0.055 else SKIN[1]          # the eyes, deep set
        if 0.78 <= bv < 0.81 and 0.015 < f < 0.08:
            return HAIR[1]                                           # the brows
        if 0.6 < bv < 0.72 and f < 0.018:
            x += 0.15                                                # the nose's ridge
        if 0.59 < bv < 0.61 and f < 0.035:
            return SKIN[1]                                           # the mouth
        if 0.46 < bv < 0.6 and f > 0.02:
            x -= 0.1 * vnoise(s * 200, t * 200, 6)                   # stubble on the jaw
    return pick(SKIN, x, d)


def vest_texel(bu, bv, d, s, t):
    """The torso block without armour: the top of the trousers, the belt, the pullover vest, the collar."""
    front = around(bu, 0.0)
    if bv < 0.1:
        return trousers_texel(d, s, t)
    if bv < 0.2:  # the belt, its buckle in front, stitched along both edges
        if front < 0.045:
            if front < 0.03 and 0.125 < bv < 0.175:
                edge = front > 0.022 or bv < 0.133 or bv > 0.167
                return pick(METAL, 0.85 if edge and bv > 0.15 else 0.55 if edge else 0.15, d)  # the buckle's frame
            return pick(BROWN, 0.45, d)
        if bv < 0.112 or bv > 0.188:
            return BROWN[1]
        if (bv < 0.122 or bv > 0.178) and int(bu * 180) % 2 == 0:
            return BROWN[5]                                          # stitches
        if 0.24 < bu < 0.27 or 0.73 < bu < 0.76:
            return pick(BROWN, 0.25, d)                              # belt loops
        return pick(BROWN, 0.4 + 0.2 * (bv - 0.1) / 0.1 + 0.12 * (vnoise(s * 80, t * 40, 7) - 0.5), d)
    if bv > 0.9:  # the collar, rolled: lit along its top
        return pick(BROWN, 0.75 if bv > 0.95 else 0.45 if bv > 0.92 else 0.2, d)
    # A pullover with a dipped throat and a loose hem. The UV seam runs down
    # the sternum, so measure folds around the ring instead of shading each half.
    bu = min(1., max(0., bu))
    front = min(bu, 1. - bu)
    x = min(front, .5 - front)
    back = front > .25

    def ridge(a, width):
        return math.exp(-(a / width) ** 2)

    # Use a 240 by 120 grid for the cloth grain so the elongated atlas keeps chunky texels.
    u = (min(239, int(bu * 240)) + .5) / 240
    v = (int(bv * 120) + .5) / 120
    grain = h01(round(u * 240) % 240, round(v * 120), 4)
    wear = .12 * (vnoise(u * 74, v * 50, 5) - .5) + .075 * (grain - .5)
    trim = (0, 174, 173, 172, 171, 170)  # stay outside the shirt and trouser dye ramps
    neck = .915 - (.055 if back else .125) * max(0., 1 - (x / .104)**2)
    hem = .234 + .064 * ridge(x, .12)
    if v < hem - .01 or v > neck + .01:
        # Ribbed, dark brown undershirt visible above the belt and at the neck.
        shade = .25 + .16 * (int(u * 112) % 2) - .18 * ridge(v - hem, .025)
        return pick(trim, shade + wear, d)
    if v > neck - .012:
        return pick(trim, .58 if v < neck else .12, d)

    side = .25 - x
    armhole = side - .125 * math.sqrt(max(0., (v - .51) / .39))
    if armhole < .008:
        if armhole < -.016:
            return pick(trim, .25 + .22 * ridge(armhole + .04, .02) + wear, d)
        return pick(trim, .68 if -.011 < armhole < -.004 else .08, d)

    # Painted light on the shoulders, with a shadow under the arm openings.
    shade = .49 + .19 * (v - .5) - .34 * (x / .25) ** 2 + wear
    shade += .10 * ridge(x - .084, .065) * ridge(v - .79, .12)
    shade -= .24 * ridge(armhole, .035)
    shade += .10 * ridge(v - neck + .033, .018)
    shade += .11 * ridge(v - hem - .034, .023) - .31 * ridge(v - hem, .015)
    # Broad creases pulled from the armholes, fading out towards the sides.
    def fold(y, width):
        return ridge(v - y - width * 1.4, width * 1.65) * .63 - ridge(v - y, width)

    if back:
        shade += .18 * fold(.66 - .8*x, .032) + .12 * fold(.40 + .5*x, .024)
        shade -= .10 * ridge(x, .042)
    else:
        shade += .26 * fold(.50 + .026*ridge(x, .037) - .52*x, .024)
        shade += .16 * fold(.436 - .56*x, .015) * ridge(x - .062, .069)
        shade += .15 * fold(.57 + .48*x, .018) * ridge(x, .08)
        shade += .10 * ridge(x - .044, .044) * ridge(v - .38, .08)
        # Two short weathered hide tabs across a shallow notch.
        if x < .022 and v > .617 + 8*x:
            shade -= .38
        for y in (.655, .74):
            dy = v - y + .009 * ridge(x, .025)
            shade += .23 * fold(y + .23*x, .014) * ridge(x, .063)
            if x < .031 and abs(dy) < .020:
                if abs(dy) > .013 or x > .026:
                    return trim[1]
                return pick(trim, .56 + dy * 16 + wear, d)
    return pick(LEATHER, shade, grain)


def armor_texel(bu, bv, armor, d, s, t):
    """The armour's colour at (bu, bv) of the torso block, or None where it leaves the torso bare
    (the belt at the bottom, the collar at the top): five overlapping lames, each lit along its rolled
    lower edge and shadowed under the lame above, riveted at their ends; a strap under each arm."""
    if bv < 0.2 or bv > 0.9:
        return None
    ramp = ARMOR_RAMPS[armor]
    front = around(bu, 0.0)
    if around(bu, 0.25) < 0.018 or around(bu, 0.75) < 0.018:  # the side straps
        if abs(((bv - 0.2) * 5 / 0.7) % 1.0 - 0.5) < 0.18:
            return pick(METAL, 0.6, d) if around(bu, 0.25) < 0.008 or around(bu, 0.75) < 0.008 else pick(BROWN, 0.5, d)
        return pick(BROWN, 0.3, d)
    lame = (bv - 0.2) / 0.7 * 5.0
    within = lame - int(lame)  # 0 the lame's lower edge .. 1 its top
    if front < 0.012:
        return pick(ramp, 0.08, d)  # the closure at the front
    if within < 0.05:
        return pick(ramp, 0.0, d)   # the gap under the edge
    if within < 0.13:
        x = 0.95 if within < 0.09 else 0.75  # the rolled edge, catching the light
    elif within > 0.86:
        x = 0.18 + 0.1 * (within < 0.93)     # in the shadow of the lame above
    else:
        x = 0.62 - 0.25 * (within - 0.13) / 0.73
    # Rivets near each lame's top, either side of the front closure and by the side straps: a highlight above, a
    # shadow below.
    for c in (0.035, 0.2, 0.3, 0.465):
        for side in (c, 1.0 - c):
            du = abs(bu - side) * 128
            dv = (within - 0.72) * 128 * 0.7 / 5
            if du * du + dv * dv < 1.6:
                return pick(ramp, 1.0 if dv > 0.2 else 0.05 if dv < -0.4 else 0.7, d)
    # Scratches and chipped paint.
    if vnoise(s * 30, t * 30, 9) > 0.78 and h01(int(s * SKIN_SIZE), int(t * SKIN_SIZE), 10) > 0.6:
        x += 0.3
    x += 0.12 * (vnoise(s * 50, t * 50, 11) - 0.5)
    return pick(ramp, x, d)


def trousers_texel(d, s, t):
    c = camo(s, t)
    x = 0.2 if c < -0.35 else 0.75 if c > 0.4 else 0.45
    x += 0.1 * (vnoise(s * 70, t * 70, 12) - 0.5)
    return pick(CLOTH, x, d)


def legs_texel(bu, bv, d, s, t):
    """Worn red canvas, with ribbed padding on the thigh and a flap pocket behind."""
    u = min(1., max(0., bu))
    front = min(u, 1 - u)
    back = .5 - front
    side = abs(front - .25)
    # Sample the fabric around the leg so the grain meets across the front UV seam.
    angle = u * math.tau
    weave = vnoise(5 * math.sin(angle), bv * 62 + 5 * math.cos(angle), 18)
    grain = .09 * (d - .5) + .15 * (weave - .5)
    trim = (0, 174, 173, 172, 171, 170)

    # Three padded ribs under a continuous bound edge, tapering towards the knee.
    y = bv - .017 * (front / .16)**2
    radius = .141 - .030 * bv
    pad = max(front - radius, (abs(y - .31) - .147) * 1.5)
    pad += .022 * max(0., 1 - abs(y - .31) / .16) * front
    corner = max(0., front - radius + .053) * max(0., abs(y - .31) - .102)
    pad += 15 * corner
    if pad < .012:
        if pad > -.004:
            return pick(trim, .38 if pad < .003 else .11, d)
        k = ((y - .163) * 3 / .294) % 1.
        shade = .20 + .395 * math.sin(math.pi*k)**.7 - .17*k - .23*(front / radius)**3
        shade += .10 * math.exp(-((k - .24)/.11)**2)
        return pick(LEATHER, shade + grain, d)

    # The bindings continue behind the leg.
    for band in (.289, .407):
        dy = abs(bv - band + .012 * math.cos(u * math.tau))
        if dy < .024:
            return pick(trim, .14 if dy > .017 else .50 + grain - dy * 6, d)

    # The rear pocket bows down a little under the flap. A single dull brass snap.
    py = bv + .011 * (back / .132)**2
    pocket = max(back - .127, (.073 - py)*1.55, (py - .227)*1.55)
    pocket += 12 * max(0., back - .087) * max(0., py - .19)
    if pocket < .01:
        flap = py - .142
        if pocket > -.002 or 0 < flap < .012:
            return CLOTH[0]
        if back < .023 and abs(flap + .006) < .027:
            snap = math.hypot(back, (flap + .005)*1.6)
            if snap < .016:
                return pick(trim, .95 if flap < -.006 else .63, d)
            return trim[2]
        light = .43 - .20*(back/.127)**2 + .12*math.cos(34*py)
        if flap < 0:
            light += .15
        return pick(CLOTH, light + grain, d)

    # Folds pull towards the hip and bunch up behind the bent knee and above the boot.
    def fold(line, width):
        q = (bv - line) / width
        return .72 * math.exp(-((q + 1.4) / 1.6)**2) - math.exp(-q*q)

    shade = .31 + grain + .105 * camo(.15 * math.sin(angle), bv) - .14 * (1 - side * 4)**2
    shade += .24 * fold(.15 - .39*front, .014) + .13 * fold(.24 - .51*front, .012)
    shade += .12 * fold(.47 + .20*front, .011)
    shade += .20 * fold(.524 - .14*front, .015)
    shade += .10 * fold(.57 - .06*math.sin(2*math.pi*u), .019)
    shade += .23 * fold(.58 + .024*math.cos(4*math.pi*u), .015)
    shade += .16 * fold(.649 - .14*back, .014)
    shade -= .16 * math.exp(-((bv - .50) / .07)**2) * math.exp(-(back / .14)**2)
    if side < .009:
        shade -= .23
    elif side < .019 and int(bv*96) % 2:
        shade += .12
    return pick(CLOTH, shade, d)


def shaft_texel(bu, bv, d, s, t):
    """The boots' shafts, from the ankle (0) to below the knee (1)."""
    if bv > 0.8:  # the turned-down top, its fold lit
        return pick(BROWN, 0.85 if bv > 0.84 and bv < 0.87 else 0.6 if bv > 0.84 else 0.1, d)
    for sb in (0.3, 0.6):  # two straps round the shaft, buckled on the outside
        if abs(bv - sb) < 0.04:
            if around(bu, 0.25) < 0.03 or around(bu, 0.75) < 0.03:
                return pick(METAL, 0.75 if bv > sb else 0.4, d)
            return pick(BROWN, 0.7 if bv > sb + 0.025 else 0.45, d)
        if abs(bv - sb) < 0.055:
            return BROWN[1]
    if around(bu, 0.5) < 0.008:
        return BROWN[4] if int(bv * 100) % 2 else BROWN[1]           # the back seam, stitched
    x = 0.4 + 0.12 * (vnoise(s * 60, t * 30, 13) - 0.5)
    if bv < 0.22:
        x += 0.22 * math.sin(bu * math.pi * 12 + bv * 30) * (1 - bv / 0.22)  # creases over the ankle
    return pick(BROWN, x, d)


def foot_texel(bu, bv, d, s, t):
    """The feet: u 0 the top of the foot, 0.5 the sole; v the heel (0) to the toe (1)."""
    top = around(bu, 0.0)
    if top > 0.36:
        return BROWN[0] if top > 0.4 else pick(BROWN, 0.5, d)         # the sole, the welt round it
    if top < 0.06 and 0.3 < bv < 0.72:  # laces, crossing
        k = (bv * 30) % 1.0
        if abs(top / 0.06 - k) < 0.25 or abs(top / 0.06 - (1 - k)) < 0.25:
            return pick(BROWN, 0.9, d)
        return BROWN[1]
    x = 0.42 + 0.12 * (vnoise(s * 60, t * 60, 14) - 0.5)
    if bv > 0.78:
        x += 0.18 + 0.2 * (h01(int(s * SKIN_SIZE), int(t * SKIN_SIZE), 15) > 0.85)  # the scuffed toe cap
    if bv < 0.15:
        x -= 0.12
    return pick(BROWN, x - 0.2 * top / 0.36, d)


def bracer_texel(bu, bv, d, s, t):
    """The bracers: a dark rim at each end, stitched; two buckled straps round them; the thumb's side's strap."""
    if bv < 0.1 or bv > 0.9:
        return BROWN[1]
    if bv < 0.14 or bv > 0.86:
        return BROWN[5] if int(bu * 96) % 2 else BROWN[2]
    for sb in (0.38, 0.66):
        if abs(bv - sb) < 0.06:
            if around(bu, 0.5) < 0.04:
                return pick(METAL, 0.8 if bv > sb else 0.45, d)
            return pick(BROWN, 0.72 if bv > sb + 0.03 else 0.5, d)
    x = 0.35 + 0.15 * (vnoise(s * 50, t * 50, 16) - 0.5)
    return pick(BROWN, x, d)


PAINTERS = {
    "skin": arm_texel, "head": head_texel, "cloth": legs_texel, "boots": foot_texel, "shaft": shaft_texel,
    "bracer": bracer_texel,
}


def skin_indices(armor, size=SKIN_SIZE, height=SKIN_HEIGHT):
    """The skin without damage, as palette indices (rows top to bottom)."""
    out = bytearray(size * height)
    for row in range(height):
        for col in range(size):
            s, t = (col + 0.5) / size, (row + 0.5) / height
            block = next(b for b, (u0, v0, u1, v1) in BLOCKS.items() if u0 <= s < u1 and v0 <= t < v1)
            bu, bv = block_uv(block, s, t)
            d = h01(col, row, 1)
            if block == "leather":
                i = (armor_texel(bu, bv, armor, d, s, t) if armor else None)
                if i is None:
                    i = vest_texel(bu, bv, d, s, t)
            else:
                i = PAINTERS[block](bu, bv, d, s, t)
            out[row * size + col] = i
    return out


def write_skin(path, base):
    from PIL import Image
    assert max(base) < 224, "a fullbright colour"
    img = Image.frombytes('P', (SKIN_SIZE, SKIN_HEIGHT), bytes(base))
    img.putpalette(bytes(c for rgb in PALETTE for c in rgb))
    img.convert('RGB').save(path, optimize=True)


def write_placeholder_mdl(path):
    # A single tiny triangle; only its name matters (see the header comment).
    skin_w, skin_h = 8, 8
    data = bytearray(HEADER.pack(b"IDPO", 6, 1.0, 1.0, 1.0, 0.0, 0.0, 0.0,
                                 1.0, 0.0, 0.0, 0.0,
                                 1, skin_w, skin_h, 3, 1, 1, 0, 0,
                                 1.0))
    data += struct.pack("<i", 0) + bytes(skin_w * skin_h)
    for sv in ((0, 0, 0), (0, 4, 0), (0, 0, 4)):
        data += struct.pack("<3i", *sv)
    data += struct.pack("<4i", 1, 0, 1, 2)
    data += struct.pack("<i", 0)
    data += bytes((0, 0, 0, 0)) + bytes((1, 1, 1, 0))
    data += b"vrbody".ljust(16, b"\0")
    for v in ((0, 0, 0), (1, 0, 0), (0, 1, 0)):
        data += bytes((v[0], v[1], v[2], 0))
    with open(path, "wb") as f:
        f.write(data)


def write_bare_inc(path, hu, hv, tint, skin):
    """Quake/vr/vr_bodybare.inc: the bare forearms' constants the engine uses (vr_avatar.cpp, vr_view.cpp), so that
    re-running this after a hand edit cannot leave them stale. Rounded as the engine's hand-copied values were."""
    u0, v0, u1, v1 = BLOCKS["skin"]
    seam_in, seam_out = HAND_WRIST[0] + HAND_LIP + HAND_SEAM_IN, HAND_WRIST[0] + HAND_LIP + HAND_SEAM_OUT
    lines = [
        "// vr_bodybare.inc -- generated by Misc/quakevr/make_vrbody.py; do not edit.",
        "// The bare forearms (vr_body_bracers 0): where the arm meets the jointed hand.",
        "",
        "inline constexpr float handUnit = %.5ff; // HAND_UNIT: metres a hand unit at the default sizes" % HAND_UNIT,
        "inline constexpr float handLip = %.2ff; // HAND_LIP: hand units the forearm runs past the wrist" % HAND_LIP,
        "inline constexpr float wristU = %.4ff; // the wrist ring's semi-axes (bare_wrist): across" % hu,
        "inline constexpr float wristV = %.4ff; // through" % hv,
        "inline constexpr float tint[3] = {%.3ff, %.3ff, %.3ff}; // the hand's clean skin over the arms' skin there" % tuple(tint),
        "inline constexpr float skinPad = %.8ff; // PAD: the skin block's edge pad" % PAD,
        "inline constexpr float skinBlockU = %.3ff; // the skin block's right edge (u)" % u1,
        "inline constexpr float skinBlockV = %.3ff; // the skin block's bottom edge (v)" % v1,
        "// The tint's end along the forearm's skin block (1 the wrist ring): HAND_LIP * HAND_UNIT past the wrist, the",
        "// forearm's last 0.14 m spanning 2 of its 9 rings.",
        "inline constexpr float lipVpos = %.8ff;" % (1.0 - 2 * HAND_LIP * HAND_UNIT / 0.14 / 9),
        "// The wrist's seam (make_vrbody.py HAND_SEAM_*): the look the arm's lip and the hand under it share (the hand's",
        "// clean skin round its wrist, 0..1), and where the jointed hand fades out of it, by its rest pose's x (rig units:",
        "// from handSeamX0, all of it, to handSeamX1, none).",
        "inline constexpr float wristSkin[3] = {%.4ff, %.4ff, %.4ff};" % tuple(skin),
        "inline constexpr float handSeamX0 = %.5ff;" % seam_in,
        "inline constexpr float handSeamX1 = %.5ff;" % seam_out,
        "",
    ]
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(lines))


def armor_colors(source, output):
    """Derive yellow and red from the authored green plates, protecting the shared clothing."""
    import numpy as np
    from PIL import Image
    from pathlib import Path

    source, output = Path(source), Path(output)
    if output.resolve() == source.resolve():
        raise ValueError("Choose a separate output folder to preserve hand-painted variants")
    bare, green = (np.asarray(Image.open(source / f"vrbody_{n:02d}_00.png").convert("RGB")) for n in (0, 1))
    if bare.shape != green.shape:
        raise ValueError("Bare and green skins must use the same dimensions")
    h, w = bare.shape[:2]
    region = np.s_[:h//2, w//2:]  # torso
    plate = green[region]
    changed = np.any(plate != bare[region], axis=2)
    output.mkdir(parents=True, exist_ok=True)
    for n in (2, 3):
        result = green.copy()
        for src, dst in zip(ARMOR_RAMPS[1], ARMOR_RAMPS[n]):
            result[region][changed & np.all(plate == PALETTE[src], axis=2)] = PALETTE[dst]
        Image.fromarray(result).save(output / f"vrbody_{n:02d}_00.png", optimize=True)


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    if sys.argv[1:2] == ["--armor-colors"]:
        if len(sys.argv) != 3:
            sys.exit("Usage: make_vrbody.py --armor-colors <output folder>")
        armor_colors(os.path.join(here, "..", "..", "quakevr", "progs"), sys.argv[2])
        return
    inc_only = "--inc-only" in sys.argv  # only Quake/vr/vr_bodybare.inc (after a hand edit: the meshes as they are)
    argv = [a for a in sys.argv[1:] if a != "--inc-only"]
    out = argv[0] if argv else os.path.join(here, "..", "..", "quakevr", "progs")
    if inc_only:
        write_inc(here)
        return
    # The files edited in Blender since this wrote them are not overwritten (genguard.py: --keep-edited, --force).
    guard = genguard.Guard("make_vrbody.py", [os.path.join(out, "vrbody_%02d_00.png" % n) for n in range(4)] +
                           [os.path.join(out, "vrbody" + suffix + bare + ext) for suffix, _, _ in BUILDS
                            for bare in ("", "_bare") for ext in (".md5mesh", ".md5anim", ".mdl")])
    for armor in range(4):
        path = os.path.join(out, "vrbody_%02d_00.png" % armor)
        if os.path.abspath(path) not in guard.kept:
            write_skin(path, skin_indices(armor))
    for suffix, muscle, shape in BUILDS:
        for bare in (False, True):  # with the bracers; bare forearms (vr_body_bracers 0)
            build_mesh(muscle, bare, shape)
            name = "vrbody" + suffix + ("_bare" if bare else "")
            write_md5mesh(os.path.join(out, name + ".md5mesh"))
            write_md5anim(os.path.join(out, name + ".md5anim"))
            write_placeholder_mdl(os.path.join(out, name + ".mdl"))
            print("%s: %d joints, %d vertices, %d triangles" % (name, len(joints), len(verts), len(tris)))
    guard.finish()
    write_inc(here)
    print("-> " + os.path.normpath(out))


def write_inc(here):
    hu, hv = bare_wrist()
    tint, skin = wrist_tint(os.path.join(here, "..", "..", "quakevr", "progs"))
    write_bare_inc(os.path.join(here, "..", "..", "Quake", "vr", "vr_bodybare.inc"), hu, hv, tint, skin)
    print("bare wrist %.4f %.4f, wrist tint %.3f %.3f %.3f, skin %.3f %.3f %.3f -> Quake/vr/vr_bodybare.inc" %
          ((hu, hv) + tint + skin))


if __name__ == "__main__":
    main()
