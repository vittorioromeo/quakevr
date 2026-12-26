#!/usr/bin/env python3
"""gl_inventory: every use of the OpenGL API in Quake/ (the Vulkan migration's count of what is left).

Usage (from anywhere; standard library only, about ten seconds):
  python Misc/quakevr/vulkan/gl_inventory.py                     the whole report (Markdown) on stdout
  python Misc/quakevr/vulkan/gl_inventory.py --out FILE          ... into FILE
  python Misc/quakevr/vulkan/gl_inventory.py --summary           the totals only (progress of the port)
  python Misc/quakevr/vulkan/gl_inventory.py --section entry,wrappers,...
        entry (GL entry points), table (unused table entries), fetched (names fetched by string), wrappers (the engine's
        GL_*), helpers (the module's: qvr::gfx, VR_GL*), gls (GLS_* bits), states (GL_SetState masks), enums, files,
        pairs (internal format / format / type of every texture storage and upload)
  python Misc/quakevr/vulkan/gl_inventory.py --sites REGEX       every line whose code (comments and strings out) matches
  python Misc/quakevr/vulkan/gl_inventory.py --args NAME[,NAME]  every call of NAME with its arguments (over lines too)
  python Misc/quakevr/vulkan/gl_inventory.py --json              everything as JSON

What is counted: code only. Comments, string literals and the GLSL in them are taken out first (the names inside strings
are the "fetched" section). glquake.h's own table and counting macros are left out (its inline code is kept), as are
GL's declarations (q_glapi.h, q_gltypes.h). A VR_GL_* or GL_*Func name taken without a call counts as a use. All the
branches of #if are counted: Android's, Linux's and the tests' too. external/ and thirdparty/ are left out.
"""
import argparse
import json
import os
import re
import sys
from collections import Counter, defaultdict

SKIP_DIRS = {"external", "thirdparty"}
EXTS = (".c", ".h", ".cpp", ".hpp", ".inc", ".inl", ".mm", ".m")

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, "..", "..", ".."))

# One pass over a file: comments, raw strings, strings, character literals (C++14's digit separators kept out of those).
LEX = re.compile(
    r"""//[^\n]*(?:\\\n[^\n]*)*"""
    r"""|/\*.*?\*/"""
    r"""|\b(?:u8|u|U|L)?R"(?P<d>[^()\\\s]{0,16})\((?P<raw>.*?)\)(?P=d)\""""
    r"""|"(?P<str>(?:[^"\\\n]|\\.|\\\n)*)\""""
    r"""|(?<![0-9A-Fa-f])'(?:[^'\\\n]|\\.)+'""",
    re.S,
)
CALL = re.compile(r"\b(gl[A-Z][A-Za-z0-9_]*)\s*\(")
NAME = re.compile(r"\b(gl[A-Z][A-Za-z0-9_]*)\b")
FUNC = re.compile(r"\bGL_([A-Z][A-Za-z0-9]*?)Func\b")
ENUM = re.compile(r"\bGL_[A-Z0-9][A-Z0-9_x]*[A-Z0-9]\b")
GLSBIT = re.compile(r"\bGLS_[A-Z_]+\b")
FETCHED = re.compile(r"^(?:gl|wgl|glX|egl)[A-Z][A-Za-z0-9]+$")
ENGINEDEF = re.compile(
    r"^(?!\s|return\b|else\b|#)(?:[A-Za-z_][\w\s\*]*?)\b((?:GL|GLLight|GLPalette|GLMesh)_[A-Z][A-Za-z0-9_]*)\s*\(([^;{]*?)\)\s*(\{|;)?",
    re.M | re.S,
)


def blank(text):
    """The same number of lines, nothing in them."""
    return "\n" * text.count("\n")


def lex(src):
    """(code with comments and strings blanked, [(line, string)])."""
    strings = []
    out = []
    at = 0
    line = 1
    for m in LEX.finditer(src):
        before = src[at : m.start()]
        out.append(before)
        line += before.count("\n")
        text = m.group(0)
        if m.group("raw") is not None:
            strings.append((line, m.group("raw")))
            out.append('""' + blank(text))
        elif m.group("str") is not None:
            strings.append((line, m.group("str")))
            out.append('""' + blank(text))
        elif text[0] == "'":
            out.append("0")
        else:
            out.append(" " + blank(text))
        line += text.count("\n")
        at = m.end()
    out.append(src[at:])
    return "".join(out), strings


