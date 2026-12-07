#!/usr/bin/env python3
# make_nailpistol_lava.py -- the nail pistol's lava-nail look (archive/ROUND26.md "nplava", "nplava2"; his words 2026-11-28 items
# 19 and 9): its skin repainted in the lava nailguns' style, as indexed PNGs on the base skins' layouts, from the shipped
# models' skins:
#   src_models/blend/v_nailpistol/v_nailpistol_skin_v_nailpistol_lava.png       the gun (vr_gunvariants.inc's variant)
#   src_models/blend/v_nailpistol/vr_mag_on_v_nailpistol_skin_v_nailpistol_lava.png  its seated magazine (the part)
#   src_models/blend/vr_mag_npistol/vr_mag_npistol_skin1.png                    the loose magazine's skin 1 (QC
#                                                                                vr_reload.qc: a lava magazine's)
# The style (v_lava's and vr_mag_on_v_lava's windows): molten slots in the fire palette, each a smooth gradient from a
# deep red rim to a hot orange-yellow core, the rest of the gun its own metal. So (nplava2, his item 9: the first take's
# red paint and red wear read as blood, its vents' checker read as pixels):
# - the tan paint panels turn to a cooled lava crust (dark warm basalt, the original's shading kept) split by glowing
#   cracks (a Voronoi network per panel: a fullbright core 229-233, its heat varying slowly along it, a dim halo beside);
# - the brown wear marks on the metal turn charred, a big enough one split by a short glowing crack along it (hottest
#   at its middle, cooling to its ends, a warm halo beside it);
# - the side vents (the slots' floors and walls, found by the model's geometry; each texel's point on the slot read
#   from its triangle) glow molten: the floors a smooth core-to-rim gradient (hottest along the slot's middle, cooler to
#   its ends), the walls fading from the floor's heat to a dark red at the rim, every texel the gradient's colour at its
#   own point (no dither).
# The gun's skin is a sighted one (vr_sights.cpp recolours its sight indices, vr_sightalign.cpp finds its sight line by
# them): for this model the sights are only the inserts' own indices (234-236: vr_sights.cpp lavaSightedModels), so its
# lava keeps to the rest of the fire palette (224-233, 237-239), as the lava nailguns' does. The sight inserts stay byte
# for byte. The magazines' skins are not sighted: the loose and seated magazine take the gun's crust and char on their
# part of the layout, and the nails in their window glow.
#
# Usage: python Misc/quakevr/make_nailpistol_lava.py [--preview out.png]
#   then: python Misc/quakevr/make_gun_variants.py build   (writes the models from the PNGs)
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "blender", "addons", "quakevr_models"))
import mdl as mdlmod  # noqa: E402
import qpal  # noqa: E402
import make_gun_variants as gv  # noqa: E402

BLEND = os.path.join(ROOT, "Misc", "quakevr", "src_models", "blend")
PROGS = os.path.join(ROOT, "quakevr", "progs")
OUT_GUN = os.path.join(BLEND, "v_nailpistol", "v_nailpistol_skin_v_nailpistol_lava.png")
OUT_MAGON = os.path.join(BLEND, "v_nailpistol", "vr_mag_on_v_nailpistol_skin_v_nailpistol_lava.png")
OUT_MAG = os.path.join(BLEND, "vr_mag_npistol", "vr_mag_npistol_skin1.png")

# The side vents (vr_gunfx.cpp ventSmoke: x 4.91..7.57, the side faces at y +-1.2, slots z 3.08..4.59): their floors at
# |y| 0.88, their walls between.
VENT_X, VENT_Z, VENT_FLOOR, VENT_RIM = (4.8, 7.7), (2.9, 4.8), 0.93, 1.16
FLOOR_Y, RIM_Y = 0.88, 1.19

# The sight inserts' indices on this skin (vr_sights.cpp lavaSightedModels): never painted.
SIGHT = (234, 235, 236)
# The lava's ramp, coolest to hottest (the fire palette less the sight inserts' indices).
FLOOR_RAMP = (229, 230, 231, 232, 233, 237, 238)
WALL_RAMP = (225, 226, 227, 228, 229, 230, 231)
CRACK_RAMP = (229, 230, 231, 232, 233)

PANEL_MIN = 150   # a tan component this many texels or more, filling this share of its bounding box, is a paint
PANEL_FILL = 0.6  # panel; any other (the wear's mottling, however far it spreads) a wear mark
CELL = 10.0       # the crack network's cell size, texels
CRACK_W, HALO_W = 0.75, 1.9  # a crack's core and its halo (F2 - F1 below them, texels)
VEIN_MIN = 14     # a wear mark this many texels or more gets a glowing crack along it (a smaller one: charred only)


def lum(c):
    return 0.30 * c[0] + 0.59 * c[1] + 0.11 * c[2]


