"""The hub's buttons (vrstart: Misc/quakevr/maps/vrstart_gen.py), drawn here for make_assets.py: ours, not traced from id's.

A dressed stone with a sigil cut into it, embers glowing in the cuts, as coarse as the pillar it sits on: 32 texels on 18
units (the pillar's stone has 2 a unit), every edge on whole texels, the stone in seven flat tones as dark and brown as
that stone's. States: idle (+0<name>: red embers), pressed (+a<name>: yellow ones, their light on the stone) and off
(<name>off: a button that can't be used, the embers out; no animation's frame, so it never shows by itself). Made from it:
- quakevr_dev.wad's textures, in Quake's palette, the embers in its fullbright colours (a map embeds these);
- quakevr/textures/<texture>.png and <texture>_glow.png (none for off): the same texels in their true colours;
- quakevr/textures/<texture>_norm.png: the normals, one a texel as the relief the game makes for the pillar's stone, the
  height in alpha (255 the surface, 0 RELIEF units under it). The pressed frame has its own copy: the two pictures are
  too unlike to share it by themselves (VR_AnimSurfaces).

    python Misc/trenchbroom/hub_buttons.py <folder>     only the pictures, every style, each in its folder there
"""

import math
import os
import sys

import numpy as np
from PIL import Image

N = 32              # the pictures' side, the wad's too (vrstart_gen.py BUTTON_TEX)
RELIEF = 2.5        # units deep the height 0 lies (vr_parallax_depth's default)
FACE = 18.0         # units wide a button is (vrstart_gen.py BUTTON_SIZE)
EDGE = 4            # the raised frame's width in texels; the button's sides show its outer 3 (BUTTON_BAND)
NAME = "hubstone"

# The stone's tones, from the cracks' black to a worn edge: as dark, as brown and as far apart as the pillar's.
STONE = np.array([(10, 7, 4), (21, 15, 8), (30, 22, 11), (38, 28, 14), (45, 34, 16), (54, 43, 18), (70, 57, 28)], float)
RED = np.array([(112, 2, 0), (168, 6, 2), (214, 10, 3), (246, 28, 7)], float)
YELLOW = np.array([(206, 96, 12), (244, 152, 28), (255, 206, 78), (255, 240, 164)], float)
ASH = np.array([(8, 6, 4), (14, 11, 8), (24, 20, 15), (40, 34, 26)], float)


def noise(cells, seed):
    """Smooth noise over the picture, -1..1, `cells` across, tiling."""
    r = np.random.default_rng(seed).integers(-1000, 1001, (cells, cells)) / 1000.0
    x = (np.arange(N) + 0.5) / N * cells
    i = np.floor(x).astype(int)
    f = x - i
    f = f * f * (3 - 2 * f)
    i0, i1 = i % cells, (i + 1) % cells
    top = r[np.ix_(i0, i0)] * (1 - f) + r[np.ix_(i0, i1)] * f
    low = r[np.ix_(i1, i0)] * (1 - f) + r[np.ix_(i1, i1)] * f
    return top * (1 - f[:, None]) + low * f[:, None]


def speckle(seed):
    return np.random.default_rng(seed).integers(-1000, 1001, (N, N)) / 1000.0


def ragged(angle, seed):
    """How far a cut edge strays at each angle, -1..1: a chisel's, not a compass's."""
    r = np.random.default_rng(seed).integers(-1000, 1001, 13) / 1000.0
    return r[np.floor((angle / (2 * math.pi) % 1) * 13).astype(int) % 13]


def touching(mask):
    """The texels beside the mask's, not in it."""
    near = np.zeros_like(mask)
    for d, axis in ((1, 0), (-1, 0), (1, 1), (-1, 1)):
        near |= np.roll(mask, d, axis)
    return near & ~mask


def sigil(with_ring):
    """The cuts: a four-pointed star, each point its own length, and round it a ring cut by hand."""
    c = np.arange(N) - (N - 1) / 2
    x, y = np.meshgrid(c, c)
    r, a = np.hypot(x, y), np.arctan2(y, x)
    grow = 1.0 if with_ring else 1.45
    star = np.zeros((N, N), bool)
    for along, across, length in ((x, y, 6.9), (-x, y, 6.1), (y, x, 6.4), (-y, x, 7.1)):
        star |= (along > -1) & (np.abs(across) < 2.9 * grow * (1 - along / (length * grow)) + 0.05)
    ring = np.zeros((N, N), bool)
    if with_ring:
        ring = np.abs(r - 8.9 - 0.75 * ragged(a, 3)) < 1.0 + 0.3 * ragged(a + 1, 4)
    return star, ring, r


