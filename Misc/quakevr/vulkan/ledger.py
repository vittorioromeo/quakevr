#!/usr/bin/env python3
"""ledger: what the Vulkan port has left to do: per piece and per file, the uses of OpenGL that are still in Quake/.

Usage (from anywhere; standard library only, about ten seconds):
  python Misc/quakevr/vulkan/ledger.py                  every piece that has any left, with its files
  python Misc/quakevr/vulkan/ledger.py --summary        the pieces alone
  python Misc/quakevr/vulkan/ledger.py --piece D1,D3    these pieces alone, with all the files they own
  python Misc/quakevr/vulkan/ledger.py --owner FILE     whose a file is (a path below Quake/, or a part of one)
  python Misc/quakevr/vulkan/ledger.py --headers        shared headers that carry a texture's or a framebuffer's name as a
                                                        plain `unsigned` or GLuint, also under another name (typedef,
                                                        using) or in a container (piece A5's list); exit 1 if any
  python Misc/quakevr/vulkan/ledger.py --check          no file of Quake/ names anything of OpenGL's (qvr_checks
                                                        no_opengl runs it at every build); exit 1 and the lines if one does

The owners are read from the table of docs/vr-port/vulkan/DESIGN.md, section 11 ("Owns"), so that a file changes hands there
and nowhere else. A header that only A5's row names is its .cpp's owner's. Every file with a use must have an owner: one
without is listed as "nobody's", and the exit code is 1.

A use: a gl* call, a GL_*Func of glquake.h's table, a function asked for by name in a string (SDL_GL_GetProcAddress), or a
call of a wrapper of the engine's that does nothing but GL (WRAPPERS below). Comments and the GLSL in strings don't count.
The null GL and GL's own declarations (gl_null.c, q_glapi.h, q_gltypes.h, q_gl.h) are not counted: they go in one piece (H3).
"""
import argparse
import functools
import os
import re
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gl_inventory as inv  # noqa: E402

QUAKE = os.path.join(inv.TREE, "Quake")
DESIGN = os.path.join(inv.TREE, "docs", "vr-port", "vulkan", "DESIGN.md")
PORTED = os.path.join(QUAKE, "ported.txt")
NOT_COUNTED = {"gl_null.c", "q_gl.h", "q_glapi.h", "q_gltypes.h"}
NO_TEXTURES = {"vr/vr_tracy.h"}  # (its color is a colour)

# The engine's functions that are GL under another name (DESIGN.md, section 9 maps each to qvk). What an unported file still
# calls when their own file is ported moves to gl_null.c, as an empty body.
WRAPPERS = """GL_AddGarbageBuffer GL_Bind GL_BindBuffer GL_BindBufferRange GL_BindBuffersRange GL_BindNative GL_BindTextures
GL_BoundDrawFramebuffer GL_BoundReadFramebuffer GL_CheckBoundFramebuffers GL_ClearBindings GL_ClearBufferBindings
GL_ClearCachedProgram GL_CreateBuffer GL_CurrentProgram GL_DeleteBuffer GL_DeleteNativeTexture GL_DepthRange
GL_GetShaderStorageRange GL_LabelNewFramebuffer GL_PolygonOffset GL_ReserveDeviceMemory GL_ResetState GL_SampleShading
GL_SetState GL_SetStateEx GL_Upload GL_UseProgram GL_WriteBufferRange GL_BeginGroup GL_EndGroup""".split()
WRAPPER = re.compile(r"\b(" + "|".join(WRAPPERS) + r")\s*\(")
PLATFORM = re.compile(r"\b((?:wgl|egl|glX)[A-Z]\w*|SDL_GL_\w+)\b")
TYPE = re.compile(
    r"\bGL(?:enum|boolean|bitfield|void|byte|short|int|ubyte|ushort|uint|sizei|float|clampf|double|clampd|char|half|fixed"
    r"|sync|intptr|sizeiptr|int64|uint64|DEBUGPROC)\b"
)

# ---- whose a file is


def read(path):
    with open(path, encoding="utf-8", errors="replace") as fh:
        return fh.read()


