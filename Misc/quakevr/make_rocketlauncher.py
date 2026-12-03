#!/usr/bin/env python3
# make_rocketlauncher.py -- AD's rocket soldier's one-use launcher (WID_ADROCKET, "progs/v_gruntgun.mdl#adv0") as a model
# of its own, built from the author's mockup (review/rocketmodel/mockup.webp) with his changes (Vittorio, 2026-12-04):
# kept the general shape and rusty tube, the leather strap on top, the side-mounted magazine and its place, the rivets
# and rings and the colouring; the magazine fully closed (no rockets showing), the muzzle an open, empty tube (no rocket
# in it), and a small pistol grip underneath like the other guns'. Polished (his note, 2026-12-04: "it looks very
# different from the mockup, especially the main body"): the mockup's colours sampled (a dark brown rusty tube mottled
# grey-brown with dark pits, few distinct bands), its proportions measured (a thick octagonal tube, chunky brass
# collars standing proud with big rivets, the bell flaring to its full width), a thick ridged leather wrap, a wide flat
# strap on iron loops and chain links, a bigger dark magazine with a raised riveted frame. The magazine again (his note,
# 2026-12-05: "angled like this in view, attached to the riveted rings, and much thicker (it is supposed to be big
# enough to contain rockets)", the mockup's first-person panel): a deep box parallel to the tube on its right, seated
# between the two brass collars, which wrap over it.
#
# One long octagonal rusty iron tube: a flared bell at the back (open, dark inside), a sleeve and a riveted brass collar
# in front of it, a wide faded yellow band, a red band with thin yellow edges, a thin iron band in the middle, a narrow
# red and yellow stripe before the riveted brass front collar, the wrapped leather cord (its ridges real; the front
# hand's place), the riveted iron muzzle ring round the open, empty bore. A wide leather carry strap over the top, its
# back end on two chain links from an iron loop on the rear collar, its front end over an iron loop on the front collar.
# A deep, closed, dark iron magazine box on the gun's right side, parallel to the tube (its top edge at the tube's line,
# as deep out from the tube as two thirds of its width), from the rear brass collar to the front one, each collar's
# riveted plates wrapping over it; its outer face a closed plate between raised riveted rails. The pistol grip (the
# flamethrower's size and rake), dark, a trigger and guard.
#
# Laid in the AD rifle variants' model space, as make_fuelguns.py's guns (+x the tube, towards the muzzle; +z up; +y the
# gun's left; the pistol grip's middle at the origin, its bottom about z -3.9), drawn from the
# mockup's upper side view in its pixels (K units a pixel; the grip's middle at mockup x GX, the tube's line at mockup y
# CY). The magazine reaches past their packing corner's y (-6.17), so the file is packed from a corner moved out to it
# and every point moved by (corner - packed corner) (1 - slot 58's Scale), as vr_adweapons.cpp's keepScale: drawn at
# that Scale about its own corner, every point lands where it would about the AD rifles' corner (slot 58's hand,
# hotspots and offsets keep their places); the anchors printed are the moved ones. It shares make_fuelguns.py's builder
# (Build) and soot; its paints are its own, from the mockup's colours, one
# mockup's upper side view in its pixels (K units a pixel; the grip's middle at mockup x GX, the tube's line at mockup y
# CY). It shares make_fuelguns.py's builder (Build) and soot; its paints are its own, from the mockup's colours, one
# skin in the Quake palette. The anchors printed go to quakevr/data/weapons.txt (slot 58) and vr_adgunart.cpp.
#
# Usage: python Misc/quakevr/make_rocketlauncher.py [--out progs folder] [--skin preview prefix]
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import genguard  # noqa: E402
import make_fuelguns as fg  # noqa: E402
from make_fuelguns import Build, hash2, mix, shade, vnoise  # noqa: E402
from mdlgen import add, cross, mul, norm, sub, write_mdl  # noqa: E402

K = 0.08  # units a mockup pixel
GX, CY = 795.0, 128.0  # the grip's middle (mockup x), the tube's line (mockup y)
ZA = 7.2  # the tube's line (z)
SIDES = 8  # the tube and its rings: octagons, a flat facet on top
PHASE = 0.0  # (Build.lathe: 0 puts a flat facet on top, the sides and the bottom)
FINE = 2.0  # the collars', the magazine's and the loops' texel density's share (their rivets round)
SLOT_SCALE = 0.39  # slot 58's Scale (weapons.txt): the corner move's (main)


