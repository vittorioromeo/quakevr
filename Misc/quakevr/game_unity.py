"""game_unity.py -- the game code's unity files (Quake/vr/vr.cmake, QVR_GAME_UNITY=N; docs/vr-port/BUILD_SPEED.md,
"Unity groups for the game code").

    python game_unity.py N <items.txt> <outdir> <reps.txt> <solo.txt> [--tests-o0]      (in the repository's root)

<items.txt>: the Quake/game .cpp files relative to the current folder (vr.cmake: the repository's root), one a line.
Joins them in path order into ceil(files/N) groups of consecutive files (a folder's files together), balanced by their
compile weight (functions and statements; at most 2N files a group: balanced_groups), and writes
<outdir>/gu_<name>.cpp for each group, named after one member (<reps.txt> gets that member's item, so the project can
give the unity item its metadata), and <solo.txt> the files left out (compiled on their own as before).

Each game file defines file-local constants in `namespace { namespace g / fld / qb / fnum / qstr { ... } }` (the same
names in every file, the values its own; fnum: a file rewritten on game_ent.h, its functions' numbers; qstr: its named
string immediates; its other file-local names are its own): in a group they would collide, so each member is included
with g, fld, qb, fnum and qstr
#defined to names of its own (they appear nowhere else in the game code, not even in the game headers, which
the unity file includes first so they're parsed without the macros: game_rt.h, the decls/*.h its members include,
game_globals.h, game_fields.h). A member's other includes are hoisted to the top too (unity_ok); its other file-local
names (local_names) must be its own in its group: a file defining one another member defines starts the next group.
A file that #defines or #undefs anything, says `using namespace`, or includes a header that can't be hoisted stays on
its own (game_table.cpp). The tests (*_test.cpp) are grouped apart; --tests-o0 compiles their groups' own code
unoptimised (bs3game). Files are rewritten only when their text changes (Ninja compiles only the groups that did)."""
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


# A member's other includes (an engine or VR header: console.h, vr/vr_tracy.h, a tunables area...) are hoisted: the
# unity file includes them after the game headers, before any member's renaming macros, so they are parsed once and
# without them; the member's own include is then a no-op (bs3game: since includes-9 split the tunables and qcprofile
# added vr_tracy.h, 20+ files had fallen out of the groups and compiled on their own). Only a header with an include
# guard and no file-scope `static` variable (the members would share it) is hoisted; any other keeps the file alone.
QUAKE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "Quake"))
INC_DIRS = [os.path.join(QUAKE, d) for d in ("game", "vr", "vr/external", "vr/external/zancle/include", "")]
GUARD = re.compile(r"^\s*#\s*pragma\s+once\b|^\s*#\s*ifndef\s+(\w+)\s*\n\s*#\s*define\s+\1\b", re.M)
STATIC_VAR = re.compile(r"^static\s+(?!inline\b|constexpr\b|const\b)[^(;{]*[;=]", re.M)
INC_KIND = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]', re.M)
HEADER_OK = {}


def hoist_path(member, inc, angle):
    """A member's include for the unity file: "<inc>" (a system header), the header's absolute path, or None when
    it can't be hoisted (not found, no include guard, a file-scope static variable)."""
    if angle:
        return "<%s>" % inc
    for d in [os.path.dirname(member)] + INC_DIRS:
        p = os.path.normpath(os.path.join(d, inc))
        if os.path.isfile(p):
            break
    else:
        return None
    if p not in HEADER_OK:
        txt = open(p, encoding="utf-8", errors="replace").read()
        HEADER_OK[p] = bool(GUARD.search(txt)) and not STATIC_VAR.search(txt)
    return p if HEADER_OK[p] else None


def unity_ok(path):
    """None when the file compiles on its own, else the includes to hoist (hoist_path's), in its order."""
    txt = open(path, encoding="utf-8", errors="replace").read()
    if BAD.search(txt):
        return None
    hoist = []
    for kind, i in INC_KIND.findall(txt):
        if os.path.basename(i) in ALLOWED or DECLS.match(i) or GVIEW.match(i):
            continue
        h = hoist_path(path, i, kind == "<")
        if h is None:
            return None
        hoist.append(h)
    return hoist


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