def owned_paths(cell):
    """The paths an "Owns" cell names: `a/{b.c, d/{e.c}}` written out, prose left out."""
    cell = cell.replace("`", "")
    names = []

    def expand(prefix, text):
        at = 0
        while at < len(text):
            m = re.compile(r"[\w./*-]*").match(text, at)
            word, at = m.group(0), m.end()
            if at < len(text) and text[at] == "{":
                depth, start = 1, at + 1
                while depth and at + 1 < len(text):
                    at += 1
                    depth += (text[at] == "{") - (text[at] == "}")
                expand(prefix + word, text[start:at])
                at += 1
            elif word:
                names.append(prefix + word.rstrip("."))
            else:
                at += 1

    expand("", cell)
    out = []
    for n in names:
        if n.startswith("iw/"):
            n = "vr/" + n
        if n.startswith("Quake/"):
            n = n[len("Quake/") :]
        if n.endswith("/**"):
            if os.path.isdir(os.path.join(QUAKE, n[:-3])):
                out.append(n)
        elif re.search(r"\.\w+$", n):
            out.append(n)
    return out


class Owners:
    """The table of section 11: rows (id -> name), and whose a path below Quake/ is."""

    def __init__(self):
        self.rows = {}
        self.files = defaultdict(list)  # path -> the ids of the rows that name it, in the table's order
        self.folders = []  # (prefix, id)
        for m in re.finditer(r"^\| \*\*(\w+)\*\* \| (.*?) \| (.*?) \| ", read(DESIGN), re.M):
            self.rows[m.group(1)] = m.group(2)
            for p in owned_paths(m.group(3)):
                if p.endswith("/**"):
                    self.folders.append((p[:-2], m.group(1)))
                elif m.group(1) not in self.files[p]:
                    self.files[p].append(m.group(1))
        if len(self.rows) < 30:
            sys.exit(f"ledger: only {len(self.rows)} rows read from section 11 of {DESIGN}: has its form changed?")

    def of(self, path):
        """The id of its owner, or None. A5 changes the headers it names, then each is its .cpp's owner's."""
        named = [i for i in self.files.get(path, []) if i != "A5"]
        if named:
            return named[0]
        for prefix, i in self.folders:
            if path.startswith(prefix):
                return i
        stem, ext = os.path.splitext(path)
        if ext in (".h", ".hpp"):
            for other in (".cpp", ".c"):
                i = self.of(stem + other)
                if i:
                    return i
        return "A5" if path in self.files or path == "vr/vr_api_render.h" else None


def ported():
    """The files of ported.txt: paths below Quake/, one a line, # starts a comment."""
    lines = (line.split("#")[0].strip() for line in read(PORTED).splitlines()) if os.path.isfile(PORTED) else ()
    return [line for line in lines if line]


# ---- the count


def uses(f, header):
    """How many uses of GL a lexed file has: (gl* calls, table, by name, wrappers)."""
    direct = sum(1 for m in inv.CALL.finditer(f.code) if m.group(1) in header)
    table = sum(1 for _ in inv.FUNC.finditer(f.code))
    fetched = sum(1 for _, s in f.strings if inv.FETCHED.match(s))
    wrapped = sum(1 for _ in WRAPPER.finditer(f.code))
    return direct, table, fetched, wrapped


def count(a):
    owners = Owners()
    done = set(ported())
    values, header = inv.header_enums(inv.TREE)
    files, _ = inv.load(QUAKE, values)
    per = defaultdict(dict)
    for f in files:
        n = uses(f, header)
        if f.rel not in NOT_COUNTED and sum(n):
            per[owners.of(f.rel) or "nobody"][f.rel] = n
    want = [x for x in a.piece.split(",") if x]
    for i in want:
        if i not in owners.rows:
            sys.exit(f"ledger: no piece {i} in section 11")
        for p, ids in owners.files.items():
            if ids[0] == i and p not in per[i]:
                per[i][p] = (0, 0, 0, 0)
    order = [i for i in list(owners.rows) + ["nobody"] if per.get(i) and (not want or i in want)]

    print(f"{'piece':8}{'left':>6}{'files':>7}{'ported':>8}   what")
    for i in order:
        left = sum(sum(n) for n in per[i].values())
        mine = [p for p in done if owners.of(p) == i]
        print(f"{i:8}{left:6}{sum(1 for n in per[i].values() if sum(n)):7}{len(mine):8}   {owners.rows.get(i, 'files that no row of section 11 owns')}")
        if a.summary:
            continue
        for p, n in sorted(per[i].items(), key=lambda kv: (-sum(kv[1]), kv[0])):
            kinds = ", ".join(f"{k} {c}" for k, c in zip(("gl*", "GL_*Func", "by name", "wrappers"), n) if c)
            print(f"{'':8}{sum(n):6}   {p}{'   PORTED' if p in done else ''}{'   (' + kinds + ')' if kinds else ''}")
    total = sum(sum(n) for i in order for n in per[i].values())
    print(f"left: {total} uses of GL in {sum(1 for i in order for n in per[i].values() if sum(n))} files of {len(order)} pieces; ported: {len(done)} files")
    return 1 if per.get("nobody") else 0


