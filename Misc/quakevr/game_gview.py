"""game_gview.py -- each game file's view of the globals (gview/<file>.h; BUILD_SPEED.md, "globsplit").

    python Misc/quakevr/game_gview.py               # point new files at their views; write game_gview_check.cpp
    python Misc/quakevr/game_gview.py --check       # what of that is missing, written nowhere (qvr_checks game_gview)
    python Misc/quakevr/game_gview.py --out <dir>   # the build's step (vr.cmake): the views into <dir>/gview

game_globals.h's qglobals is the VM's globals block as one struct: ~5,000 members (35,500 when the views were made: ~60 ms of every game compile's
frontend). A game file names a few dozen of them (median 38), so it includes a view instead: a struct of only the
globals it names, each at its offset in qglobals (padding between), with the same names and types, so `G->name`
reads the same memory as before. game_rt.h's QCPP_ENTERF / QCPP_VM type G as QG_VIEW, which each view #defines to
itself (outside its include guard: in a unity group each member's include re-points it before the member's code).
A view also gives the numbers its file names: `fnum::name` (or QCPP_FN (name)), a function's in game_table.cpp;
`fld::name`, a field's offset (game_fields.h; `name_x`, `_y`, `_z`: a vector's parts); `g::name`, a global's
(game_globals.h; parm0-parm7: OFS_PARM0...). One the file defines itself in such a namespace is left to it.
And it declares the settings its file reads, so none is declared by hand: `qvr::vr_x`, a cvar of vr_cvars.inc or a tuning
constant of vr_tunables.inc, and an engine's, `::skill.value`. A name that is no setting doesn't compile (or link).
It also makes the engine's definitions of the globals and fields from the headers' members (definitions (), the .inc files
game_defs.cpp and game_table.cpp include): name, offset, type and, for a global, whether saves keep it. A member's
remark, after its offset (`float TRUE_; // 617, no definition`), says what its type doesn't: REMARK.
The build makes the views (<build>/gameviews, on the include path) before the game compiles, one for every game file but
those that keep the whole struct; a view whose text stays isn't written, so its file isn't compiled again.

A file gets a view when it includes it ("gview/<path>.h") or when it includes game_globals.h without naming
qglobals in its code (a new file: this rewrites that include). What it names: `G->x`, `QG_VIEW::x`, and `g.x` /
`glob<QG_VIEW> ().x` (game::glob, game_ent.h) for the x that are globals. The few files that need the whole layout
name qglobals and keep game_globals.h (game_defs.cpp's globals table).

Why a view's members sit at qglobals' offsets: layout() checks that each qglobals member's offset comment is the sum of
the sizes before it (a type's size in ints: SIZE, else 1), and every view is written from the same model (an int array
for each gap, then the member with qglobals' own type text; --check: no view differs from that). What only the compiler
knows is checked in Quake/game/game_gview_check.cpp (bs3game; was one static_assert per view member, 42,000, 1.4 s of
every build): each member type's sizeof is its model size and its alignment divides 4 (so no padding anywhere), and
sizeof (qglobals) is the model's total (no member the model missed)."""
import hashlib
import os
import re
import sys

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
GAME = os.path.join(TREE, "Quake", "game")
sys.path.insert(0, os.path.join(TREE, "Misc", "quakevr", "includes"))
import gen_cvar_areas  # noqa: E402
import gen_tunable_areas  # noqa: E402

VIEWS = os.path.join(GAME, "gview")  # (where they were kept: none may stay there, a file would find it first)
CHECK = os.path.join(GAME, "game_gview_check.cpp")

