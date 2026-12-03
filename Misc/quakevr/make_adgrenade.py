#!/usr/bin/env python3
# make_adgrenade.py -- Arcane Dimensions' grenade soldier's launcher (WID_ADGRENADE, "Grenade Soldier's Launcher",
# progs/v_gruntgun.mdl#adv1) as a model of its own, built from the author's mockup (review/grenademodel/mockup.webp;
# Vittorio, 2026-12-04: accepted as it is, with his rules from the rocket launcher's: an empty muzzle, nothing showing
# through an opening, a small pistol grip under it like the other guns so it poses the same way):
#   progs/vr_adgrenade.mdl   one mesh, one skin painted here texel by texel in the Quake palette
# Its normal map is baked from it as our other models' are: python Misc/quakevr/bake_normals.py vr_adgrenade.mdl
# (progs/vr_adgrenade.mdl_0_norm.png; vr_walltorch.cpp VR_ModelSkinName finds it under "#adv1").
#
# The gun: a short, wide octagonal iron barrel with a thick riveted brass ring at its open muzzle (an octagonal bore,
# dark and empty, closed deep inside), a riveted collar behind it; a wider drum with a red painted band and a riveted
# ring at its back, a riveted strap under it; a square iron carry handle on top (two arches and a rail); a chamfered
# rear block with a block on top; the skeleton stock (a riveted arm sloping back from the block, a thin top bar, the
# butt plate, a lower bar) with a red-brown wrapped grip angled under it; the small pistol grip under the drum's back
# and a trigger. Low poly, faceted (8-sided lathes, boxes and bars), detail painted (rust, brass, rivets, the band,
# the wraps).
#
# Laid in the AD rifle variants' model space (vr_adgunart.cpp: +x the barrel, +z up, +y the gun's left; the pistol grip
# about the origin as the burst rifle's is, its bottom about z -4) and packed from the same corner (x -29.9,
# y -6.170675, z -4.6), so its weapon settings (weapons.txt slot 59, its own since vr_wofs_version 84: slot 27's
# values, its own anchors printed here: the muzzle, the bayonet's mount under the muzzle ring) and the armed humanoids'
# grips hold it as they held the old recoloured rifle. The corner bounds it: the muzzle ring's flats are 6 from the
# axis (y >= -6.17).
#
# Each part is drawn from the mockup's side view (x 570..1058, y 367..568; the muzzle right) in its pixels: KX units a
# pixel along the barrel, KR across it (the barrel's width the corner's; the mockup's own stubby proportions).
#
# Usage: python Misc/quakevr/make_adgrenade.py [--out progs folder] [--skin preview.png]

import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import genguard  # noqa: E402
import make_fuelguns as fg  # noqa: E402  (its Build: lathes, rings, boxes, bars on a shelf-packed atlas; its paint)
from make_fuelguns import hash2, mix, shade, vnoise  # noqa: E402
from mdlgen import write_mdl  # noqa: E402

REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
CORNER = fg.CORNER
fg.DENSITY = 4.0  # texels a unit (the fuel guns' 3: this one is seen close in the hand)
fg.SKIN_W = 320

# ---------------------------------------------------------------------------------------------------------------------
# Paint (make_fuelguns.py's: colours 0..1, `at` the surface's place).

# (Rugged, his note "a bit too bright and cartoonish": dark, low-saturation iron and dulled brass; Quake's
# model light brightens a skin up to twice, and in the game it reads brighter than painted.)
IRON = (0.17, 0.15, 0.13)
RUST = (0.26, 0.16, 0.10)
RUST_RED = (0.30, 0.14, 0.08)
BRASS = (0.35, 0.26, 0.15)
BRASS_RUST = (0.25, 0.18, 0.11)
RIVET = (0.36, 0.29, 0.19)
GRIME = (0.08, 0.065, 0.05)


