"""The hub's buttons (vrstart: Misc/quakevr/maps/vrstart_gen.py), drawn here for make_assets.py: ours, not traced from id's.

Each style is one relief (a height field) with its colours and what glows in it: idle (+0<name>: a red glowing centre),
pressed (+a<name>: the centre white hot, its light on the frame) and, for "stone" (the hub's), off (<name>off: a button
that can't be used, its embers out; no animation's frame, so it never shows by itself). Made from it:
- quakevr_dev.wad's textures, 64 x 64 in Quake's palette, the centre in its fullbright colours (a map embeds these);
- quakevr/textures/<texture>.png and <texture>_glow.png (none for off), 256 x 256: what the game draws instead. No light
  is painted in, only the hollows' darkness: the game's own lights shade the relief, from wherever they are;
- quakevr/textures/<texture>_norm.png: the normals, the height in alpha (255 the surface, 0 RELIEF units under it). The
  pressed frame is drawn with the idle one's where the two pictures are alike enough (VR_AnimSurfaces); else
  (OWN_RELIEF) it has the same one under its own name.

    python Misc/trenchbroom/hub_buttons.py <folder>     only the pictures, every style, into <folder> (to look at)
"""

import math
import os
import sys

import numpy as np
from PIL import Image

SIZE = 256          # the pictures' side
SS = 2              # drawn this many times larger, then averaged
WAD_SIZE = 64       # the wad's side
RELIEF = 2.5        # units deep the height 0 lies (vr_parallax_depth's default)
FACE = 18.0         # units wide a button is (vrstart_gen.py BUTTON_SIZE)
RIM = 0.25          # the frame's width, its inner bevel too (of half the face); its flat part, 0.14 or more, is what
                    # the button's sides show (vrstart_gen.py BUTTON_BAND: 3 of 64 texels)


# ---- helpers: all fields are N x N arrays; u, v run -1..1, v down the picture

def grid(n):
    c = (np.arange(n) + 0.5) / n * 2 - 1
    return np.meshgrid(c, c)


def step(a, b, x):
    """0 at `a`, 1 at `b`, smooth between (a > b: the other way)."""
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def ramp(a, b, x):
    return np.clip((x - a) / (b - a), 0, 1)


def noise(n, cells, seed):
    """Smooth noise, -1..1, `cells` across, tiling."""
    r = np.random.default_rng(seed).integers(-1000, 1001, (cells, cells)) / 1000.0
    x = (np.arange(n) + 0.5) / n * cells
    i = np.floor(x).astype(int)
    f = x - i
    f = f * f * (3 - 2 * f)
    i0, i1 = i % cells, (i + 1) % cells
    top = r[np.ix_(i0, i0)] * (1 - f) + r[np.ix_(i0, i1)] * f
    low = r[np.ix_(i1, i0)] * (1 - f) + r[np.ix_(i1, i1)] * f
    return top * (1 - f[:, None]) + low * f[:, None]


def fbm(n, cells, octaves, seed):
    return sum(noise(n, cells << k, seed + k) / (1 << k) for k in range(octaves)) / 1.6


