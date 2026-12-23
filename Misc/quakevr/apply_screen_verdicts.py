# apply_screen_verdicts.py -- a review page's answers about computer screens added to the game's list of breakable
# screens, quakevr/data/screens.txt (Quake/vr/vr_geomodtex.hpp screensOf). That list is the one source: the Texture
# Tweaks window (vr_texstudio: Destruction > Paint Lamps and Screens) writes it too, so this only adds to it. A line
# already there stays as it is, whatever the answers say (--over: the answers win). Give it a page's answers once, when
# they arrive: given again later, a screen removed in the window since would come back.
#   yes    -> its line, with the areas the page showed (screen_areas_<date>.txt)
#   screen -> its line as `guess` (the lamp page's fourth answer: no areas shown): the game finds the glass, until
#             somebody has looked at it in vr_texstudio
#   no     -> no line added (with --over: its line taken out)
#   area, note, or no answer -> none, and listed
#   python Misc/quakevr/apply_screen_verdicts.py <screen_verdicts.txt> [--areas <screen_areas.txt>] [--to <screens.txt>]
#       [--over] [--dry]
# screen_verdicts_1220.txt and screen_areas_1220.txt are the first review's record (applied 2026-12-20).
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
VERDICTS = os.path.join(HERE, "screen_verdicts_1220.txt")
AREAS = os.path.join(HERE, "screen_areas_1220.txt")
SCREENS = os.path.join(HERE, "..", "..", "quakevr", "data", "screens.txt")
WORDS = ("yes", "area", "no", "note", "screen")


def base(name):
    """The name a line is kept under (vr_geomodtex.cpp baseName)."""
    return (name[2:] if name[:1] in ("+", "-") and len(name) > 2 else name).lower()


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
        key = (base(w[0]), *(int(x) for x in w[1].split("x")), w[2])
        if out.setdefault(key, (w[3], note))[0] != w[3]:
            sys.exit("%s:%d: answered twice, differently: %s" % (path, k, line))
    return out


def read_screens(path=SCREENS):
    """(the file's head, {(name, w, h, the engine's picture): its areas, or `none`, or `guess`, as written})"""
    text = open(path, encoding="utf-8").read().splitlines()
    out = {}
    for line in text:
        w = line.split()
        if w and not line.startswith("//"):
            out[(w[0].lower(), int(w[1]), int(w[2]), w[3])] = w[4:]
    return [x for x in text if x.startswith("//")], out


def write_screens(path, head, screens):
    """As the game writes it: by name, size and picture, the * line first."""
    order = sorted(screens, key=lambda k: (k[0], k[1], k[2], 0 if k[3] == "*" else int(k[3], 16)))
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(head + ["%s %d %d %s %s" % (*k, " ".join(screens[k])) for k in order]) + "\n")


def merge(screens, areas, verdicts, over=False):
    """`screens` with the answers added: ([lines added or changed], [lines kept though the answer is another])"""
    unknown = sorted(k for k, v in verdicts.items() if v[0] == "yes" and k not in areas)
    if unknown:
        sys.exit("no areas for: %s" % unknown)
    done, kept = [], []
    for k, (verdict, _) in sorted(verdicts.items()):
        if verdict not in ("yes", "screen", "no"):
            continue
        to = (*k[:3], areas[k][0] if k in areas else k[3])
        want = {"yes": areas.get(k, ("", None))[1], "screen": ["guess"], "no": None}[verdict]
        if screens.get(to) == want or (verdict == "screen" and to in screens):
            continue
        if to in screens and not over:
            kept.append(to)
            continue
        if want is None:
            del screens[to]
        else:
            screens[to] = want
        done.append(to)
    return done, kept


def main(args):
    opts = {"--areas": AREAS, "--to": SCREENS}
    files, flags = [], set()
    while args:
        a = args.pop(0)
        if a in opts and args:
            opts[a] = args.pop(0)
        elif a in ("--over", "--dry"):
            flags.add(a)
        else:
            files.append(a)
    if len(files) != 1 or files[0].startswith("--"):
        sys.exit("apply_screen_verdicts.py <screen_verdicts.txt> [--areas <file>] [--to <screens.txt>] [--over] [--dry]")
    verdicts = read_verdicts(files[0])
    head, screens = read_screens(opts["--to"])
    done, kept = merge(screens, read_areas(opts["--areas"]), verdicts, "--over" in flags)
    if done and "--dry" not in flags:
        write_screens(opts["--to"], head, screens)
    print("%d answers: %d lines %s in %s (%d there %s)" % (
        len(verdicts), len(done), "would change" if "--dry" in flags else "changed", os.path.normpath(opts["--to"]),
        len(screens), "then" if "--dry" in flags else "now"))
    for k in kept:
        print("the list has it otherwise, left so (--over: the answer's): %s %dx%d %s" % k)
    for word, says in (("area", "its area wrong, left out"), ("note", "only a note, left out")):
        for k in sorted(k for k, v in verdicts.items() if v[0] == word):
            print("%s: %s %dx%d %s%s" % (says, *k, " -- " + verdicts[k][1] if verdicts[k][1] else ""))
    guessed = sorted({k[0] for k, v in screens.items() if v == ["guess"]})
    if guessed:
        print("%d guessed, to be looked at:\n  %s" % (len(guessed), "\n  ".join("vr_texstudio screens " + n for n in guessed)))


if __name__ == "__main__":
    main(sys.argv[1:])