# (any spacing: the game files are clang-formatted; an #include indented inside an #if is still one)
MEMBER = re.compile(r"^[ \t]+(\S+)[ \t]+([A-Za-z_]\w*)[ \t]*((?:\[[ \t]*\d+[ \t]*\])*)[ \t]*;(?:[ \t]*//[ \t]*(\d+)?(.*))?")
REMARK = re.compile(r"(?:,| )? ?(no definition|not saved|saved)\b(?:,? as (ev_\w+))?")  # (what follows the offset)
PAD = re.compile(r"^_(\d+)$")  # padding (`int _28[3];`, a free slot `int _1696;`): named after its offset
SIZE = {"glm::vec3": 3}
GLOBALS_INC = re.compile(r'^([ \t]*#[ \t]*)include[ \t]*"game_globals\.h"[^\n]*$', re.M)
VIEW_INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"gview/([A-Za-z0-9_/]+)\.h"', re.M)
USES = [re.compile(r"\bG->([A-Za-z_]\w*)"), re.compile(r"\bQG_VIEW::([A-Za-z_]\w*)"),
        re.compile(r"\bglob<QG_VIEW>\s*\(\s*\)\s*\.([A-Za-z_]\w*)"),
        re.compile(r"\(\s*QG_VIEW\s*\*\s*\)\s*[\w>-]*\s*\)\s*->\s*([A-Za-z_]\w*)")]
GLOB_LOCAL = re.compile(r"\bg\.([A-Za-z_]\w*)")  # `QG_VIEW &g = game::glob<QG_VIEW> ();` (only where glob is called)
COMMENT = re.compile(r'"(?:\\.|[^"\\\n])*"|//[^\n]*|/\*.*?\*/', re.S)  # (a text goes too: one can hold "//")
NAMES_GLOBALS = re.compile(r"\bG->|\bQG_VIEW\b|\bQCPP_FN \(|\bfnum::")
GAME_INC = re.compile(r'^([ \t]*#[ \t]*)include[ \t]*"(?:game_[a-z]+\.h|decls/[A-Za-z0-9_]+\.h)"[^\n]*$', re.M)
GLOB_CALL = r"\bgame::glob\s*\(\s*\)"


def read(p):
    return open(p, encoding="utf-8", errors="replace").read()


def count(arr):
    """The elements of a member's dimensions (`[4][12]`: 48; none: 1)."""
    n = 1
    for d in re.findall(r"\d+", arr):
        n *= int(d)
    return n


def walk(header):
    """[(type, name, dimensions as written, offset, remark)] of a header's members, paddings too: the offsets are the
    sums of the sizes, and each comment that has one must say the same."""
    out, at = [], 0
    for n, line in enumerate(read(os.path.join(GAME, header)).split("\n"), 1):
        m = MEMBER.match(line)
        if not m:
            if re.match(r"\t[A-Za-z_]", line):
                sys.exit("game_gview.py: %s:%d: not a member's line: %s" % (header, n, line.strip()[:100]))
            continue
        t, name, arr = m.group(1), m.group(2), m.group(3)
        pad = PAD.match(name)
        ofs = int(pad.group(1)) if pad else int(m.group(4)) if m.group(4) else at
        if ofs != at:
            sys.exit("game_gview.py: %s:%d: %s at %d, its comment says %d" % (header, n, name, at, ofs))
        out.append((t, name, arr, at, m.group(5) or ""))
        at += SIZE.get(t, 1) * count(arr)
    return out


def layout():
    """qglobals' members: {name: (type, offset, dimensions as written)}."""
    all_ = walk("game_globals.h")
    TYPES.update(m[0] for m in all_)
    TOTAL[0] = all_[-1][3] + SIZE.get(all_[-1][0], 1) * count(all_[-1][2])
    return {name: (t, at, arr) for t, name, arr, at, _ in all_ if not PAD.match(name)}


TYPES, TOTAL = set(), [0]  # layout()'s member types and qglobals' size in ints, for game_gview_check.cpp


def game_files():
    out = []
    for dp, dn, fs in os.walk(GAME):
        dn[:] = sorted(d for d in dn if d not in ("gview", "decls"))
        for f in sorted(fs):
            p = os.path.join(dp, f)
            if f.endswith(".cpp") and p != CHECK:
                out.append(os.path.relpath(p, GAME).replace("\\", "/"))
    return sorted(out, key=str.lower)


def ident(rel):
    return "qgv_" + re.sub(r"[^A-Za-z0-9]", "_", rel[:-4])


def names_used(text, members):
    used = set()
    for r in USES:
        used.update(r.findall(text))
    if "glob<QG_VIEW>" in text:
        used.update(GLOB_LOCAL.findall(text))
    return sorted((n for n in used if n in members), key=lambda n: members[n][1])


