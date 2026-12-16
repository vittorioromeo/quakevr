"""Build the two wearable leather loops. Run with Python, Pillow and numpy."""
from math import cos, sin, tau, dist
from pathlib import Path
import sys
import numpy as np
from PIL import Image

import genguard
import mdlgen
import make_holster

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS / 'blender/addons/quakevr_models'))
import qpal

PROGS = TOOLS.parents[1] / 'quakevr/progs'
W, H = 256, 128
REGIONS = dict(tab=(8, 64, 40, 120), edge=(56, 68, 109, 75),
               lining=(55, 87, 181, 111), iron=(200, 74, 232, 106))


def leather():
    """Reuse the hip and shoulder holster skin, including its blackened iron."""
    size = make_holster.SKIN
    source = np.frombuffer(make_holster.paint_skin(), dtype=np.uint8).reshape(size, size)
    y, x = np.indices((H, W))

    skin = np.empty((H, W), dtype=np.uint8)

    def patch(name, rect):
        a,b,c,d = make_holster.REGIONS[name]
        left, top, right, bottom = rect
        v, u = np.indices((bottom-top, right-left))
        skin[top:bottom,left:right] = source[b + v//2 % (d-b), a + u//2 % (c-a)]

    patch('rim', (0, 0, W, H))
    patch('loop', (0, 4, W, 36))
    patch('welt', (52, 64, 114, 80))
    patch('iron', (196, 70, 236, 111))
    plate = make_holster.REGIONS['plate']
    skin[64:121, 8:41] = Image.fromarray(source).crop(plate).resize((33, 57), Image.Resampling.NEAREST)
    # Sparse belt holes and a single worn highlight on each stud.
    holes = ((x-2)%24-12)**2 + (y-20)**2
    skin[holes <= 5] = 16
    skin[holes <= 2] = 0
    skin[(x-213)**2 + (y-85)**2 < 32] = 5
    rgb = np.asarray(qpal.PALETTE, dtype=np.uint8)[skin]
    height = rgb.mean(axis=2) / 180
    height[holes <= 5] -= .45
    dv, du = np.gradient(height)
    normals = np.stack((-du, dv, np.ones_like(du)), axis=2)
    normals /= np.linalg.norm(normals, axis=2, keepdims=True)
    return skin.tobytes(), Image.fromarray(rgb), Image.fromarray((127.5*normals+127.5).round().astype('uint8'))


def loop(mesh, z, lamp):
    # Axes match gearMount. The lamp hangs lens down and the lighter stands upright.
    hx, hy, r, half = (.407, .407, .407, .104) if lamp else (.363, .86, .155, .122)
    def ring(inset):
        a = []
        for corner in range(4):
            for j in range(5 if lamp else 4):
                t = (corner + j/(5 if lamp else 3))*tau/4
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
        return [(x+depth, y+radius*cos(i*tau/8), z+radius*sin(i*tau/8)) for i in range(8)]
    rim, crown = circle(-.004, r), circle(.035, r*.77)
    for i in range(8):
        mesh.quad(rim[i-1], rim[i], crown[i], crown[i-1], 'iron')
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
    skin, color, normal = leather()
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
