#!/usr/bin/env python3
# make_rocketlauncher.py -- AD's rocket soldier's one-use launcher (WID_ADROCKET, "progs/v_gruntgun.mdl#adv0") as a model
# of its own, built from the author's mockup (review/rocketmodel/mockup.webp) with his changes (Vittorio, 2026-12-04):
# kept the general shape and rusty tube, the leather strap on top, the side-mounted magazine and its place, the rivets
# and rings and the colouring; the magazine fully closed (no rockets showing), the muzzle an open, empty tube (no rocket
# in it), and a small pistol grip underneath like the other guns'.
#
# One long octagonal rusty iron tube: a flared bell at the back (open, dark inside), a sleeve and a riveted brass ring in
# front of it, faded yellow and red painted bands, a thin iron band in the middle, a riveted brass ring, the wrapped
# leather cord (the front hand's place), the riveted muzzle ring round the open, empty bore. A leather carry strap over
# the top, its back end on a short chain from a lug on the rear ring, its front end through an iron loop on the front
# ring. A boxy riveted iron magazine on the gun's right side, angled up towards the muzzle as in the mockup, closed by a
# riveted plate, with iron bands round its ends. The pistol grip (the flamethrower's size and rake), a trigger and guard.
#
# Laid in the AD rifle variants' model space and packed from their corner, as make_fuelguns.py's guns (+x the tube,
# towards the muzzle; +z up; +y the gun's left; the pistol grip's middle at the origin, its bottom about z -3.9; nothing
# past x -29.9, y -6.17, z -4.6), drawn from the mockup's upper side view in its pixels (K units a pixel; the grip's
# middle at mockup x GX, the tube's line at mockup y CY). It shares make_fuelguns.py's builder and paints (Build, the
# rusty iron, rivets, brass, soot), one skin in the Quake palette. The anchors printed go to quakevr/data/weapons.txt
# (slot 58) and vr_adgunart.cpp.
#
# Usage: python Misc/quakevr/make_rocketlauncher.py [--out progs folder] [--skin preview prefix]
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import genguard  # noqa: E402
import make_fuelguns as fg  # noqa: E402
from make_fuelguns import Build, edged, hash2, mix, rusty, shade, vnoise  # noqa: E402
from mdlgen import write_mdl  # noqa: E402

K = 0.08  # units a mockup pixel
GX, CY = 795.0, 128.0  # the grip's middle (mockup x), the tube's line (mockup y)
ZA = 7.2  # the tube's line (z)
SIDES = 8  # the tube and its rings: octagons, a flat facet on top
PHASE = 0.0  # (Build.lathe: 0 puts a flat facet on top, the sides and the bottom)


def X(px):
    return (px - GX) * K


def Z(py):
    return ZA + (CY - py) * K


def R(px):
    return px * K


# ---------------------------------------------------------------------------------------------------------------------
# Paint (make_fuelguns.py's conventions: colours 0..1, a 4th item "y" lets the palette's yellows in).

LEATHER = (0.34, 0.20, 0.10)
LEATHER_DARK = (0.20, 0.11, 0.06)
YELLOW = (0.66, 0.50, 0.16)
PAINT_RED = (0.52, 0.12, 0.06)
# (the mockup's tube: a dark brown iron, rust in orange-brown blotches, little grey)
TUBE = dict(base=(0.36, 0.22, 0.13), iron=(0.27, 0.21, 0.16), red=(0.50, 0.25, 0.11), redness=0.74)


def facet_rivets(c, at, count, row=0.5):
    """Rivets in the middle of each facet of an octagonal band (fg.rivets puts them on its corners)."""
    at2 = dict(at)
    at2["theta"] = (at["theta"] + 0.5 / count) % 1.0
    return fg.rivets(c, at2, count, row)