FN_ROW = re.compile(r'\t(?:QVR_TEST_FN ?\(|\{)(?:"([^"]*)"|nullptr)\s*,')  # a function's row (its number: which one it is)
NUMBER_USE = re.compile(r"\b(fnum|fld|g)::(\w+)|\b(?:QCPP_)?FN \((\w+)\)")
NUMBER_OWN = re.compile(r"^namespace (fnum|fld|g)\n\{\n(.*?)^\}", re.S | re.M)


def offsets(header):
    """A struct's members' offsets by name, a vector's parts too."""
    out = {}
    for t, name, arr, at, _ in walk(header):
        out[name] = at
        if t == "glm::vec3" and not arr:
            out.update((name + "_" + c, at + k) for k, c in enumerate("xyz"))
    return out


EV = {"float": "ev_float", "glm::vec3": "ev_vector", "game::Str": "ev_string",
      "game::Ent": "ev_entity", "game::Fn": "ev_function"}


def elements(name, arr):
    """A member's elements' names: `x`, or `x[0]`... (`x[0][0]`...)."""
    out = [name]
    for d in re.findall(r"\d+", arr):
        out = ["%s[%d]" % (n, i) for n in out for i in range(int(d))]
    return out


def definitions(header):
    """[(name, offset, ev_ type, saved)] of a header's members, as the engine sees them.

    game_globals.h: a member is saved. Not so an int (a field's offset, a function's number) or a game::Fn: no
    definition. REMARK: `no definition` (a constant), `not saved`, `saved` (a function), `saved as ev_entity` (an
    int[] of entities).
    game_fields.h: each member, and a vector's parts (`origin_x`); `name_2_` is the element `name[2]`."""
    out, glob = [], header == "game_globals.h"
    for t, name, arr, at, rest in walk(header):
        if PAD.match(name):
            continue
        m = REMARK.match(rest)
        remark, ev = (m.group(1), m.group(2) or EV.get(t)) if m else (None, EV.get(t))
        if glob:
            if remark == "no definition" or (not remark and t in ("int", "game::Fn")):
                continue
            if not ev:
                sys.exit("game_gview.py: %s: %s: which type (`, saved as ev_entity`)?" % (header, name))
            out += [(n, at + k * SIZE.get(t, 1), ev, remark != "not saved") for k, n in enumerate(elements(name, arr))]
            continue
        if not ev or arr or remark:
            sys.exit("game_gview.py: %s: %s: a field is one float, vec3, Str, Ent or Fn, without a remark" % (header, name))
        name = re.sub(r"_(\d+)_$", r"[\1]", name)
        out.append((name, at, ev, False))
        if t == "glm::vec3" and "[" not in name:
            out += [(name + "_" + c, at + k, "ev_float", False) for k, c in enumerate("xyz")]
    return out


def field_offsets():
    """[(global's offset, field's offset)]: an int member named as a field holds the field's offset (a vector's: three)."""
    fields = {n: (at, ev) for n, at, ev, _ in definitions("game_fields.h")}
    members, out = layout(), {}
    taken = {at for _, at, _ in members.values()}
    for name, (t, at, arr) in members.items():
        names = elements(name, arr)
        if t != "int" or names[0] not in fields:
            continue
        for k, n in enumerate(names):
            f, ev = fields[n]
            size = 3 if ev == "ev_vector" else 1
            for i in range(size):
                if not i or at + k * size + i not in taken:
                    out[at + k * size + i] = f + i
    return sorted(out.items())


def initial_values():
    """game_defs.cpp's rows: {"floats"/"ints"/"strings": {offset: the value as written}}."""
    members, out = layout(), {}
    for kind, body in re.findall(r"static const QCppInit\w init(\w+)\[\] = \{\n(.*?)\n\};", read(os.path.join(GAME, "game_defs.cpp")), re.S):
        vals = out[kind] = {}
        for line in body.split("\n"):
            m = re.match(r"\t\{(?:QG \((\w+)\)(?: \+ (\d+))?|(\d+)), \{(.*)\}\},", line)
            if m:
                at = members[m.group(1)][1] + int(m.group(2) or 0) if m.group(1) else int(m.group(3))
                for k, v in enumerate(re.findall(r'"(?:[^"\\]|\\.)*"|[^,\s][^,]*', m.group(4))):
                    vals[at + k] = v
    return out


