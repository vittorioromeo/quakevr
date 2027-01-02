#!/usr/bin/env python3
"""h2_merge.py -- merge one Hexen II campaign's -cppout translation into a Quake VR tree (Quake/game, branch next).

    python3 h2_merge.py --tree <quakevr> --raw <translation dir> --progs <progs.dat> --campaign h2|h2p
                        [--keys h2_keys.txt] [--report <file>]

The translation (translate_h2.sh) is C++ for Quake VR's old runtime, on the progs' own layout: qc_globals.h,
qc_fields.h, qc_funcs.h, qc_table.cpp and one qc_<file>_hc.cpp per HexenC file. Quake VR's `next` keeps its game code as
C++ on one layout for every campaign: qglobals (game_globals.h), qfields (game_fields.h), the function table
(game_table.cpp) and the global definitions and initial values (game_defs.cpp). This script appends the campaign to
those, writes its files as Quake/game/<campaign>/<campaign>_<file>.cpp with their declarations in
decls/<campaign>.h, and adds the rows of Quake/vr/modules.txt and game_funcs.h. Run it for h2 first, then h2p (the
Portals of Praevus); then Misc/quakevr/game_gview.py writes each file's globals view.

Names. A name of the engine's sections (global.hc up to end_sys_globals, entity.hc up to end_sys_fields) that Quake VR
has with the same type is Quake VR's (self, time, origin, think...). Another such name is `h2_<name>`, one for both
campaigns (startspot, cycle_wrapped, drawflags, message: a float in Hexen II); a function-valued one (main,
StartFrame, PlayerPreThink...) takes the campaign's prefix. Every other global, field and function takes the campaign's
prefix (h2_ / h2p_), except a field that is a map key of the campaign's retail maps (h2_keys.txt, h2_mapkeys.py) and
that Quake VR has as a field of the same name and type, in a slot no other field shares: the map's key then fills the
one field (wait, style, wad...). The report lists every map key that stays apart, and why: the engine's key routing.
A later campaign reuses an h2_<name> member only when an earlier one made it as a shared engine name (the
`// h2_merge.py: shared engine names:` lines in game_globals.h and game_fields.h), never h2's own h2_<name>.
Builtins are rows bound by name, `h2_<name>`, one name for both campaigns. Names change only where the code names
them: G->, E(...)->, fld::, qb::, qc::, qct:: and the definitions.

Offsets. The campaign's globals (28 to the end) are one block appended to qglobals, in Hexen II's order: a slot moves
by one delta, so arrays keep their count slot (FETCH_GBL's a-1), and the locals' slots and the string immediates stay
where the code reads them; a slot of a merged name moves to that member. The fields are mapped by offset (a union's
names share their slot). Every numeric argument of every macro is classified: a global offset (F, I, QV, QSETV, QSTR,
FETCH_GBL's array, ...) is moved, a function number is mapped, a statement number or count stays; anything else fails
the merge, because a raw offset nobody moved would read the wrong memory without a sound.

Types. next's members are typed (game::Str, game::Ent, game::Fn: game_types.h) as its tables say; the translation's
were ints. A store to a typed global gets the type's constructor, a typed read that a macro takes as it is (E, QSETx,
QCPP_SEQ, QCALLD... through qcpp_i) stays, and every other typed read gets its int (.ofs (), .id (), .num ()): the same
bits as before.

The initial values come from the progs: each global's by its definition's type (a function's number and a field's
offset mapped, a string by its text), every other definition's (a named constant the code folded), the string
immediates the code reads, and the raw bits of the other slots the code reads by number. Self-checks: every name
resolves, no unknown numeric macro argument, no QI () around a typed read, and a function table that ends where the
merge says (a static_assert in game_table.cpp).
"""
import argparse
import os
import re
import shutil
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import h2_progs  # noqa: E402

P = h2_progs
RESERVED = P.RESERVED_OFS
CT = {P.EV_FLOAT: "float", P.EV_VECTOR: "glm::vec3", P.EV_STRING: "game::Str", P.EV_ENTITY: "game::Ent",
      P.EV_FUNCTION: "game::Fn"}
ACCESSOR = {"game::Str": "id", "game::Ent": "ofs", "game::Fn": "num"}
SIZE = {"glm::vec3": 3}
SHARED = "h2_"  # the engine's Hexen II names and the builtins: one name for both campaigns
ENGINE_KEYS = {"angle": "angles", "light": "light_lev"}  # the map keys ED_ParseEdict renames
# the line that records a campaign's shared engine names in game_globals.h / game_fields.h (a later campaign reuses
# an h2_<name> member only when one of these lines names it: h2's own h2_<name> is not an engine name)
SHARED_MARK = "\t// h2_merge.py: shared engine names:"


class MergeError(Exception):
    pass


def die(msg):
    raise MergeError(msg)


def read(p):
    with open(p, encoding="utf-8", newline="") as f:
        return f.read()


def write(p, text):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def ctype_class(ctype):
    """A member type's storage: float, glm::vec3 or a 4-byte int (int and the typed ints)."""
    return ctype if ctype in ("float", "glm::vec3") else "int"


def def_ctype(ev):
    return CT.get(ev, "int")


def count(dims):
    n = 1
    for d in re.findall(r"\d+", dims or ""):
        n *= int(d)
    return n


# ---------------------------------------------------------------------------------------------------------------------
# the tree


class Tree:
    def __init__(self, root):
        self.root = root
        self.game = os.path.join(root, "Quake", "game")
        mq = os.path.join(root, "Misc", "quakevr")
        if not os.path.isfile(os.path.join(mq, "game_gview.py")):
            die("%s: no Misc/quakevr/game_gview.py (a Quake VR tree, branch next?)" % root)
        sys.path.insert(0, mq)
        import game_gview  # noqa: E402
        import game_types  # noqa: E402
        self.gview, self.gtypes = game_gview, game_types
        self.p_globals = os.path.join(self.game, "game_globals.h")
        self.p_fields = os.path.join(self.game, "game_fields.h")
        self.p_table = os.path.join(self.game, "game_table.cpp")
        self.p_defs = os.path.join(self.game, "game_defs.cpp")
        self.p_funcs = os.path.join(self.game, "game_funcs.h")
        self.p_modules = os.path.join(root, "Quake", "vr", "modules.txt")
        self.load()

    def load(self):
        gv = self.gview
        gv.TYPES.clear()
        self.gmembers = gv.layout()  # {name: (type, ofs, arr)}
        self.gsize = gv.TOTAL[0]
        self.fmembers, self.fsize = self.struct_members(self.p_fields, "qfields")
        table = read(self.p_table)
        a = table.index("static const QCppFunction qcpp_functions[] = {")
        b = table.index("\n};", a)
        rows = [r for r in table[a:b].split("\n")[1:] if not r.startswith("\t//")]
        for r in rows:
            if not (r.startswith("\t{") or r.startswith("\tQVR_TEST_FN(")):
                die("game_table.cpp: a function table line that is not one row: %r" % r)
        self.nfunctions = len(rows)
        self.frows = rows
        self.ftypes = {}
        a = table.index("static const QCppField qcpp_fields[] = {")
        b = table.index("\n};", a)
        for m in re.finditer(r'\{"(\w*)", (\d+), (\d+)\}', table[a:b]):
            self.ftypes[m.group(1)] = int(m.group(3))
        self.gtype_rows = self.gtypes.global_types()  # member -> 1/4/6 or 0
        self.shared_g = self.shared_names(self.p_globals, self.gmembers)
        self.shared_f = self.shared_names(self.p_fields, self.fmembers)

    @staticmethod
    def shared_names(path, members):
        """The h2_<name> members an earlier campaign made as shared engine names (its SHARED_MARK lines)."""
        names = set()
        for line in read(path).split("\n"):
            if line.startswith(SHARED_MARK):
                names.update(line[len(SHARED_MARK):].split())
        for n in names:
            if n not in members or not n.startswith(SHARED):
                die("%s: %s: a shared engine name that is not an h2_ member" % (path, n))
        return names

    @staticmethod
    def struct_members(path, name):
        members, at = {}, 0
        text = read(path)
        a = text.index("struct %s\n{" % name)
        b = text.index("\n};", a)
        mem = re.compile(r"^[ \t]+(\S+)[ \t]+([A-Za-z_]\w*)[ \t]*((?:\[[ \t]*\d+[ \t]*\])*)[ \t]*;(?:[ \t]*//[ \t]*(\d+))?")
        for line in text[a:b].split("\n")[2:]:
            m = mem.match(line)
            if not m:
                continue
            t, n, arr = m.group(1), m.group(2), m.group(3)
            pad = re.match(r"^_(\d+)$", n)
            ofs = int(pad.group(1)) if pad else int(m.group(4)) if m.group(4) else at
            if ofs != at:
                die("%s: %s at %d, its comment says %d" % (path, n, at, ofs))
            if not pad:
                members[n] = (t, ofs, arr)
            at += SIZE.get(t, 1) * count(arr)
        return members, at


