# burstrifle_nomag.py -- the burst rifle without its magazine (oneusecues, ROUND28; his words 2026-12-17: "The burst
# rifle's model having a magazine also is very misleading"): a one-use gun, never reloaded, so nothing that looks like
# it comes out. The magazine (the box under the receiver ahead of the grip) goes; a solid block of the receiver takes
# its place under it (as wide as the receiver, flat sides: room on its left side, about 4.5 x 2.2 model units, for the
# one-use ammo screen, worker oneusescreen), its bottom edges bevelled, skinned with the receiver's own steel. The
# trigger guard's front post rises into it. Run on the source .blend, it saves it; then export it as any model:
#
#   blender -b Misc/quakevr/src_models/blend/v_gruntgun/v_gruntgun.blend --python Misc/quakevr/models_src/burstrifle/burstrifle_nomag.py
#   blender -b Misc/quakevr/src_models/blend/v_gruntgun/v_gruntgun.blend --python Misc/quakevr/blend_export.py
#
# Run again, it finds no magazine and changes nothing ("burstrifle_nomag: already done").

import bmesh
import bpy
from mathutils import Vector

# The magazine: the piece of the mesh under the receiver ahead of the grip (model units: +x to the muzzle, +y left).
MAG_BOX = ((5.5, 9.6), (-1.2, 1.2), (-3.2, 3.5))
# The block: along x, its bottom, and how far its top goes up into the receiver (its underside at RECEIVER_BOTTOM).
BLOCK_X = (5.0, 10.4)
BLOCK_BOTTOM = 0.7
RECEIVER_BOTTOM = 3.09
SINK = 0.35
BEVEL = 0.35
# The receiver's piece (its UVs give the block its steel).
RECEIVER_BOX = ((-3.0, 12.9), (-2.25, 2.25), (3.0, 10.4))


def components(bm):
    seen, out = set(), []
    for f in bm.faces:
        if f.index in seen:
            continue
        stack, comp = [f], []
        seen.add(f.index)
        while stack:
            g = stack.pop()
            comp.append(g)
            for e in g.edges:
                for h in e.link_faces:
                    if h.index not in seen:
                        seen.add(h.index)
                        stack.append(h)
        out.append(comp)
    return out


def inside(comp, box):
    vs = {v for f in comp for v in f.verts}
    return all(box[k][0] <= v.co[k] <= box[k][1] for v in vs for k in range(3))