def X(px):
    return (px - GX) * K


def Z(py):
    return ZA + (CY - py) * K


def R(px):
    return px * K


# ---------------------------------------------------------------------------------------------------------------------
# Paint: the mockup's colours (scratch measurements of its side view: each region's mean, its darkest and lightest
# fifths), as make_fuelguns.py paints them (0..1; the skin keeps fg.SKIN_LIGHT of them, Quake's light brightening).

TUBE_DARK, TUBE_LIGHT = (0.22, 0.15, 0.11), (0.50, 0.40, 0.33)  # (its mean 0.37 0.29 0.24 mid-tube, darker to the back)
RUST = (0.42, 0.24, 0.13)
YELLOW_DARK, YELLOW_LIGHT = (0.40, 0.24, 0.09), (0.84, 0.56, 0.24)
RED_DARK, RED_LIGHT = (0.28, 0.09, 0.07), (0.64, 0.20, 0.15)
BRASS_DARK, BRASS_LIGHT = (0.30, 0.19, 0.09), (0.70, 0.52, 0.32)
IRON_DARK, IRON_LIGHT = (0.18, 0.12, 0.08), (0.52, 0.43, 0.34)
WRAP_DARK, WRAP_LIGHT = (0.11, 0.06, 0.03), (0.40, 0.23, 0.12)
STRAP_DARK, STRAP_LIGHT = (0.20, 0.11, 0.06), (0.48, 0.30, 0.17)
MAG_DARK, MAG_LIGHT = (0.08, 0.06, 0.04), (0.25, 0.18, 0.13)
RIVET = (0.66, 0.60, 0.50)


class RocketQuantizer(fg.Quantizer):
    """make_fuelguns.py's palette choice, with the warm grey-browns this gun's mockup is painted in let in (the beige
    ramp 160..175, the darker skin-tone browns 112..127: its tube's 0.37 0.29 0.24 is 0x5f4b3b), and the olives
    (48..63: green on a model) left out. Neither set takes the greys (1..15): lit up in game they read as white specks
    (as make_adgrenade.py's)."""

    def __init__(self):
        super().__init__()
        self.sets["b"] = [i for i in self.sets[""] if i >= 16]
        self.sets[""] = [i for i in range(16, 224) if not (32 <= i < 64 or 128 <= i < 160 or 176 <= i < 208)]


class RocketBuild(Build):
    def skin(self):
        made = fg.Quantizer
        fg.Quantizer = RocketQuantizer  # (Build.skin quantizes with make_fuelguns.Quantizer)
        try:
            return super().skin()
        finally:
            fg.Quantizer = made


def mottled(x, y, dark, light, seed, rust=0.0, at_dark=0.0):
    """The mockup's metal: smooth blotches between `dark` and `light` (no texel noise to speak of), rust blotches
    (`rust`: how much), dark pits; `at_dark` darkens it all."""
    n = vnoise(x / 7.0, y / 7.0, seed) * 0.55 + vnoise(x / 3.0, y / 3.0, seed + 5) * 0.3 + hash2(x, y, seed + 1) * 0.15
    c = mix(dark, light, min(1.0, max(0.0, (n - 0.15) * 1.45)) * (1.0 - at_dark))
    if rust:
        r = vnoise(x / 5.0, y / 5.0, seed + 9)
        if r > 0.62:
            c = mix(c, RUST, min(1.0, (r - 0.62) * 3.0) * rust)
    h = hash2(x, y, seed + 3)
    if h > 0.965:
        c = shade(c, 0.5)  # (pits)
    elif h > 0.955:
        c = shade(c, 0.7)
    return c


def lined(c, at, units=0.17):
    """A dark line along a band's or face's edges (units wide), a lighter one inside it."""
    if "t" in at:
        e = min(at["t"], 1 - at["t"]) * at["seg"]
    else:
        e = min(at["a"], at["w"] - at["a"], at["b"], at["h"] - at["b"])
    if e < units:
        return shade(c, 0.45)
    if e < units * 2:
        return shade(c, 1.15)
    return c


