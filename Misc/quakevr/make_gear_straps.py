"""Build the two wearable leather loops. Run with Python, Pillow and numpy."""
from math import cos, sin, tau, dist
from pathlib import Path
import sys
import numpy as np
from PIL import Image

import genguard
import mdlgen

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS / 'blender/addons/quakevr_models'))
import qpal

PROGS = TOOLS.parents[1] / 'quakevr/progs'
W, H = 256, 128
REGIONS = dict(tab=(8, 64, 40, 120), edge=(56, 68, 109, 75),
               lining=(55, 87, 181, 111), brass=(200, 74, 232, 106))


def leather():
    """Warm saddle leather, burnished edges, dark lining, waxed thread and brass."""
    rng = np.random.default_rng(413)
    y, x = np.indices((H, W))
    def grain(size):
        a = rng.standard_normal((H//size, W//size)).astype('f')
        return np.asarray(Image.fromarray(a).resize((W, H), Image.Resampling.BICUBIC))

    fine, stains = grain(1), grain(7)
    wear = fine * .125 + grain(2) * .12 + stains * .14 + grain(14) * .11
    rgb = (1 + wear[..., None]) * [81, 33, 17]
    height = .09 * fine + .16 * stains
    def paint(mask, col, relief=0, variation=1):
        rgb[mask] = (1 + wear[mask, None] * variation) * col
        height[mask] += relief

    # Continuous strap UVs. The little holes are recessed in the skin.
    edge = np.minimum(abs(y - 9), abs(y - 31))
    paint(edge <= 2, [84, 36, 20], -.35)
    paint(edge == 1, [125, 64, 32], .4)
    for u in range(10, W, 16):
        r = (x-u)**2 + (y-20)**2
        paint(r <= 7, [177, 88, 42], .12)
        paint(r <= 4, [37, 15, 8], -1.3, .4)
        paint((r <= 3) & (y < 21), [13, 7, 5], -.5)
    paint(y >= 50, [58, 25, 13])
    paint((y >= 64) & (y < 79) & (x > 50), [116, 55, 28])
    paint((y >= 80) & (x > 50), [34, 15, 8])
    # Stitched mounting ears with a recessed border.
    rim = np.minimum(16 - abs(x-24), 28 - abs(y-92))
    paint(rim == 1, [165, 84, 40], .35)
    paint((rim >= 3) & (rim <= 5), [43, 17, 10], -.3)
    paint((rim == 4) & (np.where(abs(x-24) == 12, y, x) % 6 < 4), [208, 146, 77], .8, .45)
    d = ((x-216)**2 + (y-90)**2)**.5
    paint(d < 24, [91, 48, 14], 0, .4)
    paint(d < 14, [188, 117, 41], .2, .38)
    paint((x-213)**2 + (y-85)**2 < 40, [255, 207, 103], .1, .2)
    dv, du = np.gradient(height)
    normals = np.stack((-du, dv, np.ones_like(du)), axis=2)
    normals /= np.linalg.norm(normals, axis=2, keepdims=True)
    return Image.fromarray(rgb.clip(0, 255).astype('uint8')), Image.fromarray((127.5*normals+127.5).round().astype('uint8'))


def loop(mesh, z, lamp):
    # Axes match gearMount. The lamp hangs lens down and the lighter stands upright.
    hx, hy, r, half = (.407, .407, .407, .104) if lamp else (.363, .86, .155, .122)
    def ring(inset):
        a = []
        for corner in range(4):
            for j in range(6 if lamp else 5):
                t = (corner + j/(6 if lamp else 4))*tau/4
                a.append(((hx-r)*(1 if corner in (0, 3) else -1) + (r-inset)*cos(t),
                          (hy-r)*(1 if corner < 2 else -1) + (r-inset)*sin(t)))
        return a + [a[0]]

    outer, inner = ring(-.046), ring(0)
    lengths = [dist(a, b) for a,b in zip(outer, outer[1:])]
    total = sum(lengths)
    s = 0
    for i, length in enumerate(lengths):
        u, v = round(238*s/total), round(238*(s+length)/total)
        mesh.regions['band'] = (7+u, 7, 9+v, 33)
        s += length
        a,b = outer[i:i+2]
        c,d = inner[i:i+2]
        lo, hi = z-half, z+half
        mesh.quad((*a,lo), (*b,lo), (*b,hi), (*a,hi), 'band')
        mesh.quad((*d,lo), (*c,lo), (*c,hi), (*d,hi), 'lining')
        mesh.quad((*a,hi), (*b,hi), (*d,hi), (*c,hi), 'edge')
        mesh.quad((*b,lo), (*a,lo), (*c,lo), (*d,lo), 'edge')


def rivet(mesh, x, y, z, r):
    # Low domes, readable even with the palette skin.
    def circle(depth, radius):
        return [(x+depth, y+radius*cos(i*tau/10), z+radius*sin(i*tau/10)) for i in range(10)]
    rim, crown = circle(-.004, r), circle(.035, r*.77)
    for i in range(10):
        mesh.quad(rim[i-1], rim[i], crown[i], crown[i-1], 'brass')
        base = len(mesh.verts)
        for p in (crown[i-1], crown[i], (x+.055,y,z)):
            mesh.verts.append((p, mdlgen.norm((r,p[1]-y,p[2]-z)),
                               (round(216+16*(p[1]-y)/r), round(90-16*(p[2]-z)/r))))
        mesh.tris.append((base, base+2, base+1))


def model(lamp):
    mesh = mdlgen.Mesh(W,H,REGIONS.copy())
    heights = (.28, 1.33) if lamp else (.40,)
    for z in heights:
        loop(mesh,z,lamp)
    # Tabs lie against the chest, with short returns around the sides of each loop.
    for side in (-1, 1):
        x, y = (-.32, .578*side) if lamp else (-.25, .995*side)
        low, high = (.28, 1.33) if lamp else (.21, 1.01)
        a,b = low-.14, high+.14
        w = .123
        face = [(x,y-w,a),(x,y+w,a),(x,y+w,b),(x,y-w,b)]
        back = [(x-.08,u,v) for _,u,v in face]
        mesh.quad(*face, 'tab')
        mesh.quad(*reversed(back), 'lining')
        for i in range(4):
            mesh.quad(back[i-1],back[i],face[i],face[i-1],'lining')
        for z in heights:
            mesh.box((x/2,side*(.462 if lamp else .894),z),(-x/2+.025,.048,.088),'lining',bevel=.018)
        for z in (low,high):
            rivet(mesh,x,y,z,.077)
    return mesh


def main():
    color, normal = leather()
    palette = Image.new('P', (1,1))
    palette.putpalette(bytes(c for rgb in qpal.PALETTE[:224] for c in rgb))
    skin = color.quantize(palette=palette, dither=Image.Dither.NONE).tobytes()
    for item in ('lamp','lighter'):
        mesh = model(item=='lamp')
        paths = [str(PROGS / ('vrstrap_'+item+'.mdl'+suffix)) for suffix in ('','_0.png','_0_norm.png')]
        guard = genguard.Guard('make_gear_straps.py', paths)
        if paths[0] not in guard.kept:
            mdlgen.write_mdl(paths[0],mesh,[skin],'strap',clean=True)
        for img,path in zip((color,normal),paths[1:]):
            if path not in guard.kept:
                img.save(path, optimize=True)
        guard.finish()
        print(item, len(mesh.tris), 'triangles')


if __name__ == '__main__':
    main()
