# export_mdl.py -- writes the drill's Quake MDL from drill.blend (README.md):
#
#   blender -b Misc/quakevr/models_src/drill/drill.blend -P Misc/quakevr/models_src/drill/export_mdl.py
#           [-- <output progs folder>]      (default: the repository's quakevr/progs)
#
# Writes progs/v_drill.mdl from the scene's mesh objects (modifiers applied; one whose name starts with "_" is left out),
# in the Body object's frame (+X forward along the bit, +Y left, +Z up; the origin the middle of the rear D-handle's grip
# bar), packed from the least corner over every frame. Vertices in this order: the Bit object's (what turns), then the
# Ripcord object's (the pull-start's T-handle and its stub of cord), then the rest. 35 frames:
#   0..8   vr0..vr8      at rest (the weapon animations' frame numbers): the T-handle seated, the bit at 0 degrees
#   9      pulled        frame 0 with only the Ripcord's vertices collapsed onto the cord's hole (the _CordHole marker)
#   10     handle        frame 0 with every vertex but the Ripcord's collapsed onto the T-handle's middle (_HandleMid)
#   11..34 spin0..spin23 frame 0 with the Bit turned about its axis (y 0, z BIT_Z, along x) through a whole turn in SPIN_POSES
#                        equal steps, clockwise seen from behind (from the handle towards the tip: the top goes towards -y,
#                        the gun's right). The game draws two of them blended (vr_drillspin.cpp), so the turn is a whole one:
#                        the last blends into the first, each vertex its own.
# The skin is the image of the Body's material (drill_skin.png), each texel made the nearest of Quake's 224 ordinary
# palette colours (also saved as drill_skin_pal.png). Triangles as Blender triangulates the faces; flat shaded
# but the Bit (its corner normals as Blender has them: smooth along the spiral, sharp at its edges).

import importlib.util
import math
import os
import sys

import bpy

HERE = os.path.dirname(os.path.abspath(__file__))
QVR = os.path.normpath(os.path.join(HERE, "..", ".."))           # Misc/quakevr
REPO = os.path.normpath(os.path.join(QVR, "..", ".."))
sys.path.insert(0, QVR)
import mdlgen  # noqa: E402  (Misc/quakevr/mdlgen.py: the MDL writer the generated models share)


