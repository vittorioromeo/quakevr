#!/usr/bin/env python3
"""h2_mapkeys.py -- the map keys of Hexen II's retail maps, from the entity lumps of their BSPs, for h2_keys.txt.

    python3 -I h2_mapkeys.py --campaign h2 <data1>/pak0.pak <data1>/pak1.pak --campaign h2p <portals>/pak3.pak \\
        > h2_keys.txt

Each --campaign names the campaign of the paks after it. The output is one line a key: the campaign, the key and the
number of entities in that campaign's maps that set it, sorted by campaign and key. Only the key names and their
counts are written: never anything of the paks themselves (retail data, not in the tree).

A PACK file's directory is 64-byte entries (a 56-byte name, offset, length); a BSP (Hexen II's: version 29) starts
with its version and its lumps' (offset, length), lump 0 the entities: { "key" "value" ... } blocks. A key that
starts with "_" is a compiler's or a light tool's: the engine discards it (ED_ParseEdict), so it is not listed.
"""
import collections
import os
import re
import struct
import sys

HEADER = """\
# h2_keys.txt -- the map keys of Hexen II's retail maps: for each campaign, every key its maps' entities set, with the
# number of entities that set it. Generated, do not edit:
#   python3 -I Tools/hexen2/h2_mapkeys.py --campaign h2 <data1>/pak0.pak <data1>/pak1.pak \\
#       --campaign h2p <portals>/pak3.pak > Tools/hexen2/h2_keys.txt
# (the retail paks: h2 is Hexen II's maps, h2p the Portals of Praevus'). Keys starting with "_" are left out: the
# engine discards them. h2_merge.py --keys reads the rows of its campaign: a field of Hexen II's that is one of these
# keys keeps its own name when Quake VR has a field of that name and type and no other field shares its slot, so the
# map's key fills the one field. Its report lists the keys that stay apart, and why.
# campaign key entities"""

PAIR = re.compile(r'"([^"]*)"\s+"([^"]*)"')


def pak_files(path):
    """[(name, bytes)] of a PACK file."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] != b"PACK":
        sys.exit("h2_mapkeys: %s: not a PACK file" % path)
    ofs, length = struct.unpack_from("<ii", data, 4)
    if length % 64 or ofs + length > len(data):
        sys.exit("h2_mapkeys: %s: a broken directory" % path)
    out = []
    for i in range(length // 64):
        name, fo, fl = struct.unpack_from("<56sii", data, ofs + i * 64)
        name = name.split(b"\0")[0].decode("latin-1")
        if fo < 0 or fl < 0 or fo + fl > len(data):
            sys.exit("h2_mapkeys: %s: %s past the file's end" % (path, name))
        out.append((name, data[fo:fo + fl]))
    return out


def bsp_keys(data, where):
    """The keys of a BSP's entity lump, one a time an entity sets it."""
    if len(data) < 12:
        sys.exit("h2_mapkeys: %s: too short for a BSP" % where)
    version, ofs, length = struct.unpack_from("<iii", data, 0)
    if version != 29:
        sys.exit("h2_mapkeys: %s: BSP version %d, not 29" % (where, version))
    if ofs < 0 or length < 0 or ofs + length > len(data):
        sys.exit("h2_mapkeys: %s: the entity lump past the file's end" % where)
    text = data[ofs:ofs + length].split(b"\0")[0].decode("latin-1")
    for block in re.findall(r"\{([^{}]*)\}", text):
        for key in {k.rstrip(" ") for k, _v in PAIR.findall(block)}:  # (trailing spaces cut, as the engine does;
            # an entity setting a key twice counts once)
            if not key.startswith("_"):
                yield key


def main(argv):
    camps = collections.OrderedDict()
    camp = None
    i = 0
    while i < len(argv):
        if argv[i] == "--campaign":
            if i + 1 >= len(argv):
                sys.exit("h2_mapkeys: --campaign without its name")
            camp = argv[i + 1]
            camps.setdefault(camp, collections.Counter())
            i += 2
            continue
        if camp is None:
            sys.exit(__doc__.split("\n\n")[1])
        nbsp = 0
        for name, data in pak_files(argv[i]):
            if name.endswith(".bsp"):
                camps[camp].update(bsp_keys(data, "%s:%s" % (os.path.basename(argv[i]), name)))
                nbsp += 1
        if not nbsp:
            sys.exit("h2_mapkeys: %s: no maps" % argv[i])
        i += 1
    if not camps or not all(camps.values()):
        sys.exit(__doc__.split("\n\n")[1])
    print(HEADER)
    for c in sorted(camps):
        for k in sorted(camps[c]):
            print("%s %s %d" % (c, k, camps[c][k]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