def table_texts(rows, groups):
    """The build's tables: {file: text}."""
    head = "// Generated by Misc/quakevr/game_gview.py before each build.\n"
    global_defs = ['\t{"%s", %d, %s%s},\n' % (n, at, ev, " | QSAVE" if s else "") for n, at, ev, s in definitions("game_globals.h")]
    return {"game_globaldefs.inc": head + "".join(global_defs),
            "game_fielddefs.inc": head + "".join('\t{"%s", %d, %s},\n' % d[:3] for d in definitions("game_fields.h")),
            "game_framerows.inc": head + frame_text(rows, groups),
            "game_fieldofs.inc": head + "".join("\t{%d, {%d}},\n" % e for e in field_offsets())}


FRAME_RUN = re.compile(r"\tQCPP_FRAMES \((\w+), (\w+), (\d+)\),")  # (a file's table, the first function, how many)


def frame_tables():
    """{table: [its functions, in its order]}: each file's `game::Frame frames_x[]`, by its FrameTable's name (x_frames)."""
    out = {}
    for rel in game_files():
        text = read(os.path.join(GAME, rel))
        for m in re.finditer(r"^extern const game::FrameTable (\w+)_frames\s*\{\s*(\w+),", text, re.M):
            rows = text.split("game::Frame %s[]" % m.group(2), 1)[1].split("\n};", 1)[0]
            out[m.group(1)] = re.findall(r"^\t\{fnum::(\w+),", rows, re.M)
    return out


DECL_RUN = re.compile(r"\t(QCPP_FUNCTIONS|QCPP_TESTS) \((\w+), (\w+), (\w+)\),")
DECL = re.compile(r"^[\w:<>]+[ \t]+(\w+)\s*\(([^;{}]*)\)\s*;", re.M)


def declaration_rows(game, group, headers):
    """Registrations in qc declaration order. The first parameter named self comes from the VM."""
    kind, header, first, last = group
    path = os.path.join(game, "decls", header + ".h")
    if path not in headers:
        body = re.search(r"\bnamespace\s+qc\s*\{(.*?)^\}[ \t]*$", code_of(read(path)), re.M | re.S)
        if not body:
            sys.exit("game_gview.py: no qc declarations in " + path)
        headers[path] = DECL.findall(body[1])
    rows = []
    for name, params in headers[path]:
        if not rows and name != first:
            continue
        entry = "entrySelf" if re.match(r"\s*game::Ent\s+self\s*(?:,|$)", params) else "entry"
        if kind == "QCPP_TESTS":
            rows.append('\tQVR_TEST_FN("%s", game::%s<qc::%s>),' % (name, entry, name))
        else:
            rows.append('\t{"%s", &game::%s<qc::%s>},' % (name, entry, name))
        if name == last:
            return rows
    sys.exit("game_gview.py: missing range %s through %s in %s" % (first, last, path))


def table_lines(game=GAME, groups=None):
    """Expand ordinary and test registrations for both the C++ table and its source readers."""
    headers = {}
    table = read(os.path.join(game, "game_table.cpp")).split("qcpp_functions[]", 1)[1].split("\n};", 1)[0]
    for line in table.split("\n")[1:]:
        group = DECL_RUN.fullmatch(line)
        if group:
            rows = declaration_rows(game, group.groups(), headers)
            macro = f"{group[1]}_{group[3]}"
        elif empty := re.fullmatch(r"\tQCPP_UNUSED \((\d+)\),", line):
            rows = ['\t{"", nullptr, 0},'] * int(empty[1])
            macro = "QCPP_UNUSED_" + empty[1]
        else:
            yield line
            continue
        if groups is not None:
            groups[macro] = "#define %s \\\n%s\n" % (macro, " \\\n".join(rows)[:-1])
        yield from rows


def check_registration(rows):
    # Reordering a header or renaming a parameter must not silently change a VM slot.
    # Pin names, test membership and the implicit self argument, not C++ implementation details.
    abi = [f"{name} {int('QVR_TEST_FN' in line)} {int('::entrySelf<' in line)}" for name, line, _ in rows[:25229]]
    digest = hashlib.sha256("\n".join(abi).encode()).hexdigest()
    if digest != "b3062660bf13f4ce3e1229b159bdab8b0b00136c8f42e3603550677ed1aa84c7":
        sys.exit("game_gview.py: a converted function changed number, name, test status or implicit self. "
                 "Check declaration order inside QCPP_FUNCTIONS and QCPP_TESTS. Append new functions to qcpp_functions.")