def load_flaregun_export():
    # (the flare gun's exporter: its palette, PNG and triangle helpers are shared, not copied)
    path = os.path.join(HERE, "..", "flaregun", "export_mdl.py")
    spec = importlib.util.spec_from_file_location("fg_export", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


fg = load_flaregun_export()
qpal = fg.qpal

GUN_MDL = "v_drill.mdl"
BIT_Z = -3.0                # the bit's axis: y 0, z BIT_Z, along x
SPIN_PERIOD = 360.0          # a whole turn
STILL_FRAMES, SPIN_POSES = 9, 24
MARKERS = ("_Muzzle", "_RearGrip", "_BarTop", "_BarEndL", "_BarEndR", "_BarFootL", "_BarFootR", "_CordHole",
           "_HandleMid", "_Exhaust", "_ExhaustDir")


def moved(mesh, fn):
    out = mdlgen.Mesh(mesh.skin_w, mesh.skin_h, {})
    out.tris = mesh.tris
    out.verts = [fn(i, p, n, st) for i, (p, n, st) in enumerate(mesh.verts)]
    return out


def spun(mesh, spin_count, k):
    """mesh with its first spin_count vertices turned pose k about the bit's axis: +angle about +x (right-handed) is
    clockwise seen from behind."""
    a = math.radians(SPIN_PERIOD / SPIN_POSES * k)
    ca, sa = math.cos(a), math.sin(a)

    def fn(i, p, n, st):
        if i >= spin_count:
            return (p, n, st)
        y, z = p[1], p[2] - BIT_Z
        return ((p[0], y * ca - z * sa, BIT_Z + y * sa + z * ca), (n[0], n[1] * ca - n[2] * sa, n[1] * sa + n[2] * ca),
                st)
    return moved(mesh, fn)


def export(out_dir=None, log=print):
    out_dir = out_dir or os.path.join(REPO, "quakevr", "progs")
    scene = bpy.context.scene
    objs = {ob.name: ob for ob in scene.objects}
    body, bit, cord = objs.get("Body"), objs.get("Bit"), objs.get("Ripcord")
    if body is None or bit is None or cord is None:
        raise RuntimeError("drill.blend needs the objects Body, Bit and Ripcord")
    depsgraph = bpy.context.evaluated_depsgraph_get()
    skin0, w, h = fg.quantize(fg.skin_image(body))
    fg.write_png_indexed(os.path.join(HERE, "drill_skin_pal.png"), w, h, skin0, qpal.PALETTE)
    to_body = body.matrix_world.inverted()

    def under(ob, root):
        while ob is not None:
            if ob is root:
                return True
            ob = ob.parent
        return False

    meshes = [ob for ob in scene.objects if ob.type == "MESH" and not ob.name.startswith("_")]
    turning = sorted([ob for ob in meshes if under(ob, bit)], key=lambda ob: ob.name)
    handle = sorted([ob for ob in meshes if under(ob, cord)], key=lambda ob: ob.name)
    still = sorted([ob for ob in meshes if ob not in turning and ob not in handle],
                   key=lambda ob: (ob is not body, ob.name))
    tris = lambda obs: [fg.object_tris(ob, to_body, w, h, depsgraph, smooth=under(ob, bit)) for ob in obs]  # noqa: E731
    spin_count = len(fg.build_mesh(tris(turning), w, h).verts)
    handle_end = len(fg.build_mesh(tris(turning + handle), w, h).verts)
    mesh = fg.build_mesh(tris(turning + handle + still), w, h)
    marks = {name: tuple(to_body @ objs[name].matrix_world.translation) for name in MARKERS if name in objs}
    hole, mid = marks["_CordHole"], marks["_HandleMid"]
    in_handle = lambda i: spin_count <= i < handle_end  # noqa: E731
    pulled = moved(mesh, lambda i, p, n, st: (hole if in_handle(i) else p, n, st))
    alone = moved(mesh, lambda i, p, n, st: (p if in_handle(i) else mid, n, st))
    frames = [mesh] * (STILL_FRAMES - 1) + [pulled, alone] + [spun(mesh, spin_count, k) for k in range(SPIN_POSES)]
    names = ["vr%d" % i for i in range(STILL_FRAMES)] + ["pulled", "handle"] + ["spin%d" % k for k in range(SPIN_POSES)]
    os.makedirs(out_dir, exist_ok=True)
    path = os.path.join(out_dir, GUN_MDL)
    cleaned = mdlgen.write_mdl(path, mesh, [bytes(skin0)], "vr0", frames, names, None, clean=True)
    log("%s: %d triangles, %d vertices (%d turning, %d the T-handle), %d frames, skin %dx%d; clean %s" % (
        GUN_MDL, len(mesh.tris), len(mesh.verts), spin_count, handle_end - spin_count, len(names), w, h, cleaned))
    for ob in meshes:
        log("  %s: %d triangles" % (ob.name, sum(len(p.vertices) - 2 for p in ob.data.polygons)))
    allp = [v[0] for f in [mesh, pulled, alone] + frames[-SPIN_POSES:] for v in f.verts]
    lo = [min(p[k] for p in allp) for k in range(3)]
    hi = [max(p[k] for p in allp) for k in range(3)]
    log("  box over every frame %.2f %.2f %.2f .. %.2f %.2f %.2f" % (*lo, *hi))
    for name in MARKERS:
        if name in marks:
            log("%s in the Body's frame: %.3f %.3f %.3f" % (name, *marks[name]))


if __name__ == "__main__":
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    export(argv[0] if argv else None)