class Quantizer(fg.Quantizer):
    """make_fuelguns.py's, without the greys (1..15: lit up they read as white specks), the olive greens (48..63) and
    the blues (208..223): rusty iron and brass only ever take the palette's browns and reds (the base set already leaves
    out 112..207, the dull pink beiges 168..175 among them: rugged here is darker and grimier, not greyer)."""

    def __init__(self):
        super().__init__()
        for k in ("", "y"):
            self.sets[k] = [i for i in self.sets[k] if not (i < 16 or 48 <= i < 64 or 208 <= i < 224)]


fg.Quantizer = Quantizer  # (Build.skin's)


def rivets(c, at, count, row=0.5, every=2.4):
    """make_fuelguns.py's rivets, brass: `count` round a band (in its row `row`), or one every `every` units along a
    face."""
    D = fg.DENSITY
    if "theta" in at:
        u = at["theta"] * count
        du = (u - round(u)) * (2 * math.pi * at["r"] / count) * D
        dv = (at["t"] - row) * at["seg"] * D
    else:
        u = at["a"] / every
        du = (u - round(u)) * every * D
        dv = (at["b"] - at["h"] * row) * D
    d = du * du + dv * dv
    if d < 0.9:  # (small, dark: a worn head, a faint lit side)
        return shade(RIVET, 1.1 if du + dv < 0 else 0.8)
    if d < 2.2 and du + dv > 0:
        return shade(c, 0.55)  # its shadow
    return c


RED = (0.40, 0.11, 0.07)  # (faded, dirty)
WRAP = (0.34, 0.17, 0.10)
WRAP_DARK = (0.13, 0.07, 0.04)
SOOT = (0.06, 0.05, 0.04)


def mottled(x, y, base, metal, seed, red, redness):
    """Worn iron: broad blotches of rust over the metal, finer mottling, dark pits (never bright flecks: in the game
    they read as white specks)."""
    n = vnoise(x / 9.0, y / 9.0, seed) * 0.45 + vnoise(x / 4.0, y / 4.0, seed + 7) * 0.35 + \
        vnoise(x / 1.6, y / 1.6, seed + 9) * 0.2
    c = mix(metal, base, min(1.0, max(0.0, (n - 0.2) * 1.6)))
    r = vnoise(x / 5.0, y / 5.0, seed + 17)
    if r > redness:
        c = mix(c, red, min(1.0, (r - redness) * 3.0))
    g = vnoise(x / 7.0, y / 7.0, seed + 23)  # (grime smeared over it)
    c = mix(c, GRIME, max(0.0, g - 0.55) * 1.2)
    k = 0.88 + 0.18 * hash2(x, y, seed + 3)
    if hash2(x, y, seed + 11) > 0.93:
        k *= 0.6  # (pits)
    return shade(c, k)


def grimed(c, at, px=3.5):
    """Grime gathered along a band's or face's edges and corners, the edge itself worn dark: no clean lit line."""
    if "t" in at:
        e = min(at["t"], 1 - at["t"]) * at["seg"] * fg.DENSITY
    else:
        e = min(at["a"], at["w"] - at["a"], at["b"], at["h"] - at["b"]) * fg.DENSITY
    if e < px:
        return mix(c, GRIME, 0.55 * (1.0 - e / px))
    return c


def iron(x, y, seed=1):
    return mottled(x, y, RUST, IRON, seed, RUST_RED, 0.62)


def brass(x, y, seed=6):
    return mottled(x, y, BRASS_RUST, BRASS, seed, (0.30, 0.18, 0.10), 0.66)


def m_iron(x, y, at):
    return grimed(iron(x, y), at)


def m_iron_rivets(n, row=0.5, every=2.4):
    def f(x, y, at):
        return rivets(grimed(iron(x, y, 2), at), at, n, row=row, every=every)
    return f


def m_brass(x, y, at):
    return grimed(brass(x, y), at)


def m_brass_rivets(n, row=0.5, every=2.4):
    def f(x, y, at):
        return rivets(grimed(brass(x, y), at), at, n, row=row, every=every)
    return f


def m_brass_rivets2(every=2.4):
    """A face's rivets in two rows (the stock's plates)."""
    def f(x, y, at):
        c = grimed(brass(x, y, 7), at)
        return rivets(rivets(c, at, 0, row=0.25, every=every), at, 0, row=0.75, every=every)
    return f