def function_rows(groups=None):
    """[(name, expanded registration, frame table or None)] by VM function number."""
    frames, out, seen = frame_tables(), [], set()
    for line in table_lines(groups=groups):
        if not line.strip() or line.lstrip().startswith("//"):
            continue
        run = FRAME_RUN.match(line)
        if run:
            file, first, n = run.group(1), run.group(2), int(run.group(3))
            rows = frames.get(file, [])
            at = rows.index(first) if first in rows else len(rows)
            if at + n > len(rows):
                sys.exit("game_gview.py: game_table.cpp: %s: the table of %s_frames has no %d rows from %s on" % (line.strip(), file, n, first))
            out += [(name, line, file) for name in rows[at:at + n]]
            continue
        m = FN_ROW.match(line)
        if not m:
            sys.exit("game_gview.py: game_table.cpp: not a function's row: " + line[:120])
        out.append((m.group(1) or "", line, None))
    for name, _, file in out:
        if name and name in seen:
            sys.exit("game_gview.py: game_table.cpp has two functions named " + name)
        seen.add(name)
    for file, rows in frames.items():
        odd = [n for n in rows if n not in seen]
        if odd:
            sys.exit("game_gview.py: %s_frames: %s: no QCPP_FRAMES line in game_table.cpp covers it (add one at the end)" % (file, ", ".join(odd[:6])))
    check_registration(out)
    return out


def frame_text(rows, groups):
    """The frame tables' declarations and one macro per registration group."""
    runs = {}
    for name, line, file in rows:
        if file:
            runs.setdefault(FRAME_RUN.match(line).groups()[:2], []).append(name)
    files = sorted({f for f, _ in runs})
    return ("namespace qc\n{\nextern const game::FrameTable " + ",\n\t".join(f + "_frames" for f in files) + ";\n} // namespace qc\n"
            + "".join("#define QCPP_FRAMES_%s \\\n\t%s\n" % (first, ", \\\n\t".join('{"%s", &qct::frameStep, qc::%s_frames}' % (n, f) for n in names))
                      for (f, first), names in runs.items()) + "".join(groups.values()))


def numbers(rows=None):
    """{namespace: {name: number}}: what a view can give of fnum::, fld:: and g::."""
    if rows is None:
        rows = function_rows()
    fns = {name: n for n, (name, _, _) in enumerate(rows) if name}
    at = offsets("game_globals.h")
    at.update(("parm%d" % k, 4 + 3 * k) for k in range(8))
    return {"fnum": fns, "fld": offsets("game_fields.h"), "g": at}


def numbers_used(text, known):
    """[(namespace, [(name, number)])] of the numbers a file names and doesn't define."""
    used = {(m.group(1) or "fnum", m.group(2) or m.group(3)) for m in NUMBER_USE.finditer(code_of(text))}
    for m in NUMBER_OWN.finditer(text):
        used -= {(m.group(1), n) for n in re.findall(r"\bconstexpr int (\w+) =", m.group(2))}
    return [(ns, sorted(((n, known[ns][n]) for s, n in used if s == ns and n in known[ns]), key=lambda e: e[1]))
            for ns in ("fnum", "fld", "g")]


SETTING_USE = re.compile(r"\bqvr::(vr_\w+)|(?<![\w>])::([a-z]\w*)\.value\b")


def settings():
    """{a setting's name: its type, or a tuning constant's area header}."""
    prefs = gen_cvar_areas.pref_names()
    out = {n: "PrefCvar" if n in prefs else "cvar_t" for n in gen_cvar_areas.cvar_names()}
    out.update((n, h) for h, entries in gen_tunable_areas.areas().items() for n, _ in entries)
    return out