def main():
    ob = bpy.data.objects["v_gruntgun"]
    me = ob.data
    bm = bmesh.new()
    bm.from_mesh(me)
    bm.faces.ensure_lookup_table()
    comps = components(bm)
    mags = [c for c in comps if inside(c, MAG_BOX) and min(v.co.z for f in c for v in f.verts) < -2.5]
    if not mags:
        print("burstrifle_nomag: already done (no magazine)")
        return
    assert len(mags) == 1, "burstrifle_nomag: %d magazines?" % len(mags)
    recv = [c for c in comps if inside(c, RECEIVER_BOX) and len(c) > 30]
    assert len(recv) == 1, "burstrifle_nomag: %d receivers?" % len(recv)
    recv = recv[0]
    uv = bm.loops.layers.uv.active
    # The skin of the receiver's plainest face (its rectangle shrunk a little inside it): of its faces of some size,
    # the one whose texels vary least, not dark (the side's window and lamps are painted on it).
    img = [i for i in bpy.data.images if "skin" in i.name][0]
    w, h = img.size
    px = list(img.pixels[:])

    def rect(f):
        us = [l[uv].uv.x for l in f.loops]
        vs = [l[uv].uv.y for l in f.loops]
        u0, u1, v0, v1 = min(us), max(us), min(vs), max(vs)
        du, dv = 0.2 * (u1 - u0), 0.2 * (v1 - v0)
        return u0 + du, u1 - du, v0 + dv, v1 - dv

    def texels(r):
        out = []
        for y in range(int(r[2] * h), max(int(r[3] * h), int(r[2] * h) + 1)):
            for x in range(int(r[0] * w), max(int(r[1] * w), int(r[0] * w) + 1)):
                i = 4 * (y * w + x)
                out.append(0.299 * px[i] + 0.587 * px[i + 1] + 0.114 * px[i + 2])
        return out

    def plainness(f):
        t = texels(rect(f))
        if len(t) < 12:
            return 1e9
        m = sum(t) / len(t)
        return 1e9 if m < 0.12 else (sum((x - m) ** 2 for x in t) / len(t)) ** 0.5

    plain = min((f for f in recv if f.calc_area() > 2.0), key=plainness)
    u0, u1, v0, v1 = rect(plain)
    print("burstrifle_nomag: the skin of the receiver's face %s (texels' spread %.3f)" % (
        tuple(round(c, 2) for c in plain.normal), plainness(plain)))
    half = max(abs(v.co.y) for f in recv for v in f.verts if v.co.z < RECEIVER_BOTTOM + 1.5)  # (its lower sides)
    print("burstrifle_nomag: magazine %d faces; the receiver %.2f wide there; its skin u %.3f..%.3f v %.3f..%.3f" % (
        len(mags[0]), 2 * half, u0, u1, v0, v1))

    # The magazine out.
    mag_verts = list({v for f in mags[0] for v in f.verts})
    bmesh.ops.delete(bm, geom=mag_verts, context='VERTS')

    # The block.
    old_verts, old_faces = set(bm.verts), set(bm.faces)
    x0, x1 = BLOCK_X
    z0, z1 = BLOCK_BOTTOM, RECEIVER_BOTTOM + SINK
    res = bmesh.ops.create_cube(bm, size=1.0)
    cube = res["verts"]
    for v in cube:
        v.co = Vector((x0 + (v.co.x + 0.5) * (x1 - x0), (v.co.y * 2.0) * half, z0 + (v.co.z + 0.5) * (z1 - z0)))
    bm.edges.ensure_lookup_table()
    bottom = [e for e in bm.edges if all(v in cube for v in e.verts) and all(v.co.z < z0 + 1e-4 for v in e.verts)]
    bmesh.ops.bevel(bm, geom=bottom, offset=BEVEL, segments=1, affect='EDGES', profile=0.5)
    new_faces = [f for f in bm.faces if f not in old_faces]
    bmesh.ops.triangulate(bm, faces=new_faces)
    new_faces = [f for f in bm.faces if f not in old_faces]
    new_verts = [v for v in bm.verts if v not in old_verts]
    lo = Vector((x0, -half, z0))
    size = Vector((x1 - x0, 2 * half, z1 - z0))
    for f in new_faces:
        n = f.normal
        a, b = (0, 2) if abs(n.y) >= max(abs(n.x), abs(n.z)) else ((1, 2) if abs(n.x) >= abs(n.z) else (0, 1))
        for l in f.loops:
            s = (l.vert.co[a] - lo[a]) / size[a]
            t = (l.vert.co[b] - lo[b]) / size[b]
            l[uv].uv = (u0 + s * (u1 - u0), v0 + t * (v1 - v0))
        f.smooth = False
    for e in bm.edges:
        if all(v in new_verts for v in e.verts):
            e.smooth = False
    # The model's own mapping attributes: new (not the file's vertices, corners, triangles).
    vert_l = bm.verts.layers.int.get("qvr_vert")
    tri_l = bm.faces.layers.int.get("qvr_tri")
    vid_l = bm.loops.layers.int.get("qvr_vid")
    for v in new_verts:
        v[vert_l] = -1
    for f in new_faces:
        f[tri_l] = -1
        for l in f.loops:
            l[vid_l] = -1
    # The shape keys (the frames): the block rides the receiver (the exporter carries new vertices with their nearest
    # piece too; set here so the keys agree before it).
    anchor = min((v for f in recv for v in f.verts), key=lambda v: (v.co - Vector((0.5 * (x0 + x1), 0.0, RECEIVER_BOTTOM))).length)
    for layer in bm.verts.layers.shape.values():
        off = anchor[layer] - anchor.co
        for v in new_verts:
            v[layer] = v.co + off
    for k in range(9):
        ref = bm.verts.layers.float_vector.get("qvr_ref%d" % k)
        if ref is not None:
            for v in new_verts:
                v[ref] = v.co
    bm.to_mesh(me)
    bm.free()
    me.update()
    bpy.ops.wm.save_mainfile()
    print("burstrifle_nomag: ok: the magazine (%d vertices) out, a block x %.1f..%.1f z %.2f..%.2f (%d triangles) in; "
          "its left side flat at y %.2f: x %.1f..%.1f, z %.2f..%.2f" % (
              len(mag_verts), x0, x1, z0, z1, len(new_faces), half, x0, x1, z0 + BEVEL, RECEIVER_BOTTOM))


main()
