# ogre_stand.py -- the armed ogre's stand (progs/vrogre.mdl, make_vrgrunt.py) and its rig's bones (make_rig2.py `ogre`):
# id's ogre stands bent round his chainsaw, his trunk turned 38 degrees to his right, one leg a stride ahead, his right
# arm out to the side. An armed humanoid's first frame is its rest: every pose and every key is a turn from it, so it has to
# be neutral (AD's crossbow knight's was made so too: archive/ROUND26.md "xbowneutral").
#
# The skeleton below is authored on ogre.mdl's own first frame and its weights made there by make_rig2.build; `neutral`
# carries the bones to the stand (the trunk square, still hunched, the arms hanging, the feet a little apart), and
# `frames` the vertices of his stand's nine frames with them, by those weights. His other frames are id's.

import math
import struct

import numpy as np
from rig2_necks import NECKS  # noqa: E402

STAND = 9  # (his stand's frames, the model's first)

# Turned so his chest is square (each trunk region's best left/right mirror plane: chest and spine 37-40, head 19-22).
TRUNK_YAW = 38.0
HEAD_YAW = 21.0

# Where the bones go (model units and directions, the right side; the left its mirror).
UPPERARM = (0.10, 0.30, -0.95)
FOREARM = (0.50, 0.06, -0.86)
HAND = (0.42, -0.10, -0.90)
ANKLE_X = (4.5, -4.5)  # (left, right: a little stride, the weight between)
ANKLE_Y = 9.6
FOOT_OUT = 14.0  # (the toes out, degrees)

_SPLAY = dict(fwd=(1, 0, 0), side=(0, 1, 0))