def m_drum(red_from, red_to):
    """The drum: rusty iron, its seams, a red band painted round it from s `red_from` to `red_to` (chipped)."""
    def f(x, y, at):
        c = iron(x, y, 3)
        s = at["s"]
        if red_from <= s <= red_to:
            n = vnoise(x / 2.0, y / 2.0, 41)
            if n > 0.22:  # (chips: the iron under it)
                c = shade(mix(RED, RUST, 0.25 * vnoise(x / 5.0, y / 5.0, 42)), 0.85 + 0.3 * hash2(x, y, 43))
            edge = min(s - red_from, red_to - s) * fg.DENSITY
            if edge < 1.0:
                c = shade(c, 0.6)
        # (a dark seam down each facet's edge)
        th = at["theta"] * 8.0
        if abs(th - round(th)) * 2 * math.pi * at["r"] / 8.0 * fg.DENSITY < 0.7:
            c = shade(c, 0.6)
        return grimed(c, at)
    return f


def m_wrap(period):
    """The red-brown cord wrapped round the stock's grip: bands `period` units apart, a dark gap between them, each
    lit along its top."""
    def f(x, y, at):
        u = (at["s"] / period) % 1.0
        if u < 0.16:
            return shade(WRAP_DARK, 0.9 + 0.2 * hash2(x, y, 51))
        c = mix(WRAP, (0.42, 0.22, 0.13), vnoise(x / 2.0, y / 2.0, 52) * 0.5)
        k = 1.15 if u < 0.4 else (0.8 if u > 0.85 else 1.0)
        return shade(c, k * (0.9 + 0.2 * hash2(x, y, 53)))
    return f


def m_bore(x, y, at):
    """The bore's inside: soot, darkest deep in."""
    k = 0.8 + 0.3 * vnoise(x / 3.0, y / 3.0, 61)
    return shade(mix(SOOT, (0.16, 0.11, 0.08), 0.35 * hash2(x, y, 62)), k)


# ---------------------------------------------------------------------------------------------------------------------
# The launcher (the mockup's side view: the pistol grip's middle at x 790 the origin, the barrel's line at y 462).

KX = 0.09  # units a mockup pixel along the barrel
KR = 0.086  # units a mockup pixel across it
# (his polish, "slightly less chunky/thick barrel": the barrel, its muzzle ring and bore 18% thinner than drawn)
BARREL, RING, BORE = 46, 58, 37  # mockup pixels from the axis to their flats (drawn: 56, 70, 46)
GX, GY = 790.0, 462.0
AXIS_Z = 8.08  # the barrel's line (the burst rifle's muzzle's height)
FRONT_PX, BARREL_PX = 1058.0, 937.0  # the muzzle's face, the barrel's back
EXT = 30 * 0.09  # (his polish: the barrel a bit longer, 30 mockup pixels: 25% with its ring)
MUZZLE_X = (FRONT_PX - GX) * KX + EXT  # the mouth's face (slot 59's muzzle anchor 0.1 inside it)
OCT = math.cos(math.pi / 8)  # an octagon's flats' distance from its axis, its corners' 1


def X(px):
    return (px - GX) * KX + (EXT if px > BARREL_PX + 1 else 0.0)


def Z(py):
    return AXIS_Z - (py - GY) * KR


def R(px):
    return px * KR


def F(px):
    """An octagon's corner radius for its flats `px` mockup pixels from the axis."""
    return R(px) / OCT


