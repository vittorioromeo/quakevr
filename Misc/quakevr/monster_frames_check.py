"""monster_frames_check.py -- id's monsters show the model frames they name: each row of Quake/game/orig_mon_*.cpp's frame
tables ({fnum::knight_walk1, 53, ...}, // $walk1) against two sources in an owned id1, read as it runs (nothing of id's
is kept here):

- the model: frame 53 of progs/knight.mdl is called "walk1";
- id's progs.dat: its function knight_walk1 shows frame 53 (its OP_STATE).

Then the code that follows the knight's numbers, against his table: the armed knights' feet (vr_agfeet.hpp knightGait),
AD's two armed knights' models, laid out in his order (vr_monstermods.cpp armedAdModels), their ragdolls' deaths
(vr_ad_rigs.inc) and their stoop to a weapon (vr_armedmon.cpp).

  python Misc/quakevr/monster_frames_check.py [--id1 <folder with pak0.pak>] [--list]

id1: --id1, else QUAKE_DIR's, else the kit's C:/OHWorkspace/qvr-kit/qbase/id1. --list prints each row that differs (else
the first few a table). Ends on "monsterframes: N passed, M failed" (a table a check); exit 1 with a failure, 2 with no
id1. A row whose name its model has not (id named some otherwise) goes by the progs alone.
"""
import argparse
import glob
import os
import re
import struct
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
GAME = os.path.join(ROOT, "Quake", "game")
ROW = re.compile(r"^\s*\{fnum::(\w+), (\d+), .*// \$(\w+)\s*$")
OP_STATE = 60


