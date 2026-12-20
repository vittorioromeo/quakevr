#!/usr/bin/env python3
"""bsp_refresh_textures.py -- a compiled map's pictures put in again from a WAD, after the WAD's were redrawn at the same
size: no new compile for a change of colour.

    python Misc/quakevr/maps/bsp_refresh_textures.py <map.bsp> <wad> [texture ...] [--dry] [--resize]

Every texture both have (or only those named) gets the WAD's pixels, all four sizes; its name, place and size stay, so
nothing else of the file changes and its .lit and .lux fit as before. (The light's bounce took its colour from the old
picture: only a compile changes that.) A texture of another size than the WAD's is an error, unless --resize: the
texture lump is written anew and what comes after it in the file (the BSPX lumps too) moves along. A texel stays as
big in the world as it was, so a bigger picture only repeats less often (faces are lit by their texture's axes, not by
its size: the .lit and .lux still fit).
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from bsp_entities import bspx, lumps  # noqa: E402
from bsp_strip_textures import miptexes  # noqa: E402

TEXTURES = 2  # the lump


def wad_miptexes(path):
    """name -> the texture's bytes, of a WAD2."""
    d = open(path, "rb").read()
    magic, n, at = struct.unpack_from("<4sii", d, 0)
    if magic != b"WAD2":
        sys.exit("%s is no WAD2" % path)
    out = {}
    for i in range(n):
        pos, size, _, kind, compression = struct.unpack_from("<iiiBB", d, at + 32 * i)
        if kind != 68:  # WAD2 miptex
            continue
        if compression or size < 40 or pos < 12 or pos + size > len(d):
            sys.exit("%s: invalid or compressed miptex at entry %d" % (path, i))
        out[d[at + 32 * i + 16:at + 32 * i + 32].split(b"\0")[0].decode("latin1").lower()] = d[pos:pos + size]
    return out


def resized(bsp, pictures):
    """The map with these textures (index -> a WAD's miptex) in place of its own, whatever their sizes."""
    table = lumps(bsp)
    start, length = table[TEXTURES]
    count = struct.unpack_from("<i", bsp, start)[0]
    offs = struct.unpack_from("<%di" % count, bsp, start + 4)
    ends = sorted({o for o in offs if o >= 0} | {length})
    head, body = [count], bytearray()
    for k, o in enumerate(offs):
        if o < 0:
            head.append(-1)
            continue
        head.append(4 + 4 * count + len(body))
        old = bsp[start + o:start + ends[ends.index(o) + 1]]
        body += old[:16] + pictures[k][16:] if k in pictures else old
        body += b"\0" * (-len(body) % 4)
    lump = struct.pack("<%di" % (count + 1), *head) + body
    after = start + length + (-length % 4)
    moved = start + len(lump) - after
    _, entries = bspx(bsp, table)
    out = bsp[:start] + lump + bsp[after:]
    struct.pack_into("<ii", out, 4 + 8 * TEXTURES, start, len(lump))
    for i, (o, n) in enumerate(table):
        if i != TEXTURES and o > start:
            struct.pack_into("<ii", out, 4 + 8 * i, o + moved, n)
    for e in entries:
        o, n = struct.unpack_from("<ii", bsp, e + 24)
        struct.pack_into("<ii", out, (e + moved if e > start else e) + 24, o + moved if o > start else o, n)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("bsp")
    ap.add_argument("wad")
    ap.add_argument("texture", nargs="*")
    ap.add_argument("--dry", action="store_true", help="report only")
    ap.add_argument("--resize", action="store_true", help="also pictures of another size than the map's")
    args = ap.parse_args()
    bsp, wad = bytearray(open(args.bsp, "rb").read()), wad_miptexes(args.wad)
    want, found, changed, bigger = {t.lower() for t in args.texture}, set(), 0, {}
    start, length = struct.unpack_from("<ii", bsp, 4 + 2 * 8)
    if start < 4 + 15 * 8 or length < 4 or start + length > len(bsp):
        sys.exit("invalid BSP texture lump")
    textures = list(miptexes(bsp))
    ends = sorted({t[4] for t in textures} | {start + length})
    limits = dict(zip(ends, ends[1:]))
    for k, name, w, h, at, offs in textures:
        new = wad.get(name.lower())
        if new is None or (want and name.lower() not in want):
            continue
        found.add(name.lower())
        nw, nh, *noffs = struct.unpack_from("<6I", new, 16)
        if (nw, nh) != (w, h) and offs[0] and args.resize:
            bigger[k] = new
            print("%-16s put in again, %d x %d (it was %d x %d)" % (name, nw, nh, w, h))
            continue
        if (nw, nh) != (w, h) or not offs[0]:
            sys.exit("%s: %d x %d in the map%s, %d x %d in the WAD" % (name, w, h, "" if offs[0] else " (no pixels)", nw, nh))
        differ = 0
        for level in range(4):
            size = (w >> level) * (h >> level)
            a, b = at + offs[level], noffs[level]
            if min(offs[level], b) < 40 or not size or a + size > limits.get(at, 0) or b + size > len(new):
                sys.exit("%s: invalid or truncated mip level %d" % (name, level))
            differ += bsp[a:a + size] != new[b:b + size]
            bsp[a:a + size] = new[b:b + size]
        changed += differ > 0
        print("%-16s %s" % (name, "put in again" if differ else "as it was"))
    if want - found:
        sys.exit("not in both: %s" % ", ".join(sorted(want - found)))
    if bigger:
        bsp, changed = resized(bsp, bigger), changed + len(bigger)
    if changed and not args.dry:
        with open(args.bsp, "wb") as f:
            f.write(bsp)
    print("%s: %d textures of the WAD's, %d changed%s" % (args.bsp, len(found), changed, " (dry)" if args.dry else ""))


if __name__ == "__main__":
    main()
