"""Build both static props and their skins with Python, Pillow and numpy. Run from any directory."""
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
SCALE = 2  # Paint and tangent-space detail per MDL texel along each axis.
SIDES = 12


def noise(rng, shape, w, h):
    y, x = shape
    grid = rng.standard_normal((round(y / h), round(x / w))).astype('f')
    return np.asarray(Image.fromarray(grid).resize((x, y), Image.Resampling.BICUBIC))


def paint(bundle, width):
    rng = np.random.default_rng(1039)
    shape = (128 * SCALE, width * SCALE)
    y, x = (np.indices(shape) + .5) / SCALE - .5
    grain = noise(rng, shape, 1, 1)
    stain = noise(rng, shape, 3, 5)
    pits = noise(rng, shape, .6, .6)
    wear = noise(rng, shape, 1, 11)
    flecks = (stain + grain + pits > 3.5)
    u = (x - 2) % 64 - 32
    z = (63 - y) / 12
    # Red paper, long folds, abrasions and accumulated grime below the bands.
    fold = np.exp(-((u + 21 + .12 * wear) / .48)**2)
    light = 1 + .11 * grain + .04 * pits + .095 * wear + .13 * stain + .26 * flecks - .42 * fold
    light += .12 * np.cos(u * tau / 5) ** 14
    if bundle:
        light *= np.clip(1.13 - .058 * abs(u), .32, 1)
    light *= 1 - .5 * np.exp(-np.maximum(abs(z - 2.64) - .56, 0) * 5)
    light *= 1 - .5 * np.exp(-np.maximum(abs(z + 2.98) - .56, 0) * 5)
    light *= np.where(abs(z) > 4.31, .62, 1)
    light += .18 * (abs(abs(z) - 4.28) < .06)
    red = light[..., None] * [144, 40, 23] + stain[..., None] * [0, 5, 5]
    height = .117 * grain + .074 * pits + .14 * wear - .44 * fold

    # Torn ochre print. The two horns curve inwards around the projecting spine.
    ink = Image.new('L', (shape[1], shape[0]))
    draw = ImageDraw.Draw(ink)
    horn = [(3, -19), (7, -16), (10, -11), (11, -6), (11, -3), (10, 0),
            (7, 3), (6, 8), (4, 10), (5, 5), (4, 4), (0, 4), (0, -1),
            (4, -1), (7, -3), (8, -6), (8, -10), (6, -15)]
    for cx in range(34, width - 58, 64):
        for sign in (-1, 1):
            points = [(cx + sign * i, 61 + j) for i, j in horn]
            draw.polygon([((i + .5)*SCALE, (j + .5)*SCALE) for i, j in points], fill=255)
        draw.polygon([(i*SCALE, j*SCALE) for i, j in
                      [(cx-1.6, 56), (cx+1.6, 56), (cx+1.4, 66), (cx, 84), (cx-1.4, 66)]], fill=255)
    mask = np.asarray(ink) > 0
    gold = (1 + .078 * grain + .046 * pits + .08 * stain - .45 * (pits + grain > 2.1))
    gold += .22 * ~np.roll(mask, (1, 1), (0, 1))
    red *= np.where(np.roll(mask, (3, 2), (0, 1)), .62, 1)[..., None]
    rgb = np.where(mask[..., None], gold[..., None] * [190, 130, 74], red)
    height += .44 * mask

    # Rolled iron edges and square-headed studs, with oxidised pits and glints.
    metal = x > width - 61
    dx = (x - width + 32 + 4) % 16 - 8
    dy = (y - 14 + 12) % 24 - 12
    rim = abs(dy)
    rust = np.maximum(0, .56 * stain + .47 * grain)
    iron = 1 + .12 * pits + .19 * grain + .16 * stain + .15 * np.cos(dx * tau / 16)
    iron += .53 * (abs(dy + 4.7) < .62) + .26 * (abs(dy - 4.7) < .44)
    iron *= np.where(rim > 5.25, .48, 1)
    edge = np.maximum(abs(dx), abs(dy))
    iron -= .48 * np.exp(-((edge - 1.84) / .62)**2)
    iron += .41 * (edge < 1.5) + .6 * ((dy + dx < -1) & (edge < 1.5))
    rgb[metal] = (iron[..., None] * [74, 63, 54] + rust[..., None] * [33, 3, -12])[metal]
    height[metal] = (.19 * grain + .10 * pits + .8 * (edge < 1.5) - .23 * (edge < 2)
                     - .52 * np.clip(rim - 4.6, 0, 1.5))[metal]

    # Crimped end labels. The centre of the top marks the engine's attachment point.
    for cy in (70, 105):
        select = metal & (abs(y - cy) < 16)
        r = np.hypot(x - width + 32, y - cy)
        face = .89 + .12 * grain + .13 * stain + .08 * pits
        face += .44 * np.exp(-((r - 7) / .62)**2) - .36 * (r > 7.7)
        if cy == 70:
            face += .55 * np.exp(-((r - 2.5) / .46)**2) - .77 * (r < 2)
        rgb[select] = (face[..., None] * [93, 67, 51])[select]
        height[select] = (.49 * face + .08 * grain)[select]

    # Continue each paper edge through the mip gutter, including the seam at the back.
    for left in range(4, width - 61, 64):
        for tile in (rgb, height):
            tile[:, (left - 2)*SCALE:left*SCALE] = tile[:, left*SCALE:(left+2)*SCALE]
            tile[:, (left + 61)*SCALE:(left + 63)*SCALE] = tile[:, (left+59)*SCALE:(left+61)*SCALE]
    dv, du = np.gradient(height)
    normal = np.stack([-du, dv, np.ones_like(du)], axis=2)
    normal /= np.linalg.norm(normal, axis=2, keepdims=True)
    return (Image.fromarray(np.clip(rgb, 0, 255).astype('uint8')),
            Image.fromarray(np.rint(normal * 127.5 + 127.5).astype('uint8')))