NS_OPEN = re.compile(r"^namespace(?:\s+(\w+(?:::\w+)*))?\s*(\{)?\s*(?://.*)?$")
RENAMED = {"g", "fld", "qb", "fnum", "qstr"}  # renamed per member by the unity file's macros: never a clash
KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "decltype", "static_assert", "alignof", "operator"}
VAR_DEF = re.compile(r"^(?:static\s+|inline\s+|thread_local\s+)*(?:constexpr|const|static)\b")
TYPE_DEF = re.compile(r"^(?:template\s*<[^>]*>\s*)?(?:struct|class|union|enum(?:\s+class|\s+struct)?)\s+(\w+)\s*(?!;)")
ALIAS = re.compile(r"^(?:using|namespace)\s+(\w+)\s*=\s*([^;]*);?")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")


def local_names(path):
    """The names a file defines at namespace scope (column 0, as the game code is formatted), with their namespace
    (`qc::spawnCrucified`), except in the renamed namespaces g / fld / qb / fnum: two members defining one would
    clash (a redefinition, or worse an overload set) in a group, so pack() keeps them apart. A function counts when
    defined (its `{` before any `;`); a prototype or an extern declaration doesn't. An alias (`namespace bi =
    game::bi;`, `using T = U;`) is `name=target`: C++ allows redeclaring one as what it already denotes, so the same
    alias in every member (qcidiom8's `namespace bi = game::bi;`, in all 700 files) is no clash (clashes())."""
    txt = open(path, encoding="utf-8", errors="replace").read()
    txt = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), txt, flags=re.S)  # (QUAKED blocks)
    lines = txt.split("\n")
    names, stack = set(), []
    for k, line in enumerate(lines):
        if not line or line[0] in " \t#/":
            continue
        m = NS_OPEN.match(line)
        if m:
            stack.append(m.group(1) or "")
            continue
        if line.startswith("}"):
            if "// namespace" in line and stack:
                stack.pop()
            continue
        if any(s in RENAMED for s in stack):
            continue
        ns = "::".join(s for s in stack if s) + "::"
        found = []
        t = TYPE_DEF.match(line)
        a = ALIAS.match(line)
        if t and not line.rstrip().endswith(";"):
            found.append(t.group(1))
        elif a:
            found.append(a.group(1) + "=" + re.sub(r"\s+", "", a.group(2).split("//")[0]))
        elif line.startswith(("extern", "using", "template", "typedef", "}")):
            continue
        elif VAR_DEF.match(line) and "(" not in line.split("=")[0]:
            found += re.findall(r"(\w+)\s*(?:\[[^\]]*\])*\s*(?:=(?!=)|\{|;|,)", line.split("//")[0])[:1]
            found += re.findall(r",\s*(\w+)\s*(?:\[[^\]]*\])*\s*=(?!=)", line.split("//")[0])
        else:
            c = next((x for x in CALL.findall(line) if x not in KEYWORDS), None)
            if c:
                rest = "\n".join(lines[k:k + 40])
                semi, brace = rest.find(";"), rest.find("\n{")
                if brace >= 0 and (semi < 0 or brace < semi):
                    found.append(c)
        names.update(ns + n for n in found)
    names.update(client_macro_names(path, open(path, encoding="utf-8", errors="replace").read()))
    return names


CLIENT_INC = re.compile(r'^\s*#\s*include\s*"(?:\.\./)*(?:quakedef|client)\.h"', re.M)
CLIENT_MACROS = {}  # (client.h's path: its lowercase object-like macros, read once)