# ---- ported.txt


def check():
    values, header = inv.header_enums(inv.TREE)
    seen, bad = set(), 0

    def fail(text):
        nonlocal bad
        bad += 1
        print(text)

    everything = [
        os.path.relpath(os.path.join(root, n), QUAKE).replace("\\", "/")
        for root, _, names in os.walk(QUAKE)
        for n in names
        if n.endswith((".c", ".cpp", ".h", ".hpp", ".inc", ".inl", ".m", ".mm"))
    ]
    everything = [rel for rel in everything if not re.search(r"(^|/)(external|thirdparty)/", rel)]
    for rel in ported() + [rel for rel in everything if rel not in set(ported())]:
        path = os.path.join(QUAKE, rel)
        if rel in seen:
            fail(f"Quake/ported.txt: {rel} is there twice")
        elif not os.path.isfile(path):
            fail(f"Quake/ported.txt: no file Quake/{rel}")
        if rel in seen or not os.path.isfile(path):
            continue
        seen.add(rel)
        f = inv.File(read(path), rel)
        found = [(f.line(m.start()), m.group(1)) for m in inv.NAME.finditer(f.code) if m.group(1) in header]
        found += [(f.line(m.start()), m.group(0)) for m in inv.ENUM.finditer(f.code) if m.group(0) in values]
        for rx in (inv.FUNC, inv.GLSBIT, PLATFORM, TYPE):
            found += [(f.line(m.start()), m.group(0)) for m in rx.finditer(f.code)]
        found += [(f.line(m.start()), m.group(1)) for m in WRAPPER.finditer(f.code)]
        found += [(line, f'"{s}"') for line, s in f.strings if inv.FETCHED.match(s) and s != "glQuake"]  # (menu.c: a look's name)
        for line, name in sorted(set(found)):
            fail(f"Quake/{rel}:{line}: {name}: OpenGL's")
    print(f"no_opengl: {len(seen)} files, {bad} names of OpenGL's or wrong lines")
    return 1 if bad else 0


# ---- shared headers

NUMBERS = ["unsigned int", "unsigned", "GLuint", "GLint", "uint32_t", "std::uint32_t", "za::U32"]
ALIAS = re.compile(r"\btypedef\s+(?:const\s+)?([\w:]+(?:\s+int)?)\s+(\w+)\s*;|\busing\s+(\w+)\s*=\s*([\w:]+(?:\s+int)?)\s*;")
NOT_PLAIN = {"qvk_tex"}  # (a uint32_t in C, and what a texture shall be)
DECLARED = re.compile(r"\s*([*&\s]*)((?:\w+::)*\w+)\s*(?:\[[^\]]*\]\s*)*(?:\{[^{}]*\}|=[^,;)]*)?\s*([,;:()]|$)")
IMAGES = set(
    "tex texs texture textures texnum texid fbo fbos fb framebuffer framebuffers framebuf framebufs image images target targets"
    " color colour depth motion scene atlas cube panel view preview output source distances clusters renderbuffer rbo".split()
)
# An int is mostly a count or an index: only these words make one a name of GL's.
FRAMEBUFFERS = set("fbo fbos framebuffer framebuffers framebuf framebufs rbo renderbuffer texid".split())
# A parameter that says GLuint and no name, and the struct that is full of GL's names.
NAMELESS = re.compile(r"[(,]\s*(?:const\s+)?(GLuint)\s*[*&]*\s*(?=[,)])|\b(glframebufs_t)\b")
SUFFIXES = {"id", "ids", "name", "names", "handle", "handles", "object", "gl"}


def last_word(name):
    """The word that says what a name is: sceneFbo2, scene_fbo and sceneFboName are all an fbo."""
    words = [w.lower() for w in re.findall(r"[A-Z]?[a-z]+|[A-Z]+(?![a-z])", name)]
    while len(words) > 1 and words[-1] in SUFFIXES:
        words.pop()
    return words[-1] if words else ""