def grain(n, texels, seed):
    """Quake's speckle: one value a texel of a `texels`-wide picture, no smoothing."""
    r = np.random.default_rng(seed).integers(-1000, 1001, (texels, texels)) / 1000.0
    return np.repeat(np.repeat(r, n // texels, 0), n // texels, 1)


def blur(a, radius):
    """A box blur, three times (near a Gaussian), tiling."""
    for _ in range(3):
        for axis in (0, 1):
            p = np.concatenate([np.take(a, range(-radius - 1, 0), axis), a, np.take(a, range(radius), axis)], axis)
            c = np.cumsum(p, axis)
            n = a.shape[axis]
            hi = np.take(c, range(2 * radius + 1, 2 * radius + 1 + n), axis)
            a = (hi - np.take(c, range(n), axis)) / (2 * radius + 1)
    return a


def mix(a, b, k):
    return a * (1 - k[..., None]) + np.asarray(b, float) * k[..., None]


def flat(n, rgb):
    return np.ones((n, n, 1)) * np.asarray(rgb, float)


def slopes(h, n):
    """The height's change a unit along s and down the rows, in units."""
    k = RELIEF / (2 * FACE / n)
    return (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * k, (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * k


def gem(u, v, tiers, table):
    """A cut stone: the height under its `tiers` of facets ((count, turn, height at the middle, fall a unit)...) and its
    flat `table`; and each texel's facet (its number, 0 the table)."""
    h, facet, num = np.full(u.shape, float(table)), np.zeros(u.shape, int), 1
    for count, turn, top, fall in tiers:
        for k in range(count):
            a = (k + turn) * 2 * math.pi / count
            p = top - fall * (u * math.cos(a) + v * math.sin(a))
            facet = np.where(p < h, num + k, facet)
            h = np.minimum(h, p)
        num += count
    return h, facet


def facet_tone(facet, seed):
    return (np.random.default_rng(seed).integers(0, 1001, 64) / 1000.0)[facet]


def frame(u, v, outer, inner, lip=0.03):
    """The raised edge: 1 on it, 0 inside, its inner bevel between `outer` and `inner` (distances from the edge); a
    small chamfer (`lip`) at the very edge."""
    e = 1 - np.maximum(abs(u), abs(v))
    return (1 - ramp(outer, inner, e)) * (0.86 + 0.14 * ramp(0, lip, e)), e


# ---- the styles: each returns its height (0..1), colours (0..255), glow (0..255) for `pressed`, and how shiny

def iron(n, pressed):
    """A forged iron plate, riveted: a cut ruby in a round socket, held by four claws."""
    u, v = grid(n)
    r = np.hypot(u, v)
    hammer = fbm(n, 9, 2, 101)
    rim, e = frame(u, v, 0.14, RIM)
    h = 0.52 + 0.04 * hammer * (1 - step(0, 0.2, rim)) + 0.48 * rim  # (the rim smooth: a rough bevel looks torn)
    # the collar round the socket, and the socket
    collar = np.sqrt(np.clip(1 - ((r - 0.57) / 0.115) ** 2, 0, 1))
    h = np.maximum(h, 0.50 + 0.36 * collar)
    inside = 1 - step(0.465, 0.49, r)
    h = h * (1 - inside) + 0.02 * inside
    stone, facet = gem(u, v, ((8, 0.5, 0.86, 1.15), (8, 0.0, 1.30, 2.55)), 0.60)
    is_gem = (r < 0.485) & (stone > 0.03)
    h = np.where(is_gem, np.maximum(stone, h), h)
    # the claws, on the diagonals over the collar, and the rivets in the corners
    a = np.abs(np.abs(u) - np.abs(v)) / math.sqrt(2)          # off the nearest diagonal
    along = (np.abs(u) + np.abs(v)) / math.sqrt(2)
    claw = (1 - ramp(0.045, 0.085, a)) * step(0.33, 0.37, along) * (1 - step(0.68, 0.72, along))
    h = np.where(claw > 0, np.maximum(h, claw * (0.80 + 0.16 * step(0.36, 0.5, along))), h)
    rv = np.hypot(np.abs(u) - 0.625, np.abs(v) - 0.625)
    rivet = np.sqrt(np.clip(1 - (rv / 0.095) ** 2, 0, 1))
    h = np.maximum(h, np.where(rivet > 0, 0.55 + 0.38 * rivet, 0))
    h -= 0.06 * (1 - step(0.0, 0.03, np.abs(rv - 0.115))) * (rivet == 0)
    metal = ~is_gem | (claw > 0.2)
    # colours: dark iron, rust in its hollows, worn bright on the edges
    wear = np.clip((h - blur(h, n // 42)) * 7, 0, 1) * metal
    rust = np.clip(fbm(n, 5, 4, 131) * 1.3 + 0.15, 0, 1) * (1 - wear)
    c = flat(n, (56, 57, 62))
    c = mix(c, (78, 48, 34), rust * 0.5)
    c = mix(c, (150, 146, 142), wear * 0.7)
    quiet = 1 - 0.75 * np.clip(rim * 1.2, 0, 1)  # (the rim's grain faint: the sides show it stretched)
    c *= (1 + 0.13 * grain(n, 128, 141) * quiet + 0.12 * hammer)[..., None]
    c = np.where((is_gem & ~metal)[..., None], (70, 6, 6), c)
    glow = jewel(r, stone, facet, pressed, 151, 0.46) * (is_gem & ~metal)[..., None]
    return h, c, glow + spill(h, r, 0.46, pressed) * metal[..., None], metal


def jewel(r, stone, facet, pressed, seed, radius):
    """A lit stone's glow: red, hotter in the middle, each facet its own tone, its edges catching the light."""
    tone = 0.45 + 0.75 * facet_tone(facet, seed)
    core = np.clip(1 - r / radius, 0, 1)
    edge = np.zeros(r.shape, bool)
    for axis in (0, 1):
        for d in (1, 2):
            edge |= facet != np.roll(facet, d, axis)
    k = tone * (0.55 + 0.65 * core)
    if pressed:
        hot = np.clip(core * 1.9 * (0.7 + 0.4 * tone), 0, 1)
        g = mix(flat(r.shape[0], (255, 120, 24)) * np.clip(0.75 + 0.5 * k, 0, 1.1)[..., None], (255, 244, 190), hot)
        return np.where(edge[..., None], np.minimum(g * 1.15 + 20, 255), g)
    g = np.stack([200 * k + 24 * core, 5 * k + 46 * core ** 3 * tone, 2 * k], -1)
    return np.clip(np.where(edge[..., None], g * 1.25 + (22, 5, 2), g), 0, 255)


def spill(h, r, radius, pressed):
    """The centre's own light on what stands round it: faint red idle, a wide orange one pressed."""
    off = np.clip(r - radius, 0, 2)
    k = np.exp(-off / (0.15 if pressed else 0.10)) * (0.35 + 0.8 * h * h)
    return k[..., None] * np.asarray((104, 38, 6) if pressed else (40, 2, 1), float)


def stone(n, pressed, off=False):
    """A carved stone: a sigil cut deep into it (a four-pointed star in a ring), embers glowing in the cuts (`off`: burnt
    out, ash in them)."""
    u, v = grid(n)
    r = np.hypot(u, v)
    rough = fbm(n, 7, 4, 201)
    rim, e = frame(u + 0.010 * noise(n, 9, 205), v + 0.010 * noise(n, 9, 206), 0.15, RIM, 0.05)
    chips = np.clip(noise(n, 13, 211) - 0.45, 0, 1) * step(0.10, 0.0, np.abs(e - 0.20))
    h = 0.66 + 0.08 * rough + 0.34 * rim - 0.5 * chips
    # the cuts: V-shaped, deepest along their middles
    ring = 1 - np.abs(r - 0.60) / 0.072
    ang = np.arctan2(v, u)
    fold = np.abs((ang + math.pi / 4) % (math.pi / 2) - math.pi / 4)     # from the nearest axis
    x, y = r * np.cos(fold), r * np.sin(fold)
    star = (0.200 * (1 - x / 0.50) - y) / 0.080                          # long points along the axes
    fold8 = np.abs(ang % (math.pi / 2) - math.pi / 4)                    # from the nearest diagonal
    x8, y8 = r * np.cos(fold8), r * np.sin(fold8)
    ray = np.minimum((0.042 - y8) / 0.042, np.minimum((x8 - 0.23) / 0.04, (0.48 - x8) / 0.04))
    cut = np.clip(np.maximum(np.maximum(ring, star), ray), 0, 1)
    # the star's middle: an ember, a low dome in the cut
    ember = np.sqrt(np.clip(1 - (r / 0.175) ** 2, 0, 1))
    h = h * (1 - cut) + 0.04 * cut
    h = np.where(ember > 0, np.maximum(h, 0.42 * ember), h)
    # colours: dark grey stone, its sunk field blackened by the fire, the cuts burnt black
    c = flat(n, (60, 54, 50)) * (1 + 0.22 * rough + 0.14 * grain(n, 128, 221))[..., None]
    c = mix(c, (38, 41, 34), np.clip(noise(n, 5, 231) * 1.2 - 0.35, 0, 1) * 0.6)
    soot = (1 - step(0.15, 0.6, rim)) * step(1.0, 0.45, r) * (0.72 + 0.28 * fbm(n, 6, 3, 251))
    c = mix(c, (20, 16, 15), np.clip(soot, 0, 0.85))
    c = mix(c, (9, 7, 7), step(0.66, 0.50, r) * 0.8)                    # (blackest round the star: it stands out from afar)
    c = mix(c, (5, 2, 2), np.clip(cut * 1.6, 0, 1))
    lit = np.clip((cut - 0.10) / 0.4, 0, 1)
    if off:
        ash = np.clip(0.6 + 0.6 * fbm(n, 14, 3, 261), 0, 1)
        c = mix(c, (58, 55, 53), np.clip(cut * 1.3 - 0.25, 0, 1) * ash * 0.75)
        return h, c, flat(n, (0, 0, 0)) * 1.0, np.ones((n, n), bool)
    flick = 0.92 + 0.2 * fbm(n, 12, 3, 241)
    heart = np.clip(1 - r / 0.42, 0, 1)
    if pressed:
        g = mix(flat(n, (255, 112, 18)), (255, 240, 170), np.clip(heart * 1.5 + lit * 0.35, 0, 1))
    else:
        g = mix(flat(n, (216, 5, 2)), (250, 16, 4), np.clip(heart * 1.3, 0, 1))
    glow = g * (lit * flick)[..., None]
    k = blur(lit, n // (14 if pressed else 24)) * (1 - lit) * (1.0 if pressed else 0.6)
    return h, c, glow + k[..., None] * np.asarray((130, 46, 8) if pressed else (84, 4, 2), float), cut < 0.2


def glass(n, pressed):
    """A gothic window: bronze tracery (a quatrefoil in a square) over red stained glass, a light behind it."""
    u, v = grid(n)
    r = np.hypot(u, v)
    rim, e = frame(u, v, 0.10, RIM)
    groove = 0.16 * (1 - ramp(0.0, 0.022, np.abs(e - 0.125)))
    # the quatrefoil: four lobes and the square between them; its distance, under 0 inside
    lobes = np.minimum(np.hypot(np.abs(u) - 0.30, v), np.hypot(u, np.abs(v) - 0.30)) - 0.315
    foil = np.minimum(lobes, np.maximum(np.abs(u), np.abs(v)) - 0.285)
    wall = 0.60 + 0.04 * fbm(n, 8, 2, 301)
    bead = np.sqrt(np.clip(1 - ((foil - 0.06) / 0.065) ** 2, 0, 1))
    h = np.maximum(wall + (1 - wall) * rim - groove, 0.58 + 0.36 * bead)
    inside = foil < 0
    # the spandrels' studs
    sd = np.maximum(np.abs(np.abs(u) - 0.60), np.abs(np.abs(v) - 0.60)) * 0.6 + \
        (np.abs(np.abs(u) - 0.60) + np.abs(np.abs(v) - 0.60)) * 0.4
    h = np.maximum(h, np.where(sd < 0.10, 0.60 + 0.34 * (1 - sd / 0.10), 0))
    # the glass, low in the opening, bulging a little in each pane; the lead between the panes
    diamond = (np.abs(u) + np.abs(v)) - 0.27
    lead = np.minimum(np.abs(diamond) / 1.414, np.where(diamond > 0, np.abs(np.abs(u) - np.abs(v)) / 1.414, 9))
    is_lead = inside & (lead < 0.022)
    pane = np.where(diamond < 0, 0, np.where(np.abs(u) > np.abs(v), np.where(u > 0, 1, 2), np.where(v > 0, 3, 4)))
    bulge = np.clip(np.minimum(lead, -foil) / 0.14, 0, 1)
    low = 0.04 + np.where(diamond < 0, 0.40 * np.clip(-diamond / 0.27, 0, 1) + 0.10, 0.16 * np.sqrt(bulge))
    h = np.where(inside, np.where(is_lead, 0.34 * np.sqrt(np.clip(1 - (lead / 0.022) ** 2, 0, 1)) + 0.06, low), h)
    metal = ~inside | is_lead
    wear = np.clip((h - blur(h, n // 42)) * 6, 0, 1) * ~inside
    age = np.clip(fbm(n, 6, 4, 331) * 1.4 + 0.1, 0, 1) * (1 - wear)
    c = flat(n, (84, 62, 36)) * (1 + 0.12 * grain(n, 128, 341) * (1 - 0.75 * np.clip(rim * 1.2, 0, 1)))[..., None]
    c = mix(c, (42, 56, 48), age * 0.6)
    c = mix(c, (190, 146, 80), wear * 0.7)
    c = np.where(inside[..., None], (64, 6, 6), c)
    c = np.where(is_lead[..., None], (44, 38, 34), c)
    streak = 0.80 + 0.28 * fbm(n, 6, 3, 351) + 0.10 * grain(n, 128, 361)
    tone = np.asarray((1.0, 0.80, 0.88, 0.94, 0.72))[pane]
    core = np.clip(1 - r / 0.62, 0, 1)
    k = streak * tone * (0.45 + 0.8 * core)
    if pressed:
        g = mix(flat(n, (255, 118, 24)) * np.clip(0.6 + 0.6 * k, 0, 1.1)[..., None], (255, 242, 184),
                np.clip(core * 1.5 - 0.15 + (diamond < 0) * 0.3, 0, 1))
    else:
        g = np.stack([206 * k + 16 * core, 5 * k + 56 * core ** 3, 2 * k], -1)
    return h, c, g * ~metal[..., None] + spill(h, r, 0.42, pressed) * metal[..., None], metal


# name: (the textures' name after +0 and +a, the style)
STYLES = {"iron": ("hubiron", iron), "stone": ("hubstone", stone), "glass": ("hubglass", glass)}


OWN_RELIEF = {"stone"}
HAS_OFF = {"stone"}


def frames(style):
    """The style's textures: (name, state)."""
    name = STYLES[style][0]
    return [("+0" + name, "idle"), ("+a" + name, "pressed")] + ([(name + "off", "off")] if style in HAS_OFF else [])


# ---- the pictures

def shrink(a, k):
    n = a.shape[0] // k
    return a.reshape(n, k, n, k, *a.shape[2:]).mean((1, 3))


_drawn = {}


def draw(style, state, painted=False):
    """A style's frame at SIZE: its colours, darker in the hollows (`painted`: lit from above too, as Quake's own textures
    are, for the wad's), its glow, its height."""
    key = (style, state, painted)
    if key not in _drawn:
        n = SIZE * SS
        h, c, glow, lit = STYLES[style][1](n, state == "pressed", **({"off": True} if state == "off" else {}))
        h = np.clip(h, 0, 1)
        dx, dy = slopes(h, n)
        light = (0.80 + 0.34 * (0.35 * dx + 0.8 * dy)) / np.sqrt(1 + 0.5 * (dx * dx + dy * dy)) if painted else 0.9
        hollow = np.clip(1 - 1.5 * np.clip(blur(h, n // 24) - h, 0, 1), 0.3, 1)
        c = c * np.where(lit, np.clip(light, 0.25, 1.5) * hollow, 0.8)[..., None]
        _drawn[key] = tuple(shrink(np.clip(a, 0, top), SS) for a, top in ((c, 255), (glow, 255), (h, 1)))
    return _drawn[key]


def picture(a):
    return Image.fromarray(np.clip(a + 0.5, 0, 255).astype(np.uint8))


def normals(h):
    dx, dy = slopes(h, h.shape[0])
    nz = 1 / np.sqrt(1 + dx * dx + dy * dy)
    n = np.stack([-dx * nz, dy * nz, nz], -1) * 127.5 + 127.5   # green up the picture
    return picture(np.concatenate([n, h[..., None] * 255], -1))


def write_pictures(style, folder):
    """The style's PNGs in `folder`; their names."""
    out = []
    for name, state in frames(style):
        c, glow, h = draw(style, state)
        out.append((name, picture(c)))
        if state != "off":
            out.append((name + "_glow", picture(glow)))
        if state != "pressed" or style in OWN_RELIEF:
            out.append((name + "_norm", normals(h)))
    for file, im in out:
        im.save(os.path.join(folder, file + ".png"), optimize=True)
    return [file for file, _ in out]


def wad_rows(style, state):
    """The frame for make_assets.py's wad: rows of ((r, g, b), fullbright)."""
    c, glow, _ = (shrink(a, SIZE // WAD_SIZE) for a in draw(style, state, True))
    own = glow.max(-1) > 110
    rgb = np.where(own[..., None], glow, np.clip(c + glow, 0, 255))
    return [[(tuple(int(x + 0.5) for x in rgb[y, x_]), bool(own[y, x_])) for x_ in range(WAD_SIZE)]
            for y in range(WAD_SIZE)]


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    os.makedirs(sys.argv[1], exist_ok=True)
    for key in STYLES:
        print(" ".join(write_pictures(key, sys.argv[1])))
