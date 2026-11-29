#!/usr/bin/env python3
"""qc_switch.py <tree> [--apply] [--release-cpp DIR] -- step 3 of the conversion (QC_TO_CPP.md sections 6-9): the
source switch. The generated C++ (build/qccpp, the files its qc_sources.txt lists: the folder also holds stale files
of older generator runs) becomes the game's source under Quake/game/, one .cpp per former QuakeC file:

  - the units of one .qc (FTEQCC starts a new unit after each #include inside a file) are joined: their anonymous
    namespaces' constants (g::, fld::, qb::) merged (a name with two values is an error), the qc:: and qct:: bodies
    concatenated in order; QC/<path>.qc -> Quake/game/<path>.cpp.
  - the release flavour (QVR_NO_TESTS: the tests not built in, as `fteqcc -DQVR_NO_TESTS` did): a test file
    (*_test.qc, or a file whose code is wholly inside `#ifdef QVR_TESTS`) is wrapped whole in `#ifdef QVR_TESTS`; a
    test-only function of a game file (in the tests flavour's table, not in the release flavour's: --release-cpp, the
    `fteqcc -DQVR_NO_TESTS -cppout` output) has its definition and its table thunk wrapped; the function table names
    them through QVR_TEST_FN (nullptr in a release). The guards inside function bodies (calls into the tests) are
    done by hand after this (the build of the release flavour finds any left).
  - qc_funcs.h, qc_globals.h, qc_fields.h, qc_table.cpp, qc_image.cpp -> game_funcs.h, game_globals.h,
    game_fields.h, game_table.cpp, game_image.cpp (its flavour string from QVR_NO_TESTS); Quake/vr/qccpp/qccpp_rt.h ->
    Quake/game/game_rt.h and QC/test_numbers.txt -> Quake/game/test_numbers.txt (git mv).
Without --apply it prints the plan. Ends with "qc_switch: N files written (M test files, K test-only functions)".
"""
import collections
import os
import re
import subprocess
import sys

HEADS = {"qc_funcs.h": "game_funcs.h", "qc_globals.h": "game_globals.h", "qc_fields.h": "game_fields.h"}
INCLUDES = ('#include "game_rt.h"\n#include "game_funcs.h"\n#include "game_globals.h"\n#include "game_fields.h"\n')
GUARD = "#ifdef QVR_TESTS"


def git(tree, *args):
    return subprocess.run(["git", "-C", tree] + list(args), capture_output=True, text=True)


def table(path):
    """{table name: C++ thunk name} of a generated qc_table.cpp"""
    out = {}
    for l in open(path, encoding="utf-8"):
        m = re.match(r'\t\{"([^"]+)", &qct::(\w+)\},', l)
        if m:
            out[m.group(1)] = m.group(2)
    return out


def is_test_file(qcpath):
    if qcpath.endswith("_test.qc"):
        return True
    code = [l.strip() for l in open(qcpath, encoding="utf-8", errors="replace")]
    code = [l for l in code if l and not l.startswith("//")]
    return bool(code) and code[0] == GUARD and code[-1].startswith("#endif")


def parse_unit(path):
    """(constants {ns: {name: line}}, qc body lines, qct body lines) of one generated unit"""
    lines = open(path, encoding="utf-8").read().split("\n")
    consts = collections.OrderedDict()
    qc, qct = [], []
    i, n = 0, len(lines)
    while i < n and lines[i] != "namespace":
        i += 1
    i += 2  # "namespace" "{"
    ns = None
    while i < n and lines[i] != "} // namespace":
        l = lines[i]
        m = re.match(r"^namespace (\w+)$", l)
        if m:
            ns = m.group(1)
            consts.setdefault(ns, collections.OrderedDict())
        else:
            c = re.match(r"^constexpr int (\w+) = (-?\d+);$", l)
            if c:
                consts[ns][c.group(1)] = l
            elif l not in ("{", "") and not l.startswith("} // namespace"):
                raise SystemExit(f"qc_switch: FAIL ({path}:{i + 1}: unexpected line in the constants: {l!r})")
        i += 1
    i += 1
    cur = None
    for l in lines[i:]:
        if l == "namespace qc":
            cur = qc
            continue
        if l == "namespace qct":
            cur = qct
            continue
        if l in ("} // namespace qc", "} // namespace qct"):
            cur = None
            continue
        if cur is None:
            if l.strip() and not l.startswith("// The function table's entries") and l != "{":
                raise SystemExit(f"qc_switch: FAIL ({path}: a line outside the namespaces: {l!r})")
            continue
        if l == "{" and not cur:
            continue  # the namespace's own brace
        cur.append(l)
    return consts, qc, qct


