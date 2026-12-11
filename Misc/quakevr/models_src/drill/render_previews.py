# render_previews.py -- renders the exported drill (progs/v_drill.mdl, as the game reads it) for review, into renders/:
#
#   blender -b --factory-startup -P Misc/quakevr/models_src/drill/render_previews.py [-- <view> ...]
#
# Views (all by default): three_quarter (the left side from the front and above, as the mockup's top half),
# first_person (from behind and above, over the handlebar, as its bottom half), side (left: the ripcord), side_r (right:
# the exhaust's side), top, front, back, spin (frame spin3: the bit 45 degrees round), pulled (frame "pulled": the
# T-handle gone into its hole), handle (frame "handle": the T-handle alone), compare (compare_mockup.png: the mockup's
# halves on the left, ours on the right), sheet (side, side_r, top, pulled, front, back, spin, handle on one page).

import math
import os
import sys

import bpy
import numpy as np
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
QVR = os.path.normpath(os.path.join(HERE, "..", ".."))
REPO = os.path.normpath(os.path.join(QVR, "..", ".."))
PROGS = os.path.join(REPO, "quakevr", "progs")
OUT = os.path.join(HERE, "renders")
MOCKUP = "C:/OHWorkspace/qvr-kit/scratch/his_drill_mockup_1211.webp"
sys.path.insert(0, os.path.join(QVR, "blender", "addons"))
from quakevr_models import mdl_blender  # noqa: E402

TILE = 512  # each tile's width on compare_mockup.png (two across: 1024)


def setup():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    sc = bpy.context.scene
    for eng in ("BLENDER_EEVEE", "BLENDER_EEVEE_NEXT"):
        try:
            sc.render.engine = eng
            break
        except TypeError:
            pass
    sc.view_settings.view_transform = "Standard"
    sc.render.film_transparent = False
    world = bpy.data.worlds.new("w")
    sc.world = world
    world.use_nodes = True
    bg = world.node_tree.nodes.get("Background")
    bg.inputs["Color"].default_value = (0.022, 0.022, 0.024, 1.0)
    bg.inputs["Strength"].default_value = 1.0
    for name, rot, energy in (("key", (math.radians(40), 0, math.radians(200)), 3.2),
                              ("fill", (math.radians(60), 0, math.radians(30)), 1.5),
                              ("rim", (math.radians(110), 0, math.radians(100)), 0.8)):
        ld = bpy.data.lights.new(name, "SUN")
        ld.energy = energy
        lo = bpy.data.objects.new(name, ld)
        lo.rotation_euler = rot
        sc.collection.objects.link(lo)
    cam = bpy.data.objects.new("cam", bpy.data.cameras.new("cam"))
    sc.collection.objects.link(cam)
    sc.camera = cam
    return sc, cam


def load(name):
    ob = mdl_blender.import_mdl(bpy.context, os.path.join(PROGS, name))
    mat = ob.data.materials[0]
    bsdf = next(n for n in mat.node_tree.nodes if n.type == "BSDF_PRINCIPLED")
    bsdf.inputs["Roughness"].default_value = 0.85
    for key in ("Specular IOR Level", "Specular"):
        if key in bsdf.inputs:
            bsdf.inputs[key].default_value = 0.15
    return ob


def frame(ob, name):
    """Shows the MDL frame `name` (its shape key), or the rest pose with None."""
    keys = ob.data.shape_keys
    keys.animation_data_clear()  # (the importer animates the frames: the values below would be overridden)
    for kb in keys.key_blocks[1:]:
        kb.value = 1.0 if kb.name == name else 0.0
    bpy.context.view_layer.update()


def bounds(objs):
    pts = [ob.matrix_world @ Vector(c) for ob in objs for c in ob.bound_box]
    lo = Vector((min(p.x for p in pts), min(p.y for p in pts), min(p.z for p in pts)))
    hi = Vector((max(p.x for p in pts), max(p.y for p in pts), max(p.z for p in pts)))
    return lo, hi


def aim(cam, eye, target, up=Vector((0, 0, 1))):
    f = (target - eye).normalized()
    r = f.cross(up).normalized()
    u = r.cross(f)
    cam.matrix_world = Matrix((r, u, -f)).transposed().to_4x4()
    cam.location = eye


def render(sc, path):
    sc.render.filepath = path
    bpy.ops.render.render(write_still=True)
    print("rendered", path)


def shoot(sc, cam, objs, direction, path, ortho=True, margin=1.1, lens=50.0, up=Vector((0, 0, 1))):
    lo, hi = bounds(objs)
    centre = (lo + hi) / 2
    size = (hi - lo).length
    d = Vector(direction).normalized()
    cam.data.type = "ORTHO" if ortho else "PERSP"
    cam.data.lens = lens
    cam.data.clip_end = 1000.0
    if ortho:
        aim(cam, centre + d * size * 2, centre, up)
        inv = cam.matrix_world.inverted()
        cs = [inv @ Vector((x, y, z)) for x in (lo.x, hi.x) for y in (lo.y, hi.y) for z in (lo.z, hi.z)]
        w = max(c.x for c in cs) - min(c.x for c in cs)
        h = max(c.y for c in cs) - min(c.y for c in cs)
        aspect = sc.render.resolution_x / sc.render.resolution_y
        cam.data.ortho_scale = max(w, h * aspect) * margin
    else:
        dist = size * 0.5 * lens / 18.0 * margin
        aim(cam, centre + d * dist, centre, up)
    render(sc, path)