def m_tube(x, y, at):
    """The tube's rusty iron, its faded yellow and red bands across it (by its place along the tube)."""
    c = rusty(x, y, seed=41, **TUBE)
    s = at["s"]
    band = None
    if X(815) <= s < X(845):
        band, kind = YELLOW, "y"
    elif X(848) <= s < X(910):
        band, kind = PAINT_RED, ""
    if band is not None:
        wear = vnoise(x / 3.0, y / 3.0, 43) * 0.7 + hash2(x, y, 44) * 0.3
        if wear < 0.62:  # (worn off: the rust shows through)
            p = shade(mix(band, c, 0.25 + 0.35 * wear), 0.9 + 0.2 * hash2(x, y, 45))
            return edged(p + (kind,), at) if kind else edged(p, at)
    return edged(c, at)


def m_iron_dark(x, y, at):
    return edged(rusty(x, y, base=(0.33, 0.21, 0.12), iron=(0.30, 0.28, 0.25), seed=47), at)


def m_bell(x, y, at):
    return edged(rusty(x, y, seed=48, **TUBE), at)


def m_brass_rivets(n):
    def f(x, y, at):
        return facet_rivets(fg.m_brass(x, y, at), at, n)
    return f


def m_iron_rivets8(n):
    def f(x, y, at):
        return facet_rivets(edged(rusty(x, y, seed=49), at), at, n)
    return f


def m_wrap(x, y, at):
    """Leather cord wound round the tube: turns about 0.45 units apart, a slight helix, dark between them."""
    f = (at["s"] / 0.45 + at["theta"] * 0.5) % 1.0
    n = vnoise(x / 3.0, y / 3.0, 51)
    c = mix(LEATHER_DARK, LEATHER, 0.55 + 0.45 * n)
    if f < 0.16:
        c = shade(c, 0.45)
    elif 0.3 < f < 0.55:
        c = shade(c, 1.18)
    if hash2(x, y, 52) > 0.93:
        c = shade(c, 0.75)
    return shade(c, 0.92 + 0.16 * hash2(x, y, 53))


def m_strap(x, y, at):
    """The carry strap's leather: worn, its long edges stitched."""
    n = vnoise(x / 4.0, y / 4.0, 55)
    c = shade(mix(LEATHER_DARK, (0.40, 0.24, 0.12), 0.45 + 0.5 * n), 0.9 + 0.2 * hash2(x, y, 56))
    if "a" in at:
        e = min(at["a"], at["w"] - at["a"]) * fg.DENSITY
        if 1.0 <= e < 2.0 and int(at["b"] * fg.DENSITY) % 3 == 0:
            c = mix(c, (0.62, 0.52, 0.36), 0.6)  # (the stitches)
    return edged(c, at)


def m_lid(x, y, at):
    """The magazine's closed outer plate: a riveted iron frame round a plate with a recessed seam and a latch."""
    a, b, w, h = at["a"], at["b"], at["w"], at["h"]
    c = rusty(x, y, seed=57, **TUBE)
    e = min(a, w - a, b, h - b)
    if e < 0.55:  # the frame, riveted: along its long sides every 2.4 units, one in the middle of each end
        c = shade(rusty(x, y, base=(0.42, 0.28, 0.14), iron=(0.40, 0.36, 0.30), seed=58), 1.05)
        if a < 0.55 or a > w - 0.55:
            ra, rb = (0.275 if a < 0.55 else w - 0.275), 0.6 + round((b - 0.6) / 2.4) * 2.4
        else:
            ra, rb = w * 0.5, (0.275 if b < 0.55 else h - 0.275)
        du, dv = (a - ra) * fg.DENSITY, (b - rb) * fg.DENSITY
        d = du * du + dv * dv
        if d < 1.6:
            c = shade(mix(c, (0.66, 0.58, 0.46), 0.55), 1.4 if du + dv < 0 else 0.95)
        elif d < 3.6 and du + dv > 0:
            c = shade(c, 0.45)
    elif e < 0.7:
        c = shade(c, 0.5)  # (the plate's edge in the frame)
    elif abs(a - w * 0.5) < 0.12:
        c = shade(c, 0.55)  # (its seam)
    elif abs(a - w * 0.5) < 0.8 and abs(b - h * 0.5) < 0.5:
        c = shade(mix(c, (0.44, 0.40, 0.34), 0.5), 1.1)  # (its latch)
    return edged(c, at)