def rivet(c, du, dv, radius=0.45):
    """A big round rivet at (du, dv) units from its middle: a lit dome, its shadow down-right."""
    d = math.hypot(du, dv)
    if d < radius:
        k = 1.35 if du + dv < -radius * 0.2 else (0.8 if du + dv > radius * 0.5 else 1.05)
        return shade(mix(c, RIVET, 0.6), k)
    if d < radius * 1.45 and du + dv > 0:
        return shade(c, 0.4)
    return c


def facet_rivets(c, at, count, row=0.5, radius=0.45):
    """One rivet in the middle of each facet of an octagonal band (in its row `row`)."""
    u = (at["theta"] * count) % 1.0 - 0.5
    return rivet(c, u * 2 * math.pi * at["r"] / count, (at["t"] - row) * at["seg"], radius)


def m_tube(x, y, at):
    """The tube: the mottled rusty brown (darker towards the bell), its painted bands by its place along it: a wide
    faded yellow band behind, a red one with thin yellow edges, a narrow yellow-red-yellow stripe before the front
    collar."""
    s = at["s"]
    back = min(1.0, max(0.0, (X(900) - s) / (X(900) - X(700))))
    c = mottled(x, y, TUBE_DARK, TUBE_LIGHT, 41, rust=0.55, at_dark=0.3 * back)
    band = None
    for p0, p1, kind in ((812, 842, "y"), (846, 851, "y"), (851, 903, "r"), (903, 908, "y"),
                         (1064, 1069, "y"), (1069, 1084, "r"), (1084, 1089, "y")):
        if X(p0) <= s < X(p1):
            band = kind
    if band:
        wear = vnoise(x / 2.5, y / 2.5, 43) * 0.75 + hash2(x, y, 44) * 0.25
        if wear < 0.7:  # (worn through to the rust elsewhere)
            n = vnoise(x / 5.0, y / 5.0, 45) * 0.7 + hash2(x, y, 46) * 0.3
            p = mix(YELLOW_DARK, YELLOW_LIGHT, 0.25 + 0.6 * n) if band == "y" else mix(RED_DARK, RED_LIGHT, 0.3 + 0.6 * n)
            return lined(mix(p, c, 0.15 + 0.25 * wear), at) + ("b",)
    return lined(c, at)


def brassy(f):
    """A paint quantized without the beige and skin-tone ramps (brass, paint and leather turn pink in them)."""
    def g(x, y, at):
        return tuple(f(x, y, at)[:3]) + ("b",)
    return g


def m_bell(x, y, at):
    return lined(mottled(x, y, TUBE_DARK, TUBE_LIGHT, 48, rust=0.5, at_dark=0.35), at)


def m_rim(x, y, at):
    return lined(mottled(x, y, IRON_DARK, IRON_LIGHT, 49, at_dark=0.45), at)


def m_brass(x, y, at):
    return lined(mottled(x, y, BRASS_DARK, BRASS_LIGHT, 50, rust=0.25), at)


def m_brass_rivets(x, y, at):
    return facet_rivets(m_brass(x, y, at), at, SIDES)


def m_iron(x, y, at):
    return lined(mottled(x, y, IRON_DARK, IRON_LIGHT, 51, rust=0.3), at)


def m_iron_rivets(x, y, at):
    return facet_rivets(m_iron(x, y, at), at, SIDES)


def m_wrap(x, y, at):
    """The thick leather cord: each ridge lit on its crown, dark in its grooves, twisted strands across it."""
    crown = min(1.0, max(0.0, (at["r"] - R(54)) / (R(60) - R(54))))
    n = vnoise(x / 3.0, y / 3.0, 52)
    c = mix(WRAP_DARK, WRAP_LIGHT, 0.15 + 0.55 * crown + 0.3 * n)
    f = (at["theta"] * 24 + at["s"] / 0.3) % 1.0
    if f < 0.22:
        c = shade(c, 0.6)  # (the strands' twist)
    if hash2(x, y, 53) > 0.95:
        c = shade(c, 0.7)
    return c


def m_strap(x, y, at):
    """The carry strap's leather: worn, darker at its edges, its long edges stitched."""
    c = mottled(x, y, STRAP_DARK, STRAP_LIGHT, 55)
    if "a" in at:
        e = min(at["a"], at["w"] - at["a"])
        if e < 0.12:
            c = shade(c, 0.55)
        elif 0.2 < e < 0.3 and int(at["b"] / 0.25) % 2 == 0:
            c = mix(c, (0.62, 0.52, 0.36), 0.55)  # (the stitches)
    return c