def guard_functions(body, names, thunks):
    """body lines with each function named in names wrapped in #ifdef QVR_TESTS; returns (lines, count).
    thunks: the body is qct's (a function starts at its signature) rather than qc's (at its `// x.qc:N` line)."""
    out, i, count = [], 0, 0
    while i < len(body):
        l = body[i]
        start = None
        if thunks:
            m = re.match(r"^void (\w+) \(\)$", l)
            if m and m.group(1) in names:
                start = i
        else:
            if re.match(r"^// \S+\.qc:\d+$", l) and i + 1 < len(body):
                m = re.match(r"^[\w:<>\s\*]+?\b(\w+) \(", body[i + 1])
                if m and m.group(1) in names:
                    start = i
        if start is None:
            out.append(l)
            i += 1
            continue
        j = i
        while body[j] != "}":
            j += 1
        out.append(GUARD)
        out.extend(body[i:j + 1])
        out.append("#endif")
        count += 1
        i = j + 1
    return out, count


QUAKED_ANY = re.compile(r"/\*(cu:|dw:)?QUAKED\s+([A-Za-z_]\w*).*?\*/", re.S)


def inject_quaked(tree, units, written):
    """The entities' /*QUAKED ...*/ comments (and Copper's /*cu:QUAKED, Dwell's /*dw:QUAKED: TrenchBroom's
    descriptions, fgdgen.py's input) copied from the QuakeC above their spawn function's C++ (the generated C++ has
    only the statements' lines). One without its function goes at the end of its own file's C++."""
    where = {}  # function name -> (index in written, line index of its `// x.qc:N` line)
    lines = [t.split("\n") for _, t in written]
    for k, ls in enumerate(lines):
        for i in range(len(ls) - 1):
            if re.match(r"^// \S+\.qc:\d+$", ls[i]):
                m = re.match(r"^void (\w+) \(\)$", ls[i + 1])
                if m and m.group(1) not in where:
                    where[m.group(1)] = (k, i)
    index = {os.path.normcase(os.path.abspath(d)): k for k, (d, _) in enumerate(written)}
    inserts = {}  # k -> [(line index, block lines)]
    n = 0
    for qcp in units:
        raw = open(os.path.join(tree, "QC", qcp + ".qc"), encoding="latin1").read()
        own = index[os.path.normcase(os.path.abspath(os.path.join(tree, "Quake", "game", qcp + ".cpp")))]
        for m in QUAKED_ANY.finditer(raw):
            pre, name = m.group(1), m.group(2)
            fn = ({"cu:": "cu_", "dw:": "dw_"}.get(pre, "") + name) if pre else name
            if fn not in where and pre:
                fn = name
            block = m.group(0).replace("\r", "").split("\n")
            k, i = where.get(fn, (own, None))
            inserts.setdefault(k, []).append((i, block))
            n += 1
    for k, items in inserts.items():
        ls = lines[k]
        tail = [b for i, b in items if i is None]
        at = {}  # (blocks above one function keep their QuakeC order)
        for i, b in items:
            if i is not None:
                at.setdefault(i, []).extend(b)
        for i in sorted(at, reverse=True):
            ls[i:i] = at[i]
        if tail:
            end = len(ls) - 1 if ls and ls[-1] == "" else len(ls)
            add = ["", "// The entities documented here whose spawn functions are elsewhere (TrenchBroom: fgdgen.py)."]
            for b in tail:
                add += b
            ls[end:end] = add
        written[k] = (written[k][0], "\n".join(ls))
    return n