def launcher():
    b = fg.Build()
    a = (0.0, 0.0, AXIS_Z)
    ax = (1.0, 0.0, 0.0)
    S = 8
    ph = 0.0  # (flats on top, the sides and the bottom)

    def lathe(profile, **kw):
        b.lathe(a, ax, profile, S, phase=ph, **kw)

    def ring(s0, s1, ri, ro, bev, mat, mat_side):
        """A collar round the barrel's line (Build.ring's, its flats lined up with the drum's)."""
        lathe([(s0, ri, mat_side), (s0, ro - bev, mat_side), (s0 + bev, ro, mat), (s1 - bev, ro, mat_side),
               (s1, ro - bev, mat_side), (s1, ri, None)])

    # The muzzle: the ring (its back face, a bevel, its riveted outside, its riveted face), the bore (its walls back to
    # a sooty end deep inside: dark, empty).
    # (his polish: the barrel and its ring 18% thinner than drawn, the bore with them)
    r_ring, r_bore, bev = F(RING), F(BORE), 0.45
    m0, m1 = X(1022), X(1058)
    bore_end = X(960)
    lathe([(m0, F(BARREL), m_brass), (m0, r_ring - bev, m_brass), (m0 + bev, r_ring, m_brass_rivets(16)),
           (m1 - bev, r_ring, m_brass), (m1, r_ring - bev, m_brass_rivets(16, 0.5)), (m1, r_bore, m_bore),
           (bore_end, r_bore, m_bore), (bore_end, 0.0, None)])
    # The barrel, the collar behind it (riveted), the drum's front face out to it. (Rings of vertices just outside the
    # collar and the muzzle ring too: the engine's ambient occlusion (vr_ao) is per vertex, and with only the ends,
    # buried in the collar and the ring, the whole long barrel came out black in the game.)
    lathe([(X(930), F(BARREL), m_iron), (X(937) + 0.25, F(BARREL), m_iron), (m0 - 0.25, F(BARREL), m_iron),
           (m0 + 0.1, F(BARREL), None)])
    ring(X(900), X(937), F(40), F(62), 0.35, m_brass_rivets(12), m_brass)
    # The drum (its red band), the riveted ring at its back.
    lathe([(X(790), F(58), m_drum(X(847), X(872))), (X(902), F(58), None)])
    ring(X(777), X(797), F(50), F(62), 0.35, m_brass_rivets(12), m_brass)
    # The rear block (chamfered at its back), the block on it.
    lathe([(X(738), 0.0, m_iron), (X(738), F(40), m_iron), (X(748), F(54), m_iron_rivets(8)), (X(779), F(54), None)])
    b.abox((X(744), -R(22), Z(424)), (X(772), R(22), Z(398)), [m_iron, m_iron, m_iron_rivets(0, 0.5, 1.6),
                                                               m_iron_rivets(0, 0.5, 1.6), None, m_iron])
    # The strap under the drum (riveted), the pistol grip under its back (raked back a little: the burst rifle's
    # grip's place, about the origin, its bottom at z -4), its trigger.
    b.abox((X(780), -R(27), Z(528)), (X(902), R(27), Z(506)), [m_brass, m_brass, m_brass_rivets(0, 0.5, 2.2),
                                                               m_brass_rivets(0, 0.5, 2.2), m_brass, None])
    gy, gt, gb = 1.25, Z(526), -4.0
    b.box([(-2.3, -gy, gb), (-2.3, gy, gb), (-1.5, gy, gt), (-1.5, -gy, gt),
           (0.7, -gy, gb), (0.7, gy, gb), (1.5, gy, gt), (1.5, -gy, gt)],
          [m_iron, m_iron, m_iron, m_iron, m_brass, None])
    b.beam((3.6, 0.0, gt - 0.1), (3.1, 0.0, gt - 1.9), 0.3, 0.3, fg.m_dark)
    # The carry handle: two arches across the gun (their legs on the drum, a bar across their tops) and the rail
    # between them along its top.
    top0, top1 = Z(383), Z(367)
    leg_y0, leg_y1 = R(19), R(29)
    for cx in (X(791), X(877)):
        hw = 0.8
        b.abox((cx - hw, -leg_y1, top0), (cx + hw, leg_y1, top1), m_iron)
        for sy in (-1, 1):
            b.abox((cx - hw, sy * leg_y0, Z(400)), (cx + hw, sy * leg_y1, top0), [m_iron, m_iron, m_iron, m_iron, None,
                                                                              None])
    b.abox((X(791) + 0.8, -R(10), top0 + 0.15), (X(877) - 0.8, R(10), top1), [None, None, m_iron, m_iron, m_iron,
                                                                              m_iron_rivets(0, 0.5, 2.0)])
    # The skeleton stock: the riveted arm sloping back and up from the rear block, the thin bar to the butt's top, the
    # butt plate, the lower bar from the butt's foot to the wrapped grip's foot.
    # (the stock as the mockup's, its pixels KR units along too: compact, its bars thick)
    def XS(px):
        return X(740) + (px - 740) * KR * 1.05

    side = (0.0, 1.0, 0.0)
    b.bar((XS(752), 0.0, Z(438)), (XS(676), 0.0, Z(416)), side, R(25), R(22), m_brass_rivets2(1.8))
    b.bar((XS(684), 0.0, Z(418)), (XS(598), 0.0, Z(430)), side, R(19), R(14), m_brass_rivets(0, 0.5, 2.0))
    b.bar((XS(586), 0.0, Z(418)), (XS(592), 0.0, Z(538)), side, R(25), 1.9, m_brass_rivets2(1.9))
    b.bar((XS(596), 0.0, Z(522)), (XS(650), 0.0, Z(552)), side, R(19), R(17), m_brass_rivets(0, 0.5, 2.0))
    # The wrapped grip (from its foot up into the arm), iron caps at its ends.
    g0, g1 = (XS(642), 0.0, Z(550)), (XS(714), 0.0, Z(436))
    d = fg.norm(fg.sub(g1, g0))
    L = math.sqrt(fg.dot(fg.sub(g1, g0), fg.sub(g1, g0)))
    rg = R(23)
    rc = rg * 1.15
    b.lathe(g0, d, [(0.0, 0.0, m_iron), (0.0, rc, m_iron), (0.9, rc, m_iron), (0.9, rg, m_wrap(1.15)),
                    (L - 0.9, rg, m_iron), (L - 0.9, rc, m_iron), (L, rc, None)], S, up=(1.0, 0.0, 0.0), phase=ph,
            dens=1.4)
    return b, {"muzzle_av": (MUZZLE_X - 0.1, 0.0, AXIS_Z),
               "bayonet mount (mnt_x, mnt_z: under the muzzle ring)": (MUZZLE_X - 0.4, 0.0, AXIS_Z - R(RING) - 0.35),
               "pistol grip": (0.0, 0.0, (gt + gb) / 2),
               "drum's front, under (off hand)": (X(890), 0.0, Z(528)), "handle": (X(834), 0.0, Z(375))}


