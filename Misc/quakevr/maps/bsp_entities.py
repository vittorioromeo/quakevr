# bsp_entities.py -- a .bsp's entity lump replaced by another .bsp's, every other byte kept (BSPX lumps included:
# light's LIGHTGRID_OCTREE, which qbsp -onlyents drops). Its lumps after the entities, and the BSPX lumps, move by the
# size's change (kept 4-aligned).
#
#   python Misc/quakevr/maps/bsp_entities.py <target.bsp> <source.bsp>
import struct
import sys

LUMPS = 15


def lumps(data):
    ident = data[:4]
    if ident not in (b"BSP2", b"2PSB", b"\x1d\x00\x00\x00"):
        raise SystemExit("not a BSP29/BSP2 file")
    return [list(struct.unpack_from("<ii", data, 4 + 8 * i)) for i in range(LUMPS)]


def bspx(data, table):
    end = max(o + n for o, n in table)
    at = (end + 3) & ~3
    if data[at:at + 4] != b"BSPX":
        return None, []
    count = struct.unpack_from("<i", data, at + 4)[0]
    return at, [(at + 8 + 32 * i) for i in range(count)]


def main():
    target, source = sys.argv[1], sys.argv[2]
    data = bytearray(open(target, "rb").read())
    src = open(source, "rb").read()
    so, sn = lumps(src)[0]
    ents = src[so:so + sn]
    table = lumps(data)
    eo, en = table[0]
    xat, xentries = bspx(data, table)
    padded = ents + b"\0" * ((-len(ents)) % 4)
    oldspan = en + ((-en) % 4)
    delta = len(padded) - oldspan
    out = data[:eo] + padded + data[eo + oldspan:]
    for i in range(LUMPS):
        o, n = table[i]
        if i == 0:
            struct.pack_into("<ii", out, 4, eo, len(ents))
        elif o > eo:
            struct.pack_into("<ii", out, 4 + 8 * i, o + delta, n)
    for e in xentries:
        o, n = struct.unpack_from("<ii", data, e + 24)
        struct.pack_into("<ii", out, e + delta + 24, o + delta if o > eo else o, n)
    open(target, "wb").write(out)
    print("bsp_entities: %s: entities %d -> %d bytes, %d BSPX lumps moved" % (target, en, len(ents), len(xentries)))


if __name__ == "__main__":
    main()