def settings_text(text, known):
    """The declarations of the settings a file reads. A tuning constant is a variable in a development build and its
    default in a release, which the area's header has."""
    uses = SETTING_USE.findall(code_of(text))
    ours = sorted({n for n, _ in uses if n in known})
    engine = sorted({n for _, n in uses if n})
    tuned = [n for n in ours if known[n].endswith(".hpp")]
    out = ["extern \"C\" cvar_t %s;" % n for n in engine]
    if tuned:
        out += ["#ifdef QVR_RELEASE"] + ['#include "vr/tunables/%s"' % h for h in sorted({known[n] for n in tuned})] + ["#endif"]
    if ours:
        out += ["namespace qvr", "{"] + ["extern %s %s;" % (known[n], n) for n in ours if n not in tuned]
        if tuned:
            out += ["#ifndef QVR_RELEASE"] + ["extern Tunable %s;" % n for n in tuned] + ["#endif"]
        out += ["} // namespace qvr"]
    return out + [""] if out else out


def view_text(rel, used, members, nums=(), declared=()):
    name = ident(rel)
    guard = name.upper() + "_H"
    out = ["// gview/%s.h -- the globals %s names, each at its offset in qglobals (game_globals.h), as G->name; the numbers and settings it names."
           % (rel[:-4], os.path.basename(rel)),
           "// Generated by Misc/quakevr/game_gview.py before each build.",
           "#ifndef " + guard, "#define " + guard, "", '#include "game_types.h"', "", "struct " + name, "{"]
    at = 0
    for n in used:
        t, ofs, arr = members[n]
        if ofs > at:
            out.append("\tint _%d[%d];" % (at, ofs - at))
        out.append("\t%s %s%s; // %d" % (t, n, arr, ofs))
        at = ofs + SIZE.get(t, 1) * count(arr)
    out += ["};", ""]
    for ns, names in nums:
        if names:
            out += ["namespace", "{", "namespace " + ns, "{"]
            out += ["constexpr int %s = %d;" % e for e in names]
            out += ["} // namespace " + ns, "} // namespace", ""]
    out += declared
    out += ["#endif", "#undef QG_VIEW", "#define QG_VIEW " + name, ""]
    return "\n".join(out)


def check_text():
    """What only the compiler knows of the views' layout model (the module's docstring): each qglobals member type is
    its model size with an alignment dividing an int's, and qglobals is the model's size. With layout()'s offset check
    and the views written from the same model, every view member sits at qglobals' offset with qglobals' type."""
    out = ["// game_gview_check.cpp -- the gview layout model (Misc/quakevr/game_gview.py's docstring): every view's member",
           "// at qglobals' offset with qglobals' type (game_globals.h and the build's gview/*.h; BUILD_SPEED.md, \"globsplit\").",
           "// Generated by Misc/quakevr/game_gview.py.",
           '#include "game_rt.h"', '#include "game_globals.h"', '#include "game_ent.h"',
           '#include "Zancle/Trait/IsSame.hpp"', "",
           "#include <stddef.h>", "",
           "#define QGV_TYPE(t, n) static_assert (sizeof (t) == (n) * sizeof (int) && sizeof (int) % alignof (t) == 0, #t)",
           "static_assert (sizeof (int) == 4, \"int\");"]
    out += ["QGV_TYPE (%s, %d);" % (t, SIZE.get(t, 1)) for t in sorted(TYPES)]
    out += ["static_assert (sizeof (qglobals) == %d * sizeof (int), \"qglobals: a member the model missed\");" % TOTAL[0],
            "", "// game_ent.h's view for game::self () / other ()"]
    out += ["static_assert (offsetof (game::SelfOther, %s) == offsetof (qglobals, %s) && ZA_IS_SAME (decltype "
            "(game::SelfOther::%s), decltype (qglobals::%s)), \"SelfOther::%s\");" % (m, m, m, m, m)
            for m in ("self", "other")]
    return "\n".join(out) + "\n"


def code_of(text):
    return COMMENT.sub(" ", text)


# the files that need qglobals' whole layout (and name it): the rest read the globals through their view
WHOLE = {"game_defs.cpp"}


def to_view(text):
    """qglobals -> QG_VIEW and game::glob () -> game::glob<QG_VIEW> () in a file's code (not its // comments)."""
    out = []
    for line in text.split("\n"):
        code, sep, comment = line.partition("//")
        code = re.sub(GLOB_CALL, "game::glob<QG_VIEW> ()", re.sub(r"\bqglobals\b", "QG_VIEW", code))
        out.append(code + sep + comment)
    return "\n".join(out)


