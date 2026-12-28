"""The game functions the engine looks up by name exist: every name in quotes given to a lookup, and every name built at
run time (va("VR_Run_ArmedCheck%d", part)), against the rows of Quake/game/game_table.cpp.

  python Misc/quakevr/game_names.py [--list]      (qvr_checks game_names; --list: the built names and what they match)

A scan for unused functions sees neither, so a function only such a lookup names can be taken out with nothing failing
(qcidiom2 did it to vr_run_armed_check's four). Fails when a name in quotes has no row, when no row matches a built name,
and when a built or quoted name is a row that was blanked (`{"", nullptr}, // (why: name, ...)`). A name with a %s is
some map's classname: one row that matches is enough. OPTIONAL: names only another game's progs may have. The entity
fields the engine binds by name (Quake/vr/vr_fields.inc) each have a row too."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_gview  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
# the lookups, and the functions that hand their first argument to one
LOOKUP = re.compile(r"\b(?:findFunction|(?:VR_)?ED_FindFunction|qcCheck|qcOnEdict|callQc|gameFn|qcSubjectCall|"
                    r"arrangeLineup|fireMissile)\s*\(([^;\n]*)")
OPTIONAL = {"bprint", "sprint", "centerprint"}  # (pr_edict.c PR_PatchRereleaseBuiltins)


def main():
    table = open(os.path.join(ROOT, "Quake", "game", "game_table.cpp"), encoding="utf-8").read()
    live = set(re.findall(r'^\s*(?:QVR_TEST_FN\(|\{)"([^"]+)"', table, re.M))
    blanked = set(re.findall(r'^\s*\{"", nullptr\},\s*//\s*\(\w+:\s*(\w+)', table, re.M)) - live
    if len(live) < 1000:
        print("game_names: FAIL no functions read from game_table.cpp (its rows' form changed?)")
        return 1
    bad, names, built = [], 0, []
    fields = {d[0] for d in game_gview.definitions("game_fields.h")}
    inc = open(os.path.join(ROOT, "Quake", "vr", "vr_fields.inc"), encoding="utf-8").read()
    bound = re.findall(r"^\s*QVR_FIELD\((\w+)\)", inc, re.M)
    bad += ["Quake/vr/vr_fields.inc: no game field %s" % s for s in bound if s not in fields]
    if not bound:
        bad.append("no fields read from vr_fields.inc (its rows' form changed?)")
    for folder, dirs, files in os.walk(os.path.join(ROOT, "Quake")):
        dirs[:] = [d for d in dirs if d not in ("external", "game")]
        for f in files:
            if not f.endswith((".c", ".cpp", ".h", ".hpp", ".inc")):
                continue
            path = os.path.join(folder, f)
            for n, line in enumerate(open(path, encoding="utf-8", errors="replace"), 1):
                if '"' not in line:
                    continue
                code = re.sub(r"(^|\s)//.*", "", line)
                where = "%s:%d" % (os.path.relpath(path, ROOT).replace("\\", "/"), n)
                quoted = set(re.findall(r'"([A-Za-z_]\w*)"', code))
                bad += ["%s: %s was taken out of the game" % (where, s) for s in sorted(quoted & blanked)]
                for m in LOOKUP.finditer(code):
                    for s in re.findall(r'"([^"]*)"', m.group(1)):
                        if re.fullmatch(r"[A-Za-z_]\w*", s):
                            names += 1
                            if s not in live | blanked | OPTIONAL:
                                bad.append("%s: no game function %s" % (where, s))
                        elif re.fullmatch(r"\w*%[\w%]*", s) and re.sub(r"%\d*[a-z]", "", s):
                            rx = re.compile(re.sub(r"%\d*[a-z]", lambda k: r"\d+" if k.group()[-1] in "diu" else r"\w+", s))
                            hits = sorted(x for x in live if rx.fullmatch(x))
                            gone = [] if "%s" in s else sorted(x for x in blanked if rx.fullmatch(x))
                            built.append("%s: %s: %d functions (%s)" % (where, s, len(hits), ", ".join(hits[:4])))
                            if gone or not hits:
                                bad.append("%s: %s: %s" % (where, s, "taken out of the game: " + ", ".join(gone) if gone
                                                           else "no game function matches"))
    if "--list" in sys.argv[1:]:
        print("\n".join(built))
    for b in bad:
        print("game_names: " + b)
    print("game_names: %d names in quotes, %d built, %d fields, %d wrong" % (names, len(built), len(bound), len(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
