# apply_lamp_verdicts.py -- the lamp review pages' verdicts (make_lamp_review.py and the shorter pages of what was left,
# make_lamp_left.py; Export: lamp_verdicts.txt, lamp_verdicts_rest.txt, lamp_verdicts_left2.txt; every format) as
# shootlights' per-texture marks in quakevr/data/geomod_textures.txt (Quake/vr/vr_geomodtex.hpp):
#   correct -> lightshoot 1   (a light, its lamps as the page showed them)
#   wrong   -> lightshoot 0   (not a light: never shot out)
#   repaint -> lightshoot 1   (a light, its lamps shown wrongly: listed, to be painted in Texture Tweaks > Destruction >
#                              Paint Lamps)
#   missed  -> lightshoot 1   (the first page's third button, 2026-12-18: a light the game did not shoot out)
#   note    -> nothing decided (a note alone): listed, its mark left as it is, unless --take says which
#   screen  -> (`<texture> screen <w>x<h>`) no mark: a computer screen, added to quakevr/data/screens.txt as a first guess
#              (apply_screen_verdicts.py), to be looked at in vr_texstudio
# One mark covers a whole animation (the game strips +0, +a...), and a texture of the same name without the prefix. Rows
# of one mark that disagree are refused, nothing written, until --take says which. A mark in the file that says the
# opposite (an earlier review's) is changed, and listed. A liquid (*) is never a lamp: no mark.
#   python Misc/quakevr/apply_lamp_verdicts.py lamp_verdicts.txt [geomod_textures.txt] [--screens <screens.txt>]
#       [--take <texture>=<light|wrong>]... [--dry]
# Other marks of a texture's line are kept; the lines go in sorted, as the game writes them.
import os, re, sys

import apply_screen_verdicts as screens

HERE = os.path.dirname(os.path.abspath(__file__))
MARKS = os.path.join(HERE, "..", "..", "quakevr", "data", "geomod_textures.txt")
LIGHT = ("correct", "missed", "repaint")
WORDS = LIGHT + ("wrong", "note")


def base(name):
    """The name a mark is kept under (vr_geomodtex.cpp baseName)."""
    return name[2:] if name[:1] in ("+", "-") and len(name) > 2 else name


def read_rows(path, screen_rows=None):
    """[(texture, verdict, note)] of an export, any page's; the computer screens go to `screen_rows`: [(texture, "64x64", note)]"""
    rows = []
    for k, line in enumerate(open(path, encoding="utf-8-sig"), 1):
        if not line.strip() or line.startswith("# "):
            continue
        body, _, note = line.strip().partition(" # ")
        w = body.split()
        if len(w) == 3 and w[1] == "screen" and re.fullmatch(r"\d+x\d+", w[2]):
            if screen_rows is not None:
                screen_rows.append((w[0], w[2], note))
            continue
        if len(w) != 2 or w[1] not in WORDS:
            sys.exit("%s:%d: not a verdict: %s" % (path, k, line.strip()))
        rows.append((w[0], w[1], note))
    return rows


def decide(rows, take):
    """({mark's name, lower: (name, "1" or "0")}, the liquids' rows, [the lone notes], [what is refused])."""
    chains = {}
    for name, verdict, note in rows:
        chains.setdefault(base(name).lower(), []).append((name, verdict, note))
    left = {base(k).lower(): v for k, v in take.items()}
    marks, liquids, noted, refused = {}, [], [], []
    for low, rs in chains.items():
        says = {"0" if v == "wrong" else "1" for _, v, _ in rs if v != "note"}
        chosen = left.pop(low, None)
        if rs[0][0][0] == "*":
            liquids += [n for n, _, _ in rs]
            if "1" in says or chosen == "light":
                refused.append("%s: a liquid is never a lamp" % rs[0][0])
        elif chosen:
            marks[low] = (base(rs[0][0]), "1" if chosen == "light" else "0")
        elif len(says) == 1:
            marks[low] = (base(rs[0][0]), says.pop())
        else:
            said = "; ".join("%s %s%s" % (n, v, " (%s)" % t if t else "") for n, v, t in rs)
            if says:
                refused.append("the rows disagree: %s -- say --take %s=light or =wrong" % (said, base(rs[0][0])))
            else:
                noted.append(said)
    refused += ["--take %s: no such row" % k for k in left]
    return marks, liquids, noted, refused


