#!/usr/bin/env python3
"""bsp_refresh_textures.py -- a compiled map's pictures put in again from a WAD, after the WAD's were redrawn at the same
size: no new compile for a change of colour.

    python Misc/quakevr/maps/bsp_refresh_textures.py <map.bsp> <wad> [texture ...] [--dry]

Every texture both have (or only those named) gets the WAD's pixels, all four sizes; its name, place and size stay, so
nothing else of the file changes and its .lit and .lux fit as before. (The light's bounce took its colour from the old
picture: only a compile changes that.) A texture of another size than the WAD's is an error.
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from bsp_strip_textures import miptexes  # noqa: E402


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


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("bsp")
    ap.add_argument("wad")
    ap.add_argument("texture", nargs="*")
    ap.add_argument("--dry", action="store_true", help="report only")
    args = ap.parse_args()
    bsp, wad = bytearray(open(args.bsp, "rb").read()), wad_miptexes(args.wad)
    want, found, changed = {t.lower() for t in args.texture}, set(), 0
    start, length = struct.unpack_from("<ii", bsp, 4 + 2 * 8)
    if start < 4 + 15 * 8 or length < 4 or start + length > len(bsp):
        sys.exit("invalid BSP texture lump")
    textures = list(miptexes(bsp))
    ends = sorted({t[4] for t in textures} | {start + length})
    limits = dict(zip(ends, ends[1:]))
    for _, name, w, h, at, offs in textures:
        new = wad.get(name.lower())
        if new is None or (want and name.lower() not in want):
            continue
        found.add(name.lower())
        nw, nh, *noffs = struct.unpack_from("<6I", new, 16)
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
    if changed and not args.dry:
        with open(args.bsp, "wb") as f:
            f.write(bsp)
    print("%s: %d textures of the WAD's, %d changed%s" % (args.bsp, len(found), changed, " (dry)" if args.dry else ""))


if __name__ == "__main__":
    main()