SKELETON = [
    dict(name='pelvis', parent=None, joint='root', pivot=(0.4, 0.4, 3.5), end=(0.8, 0.0, 8.5)),
    dict(name='spine', parent='pelvis', joint='ball', pivot=(0.8, 0.0, 8.5), end=(1.6, -1.8, 14.5), blend=3.0,
         radius=16.0, sx=(-20, 35), sy=(-20, 20), tw=(-30, 30), **_SPLAY),
    dict(name='chest', parent='spine', joint='ball', pivot=(1.6, -1.8, 14.5), end=(4.5, -4.2, 25.5), blend=3.0,
         radius=16.0, sx=(-20, 30), sy=(-20, 20), tw=(-35, 35), **_SPLAY),
    dict(name='neck', parent='chest', joint='ball', pivot=(5.0, -4.6, 26.0), end=(8.0, -5.9, 29.0), blend=1.5,
         radius=8.0, sx=(-25, 30), sy=(-20, 20), tw=(-35, 35), **_SPLAY),
    dict(name='head', parent='neck', joint='ball', pivot=(8.0, -5.9, 29.0), end=(10.5, -7.5, 37.0), blend=1.2,
         radius=8.0, sx=(-25, 15), sy=(-20, 20), tw=(-25, 25), **_SPLAY),
    dict(name='clavicle_l', parent='chest', joint='ball', pivot=(5.2, -1.0, 23.5), end=(9.6, 7.6, 23.8), blend=2.5,
         radius=8.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 35), sy=(-15, 35), tw=(-65, 45)),
    dict(name='upperarm_l', parent='clavicle_l', joint='ball', pivot=(9.6, 7.6, 23.8), end=(12.2, 14.6, 13.8),
         blend=4.0, radius=9.0, neutral=(0, 0.17, -1), sx=(-60, 80), sy=(-30, 70), tw=(-40, 40), **_SPLAY),
    dict(name='forearm_l', parent='upperarm_l', joint='hinge', pivot=(12.2, 14.6, 13.8), end=(20.8, 16.2, 4.2),
         blend=2.2, radius=6.0, range=(0, 140)),
    dict(name='hand_l', parent='forearm_l', joint='ball', pivot=(20.8, 16.2, 4.2), end=(27.8, 18.0, 1.4),
         blend=1.0, radius=5.0, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-35, 35), sy=(-35, 35), tw=(-35, 35)),
    dict(name='clavicle_r', parent='chest', joint='ball', pivot=(2.6, -6.2, 23.5), end=(-2.8, -13.4, 23.8), blend=2.5,
         radius=8.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 35), sy=(-15, 35), tw=(-45, 65)),
    dict(name='upperarm_r', parent='clavicle_r', joint='ball', pivot=(-2.8, -13.4, 23.8), end=(-14.4, -14.8, 17.2),
         blend=4.0, radius=9.0, neutral=(0, -0.17, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-60, 80), sy=(-30, 70),
         tw=(-40, 40)),
    dict(name='forearm_r', parent='upperarm_r', joint='hinge', pivot=(-14.4, -14.8, 17.2), end=(-24.6, -16.5, 8.8),
         blend=2.2, radius=6.0, range=(0, 140)),
    dict(name='hand_r', parent='forearm_r', joint='ball', pivot=(-24.6, -16.5, 8.8), end=(-30.5, -16.7, 3.4),
         blend=1.0, radius=5.0, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-35, 35), sy=(-35, 35), tw=(-35, 35)),
    dict(name='thigh_l', parent='pelvis', joint='ball', pivot=(5.5, 4.2, 3.0), end=(14.4, 4.4, -7.0), blend=3.2,
         radius=9.0, neutral=(0, 0.08, -1), sx=(-30, 65), sy=(-20, 45), tw=(-30, 30), **_SPLAY),
    dict(name='shin_l', parent='thigh_l', joint='hinge', pivot=(14.4, 5.0, -7.0), end=(13.5, 9.6, -20.0), refine=True,
         blend=2.6, radius=7.0, axis=(0, 1, 0), range=(0, 130)),
    dict(name='foot_l', parent='shin_l', joint='ball', pivot=(13.0, 9.6, -20.0), end=(20.0, 11.0, -23.0), blend=1.4,
         radius=5.0, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-25, 30), sy=(-10, 10), tw=(-12, 12)),
    dict(name='thigh_r', parent='pelvis', joint='ball', pivot=(-4.3, -3.9, 2.4), end=(-4.6, -11.2, -9.0), blend=3.2,
         radius=9.0, neutral=(0, -0.08, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-30, 65), sy=(-20, 45), tw=(-30, 30)),
    dict(name='shin_r', parent='thigh_r', joint='hinge', pivot=(-4.6, -10.4, -9.0), end=(-13.2, -8.0, -20.0), refine=True,
         blend=2.6, radius=7.0, axis=(0, 1, 0), range=(0, 130)),
    dict(name='foot_r', parent='shin_r', joint='ball', pivot=(-13.0, -8.0, -20.0), end=(-8.0, -12.0, -23.0), blend=1.4,
         radius=5.0, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-25, 30), sy=(-10, 10), tw=(-12, 12)),
    dict(name='weapon', parent='hand_r', joint='fixed', pivot=(-28.9, -16.9, 3.0), end=(-44.0, -17.7, -16.0)),
]

GUN = list(range(382, 497))      # (the grenade launcher 382..415, the chainsaw 416..496)
LAUNCHER = range(382, 416)

# The arms' weights, a ring of the mesh at a time from the fist up (his arms hang close to his trunk in his first frame:
# measured by the bones alone, the trunk's and the forearm's reached the upper arm, and a raised arm was torn).
def _rings(s, rings):
    return {v: {n + s if n != 'chest' else n: w for n, w in ws.items()} for vs, ws in rings for v in vs}