def client_macro_names(path, txt):
    """client.h's seat macros (`cls`, `cl`, `cl_dlights`...) are hoisted with it to the top of the unity file, so a
    member naming one of them as its own (vr_aihear_test.cpp's member `cls`) breaks in a group where another includes
    quakedef.h or client.h (elitereload, 2026-12-05: a new file moved the groups' bounds). Each macro is a pseudo-alias:
    `macro:<name>=def` for a file including those headers, `=use` for one naming it otherwise (comments stripped); the
    two targets differ, so clashes() keeps such files in different groups; files of one kind still share a group."""
    hdr = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(path))), "client.h")
    if hdr not in CLIENT_MACROS:
        try:
            htxt = open(hdr, encoding="utf-8", errors="replace").read()
        except OSError:
            htxt = ""
        CLIENT_MACROS[hdr] = set(re.findall(r"^#define\s+([a-z_][a-z0-9_]*)\s", htxt, re.M))
    macros = CLIENT_MACROS[hdr]
    if not macros:
        return set()
    if CLIENT_INC.search(txt):
        return {"macro:%s=def" % m for m in macros}
    code = re.sub(r"//[^\n]*", "", re.sub(r"/\*.*?\*/", "", txt, flags=re.S))
    used = set(re.findall(r"\b([a-z_][a-z0-9_]*)\b", code)) & macros
    return {"macro:%s=use" % m for m in used}


def clashes(seen, names):
    """The names (local_names) a member would redefine in a group whose members define `seen` ({name: alias target,
    or None for any other definition}): a name defined twice, unless both are aliases to the same target."""
    out = []
    for n in names:
        base, _, target = n.partition("=")
        if base in seen and (not target or seen[base] != target):
            out.append(base)
    return out


def pack(weights, limit, cap, names=None):
    """Consecutive groups of at most `cap` files, each `limit` weight at most (a file heavier than that alone); a
    file defining a name another file of the group defines (names: local_names, clashes()) starts the next group."""
    groups, cur, w, seen = [], [], 0, {}
    for i, x in enumerate(weights):
        if cur and (w + x > limit or len(cur) >= cap or (names and clashes(seen, names[i]))):
            groups.append(cur)
            cur, w, seen = [], 0, {}
        cur.append(i)
        w += x
        if names:
            for n in names[i]:
                base, _, target = n.partition("=")
                seen[base] = target or None
    if cur:
        groups.append(cur)
    return groups


def is_test(item):
    return os.path.basename(item).lower().endswith("_test.cpp")