def m_mag(x, y, at):
    return lined(mottled(x, y, MAG_DARK, MAG_LIGHT, 57, rust=0.35), at)


def m_plate(x, y, at):
    """The magazine's closed outer plate: dark iron, a recessed seam along it, a latch in its middle."""
    a, b, w, h = at["a"], at["b"], at["w"], at["h"]
    c = mottled(x, y, MAG_DARK, MAG_LIGHT, 58, rust=0.35)
    if abs(a - w * 0.5) < 0.1:
        c = shade(c, 0.45)
    elif abs(a - w * 0.5) < 0.18:
        c = shade(c, 1.2)
    elif abs(a - w * 0.5) < 0.7 and abs(b - h * 0.5) < 0.55:
        c = lined(mottled(x, y, IRON_DARK, IRON_LIGHT, 59), {"a": a - w * 0.5 + 0.7, "b": b - h * 0.5 + 0.55,
                                                             "w": 1.4, "h": 1.1})
    return lined(c, at, 0.12)


def m_frame(x, y, at):
    """The magazine's raised frame: iron, a rivet every 2.2 units along it."""
    c = lined(mottled(x, y, IRON_DARK, IRON_LIGHT, 60, rust=0.3), at, 0.1)
    if "a" in at and at["w"] > 0.3 and at["h"] > 0.3:
        long_a = at["w"] >= at["h"]
        along, across = (at["a"], at["b"]) if long_a else (at["b"], at["a"])
        length, width = (at["w"], at["h"]) if long_a else (at["h"], at["w"])
        n = max(1, int(length / 2.2))
        step = length / n
        k = min(n - 1, int(along / step))
        c = rivet(c, along - (k + 0.5) * step, across - width * 0.5, min(0.3, width * 0.42))
    return c


def riveted(f, step=2.2, radius=0.45):
    """A box face's paint `f` with a row of big rivets down its middle, one every `step` units along its long side."""
    def g(x, y, at):
        c = f(x, y, at)
        if "a" in at and at["w"] > 0.5 and at["h"] > 0.5:
            long_a = at["w"] >= at["h"]
            along, across = (at["a"], at["b"]) if long_a else (at["b"], at["a"])
            length, width = (at["w"], at["h"]) if long_a else (at["h"], at["w"])
            n = max(1, int(length / step))
            k = min(n - 1, int(along / (length / n)))
            c = rivet(c[:3], along - (k + 0.5) * length / n, across - width * 0.5, min(radius, width * 0.4)) + c[3:]
        return c
    return g


def m_grip(x, y, at):
    return lined(mottled(x, y, (0.10, 0.07, 0.05), (0.26, 0.18, 0.12), 61), at)


# ---------------------------------------------------------------------------------------------------------------------