_FIST, _WRIST, _FORE = dict(hand_=1.0), dict(hand_=0.45, forearm_=0.55), dict(forearm_=1.0)
ARMS = {
    **_rings('l', [
        ((197, 185, 186, 190, 194, 202, 73, 74, 187, 188, 195, 196, 198, 200, 201), _FIST),
        ((68, 69, 72, 75, 82, 83, 189, 191, 192, 193, 199), _WRIST),
        ((70, 71, 77, 78, 79, 81, 84, 85, 86, 87, 89, 91), _FORE),
        ((76, 80, 88, 90), dict(forearm_=0.7, upperarm_=0.3)),
        ((117, 118, 119, 120, 121, 122, 123, 124), dict(forearm_=0.45, upperarm_=0.55)),
        ((109, 110, 111, 112, 113, 114, 115, 116), dict(upperarm_=1.0)),
        ((92, 94, 96, 99, 100, 102, 104, 106), dict(upperarm_=0.8, clavicle_=0.2)),
        ((93, 95, 97, 98, 101, 103, 105, 107, 108), dict(upperarm_=0.45, clavicle_=0.35, chest=0.2))]),
    **_rings('r', [
        ((379, 366, 369, 370, 381, 272, 274, 371, 373, 374, 375, 376, 377, 378, 380), _FIST),
        ((271, 273, 276, 277, 281, 282, 284, 286, 367, 368, 372), _WRIST),
        ((275, 278, 283, 285, 287, 288, 289, 290, 293), _FORE),
        ((291, 292, 294, 295, 296, 323, 324, 325), dict(forearm_=0.7, upperarm_=0.3)),
        ((315, 320, 321, 326, 327, 328, 329, 330), dict(forearm_=0.25, upperarm_=0.75)),
        ((298, 302, 305, 316, 317, 318, 319, 322), dict(upperarm_=1.0)),
        ((299, 300, 303, 304, 306, 308, 310, 312), dict(upperarm_=0.6, clavicle_=0.3, chest=0.1))])}

# The head's weights and the neck's: his skull sits low between his shoulders, so by the bones alone the chest's thick capsule
# took his jaw, his mouth and his throat and only the brow and the skull turned with a look (ogrehead, his note of
# 2026-12-26). The face, the jaw and the chin are the head's whole; round them rig2_necks.py.
HEAD = {**{v: {'head': 1.0} for v in (155, 166, 184, 349, 167, 358, 165, 154, 161, 168, 353, 359, 160, 354, 169, 157, 163, 350,
                                      356, 159, 352, 177, 164, 172, 357, 361, 178, 158, 351, 173, 362, 171, 360, 179, 180,
                                      363, 175, 174)}, **NECKS['ogre']}

RIG = dict(gun=GUN, weights_fix=ARMS, paint=HEAD, region_fix={v: max(w, key=w.get) for v, w in ARMS.items()}, max_hops=3, weld_gun=False, shoulder_web=15.0,
           # (the soles' ring the feet's: half the shin's, a foot stood on its heel as the leg took its place)
           region_rules=[('foot_l', lambda p, r: p[2] <= -20.0 and r == 'shin_l'),
                         ('foot_r', lambda p, r: p[2] <= -20.0 and r == 'shin_r')],
           region_alpha=dict(hand=4.0, foot=6.0, head=2.0, shin=3.0),
           thick=dict(pelvis=9.0, spine=10.5, chest=10.5, neck=4.5, head=5.5, clavicle=5.0, upperarm=5.0, forearm=4.0,
                      hand=3.0, thigh=6.0, shin=5.0, foot=3.5))


def _unit(v):
    v = np.asarray(v, float)
    return v / max(np.linalg.norm(v), 1e-9)


def _yaw(deg):
    a = math.radians(deg)
    return np.array([[math.cos(a), -math.sin(a), 0.0], [math.sin(a), math.cos(a), 0.0], [0.0, 0.0, 1.0]])