def circle(angle, r):
    return r * cos(angle), r * sin(angle)


def strip(mesh, low, high, us, v0, v1):
    """Two corresponding rings. Each quad has its own flat normal."""
    for i in range(len(low)):
        j = (i + 1) % len(low)
        k = i % (len(us) - 1)
        u0, u1 = us[k], us[k + 1]
        mesh.regions['face'] = (u0 - 1, v1 - 1, u1 + 1, v0 + 1)
        mesh.quad(low[i], low[j], high[j], high[i], 'face')


def tube(mesh, angle, offset, radius, tile):
    x, y = circle(angle, offset)
    angles = [angle + tau * (k / SIDES - .5) for k in range(SIDES)]

    def ring(r, z):
        return [(x + cos(a) * r, y + sin(a) * r, z) for a in angles]

    us = range(4 + 64 * tile, 65 + 64 * tile, 5)
    body = [ring(.64, -4.5), ring(radius, -4.33), ring(radius, 4.33), ring(.64, 4.5)]
    for lo, hi, v0, v1 in zip(body, body[1:], (117, 115, 11), (115, 11, 9)):
        strip(mesh, lo, hi, us, v0, v1)

    for pts, sign, cy in [(body[0], -1, 105), (body[-1], 1, 105 if offset else 70)]:
        base = len(mesh.verts)
        for p, a in zip(pts, angles):
            uv = mesh.skin_w - 32 + round(8 * cos(a)), cy - sign * round(8 * sin(a))
            mesh.verts.append((p, (0, 0, sign), uv))
        for i in range(1, SIDES - 1):
            a = base + i
            mesh.tris.append((base, a + 1, a) if sign > 0 else (base, a, a + 1))


def band(mesh, z, offset, row):
    # Wrap the entire silhouette, with two rounded corners per sixth of the bundle.
    def ring(r, dz):
        points = []
        for k in range(6):
            a = tau * k / 6
            x, y = circle(a, offset)
            for i in range(3 if offset else 2):
                dx, dy = circle(a + (i - 1) * tau / 12, r)
                points.append((x + dx, y + dy, z + dz))
        return points

    r = 2.55 - offset if offset else .85
    inner, outer = r - .13, r
    rings = [ring(inner, -.49), ring(outer, -.49), ring(outer, .49), ring(inner, .49)]
    # Repeat the same iron across pairs of adjacent sides.
    steps = (0, 4, 8, 24, 28, 32, 48) if offset else range(0, 49, 4)
    us = [mesh.skin_w - 56 + u for u in steps]
    for i, (v0, v1) in enumerate([(7, 5), (5, -5), (-5, -7), (-7, -11)]):
        strip(mesh, rings[i], rings[(i + 1) % 4], us, row + v0, row + v1)


def build(bundle):
    width = 256 if bundle else 128
    mesh = mdlgen.Mesh(width, 128, {})
    offset = 1.63 if bundle else 0
    tube(mesh, 0, 0, .79, 0)
    if bundle:
        for i in range(6):
            tube(mesh, i * tau / 6, offset, .8, i % 3)
    band(mesh, 2.8, offset, 14)
    band(mesh, -2.8, offset, 38)
    colour, normal = paint(bundle, width)
    pal = Image.new('P', (1, 1))
    pal.putpalette(bytes(c for rgb in qpal.PALETTE[:224] for c in rgb))
    skin = colour.resize((width, 128), Image.Resampling.BOX).quantize(palette=pal, dither=Image.Dither.NONE)
    assert max(skin.tobytes()) < 224
    return mesh, skin.tobytes(), colour, normal


if __name__ == '__main__':
    files = [[str(PROGS / (name + '.mdl' + suffix)) for suffix in ('', '_0.png', '_0_norm.png')]
             for name in ('vr_dynamite', 'vr_dynbundle')]
    guard = genguard.Guard('models_src/dynamite/build_dynamite.py', sum(files, []))
    for bundle, (mdl, diffuse, detail) in enumerate(files):
        mesh, skin, colour, normal = build(bundle)
        if mdl not in guard.kept:
            mdlgen.write_mdl(mdl, mesh, [skin], 'idle', clean=True)
        for img, path in [(colour, diffuse), (normal, detail)]:
            if path not in guard.kept:
                img.save(path, optimize=True)
        print(Path(mdl).name, len(mesh.tris), 'triangles')
    guard.finish()
