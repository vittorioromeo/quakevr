"""The hub's buttons (vrstart: Misc/quakevr/maps/vrstart_gen.py), drawn here for make_assets.py: ours, not traced from id's.

A dressed stone with a four-pointed star cut into it, embers glowing in the cut, as coarse as the pillar it sits on: 32 texels on 18
units (the pillar's stone has 2 a unit), every edge on whole texels, the stone in seven flat tones as dark and brown as
that stone's. States: idle (+0<name>: red embers), pressed (+a<name>: yellow ones, their light on the stone) and off
(<name>off: a button that can't be used, the embers out; no animation's frame, so it never shows by itself). Made from it:
- quakevr_dev.wad's textures, in Quake's palette, the embers in its fullbright colours (a map embeds these);
- quakevr/textures/<texture>.png and <texture>_glow.png (none for off): the same texels in their true colours, each WHOLE
  x WHOLE pixels: the game draws a picture from a file smooth (TexMgr_FilterMode), so at a pixel a texel they blurred into
  one another beside the pillar's sharp ones;
- quakevr/textures/<texture>_norm.png: the normals, as fine as the pillar's (its map has 8 a unit, these 7), the height
  in alpha (255 the surface, 0 RELIEF units under it). The pressed frame has its own copy: the two pictures are too unlike
  to share it by themselves (VR_AnimSurfaces).

    python Misc/trenchbroom/hub_buttons.py <folder>     only the pictures, into <folder> (to look at)
"""

import os
import sys

import numpy as np
from PIL import Image

N = 32              # the art's side in texels, the wad's too (vrstart_gen.py BUTTON_TEX)
WHOLE = 4           # pixels of the PNGs a texel
RELIEF = 2.5        # units deep the height 0 lies (vr_parallax_depth's default)
FACE = 18.0         # units wide a button is (vrstart_gen.py BUTTON_SIZE)
EDGE = 4            # the raised frame's width in texels; the button's sides show its outer 3 (BUTTON_BAND)
CHIPS = 0.08        # how high the stone's chips finer than a texel stand, of RELIEF: as steep as the pillar's on average
NAME = "hubstone"

# The stone's tones, from the cracks' black to a worn edge: as dark, as brown and as far apart as the pillar's.
STONE = np.array([(10, 7, 4), (21, 15, 8), (30, 22, 11), (38, 28, 14), (45, 34, 16), (54, 43, 18), (70, 57, 28)], float)
RED = np.array([(112, 2, 0), (168, 6, 2), (214, 10, 3), (246, 28, 7)], float)
YELLOW = np.array([(206, 96, 12), (244, 152, 28), (255, 206, 78), (255, 240, 164)], float)
ASH = np.array([(3, 3, 2), (6, 5, 4), (10, 9, 8), (19, 18, 17)], float)


def noise(cells, seed, n=N):
    """Smooth noise over the picture (`n` across), -1..1, `cells` across, tiling."""
    r = np.random.default_rng(seed).integers(-1000, 1001, (cells, cells)) / 1000.0
    x = (np.arange(n) + 0.5) / n * cells
    i = np.floor(x).astype(int)
    f = x - i
    f = f * f * (3 - 2 * f)
    i0, i1 = i % cells, (i + 1) % cells
    top = r[np.ix_(i0, i0)] * (1 - f) + r[np.ix_(i0, i1)] * f
    low = r[np.ix_(i1, i0)] * (1 - f) + r[np.ix_(i1, i1)] * f
    return top * (1 - f[:, None]) + low * f[:, None]


def speckle(seed, n=N):
    return np.random.default_rng(seed).integers(-1000, 1001, (n, n)) / 1000.0


def touching(mask):
    """The texels beside the mask's, not in it."""
    near = np.zeros_like(mask)
    for d, axis in ((1, 0), (-1, 0), (1, 1), (-1, 1)):
        near |= np.roll(mask, d, axis)
    return near & ~mask


def star():
    """The cut: a four-pointed star, each point its own length (in texels). (mask, distance from its middle)."""
    c = np.arange(N) - (N - 1) / 2
    x, y = np.meshgrid(c, c)
    cut = np.zeros((N, N), bool)
    for along, across, length in ((x, y, 10.0), (-x, y, 8.85), (y, x, 9.3), (-y, x, 10.3)):
        cut |= (along > -1) & (np.abs(across) < 4.2 * (1 - along / length) + 0.05)
    return cut, np.hypot(x, y)


