"""game_unity.py -- the game code's unity files (Windows/VisualStudio/quakevr.props, /p:QvrGameUnity=N; docs/vr-port/
BUILD_SPEED.md, "Unity groups for the game code").

    python game_unity.py N <items.txt> <outdir> <reps.txt> <solo.txt>

<items.txt>: the Quake/game .cpp items as the project names them (relative to Windows/VisualStudio), one a line.
Joins them in path order into ceil(files/N) groups of consecutive files (a folder's files together), balanced by their
compile weight (functions and statements; at most 2N files a group: balanced_groups), and writes
<outdir>/gu_<name>.cpp for each group, named after one member (<reps.txt> gets that member's item, so the project can
give the unity item its metadata), and <solo.txt> the files left out (compiled on their own as before).

Each game file defines file-local constants in `namespace { namespace g / fld / qb / fnum { ... } }` (the same names
in every file, the values its own; fnum: a file rewritten on game_ent.h, its functions' numbers; its other file-local
names are its own): in a group they would collide, so each member is included with g, fld, qb and fnum
#defined to names of its own (they appear nowhere else in the game code, not even in the game headers, which
the unity file includes first so they're parsed without the macros: game_rt.h, the decls/*.h its members include,
game_globals.h, game_fields.h). A file that #defines or #undefs anything, says `using namespace`, or includes anything
but the game headers (decls/*.h among them) and <stdio.h> stays on its own (game_table.cpp).
Files are rewritten only when their text changes (MSBuild compiles only the groups that did)."""
import os
import re
import sys

HEADERS = ("game_rt.h", "game_funcs.h", "game_globals.h", "game_fields.h", "game_ent.h")
ALLOWED = set(HEADERS) | {"stdio.h"}
INC = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
BAD = re.compile(r"^\s*#\s*(define|undef)\b|^\s*using\s+namespace\b", re.M)
DECLS = re.compile(r"^decls/[A-Za-z0-9_]+\.h$")  # the game functions' declarations by group (includes-4)
# a member's view of the globals (game_gview.py: G's type, the globals it names): included in place, where the
# member includes it (each re-points QG_VIEW), never first
GVIEW = re.compile(r"^gview/[A-Za-z0-9_/]+\.h$")


def includes(path):
    return INC.findall(open(path, encoding="utf-8", errors="replace").read())


def unity_ok(path):
    txt = open(path, encoding="utf-8", errors="replace").read()
    if BAD.search(txt):
        return False
    return all(os.path.basename(i) in ALLOWED or DECLS.match(i) or GVIEW.match(i) for i in INC.findall(txt))


def group_headers(paths):
    """The game headers a group's unity file includes first: game_rt.h, the decls headers its members include (or
    game_funcs.h, all of them, if one includes that), game_globals.h, game_fields.h."""
    incs = set()
    for p in paths:
        incs.update(includes(p))
    decls = sorted(i for i in incs if DECLS.match(i))
    if "game_funcs.h" in incs:
        decls = ["game_funcs.h"]
    # game_ent.h: the idiomatic layer (GAME_CPP_IDIOMS.md), when a member is written on it
    full = ["game_globals.h"] if "game_globals.h" in incs else []  # (the members have their views: game_gview.py)
    return ["game_rt.h"] + decls + full + ["game_fields.h"] + (["game_ent.h"] if "game_ent.h" in incs else [])


FUNC = re.compile(r"\)[ \t]*(?:const[ \t]*)?\n\{", re.M)  # a function body: `{` alone after its signature's `)`


def weight(path):
    """A file's compile weight: 9 a function definition + 2 a statement (`;` outside comments). Fitted on two
    -ftime-trace runs' groups (buildtu2, 177 groups): a group's backend ~1.4 ms a function + 0.3 ms a statement
    (correlation 0.94; functions alone 0.71, bytes 0.77): a monster file is hundreds of small frame functions, a test
    file a few long ones."""
    txt = open(path, encoding="utf-8", errors="replace").read()
    statements = sum(line.split("//")[0].count(";") for line in txt.split("\n"))
    return 9 * (len(FUNC.findall(txt)) + 1) + 2 * statements


