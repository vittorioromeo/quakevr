#!/usr/bin/env python3
# make_vrgrunt.py -- the armed monsters' models (QC vr_armedmon.qc's table; docs/vr-port/ARMED_MONSTERS.md):
# Quake VR's own monster models without the gun they carry, one for each armed monster:
#   progs/vrgrunt.mdl     the grunt (quakevr/progs/soldier.mdl)
#   progs/vrenforcer.mdl  the enforcer (quakevr/progs/enforcer.mdl)
#   progs/vrknight.mdl    the knight (quakevr/progs/knight.mdl): no sword
#   progs/vrhknight.mdl   the hell knight (quakevr/progs/hknight.mdl): no sword
#   progs/vrogre.mdl      the ogre (quakevr/progs/ogre.mdl): no chainsaw, no grenade launcher, his stand made neutral
#
# Usage: python Misc/quakevr/make_vrgrunt.py [quakevr progs folder] [model name: vrgrunt, vrenforcer; default all]
#
# The gun is a separate piece of the monster's mesh (its vertices: the same lists as vr_monstermods.cpp's knownSwords
# and make_enemyguns.py). Its triangles are dropped; its vertices stay in every frame, unused by any triangle: the
# numbering, the frames, the skin and the ragdoll rig (vr_ragdoll.cpp) are the monster's, and the gun's line is still
# known in every frame (QC modelvertex: where the monster holds the weapon it carries, a player's weapon drawn as a
# prop, and which way it points).
#
# Adding an armed monster: a row here (its source model, its vertex and triangle counts, its gun's vertices and the
# number of triangles they make), then the rest of ARMED_MONSTERS.md.

import importlib
import os
import struct
import sys

MODELS = {
    'vrgrunt': dict(src='soldier.mdl', counts=(555, 810), gun=list(range(463, 549)), gun_tris=116),
    # the enforcer: its laser rifle dropped, and its backpack (the pack's box and the small tank inside it, two pieces
    # of their own: enfpack, ROUND26) cut out into progs/vrenfpack.mdl, worn as a real backpack (QC vr_wornpack.cpp,
    # agarmor::packRest); the back under it is its own skin's (painted)
    'vrenforcer': dict(src='enforcer.mdl', counts=(479, 924),  # (924, 112: 60 zero-area triangles gone, archive/ROUND24.md)
                       gun=[22, 23, 100] + list(range(400, 431)) + list(range(455, 479)), gun_tris=112,
                       pack=[285] + list(range(287, 352)) + list(range(9, 22)) + list(range(96, 100)) + [101],
                       pack_tris=160, pack_model='vrenfpack'),
    # the knight (vr_agknight): his sword's vertices (vr_monstermods.cpp knownSwords: the blade's small pieces, the
    # handle and the guard) dropped; he holds the player's sword (WID_SWORD) as the armed humanoids hold their weapons
    'vrknight': dict(src='knight.mdl', counts=(655, 697),
                     gun=[334, 335, 336, 363, 364, 365, 524] + list(range(535, 541)) + list(range(557, 649)),
                     gun_tris=None),
    # the hell knight (the death knight, vr_agdknight): his sword's blade and its guard (vr_monstermods.cpp knownSwords:
    # 42.., 332.., 525..) dropped; he holds the player's sword and still casts his fireball volley
    'vrhknight': dict(src='hknight.mdl', counts=(538, 996),  # (996: 4 zero-area triangles gone, archive/ROUND24.md)
                      gun=list(range(42, 59)) + list(range(332, 366)) + list(range(525, 533)), gun_tris=None),
    # the ogre (ogrearmed): his chainsaw (416..) and his grenade launcher (382..415) dropped, his stand made neutral
    # (ogre_stand.py: an armed humanoid's first frame is the rest its poses turn from)
    'vrogre': dict(src='ogre.mdl', counts=(497, 952), gun=list(range(382, 497)), gun_tris=200, stand='ogre_stand'),
}


def make(progs, name, spec):
    data = open(os.path.join(progs, spec['src']), 'rb').read()
    head = list(struct.unpack_from('<4s i 3f 3f f 3f 8i f', data, 0))
    nskins, sw, sh, nverts, ntris = head[12:17]
    assert (nverts, ntris) == spec['counts'], 'not Quake VR\'s %s (%d vertices, %d triangles)' % (spec['src'], nverts,
                                                                                                  ntris)
    off = 84
    for _ in range(nskins):
        assert struct.unpack_from('<i', data, off)[0] == 0, 'a skin group'
        off += 4 + sw * sh
    off += 12 * nverts
    tris = [data[off + 16 * i:off + 16 * (i + 1)] for i in range(ntris)]
    rest = data[off + 16 * ntris:]
    gun = set(spec['gun'])
    kept = [t for t in tris if not any(v in gun for v in struct.unpack('<4i', t)[1:])]
    assert spec['gun_tris'] is None or len(tris) - len(kept) == spec['gun_tris'], \
        'the gun has %d triangles, not %d' % (len(tris) - len(kept), spec['gun_tris'])
    gunTris = len(tris) - len(kept)
    pack = set(spec.get('pack', []))
    packTris = [t for t in kept if any(v in pack for v in struct.unpack('<4i', t)[1:])]
    if pack:
        assert len(packTris) == spec['pack_tris'], 'the pack has %d triangles, not %d' % (len(packTris), spec['pack_tris'])
        assert all(all(v in pack for v in struct.unpack('<4i', t)[1:]) for t in packTris), 'the pack is not a piece'
        kept = [t for t in kept if t not in packTris]
        makePack(progs, spec['pack_model'], data, head, off, sorted(pack), packTris)
    head[16] = len(kept)
    out = struct.pack('<4s i 3f 3f f 3f 8i f', *head) + data[84:off] + b''.join(kept) + rest
    path = os.path.join(progs, name + '.mdl')
    open(path, 'wb').write(out)
    print('%s: %d vertices, %d triangles (the gun\'s %d, the pack\'s %d dropped), %d bytes' %
          (path, nverts, len(kept), gunTris, len(packTris), len(out)))
    if spec.get('stand'):
        importlib.import_module(spec['stand']).square(path, os.path.join(progs, spec['src']))