def button(state):
    """(colours, glow, height): N x N."""
    cut, r = star()
    from_edge = np.minimum(np.arange(N), N - 1 - np.arange(N))
    e = np.minimum(*np.meshgrid(from_edge, from_edge))
    wobble = (noise(9, 21) > 0.42).astype(int) - (noise(9, 22) > 0.5).astype(int)
    rim = e < EDGE + wobble                       # the frame, its inner edge chipped
    joint = touching(rim) & ~rim                  # the groove it stands in
    pits = (noise(11, 31) + 0.5 * speckle(32) > 0.5) & ~cut
    rough = 0.55 * noise(6, 41) + 0.45 * noise(13, 42) + 0.5 * speckle(43)

    h = 0.60 + 0.15 * rough + 0.26 * rim
    h = np.where(joint, 0.34, h)
    h = np.where(pits, h - 0.22, h)
    h = np.where(cut, 0.06, h)
    h = np.where(r < 2.2, 0.30, h)      # (the ember in the middle)
    h = np.clip(h, 0, 1)

    # The stone's tone: rougher spots lighter, the edges that face up and left worn, those under them dark, as Quake's
    # own stones are painted; blackened round the cuts by the fire.
    lit = (h - np.roll(np.roll(h, 1, 0), 1, 1)) - (np.roll(np.roll(h, -1, 0), -1, 1) - h)
    tone = 2.9 + 2.3 * rough + 3.2 * np.clip(lit, -1, 1) + 0.4 * rim - 0.7 * (~rim)
    far = np.arange(N) == N - 1
    tone = np.where(e == 0, 4.6 + 0.9 * rough, tone)               # (the block's own edge: worn above and on the left,
    tone = np.where(far[None, :] | far[:, None], 1.2, tone)         # its underside's dark below and on the right)
    tone = np.where(pits, 1.0, np.where(joint, 0.4, tone))
    # (round the dead star the stone worn light instead: its black shape shows, not a blank block)
    tone = np.where(touching(cut), np.maximum(tone, 4.6) if state == "off" else np.minimum(tone, 1.3), tone)
    c = STONE[np.clip(np.round(tone), 0, len(STONE) - 1).astype(int)]

    heat = 1.5 + 0.9 * speckle(51) + 1.6 * (1 - r / 8)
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


# The textures: name, state.
FRAMES = (("+0" + NAME, "idle"), ("+a" + NAME, "pressed"), (NAME + "off", "off"))


def whole(a):
    return np.repeat(np.repeat(a, WHOLE, 0), WHOLE, 1)


def picture(a):
    return Image.fromarray(np.clip(a + 0.5, 0, 255).astype(np.uint8))


def normals(h):
    """The texels' heights `h` as hewn stone: their steps rounded by a pixel, chips and grain finer than a texel on the
    stone, the cut's floor smoother."""
    n = N * WHOLE
    cut = whole(star()[0])
    h = whole(h)
    h = sum(np.roll(np.roll(h, i, 0), j, 1) for i in (-1, 0, 1) for j in (-1, 0, 1)) / 9
    chips = 0.6 * noise(23, 61, n) + 0.4 * noise(47, 62, n) + 0.15 * speckle(63, n)
    h = np.clip(h + chips * np.where(cut, 0.04, CHIPS), 0, 1)
    k = RELIEF / (2 * FACE / n)
    dx, dy = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * k, (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * k
    nz = 1 / np.sqrt(1 + dx * dx + dy * dy)
    n = np.stack([-dx * nz, dy * nz, nz], -1) * 127.5 + 127.5   # green up the picture
    return picture(np.concatenate([n, h[..., None] * 255], -1))


def write_pictures(folder):
    """The PNGs in `folder`; their names."""
    out = []
    for name, state in FRAMES:
        c, glow, h = button(state)
        out.append((name, picture(whole(c))))
        if state != "off":
            out.append((name + "_glow", picture(whole(glow))))
        out.append((name + "_norm", normals(h)))
    for file, im in out:
        im.save(os.path.join(folder, file + ".png"), optimize=True)
    return [file for file, _ in out]


def wad_rows(state):
    """The frame for make_assets.py's wad: rows of ((r, g, b), fullbright)."""
    c, glow, _ = button(state)
    own = glow.max(-1) > 110
    rgb = np.where(own[..., None], glow, np.clip(c + glow, 0, 255))
    return [[(tuple(int(v + 0.5) for v in rgb[y, x]), bool(own[y, x])) for x in range(N)] for y in range(N)]


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    os.makedirs(sys.argv[1], exist_ok=True)
    print(" ".join(write_pictures(sys.argv[1])))
