"""Generate vr_lighter.mdl, skin and tangent normals. Run with Python, Pillow and numpy."""
from math import cos, sin, tau
from pathlib import Path
import sys

import numpy as np
from PIL import Image, ImageDraw

TOOLS = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(TOOLS), str(TOOLS / 'blender/addons/quakevr_models')]
import genguard
import mdlgen
import qpal

PROGS = TOOLS.parents[1] / 'quakevr/progs'
SIZE, SCALE = 256, 2
HINGE = (-.752, .472)
# Atlas coordinates (left, top, right, bottom) in the palette skin.
TRIM = (6, 196, 78, 201)
STEEL = (92, 192, 111, 209)
DARK = (125, 193, 148, 212)
BRASS = (6, 221, 40, 249)
WHEEL = (82, 222, 110, 250)
STUD = (126, 223, 136, 233)
EDGE = (155, 221, 173, 228)
WICK = (184, 222, 191, 230)
FLINT = (201, 222, 206, 232)
LIP = (156, 196, 184, 200)


def paint():
    rng = np.random.default_rng(116)
    size = SIZE * SCALE
    y, x = (np.indices((size, size)) + .5) / SCALE - .5

    def noise(px, py):
        block = rng.standard_normal((round(size / py), round(size / px))).astype('f')
        return np.asarray(Image.fromarray(block).resize((size, size), Image.Resampling.BICUBIC))

    def region(rect, pad=2):
        a, b, c, d = rect
        return (x >= a-pad) & (x <= c+pad) & (y >= b-pad) & (y <= d+pad)

    def smooth(t):
        return np.clip(t, 0, 1)

    grain = noise(2.5, 2.5)
    pits = noise(1, 1)
    mottling = noise(4, 4)
    oxide = smooth(.44 * mottling + .39 * grain + .17 * pits + .17)
    metal = 1 + .11 * noise(15, 15) + .11 * grain + .072 * pits + .082 * mottling
    metal += .17 * (pits > 1.9) - .32 * (pits < -1.85)
    iron = metal[..., None] * [51, 46, 42] + oxide[..., None] * [35, 10, -5]
    brass = metal[..., None] * [145, 105, 46] - oxide[..., None] * [34, 30, 18]
    polished = metal[..., None] * [102, 74, 54] + oxide[..., None] * [20, 7, -5]
    rgb = iron.copy()
    height = .12 * pits + .11 * grain - .135 * oxide
    for rect, colour in [(TRIM, polished), (STEEL, iron * 1.2), (DARK, iron * .36),
                         (BRASS, brass * .82), (STUD, polished), (EDGE, iron * 1.2),
                         (WICK, metal[..., None] * [86, 62, 42]), (FLINT, metal[..., None] * [125, 111, 101]),
                         (LIP, brass * 1.33), ((93, 155, 165, 181), iron * .39)]:
        area = region(rect)
        rgb[area] = colour[area]

    # Edge wear and oxide gathered around the fasteners. Only the front is stamped.
    for left, right in [(6, 76), (93, 163), (177, 200), (219, 242)]:
        for top, bottom in [(9, 86), (107, 136)]:
            dx = np.minimum(x - left, right - x)
            dy = np.minimum(y - top, bottom - y)
            d = np.minimum(dx, dy)
            area = d > -3
            patina = 1 + .13 * noise(2, 13) + .23 * np.exp(-d.clip(0) / 5)
            patina += .67 * smooth(1.6 - abs(d + .55 * grain)) - .25 * smooth(1 - abs(d - 2))
            if right - left > 40:
                r = np.hypot(abs(dx - 6), abs(dy - 7) if top == 9 else y - top - 7)
                patina *= 1 - .63 * np.exp(-np.maximum(r - 3, 0) * .63)
            rgb[area] *= patina[area, None]
            height[area] -= .3 * smooth(1.15 - d[area])

    stamp = Image.new('L', (size, size))
    pen = ImageDraw.Draw(stamp)
    horn = [(7, -27), (13, -24), (18, -19), (21, -13), (22, -7), (21, -2),
            (18, 3), (12, 7), (5, 9), (0, 10), (0, 4), (7, 3), (13, 0),
            (17, -5), (18, -11), (16, -18), (12, -23)]
    for sign in (-1, 1):
        pen.polygon([((41.5 + sign*i)*SCALE, (48.5 + j)*SCALE) for i, j in horn], fill=255)
    pen.polygon([(i*SCALE, j*SCALE) for i, j in [(35, 45), (48, 45), (45, 47),
                 (44, 64), (41.5, 80), (39, 64), (38, 47)]], fill=255)
    mask = np.array(stamp) > 0
    shadow = np.roll(mask, (4, 2), (0, 1))
    bright = mask & ~np.roll(mask, (2, 1), (0, 1))
    rgb[shadow] *= .34
    rgb[mask] = polished[mask] * .94
    rgb[bright] *= 1.64
    height += mask * 1.1 + bright * .28 - .27 * (shadow & ~mask)

    # Recessed square vents with lit lower lips on the chimney.
    for rect, cols in [((178, 155, 204, 185), 3), ((219, 155, 234, 185), 2)]:
        area = region(rect)
        a, b, c, d = rect
        pitch = (c-a) / cols
        dx = abs((x-a) % pitch - pitch/2)
        dy = (y-b) % 7.5 - 3.75
        alternate = (np.floor((x-a) / pitch) + np.floor((y-b) / 7.5)) % 2 == 0
        vent = np.maximum(dx, abs(dy))
        hole = smooth(2.35 - vent) * alternate
        edge = smooth(1.1 - abs(vent - 2.4)) * alternate
        value = 1 - .87 * hole + .24 * edge * np.sign(dy)
        value += .39 * (y < b + .9) - .27 * (y > d - 1.6)
        rgb[area] = brass[area] * value[area, None]
        height[area] -= 1.4 * hole[area]
    for rect in (STUD, WHEEL):
        a, b, c, d = rect
        r = np.hypot(x - (a+c)/2, y - (b+d)/2) * 2 / (c-a)
        if rect == WHEEL:
            value = .69 + .52 * (r > .78) + .2 * np.cos(r * 26)
            rgb[r < 1.2] = ((metal[..., None] * [90, 81, 76]) * value[..., None])[r < 1.2]
        else:
            rgb[r < 1.1] *= (1.22 - .65 * smooth(r*2 - 1) + .42 * (y < b+3))[r < 1.1, None]
        height[r < 1] += .49 * (1-r[r < 1])
    # Tiny alternating faces on the wheel share the same steel swatch.
    rgb[region(FLINT)] *= (.8 + .6 * smooth((y - 225) / 5))[region(FLINT), None]
    dv, du = np.gradient(height)
    n = np.stack([-du, dv, np.ones_like(du)], axis=2)
    n /= np.linalg.norm(n, axis=2, keepdims=True)
    return Image.fromarray(rgb.clip(0, 255).astype('uint8')), Image.fromarray(np.rint(n*127.5+127.5).astype('uint8'))