def main():
    tree = os.path.abspath(sys.argv[1])
    apply = "--apply" in sys.argv
    rel = sys.argv[sys.argv.index("--release-cpp") + 1] if "--release-cpp" in sys.argv else os.path.join(
        tree, "scratch", "qcrel_cpp")
    gen = os.path.join(tree, "build", "qccpp")
    game = os.path.join(tree, "Quake", "game")
    listed = [l.strip() for l in open(os.path.join(gen, "qc_sources.txt"))
              if l.strip() and l.strip() not in ("qc_table.cpp", "qc_image.cpp")]
    units = collections.OrderedDict()
    for f in listed:
        head = open(os.path.join(gen, f), encoding="utf-8").readline()
        m = re.search(r" from (\S+)\.qc:", head)
        if not m:
            raise SystemExit(f"qc_switch: FAIL ({f} has no source line)")
        units.setdefault(m.group(1), []).append(f)
    tt = table(os.path.join(gen, "qc_table.cpp"))
    rt = table(os.path.join(rel, "qc_table.cpp"))
    if set(rt) - set(tt):
        raise SystemExit("qc_switch: FAIL (functions only in the release flavour: %s)" % sorted(set(rt) - set(tt))[:5])
    test_only = {tt[k] for k in set(tt) - set(rt)}
    print(f"in: {len(listed)} units of {len(units)} QuakeC files; {len(tt)} functions, {len(test_only)} test-only")
    ntest = nguard = 0
    written = []
    for qcp, us in units.items():
        test = is_test_file(os.path.join(tree, "QC", qcp + ".qc"))
        consts = collections.OrderedDict()
        qc, qct = [], []
        for u in us:
            c, b, t = parse_unit(os.path.join(gen, u))
            for ns, d in c.items():
                have = consts.setdefault(ns, collections.OrderedDict())
                for k, v in d.items():
                    if k in have and have[k] != v:
                        raise SystemExit(f"qc_switch: FAIL ({qcp}: {ns}::{k} differs between its units)")
                    have[k] = v
            if qc and b:
                qc.append("")
            qc.extend(b)
            qct.extend(t)
        while qc and not qc[0].strip():
            qc.pop(0)
        if test:
            ntest += 1
        else:
            qc, a = guard_functions(qc, test_only, False)
            qct, b2 = guard_functions(qct, test_only, True)
            nguard += a
        base = os.path.basename(qcp)
        text = [f"// {base}.cpp -- the game code of QuakeC's {qcp}.qc, as C++ (converted at the source switch, "
                "2026-11-29:", "// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment)."]
        if test:
            text.append("// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).")
        text.append(INCLUDES.rstrip("\n"))
        text.append("")
        if test:
            text.append(GUARD)
            text.append("")
        text += ["namespace", "{"]
        for ns, d in consts.items():
            text += [f"namespace {ns}", "{"] + list(d.values()) + [f"}} // namespace {ns}"]
        text += ["} // namespace", "", "namespace qc", "{", ""] + qc + ["} // namespace qc"]
        if qct:
            text += ["", "// The function table's entries of the typed functions (the parameters from OFS_PARM*).",
                     "namespace qct", "{"] + qct + ["} // namespace qct"]
        if test:
            text += ["", f"#endif // QVR_TESTS"]
        dst = os.path.join(game, qcp + ".cpp")
        written.append((dst, "\n".join(text) + "\n"))
    print(f"out: {len(written)} files under Quake/game ({ntest} test files wrapped whole, {nguard} test-only "
          "functions of game files wrapped)")
    nq = inject_quaked(tree, units, written)
    print(f"QUAKED: {nq} entity comments kept above their spawn functions (fgdgen.py reads them)")
    if not apply:
        print(f"qc_switch: {len(written)} files planned (plan only: --apply to write them)")
        return 0
    for dst, text in written:
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text)
    note = {"game_funcs.h": "every game function's declaration (qc::, typed) and its table thunk's (qct::)",
            "game_globals.h": "the globals as a struct at their offsets (G->name)",
            "game_fields.h": "an edict's fields as a struct at their offsets (E(e)->name)"}
    for src, dst in HEADS.items():
        text = open(os.path.join(gen, src), encoding="utf-8").read()
        text = re.sub(r"^// Generated by FTEQCC.*\n", f"// {dst} -- {note[dst]}: converted from QuakeC at the source "
                      "switch (docs/vr-port/QC_TO_CPP.md); edit with the game code.\n", text, count=1)
        with open(os.path.join(game, dst), "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text)
    # the function table: the test-only functions through QVR_TEST_FN
    text = open(os.path.join(gen, "qc_table.cpp"), encoding="utf-8").read()
    text = text.replace('// Generated by FTEQCC -cppout (Tools/fteqcc/qcc_cpp.c): do not edit.\n#include "qccpp_rt.h"\n'
                        '#include "qc_funcs.h"\n',
                        "// game_table.cpp -- the game's function table (by progs function number: the name and the thunk "
                        "the engine calls)\n// and field table: converted from QuakeC at the source switch "
                        "(docs/vr-port/QC_TO_CPP.md).\n#include \"game_rt.h\"\n#include \"game_funcs.h\"\n\n"
                        "// A test function: its thunk with the tests, none in a release (QVR_NO_TESTS; its name blanked at "
                        "the image's load:\n// vr_qccpp.cpp), as the release flavour's progs had no such function.\n"
                        "#ifdef QVR_TESTS\n#define QVR_TEST_FN(name, fn) {name, &fn}\n#else\n"
                        "#define QVR_TEST_FN(name, fn) {name, nullptr}\n#endif\n", 1)

    def tfn(m):
        return (f'\tQVR_TEST_FN("{m.group(1)}", qct::{m.group(2)}),' if m.group(2) in test_only else m.group(0))
    text = re.sub(r'^\t\{"([^"]+)", &qct::(\w+)\},$', tfn, text, flags=re.M)
    with open(os.path.join(game, "game_table.cpp"), "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    # the built-in image
    text = open(os.path.join(gen, "qc_image.cpp"), encoding="utf-8").read()
    head, rest = text.split("extern const unsigned qcpp_image_crc", 1)
    head = re.sub(r'extern const char qcpp_image_flavour\[\] = "[^"]*";\n',
                  '#ifdef QVR_NO_TESTS\nextern const char qcpp_image_flavour[] = "qvr-qc-flavour:release";\n#else\n'
                  'extern const char qcpp_image_flavour[] = "qvr-qc-flavour:tests";\n#endif\n', head)
    head = head.replace("// Generated by Misc/quakevr/qc_convert/qc_image.py from progs.dat: do not edit.\n",
                        "// game_image.cpp -- the built-in progs image: progs.dat's tables (globals' initial values, "
                        "strings, function, field and\n// global definitions) as data, written by qc_image.py from the last "
                        "QuakeC compile at the source switch\n// (docs/vr-port/QC_TO_CPP.md). A release (QVR_NO_TESTS) "
                        "loads the same image, its test functions' names blanked\n// (vr_qccpp.cpp).\n")
    with open(os.path.join(game, "game_image.cpp"), "w", encoding="utf-8", newline="\n") as fh:
        fh.write(head + "extern const unsigned qcpp_image_crc" + rest)
    git(tree, "mv", "QC/test_numbers.txt", "Quake/game/test_numbers.txt")
    git(tree, "mv", "Quake/vr/qccpp/qccpp_rt.h", "Quake/game/game_rt.h")
    git(tree, "add", "Quake/game")
    print(f"qc_switch: {len(written)} files written ({ntest} test files, {nguard} test-only functions guarded)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