# The colours a crust, halo or soot texel may take (not fullbright): the greys, browns and tan-greys, and for the warm
# halo the dark reds and orange-browns too (the other rows' greens and blues would tint them).
NEUTRAL = [i for r in (0, 1, 10) for i in range(r * 16, r * 16 + 16)]
WARM = NEUTRAL + [i for r in (4, 5) for i in range(r * 16, r * 16 + 16)]
NEAREST = {}


def nearest(rgb, pool=NEUTRAL):
    key = (tuple(int(max(0, min(255, v))) for v in rgb), pool is WARM)
    if key not in NEAREST:
        NEAREST[key] = min(pool, key=lambda i: sum((qpal.PALETTE[i][k] - key[0][k]) ** 2 for k in range(3)))
    return NEAREST[key]


def h2(x, y, seed):
    """A hash of an integer point: [0, 1)."""
    n = (x * 374761393 + y * 668265263 + seed * 2147483647) & 0xFFFFFFFF
    n = ((n ^ (n >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((n ^ (n >> 16)) & 0xFFFFFF) / float(0x1000000)


def vnoise(x, y, seed, scale):
    """Smooth value noise in [0, 1]."""
    x, y = x / scale, y / scale
    xi, yi = math.floor(x), math.floor(y)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b = h2(xi, yi, seed), h2(xi + 1, yi, seed)
    c, d = h2(xi, yi + 1, seed), h2(xi + 1, yi + 1, seed)
    return (a + (b - a) * fx) + ((c + (d - c) * fx) - (a + (b - a) * fx)) * fy


def ramp(r, t):
    return r[max(0, min(len(r) - 1, int(t * len(r))))]


def is_tan(i):
    return 160 <= i <= 175


def components(src, w, h, keep):
    """{texel index: (component size, the share of its bounding box it fills)} of the 4-connected components of the
    texels keep(index) accepts."""
    size = {}
    seen = bytearray(w * h)
    for k0 in range(w * h):
        if seen[k0] or not keep(src[k0]):
            continue
        stack, comp = [k0], []
        seen[k0] = 1
        while stack:
            k = stack.pop()
            comp.append(k)
            x, y = k % w, k // w
            for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                if 0 <= nx < w and 0 <= ny < h:
                    n = ny * w + nx
                    if not seen[n] and keep(src[n]):
                        seen[n] = 1
                        stack.append(n)
        xs, ys = [k % w for k in comp], [k // w for k in comp]
        fill = len(comp) / float((max(xs) - min(xs) + 1) * (max(ys) - min(ys) + 1))
        for k in comp:
            size[k] = (len(comp), fill)
    return size


def crack_edge(x, y):
    """The texel's distance from the crack network's nearest edge (F2 - F1 of a jittered-grid Voronoi)."""
    gx, gy = math.floor(x / CELL), math.floor(y / CELL)
    d = []
    for cy in range(gy - 1, gy + 2):
        for cx in range(gx - 1, gx + 2):
            sx = (cx + 0.15 + 0.7 * h2(cx, cy, 11)) * CELL
            sy = (cy + 0.15 + 0.7 * h2(cx, cy, 12)) * CELL
            d.append((math.hypot(x - sx, y - sy), cx, cy))
    d.sort()
    return d[1][0] - d[0][0]


def vent_texels(model):
    """{(s, t): ("floor" | "wall", its point on the model)} of the side vents' texels: each texel's point read from the
    vent triangle it lies in (or nearest, for the texels a polygon's edge only grazes)."""
    out = {}
    for p, uv, _n in gv.triangles(model):
        cx = sum(q[0] for q in p) / 3
        cy = abs(sum(q[1] for q in p) / 3)
        cz = sum(q[2] for q in p) / 3
        if not (VENT_X[0] <= cx <= VENT_X[1] and VENT_Z[0] <= cz <= VENT_Z[1] and 0.8 <= cy <= VENT_RIM):
            continue
        kind = "floor" if cy < VENT_FLOOR else "wall"
        (u0, v0), (u1, v1), (u2, v2) = uv
        den = (v1 - v2) * (u0 - u2) + (u2 - u1) * (v0 - v2)
        if abs(den) < 1e-9:
            continue
        for ty in range(int(min(v0, v1, v2)) - 1, int(max(v0, v1, v2)) + 2):
            for tx in range(int(min(u0, u1, u2)) - 1, int(max(u0, u1, u2)) + 2):
                px, py = tx + 0.5, ty + 0.5  # (triangles() puts a texel's centre at +0.5)
                l0 = ((v1 - v2) * (px - u2) + (u2 - u1) * (py - v2)) / den
                l1 = ((v2 - v0) * (px - u2) + (u0 - u2) * (py - v2)) / den
                l2 = 1 - l0 - l1
                out_by = -min(l0, l1, l2)
                if out_by > 0.12:  # (a texel half over the edge: the polygon fill's reach)
                    continue
                c0, c1, c2 = (max(0.0, l) for l in (l0, l1, l2))
                s = c0 + c1 + c2
                pt = tuple((c0 * p[0][k] + c1 * p[1][k] + c2 * p[2][k]) / s for k in range(3))
                prev = out.get((tx, ty))
                if prev is None or out_by < prev[2]:
                    out[(tx, ty)] = (kind, pt, out_by)
    return {k: (v[0], v[1]) for k, v in out.items()}


def slot_of(z):
    """The vent slot a height is in: (its bottom, its top)."""
    for lo, hi in ((2.87, 3.28), (3.62, 4.04), (4.38, 4.79)):
        if lo - 0.05 <= z <= hi + 0.05:
            return lo, hi
    return None


def vent_index(kind, pt):
    x, y, z = pt
    ends = min(1.0, (x - 4.94) / 0.5, (7.63 - x) / 0.5)
    ends = max(0.0, ends)
    flow = vnoise(x * 10, z * 10 + (40 if y > 0 else 0), 5, 6.0)  # a slow swell along the slot
    if kind == "floor":
        sl = slot_of(z)
        lo, hi = sl if sl else (z - 0.2, z + 0.2)
        mid = 1 - min(1.0, abs(z - (lo + hi) / 2) / ((hi - lo) / 2))
        heat = (0.30 + 0.70 * mid) * (0.72 + 0.28 * ends) * (0.88 + 0.24 * flow)
        return ramp(FLOOR_RAMP, heat)
    depth = max(0.0, min(1.0, (abs(y) - FLOOR_Y) / (RIM_Y - FLOOR_Y)))
    heat = (1 - depth) * (0.75 + 0.25 * ends) * (0.9 + 0.2 * flow)
    return ramp(WALL_RAMP, heat)


def crust(i):
    """A paint texel's cooled-lava crust: a dark warm basalt, the original's shading kept."""
    L = lum(qpal.PALETTE[i])
    return nearest((L * 0.31 + 7, L * 0.27 + 5, L * 0.25 + 5))


def halo(i, t):
    """A crust texel beside a crack: warmed by it (not fullbright), t 1 at the crack."""
    L = lum(qpal.PALETTE[i])
    return nearest((L * 0.31 + 7 + 80 * t, L * 0.27 + 5 + 16 * t, L * 0.25 + 5), WARM)


def char(i):
    """A wear mark's charred metal: dark, no colour of its own."""
    L = lum(qpal.PALETTE[i])
    return nearest((L * 0.36 + 4, L * 0.32 + 4, L * 0.30 + 4))


def wear_veins(src, w, h, tan):
    """{texel index: its look} for the wear marks: each charred; a big enough one split by a glowing crack along its
    long axis (a fullbright core, hottest at the mark's middle and cooling to its ends), a warm halo beside the crack;
    a small one charred only."""
    comps = {}
    for k, (n, fill) in tan.items():
        if not (n >= PANEL_MIN and fill >= PANEL_FILL):
            comps.setdefault(k, None)
    # The marks themselves (components again, to walk each one's texels).
    seen, out = set(), {}
    for k0 in comps:
        if k0 in seen:
            continue
        stack, comp = [k0], []
        seen.add(k0)
        while stack:
            k = stack.pop()
            comp.append(k)
            x, y = k % w, k // w
            for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                n = ny * w + nx
                if 0 <= nx < w and 0 <= ny < h and n in comps and n not in seen:
                    seen.add(n)
                    stack.append(n)
        if len(comp) < VEIN_MIN:
            for k in comp:
                out[k] = char(src[k])
            continue
        xs = [k % w + 0.5 for k in comp]
        ys = [k // w + 0.5 for k in comp]
        mx, my = sum(xs) / len(xs), sum(ys) / len(ys)
        sxx = sum((x - mx) ** 2 for x in xs)
        syy = sum((y - my) ** 2 for y in ys)
        sxy = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
        ang = 0.5 * math.atan2(2 * sxy, sxx - syy)
        ax, ay = math.cos(ang), math.sin(ang)
        half = max(1.0, max(abs((x - mx) * ax + (y - my) * ay) for x, y in zip(xs, ys)))
        for k, x, y in zip(comp, xs, ys):
            along = ((x - mx) * ax + (y - my) * ay) / half
            off = abs(-(x - mx) * ay + (y - my) * ax)
            heat = (1 - abs(along)) * min(1.0, len(comp) / 30.0)
            if off < 0.71 and heat > 0.08:
                out[k] = ramp(CRACK_RAMP, heat * 0.9 + 0.15 * vnoise(x, y, 9, 6.0))
            elif off < 1.7 and heat > 0.08:
                out[k] = halo(src[k], 0.8 * heat + 0.2)
            else:
                out[k] = char(src[k])
    return out


def lava_paint(src, w, h, vents=None, used=None):
    """The skin `src` (w x h) in its lava look: crust and cracks on the paint panels, charred veins on the wear marks,
    the vents (if given) molten. `used` limits it to those texels."""
    tan = components(src, w, h, is_tan)
    veins = wear_veins(src, w, h, tan)
    out = bytearray(src)
    for k in range(w * h):
        x, y = k % w, k // w
        i = src[k]
        if i >= 224 or (used is not None and (x, y) not in used):
            continue  # (the sight inserts: as they are)
        if vents and (x, y) in vents:
            out[k] = vent_index(*vents[(x, y)])
        elif k in tan and tan[k][0] >= PANEL_MIN and tan[k][1] >= PANEL_FILL:
            e = crack_edge(x + 0.5, y + 0.5)
            if e < CRACK_W:
                out[k] = ramp(CRACK_RAMP, vnoise(x, y, 7, 9.0) * 1.1)
            elif e < HALO_W:
                out[k] = halo(i, 1 - (e - CRACK_W) / (HALO_W - CRACK_W))
            else:
                out[k] = crust(i)
        elif k in veins:
            out[k] = veins[k]
    return out


def gun_skin(m):
    w, h = m.h[13], m.h[14]
    return bytes(lava_paint(m.skins[0][2][0], w, h, vent_texels(m)))


def mag_skin(mm, src):
    """The magazine's lava skin from the gun's top half (the magazines share it): the gun's crust and char, the nails in
    its window glowing (its dark red texels and the light texels beside them: fire indices; not sighted)."""
    w, h = mm.h[13], mm.h[14]
    used = gv_used(mm)
    base = src[:w * h]
    out = lava_paint(base, w, h, used=used)
    red = {(k % w, k // w) for k in range(w * h) if base[k] // 16 == 4}
    for k in range(w * h):
        x, y = k % w, k // w
        i = base[k]
        if i >= 224 or (x, y) not in used:
            continue
        L = lum(qpal.PALETTE[i])
        near_red = any((x + dx, y + dy) in red for dx in (-1, 0, 1) for dy in (-2, -1, 0, 1, 2))
        if i // 16 == 4:
            out[k] = 230 + min(3, int(L / 12))
        elif near_red and L > 60:
            out[k] = 237 if L > 120 else 233
    return bytes(out)


def gv_used(model):
    """The set of texels (s, t) covered by `model`'s triangles."""
    from PIL import Image, ImageDraw
    w, h = model.h[13], model.h[14]
    im = Image.new("L", (w, h), 0)
    d = ImageDraw.Draw(im)
    for tri in gv.triangles(model):
        d.polygon([(u - 0.5, v - 0.5) for u, v in tri[1]], fill=255)
    px = im.load()
    return {(x, y) for y in range(h) for x in range(w) if px[x, y]}


def main():
    m = mdlmod.Model.read(os.path.join(PROGS, "v_nailpistol.mdl"))
    mm = mdlmod.Model.read(os.path.join(PROGS, "vr_mag_npistol.mdl"))
    gun = gun_skin(m)
    mag = mag_skin(mm, m.skins[0][2][0])
    plain = m.skins[0][2][0]
    bad = [k for k in range(len(gun)) if (gun[k] in SIGHT) != (plain[k] in SIGHT)]
    if bad:
        sys.exit("nailpistol_lava: FAILED, %d texels in or out of the sight inserts' indices" % len(bad))
    gv.write_png(OUT_GUN, m.h[13], m.h[14], gun)
    gv.write_png(OUT_MAGON, mm.h[13], mm.h[14], mag)
    gv.write_png(OUT_MAG, mm.h[13], mm.h[14], mag)
    changed = sum(1 for a, b in zip(gun, plain) if a != b)
    print("nailpistol_lava: ok, the gun %d texels changed, the magazine %d" %
          (changed, sum(1 for a, b in zip(mag, plain) if a != b)))
    if "--preview" in sys.argv:
        from PIL import Image
        path = sys.argv[sys.argv.index("--preview") + 1]
        w, h = m.h[13], m.h[14]
        o = Image.new("RGB", (w * 3 + 8, h))
        for n, data in enumerate((plain, gun)):
            im = Image.new("RGB", (w, h))
            im.putdata([qpal.PALETTE[i] for i in data])
            o.paste(im, (n * (w + 4), 0))
        im = Image.new("RGB", (mm.h[13], mm.h[14]))
        im.putdata([qpal.PALETTE[i] for i in mag])
        o.paste(im, (2 * (w + 4), 0))
        o.resize((o.width * 2, o.height * 2), Image.NEAREST).save(path)


if __name__ == "__main__":
    main()