def ring(z, hx=.306, hy=.765, corner=.075, y=0):
    return [(x, y + dy, z) for x, dy in
            [(hx, -hy+corner), (hx, hy-corner), (hx-corner, hy), (-hx+corner, hy),
             (-hx, hy-corner), (-hx, -hy+corner), (-hx+corner, -hy), (hx-corner, -hy)]]


def join(mesh, lo, hi, rect, facets=None):
    """Connect ordered loops. Reversing the loops gives the interior of a shell."""
    for i in range(len(lo)):
        j = (i + 1) % len(lo)
        a, b, c, d = (facets or {}).get(i, rect)
        mesh.regions['face'] = (a-1, b-1, c+1, d+1)
        mesh.quad(lo[i], lo[j], hi[j], hi[i], 'face')


def cap(mesh, pts, up, rect, axis=2, centre=False):
    """Planar cap, radial triangle fan for the notched wheel."""
    a, b, c, d = rect
    x, y = (axis+1) % 3, (axis+2) % 3
    if axis == 2:
        x, y = y, x
    normal = [0, 0, 0]
    normal[axis] = 1 if up else -1
    bounds = np.asarray(pts)
    low = bounds.min(axis=0)
    extent = np.ptp(bounds, axis=0)
    base = len(mesh.verts)
    if centre:
        pts = [tuple(bounds.mean(axis=0))] + pts
    for p in pts:
        st = round(a + (p[x]-low[x]) / extent[x] * (c-a)), round(d - (p[y]-low[y]) / extent[y] * (d-b))
        mesh.verts.append((p, normal, st))
    for k in range(1, len(pts) if centre else len(pts)-1):
        m = 1 if k+1 == len(pts) else k+1
        mesh.tris.append((base, base+m, base+k) if up else (base, base+k, base+m))