# ---------------------------------------------------------------------------------------------------------------------
# the line scanner: code with its string literals and comments blanked (same length), so the parsing below never sees
# a QSTR's text or a QuakeC comment


def blank(line):
    out, i, n = [], 0, len(line)
    while i < n:
        c = line[i]
        if c == "/" and line.startswith("//", i):
            out.append(" " * (n - i))
            break
        if c == '"' or c == "'":
            j = i + 1
            while j < n and line[j] != c:
                j += 2 if line[j] == "\\" else 1
            out.append(c + " " * (min(j, n) - i - 1) + (c if j < n else ""))
            i = j + 1
            continue
        out.append(c)
        i += 1
    return "".join(out)[:n]


def close_paren(code, i):
    """The index of the ')' closing the '(' at i - 1 (i: just after it)."""
    d = 0
    while i < len(code):
        c = code[i]
        if c in "([{":
            d += 1
        elif c in ")]}":
            if d == 0:
                return i
            d -= 1
        i += 1
    return -1


def split_args(code, i):
    """The arguments of the call whose '(' is at i - 1: [(start, end)] (end exclusive), and the ')' index."""
    out, d, start = [], 0, i
    while i < len(code):
        c = code[i]
        if c in "([{":
            d += 1
        elif c in ")]}":
            if d == 0:
                if code[start:i].strip() or out:
                    out.append((start, i))
                return out, i
            d -= 1
        elif c == "," and d == 0:
            out.append((start, i))
            start = i + 1
        i += 1
    return out, -1


def strip_span(code, a, b):
    while a < b and code[a] == " ":
        a += 1
    while b > a and code[b - 1] == " ":
        b -= 1
    return a, b


def apply(line, edits):
    """edits: (start, end, text, order); applied from the end (at one position: higher order first, so ends up
    later)."""
    for s, e, t, _o in sorted(edits, key=lambda x: (x[0], x[3]), reverse=True):
        line = line[:s] + t + line[e:]
    return line


INT = re.compile(r"-?\d+")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
OFS_EXPR = re.compile(r"OFS_\w+(?: \+ \d+)?")

# (macro, argument) -> what a number there is: g1 / g3 a global offset (one slot, three), gs a string immediate's,
# ga an array's base (FETCH_GBL), fn a function number, keep a statement number or count, drop: removed
RULES = {
    ("F", 0): "g1", ("I", 0): "g1", ("V", 0): "g3", ("QV", 0): "g3", ("QSETV", 0): "g3", ("QSTR", 0): "gs",
    ("QCPP_H2_V", 0): "g3", ("QCPP_H2_VSET", 0): "g3",
    ("QCPP_H2_MULSTORE_VF", 0): "g3", ("QCPP_H2_MULSTORE_VF", 1): "g1",
    ("QCPP_H2_ADDSTORE_V", 0): "g3", ("QCPP_H2_ADDSTORE_V", 1): "g3",
    ("QCPP_H2_SUBSTORE_V", 0): "g3", ("QCPP_H2_SUBSTORE_V", 1): "g3",
    ("QCPP_H2_MULSTOREP_VO", 0): "g3", ("QCPP_H2_MULSTOREP_VO", 2): "g1",
    ("QCPP_H2_ADDSTOREP_VO", 0): "g3", ("QCPP_H2_ADDSTOREP_VO", 2): "g3",
    ("QCPP_H2_SUBSTOREP_VO", 0): "g3", ("QCPP_H2_SUBSTOREP_VO", 2): "g3",
    ("QCPP_H2_FETCH_GBL_F", 0): "ga", ("QCPP_H2_FETCH_GBL_F", 2): "keep",
    ("QCPP_H2_FETCH_GBL_I", 0): "ga", ("QCPP_H2_FETCH_GBL_I", 2): "keep",
    ("QCPP_H2_FETCH_GBL_V", 0): "gav", ("QCPP_H2_FETCH_GBL_V", 2): "keep",
    ("QCPP_H2_FETCH_GBL_VO", 0): "g3", ("QCPP_H2_FETCH_GBL_VO", 1): "gav", ("QCPP_H2_FETCH_GBL_VO", 3): "keep",
    ("QCPP_RETURN", 0): "g3", ("QCPP_RETURN", 1): "keep", ("QCPP_RETURNG", 0): "g3",
    ("QCPP_ADDRESS", 2): "keep", ("QSETF", 2): "keep", ("QSETI", 2): "keep", ("QSETV3", 2): "keep",
    ("QCPP_H2_THINKTIME", 2): "keep",
    ("QCPP_BUILTIN", 0): "keep", ("QCPP_BUILTIN", 1): "keep", ("QCPP_BUILTIN", 2): "fn",
    ("QCPP_CALL", 0): "keep", ("QCPP_CALL", 1): "keep", ("QCPP_CALLD", 0): "keep", ("QCPP_CALLD", 1): "keep",
    ("QCPP_ENTERF", 0): "fn", ("QCPP_ENTERF", 1): "drop", ("QCPP_LOOP", 0): "drop",
    ("QCPP_H2_CSTATE", 2): "fn", ("QCPP_H2_CWSTATE", 2): "fn",
}
# the macros whose first argument is a global offset: never anything but a number or OFS_*
OFS_FIRST = {m for (m, k), r in RULES.items() if k == 0 and r[0] == "g"}
# after the merge (the CSTATE's argument inserted, ENTERF's and LOOP's dropped): what a number may be
FINAL = {(m, k): r for (m, k), r in RULES.items() if r != "drop" and m not in ("QCPP_H2_CSTATE", "QCPP_H2_CWSTATE")}
FINAL.update({("QCPP_H2_CSTATE", 3): "fn", ("QCPP_H2_CWSTATE", 3): "fn"})
# the macros that take a typed value as it is (game_rt.h / h2_rt.h: through qcpp_i)
TAKES_TYPED = {"E", "QCPP_SEQ", "QCPP_SNE", "QCPP_SNOT", "QCPP_ENOT", "QCPP_FLD", "QCPP_LOAD", "QCPP_LOADV",
               "QCPP_LOADF", "QCPP_LOADV3", "QCPP_ADDRESS", "QCPP_STOREP", "QSETF", "QSETI", "QSETV3", "QCALLD",
               "QCALLDF", "QCALLDI", "QCALLDV", "QCPP_H2_THINKTIME", "QCPP_H2_STATE"}