def _swing(a, b):
    """The least turn that carries direction a onto b."""
    a, b = _unit(a), _unit(b)
    v, c = np.cross(a, b), float(a @ b)
    if c < -0.9999:
        p = _unit(np.cross(a, (0, 0, 1) if abs(a[2]) < 0.9 else (1, 0, 0)))
        return 2.0 * np.outer(p, p) - np.eye(3)
    k = np.array([[0, -v[2], v[1]], [v[2], 0, -v[0]], [-v[1], v[0], 0]])
    return np.eye(3) + k + k @ k / (1.0 + c)


def _frame(d, n):
    """A limb's frame: along d, its bend's normal n."""
    d = _unit(d)
    n = _unit(np.asarray(n, float) - d * float(np.dot(n, d)))
    return np.stack([d, n, np.cross(d, n)], axis=1)


def _knee(hip, ankle, a, b, fwd):
    """Two bones' middle joint: bent toward fwd."""
    d = ankle - hip
    L = min(float(np.linalg.norm(d)), (a + b) * 0.999)
    u = _unit(d)
    along = (a * a - b * b + L * L) / (2.0 * L)
    h = math.sqrt(max(a * a - along * along, 0.0))
    f = np.asarray(fwd, float)
    f = _unit(f - u * float(f @ u))
    return hip + u * along + f * h


def neutral(bones):
    """The bones carried to the stand: (each bone's turn, its offset; p -> R p + t), and the bones moved."""
    at = {b['name']: i for i, b in enumerate(bones)}
    piv = {b['name']: np.array(b['pivot'], float) for b in bones}
    end = {b['name']: np.array(b['end'], float) for b in bones}
    R, new = {}, {}

    def child(name, parent, turn):
        R[name] = turn
        new[name] = new[parent] + R[parent] @ (piv[name] - piv[parent])

    trunk, head = _yaw(TRUNK_YAW), _yaw(HEAD_YAW)
    R['pelvis'], new['pelvis'] = trunk, np.array([piv['pelvis'][0], 0.0, piv['pelvis'][2]])
    child('spine', 'pelvis', trunk)
    child('chest', 'spine', trunk)
    # (the lean to one side his turned back leaves: the chest stood up over the pelvis)
    side = float((new['chest'] + trunk @ (end['chest'] - piv['chest']) - new['spine'])[1])
    up = float((end['chest'] - piv['spine'])[2])
    roll = math.atan2(side, up)
    rx = np.array([[1, 0, 0], [0, math.cos(roll), -math.sin(roll)], [0, math.sin(roll), math.cos(roll)]])
    child('spine', 'pelvis', rx @ trunk)
    child('chest', 'spine', rx @ trunk)
    child('neck', 'chest', _yaw(HEAD_YAW * 0.5 + TRUNK_YAW * 0.5))
    child('head', 'neck', head)
    for s, m in (('l', 1.0), ('r', -1.0)):
        arm = [np.array(d) * (1.0, m, 1.0) for d in (UPPERARM, FOREARM, HAND)]
        child('clavicle_' + s, 'chest', R['chest'])
        for name, parent, d in (('upperarm_', 'clavicle_', arm[0]), ('forearm_', 'upperarm_', arm[1]),
                                ('hand_', 'forearm_', arm[2])):
            n, p = name + s, parent + s
            tip = piv['forearm_' + s] if name == 'upperarm_' else piv['hand_' + s] if name == 'forearm_' else end[n]
            was = R[p] @ (tip - piv[n])
            child(n, p, _swing(was, d) @ R[p])
        # the leg: its foot flat where the stand puts it, the knee over the toes
        th, sh, ft = 'thigh_' + s, 'shin_' + s, 'foot_' + s
        child(th, 'pelvis', trunk)
        hip = new[th]
        out = _yaw(m * FOOT_OUT) @ np.array([1.0, 0.0, 0.0])
        ankle = np.array([ANKLE_X[0 if s == 'l' else 1], m * ANKLE_Y, piv[ft][2]])
        a, b = np.linalg.norm(piv[sh] - piv[th]), np.linalg.norm(piv[ft] - piv[sh])
        knee = _knee(hip, ankle, a, b, out)
        bend = np.cross(piv[sh] - piv[th], piv[ft] - piv[sh])
        want = np.cross(knee - hip, ankle - knee)
        R[th] = _frame(knee - hip, want) @ _frame(piv[sh] - piv[th], bend).T
        R[sh], new[sh] = _frame(ankle - knee, want) @ _frame(piv[ft] - piv[sh], bend).T, knee
        toe = end[ft] - piv[ft]
        R[ft] = _yaw(m * FOOT_OUT - math.degrees(math.atan2(toe[1], toe[0])))
        new[ft] = ankle
    child('weapon', 'hand_r', R['hand_r'])
    xf, moved = [], []
    for b in bones:
        n = b['name']
        t = new[n] - R[n] @ piv[n]
        xf.append((R[n], t))
        q = dict(b, pivot=tuple(new[n]), end=tuple(R[n] @ end[n] + t))
        moved.append(q)
    return xf, moved


