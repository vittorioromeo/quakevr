# apply_screen_verdicts.py -- the computer screens' review page's answers (2026-12-20; its Export: screen_verdicts.txt) as
# the game's list of breakable screens, quakevr/data/screens.txt (Quake/vr/vr_geomodtex.hpp screensOf):
#   yes  -> its line, the areas he was shown (screen_areas_1220.txt)
#   no   -> none
#   area, note, or no answer -> none, and listed
# The list is written anew from the answers: a line changed by hand there is lost (change the areas file instead).
#   python Misc/quakevr/apply_screen_verdicts.py [screen_verdicts.txt] [screens.txt] [--dry]
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
VERDICTS = os.path.join(HERE, "screen_verdicts_1220.txt")
AREAS = os.path.join(HERE, "screen_areas_1220.txt")
SCREENS = os.path.join(HERE, "..", "..", "quakevr", "data", "screens.txt")
WORDS = ("yes", "area", "no", "note")
HEAD = """// quakevr/data/screens.txt -- the computer screens shot out, each whole (Quake/vr/vr_geomodtex.hpp screensOf).
// Written by Misc/quakevr/apply_screen_verdicts.py from his review of every one. A line a picture:
//   <texture, no +0/-0> <width> <height> <picture: its texels' 64-bit FNV-1a, * any> <x0,y0,x1,y1[,corner]>...
// each area one screen from bezel to bezel: x1, y1 not included, its corners cut by that many texels.
"""


def lines_of(path):
    return [(k, x.strip()) for k, x in enumerate(open(path, encoding="utf-8-sig"), 1) if x.strip() and not x.startswith("#")]


def read_areas(path=AREAS):
    """{(name, w, h, the page's picture): (the engine's picture, [areas as written])}"""
    out = {}
    for _, line in lines_of(path):
        w = line.split()
        out[(w[0].lower(), int(w[1]), int(w[2]), w[3])] = (w[4], w[5:])
    return out


def read_verdicts(path=VERDICTS):
    """{(name, w, h, the page's picture): (verdict, note)}"""
    out = {}
    for k, line in lines_of(path):
        body, _, note = line.partition(" # ")
        w = body.split()
        if len(w) != 4 or w[3] not in WORDS or w[1].count("x") != 1:
            sys.exit("%s:%d: not an answer: %s" % (path, k, line))
        key = (w[0].lower(), *(int(x) for x in w[1].split("x")), w[2])
        if out.setdefault(key, (w[3], note))[0] != w[3]:
            sys.exit("%s:%d: answered twice, differently: %s" % (path, k, line))
    return out


def screens(areas, verdicts):
    """The list's lines, sorted."""
    unknown = sorted(set(verdicts) - set(areas))
    if unknown:
        sys.exit("no such screen on the page: %s" % unknown)
    return ["%s %d %d %s %s" % (*k[:3], areas[k][0], " ".join(areas[k][1])) for k in sorted(areas)
            if verdicts.get(k, ("",))[0] == "yes"]


def main(args):
    dry = "--dry" in args
    files = [a for a in args if not a.startswith("--")]
    areas, verdicts = read_areas(), read_verdicts(files[0] if files else VERDICTS)
    out = screens(areas, verdicts)
    path = files[1] if len(files) > 1 else SCREENS
    if not dry:
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(HEAD + "\n".join(out) + "\n")
    print("%d screens %s %s" % (len(out), "would go in" if dry else "in", os.path.normpath(path)))
    for word, says in (("no", "not a screen"), ("area", "its area wrong, left out"), ("note", "only a note, left out")):
        for k in sorted(k for k, v in verdicts.items() if v[0] == word):
            print("%s: %s %dx%d %s%s" % (says, *k, " -- " + verdicts[k][1] if verdicts[k][1] else ""))
    for k in sorted(set(areas) - set(verdicts)):
        print("not answered, left out: %s %dx%d %s" % k)


if __name__ == "__main__":
    main(sys.argv[1:])
