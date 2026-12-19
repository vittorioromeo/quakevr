#!/usr/bin/env python3
"""bsp_strip_textures.py -- a compiled map without id's pictures: every texture that is not our own keeps its name and
size and loses its pixels (zeroed; the miptex's four offsets 0). The game fills them at the map's load from the
player's own Quake maps, by name (Quake/vr/vr_maptex.cpp; MAPPING.md "id's textures by name").

    python Misc/quakevr/maps/bsp_strip_textures.py <map.bsp> [--keep <wad> ...] [--quake <folder>] [--dry]

--keep: the WADs whose textures stay in the file (default: quakevr/wads/quakevr_dev.wad, qvr_destruct.wad and
qvr_hubground.wad and qvr_hubpine.wad, the ones we draw and may ship). Nothing else of the file changes: its size, its other lumps and their offsets are the same, so
it needs no new .lit or .lux and no new vis; the zeroes pack to nothing in the installer. Run it again on a stripped
file: nothing to do. --dry: only the report.

The report says where a player's game will find each stripped texture: in the shareware's pak0 (every install has it,
the Quest's too), only in the full game's pak1, only in a mission pack, or nowhere (then it is drawn as a plain check:
keep such a texture in the file, or change it). Exit code 1 if any is nowhere, or of another size than id's.
"""
import argparse
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "Misc", "trenchbroom"))
from make_id_wad import DEFAULT_QUAKE, pak_files  # noqa: E402

OWN = ["quakevr/wads/quakevr_dev.wad", "quakevr/wads/qvr_destruct.wad", "quakevr/wads/qvr_hubground.wad",
       "quakevr/wads/qvr_hubpine.wad"]


def wad_names(path):
    d = open(path, "rb").read()
    magic, n, at = struct.unpack_from("<4sii", d, 0)
    if magic != b"WAD2":
        sys.exit("%s is no WAD2" % path)
    return {d[at + 32 * i + 16:at + 32 * i + 32].split(b"\0")[0].decode("latin1").lower() for i in range(n)}


def miptexes(bsp):
    """(index, name, width, height, miptex offset in the file, its four offsets) of each texture of a BSP."""
    off, ln = struct.unpack_from("<ii", bsp, 4 + 2 * 8)
    if ln < 4:
        return
    n = struct.unpack_from("<i", bsp, off)[0]
    for k in range(n):
        o = struct.unpack_from("<i", bsp, off + 4 + 4 * k)[0]
        if o < 0:
            continue
        at = off + o
        name = bsp[at:at + 16].split(b"\0")[0].decode("latin1")
        w, h = struct.unpack_from("<II", bsp, at + 16)
        yield k, name, w, h, at, struct.unpack_from("<4I", bsp, at + 24)


def id_textures(quake):
    """name -> (size, where): 'pak0' (the shareware's), 'pak1', or a mission pack's name."""
    out = {}
    for game in ("id1", "hipnotic", "rogue"):
        d = os.path.join(quake, game)
        if not os.path.isdir(d):
            continue
        for pak in sorted(f for f in os.listdir(d) if f.lower().endswith(".pak")):
            where = pak[:-4].lower() if game == "id1" else game
            for fname, blob in pak_files(os.path.join(d, pak)):
                if fname.startswith("maps/") and fname.endswith(".bsp") and struct.unpack_from("<i", blob, 0)[0] == 29:
                    for _, name, w, h, _, offs in miptexes(blob):
                        if offs[0]:
                            out.setdefault(name.lower(), ((w, h), where))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("bsp")
    ap.add_argument("--keep", action="append", help="a WAD whose textures stay (repeat; default: our two)")
    ap.add_argument("--quake", default=DEFAULT_QUAKE)
    ap.add_argument("--dry", action="store_true", help="report only")
    args = ap.parse_args()
    keep = set()
    for w in args.keep or [os.path.join(ROOT, p) for p in OWN]:
        keep |= wad_names(w)
    bsp = bytearray(open(args.bsp, "rb").read())
    if struct.unpack_from("<i", bsp, 0)[0] not in (29, 0x32505342):
        sys.exit("%s: not a BSP 29 or BSP2 file" % args.bsp)
    ids = id_textures(args.quake)
    kept, stripped, already, places, bad = [], [], 0, {}, []
    for _, name, w, h, at, offs in miptexes(bsp):
        key = name.lower()
        if key in keep:
            kept.append(name)
            continue
        size, where = ids.get(key, (None, "nowhere"))
        if size and size != (w, h):
            bad.append("%s is %dx%d here, %dx%d in id's maps" % (name, w, h, size[0], size[1]))
            where = "nowhere"
        places.setdefault(where, []).append(name)
        if where == "nowhere":
            if not size:
                bad.append("%s is in none of id's maps (and in none of the kept WADs): left in the file" % name)
            continue
        if offs[0] == 0:
            already += 1
            continue
        pixels = w * h + (w // 2) * (h // 2) + (w // 4) * (h // 4) + (w // 8) * (h // 8)
        end = min(at + 40 + pixels, len(bsp))
        bsp[at + 40:end] = bytes(end - at - 40)
        struct.pack_into("<4I", bsp, at + 24, 0, 0, 0, 0)
        stripped.append(name)
    print("%s: %d textures of ours kept, %d of id's stripped%s" % (os.path.basename(args.bsp), len(kept), len(stripped),
                                                                  " (%d were already)" % already if already else ""))
    for where in ("pak0", "pak1", "hipnotic", "rogue", "nowhere"):
        if places.get(where):
            names = sorted(places[where])
            print("  %s: %d%s" % ({"pak0": "in the shareware's pak0 (every install)", "pak1": "only in the full game's pak1",
                                   "nowhere": "NOT in id's maps"}.get(where, "only in " + where), len(names),
                                  "" if where == "pak0" else ": " + " ".join(names)))
    for b in bad:
        print("  " + b)
    if not args.dry and stripped:
        open(args.bsp, "wb").write(bsp)
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
