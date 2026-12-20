"""sound_list.py [--base <game folder>] [--out <file>] [--counts]: every sound the game can play, one a line
(`<path under sound/> <where from>`), for the sound categories' test (vr_soundmix_check <file>: each classified by
quakevr/data/sound_categories.txt, the game's own rules; docs/vr-port/SOUND_MIX.md).

Read from:
  - the .pak files of id1, hipnotic, rogue, quoth and ad (the games and mods Quake VR plays natively) and their loose
    sound/ folders, under --base (default: the kit's qbase);
  - quakevr/sound (ours, docs/vr-port/SOUNDS_OURS.md);
  - the sounds the code names: QC precache_sound/sound("...") and the C/C++ sources' "....wav" literals (Quake/, QC/);
  - the names the engine makes up (Doom on the wrist's doom/<n>/<lump>.wav, voice chat's qvr_voicechat/<slot>):
    one example each (their patterns cover the rest).
--counts: the number from each source, to stderr."""

import argparse
import os
import re
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
GAMES = ["id1", "hipnotic", "rogue", "quoth", "ad"]
SOUND_EXT = (".wav", ".ogg", ".mp3", ".flac", ".opus")
MADE_UP = ["doom/0/dspistol.wav", "qvr_voicechat/0"]


def pak_names(path):
    with open(path, "rb") as f:
        head = f.read(12)
        if len(head) < 12 or head[:4] != b"PACK":
            return []
        offset, length = struct.unpack("<ii", head[4:12])
        f.seek(offset)
        table = f.read(length)
    names = []
    for i in range(0, len(table) - 63, 64):
        names.append(table[i:i + 56].split(b"\0", 1)[0].decode("latin-1"))
    return names


def under_sound(name):
    name = name.replace("\\", "/").lower()
    if not name.startswith("sound/") or not name.endswith(SOUND_EXT):
        return None
    return name[len("sound/"):]


def walk(folder):
    for top, _dirs, files in os.walk(folder):
        for f in files:
            yield os.path.relpath(os.path.join(top, f), folder).replace("\\", "/")


def code_names():
    found = set()
    quoted = re.compile(r'"([A-Za-z0-9_/\-\.]+\.wav)"')
    for sub in ("Quake", "QC"):
        for top, _dirs, files in os.walk(os.path.join(ROOT, sub)):
            if "external" in top.replace("\\", "/").split("/"):
                continue
            for f in files:
                if not f.endswith((".c", ".cpp", ".h", ".hpp", ".inc", ".qc")):
                    continue
                with open(os.path.join(top, f), encoding="latin-1") as src:
                    for m in quoted.finditer(src.read()):
                        n = m.group(1).lower()
                        n = n[len("sound/"):] if n.startswith("sound/") else n
                        if "%" not in n and "/" in n:
                            found.add(n)
    return found


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", default=os.path.join(ROOT, "..", "..", "qvr-kit", "qbase"))
    ap.add_argument("--out")
    ap.add_argument("--counts", action="store_true")
    a = ap.parse_args()
    sounds = {}
    counts = {}

    def add(n, src):
        if n and n not in sounds:
            sounds[n] = src
            counts[src] = counts.get(src, 0) + 1

    for g in GAMES:
        folder = os.path.join(a.base, g)
        if not os.path.isdir(folder):
            continue
        for f in sorted(os.listdir(folder)):
            if f.lower().endswith(".pak"):
                for n in pak_names(os.path.join(folder, f)):
                    add(under_sound(n), g + "/" + f)
        if os.path.isdir(os.path.join(folder, "sound")):
            for n in walk(folder):
                add(under_sound(n), g)
    for n in walk(os.path.join(ROOT, "quakevr", "sound")):
        add(under_sound("sound/" + n), "quakevr")
    for n in sorted(code_names()):
        add(n, "code")
    for n in MADE_UP:
        add(n, "made")
    lines = ["%s %s" % (n, sounds[n]) for n in sorted(sounds)]
    if a.out:
        with open(a.out, "w", newline="\n") as f:
            f.write("\n".join(lines) + "\n")
    else:
        print("\n".join(lines))
    if a.counts:
        for k in sorted(counts):
            print("%s: %d" % (k, counts[k]), file=sys.stderr)
        print("total: %d" % len(sounds), file=sys.stderr)


if __name__ == "__main__":
    main()