def pack(weights, limit, cap):
    """Consecutive groups of at most `cap` files, each `limit` weight at most (a file heavier than that alone)."""
    groups, cur, w = [], [], 0
    for i, x in enumerate(weights):
        if cur and (w + x > limit or len(cur) >= cap):
            groups.append(cur)
            cur, w = [], 0
        cur.append(i)
        w += x
    if cur:
        groups.append(cur)
    return groups


def balanced_groups(members, weights, n):
    """The files in path order (a folder's files together) in ceil(files/n) groups, as many as n files a group would
    give, balanced by weight: the smallest per-group limit that needs no more groups (a file heavier than it alone),
    with at most 2n files a group (an edit's rebuild stays small). So the longest group compiles in ~2-3 s instead of
    ~9 s (BUILD_SPEED.md, "The heaviest TUs' backend")."""
    if not members:
        return []
    n = max(n, 1)
    count, cap = -(-len(members) // n), 2 * n
    lo, hi = 1, sum(weights)
    while lo < hi:
        mid = (lo + hi) // 2
        if len(pack(weights, mid, cap)) <= count:
            hi = mid
        else:
            lo = mid + 1
    return [[members[i] for i in grp] for grp in pack(weights, lo, cap)]


def write_if_changed(path, text):
    try:
        if open(path, encoding="utf-8").read() == text:
            return False
    except OSError:
        pass
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    return True


def main():
    n, items_txt, outdir, reps_txt, solo_txt = int(sys.argv[1]), sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5]
    projdir = os.getcwd()  # the project's folder (MSBuild's Exec runs there): the items are relative to it
    items = [l.strip() for l in open(items_txt, encoding="utf-8") if l.strip()]
    items.sort(key=lambda s: s.replace("\\", "/").lower())
    os.makedirs(outdir, exist_ok=True)
    members, solo = [], []
    for it in items:
        (members if unity_ok(os.path.join(projdir, it)) else solo).append(it)
    wt = {m: weight(os.path.join(projdir, m)) for m in members}
    groups = balanced_groups(members, [wt[m] for m in members], n)
    reps, names, wanted = [], set(), set()
    gamedir = None
    for grp in groups:
        rep = next((m for m in grp if os.path.splitext(os.path.basename(m))[0].lower() not in names), None)
        if rep is None:
            sys.exit("game_unity.py: no member of a group has a name of its own: " + grp[0])
        name = os.path.splitext(os.path.basename(rep))[0]
        names.add(name.lower())
        reps.append(rep)
        rel = lambda it: os.path.relpath(os.path.join(projdir, it), outdir).replace("\\", "/")
        if gamedir is None:
            gamedir = os.path.relpath(os.path.join(projdir, "..", "..", "Quake", "game"), outdir).replace("\\", "/")
        out = ["// Generated by Misc/quakevr/game_unity.py (QvrGameUnity=%d): %d game files in one compile." % (n, len(grp))]
        out += ['#include "%s/%s"' % (gamedir, h) for h in group_headers([os.path.join(projdir, m) for m in grp])]
        out.append("#include <stdio.h>")
        for k, m in enumerate(grp):
            out += ["#define g qvr_gu%d_g" % k, "#define fld qvr_gu%d_fld" % k, "#define qb qvr_gu%d_qb" % k,
                    "#define fnum qvr_gu%d_fnum" % k, '#include "%s"' % rel(m), "#undef g", "#undef fld", "#undef qb",
                    "#undef fnum"]
        fname = "gu_%s.cpp" % name
        wanted.add(fname.lower())
        write_if_changed(os.path.join(outdir, fname), "\n".join(out) + "\n")
    # a group file no longer wanted (fewer groups, another name) is emptied, not deleted: nothing compiles it any more
    for f in os.listdir(outdir):
        if f.lower().startswith("gu_") and f.lower().endswith(".cpp") and f.lower() not in wanted:
            write_if_changed(os.path.join(outdir, f), "// (no longer a group: game_unity.py)\n")
    write_if_changed(reps_txt, "\n".join(reps) + "\n")
    write_if_changed(solo_txt, "\n".join(solo) + ("\n" if solo else ""))
    print("game_unity: %d files in %d groups (up to %d files, weight %d), %d on their own"
          % (len(members), len(groups), 2 * n, max([sum(wt[m] for m in grp) for grp in groups] or [0]), len(solo)))


if __name__ == "__main__":
    main()
