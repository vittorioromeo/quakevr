#!/usr/bin/env python3
# make_vrgrunt.py -- the armed monsters' models (QC vr_armedmon.qc's table; docs/vr-port/ARMED_MONSTERS.md):
# Quake VR's own monster models without the gun they carry, one for each armed monster:
#   progs/vrgrunt.mdl     the grunt (quakevr/progs/soldier.mdl)
#   progs/vrenforcer.mdl  the enforcer (quakevr/progs/enforcer.mdl)
#   progs/vrknight.mdl    the knight (quakevr/progs/knight.mdl): no sword
#   progs/vrhknight.mdl   the hell knight (quakevr/progs/hknight.mdl): no sword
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

import os
import struct
import sys

MODELS = {
    'vrgrunt': dict(src='soldier.mdl', counts=(555, 810), gun=list(range(463, 549)), gun_tris=116),
    'vrenforcer': dict(src='enforcer.mdl', counts=(479, 924),  # (924, 112: 60 zero-area triangles gone, archive/ROUND24.md)
                       gun=[22, 23, 100] + list(range(400, 431)) + list(range(455, 479)), gun_tris=112),
    # the knight (vr_agknight): his sword's vertices (vr_monstermods.cpp knownSwords: the blade's small pieces, the
    # handle and the guard) dropped; he holds the player's sword (WID_SWORD) as the armed humanoids hold their weapons
    'vrknight': dict(src='knight.mdl', counts=(655, 697),
                     gun=[334, 335, 336, 363, 364, 365, 524] + list(range(535, 541)) + list(range(557, 649)),
                     gun_tris=None),
    # the hell knight (the death knight, vr_agdknight): his sword's blade and its guard (vr_monstermods.cpp knownSwords:
    # 42.., 332.., 525..) dropped; he holds the player's sword and still casts his fireball volley
    'vrhknight': dict(src='hknight.mdl', counts=(538, 996),  # (996: 4 zero-area triangles gone, archive/ROUND24.md)
                      gun=list(range(42, 59)) + list(range(332, 366)) + list(range(525, 533)), gun_tris=None),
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
    head[16] = len(kept)
    out = struct.pack('<4s i 3f 3f f 3f 8i f', *head) + data[84:off] + b''.join(kept) + rest
    path = os.path.join(progs, name + '.mdl')
    open(path, 'wb').write(out)
    print('%s: %d vertices, %d triangles (the gun\'s %d dropped), %d bytes' % (path, nverts, len(kept),
                                                                          len(tris) - len(kept), len(out)))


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
