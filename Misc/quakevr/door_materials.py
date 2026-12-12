#!/usr/bin/env python3
"""door_materials.py -- every door texture of the player's Quake maps, the material it breaks as and the sound its
pieces make (yardmaps s2; ROUND28 "yardmaps").

Reads each map in id1's paks (and hipnotic's and rogue's with --packs), finds its doors (func_door, func_door_secret),
takes each one's main texture as the game does (its biggest face's: vr_geomoddoors_frac.cpp mainTexture) and prints

    texture | doors | maps | by name | marked | breaks as | pieces sound

"by name": vr_blastkinds.cpp's materialPatterns (read from the source); "marked": quakevr/data/geomod_textures.txt's
material; "pieces sound": vr_physsound.cpp materialOfTexture's. --sheet <png>: the textures side by side (the palette is the
pak's), to judge them by eye. Nothing of id's is written anywhere but that picture (scratch only: never commit it).

    python Misc/quakevr/door_materials.py [--quake <folder>] [--packs] [--sheet scratch/doors.png]
"""
import argparse
import fnmatch
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "Misc", "trenchbroom"))
from make_id_wad import DEFAULT_QUAKE, pak_files  # noqa: E402

# vr_physsound.cpp materialOfTexture: a wall's material -> its loose pieces' sound; one with none: what a hand on it
# hears (vr_debris.cpp's table, read from the source), stone when that knows no better
SOUND = {"wood": "wood", "metal": "metal", "stone": "stone", "rock": "stone", "brick": "brick", "dirt": "dirt"}
TOUCH = {"Wood": "wood", "Metal": "metal", "Brick": "brick", "Natural": "dirt"}


def touch_table():
    src = open(os.path.join(ROOT, "Quake", "vr", "vr_debris.cpp"), encoding="utf-8").read()
    return [(n, m, p == "true") for n, m, p in re.findall(r'\{"([^"]+)",\s*Material::(\w+),\s*(true|false)\}', src)]


def sound_of(tex, material, table):
    if material != "unknown":
        return SOUND[material]
    t = tex.lower()
    t = t[2:] if len(t) > 2 and t[0] in "+-" else t
    t = t[1:] if t.startswith("{") else t
    for name, m, prefix in table:
        if t.startswith(name) if prefix else name in t:
            return TOUCH.get(m, "stone")
    return "stone"


def patterns():
    src = open(os.path.join(ROOT, "Quake", "vr", "vr_blastkinds.cpp"), encoding="utf-8").read()
    body = src[src.index("materialPatterns[] = {"):]
    body = body[:body.index("};")]
    return [(g, m.lower()) for g, m in re.findall(r'\{"([^"]+)",\s*Material::(\w+)\}', body)]


def marks():
    out = {}
    for line in open(os.path.join(ROOT, "quakevr", "data", "geomod_textures.txt"), encoding="utf-8"):
        w = line.split()
        if len(w) >= 3 and not line.startswith("//") and "material" in w:
            out[w[0].lower()] = w[w.index("material") + 1]
    return out


def named(tex, pats):
    t = tex.lower()
    if len(t) > 2 and t[0] in "+-" and (t[1].isdigit() or t[1].isalpha()):
        t = t[2:]
    for g, m in pats:
        if fnmatch.fnmatchcase(t, g):
            return m
    return "unknown"


def lump(bsp, i):
    off, ln = struct.unpack_from("<ii", bsp, 4 + 8 * i)
    return bsp[off:off + ln]