def aliases(codes):
    """The names that the headers give to a plain number, and to those names in turn."""
    pairs = [(m.group(2) or m.group(3), m.group(1) or m.group(4)) for code in codes for m in ALIAS.finditer(code)]
    known = {re.sub(r"\s+", " ", n) for n in NUMBERS}
    while True:
        more = {new for new, old in pairs if re.sub(r"\s+", " ", old) in known} - known - NOT_PLAIN
        if not more:
            return sorted(known, key=lambda n: (-len(n), n))
        known |= more


@functools.lru_cache(maxsize=None)
def type_of(numbers):
    """Matches a plain number's type where a declaration may follow; in a container too (za::Vector<GLuint> textures)."""
    names = "|".join(re.escape(n).replace("\\ ", r"\s+") for n in numbers)
    return re.compile(rf"(?<![\w:])(const\s+)?({names})\b(?!\s+(?:char|short|long|int)\b)(?:\s+const\b)?(?:\s*(?:,[^<>;(){{}}]*)?>+)?")


def plain_type(numbers):
    return type_of(tuple(numbers))


def plain_names(code, plain, numbers, words=IMAGES):
    """(position, name) of each declaration that gives a texture or a framebuffer the type of a number."""
    for m in plain.finditer(code):
        at = m.end()
        while True:
            d = DECLARED.match(code, at)
            if not d or d.group(2) in numbers or d.group(2) in ("unsigned", "const"):
                break
            texels = m.group(1) and "*" in d.group(1)  # (const unsigned* image: its pixels)
            if last_word(d.group(2)) in words and not texels:
                yield d.start(2), d.group(2)
            if d.group(3) != ",":
                break
            at = d.end()


def plain_in(f, numbers):
    """[(position, name)] of a header's textures and framebuffers that are plain numbers; `numbers`: aliases' answer."""
    found = list(plain_names(f.code, plain_type(numbers), numbers)) + list(plain_names(f.code, plain_type(["int"]), ["int"], FRAMEBUFFERS))
    return sorted(found + [(m.start(m.lastindex), f"a bare {m.group(m.lastindex)}") for m in NAMELESS.finditer(f.code)])


def header_paths():
    """(path below Quake/, whole path) of every header that may be shared."""
    for d, dirs, names in os.walk(QUAKE):
        dirs[:] = sorted(x for x in dirs if x not in inv.SKIP_DIRS and x not in ("vk", "tunables", "cvars", "game"))
        for n in sorted(names):
            rel = os.path.relpath(os.path.join(d, n), QUAKE).replace("\\", "/")
            if not n.endswith((".h", ".hpp")) or rel in NOT_COUNTED or rel in NO_TEXTURES:
                continue
            yield rel, os.path.join(d, n)


def headers():
    owners = Owners()
    shared, own = [], []
    files = [inv.File(read(path), rel) for rel, path in header_paths()]
    numbers = aliases(f.code for f in files)
    for f in files:
        named = [i for i in owners.files.get(f.rel, []) if i != "A5"]
        if "_internal." in f.rel:  # (between the files of one owner)
            named = [owners.of(f.rel.replace("_internal", ""))]
        a5 = "A5" in owners.files.get(f.rel, []) or f.rel == "vr/vr_api_render.h"
        for at, name in plain_in(f, numbers):
            line = f"Quake/{f.rel}:{f.line(at)}: {name}"
            if named and not a5:
                own.append(f"{line}   ({named[0]}'s)")
            else:
                shared.append(line)
    print("\n".join(shared))
    if own:
        print("\nNot counted: in the headers that a row other than A5's owns, which change with their .cpp:")
        print("\n".join(own))
    print(f"headers: {len(shared)} names of textures or framebuffers as plain numbers in shared headers, {len(own)} in the owners' own")
    return 1 if shared else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--piece", default="")
    ap.add_argument("--owner")
    ap.add_argument("--headers", action="store_true")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    if a.check:
        return check()
    if a.headers:
        return headers()
    if a.owner:
        owners = Owners()
        hits = [p for p in owners.files if a.owner in p] or [a.owner]
        for p in hits:
            print(f"{p}: {owners.of(p) or 'nobody'}")
        return 0
    return count(a)


if __name__ == "__main__":
    sys.exit(main())