def makePack(progs, name, data, head, triOff, verts, tris):
    """A piece cut out of the model into a model of its own (the enforcer's backpack): its vertices where they are in
    the model's first frame (its rest pose: agarmor's shells read it), less their origin: the middle of their box across
    and their lowest point (an item's origin, as progs/backpack.mdl's), its skin and texture coordinates the model's.
    One frame. Prints its origin in the model and its box round that origin (vr_agarmor.cpp's enfPack constants)."""
    nskins, sw, sh, nverts = head[12:16]
    scale, trans = head[2:5], head[5:8]
    stOff = 84 + nskins * (4 + sw * sh)
    frameOff = triOff + 16 * head[16]
    assert struct.unpack_from('<i', data, frameOff)[0] == 0, 'its first frame is a group'
    posesOff = frameOff + 4 + 8 + 16
    pos, nrm = {}, {}
    for v in verts:
        x, y, z, n = struct.unpack_from('<4B', data, posesOff + 4 * v)
        pos[v] = (x * scale[0] + trans[0], y * scale[1] + trans[1], z * scale[2] + trans[2])
        nrm[v] = n
    lo = [min(pos[v][k] for v in verts) for k in range(3)]
    hi = [max(pos[v][k] for v in verts) for k in range(3)]
    at = ((lo[0] + hi[0]) * 0.5, (lo[1] + hi[1]) * 0.5, lo[2])
    plo = [lo[k] - at[k] for k in range(3)]
    phi = [hi[k] - at[k] for k in range(3)]
    pscale = [max((phi[k] - plo[k]) / 255.0, 1e-4) for k in range(3)]
    number = {v: i for i, v in enumerate(verts)}
    packed = []
    for v in verts:
        q = [min(255, max(0, int(round((pos[v][k] - at[k] - plo[k]) / pscale[k])))) for k in range(3)]
        packed.append(struct.pack('<4B', q[0], q[1], q[2], nrm[v]))
    radius = max(sum((pos[v][k] - at[k]) ** 2 for k in range(3)) ** 0.5 for v in verts)
    out = list(head)
    out[2:5] = pscale
    out[5:8] = plo
    out[8] = radius
    out[9:12] = (0.0, 0.0, 0.0)
    out[15], out[16], out[17], out[19] = len(verts), len(tris), 1, 0
    body = struct.pack('<4s i 3f 3f f 3f 8i f', *out) + data[84:stOff]
    body += b''.join(data[stOff + 12 * v:stOff + 12 * (v + 1)] for v in verts)
    for t in tris:
        front, a, b, c = struct.unpack('<4i', t)
        body += struct.pack('<4i', front, number[a], number[b], number[c])
    body += struct.pack('<i', 0) + struct.pack('<4B', 0, 0, 0, 0) + struct.pack('<4B', 255, 255, 255, 0)
    body += b'pack'.ljust(16, b'\0') + b''.join(packed)
    path = os.path.join(progs, name + '.mdl')
    open(path, 'wb').write(body)
    print('%s: %d vertices, %d triangles, %d bytes; its origin in the model (%.2f %.2f %.2f), its box (%.2f %.2f %.2f) '
          'to (%.2f %.2f %.2f)' % ((path, len(verts), len(tris), len(body)) + at + tuple(plo) + tuple(phi)))


def build(src, out_dir, guarded=True):
    """The armed models made from `src` (its monster's exported model: soldier.mdl, ...) into out_dir, which must hold
    it (source.py's export calls this: soldier.blend's export writes vrgrunt.mdl too)."""
    progs = os.path.dirname(os.path.abspath(src))
    assert os.path.normcase(progs) == os.path.normcase(os.path.abspath(out_dir)), 'src must be in out_dir'
    for name, spec in MODELS.items():
        if spec['src'] == os.path.basename(src):
            make(progs, name, spec)


def main():
    # Since 2026-11 the armed models are made by their monster's source .blend's export (soldier.blend: vrgrunt.mdl;
    # MODELS_IN_BLENDER.md, "Every other model"): this stops for them. (Imported first: it takes --force out of argv.)
    import genguard
    progs = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '..', '..', 'quakevr', 'progs')
    names = [sys.argv[2]] if len(sys.argv) > 2 else list(MODELS)
    genguard.retired('make_vrgrunt.py', [os.path.join(progs, n + '.mdl') for n in names])
    for name in names:
        make(progs, name, MODELS[name])


if __name__ == '__main__':
    main()