def button(with_ring, state):
    """(colours, glow, height): N x N."""
    star, ring, r = sigil(with_ring)
    cut = star | ring
    from_edge = np.minimum(np.arange(N), N - 1 - np.arange(N))
    e = np.minimum(*np.meshgrid(from_edge, from_edge))
    wobble = (noise(9, 21) > 0.42).astype(int) - (noise(9, 22) > 0.5).astype(int)
    rim = e < EDGE + wobble                       # the frame, its inner edge chipped
    joint = touching(rim) & ~rim                  # the groove it stands in
    pits = (noise(11, 31) + 0.5 * speckle(32) > 0.62) & ~cut
    rough = 0.55 * noise(6, 41) + 0.45 * noise(13, 42) + 0.5 * speckle(43)

    h = 0.62 + 0.10 * rough + 0.26 * rim
    h = np.where(joint, 0.34, h)
    h = np.where(pits, h - 0.22, h)
    h = np.where(cut, 0.06, h)
    h = np.where(star & (r < 2.2), 0.30, h)      # (the ember in the middle)
    h = np.clip(h, 0, 1)

    # The stone's tone: rougher spots lighter, the edges that face up and left worn, those under them dark, as Quake's
    # own stones are painted; blackened round the cuts by the fire.
    lit = (h - np.roll(np.roll(h, 1, 0), 1, 1)) - (np.roll(np.roll(h, -1, 0), -1, 1) - h)
    tone = 3.1 + 1.5 * rough + 2.6 * np.clip(lit, -1, 1) + 0.4 * rim - 0.7 * (~rim)
    far = np.arange(N) == N - 1
    tone = np.where(e == 0, 4.6 + 0.9 * rough, tone)               # (the block's own edge: worn above and on the left,
    tone = np.where(far[None, :] | far[:, None], 1.2, tone)         # its underside's dark below and on the right)
    tone = np.where(pits, 1.0, np.where(joint, 0.4, tone))
    tone = np.where(touching(cut), np.minimum(tone, 1.3), tone)
    c = STONE[np.clip(np.round(tone), 0, len(STONE) - 1).astype(int)]

    heat = 1.5 + 0.9 * speckle(51) + np.where(star, 1.6 * (1 - r / 8), 0.0)
    glow = np.zeros((N, N, 3))
    if state == "off":
        ash = ASH[np.clip(np.round(heat - 0.9 + 0.8 * speckle(52)), 0, 3).astype(int)]
        return np.where(cut[..., None], ash, c), glow, h
    ember = (YELLOW if state == "pressed" else RED)[np.clip(np.round(heat), 0, 3).astype(int)]
    glow = np.where(cut[..., None], ember, glow)
    spill = np.array((92, 44, 8) if state == "pressed" else (20, 2, 1), float)
    near = touching(cut)
    glow = np.where(near[..., None], spill, glow)
    if state == "pressed":
        glow = np.where((touching(cut | near))[..., None], spill * 0.45, glow)
    return np.where(cut[..., None], ember * 0.25, c), glow, h


# style: whether the star stands in a ring
STYLES = {"stone": True, "star": False}


def frames(style):
    """The style's textures: (name, state)."""
    return [("+0" + NAME, "idle"), ("+a" + NAME, "pressed"), (NAME + "off", "off")]


def picture(a):
    return Image.fromarray(np.clip(a + 0.5, 0, 255).astype(np.uint8))


def normals(h):
    k = RELIEF / (2 * FACE / N)
    dx, dy = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * k, (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * k
    nz = 1 / np.sqrt(1 + dx * dx + dy * dy)
    n = np.stack([-dx * nz, dy * nz, nz], -1) * 127.5 + 127.5   # green up the picture
    return picture(np.concatenate([n, h[..., None] * 255], -1))


def write_pictures(style, folder):
    """The style's PNGs in `folder`; their names."""
    out = []
    for name, state in frames(style):
        c, glow, h = button(STYLES[style], state)
        out.append((name, picture(c)))
        if state != "off":
            out.append((name + "_glow", picture(glow)))
        out.append((name + "_norm", normals(h)))
    for file, im in out:
        im.save(os.path.join(folder, file + ".png"), optimize=True)
    return [file for file, _ in out]


def wad_rows(style, state):
    """The frame for make_assets.py's wad: rows of ((r, g, b), fullbright)."""
    c, glow, _ = button(STYLES[style], state)
    own = glow.max(-1) > 110
    rgb = np.where(own[..., None], glow, np.clip(c + glow, 0, 255))
    return [[(tuple(int(v + 0.5) for v in rgb[y, x]), bool(own[y, x])) for x in range(N)] for y in range(N)]


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    for key in STYLES:
        os.makedirs(os.path.join(sys.argv[1], key), exist_ok=True)
        print(key, " ".join(write_pictures(key, os.path.join(sys.argv[1], key))))