def drop_directives(code, all_defines):
    """glquake.h: every #define (its table, its counting macros) out; elsewhere they stay."""
    if not all_defines:
        return code
    return re.sub(r"^[ \t]*#[ \t]*define\b[^\n]*(?:\\\n[^\n]*)*", lambda m: blank(m.group(0)), code, flags=re.M)


RELEVANT = re.compile(r"\b(?:gl|wgl|egl|glX)[A-Z]|GL_|GLS_|GLMesh|GLLight|GLPalette")
DECLARATIONS = {"q_glapi.h", "q_gltypes.h"}  # GL's own declarations (generated: gen_q_glapi.py)


class File:
    def __init__(self, src, rel):
        self.rel = rel
        self.lines = src.count("\n") + 1
        code, self.strings = lex(src)
        self.code = drop_directives(code, rel == "glquake.h")
        self.starts = None

    def line(self, pos):
        if self.starts is None:
            self.starts = [0] + [m.end() for m in re.finditer("\n", self.code)]
        lo, hi = 0, len(self.starts)
        while hi - lo > 1:
            mid = (lo + hi) // 2
            if self.starts[mid] <= pos:
                lo = mid
            else:
                hi = mid
        return lo + 1


CONSTANTS = (
    re.compile(r"^[ \t]*#[ \t]*define[ \t]+(GL_[A-Z0-9_x]+)[ \t]+(0x[0-9A-Fa-f]+|\d+)\b", re.M),
    re.compile(r"\b(GL_[A-Z0-9_x]+)\s*(?:=|\{)\s*(0x[0-9A-Fa-f]+)"),
)


def load(root, values):
    """(the files that name anything of GL's, how many were read); the constants they define go into `values`."""
    files = []
    total = 0
    for d, dirs, names in os.walk(root):
        dirs[:] = sorted(x for x in dirs if x not in SKIP_DIRS)
        for n in sorted(names):
            if not n.endswith(EXTS):
                continue
            p = os.path.join(d, n)
            rel = os.path.relpath(p, root).replace("\\", "/")
            with open(p, encoding="utf-8", errors="replace", newline="") as fh:
                src = fh.read().replace("\r\n", "\n")
            total += 1
            for rx in CONSTANTS:
                for m in rx.finditer(src):
                    values.setdefault(m.group(1), m.group(2))
            if rel not in DECLARATIONS and RELEVANT.search(src):
                files.append(File(src, rel))
    return files, total


def header_enums(tree):
    """(GL_X -> value, every gl* name) of the SDL headers in the tree."""
    values = {}
    names = set()
    for h in ("SDL_opengl.h", "SDL_opengl_glext.h"):
        with open(os.path.join(tree, "Windows", "SDL2", "include", h), encoding="utf-8", errors="replace") as fh:
            text = fh.read()
        for m in CONSTANTS[0].finditer(text):
            values.setdefault(m.group(1), m.group(2))
        names |= set(re.findall(r"\b(gl[A-Z][A-Za-z0-9]+)\b", text))
    return values, names


def table_names(tree):
    with open(os.path.join(tree, "Quake", "glquake.h"), encoding="utf-8", errors="replace") as fh:
        text = fh.read()
    groups = {}
    for m in re.finditer(r"#define QGL_(\w+?)_FUNCTIONS\(x\)\\\n((?:[^\n]*\\\n)+)", text):
        if m.group(1) != "ALL":
            groups[m.group(1)] = re.findall(r"\bx\([^,]+,\s*(\w+),", m.group(2))
    return groups


def tally(files, regex, group=1):
    found = defaultdict(Counter)
    for f in files:
        for m in regex.finditer(f.code):
            found[m.group(group)][f.rel] += 1
    return found


def split_args(code, at):
    """The arguments of the call whose '(' is at `at`: ([args], end)."""
    depth = 0
    args = []
    start = at + 1
    for i in range(at, min(len(code), at + 6000)):
        c = code[i]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                args.append(code[start:i])
                return [re.sub(r"\s+", " ", a).strip() for a in args], i
        elif c == "," and depth == 1:
            args.append(code[start:i])
            start = i + 1
    return [], at