def pixels(p):
    im = bpy.data.images.load(p)
    return np.array(im.pixels[:], dtype=np.float32).reshape(im.size[1], im.size[0], im.channels)[::-1, :, :3]


def resize_w(a, w):
    h = int(round(a.shape[0] * w / a.shape[1]))
    ys = (np.arange(h) * a.shape[0] / h).astype(int)
    xs = (np.arange(w) * a.shape[1] / w).astype(int)
    return a[ys][:, xs]


def fit(a, h):
    """a cut or padded (dark) to h rows, centred."""
    if a.shape[0] >= h:
        y0 = (a.shape[0] - h) // 2
        return a[y0:y0 + h]
    pad = h - a.shape[0]
    bg = np.full((pad // 2, a.shape[1], 3), 0.035, dtype=np.float32)
    bg2 = np.full((pad - pad // 2, a.shape[1], 3), 0.035, dtype=np.float32)
    return np.concatenate([bg, a, bg2], axis=0)


def save(a, path):
    h, w = a.shape[:2]
    img = bpy.data.images.new("out", w, h, alpha=False)
    rgba = np.concatenate([a[::-1], np.ones((h, w, 1), dtype=np.float32)], axis=2)
    img.pixels = rgba.ravel()
    img.filepath_raw = path
    img.file_format = "PNG"
    img.save()
    print("rendered", path)


def compare(three_quarter, first_person, path):
    """The mockup's halves on the left (its side view above, its first-person view below), ours on the right."""
    if not os.path.exists(MOCKUP):
        print("no mockup at", MOCKUP)
        return
    m = pixels(MOCKUP)
    half = m.shape[0] // 2
    rows = []
    for theirs, ours in ((m[:half], pixels(three_quarter)), (m[half:], pixels(first_person))):
        a, b = resize_w(theirs, TILE), resize_w(ours, TILE)
        h = max(a.shape[0], b.shape[0])
        rows.append(np.concatenate([fit(a, h), fit(b, h)], axis=1))
    save(np.concatenate(rows, axis=0), path)


def main():
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    views = set(argv) or {"three_quarter", "first_person", "side", "side_r", "top", "front", "back", "spin", "pulled",
                          "handle", "compare", "sheet"}
    os.makedirs(OUT, exist_ok=True)
    sc, cam = setup()
    out = lambda n: os.path.join(OUT, n + ".png")  # noqa: E731
    gun = load("v_drill.mdl")
    frame(gun, None)
    sc.render.resolution_x, sc.render.resolution_y = 1024, 512
    if "three_quarter" in views or "compare" in views:
        shoot(sc, cam, [gun], (0.3, 1.0, 0.36), out("three_quarter"), ortho=False, margin=0.95, lens=35.0)
    if "first_person" in views or "compare" in views:
        cam.data.type = "PERSP"
        cam.data.lens = 36.0
        aim(cam, Vector((-2.0, 0.0, 34.0)), Vector((37.9, 0.0, 3.9)))
        render(sc, out("first_person"))
    sc.render.resolution_x, sc.render.resolution_y = 1024, 440
    if "side" in views:
        shoot(sc, cam, [gun], (0, 1, 0), out("side"), margin=1.05)
    if "side_r" in views:
        shoot(sc, cam, [gun], (0, -1, 0), out("side_r"), margin=1.05)
    if "top" in views:
        shoot(sc, cam, [gun], (0, 0, 1), out("top"), margin=1.05, up=Vector((0, 1, 0)))
    if "pulled" in views:
        frame(gun, "pulled")
        shoot(sc, cam, [gun], (0.3, 1.0, 0.4), out("pulled"), ortho=False, margin=0.9, lens=50.0)
    if "handle" in views:
        frame(gun, "handle")
        sc.render.resolution_x, sc.render.resolution_y = 512, 512
        cam.data.type = "PERSP"
        cam.data.lens = 85.0
        aim(cam, Vector((11.8, 40.0, 2.0)), Vector((11.8, 7.7, -9.0)))
        render(sc, out("handle"))
    frame(gun, None)
    sc.render.resolution_x, sc.render.resolution_y = 640, 640
    if "front" in views:
        shoot(sc, cam, [gun], (1, 0, 0), out("front"), margin=1.1)
    if "back" in views:
        shoot(sc, cam, [gun], (-1, 0, 0), out("back"), margin=1.1)
    if "spin" in views:
        frame(gun, "spin3")
        shoot(sc, cam, [gun], (1, 0.25, 0.2), out("spin"), ortho=False, margin=0.75, lens=85.0)
        frame(gun, None)
    if "compare" in views:
        compare(out("three_quarter"), out("first_person"), out("compare_mockup"))
    if "sheet" in views:
        rows = [["side", "side_r"], ["top", "pulled"], ["front", "back", "spin", "handle"]]
        tiles = []
        for row in rows:
            ims = [pixels(out(n)) for n in row if os.path.exists(out(n))]
            w = 1020 // len(ims)
            ims = [resize_w(a, w) for a in ims]
            h = max(a.shape[0] for a in ims)
            tiles.append(np.concatenate([fit(a, h) for a in ims], axis=1))
        w = max(t.shape[1] for t in tiles)
        pad = lambda a: np.concatenate([a, np.zeros((a.shape[0], w - a.shape[1], 3), dtype=np.float32)], axis=1)  # noqa
        save(np.concatenate([pad(t) for t in tiles], axis=0), out("sheet"))


main()