def door_textures(bsp):
    """(classname, main texture) of each door of a version 29 BSP."""
    if struct.unpack_from("<i", bsp, 0)[0] != 29:
        return
    ents = lump(bsp, 0).split(b"\0")[0].decode("latin1")
    verts, texinfo, faces = lump(bsp, 3), lump(bsp, 6), lump(bsp, 7)
    edges, surfedges, models, texl = lump(bsp, 12), lump(bsp, 13), lump(bsp, 14), lump(bsp, 2)
    ntex = struct.unpack_from("<i", texl, 0)[0]
    names = []
    for k in range(ntex):
        o = struct.unpack_from("<i", texl, 4 + 4 * k)[0]
        names.append(texl[o:o + 16].split(b"\0")[0].decode("latin1") if o >= 0 else "")

    def area(f):
        first, n = struct.unpack_from("<ih", faces, f * 20 + 4)
        pts = []
        for i in range(n):
            se = struct.unpack_from("<i", surfedges, 4 * (first + i))[0]
            v = struct.unpack_from("<HH", edges, 4 * abs(se))[0 if se >= 0 else 1]
            pts.append(struct.unpack_from("<3f", verts, 12 * v))
        ax = ay = az = 0.0
        for i in range(1, n - 1):
            a = [pts[i][j] - pts[0][j] for j in range(3)]
            b = [pts[i + 1][j] - pts[0][j] for j in range(3)]
            ax += a[1] * b[2] - a[2] * b[1]
            ay += a[2] * b[0] - a[0] * b[2]
            az += a[0] * b[1] - a[1] * b[0]
        return 0.5 * (ax * ax + ay * ay + az * az) ** 0.5

    for block in re.findall(r"\{([^{}]*)\}", ents):
        keys = dict(re.findall(r'"([^"]*)"\s+"([^"]*)"', block))
        cls = keys.get("classname", "")
        if cls not in ("func_door", "func_door_secret") or not keys.get("model", "").startswith("*"):
            continue
        m = int(keys["model"][1:])
        first, n = struct.unpack_from("<ii", models, m * 64 + 56)
        best = (0.0, "")
        for f in range(first, first + n):
            ti = struct.unpack_from("<h", faces, f * 20 + 10)[0]
            miptex = struct.unpack_from("<i", texinfo, ti * 40 + 32)[0]
            a = area(f)
            if a > best[0] and 0 <= miptex < ntex:
                best = (a, names[miptex])
        if best[1]:
            yield cls, best[1]


def miptex_of(bsp, want):
    texl = lump(bsp, 2)
    for k in range(struct.unpack_from("<i", texl, 0)[0]):
        o = struct.unpack_from("<i", texl, 4 + 4 * k)[0]
        if o >= 0 and texl[o:o + 16].split(b"\0")[0].decode("latin1").lower() == want:
            w, h = struct.unpack_from("<II", texl, o + 16)
            return w, h, texl[o + 40:o + 40 + w * h]
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--quake", default=DEFAULT_QUAKE)
    ap.add_argument("--packs", action="store_true", help="the mission packs' maps too (hipnotic, rogue)")
    ap.add_argument("--sheet", help="write the textures side by side to this PNG (scratch only)")
    args = ap.parse_args()
    pats, marked, table = patterns(), marks(), touch_table()
    rows, pixels, palette = {}, {}, None
    for game in ["id1"] + (["hipnotic", "rogue"] if args.packs else []):
        d = os.path.join(args.quake, game)
        if not os.path.isdir(d):
            continue
        for pak in sorted(f for f in os.listdir(d) if f.lower().endswith(".pak")):
            for fname, blob in pak_files(os.path.join(d, pak)):
                if fname == "gfx/palette.lmp" and palette is None:
                    palette = blob
                if not (fname.startswith("maps/") and fname.endswith(".bsp")) or fname.startswith("maps/b_"):
                    continue
                for cls, tex in door_textures(blob):
                    key = tex.lower()
                    r = rows.setdefault(key, {"n": 0, "maps": set()})
                    r["n"] += 1
                    r["maps"].add(os.path.basename(fname)[:-4])
                    if args.sheet and key not in pixels:
                        pixels[key] = miptex_of(blob, key)
    print("| texture | doors | maps | by name | marked | breaks as | pieces sound |")
    print("|---|---|---|---|---|---|---|")
    for key in sorted(rows):
        r = rows[key]
        base = key[2:] if key[0] in "+-" else key
        n = named(key, pats)
        mk = marked.get(base, "")
        mat = mk or n
        maps = sorted(r["maps"])
        print("| %s | %d | %s | %s | %s | %s | %s |" % (key, r["n"], " ".join(maps[:6]) + (" ..." if len(maps) > 6 else ""),
                                                      n, mk or "-", mat, sound_of(key, mat, table)))
    print("%d door textures, %d doors" % (len(rows), sum(r["n"] for r in rows.values())))
    if args.sheet and palette:
        from PIL import Image, ImageDraw
        keys = [k for k in sorted(rows) if pixels.get(k)]
        cell, cols = 80, 10
        sheet = Image.new("RGB", (cols * cell, ((len(keys) + cols - 1) // cols) * (cell + 12)), (20, 20, 20))
        draw = ImageDraw.Draw(sheet)
        for i, k in enumerate(keys):
            w, h, px = pixels[k]
            im = Image.frombytes("P", (w, h), px)
            im.putpalette(palette)
            im = im.convert("RGB")
            im.thumbnail((cell - 4, cell - 4))
            x, y = (i % cols) * cell, (i // cols) * (cell + 12)
            sheet.paste(im, (x + 2, y + 12))
            draw.text((x + 2, y), k[:12], fill=(255, 255, 255))
        sheet.save(args.sheet)
        print("sheet: %s (%d textures)" % (args.sheet, len(keys)))


if __name__ == "__main__":
    main()