def add_screens(rows, path, dry):
    """The computer screens' answers into screens.txt, each a first guess; a texture there already keeps its line."""
    head, listed = screens.read_screens(path)
    verdicts = {(screens.base(n), *(int(x) for x in size.split("x")), "*"): ("screen", note) for n, size, note in rows}
    new, _ = screens.merge(listed, {}, verdicts)
    if new and not dry:
        screens.write_screens(path, head, listed)
    print("%d computer screens: %d lines %s in %s" % (len(verdicts), len(new), "would be added" if dry else "added", path))
    if new:
        print("a first guess each, to be looked at in the game (on a map that has it):\n  %s" % (
            "\n  ".join("vr_texstudio screens " + n for n in sorted({k[0] for k in new}))))


def main(args):
    dry, take, files, screens_path = False, {}, [], screens.SCREENS
    while args:
        a = args.pop(0)
        if a == "--dry":
            dry = True
        elif a == "--screens" and args:
            screens_path = args.pop(0)
        elif a == "--take":
            name, _, v = args.pop(0).rpartition("=") if args else ("", "", "")
            if not name or v not in ("light", "wrong"):
                sys.exit("--take <texture>=<light|wrong>")
            take[name] = v
        else:
            files.append(a)
    if not files:
        sys.exit("apply_lamp_verdicts.py lamp_verdicts.txt [geomod_textures.txt] [--screens <screens.txt>] "
                 "[--take <texture>=<light|wrong>]... [--dry]")
    path = files[1] if len(files) > 1 else MARKS
    screen_rows = []
    rows = read_rows(files[0], screen_rows)
    marks, liquids, noted, refused = decide(rows, take)
    if refused:
        sys.exit("nothing written:\n  " + "\n  ".join(refused))
    head, lines = [], {}
    for line in open(path, encoding="utf-8").read().splitlines():
        if line.startswith("//") or not line.strip():
            head.append(line)
        else:
            w = line.split()
            lines[w[0].lower()] = w
    changed = 0
    for low, (name, v) in marks.items():
        w = lines.get(low, [name])
        keys = dict(zip(w[1::2], w[2::2]))
        if keys.get("lightshoot") == v:
            continue
        if "lightshoot" in keys:
            print("changed from an earlier verdict: %s, now %s" % (w[0], "a light" if v == "1" else "not a light"))
        # (its place in the line as the game writes it: after the destruction's marks, before the lamps' others)
        before = {k: x for k, x in keys.items() if k in ("material", "size", "resist", "debris", "weight")}
        after = {k: x for k, x in keys.items() if k not in before and k != "lightshoot"}
        lines[low] = [w[0]] + [x for kv in {**before, "lightshoot": v, **after}.items() for x in kv]
        changed += 1
    print("%d rows: %d marks (%d lights, %d not), %d liquids left out; %d lines %s in %s" % (
        len(rows), len(marks), sum(v == "1" for _, v in marks.values()), sum(v == "0" for _, v in marks.values()),
        len(liquids), changed, "would change" if dry else "changed", path))
    if not dry and changed:
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(head + [" ".join(lines[k]) for k in sorted(lines)]) + "\n")
    if screen_rows:
        add_screens(screen_rows, screens_path, dry)
    for n in noted:
        print("only a note, left as it was (--take decides it): " + n)
    paint = sorted({n for n, v, _ in rows if v == "repaint"}, key=str.lower)
    if paint:
        print("%d lights to be painted (Texture Tweaks > Destruction > Paint Lamps):\n  %s" % (len(paint), "\n  ".join(paint)))


if __name__ == "__main__":
    main(sys.argv[1:])