def main():
    args = sys.argv[1:]
    out_dir = os.path.join(REPO, "quakevr", "progs")
    preview = None
    if "--out" in args:
        i = args.index("--out")
        out_dir = args[i + 1]
        del args[i:i + 2]
    if "--skin" in args:
        i = args.index("--skin")
        preview = args[i + 1]
        del args[i:i + 2]
    path = os.path.join(out_dir, "vr_adgrenade.mdl")
    guard = genguard.Guard("make_adgrenade.py", [path])
    b, anchors = launcher()
    skin, pal = b.skin()
    # The top left texel black: the engine's Mod_FloodFillSkin fills the region of the top left texel's colour joined to
    # it with black (the barrel's shelf starts there).
    skin = bytes([0]) + skin[1:]
    write_mdl(path, b.mesh, [skin], "gun", origin=CORNER)
    lo = [min(v[0][k] for v in b.mesh.verts) for k in range(3)]
    hi = [max(v[0][k] for v in b.mesh.verts) for k in range(3)]
    print("%s: %d triangles, %d vertices, skin %dx%d, box %s .. %s" % (
        os.path.basename(path), len(b.mesh.tris), len(b.mesh.verts), fg.SKIN_W, b.mesh.skin_h,
        " ".join("%.2f" % v for v in lo), " ".join("%.2f" % v for v in hi)))
    for k, v in anchors.items():
        print("  %s %.4f %.4f %.4f" % (k, *v))
    if preview:
        from PIL import Image
        im = Image.new("RGB", (fg.SKIN_W, b.mesh.skin_h))
        im.putdata([tuple(int(c * 255) for c in pal[i]) for i in skin])
        im.resize((fg.SKIN_W * 2, b.mesh.skin_h * 2), Image.NEAREST).save(preview)
    guard.finish()


if __name__ == "__main__":
    main()