def calls(files, names):
    """Every call of one of `names`: (name, file, line, args)."""
    rx = re.compile(r"\b(" + "|".join(re.escape(n) for n in names) + r")\s*\(")
    for f in files:
        for m in rx.finditer(f.code):
            args, _ = split_args(f.code, m.end() - 1)
            yield m.group(1), f.rel, f.line(m.start()), args


def where(counter, most=0):
    items = sorted(counter.items(), key=lambda kv: (-kv[1], kv[0]))
    text = ", ".join(f"{k} {v}" for k, v in (items[:most] if most else items))
    return text + (f", +{len(items) - most} files" if most and len(items) > most else "")


def engine_wrappers(files):
    """The GL_* functions defined in the engine's C: name -> (file:line, static)."""
    defs = {}
    for f in files:
        if not f.rel.endswith((".c", ".h")):
            continue
        for m in ENGINEDEF.finditer(f.code):
            if m.group(3) != "{" or m.group(1).endswith("Func"):
                continue
            head = f.code[m.start() : m.start(1)]
            defs.setdefault(m.group(1), (f"{f.rel}:{f.line(m.start(1))}", "static" in head))
    return defs


def helper_names(files):
    """The module's GL helpers: what vr_glutil_gl.hpp and the VR_GL*/vr_gltexels headers declare."""
    names = {}
    for f in files:
        if f.rel == "vr/vr_glutil_gl.hpp":
            for m in re.finditer(r"^(?:\[\[nodiscard\]\]\s*)?[\w:]+\s+(\w+)\s*\([^;{]*\);", f.code, re.M):
                names[m.group(1)] = f"{f.rel}:{f.line(m.start(1))}"
        elif f.rel.endswith((".h", ".hpp")):
            for m in re.finditer(r"\b(VR_GL[A-Z]?\w*)\s*\([^;{]*\)\s*;", f.code):
                names.setdefault(m.group(1), f"{f.rel}:{f.line(m.start(1))}")
    return names