def rocket():
    b = RocketBuild()
    a = (0.0, 0.0, ZA)
    ax = (1.0, 0.0, 0.0)

    def lathe(profile, sides=SIDES, dens=1.0):
        b.lathe(a, ax, profile, sides, phase=PHASE, dens=dens)

    def collar(px0, px1, ri, ro, bevel, mat, mat_side):
        """A collar round the tube standing proud of it, its edges chamfered, its facets lined up with the tube's."""
        s0, s1 = X(px0), X(px1)
        lathe([(s0, ri, mat_side), (s0, ro - bevel, mat_side), (s0 + bevel, ro, mat), (s1 - bevel, ro, mat_side),
               (s1, ro - bevel, mat_side), (s1, ri, None)], dens=FINE)

    def bar(p0, p1, side, hw, hh, mat):
        b.bar(p0, p1, side, hw, hh, mat)

    def link(p0, p1, e, hw, t, mat):
        """A chain link (or loop): a flat rectangle of four bars from p0 to p1, `hw` wide either side along `e`."""
        d = norm(sub(p1, p0))
        n = cross(d, e)
        c = [add(p0, mul(e, -hw)), add(p1, mul(e, -hw)), add(p1, mul(e, hw)), add(p0, mul(e, hw))]
        for i in range(4):
            bar(c[i], c[(i + 1) % 4], n, t, t, mat)

    def P(px, py, y=0.0):
        return (X(px), y, Z(py))

    # The bell at the back: its rim (open, dark iron), the flare to the sleeve, the sleeve; inside dark down to a plug.
    # (Radii: an octagon's corners, its flat sides at 0.924 of them; the mockup's heights are flat to flat: its tube
    # 117 pixels, the bell's mouth 160, the collars 126-137.)
    lathe([(X(600), R(73), m_rim), (X(600), R(83.4), m_rim), (X(612), R(83.4), m_bell), (X(642), R(82), m_bell),
           (X(672), R(74), m_bell), (X(702), R(63), None)])
    lathe([(X(706), R(54), fg.m_soot), (X(607), R(71), fg.m_soot), (X(600), R(73), None)])  # (its inside)
    lathe([(X(706), 0.0, fg.m_soot), (X(706), R(54), None)])
    # The tube and its painted bands; the rear collar (brass, riveted); a thin iron band in the middle; the front collar.
    lathe([(X(700), R(63), m_tube), (X(1097), R(63), None)])
    collar(745, 783, R(63), R(74), R(5), brassy(m_brass_rivets), brassy(m_brass))
    collar(958, 974, R(63), R(67), R(2), m_iron, m_iron)
    collar(1095, 1134, R(63), R(70), R(5), brassy(m_brass_rivets), brassy(m_brass))
    # The leather cord wrap: seven ridges, a little proud of the tube as in the mockup.
    prof = [(X(1134), R(63), brassy(m_wrap)), (X(1136), R(64), brassy(m_wrap))]
    ridges, w0, w1 = 7, 1136.0, 1213.0
    for i in range(ridges):
        p = w0 + (w1 - w0) * (i + 0.5) / ridges
        prof.append((X(p), R(68), brassy(m_wrap)))
        prof.append((X(w0 + (w1 - w0) * (i + 1) / ridges), R(63.5) if i < ridges - 1 else R(64), brassy(m_wrap)))
    prof.append((X(1215), R(63), None))
    lathe(prof)
    # The muzzle ring (iron, riveted) round the open bore, its face the rim; the empty bore dark inside.
    collar(1214, 1262, R(50), R(72), R(5), m_iron_rivets, m_iron)
    lathe([(X(1262), R(50), fg.m_soot), (X(1180), R(50), fg.m_soot), (X(1180), 0.0, None)])
    # The carry strap: an iron loop standing on the rear collar, two chain links up to the strap's back end; the wide
    # flat strap arching over the top to its front end, over an iron loop standing on the front collar.
    yv, zv = (0.0, 1.0, 0.0), (0.0, 0.0, 1.0)
    top_r, top_f = Z(CY - 68) - 0.25, Z(CY - 64) - 0.25
    link((X(770), 0.0, top_r), (X(770), 0.0, Z(52)), (1.0, 0.0, 0.0), R(9), R(1.8), m_iron)  # (the loop)
    c0, c1, c2 = P(770, 50), P(795, 44), P(822, 39)
    link(c0, c1, yv, R(5.5), R(1.6), m_iron)
    d = norm(sub(c2, c1))
    link(c1, c2, norm(cross(d, yv)), R(5.5), R(1.6), m_iron)
    strap = [(818, 41), (860, 35), (930, 32), (1010, 34), (1065, 40), (1112, 51)]
    for i in range(len(strap) - 1):
        bar(P(*strap[i]), P(*strap[i + 1]), yv, R(17), R(6), brassy(m_strap))
    link((X(1112), 0.0, top_f), (X(1112), 0.0, Z(49)), (1.0, 0.0, 0.0), R(9), R(1.8), m_iron)  # (the front loop)
    # The magazine on the right side (-y), as the mockup's first-person panel shows it: a deep dark iron box parallel to
    # the tube, its top edge just over the tube's line, as deep out from the tube's side as two thirds of the tube's
    # width, its bottom level with the collars' underside; from inside the rear brass collar to inside the front one,
    # each collar's riveted brass plates wrapping over its top, outer face and bottom (the bottom plate reaching in to
    # the collar's underside). Its outer face a closed plate (a seam, a latch) between raised riveted iron rails.
    def abox(x0, x1, y0, y1, z0, z1, mats):
        """An axis-aligned box, its faces' materials -x, +x, -y, +y, -z, +z; its corners given z-face first, so that
        its long faces lie along x in the skin (wide strips, not tall ones: Build.alloc's shelves stay low)."""
        mx0, mx1, my0, my1, mz0, mz1 = mats
        b.box([(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
               (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)], [mz0, mz1, mx0, mx1, my0, my1])

    flat = R(63) * math.cos(math.pi / 8)  # (the tube's flat side)
    c_flat, c_half = R(74) * math.cos(math.pi / 8), R(74) * math.sin(math.pi / 8)  # (the rear collar's underside)
    y_in, y_out = -flat + 0.35, -flat - 2.0 * flat * 2.0 / 3.0
    z_top, z_bot = ZA + 0.3, ZA - c_flat
    t = R(74) - R(63)  # (the plates stand as proud as the collars)
    sav = fg.DENSITY
    abox(X(748), X(1131), y_out, y_in, z_bot, z_top, [m_mag, m_mag, None, m_mag, m_mag, m_mag])  # (the skin's room)
    fg.DENSITY = sav * FINE
    abox(X(748), X(1131), y_out, y_in, z_bot, z_top, [None, None, m_plate, None, None, None])
    rail = 0.85
    for z0, z1 in ((z_top - rail, z_top), (z_bot, z_bot + rail)):
        abox(X(783), X(1095), y_out - 0.35, y_out + 0.02, z0, z1, [m_frame, m_frame, m_frame, None, m_frame, m_frame])
    plate, plate_r = brassy(m_brass), brassy(riveted(m_brass, 1.9))
    for p0, p1 in ((745, 783), (1095, 1134)):
        x0, x1 = X(p0), X(p1)
        abox(x0, x1, y_out - t, y_out, z_bot - t, z_top + t, [plate, plate, plate_r, None, plate, plate])
        abox(x0, x1, y_out, y_in, z_top, z_top + t, [plate, plate, None, plate, None, plate_r])
        abox(x0, x1, y_out, -c_half, z_bot - t, z_bot, [plate, plate, None, plate, plate_r, plate])
    # The pistol grip under the rear collar (the flamethrower's size and rake), dark; a trigger and its guard.
    gw = R(20)
    z0, z1 = -3.91, 4.2
    b.box([(-1.785, -gw, z0), (-1.785, gw, z0), (-1.326, gw, z1), (-1.326, -gw, z1),
           (1.275, -gw, z0), (1.275, gw, z0), (1.581, gw, z1), (1.581, -gw, z1)], m_grip)
    bar((2.35, 0.0, 3.4), (2.85, 0.0, 1.7), yv, R(4), R(4), m_grip)
    bar((4.4, 0.0, 3.8), (4.2, 0.0, 0.9), yv, R(3), R(3), m_iron)
    bar((4.2, 0.0, 0.9), (1.45, 0.0, 0.75), yv, R(3), R(3), m_iron)
    fg.DENSITY = sav
    anchors = {
        "muzzle_av": (X(1262), 0.0, ZA),
        "back blast (the bell's mouth)": (X(600), 0.0, ZA),
        "wrap (off hand), its left side": (X(1174), R(68) * math.cos(math.pi / 8) + 0.9, ZA - 1.0),
        "bayonet mount (under the muzzle ring)": (X(1240), 0.0, ZA - R(72) * math.cos(math.pi / 8)),
    }
    return b, anchors


def place(b, anchors):
    """Past the AD rifles' corner (the magazine's outer face): every point and anchor moved by (corner - lo) (1 - slot
    58's Scale) and the file packed from lo moved likewise, so that, drawn at that Scale about its own packed corner,
    every point lands where it would about the AD rifles' corner (vr_adweapons.cpp's keepScale). Returns the packed
    corner and the move."""
    lo = [min(min(v[0][k] for v in b.mesh.verts), fg.CORNER[k]) for k in range(3)]
    move = tuple((fg.CORNER[k] - lo[k]) * (1.0 - SLOT_SCALE) for k in range(3))
    b.mesh.verts = [(add(p, move), n, uv) for p, n, uv in b.mesh.verts]
    for k in anchors:
        anchors[k] = add(anchors[k], move)
    return tuple(add(lo, move)), move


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
    corner, move = place(b, anchors)
    write_mdl(path, b.mesh, [skin], "gun", origin=corner)
    print("  packed from %s (moved by %s)" % (" ".join("%.4f" % v for v in corner), " ".join("%.4f" % v for v in move)))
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