def balanced_groups(members, weights, n, names=None):
    """The files in path order (a folder's files together) in ceil(files/n) groups, as many as n files a group would
    give, balanced by weight: the smallest per-group limit that needs no more groups (a file heavier than it alone),
    with at most 2n files a group (an edit's rebuild stays small). So the longest group compiles in ~2-3 s instead of
    ~9 s (BUILD_SPEED.md, "The heaviest TUs' backend"). Files whose names clash (names) split a group: the count is
    then at least what the clashes alone need."""
    if not members:
        return []
    n = max(n, 1)
    lo, hi = 1, sum(weights)
    cap = 2 * n
    count = max(-(-len(members) // n), len(pack(weights, hi, cap, names)))
    while lo < hi:
        mid = (lo + hi) // 2
        if len(pack(weights, mid, cap, names)) <= count:
            hi = mid
        else:
            lo = mid + 1
    return [[members[i] for i in grp] for grp in pack(weights, lo, cap, names)]


def write_if_changed(path, text):
    try:
        if open(path, encoding="utf-8").read() == text:
            return False
    except OSError:
        pass
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    return True


def plan(n, items, projdir):
    """The groups for the items (relative to projdir): (members, solo, hoists, weights, groups)."""
    items = sorted(items, key=lambda s: s.replace("\\", "/").lower())
    members, solo, hoists = [], [], {}
    for it in items:
        h = unity_ok(os.path.join(projdir, it))
        if h is None:
            solo.append(it)
        else:
            members.append(it)
            hoists[it] = h
    wt = {m: weight(os.path.join(projdir, m)) for m in members}
    nm = {m: local_names(os.path.join(projdir, m)) for m in members}
    # the tests (*_test.cpp) in groups of their own (bs3game): a test group's compile is a test's alone
    groups = []
    for part in ([m for m in members if not is_test(m)], [m for m in members if is_test(m)]):
        groups += balanced_groups(part, [wt[m] for m in part], n, [nm[m] for m in part])
    return members, solo, hoists, wt, groups


# --check: the groups at the build's default size must average MIN_AVG files at least (unityfix: qcidiom8's
# `namespace bi = game::bi;` in every file read as a clash and left 701 groups of one file each, silently)
CHECK_N = 8
MIN_AVG = 4


def check():
    root = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
    projdir = root
    items = []
    for d, _, files in os.walk(os.path.join(root, "Quake", "game")):
        items += [os.path.relpath(os.path.join(d, f), projdir) for f in files if f.lower().endswith(".cpp")]
    members, solo, _, _, groups = plan(CHECK_N, items, projdir)
    avg = len(members) / max(len(groups), 1)
    print("game_unity --check: %d files in %d groups at QVR_GAME_UNITY=%d (%.1f a group, at least %d wanted), %d on "
          "their own" % (len(members), len(groups), CHECK_N, avg, MIN_AVG, len(solo)))
    if avg < MIN_AVG:
        # the most frequent splitting names: what to rename into the per-member macros, hoist, or teach local_names
        nm = {m: local_names(os.path.join(projdir, m)) for m in members}
        why = {}
        order = [m for m in members if not is_test(m)] + [m for m in members if is_test(m)]  # (plan's order)
        for grp in groups:
            seen = {}
            for m in grp:
                for n in nm[m]:
                    base, _, target = n.partition("=")
                    seen[base] = target or None
            nxt = order.index(grp[-1]) + 1
            if nxt < len(order):
                for c in clashes(seen, nm[order[nxt]]):
                    why[c] = why.get(c, 0) + 1
        top = sorted(why.items(), key=lambda kv: -kv[1])[:8]
        print("game_unity --check: FAILED: groups too small; names splitting them: %s"
              % (", ".join("%s (%d)" % kv for kv in top) or "(none: the weights or the solo files)"))
        return 1
    return 0


def main():
    if sys.argv[1:2] == ["--check"]:
        sys.exit(check())
    n, items_txt, outdir, reps_txt, solo_txt = int(sys.argv[1]), sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5]
    tests_o0 = "--tests-o0" in sys.argv[6:]
    projdir = os.getcwd()  # the items' base (vr.cmake runs this in the repository's root): the items are relative to it
    root = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
    items = [l.strip() for l in open(items_txt, encoding="utf-8") if l.strip()]
    os.makedirs(outdir, exist_ok=True)
    members, solo, hoists, wt, groups = plan(n, items, projdir)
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
            gamedir = os.path.relpath(os.path.join(root, "Quake", "game"), outdir).replace("\\", "/")
        out = ["// Generated by Misc/quakevr/game_unity.py (QVR_GAME_UNITY=%d): %d game files in one compile." % (n, len(grp))]
        out += ['#include "%s/%s"' % (gamedir, h) for h in group_headers([os.path.join(projdir, m) for m in grp])]
        out.append("#include <stdio.h>")
        seen = {"<stdio.h>"}
        for m in grp:
            for h in hoists[m]:
                if h not in seen:
                    seen.add(h)
                    out.append("#include %s" % (h if h.startswith("<") else
                                                '"%s"' % os.path.relpath(h, outdir).replace("\\", "/")))
        if tests_o0 and all(is_test(m) for m in grp):
            # a test group's own code unoptimised (the headers above stay as they are): a fraction of the backend;
            # the float steps are the same (precise FP, no contraction); QVR_GAME_TESTS_O0=OFF optimises them too
            out.append("#pragma clang optimize off")
        for k, m in enumerate(grp):
            out += ["#define g qvr_gu%d_g" % k, "#define fld qvr_gu%d_fld" % k, "#define qb qvr_gu%d_qb" % k,
                    "#define fnum qvr_gu%d_fnum" % k, "#define qstr qvr_gu%d_qstr" % k, '#include "%s"' % rel(m),
                    "#undef g", "#undef fld", "#undef qb", "#undef fnum", "#undef qstr"]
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