def carry(verts, weights, bones, xf):
    """The vertices of one frame carried with their bones (the launcher's with the left hand)."""
    at = {b['name']: i for i, b in enumerate(bones)}
    out = np.zeros((len(verts), 3))
    for v, p in enumerate(np.asarray(verts, float)):
        w = [(at['hand_l'], 1.0)] if v in LAUNCHER else weights[v]
        for bo, ww in w:
            out[v] += ww * (xf[bo][0] @ p + xf[bo][1])
    return out


def square(path, source):
    """The armed ogre's model `path` (make_vrgrunt.py: `source`, ogre.mdl, less its weapons' triangles): its first STAND
    frames carried to the neutral stand, each vertex's normal turned with it."""
    import make_rig2
    import mdlgen
    mesh = make_rig2.Mesh(source, set(GUN))
    bones, _, weights = make_rig2.build(mesh, dict(RIG, skeleton=[dict(b) for b in SKELETON]), quiet=True)
    xf, _ = neutral(bones)
    table = np.array(mdlgen.anorms())
    data = bytearray(open(path, 'rb').read())
    head = struct.unpack_from('<4s i 3f 3f f 3f 8i f', data, 0)
    scale, trans = np.array(head[2:5]), np.array(head[5:8])
    nskins, sw, sh, nverts, ntris = head[12:17]
    off = 84 + nskins * (4 + sw * sh) + 12 * nverts + 16 * ntris
    worst = 0.0
    for _ in range(STAND):
        at = off + 28  # (the frame's type, its box, its name)
        raw = np.frombuffer(bytes(data[at:at + 4 * nverts]), np.uint8).reshape(-1, 4)
        old = raw[:, :3] * scale + trans
        new = carry(old, weights, bones, xf)
        q = np.round((new - trans) / scale)
        clipped = np.clip(q, 0, 255)
        drawn = mesh.used
        worst = max(worst, float((np.abs(q - clipped)[drawn] * scale).max()))
        out = np.zeros((nverts, 4), np.uint8)
        out[:, :3] = clipped
        out[:, 3] = raw[:, 3]
        for v in drawn:
            n = sum(ww * (xf[bo][0] @ table[raw[v, 3]]) for bo, ww in weights[v])
            out[v, 3] = int(np.argmax(table @ n))
        lo, hi = out[:, :3].min(0), out[:, :3].max(0)
        struct.pack_into('<4B', data, off + 4, *[int(x) for x in lo], 0)
        struct.pack_into('<4B', data, off + 8, *[int(x) for x in hi], 0)
        data[at:at + 4 * nverts] = out.tobytes()
        off = at + 4 * nverts
    assert worst < 0.5, 'the stand leaves the model\'s box by %.2f units' % worst
    open(path, 'wb').write(data)
    print('%s: its first %d frames the neutral stand (%.2f units clipped at the most)' % (path, STAND, worst))