PAIR_CALLS = {
    # name: (target, levels or level, internal format, format, type) argument indices
    "glTexImage2D": (0, 1, 2, 6, 7),
    "glTexSubImage2D": (0, 1, None, 6, 7),
    "GL_TexImage3DFunc": (0, 1, 2, 7, 8),
    "GL_TexSubImage3DFunc": (0, 1, None, 8, 9),
    "GL_TexStorage2DFunc": (0, 1, 2, None, None),
    "GL_TexStorage3DFunc": (0, 1, 2, None, None),
    "GL_TexStorage2DMultisampleFunc": (0, 1, 2, None, None),
    "GL_BindImageTextureFunc": (0, 2, 6, 5, None),
    "glReadPixels": (None, None, None, 4, 5),
    "glGetTexImage": (0, 1, None, 2, 3),
    "VR_GLGetTexImage": (0, 1, None, 2, 3),
    "glCompressedTexImage2D": (0, 1, 2, None, None),
}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=os.path.join(TREE, "Quake"))
    ap.add_argument("--out")
    ap.add_argument("--section", default="")
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--sites")
    ap.add_argument("--args")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()

    values, header = header_enums(os.path.normpath(os.path.join(a.root, "..")))
    files, total = load(a.root, values)
    out = open(a.out, "w", encoding="utf-8", newline="\n") if a.out else sys.stdout
    if out is sys.stdout and hasattr(out, "reconfigure"):
        out.reconfigure(encoding="utf-8")

    def say(*parts):
        print(*parts, file=out)

    if a.sites:
        rx = re.compile(a.sites)
        for f in files:
            for i, line in enumerate(f.code.split("\n"), 1):
                if rx.search(line):
                    say(f"{f.rel}:{i}: {line.strip()}")
        return
    if a.args:
        for name, rel, line, args in calls(files, a.args.split(",")):
            say(f"{rel}:{line}: {name}({', '.join(args)})")
        return

    direct ={k: v for k, v in tally(files, CALL).items() if k in header}
    refs = {k: v for k, v in tally(files, NAME).items() if k in header}
    ours = {k: v for k, v in tally(files, CALL).items() if k not in header}
    func = tally(files, FUNC)
    groups = table_names(os.path.normpath(os.path.join(a.root, "..")))
    fetched = defaultdict(list)
    for f in files:
        for line, s in f.strings:
            if FETCHED.match(s):
                fetched[s].append(f"{f.rel}:{line}")
    defs = engine_wrappers(files)
    helpers = helper_names(files)
    word = re.compile(r"\b(" + "|".join(sorted(map(re.escape, set(defs) | set(helpers)))) + r")\s*\(")
    uses = tally(files, word)
    bits = tally(files, GLSBIT, 0)
    enums = tally(files, ENUM, 0)
    masks = Counter()
    maskat = defaultdict(list)
    for name, rel, line, args in calls(files, ["GL_SetState"]):
        if args and not args[0].startswith("unsigned"):  # (its definition and prototype are not calls)
            key = " | ".join(sorted(x.strip() for x in args[0].split("|"))) if "?" not in args[0] else args[0]
            masks[key] += 1
            maskat[key].append(f"{rel}:{line}")
    per = defaultdict(Counter)
    for k, v in direct.items():
        for rel, n in v.items():
            per[rel]["direct"] += n
    for k, v in func.items():
        for rel, n in v.items():
            per[rel]["table"] += n
    for k, v in uses.items():
        for rel, n in v.items():
            if k in defs and not defs[k][1]:
                per[rel]["wrappers"] += n
    for s, at in fetched.items():
        for x in at:
            per[x.rsplit(":", 1)[0]]["fetched"] += 1
    pairs = defaultdict(list)
    for name, rel, line, args in calls(files, PAIR_CALLS):
        t, lv, i, fm, ty = PAIR_CALLS[name]
        if len(args) <= max(x for x in (t, lv, i, fm, ty) if x is not None):
            continue
        pick = [args[x] if x is not None else "-" for x in (t, i, fm, ty)]
        pairs[(name, *pick)].append(f"{rel}:{line}")

    if a.json:
        json.dump(
            {
                "direct": direct,
                "table": {k: func.get(k, {}) for g in groups.values() for k in g},
                "fetched": fetched,
                "wrappers": {k: {"def": defs[k][0], "uses": uses.get(k, {})} for k in sorted(defs)},
                "helpers": {k: {"decl": helpers[k], "uses": uses.get(k, {})} for k in sorted(helpers)},
                "gls": bits,
                "enums": {k: {"value": values.get(k), "files": v} for k, v in enums.items()},
                "files": per,
            },
            out,
            indent=1,
            sort_keys=True,
        )
        return

    alltable = [k for g in groups.values() for k in g]
    say("# GL inventory (Misc/quakevr/vulkan/gl_inventory.py)\n")
    say("| What | Number |\n|---|---|")
    say(f"| files read ({', '.join(EXTS)}; without external/, thirdparty/) / naming anything of GL's | {total} / {len(files)} |")
    say(f"| files with a GL call | {sum(1 for v in per.values() if v['direct'] + v['table'] + v['fetched'])} |")
    say(f"| direct gl* entry points / calls | {len(direct)} / {sum(sum(v.values()) for v in direct.values())} |")
    say(f"| table entry points (GL_*Func) in the table / used / uses | {len(alltable)} / {sum(1 for k in alltable if k in func)} / {sum(sum(v.values()) for v in func.values())} |")
    say(f"| entry points fetched by name / places | {len(fetched)} / {sum(len(v) for v in fetched.values())} |")
    say(f"| engine GL_*/GLLight_*/GLPalette_*/GLMesh_* functions defined (static ones too) | {len(defs)} |")
    say(f"| GL_SetState calls / different masks | {sum(masks.values())} / {len(masks)} |")
    say(f"| GL_* constants used | {len(enums)} |")
    if a.summary:
        return
    want = {x for x in a.section.split(",") if x}

    def on(name):
        return not want or name in want

    if on("entry"):
        say("\n## Direct entry points (gl*)\n\n| Entry point | Calls | Files | Where (file count) |\n|---|---|---|---|")
        for k, v in sorted(direct.items(), key=lambda kv: (-sum(kv[1].values()), kv[0])):
            say(f"| {k} | {sum(v.values())} | {len(v)} | {where(v)} |")
        extra = {k: v for k, v in refs.items() if k not in direct}
        if extra:
            say("\nNamed but not called (function pointers taken): " + "; ".join(f"{k} ({where(v)})" for k, v in sorted(extra.items())))
        if ours:
            say("\nNames like an entry point that are not GL's: " + "; ".join(f"{k} ({where(v)})" for k, v in sorted(ours.items())))
        say("\n## Table entry points (GL_*Func, glquake.h QGL_*_FUNCTIONS)\n\n| Entry point | Uses | Files | Where (file count) |\n|---|---|---|---|")
        for k, v in sorted(func.items(), key=lambda kv: (-sum(kv[1].values()), kv[0])):
            say(f"| {k}{'' if k in alltable else ' (NOT in the table)'} | {sum(v.values())} | {len(v)} | {where(v)} |")
    if on("entry") or on("table"):
        say("\nIn the table, used nowhere outside it: " + (", ".join(k for k in alltable if k not in func) or "none"))
    if on("fetched"):
        say("\n## Entry points named in strings (fetched by SDL_GL_GetProcAddress and the like)\n\n| Name | Places |\n|---|---|")
        for k, v in sorted(fetched.items()):
            say(f"| {k} | {', '.join(v)} |")
    if on("wrappers"):
        say("\n## The engine's own GL functions\n\n(the definition is one of the counted uses)\n\n| Function | Defined | Uses | Files | Where (file count) |\n|---|---|---|---|---|")
        for k in sorted(defs, key=lambda k: (-sum(uses.get(k, {}).values()), k)):
            v = uses.get(k, Counter())
            say(f"| {k}{' (static)' if defs[k][1] else ''} | {defs[k][0]} | {sum(v.values())} | {len(v)} | {where(v)} |")
    if on("helpers"):
        say("\n## The module's GL helpers\n\n(declarations and definitions counted with the uses; a common word such as `compiled` may count more)\n\n| Function | Declared | Uses | Files | Where (file count) |\n|---|---|---|---|---|")
        for k in sorted(helpers, key=lambda k: (-sum(uses.get(k, {}).values()), k)):
            v = uses.get(k, Counter())
            say(f"| {k} | {helpers[k]} | {sum(v.values())} | {len(v)} | {where(v, 12)} |")
    if on("gls"):
        say("\n## GLS_* bits\n\n| Bit | Uses | Files | Where (file count) |\n|---|---|---|---|")
        for k, v in sorted(bits.items(), key=lambda kv: (-sum(kv[1].values()), kv[0])):
            say(f"| {k} | {sum(v.values())} | {len(v)} | {where(v)} |")
    if on("states"):
        say("\n## GL_SetState's masks\n\n| Mask | Calls | Places |\n|---|---|---|")
        for k, n in masks.most_common():
            say(f"| {k.replace('|', '&#124;')} | {n} | {', '.join(maskat[k])} |")
    if on("pairs"):
        say("\n## Texture storage, uploads, image units and pixel reads\n\n| Call | Target | Internal format | Format (image unit: access) | Type | Places |\n|---|---|---|---|---|---|")
        for k in sorted(pairs):
            say("| " + " | ".join(x.replace("|", "&#124;") for x in k) + f" | {', '.join(pairs[k])} |")
    if on("enums"):
        say("\n## GL_* constants\n\n| Constant | Value | Uses | Files | Where (file count, the first 6) |\n|---|---|---|---|---|")
        for k, v in sorted(enums.items()):
            say(f"| {k} | {values.get(k, '?')} | {sum(v.values())} | {len(v)} | {where(v, 6)} |")
    if on("files"):
        say("\n## By file\n\n| File | Lines | Direct | Table | Fetched | Engine wrappers |\n|---|---|---|---|---|---|")
        size = {f.rel: f.lines for f in files}
        for rel, c in sorted(per.items(), key=lambda kv: (-(kv[1]["direct"] + kv[1]["table"]), kv[0])):
            if sum(c.values()):
                say(f"| {rel} | {size.get(rel, 0)} | {c['direct']} | {c['table']} | {c['fetched']} | {c['wrappers']} |")


if __name__ == "__main__":
    main()