def paks(folder):
    """{name: bytes} of the files that matter in id1's paks."""
    out = {}
    for path in sorted(glob.glob(os.path.join(folder, "pak[01].pak"))):
        with open(path, "rb") as f:
            magic, at, size = struct.unpack("<4sii", f.read(12))
            if magic != b"PACK":
                continue
            f.seek(at)
            entries = [struct.unpack("<56sii", f.read(64)) for _ in range(size // 64)]
            for raw, pos, length in entries:
                name = raw.split(b"\0")[0].decode("latin-1").lower()
                if name == "progs.dat" or (name.startswith("progs/") and name.endswith(".mdl")):
                    f.seek(pos)
                    out[name] = f.read(length)
    return out


def model_frames(d):
    """A model's frames' names, in their order (a group: its first's)."""
    skins, width, height, verts, tris, frames = struct.unpack_from("<6i", d, 48)
    at = 84
    for _ in range(skins):
        group, = struct.unpack_from("<i", d, at)
        n = struct.unpack_from("<i", d, at + 4)[0] if group else 1
        at += (8 + 4 * n if group else 4) + n * width * height
    at += verts * 12 + tris * 16
    names = []
    for _ in range(frames):
        group, = struct.unpack_from("<i", d, at)
        at += 4
        n = 1
        if group:
            n, = struct.unpack_from("<i", d, at)
            at += 12 + 4 * n
        names.append(d[at + 8:at + 24].split(b"\0")[0].decode("latin-1").lower())
        at += n * (24 + verts * 4)
    return names


def progs_frames(d):
    """{function: the frame its OP_STATE shows}."""
    h = struct.unpack_from("<15i", d, 0)
    statements, functions, strings, globals_ = h[2], (h[8], h[9]), h[10], h[12]
    out = {}
    for i in range(functions[1]):
        first, _, _, _, s_name = struct.unpack_from("<5i", d, functions[0] + i * 36)
        if first <= 0:
            continue
        op, a = struct.unpack_from("<HH", d, statements + first * 8)
        if op == OP_STATE:
            name = d[strings + s_name:d.index(b"\0", strings + s_name)].decode("latin-1")
            out[name] = int(struct.unpack_from("<f", d, globals_ + a * 4)[0])
    return out


def knight_followers(rows):
    """[(what, what it says, what the knight's table says)] of the code that follows his numbers."""
    def read(name):
        with open(os.path.join(ROOT, "Quake", name), encoding="utf-8") as f:
            return f.read()

    def span(prefix):
        shown = [frame for function, frame, _ in rows if re.fullmatch(prefix + r"\d+", function)]
        return min(shown), max(shown)

    def ints(text):
        return [int(n) for n in re.findall(r"\d+", text)]

    walk, die, dieb = span("knight_walk"), span("knight_die"), span("knight_dieb")
    kneel = min(frame for _, frame, name in rows if name == "kneel1")
    out = []
    gait = ints(re.search(r"knightGait\{(.*)\};", read("vr/vr_agfeet.hpp")).group(1))
    out.append(("vr_agfeet.hpp knightGait's walk", tuple(gait[2:4]), walk))
    out.append(("vr_agfeet.hpp knightGait's kneel", gait[6], kneel))
    layouts = read("vr/vr_monstermods.cpp")
    for model in ("VrDguard", "VrDcrossbow"):
        table = layouts[layouts.index("Id::" + model + ",\n"):]
        table = table[:table.index("}}},")]
        segs = {seg[0]: seg[1] for seg in map(ints, re.findall(r"\{(\d+, \d+), \d+, \d+, (?:true|false)", table))}
        for what, (first, last) in (("walk", walk), ("death", die), ("deathb", dieb)):
            at = (first, first + segs[first] - 1) if first in segs else None
            out.append(("vr_monstermods.cpp %s's %s" % (model, what), at, (first, last)))
        rig = re.search(r"QVR_AD_RIG\(%s, \d+, \w+, 2, (\d+), (\d+), (\d+), (\d+)," % model, read("vr/vr_ad_rigs.inc"))
        a, b, c, d = map(int, rig.groups())
        out.append(("vr_ad_rigs.inc %s's deaths" % model, (a, c, b, d), die + dieb))
    takes = re.findall(r"// kneel1\.\.5.*\n\s*G->vr_am_f_take = (\d+)\.0f;", read("game/vr_armedmon.cpp"))
    for i, take in enumerate(takes):
        out.append(("vr_armedmon.cpp's kneel1..5 (%d of %d)" % (i + 1, len(takes)), int(take), kneel))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    quake = os.environ.get("QUAKE_DIR")
    ap.add_argument("--id1", default=os.path.join(quake, "id1") if quake else "C:/OHWorkspace/qvr-kit/qbase/id1")
    ap.add_argument("--list", action="store_true")
    args = ap.parse_args()
    files = paks(args.id1)
    if "progs.dat" not in files:
        print("monsterframes: no pak0.pak with a progs.dat in %s (--id1)" % args.id1)
        return 2
    progs = progs_frames(files["progs.dat"])
    passed = failed = 0
    for path in sorted(glob.glob(os.path.join(GAME, "orig_mon_*.cpp"))):
        with open(path, encoding="utf-8") as f:
            text = f.read()
        rows = [(m.group(1), int(m.group(2)), m.group(3).lower()) for m in map(ROW.match, text.splitlines()) if m]
        model = re.search(r'setmodel \([^"]*QS \("(progs/(?!lavaball|laser|k_spike|grenade|mervup|gib)\w+\.mdl)"\)\);', text)
        # (the one that the spawn function sets, where the file sets more: the model that has the first row's name)
        found = re.findall(r'"(progs/\w+\.mdl)"', text)
        named = [m for m in dict.fromkeys(([model.group(1)] if model else []) + found)
                 if m in files and rows and rows[0][2] in model_frames(files[m])]
        names = model_frames(files[named[0]]) if named else []
        wrong, by_model, by_progs = [], 0, 0
        for function, frame, name in rows:
            says = []
            if name in names:
                by_model += 1
                if not (frame < len(names) and names[frame] == name):
                    says.append("%s's is %s" % (named[0], "/".join(str(i) for i, n in enumerate(names) if n == name)))
            if function in progs:
                by_progs += 1
                if progs[function] != frame:
                    says.append("id's progs show %d" % progs[function])
            if says:
                wrong.append("%s ($%s) shows %d: %s" % (function, name, frame, ", ".join(says)))
        if not rows:
            continue
        ok = not wrong
        passed, failed = passed + ok, failed + (not ok)
        print("monsterframes: %s %s: %d rows, %d by %s, %d by id's progs, %d differ"
              % ("PASS" if ok else "FAIL", os.path.basename(path), len(rows), by_model, named[0] if named else "no model",
                 by_progs, len(wrong)))
        for w in wrong if args.list else wrong[:3]:
            print("  " + w)
        if os.path.basename(path) == "orig_mon_knight.cpp":
            for what, says, want in knight_followers(rows):
                passed, failed = passed + (says == want), failed + (says != want)
                print("monsterframes: %s %s: %s, the knight's table %s" % ("PASS" if says == want else "FAIL", what, says, want))
    print("monsterframes: %d passed, %d failed" % (passed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