def write_views(out):
    """The build's step: every game file's view, a file only when its text changes."""
    if os.path.isdir(VIEWS):
        sys.exit("game_gview.py: Quake/game/gview is an older branch's: the build makes the views now. Delete the folder.")
    groups = {}
    rows = function_rows(groups)
    members, known, tunings, idents, wrote, n = layout(), numbers(rows), settings(), {}, 0, 0
    files = {os.path.join(out, f): t for f, t in table_texts(rows, groups).items()}
    for rel in game_files():
        name = ident(rel)
        if name in idents:
            sys.exit("game_gview.py: %s and %s have the same view name %s" % (idents[name], rel, name))
        idents[name] = rel
        text = read(os.path.join(GAME, rel))
        used = names_used(text, members)
        n += len(used)
        want = view_text(rel, used, members, numbers_used(text, known), settings_text(text, tunings))
        if rel in WHOLE:  # (the numbers only: it names qglobals)
            want = re.sub(r"struct \w+\n\{.*?\};\n", "", want, flags=re.S).split("#undef QG_VIEW")[0]
        files[os.path.join(out, "gview", rel[:-4] + ".h")] = want
    for vp, want in files.items():
        if not os.path.exists(vp) or read(vp) != want:
            os.makedirs(os.path.dirname(vp), exist_ok=True)
            with open(vp, "w", encoding="utf-8", newline="\n") as f:
                f.write(want)
            wrote += 1
    print("game_gview: %d views, %d members (qglobals %d), %d written" % (len(idents), n, len(members), wrote))
    return 0


def main():
    if sys.argv[1:2] == ["--out"]:
        return write_views(sys.argv[2])
    check = "--check" in sys.argv[1:]
    if check:
        function_rows()
    layout()
    problems, writes, n = [], {}, 0
    if os.path.isdir(VIEWS):
        problems.append("Quake/game/gview is an older branch's: the build makes the views now. Delete the folder")
    for rel in game_files():
        p = os.path.join(GAME, rel)
        text = read(p)
        m = VIEW_INC.search(text)
        has_globals = GLOBALS_INC.search(text)
        full = re.search(r"\bqglobals\b|" + GLOB_CALL, code_of(text))
        if full and rel not in WHOLE:
            # code written before the views (a branch merged since): the whole struct's names -> the file's view
            text = to_view(text)
            writes[p] = text
            problems.append("%s names qglobals / game::glob (): QG_VIEW / game::glob<QG_VIEW> () now" % rel)
            full = None
        if m:
            if m.group(1) != rel[:-4]:
                problems.append("%s includes gview/%s.h, not its own view gview/%s.h" % (rel, m.group(1), rel[:-4]))
                continue
        elif has_globals and not full:
            # a new file (or one converted from QuakeC): its view instead of the whole struct
            writes[p] = GLOBALS_INC.sub(lambda g: g.group(1) + 'include "gview/%s.h"' % rel[:-4], text, count=1)
            problems.append("%s includes game_globals.h: its view gview/%s.h instead" % (rel, rel[:-4]))
        elif not has_globals and NAMES_GLOBALS.search(code_of(text)):
            # it had the whole struct through another header (game_ent.h before the views): its view after the
            # last game header it includes
            last = list(GAME_INC.finditer(text))
            if not last:
                problems.append("%s names globals but includes no game header" % rel)
                continue
            at = last[-1].end()
            writes[p] = text[:at] + '\n%sinclude "gview/%s.h"' % (last[-1].group(1), rel[:-4]) + text[at:]
            problems.append("%s names globals without its view gview/%s.h: included" % (rel, rel[:-4]))
        else:
            continue
        n += 1
    want = check_text()
    if not os.path.exists(CHECK) or read(CHECK) != want:
        writes[CHECK] = want
        problems.append("game_gview_check.cpp is stale")
    if check:
        for t in problems[:20]:
            print("game_gview: " + t)
        print("game_gview: %d files with a view, %s" % (n, "%d to mend (python Misc/quakevr/game_gview.py)" % len(problems) if problems else "all right"))
        return 1 if problems else 0
    for p, t in writes.items():
        with open(p, "w", encoding="utf-8", newline="\n") as f:
            f.write(t)
    print("game_gview: %d files with a view, %d files written" % (n, len(writes)))
    return 0

if __name__ == "__main__":
    sys.exit(main())