def m_mag(x, y, at):
    return edged(rusty(x, y, seed=59, **TUBE), at)


def m_band(x, y, at):
    return fg.rivets(edged(rusty(x, y, base=(0.40, 0.27, 0.13), iron=(0.40, 0.35, 0.28), seed=60), at), at, 1, every=1.6)


# ---------------------------------------------------------------------------------------------------------------------

def rocket():
    b = Build()
    a = (0.0, 0.0, ZA)
    ax = (1.0, 0.0, 0.0)

    def lathe(profile, sides=SIDES, dens=1.0):
        b.lathe(a, ax, profile, sides, phase=PHASE, dens=dens)

    def ring(px0, px1, ri, ro, bevel, mat, mat_side=None):
        """A collar round the tube (b.ring, its facets lined up with the tube's)."""
        s0, s1, ms = X(px0), X(px1), mat_side or mat
        lathe([(s0, ri, ms), (s0, ro - bevel, ms), (s0 + bevel, ro, mat), (s1 - bevel, ro, ms), (s1, ro - bevel, ms),
               (s1, ri, None)])

    # The bell at the back: its rim (open), the flare to the sleeve, the sleeve; inside it dark down to a plug.
    lathe([(X(600), R(76), m_bell), (X(600), R(82), m_bell), (X(612), R(81), m_bell), (X(690), R(53), m_bell),
           (X(745), R(53), None)])
    lathe([(X(700), R(46), fg.m_soot), (X(604), R(76), fg.m_soot), (X(600), R(76), None)])  # (its inside)
    lathe([(X(700), 0.0, fg.m_soot), (X(700), R(46), None)])
    # The rear ring (brass, riveted); the tube, its painted bands; a thin iron band in the middle.
    ring(745, 782, R(45), R(60), R(4), m_brass_rivets(SIDES), fg.m_brass)
    lathe([(X(782), R(45), m_tube), (X(1097), R(45), None)])
    ring(958, 972, R(45), R(51), 0.0, m_iron_dark)
    # The front ring (brass, riveted), the wrapped leather cord, the muzzle ring round the open bore (its face the rim).
    ring(1095, 1133, R(45), R(58), R(4), m_brass_rivets(SIDES), fg.m_brass)
    lathe([(X(1133), R(45), m_wrap), (X(1140), R(50), m_wrap), (X(1208), R(50), m_wrap), (X(1215), R(45), None)])
    ring(1213, 1262, R(38), R(58), R(4), m_iron_rivets8(SIDES), m_iron_dark)
    lathe([(X(1262), R(38), fg.m_soot), (X(1180), R(38), fg.m_soot), (X(1180), 0.0, None)])  # (the empty bore)
    # The carry strap: a lug on the rear ring, a short chain up to the strap's back end; the strap arching over the
    # top to an iron loop standing on the front ring.
    top_rear, top_front = Z(CY - 60), Z(CY - 58)
    b.abox((X(762), -R(6), top_rear - 0.2), (X(780), R(6), top_rear + R(10)), fg.m_iron)
    chain = [(771, 62), (786, 52), (801, 44), (818, 38)]
    for i in range(len(chain) - 1):
        p0, p1 = (X(chain[i][0]), 0.0, Z(chain[i][1])), (X(chain[i + 1][0]), 0.0, Z(chain[i + 1][1]))
        side = (0.0, 1.0, 0.0) if i % 2 == 0 else (0.0, 0.0, 1.0)
        b.bar(p0, p1, side, R(7), R(2.5), fg.m_iron)
    strap = [(812, 40), (860, 34), (935, 31), (1010, 33), (1062, 39), (1090, 48)]
    for i in range(len(strap) - 1):
        p0, p1 = (X(strap[i][0]), 0.0, Z(strap[i][1])), (X(strap[i + 1][0]), 0.0, Z(strap[i + 1][1]))
        b.bar(p0, p1, (0.0, 1.0, 0.0), R(12), R(4), m_strap)
    b.bar((X(1094), 0.0, top_front - 0.2), (X(1090), 0.0, Z(43)), (0.0, 1.0, 0.0), R(12), R(4), fg.m_iron)
    # The magazine on the right side (-y): a box angled up towards the muzzle (the mockup's: its upper back corner at
    # (840, 190), 228 pixels long, 76 high, 19.7 degrees), its inner face against the tube's side; the riveted plate
    # closing its outer face; iron bands round both ends.
    ang = math.atan2(77.0, 215.0)
    u = (math.cos(ang), -math.sin(ang))  # (along it, mockup pixels: y down)
    n = (math.sin(ang), math.cos(ang))  # (down across it)
    L, H = 228.0, 76.0
    p0 = (840.0, 190.0)

    def mpt(along, down, y):
        px = p0[0] + u[0] * along + n[0] * down
        py = p0[1] + u[1] * along + n[1] * down
        return (X(px), y, Z(py))

    def mbox(a0, a1, d0, d1, y_in, y_out, mats):
        b.box([mpt(a0, d0, y_out), mpt(a0, d0, y_in), mpt(a0, d1, y_in), mpt(a0, d1, y_out),
               mpt(a1, d0, y_out), mpt(a1, d0, y_in), mpt(a1, d1, y_in), mpt(a1, d1, y_out)], mats)

    y_in, y_out = -3.0, -5.8
    mbox(0.0, L, 0.0, H, y_in, y_out, m_mag)
    e = 0.9 / K  # (the plate's inset from the edges, pixels)
    mbox(e, L - e, e, H - e, y_out + 0.05, -5.92, [m_mag, m_mag, m_lid, None, m_mag, m_mag])
    for a0, a1 in ((10.0, 26.0), (L - 26.0, L - 10.0)):
        mbox(a0, a1, -2.0, H + 2.0, y_in + 0.05, -6.05, m_band)
    # The pistol grip under the rear ring (the flamethrower's size and rake), a trigger and its guard.
    gw = R(20)
    z0, z1 = -3.91, 4.2
    b.box([(-1.785, -gw, z0), (-1.785, gw, z0), (-1.326, gw, z1), (-1.326, -gw, z1),
           (1.275, -gw, z0), (1.275, gw, z0), (1.581, gw, z1), (1.581, -gw, z1)],
          [fg.m_dark, fg.m_dark, fg.m_iron, fg.m_iron, fg.m_dark, fg.m_dark])
    b.beam((2.35, 0.0, 3.4), (2.85, 0.0, 1.7), R(4), R(4), fg.m_dark)
    b.beam((4.4, 0.0, 3.8), (4.2, 0.0, 0.9), R(3), R(3), fg.m_iron)
    b.beam((4.2, 0.0, 0.9), (1.45, 0.0, 0.75), R(3), R(3), fg.m_iron)
    anchors = {
        "muzzle_av": (X(1262), 0.0, ZA),
        "back blast (the bell's mouth)": (X(600), 0.0, ZA),
        "wrap (off hand), its underside": (X(1174), 0.0, ZA - R(50)),
        "bayonet mount (under the muzzle ring)": (X(1240), 0.0, ZA - R(58)),
    }
    return b, anchors


def main():
    args = sys.argv[1:]
    out_dir = os.path.join(fg.REPO, "quakevr", "progs")
    preview = None
    if "--out" in args:
        i = args.index("--out")
        out_dir = args[i + 1]
        del args[i:i + 2]
    if "--skin" in args:
        i = args.index("--skin")
        preview = args[i + 1]
        del args[i:i + 2]
    path = os.path.join(out_dir, "vr_rocketlauncher.mdl")
    guard = genguard.Guard("make_rocketlauncher.py", [path])
    b, anchors = rocket()
    skin, pal = b.skin()
    write_mdl(path, b.mesh, [skin], "gun", origin=fg.CORNER)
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
        im.putdata([(255, 0, 255) if i == 255 else tuple(int(c * 255) for c in pal[i]) for i in skin])
        im.resize((fg.SKIN_W * 2, b.mesh.skin_h * 2), Image.NEAREST).save("%s_rocket.png" % preview)
    guard.finish()


if __name__ == "__main__":
    main()
