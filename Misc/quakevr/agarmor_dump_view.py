"""agarmor_dump_view.py -- pictures of an armed humanoid's armour as it is made (xbowarmour; archive/ROUND26.md, "xbowarmour").

Reads the "agd" lines `vr_agarmor_dump <model>` prints (vr_agarmor.cpp dump_f) from a run's console output and draws,
flat-shaded with a painter's sort, in four views (front, its right side, behind, three-quarter):
  row 1: the body, each piece's region (the skin its plates follow) in its own colour, the rest grey;
  row 2: the shell made (its plates), each piece in its own colour, over the body in grey.
Usage: python agarmor_dump_view.py <dump.txt> <out.png> [label]
"""
import math
import sys

from PIL import Image, ImageDraw

COLOURS = [(230, 200, 40), (200, 120, 220), (80, 160, 255), (40, 220, 220), (255, 120, 60), (255, 70, 120),
           (90, 220, 90), (40, 140, 60), (170, 120, 60), (120, 90, 200)]
NAMES = ["cuirass", "helmet", "pauldron_l", "pauldron_r", "bracer_l", "bracer_r", "thigh_l", "thigh_r", "shin_l",
         "shin_r"]
SIZE = 360


def read(path):
    body, tris, region, verts, faces = [], [], {}, [], []
    head, head_tris = [], []
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            w = line.split()
            if len(w) < 2 or w[0] != "agd":
                continue
            k = w[1]
            try:
                if k == "b":
                    body.append(tuple(float(x) for x in w[2:5]))
                elif k == "t":
                    tris.append(tuple(int(x) for x in w[2:5]))
                elif k == "r":
                    region.setdefault(int(w[3]), int(w[2]))
                elif k == "v":
                    verts.append((int(w[2]), int(w[3]), tuple(float(x) for x in w[4:7])))
                elif k == "f":
                    faces.append(tuple(int(x) for x in w[2:5]))
                elif k == "hb":  # the player's head's own mesh (helmfit): drawn with the body
                    head.append(tuple(float(x) for x in w[2:5]))
                elif k == "ht":
                    head_tris.append(tuple(int(x) for x in w[2:5]))
            except (ValueError, IndexError):
                continue
    n = len(body)
    body += head
    tris += [(a + n, b + n, c + n) for a, b, c in head_tris]
    return body, tris, region, verts, faces


def view(yaw_deg):
    a = math.radians(yaw_deg)
    # camera looking at the model from direction (cos a, sin a, 0): screen x along its right, depth towards it
    fwd = (math.cos(a), math.sin(a), 0.0)
    right = (math.sin(a), -math.cos(a), 0.0)
    return fwd, right


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def draw(img, ox, polys, fwd, right, box):
    (lo_u, hi_u, lo_v, hi_v) = box
    scale = (SIZE - 20) / max(hi_u - lo_u, hi_v - lo_v)
    cu, cv = (lo_u + hi_u) / 2, (lo_v + hi_v) / 2
    light = (0.5, -0.3, 0.8)
    n = math.sqrt(dot(light, light))
    light = (light[0] / n, light[1] / n, light[2] / n)
    items = []
    for pts, col in polys:
        depth = sum(dot(p, fwd) for p in pts) / 3
        nrm = cross(sub(pts[1], pts[0]), sub(pts[2], pts[0]))
        ln = math.sqrt(dot(nrm, nrm)) or 1.0
        nrm = (nrm[0] / ln, nrm[1] / ln, nrm[2] / ln)
        shade = 0.35 + 0.65 * abs(dot(nrm, light))
        c = tuple(int(x * shade) for x in col)
        scr = [(ox + SIZE / 2 + (dot(p, right) - cu) * scale, SIZE / 2 - (p[2] - cv) * scale) for p in pts]
        items.append((depth, scr, c))
    items.sort(key=lambda x: x[0])
    d = ImageDraw.Draw(img)
    for _, scr, c in items:
        d.polygon(scr, fill=c, outline=tuple(int(x * 0.6) for x in c))


def main():
    path, out = sys.argv[1], sys.argv[2]
    label = sys.argv[3] if len(sys.argv) > 3 else path
    body, tris, region, verts, faces = read(path)
    yaws = [0, -90, 180, -40]  # front, its right, behind, three-quarter
    img = Image.new("RGB", (SIZE * len(yaws), SIZE * 2 + 20), (24, 24, 28))
    for i, yaw in enumerate(yaws):
        fwd, right = view(yaw)
        us = [dot(p, right) for p in body]
        zs = [p[2] for p in body]
        box = (min(us), max(us), min(zs), max(zs))
        polys = []
        for t in tris:
            pts = [body[k] for k in t]
            owners = [region.get(k, -1) for k in t]
            own = owners[0] if owners[0] == owners[1] == owners[2] else -1
            polys.append((pts, COLOURS[own] if own >= 0 else (110, 110, 110)))
        draw(img, i * SIZE, polys, fwd, right, box)
        polys = [([body[k] for k in t], (70, 70, 70)) for t in tris]
        for f in faces:
            if max(f) >= len(verts):
                continue
            piece = verts[f[0]][0]
            polys.append(([verts[k][2] for k in f], COLOURS[piece % len(COLOURS)]))
        draw(img, i * SIZE, polys, fwd, right, box)  # (drawn onto a second row below)
        img2 = img.crop((i * SIZE, 0, (i + 1) * SIZE, SIZE))
        img.paste(img2, (i * SIZE, SIZE))
    # redo row 1 cleanly: region only (the shell drew over it)
    for i, yaw in enumerate(yaws):
        fwd, right = view(yaw)
        us = [dot(p, right) for p in body]
        zs = [p[2] for p in body]
        box = (min(us), max(us), min(zs), max(zs))
        ImageDraw.Draw(img).rectangle((i * SIZE, 0, (i + 1) * SIZE - 1, SIZE - 1), fill=(24, 24, 28))
        polys = []
        for t in tris:
            pts = [body[k] for k in t]
            owners = [region.get(k, -1) for k in t]
            own = owners[0] if owners[0] == owners[1] == owners[2] else -1
            polys.append((pts, COLOURS[own] if own >= 0 else (110, 110, 110)))
        draw(img, i * SIZE, polys, fwd, right, box)
    ImageDraw.Draw(img).text((6, SIZE * 2 + 4), label + "  (top: regions; bottom: plates)", fill=(230, 230, 230))
    img.save(out)
    print("wrote", out, "body", len(body), "tris", len(tris), "shell", len(verts), len(faces))


if __name__ == "__main__":
    main()