# ---------------------------------------------------------------------------------------------------------------------
# the merge


class Merge:
    def __init__(self, a):
        self.a = a
        self.camp = a.campaign
        self.prefix = self.camp + "_"
        self.tree = Tree(a.tree)
        self.raw = a.raw
        self.progs = P.load(a.progs)
        self.kw = P.keywords(os.path.join(HERE, "qcc_cpp.c"))
        bad, self.gm, self.fm, self.trows = P.check(self.progs, self.raw, self.kw)
        if bad:
            die("h2_progs: the translation and the progs disagree: " + "; ".join(bad[:5]))
        self.keys = {}  # map key -> entities that set it, in this campaign's maps (h2_keys.txt: h2_mapkeys.py)
        if a.keys:
            for k, line in enumerate(read(a.keys).split("\n"), 1):
                line = line.split("#")[0].split()
                if not line:
                    continue
                if len(line) != 3 or not line[2].isdigit():
                    die("%s:%d: not a row of h2_mapkeys.py (campaign key entities)" % (a.keys, k))
                if line[0] == self.camp:
                    # (the engine reads "angle" as angles and "light" as light_lev: ED_ParseEdict)
                    key = ENGINE_KEYS.get(line[1], line[1])
                    self.keys[key] = self.keys.get(key, 0) + int(line[2])
            if not self.keys:
                die("%s: no map keys of campaign %s" % (a.keys, self.camp))
        self.report = []
        self.stats = {}

    def note(self, s):
        self.report.append(s)

    def bump(self, k, n=1):
        self.stats[k] = self.stats.get(k, 0) + n

    # ---- names and offsets ----
    def check_fresh(self):
        t = self.tree
        mark = "// Hexen II campaign %s (Tools/hexen2/h2_merge.py)" % self.camp
        if mark in read(t.p_globals):
            die("campaign %s is merged in this tree already" % self.camp)
        if self.camp == "h2p" and "// Hexen II campaign h2 (" not in read(t.p_globals):
            die("merge h2 before h2p (h2p shares h2's engine names and builtins)")
        for n in list(t.gmembers) + list(t.fmembers):
            if n.startswith(self.prefix):
                die("the tree has %s already (the prefix %s is not free)" % (n, self.prefix))
        self.mark = mark

    def map_globals(self):
        pr, t = self.progs, self.tree
        self.gsys_end = pr.sys_globals_end()
        self.gbase = t.gsize
        self.gdelta = self.gbase - RESERVED
        gmap = list(range(RESERVED)) + [o + self.gdelta for o in range(RESERVED, pr.numglobals)]
        self.gname = {}  # translation member -> merged member
        self.gnew = []  # (merged name, ctype class, dims, h2 ofs, def)
        self.gdef_of = {}
        merged = shared_new = shared_reused = 0
        self.merged_g = []
        self.shared_g_new = []  # the h2_<name> engine names this campaign makes (SHARED_MARK)
        for n, ct, dims, o in self.gm:
            d = P.def_for_member(n, o, pr.gdefs_at.get(o, []), self.kw)
            self.gdef_of[n] = d
            want = def_ctype(d.type)
            if o < self.gsys_end:
                q = t.gmembers.get(n)
                if d.type == P.EV_FUNCTION:
                    new = self.prefix + n  # an entry point: each campaign's own function
                elif q and q[2] == dims and q[0] == want:
                    for k in range(count(dims) * SIZE.get(ct, 1)):
                        gmap[o + k] = q[1] + k
                    self.gname[n] = n
                    merged += 1
                    self.merged_g.append(n)
                    continue
                else:
                    new = SHARED + n
                    have = t.gmembers.get(new)
                    if have:
                        if self.camp == SHARED[:-1]:
                            die("global %s: in the tree before the merge" % new)
                        if new not in t.shared_g:
                            die("global %s: in the tree, but not a shared engine name (h2's own?)" % new)
                        if ctype_class(have[0]) != ct or have[2] != dims:
                            die("global %s: %s%s in the tree, %s%s in %s" % (new, have[0], have[2], ct, dims,
                                                                            self.camp))
                        for k in range(count(dims) * SIZE.get(ct, 1)):
                            gmap[o + k] = have[1] + k
                        self.gname[n] = new
                        shared_reused += 1
                        continue
                    shared_new += 1
                    self.shared_g_new.append(new)
                    if q:
                        self.note("global %s: Hexen II's is %s, Quake VR's %s%s: %s" % (n, want, q[0], q[2], new))
            else:
                new = self.prefix + n
            if new in t.gmembers:
                die("global %s: the tree has that name" % new)
            self.gname[n] = new
            self.gnew.append((new, ct, dims, o, d))
        # the engine's globals no code names (total_secrets, parm1...): Quake VR's member when it has one of that name
        # and type (the engine fills it), else the h2_ member both campaigns share (made here when h2p's code names
        # it and h2's does not, or the other way round)
        self.extra = {}  # (h2 offset, def name) -> merged member, for these
        covered = set()
        for n, ct, dims, o in self.gm:
            covered.update(range(o, o + count(dims) * SIZE.get(ct, 1)))
        vec = {d.name for d in pr.globaldefs if d.type == P.EV_VECTOR and d.ofs < self.gsys_end}
        for d in pr.globaldefs:
            if not RESERVED <= d.ofs < self.gsys_end or d.ofs in covered or d.type in (P.EV_FUNCTION, P.EV_VOID):
                continue
            if d.name[-2:] in ("_x", "_y", "_z") and d.name[:-2] in vec:
                continue
            ct = def_ctype(d.type)
            width = SIZE.get(ct, 1)
            covered.update(range(d.ofs, d.ofs + width))
            q = t.gmembers.get(d.name)
            if q and not q[2] and q[0] == ct:
                for k in range(width):
                    gmap[d.ofs + k] = q[1] + k
                self.merged_g.append(d.name)
                merged += 1
                continue
            new = SHARED + P.sanitize(d.name, self.kw)
            have = t.gmembers.get(new)
            if have:
                if self.camp == SHARED[:-1] or have[0] != ct or have[2]:
                    die("global %s: %s in the tree, %s in %s" % (new, have[0], ct, self.camp))
                if new not in t.shared_g:
                    die("global %s (an engine global no code names): in the tree, but not a shared engine name "
                        "(h2's own?)" % new)
                for k in range(width):
                    gmap[d.ofs + k] = have[1] + k
                shared_reused += 1
                continue
            if new in [g[0] for g in self.gnew]:
                die("global %s: two of the engine's globals have that name" % new)
            self.gnew.append((new, ctype_class(ct), "", d.ofs, d))
            self.extra[(d.ofs, d.name)] = new
            self.shared_g_new.append(new)
            shared_new += 1
        self.gmap = gmap
        self.note("globals: %d slots at %d..%d (delta %d), %d members added, %d merged with Quake VR's, %d %s* "
                  "engine names added, %d shared with h2's" % (pr.numglobals - RESERVED, self.gbase,
                                                              self.gbase + pr.numglobals - RESERVED - 1, self.gdelta,
                                                              len(self.gnew), merged, shared_new, SHARED,
                                                              shared_reused))
        self.note("globals merged with Quake VR's: " + " ".join(self.merged_g))
        self.note("globals of the engine's section, renamed: " + " ".join(
            "%s->%s" % (n, self.gname[n]) for n, ct, dims, o in self.gm if o < self.gsys_end and self.gname[n] != n))

    def aliases(self, o):
        """The field defs sharing slot o under different names (a vector's _x/_y/_z are not aliases)."""
        pr = self.progs
        names = []
        vec = {d.name for dd in pr.fdefs_at.values() for d in dd if d.type == P.EV_VECTOR}
        for d in pr.fdefs_at.get(o, []):
            if not d.name or (d.name[-2:] in ("_x", "_y", "_z") and d.name[:-2] in vec):
                continue
            names.append(d.name)
        return names

    def map_fields(self):
        pr, t = self.progs, self.tree
        self.fsys_end = pr.sys_fields_end()
        fmap = {}
        self.fname = {}  # translation member -> merged member
        self.fnew = []
        self.fdef_of = {}
        self.bare = []
        self.merged_f = []
        self.shared_f_new = []
        merged = shared_new = shared_reused = 0
        nxt = t.fsize
        for n, ct, dims, o in self.fm:
            d = P.def_for_member(n, o, pr.fdefs_at.get(o, []), self.kw)
            self.fdef_of[n] = d
            want = def_ctype(d.type)
            width = SIZE.get(ct, 1)
            al = [x for x in self.aliases(o) if x != d.name]
            q = t.fmembers.get(n)
            same = q and q[0] == want and not q[2]
            target = None
            if o < self.fsys_end:
                if same:
                    target, name = q[1], n
                    merged += 1
                    self.merged_f.append(n)
                else:
                    name = SHARED + n
                    have = t.fmembers.get(name)
                    if have:
                        if self.camp == SHARED[:-1]:
                            die("field %s: in the tree before the merge" % name)
                        if name not in t.shared_f:
                            die("field %s: in the tree, but not a shared engine name (h2's own?)" % name)
                        if ctype_class(have[0]) != ct:
                            die("field %s: %s in the tree, %s in %s" % (name, have[0], ct, self.camp))
                        target = have[1]
                        shared_reused += 1
                    else:
                        shared_new += 1
                        self.shared_f_new.append(name)
                        if q:
                            self.note("field %s: Hexen II's is %s, Quake VR's %s: %s" % (n, want, q[0], name))
                if al and target is not None:
                    die("field %s (an engine field) shares its slot with %s: a union on a shared slot" % (n, al))
            elif self.key_names(d) and same and not al:
                target, name = q[1], n
                self.bare.append(n)
            else:
                name = self.prefix + n
            if target is None:
                if name in t.fmembers:
                    die("field %s: the tree has that name" % name)
                target = nxt
                nxt += width
                self.fnew.append((name, ct, o, target, d))
            for k in range(width):
                fmap[o + k] = target + k
            self.fname[n] = name
        for o in range(pr.entityfields):
            if o not in fmap:
                die("field slot %d: no member names it" % o)
        self.fmap = fmap
        self.fend = nxt
        self.keys_apart()
        self.note("fields: %d slots at %d..%d, %d merged with Quake VR's, %d %s* engine names added, %d shared "
                  "with h2's, %d map keys on Quake VR's field: %s" % (nxt - t.fsize, t.fsize, nxt - 1, merged,
                                                                     shared_new, SHARED, shared_reused, len(self.bare),
                                                                     " ".join(sorted(self.bare))))
        self.note("fields merged with Quake VR's: " + " ".join(self.merged_f))
        self.note("fields of the engine's section, renamed: " + " ".join(
            self.fname[n] for n, ct, dims, o in self.fm if o < self.fsys_end and self.fname[n] != n))

    def key_names(self, d):
        """The map keys of this campaign that name field def d: its name, or a component's for a vector."""
        names = [d.name] + ([d.name + c for c in ("_x", "_y", "_z")] if d.type == P.EV_VECTOR else [])
        return [k for k in names if k in self.keys]

    def keys_apart(self):
        """Every map key that names a field of the progs whose member does not keep that name: the engine fills Quake
        VR's field of that name (or none), the HexenC reads its own. The input of the engine's key routing."""
        t = self.tree
        self.apart = []
        named = set()
        for n, ct, dims, o in self.fm:
            for d in self.progs.fdefs_at.get(o, []):
                if d.name not in self.aliases(o):
                    continue  # (a vector's component: its keys go with the vector)
                ks = self.key_names(d)
                named.update(ks)
                if not ks or self.fname[n] == d.name:
                    continue
                q = t.fmembers.get(d.name)
                al = [x for x in self.aliases(o) if x != d.name]
                why = []
                if not q:
                    why.append("Quake VR has no such field")
                elif q[0] != def_ctype(d.type) or q[2]:
                    why.append("type differs: Hexen II's %s, Quake VR's %s%s" % (def_ctype(d.type), q[0], q[2]))
                if al:
                    why.append("aliased: its slot is also %s%s" % (" ".join(al[:3]), " and %d more" % (len(al) - 3)
                                                                   if len(al) > 3 else ""))
                if not why:
                    die("map key %s: Quake VR's field of that type, an unaliased slot, and the code reads %s" % (
                        d.name, self.fname[n]))
                why = "; ".join(why)
                n_ent = sum(self.keys[k] for k in ks)
                self.apart.append((d.name, self.fname[n], n_ent, why))
        for k, member, n_ent, why in sorted(self.apart):
            self.note("map key %s (%d entities) stays apart: the code reads %s; %s" % (k, n_ent, member, why))
        fields = {d.name for d in self.progs.fielddefs}
        none = sorted(k for k in self.keys if k not in named and k not in fields)
        self.note("map keys: %d in %s's maps, %d name a field of the progs, %d of them stay apart (above); %d name no "
                  "field of the progs: %s" % (len(self.keys), self.camp, len(named), len(self.apart), len(none),
                                              " ".join(none)))

    def field_def_name(self, d):
        """A field def's merged name, or None when Quake VR (or h2, for h2p) has its row already."""
        pr = self.progs
        base, comp = d.name, ""
        if d.name[-2:] in ("_x", "_y", "_z") and any(x.name == d.name[:-2] and x.type == P.EV_VECTOR
                                                      for x in pr.fdefs_at.get(d.ofs - "xyz".index(d.name[-1]), [])):
            base, comp = d.name[:-2], d.name[-2:]
        # the member at the def's slot (a vector's: at its first slot)
        o = d.ofs - ("xyz".index(comp[-1]) if comp else 0)
        mem = next((n for n, ct, dims, mo in self.fm if mo == o and self.fdef_of[n].name == base), None)
        if mem is not None:
            name = self.fname[mem]
            if name == mem and (o < self.fsys_end or mem in self.bare):
                return None  # (Quake VR's own row)
            if name.startswith(SHARED) and not name.startswith(self.prefix) and self.camp != SHARED[:-1] and \
                    name + comp in self.tree.ftypes:
                return None  # (h2's row)
            return name + comp
        return (SHARED if o < self.fsys_end else self.prefix) + base + comp

    def map_functions(self):
        pr, t = self.progs, self.tree
        self.fbase = t.nfunctions
        self.fn_names = {}
        self.builtins = {}
        for k, f in enumerate(pr.functions[1:], 1):
            if f.first <= 0:
                self.builtins[k] = (SHARED + f.name, -f.first)
        if self.camp != SHARED[:-1]:
            have = {}
            for r in t.frows:
                m = re.match(r'\t\{"(\w+)", nullptr, 0\}, // Hexen II #(\d+)$', r)
                if m:
                    have[m.group(1)] = int(m.group(2))
            for name, num in self.builtins.values():
                if name in have and have[name] != num:
                    die("builtin %s: #%d in h2, #%d in %s" % (name, have[name], num, self.camp))
        self.note("functions: %d rows at %d..%d (%d builtins bound by name)" % (len(pr.functions) - 1, self.fbase,
                                                                             self.fbase + len(pr.functions) - 2,
                                                                             len(self.builtins)))

    def fmap_fn(self, i):
        if i == 0:
            return 0
        if not 0 < i < len(self.progs.functions):
            die("function %d: not a function of the progs" % i)
        return self.fbase + i - 1

    # ---- the code ----
    def parse_funcs(self):
        """qc_funcs.h's names (qc:: and qct::) -> the merged names."""
        text = read(os.path.join(self.raw, "qc_funcs.h"))
        self.qc_names, self.qct_names = set(), set()
        ns = None
        for line in text.split("\n"):
            if line.startswith("namespace "):
                ns = line.split()[1]
                continue
            m = re.match(r"^(?:[\w:]+ )+(\w+) \(", line)
            if m:
                (self.qc_names if ns == "qc" else self.qct_names).add(m.group(1))
        self.funcs_text = text

    def rename_fn(self, n, ns):
        names = self.qc_names if ns == "qc" else self.qct_names
        if n not in names:
            die("%s::%s: not a function of the translation" % (ns, n))
        return self.prefix + n

    def gslot(self, o, width, what, where):
        pr = self.progs
        if o < 0 or o + width > pr.numglobals:
            die("%s: %s at %d: past the progs' globals" % (where, what, o))
        if o < RESERVED:
            if o + width > RESERVED:
                die("%s: %s at %d straddles the reserved slots" % (where, what, o))
            return o
        m = self.gmap[o]
        for k in range(1, width):
            if self.gmap[o + k] != m + k:
                die("%s: %s at %d: its slots do not move together" % (where, what, o))
        for k in range(width):
            self.read_slots.setdefault(o + k, what)
        return m

    def file_namespaces(self, lines, path):
        """The anonymous namespace's g / fld / qb blocks: rewritten, and their names -> merged names."""
        fld, qb = {}, {}
        out, i, block = [], 0, None
        for line in lines:
            if line in ("namespace g", "namespace fld", "namespace qb"):
                block = line.split()[1]
            elif line.startswith("} // namespace") and block:
                block = None
            elif block and line.startswith("constexpr int "):
                m = re.match(r"^constexpr int (\w+) = (-?\d+);$", line)
                if not m:
                    die("%s: %r" % (path, line))
                n, v = m.group(1), int(m.group(2))
                if block == "g":
                    die("%s: a g:: constant %s (not expected from Hexen II's progs)" % (path, n))
                if block == "fld":
                    if v not in self.fmap:
                        die("%s: fld::%s = %d: not a field slot" % (path, n, v))
                    defs = [d for d in self.progs.fdefs_at.get(v, []) if n in (P.sanitize(d.name, self.kw),
                                                                                  "%s_%d" % (P.sanitize(d.name, self.kw), v))]
                    if not defs:
                        die("%s: fld::%s = %d: no field def of that name there" % (path, n, v))
                    new = self.field_def_name(defs[0])
                    if new is None:
                        new = defs[0].name
                    fld[n] = new
                    line = "constexpr int %s = %d;" % (new, self.fmap[v])
                else:
                    if v not in self.builtins:
                        die("%s: qb::%s = %d: not a builtin" % (path, n, v))
                    qb[n] = self.builtins[v][0]
                    line = "constexpr int %s = %d;" % (qb[n], self.fmap_fn(v))
            out.append(line)
        return out, fld, qb

    def pass1(self, line, where, fld, qb, defs_ns):
        """Names, offsets, function numbers, the macros' new forms; fails on a number it cannot classify."""
        code = blank(line)
        edits = []
        # names at their marked positions
        for m in re.finditer(r"\bG->(\w+)", code):
            n = m.group(1)
            if n not in self.gname:
                die("%s: G->%s: not a global of the translation" % (where, n))
            edits.append((m.start(1), m.end(1), self.gname[n], 0))
        for m in re.finditer(r"->", code):
            if code[:m.start()].endswith(("G", ")")) or code[:m.end()].endswith("qcvm->"):
                continue
            die("%s: a -> that is neither G->, E (...)-> nor qcvm->" % where)
        for m in re.finditer(r"\)->(\w+)", code):
            n = m.group(1)
            if n not in self.fname:
                die("%s: ->%s: not a field of the translation" % (where, n))
            edits.append((m.start(1), m.end(1), self.fname[n], 0))
        for m in re.finditer(r"\b(fld|qb|qc|qct)::(\w+)", code):
            ns, n = m.group(1), m.group(2)
            if ns == "fld":
                if n not in fld:
                    die("%s: fld::%s: not in the file's fld block" % (where, n))
                new = fld[n]
            elif ns == "qb":
                if n not in qb:
                    die("%s: qb::%s: not in the file's qb block" % (where, n))
                new = qb[n]
            else:
                new = self.rename_fn(n, ns)
            edits.append((m.start(2), m.end(2), new, 0))
        if defs_ns:
            m = re.match(r"^((?:[\w:]+ )+)(\w+) \(", code)
            if m and not code.startswith("namespace"):
                edits.append((m.start(2), m.end(2), self.rename_fn(m.group(2), defs_ns), 0))
        # the macros' numeric arguments
        for m in CALL.finditer(code):
            mac = m.group(1)
            if not re.fullmatch(r"[A-Z][A-Z0-9_]*", mac):
                continue
            args, close = split_args(code, m.end())
            if close < 0:
                die("%s: %s ( without its )" % (where, mac))
            for k, (s, e) in enumerate(args):
                s, e = strip_span(code, s, e)
                text = code[s:e]
                if k == 0 and mac in OFS_FIRST and not INT.fullmatch(text) and not OFS_EXPR.fullmatch(text):
                    die("%s: %s (%s, ...): a global offset that is neither a number nor OFS_*" % (where, mac, text))
                if not INT.fullmatch(text):
                    continue
                rule = RULES.get((mac, k))
                v = int(text)
                if rule is None:
                    die("%s: %s's argument %d is the number %d, which the merge does not know (a raw offset?)" % (
                        where, mac, k, v))
                self.bump("numbers: %s %s" % (mac, rule))
                if rule in ("g1", "g3", "gs"):
                    w = 3 if rule == "g3" else 1
                    if rule == "gs":
                        self.qstr_slots.add(v)
                    edits.append((s, e, str(self.gslot(v, w, mac, where)), 0))
                elif rule in ("ga", "gav"):
                    self.arrays.add((v, rule == "gav"))
                    edits.append((s, e, str(self.gslot(v, 1, mac, where)), 0))
                elif rule == "fn":
                    edits.append((s, e, str(self.fmap_fn(v)), 0))
                elif rule == "drop":
                    # (ENTERF's second argument with its comma, LOOP's only one)
                    a0 = args[k - 1][1] if k else s
                    edits.append((a0 if k else s, e, "", 0))
            if mac in ("QCPP_H2_CSTATE", "QCPP_H2_CWSTATE"):
                edits.append((m.end(), m.end(), "G->%s, " % self.cycle_wrapped, 0))
        return apply(line, edits)

    def pass2(self, line, where):
        """The types: a typed read where a macro takes it as it is stays, a store gets the type's constructor, every
        other read its int."""
        code = blank(line)
        spans = []
        for m in re.finditer(r"\bG->(\w+)", code):
            t = self.gtype.get(m.group(1))
            if t in ACCESSOR:
                spans.append((m.start(), m.end(), t))
        for m in re.finditer(r"\bE\(", code):
            c = close_paren(code, m.end())
            mm = re.match(r"->(\w+)", code[c + 1:]) if c >= 0 else None
            if mm:
                t = self.ftype.get(mm.group(1))
                if t in ACCESSOR:
                    spans.append((m.start(), c + 1 + mm.end(), t))
        edits = []
        for a, b, t in spans:
            before = code[:a].rstrip()
            after = code[b:].lstrip()
            p = before[-1:] if before else ""
            q = after[:1]
            if p and p in "(," and q and q in "),":
                # a whole argument: of which call?
                d, i = 0, a - 1
                while i >= 0:
                    c = code[i]
                    if c in ")]}":
                        d += 1
                    elif c in "([{":
                        if d == 0:
                            break
                        d -= 1
                    i -= 1
                mm = re.search(r"(\w+)\s*$", code[:i]) if i >= 0 and code[i] == "(" else None
                callee = mm.group(1) if mm else ""
                if callee == "QI":
                    die("%s: QI () around a typed read (%s): its bits would be a float's" % (where, code[a:b]))
                if callee in TAKES_TYPED:
                    self.bump("typed reads taken as they are")
                    continue
            stmt = before == "" or before.endswith(";") or before.endswith("{")
            if stmt and re.match(r"=(?!=)", after):
                eq = code.index("=", b)
                rhs = eq + 1
                while code[rhs] == " ":
                    rhs += 1
                d, j = 0, rhs
                while j < len(code):
                    c = code[j]
                    if c in "([{":
                        d += 1
                    elif c in ")]}":
                        d -= 1
                    elif c == ";" and d == 0:
                        break
                    j += 1
                if j >= len(code):
                    die("%s: a store without its ;" % where)
                edits.append((rhs, rhs, "%s(" % t, 0))
                edits.append((j, j, ")", 2))  # (after an accessor that ends the right-hand side)
                self.bump("typed stores")
                continue
            edits.append((b, b, ".%s()" % ACCESSOR[t], 1))
            self.bump("typed reads as ints")
        return apply(line, edits)

    def final_check(self, line, where):
        code = blank(line)
        if "QCPP_H2_ARG" in code or re.search(r"\bqg\[", code):
            die("%s: a raw offset form: %s" % (where, line.strip()))
        for m in CALL.finditer(code):
            mac = m.group(1)
            if not re.fullmatch(r"[A-Z][A-Z0-9_]*", mac):
                continue
            args, close = split_args(code, m.end())
            for k, (s, e) in enumerate(args):
                s, e = strip_span(code, s, e)
                if INT.fullmatch(code[s:e]) and (mac, k) not in FINAL:
                    die("%s: %s's argument %d is a number after the merge" % (where, mac, k))
            if mac in ("QCPP_ENTERF", "QCPP_LOOP") and len(args) > (1 if mac == "QCPP_ENTERF" else 0):
                die("%s: %s with the old runtime's arguments" % (where, mac))

    def convert_file(self, src, dst_rel):
        path = os.path.join(self.raw, src)
        lines = read(path).split("\n")
        m = re.match(r"// Generated by FTEQCC -cppout \(Tools/fteqcc/qcc_cpp\.c\) from (\S+): do not edit\.$", lines[0])
        if not m:
            die("%s: not a -cppout file" % src)
        hc = m.group(1)
        inc = ['#include "qccpp_rt.h"', '#include "qc_funcs.h"', '#include "qc_globals.h"', '#include "qc_fields.h"',
               '#include "qccpp_h2.h"']
        if lines[1:6] != inc:
            die("%s: its includes are not the translation's: %s" % (src, lines[1:6]))
        body, fld, qb = self.file_namespaces(lines[6:], src)
        head = ["// %s -- %s's %s as C++ (FTEQCC -cppout: Tools/hexen2/qcc_cpp.c; merged into Quake VR's game code by "
                "Tools/hexen2/h2_merge.py, campaign %s): do not edit." % (dst_rel, self.campaign_title, hc, self.camp),
                '#include "game_rt.h"', '#include "decls/%s.h"' % self.camp, '#include "game_globals.h"',
                '#include "game_fields.h"', '#include "h2/h2_rt.h"']
        out = []
        ns = None
        for k, line in enumerate(body):
            where = "%s:%d" % (src, k + 7)
            if line.startswith("namespace "):
                ns = line.split()[1] if len(line.split()) > 1 else ""
            elif line.startswith("} // namespace"):
                ns = None
            if line.startswith("//") or not line.strip():
                out.append(line)
                continue
            new = self.pass1(line, where, fld, qb, ns if ns in ("qc", "qct") and not line[0].isspace() else None)
            new = self.pass2(new, where)
            self.final_check(new, where)
            out.append(new)
        return "\n".join(head + out)

    # ---- the tables ----
    def float_lit(self, bits):
        f = struct.unpack("<f", struct.pack("<I", bits))[0]
        if f != f or f in (float("inf"), float("-inf")):
            return None
        s = "%.9g" % f
        if struct.pack("<f", float(s)) != struct.pack("<I", bits):
            die("float %08x: %s does not read back" % (bits, s))
        if bits == 0x80000000:
            return "-0.0f"
        if "." not in s and "e" not in s and "n" not in s:
            s += ".0"
        return s + "f"

    @staticmethod
    def c_str(b):
        out = []
        for ch in b:
            c = ord(ch)
            if ch == '"' or ch == "\\":
                out.append("\\" + ch)
            elif ch == "\n":
                out.append("\\n")
            elif ch == "\t":
                out.append("\\t")
            elif ch == "?":
                out.append("\\?")  # (no trigraph)
            elif 0x20 <= c < 0x7F:
                out.append(ch)
            else:
                out.append("\\%03o" % c)
        return '"' + "".join(out) + '"'

    def gref(self, o):
        """A merged global offset as game_defs.cpp writes it: QG(member) [+ k] inside a block member, else the number."""
        m = self.gmap[o]
        hit = self.block_members.get(m)
        if hit:
            return "QG(%s)" % hit
        for start, (name, width) in self.block_spans:
            if start < m < start + width:
                return "QG(%s) + %d" % (name, m - start)
        return str(m)

    def tables(self):
        pr, t = self.progs, self.tree
        # members of the globals block (new ones only): the struct's lines
        self.block_members = {}
        self.block_spans = []
        for name, ct, dims, o, d in self.gnew:
            m = self.gmap[o]
            self.block_members[m] = name
            self.block_spans.append((m, (name, count(dims) * SIZE.get(ct, 1))))
        # globaldefs rows, in the progs' order
        rows = []
        member_def = {(o, d.name): self.gname[n] for n, ct, dims, o in self.gm for d in [self.gdef_of[n]]}
        member_def.update(self.extra)
        for d in pr.globaldefs[1:]:
            if d.name == "IMMEDIATE":
                continue  # (an immediate's def names nothing; next's tables have none)
            o = d.ofs
            if o >= pr.numglobals:
                die("global def %s at %d: past the globals" % (d.name, o))
            name = self.global_def_name(d)
            if name is None:
                continue
            mem = member_def.get((o, d.name))
            off = "QG(%s)" % mem if mem and mem in self.block_members.values() else \
                str(self.gmap[o]) if o >= RESERVED else str(o)
            rows.append('\t{"%s", %s, %s%s},' % (name, off, "ev_" + P.EV.get(d.type, "void") if d.type in P.EV
                                                 else str(d.type), " | QSAVE" if d.save else ""))
        self.defrows = rows
        # initial values: the block's slots whose value the code can read
        want = {}
        for name, ct, dims, o, d in self.gnew:
            for k in range(count(dims) * SIZE.get(ct, 1)):
                want[o + k] = d.type if d.type in (P.EV_FLOAT, P.EV_VECTOR, P.EV_STRING, P.EV_FUNCTION,
                                                   P.EV_FIELD, P.EV_ENTITY) else None
        for d in pr.globaldefs[1:]:
            if d.ofs >= RESERVED and self.gmap[d.ofs] >= self.gbase and d.type in (P.EV_FUNCTION, P.EV_FIELD,
                                                                                   P.EV_STRING):
                want.setdefault(d.ofs, d.type)  # (a function's, field's or string's def the code reads by name only)
        for d in pr.globaldefs[1:]:
            # every other def with a row (a named constant the code folded, SCALE_ORIGIN_MASKIN): its value, so that
            # the global the engine finds by name holds the progs' value, not 0
            if d.name == "IMMEDIATE" or d.ofs < RESERVED or self.global_def_name(d) is None:
                continue
            for k in range(3 if d.type == P.EV_VECTOR else 1):
                if d.ofs + k < pr.numglobals and self.gmap[d.ofs + k] >= self.gbase:
                    want.setdefault(d.ofs + k, P.EV_FLOAT if d.type == P.EV_VECTOR else
                                    d.type if d.type in (P.EV_FLOAT, P.EV_STRING, P.EV_FUNCTION, P.EV_FIELD) else None)
        for base, vec in self.arrays:
            want.setdefault(base - 1, None)  # the count slot
            n = pr.gint(base - 1)
            for k in range(max(0, n + 1) * (3 if vec else 1)):
                if base + k < pr.numglobals:
                    want.setdefault(base + k, P.EV_FLOAT)
        for o in self.qstr_slots:
            want[o] = P.EV_STRING
        for o in self.read_slots:
            if o >= RESERVED and o not in want:
                defs = [x for x in pr.gdefs_at.get(o, []) if x.type in (P.EV_STRING, P.EV_FUNCTION, P.EV_FIELD)]
                want[o] = defs[0].type if defs else None
        floats, ints, strs = [], [], []
        nraw = 0
        for o in sorted(want):
            if o < RESERVED or self.gmap[o] < self.gbase:
                continue  # (Quake VR's or h2's member: its own value)
            v = pr.globals_raw[o]
            if not v:
                continue
            ty = want[o]
            ref = self.gref(o)
            if ty == P.EV_STRING:
                if not pr.is_str(v):
                    die("global %d (%s): a string's slot with %d, not a string's offset" % (o, ref, v))
                strs.append("\t{%s, %s}," % (ref, self.c_str(pr.str(v))))
            elif ty == P.EV_FUNCTION:
                ints.append("\t{%s, %d}, // %s" % (ref, self.fmap_fn(v), pr.functions[v].name))
            elif ty == P.EV_FIELD:
                if v not in self.fmap:
                    die("global %d (%s): a field's slot with %d, not a field" % (o, ref, v))
                ints.append("\t{%s, %d}," % (ref, self.fmap[v]))
            elif ty in (P.EV_FLOAT, P.EV_VECTOR) and self.float_lit(v):
                floats.append("\t{%s, %s}," % (ref, self.float_lit(v)))
            else:
                ints.append("\t{%s, %d}, // (bits)" % (ref, v - (1 << 32) if v & 0x80000000 else v))
                nraw += 1
        self.initf, self.initi, self.inits = floats, ints, strs
        self.note("game_defs.cpp: %d definitions, initial values: %d floats, %d ints (%d raw bits), %d strings" % (
            len(rows), len(floats), len(ints), nraw, len(strs)))

    def global_def_name(self, d):
        """A global def's merged name, or None when its slot is Quake VR's member (or h2's, for h2p): its rows are
        there. The engine's section: a function `<prefix><name>`, the rest `h2_<name>`; the others `<prefix><name>`."""
        o = d.ofs
        if o < RESERVED:
            return None
        if o >= self.gsys_end:
            return self.prefix + d.name
        if self.gmap[o] < self.gbase or d.type == P.EV_VOID:
            return None  # (Quake VR's or h2's slot; end_sys_globals / end_sys_fields, markers)
        return (self.prefix if d.type == P.EV_FUNCTION else SHARED) + d.name

    # ---- writing ----
    def write_all(self):
        t = self.tree
        g = self.game_dir = os.path.join(t.game, self.camp)
        files = sorted(f for f in os.listdir(self.raw) if f.startswith("qc_") and f.endswith(".cpp") and
                       f != "qc_table.cpp")
        self.read_slots, self.qstr_slots, self.arrays = {}, set(), set()
        gtypes = {}
        # the member types (game_types.py's rule: a member typed by its definition rows) for the typing pass: the
        # tree's, and the block's by its own definition
        for n, (ty, ofs, arr) in t.gmembers.items():
            gtypes[n] = ty
        for name, ct, dims, o, d in self.gnew:
            gtypes[name] = def_ctype(d.type) if not dims and ct == "int" else ct
        self.gtype = gtypes
        ftypes = {n: ty for n, (ty, ofs, arr) in t.fmembers.items()}
        for name, ct, o, target, d in self.fnew:
            ftypes[name] = def_ctype(d.type) if ct == "int" else ct
        self.ftype = ftypes
        cw = [n for n, ct, dims, o in self.gm if n == "cycle_wrapped"]
        self.cycle_wrapped = self.gname[cw[0]] if cw else None
        outputs = {}
        for f in files:
            stem = re.sub(r"_hc$", "", f[3:-4])
            rel = "%s/%s_%s.cpp" % (self.camp, self.camp, stem)
            if "QCPP_H2_C" in read(os.path.join(self.raw, f)) and not self.cycle_wrapped:
                die("%s: a cycle state, and no cycle_wrapped global" % f)
            outputs[rel] = self.convert_file(f, rel)
        self.tables()
        # decls/<campaign>.h
        decl = []
        ns = None
        for line in self.funcs_text.split("\n")[1:]:
            if line.startswith("namespace "):
                ns = line.split()[1]
            m = re.match(r"^((?:[\w:]+ )+)(\w+) \(", line)
            if m and ns in ("qc", "qct"):
                line = line[:m.start(2)] + self.rename_fn(m.group(2), ns) + line[m.end(2):]
            decl.append(line)
        decls = ["// decls/%s.h -- %s's game functions (Tools/hexen2/h2_merge.py, campaign %s): each one's declaration "
                 "(qc::)" % (self.camp, self.campaign_title, self.camp),
                 "// and its table thunk's (qct::), as FTEQCC -cppout declared them (the parameters as the VM's ints)."]
        decls += decl
        # the files
        for rel, text in outputs.items():
            write(os.path.join(t.game, rel), text)
        write(os.path.join(t.game, "decls", self.camp + ".h"), "\n".join(decls))
        rt = os.path.join(t.game, "h2", "h2_rt.h")
        if not os.path.exists(rt):
            os.makedirs(os.path.dirname(rt), exist_ok=True)
            shutil.copyfile(os.path.join(HERE, "rt", "h2_rt.h"), rt)
        self.files = sorted(outputs)
        self.write_globals()
        self.write_fields()
        self.write_table()
        self.write_defs()
        self.write_glue()

    def struct_lines(self, start, end, members, what):
        """The struct lines of a block from start to end (exclusive): members [(ofs, type, name, dims, comment)] and
        padding named after its offset."""
        out, at = [], start
        for ofs, ty, name, dims, comment in sorted(members):
            if ofs < at:
                die("%s %s at %d overlaps the member before it" % (what, name, ofs))
            if ofs > at:
                out.append("\tint _%d[%d];" % (at, ofs - at))
            out.append("\t%s %s%s; // %d%s" % (ty, name, dims, ofs, comment))
            at = ofs + SIZE.get(ty, 1) * count(dims)
        if at > end:
            die("%s: past the block's end" % what)
        if at < end:
            out.append("\tint _%d[%d];" % (at, end - at))
        return out

    @staticmethod
    def shared_lines(names):
        """SHARED_MARK lines naming the shared engine names a campaign made, for the next campaign to reuse."""
        out, row = [], SHARED_MARK
        for n in names:
            if len(row) + 1 + len(n) > 118 and row != SHARED_MARK:
                out.append(row)
                row = SHARED_MARK
            row += " " + n
        return out + ([row] if row != SHARED_MARK else [])

    def insert_before_close(self, path, struct_name, lines):
        text = read(path)
        a = text.index("struct %s\n{" % struct_name)
        b = text.index("\n};", a)
        write(path, text[:b] + "\n" + "\n".join(lines) + text[b:])

    def member_types(self):
        """The block members' types as game_types.py gives them from the tables (written first)."""
        gt = self.tree.gtypes
        return gt.global_types(), gt.field_types()

    def write_globals(self):
        pr = self.progs
        gtyp = {}
        for row in self.defrows:
            m = re.match(r'\t\{"\w+", QG\((\w+)\), (ev_\w+)', row)
            if m:
                tnum = {"ev_string": 1, "ev_entity": 4, "ev_function": 6}.get(m.group(2), 0)
                if gtyp.get(m.group(1), 0) and gtyp[m.group(1)] != tnum:
                    tnum = 0
                gtyp[m.group(1)] = tnum
        members = []
        for name, ct, dims, o, d in self.gnew:
            ty = ct
            if ct == "int" and not dims:
                ty = {1: "game::Str", 4: "game::Ent", 6: "game::Fn"}.get(gtyp.get(name, 0), "int")
            if self.gtype.get(name) != ty:
                die("global %s: typed %s for the code, %s by its definitions" % (name, self.gtype.get(name), ty))
            members.append((self.gmap[o], ty, name, dims, ""))
        end = self.gbase + pr.numglobals - RESERVED
        lines = ["\t%s: its globals 28..%d at %d..%d (Hexen II's offset + %d)" % (
            self.mark, pr.numglobals - 1, self.gbase, end - 1, self.gdelta)]
        lines += self.struct_lines(self.gbase, end, members, "global")
        lines += self.shared_lines(self.shared_g_new)
        self.insert_before_close(self.tree.p_globals, "qglobals", lines)

    def write_fields(self):
        members = []
        ftyp = {}
        for d in self.progs.fielddefs[1:]:
            n = self.field_def_name(d)
            if n:
                ftyp[n] = d.type
        for name, ct, o, target, d in self.fnew:
            ty = ct if ct != "int" else {1: "game::Str", 4: "game::Ent", 6: "game::Fn"}.get(ftyp.get(name), "int")
            if self.ftype.get(name) != ty:
                die("field %s: typed %s for the code, %s by its definitions" % (name, self.ftype.get(name), ty))
            members.append((target, ty, name, "", " (Hexen II's %d)" % o))
        lines = ["\t%s: its fields at %d..%d" % (self.mark, self.tree.fsize, self.fend - 1)]
        lines += self.struct_lines(self.tree.fsize, self.fend, members, "field")
        lines += self.shared_lines(self.shared_f_new)
        self.insert_before_close(self.tree.p_fields, "qfields", lines)

    def write_table(self):
        pr, t = self.progs, self.tree
        frows = ["\t%s: its functions, %d.. (Hexen II's number + %d)" % (self.mark, self.fbase, self.fbase - 1)]
        for k, f in enumerate(pr.functions[1:], 1):
            if k in self.builtins:
                name, num = self.builtins[k]
                frows.append('\t{"%s", nullptr, 0}, // Hexen II #%d' % (name, num))
            else:
                thunk = self.trows[k][2]
                frows.append('\t{"%s%s", &qct::%s},' % (self.prefix, f.name, self.rename_fn(thunk, "qct")))
        fieldrows = ["\t%s: its fields" % self.mark]
        for d in pr.fielddefs[1:]:
            n = self.field_def_name(d)
            if n is None:
                continue
            fieldrows.append('\t{"%s", %d, %d},' % (n, self.fmap[d.ofs], d.type))
        text = read(t.p_table)
        # (one assert: the last campaign's count, which the earlier campaigns' numbers are below)
        text = re.sub(r'\nstatic_assert \(Q_COUNTOF \(qcpp_functions\) == \d+, "the function numbers of the Hexen II '
                      r'campaigns \(Tools/hexen2/h2_merge\.py\)"\);', "", text)
        a = text.index("static const QCppFunction qcpp_functions[] = {")
        b = text.index("\n};", a)
        n_after = self.fbase + len(pr.functions) - 1
        assert_line = ("static_assert (Q_COUNTOF (qcpp_functions) == %d, \"the function numbers of the Hexen II "
                       "campaigns (Tools/hexen2/h2_merge.py)\");" % n_after)
        text = text[:b] + "\n" + "\n".join(frows) + text[b:b + 3] + "\n" + assert_line + text[b + 3:]
        a = text.index("static const QCppField qcpp_fields[] = {")
        b = text.index("\n};", a)
        text = text[:b] + "\n" + "\n".join(fieldrows) + text[b:]
        write(t.p_table, text)
        self.note("game_table.cpp: %d function rows, %d field rows" % (len(frows) - 1, len(fieldrows) - 1))

    def write_defs(self):
        text = read(self.tree.p_defs)
        for anchor, rows in (("static const QCppDef globaldefs[] = {", self.defrows),
                             ("static const QCppInitF initfloats[] = {", self.initf),
                             ("static const QCppInitI initints[] = {", self.initi),
                             ("static const QCppInitS initstrings[] = {", self.inits)):
            a = text.index(anchor)
            b = text.index("\n};", a)
            text = text[:b] + "\n\t%s" % self.mark + ("\n" + "\n".join(rows) if rows else "") + text[b:]
        write(self.tree.p_defs, text)

    def write_glue(self):
        t = self.tree
        text = read(t.p_funcs)
        inc = '#include "decls/%s.h"' % self.camp
        lines = text.split("\n")
        incs = [i for i, l in enumerate(lines) if l.startswith('#include "decls/')]
        at = next((i for i in incs if lines[i] > inc), incs[-1] + 1)
        lines.insert(at, inc)
        write(t.p_funcs, "\n".join(lines))
        mods = read(t.p_modules).rstrip("\n").split("\n")
        mods.append("# Hexen II, campaign %s (Tools/hexen2/h2_merge.py)" % self.camp)
        row = "server authoritative"
        for f in self.files:
            item = " game/" + f[:-4]
            if len(row) + len(item) > 118:
                mods.append(row)
                row = "server authoritative"
            row += item
        mods.append(row)
        write(t.p_modules, "\n".join(mods) + "\n")

    def run(self):
        self.campaign_title = {"h2": "Hexen II", "h2p": "Portals of Praevus"}.get(self.camp, self.camp)
        self.check_fresh()
        self.map_globals()
        self.map_fields()
        self.map_functions()
        self.parse_funcs()
        self.write_all()
        for k in sorted(self.stats):
            self.note("%s: %d" % (k, self.stats[k]))
        self.note("files: %d in Quake/game/%s, decls/%s.h, h2/h2_rt.h" % (len(self.files), self.camp, self.camp))
        return self.report


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--tree", required=True)
    ap.add_argument("--raw", required=True)
    ap.add_argument("--progs", required=True)
    ap.add_argument("--campaign", required=True, choices=["h2", "h2p"])
    ap.add_argument("--keys")
    ap.add_argument("--report")
    a = ap.parse_args()
    try:
        report = Merge(a).run()
    except MergeError as e:
        print("h2_merge: FAILED: %s" % e)
        return 1
    text = "\n".join("h2_merge: %s: %s" % (a.campaign, r) for r in report)
    print(text)
    if a.report:
        write(a.report, text + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