def pin(mesh, x0, x1, y, z, radius, sides=8, tex=STUD, toothed=False):
    def loop(x, r):
        return [(x, y + cos(tau*i/sides)*r[i], z + sin(tau*i/sides)*r[i]) for i in range(sides)]

    rr = [radius * (.88 if toothed and i % 4 < 2 else 1) for i in range(sides)]
    left, right = loop(x0, rr), loop(x1, rr)
    join(mesh, left, right, FLINT if toothed else EDGE)
    cap(mesh, left, False, tex, axis=0, centre=toothed)
    cap(mesh, right, True, tex, axis=0, centre=toothed)


def case(mesh, lid):
    # The lid is an open shell, including an inside bevel and a return around its rim.
    start = len(mesh.verts)
    if lid:
        lo, hi = ring(.495), ring(1.115)
        top = ring(1.30, .226, .585, .052)
        y0, y1 = 107, 136
    else:
        lo, hi = ring(-1.15), ring(.397)
        top = ring(.45, .263, .72, .051)
        y0, y1 = 9, 86
    panels = {0: (6, y0, 76, y1), 4: (93, y0, 163, y1),
              2: (177, y0, 200, y1), 6: (219, y0, 242, y1)}
    join(mesh, lo, hi, (155, 221, 160, 248), panels)
    bevel = (6, 155, 78, 166) if lid else TRIM
    join(mesh, hi, top, EDGE, {k: bevel for k in (0, 4)})
    cap(mesh, top, True, (6, 155, 78, 181))
    if lid:
        inside = ring(.495, .258, .722, .060)
        ceiling = ring(1.098, .258, .722, .060)
        inner = ring(1.240, .20, .56, .044)
        join(mesh, inside, lo, EDGE, {k: TRIM for k in (0, 4)})
        join(mesh, ceiling, inside, DARK, {k: (93, 155, 165, 181) for k in (0, 4)})
        join(mesh, inner, ceiling, DARK, {k: (93, 155, 165, 165) for k in (0, 4)})
        cap(mesh, inner, False, (93, 155, 165, 181))
    else:
        base = ring(-1.3, .215, .633, .05)
        join(mesh, base, lo, EDGE, {k: TRIM for k in (0, 4)})
        cap(mesh, base, False, (6, 155, 78, 181))
    # The hinge extends past the left wall. Shift the shell to keep closed bounds centred.
    for i in range(start, len(mesh.verts)):
        (x, y, z), n, uv = mesh.verts[i]
        mesh.verts[i] = (x, y * (.795 / .765) + .03, z), n, uv
    for side in (-1, 1):
        for y in (-.56, .62):
            for z in ([.966] if lid else [-1.004, .25]):
                pin(mesh, side*.3195 - .0205, side*.3195 + .0205, y, z, .055)


def insert(mesh):
    # Dark seam between cap and body.
    base = ring(.43, .235, .69, .044)
    deck = ring(.528, .235, .69, .044)
    join(mesh, base, deck, DARK, {k: (93, 155, 165, 160) for k in (0, 4)})
    cap(mesh, base, False, DARK)
    cap(mesh, deck, True, (6, 155, 78, 181))
    pin(mesh, -.196, .196, *HINGE, .073, tex=STEEL)

    vent = (178, 155, 204, 185)
    side = (219, 155, 234, 185)
    lo, hi = [ring(z, .214, .333, .07, -.15) for z in (.508, 1.18)]
    mouth, well = [ring(z, .175, .293, .056, -.15) for z in (1.18, 1.019)]
    join(mesh, lo, hi, (6, 221, 11, 249), {0: vent, 2: side, 4: vent, 6: side})
    join(mesh, hi, mouth, LIP, {k: (156, 196, 160, 200) for k in (1, 3, 5, 7)})
    join(mesh, mouth, well, DARK)
    cap(mesh, lo, False, DARK)
    cap(mesh, well, True, DARK)

    # Wick and two cheeks on the narrow, deeply knurled wheel.
    low, high = [ring(z, .052, .052, .03, -.15) for z in (1.002, 1.18)]
    join(mesh, low, high, WICK)
    cap(mesh, low, False, WICK)
    cap(mesh, high, True, WICK)
    pin(mesh, -.087, .087, .412, .812, .257, 64, WHEEL, True)
    for sign in (-1, 1):
        def cheek(z, w):
            return [(x+sign*.136, y, h) for x, y, h in ring(z, .046, w, .025, .324)]

        low, middle, high = cheek(.512, .158), cheek(.88, .158), cheek(.956, .088)
        join(mesh, low, middle, (6, 221, 11, 240), {k: (6, 221, 21, 240) for k in (0, 4)})
        join(mesh, middle, high, LIP)
        cap(mesh, low, False, BRASS)
        cap(mesh, high, True, BRASS)
    pin(mesh, -.207, .207, .412, .812, .055)


def pose(i):
    mesh = mdlgen.Mesh(SIZE, SIZE, {})
    case(mesh, False)
    insert(mesh)
    lid = len(mesh.verts)
    case(mesh, True)
    angle = tau * (113 / 360) * (i / 8)
    c, s = cos(angle), sin(angle)

    def rotate(p, oy=0, oz=0):
        x, y, z = p
        return x, oy + (y-oy)*c - (z-oz)*s, oz + (y-oy)*s + (z-oz)*c

    mesh.verts[lid:] = [(rotate(p, *HINGE), rotate(n), uv) for p, n, uv in mesh.verts[lid:]]
    assert mesh.check_winding() == 0
    return mesh


def main():
    mdl, diffuse, detail = [str(PROGS / ('vr_lighter.mdl' + suffix)) for suffix in ('', '_0.png', '_0_norm.png')]
    guard = genguard.Guard('models_src/lighter/build_lighter.py', [mdl, diffuse, detail])
    colour, normal = paint()
    palette = Image.new('P', (1, 1))
    palette.putpalette(bytes(c for rgb in qpal.PALETTE[:224] for c in rgb))
    skin = colour.resize((SIZE, SIZE), Image.Resampling.BOX).quantize(palette=palette, dither=Image.Dither.NONE)
    assert max(skin.tobytes()) < 224
    poses = [pose(i) for i in range(9)]
    if mdl not in guard.kept:
        mdlgen.write_mdl(mdl, poses[0], [skin.tobytes()], 'lid', frames=poses[1:], clean=True)
    for img, path in [(colour, diffuse), (normal, detail)]:
        if path not in guard.kept:
            img.save(path, optimize=True)
    print(len(poses), 'poses,', len(poses[0].tris), 'triangles')
    guard.finish()


if __name__ == '__main__':
    main()
