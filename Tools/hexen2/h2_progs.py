#!/usr/bin/env python3
"""h2_progs.py <progs.dat> <translation dir> -- read Hexen II's progs.dat (FTE's 32-bit version 7, which -Th2 -Ffte32
writes) and check it against what -cppout wrote beside it: qc_globals.h, qc_fields.h and qc_table.cpp.

h2_merge.py takes every name, offset, type, initial value and function index from the progs, and every member the
generated code names from the headers, so the two must describe the same progs:
  - each qc_globals.h member: a global def at its offset whose name it is (cg_sanitize's form: `_` for a character
    C++ refuses, a `_` after a keyword or an ALL_CAPS name, `_<offset>` after a name already taken), of its C++ type
    (float, glm::vec3, int for the rest), and the struct numglobals ints long;
  - each qc_fields.h member: a field def at its offset, named and typed the same way, and the struct entityfields long;
  - qc_table.cpp: one function row a progs function, in order, with its name, a thunk for a function with statements
    and none for a builtin; one field row a field def, in order, with its name, offset and type; and the counts in
    qcpp_progs.
Exits 0 when they agree, 1 with the first disagreements. As a module: load() for h2_merge.py.
"""
import os
import re
import struct
import sys

HDR = 60  # dprograms_t: 15 ints
EXT = 32  # dprograms_ext_t: 8 ints after it (FTE's version 7)
SECONDARY32 = 0x65167402  # PROG_SECONDARYVERSION32 (pr_comp.h): 32-bit statements and defs
DEF_SAVEGLOBAL = 1 << 15
EV = {0: "void", 1: "string", 2: "float", 3: "vector", 4: "entity", 5: "field", 6: "function", 7: "pointer"}
EV_VOID, EV_STRING, EV_FLOAT, EV_VECTOR, EV_ENTITY, EV_FIELD, EV_FUNCTION = 0, 1, 2, 3, 4, 5, 6
RESERVED_OFS = 28

# qcc_cpp.c's cg_keywords: a name that is a C++ keyword (or a name the runtime takes) gets a `_`
MEMBER = re.compile(r"^\t(float|int|glm::vec3) (\w+)((?:\[\d+\])*); // (\d+)$")
PAD = re.compile(r"^\tint _(\d+)\[(\d+)\];(?: //.*)?$")


class Def:
    __slots__ = ("type", "save", "ofs", "name")

    def __init__(self, t, ofs, name):
        self.type, self.save, self.ofs, self.name = t & ~DEF_SAVEGLOBAL, bool(t & DEF_SAVEGLOBAL), ofs, name

    def __repr__(self):
        return "%s %s @%d" % (EV.get(self.type, self.type), self.name, self.ofs)


class Function:
    __slots__ = ("first", "parm_start", "locals", "name", "file", "numparms", "parm_size")

    def __init__(self, raw, getstr):
        self.first, self.parm_start, self.locals, _profile, sn, sf, self.numparms = raw[:7]
        self.parm_size = list(raw[7:15])
        self.name, self.file = getstr(sn), getstr(sf)


class Progs:
    """A progs.dat's sections, decoded."""

    def __init__(self, path):
        data = open(path, "rb").read()
        h = struct.unpack_from("<15i", data, 0)
        (self.version, self.crc, ofs_st, self.numstatements, ofs_gd, num_gd, ofs_fd, num_fd, ofs_fn, num_fn, ofs_str,
         num_str, ofs_gl, num_gl, self.entityfields) = h
        if self.version != 7 or len(data) < HDR + EXT:
            sys.exit("h2_progs: %s: version %d, not FTE's 32-bit version 7 (-Ffte32)" % (path, self.version))
        ext = struct.unpack_from("<8i", data, HDR)
        if ext[7] & 0xFFFFFFFF != SECONDARY32:
            sys.exit("h2_progs: %s: not 32-bit statements and defs (-Ffte32)" % path)
        self.strings = data[ofs_str:ofs_str + num_str]
        self.globals_raw = struct.unpack_from("<%dI" % num_gl, data, ofs_gl)
        self.numglobals = num_gl
        self.globaldefs = [Def(*struct.unpack_from("<IIi", data, ofs_gd + k * 12)[:2],
                               self.str(struct.unpack_from("<i", data, ofs_gd + k * 12 + 8)[0])) for k in range(num_gd)]
        self.fielddefs = [Def(*struct.unpack_from("<IIi", data, ofs_fd + k * 12)[:2],
                              self.str(struct.unpack_from("<i", data, ofs_fd + k * 12 + 8)[0])) for k in range(num_fd)]
        self.functions = [Function(struct.unpack_from("<7i8B", data, ofs_fn + k * 36), self.str) for k in range(num_fn)]
        self.gdefs_at = {}
        for d in self.globaldefs:
            self.gdefs_at.setdefault(d.ofs, []).append(d)
        self.fdefs_at = {}
        for d in self.fielddefs:
            self.fdefs_at.setdefault(d.ofs, []).append(d)

    def str(self, ofs):
        if ofs < 0 or ofs >= len(self.strings):
            sys.exit("h2_progs: a string at %d, past the string table (%d)" % (ofs, len(self.strings)))
        end = self.strings.index(b"\0", ofs)
        return self.strings[ofs:end].decode("latin-1")

    def is_str(self, ofs):
        """ofs is in the string table (a global's value a string_t: FTEQCC shares a string's tail, so "ice" can be
        the end of "monster_imp_ice")."""
        return 0 < ofs < len(self.strings) and b"\0" in self.strings[ofs:]

    def gint(self, o):
        v = self.globals_raw[o]
        return v - (1 << 32) if v & 0x80000000 else v

    def gfloat_bits(self, o):
        return self.globals_raw[o]

    def sys_globals_end(self):
        """The offset of end_sys_globals: the globals before it are the engine's (global.hc's system section)."""
        return self.global_marker("end_sys_globals")

    def sys_fields_end(self):
        """The field offset where the engine's fields end (entity.hc's system section, up to its end_sys_fields: the
        fields whose field-def global comes before that global), checked to be the fields before it."""
        end = self.global_marker("end_sys_fields")
        gf = {d.name: d.ofs for d in self.globaldefs if d.type == EV_FIELD}
        sysf = [d for d in self.fielddefs[1:] if gf.get(d.name, 1 << 30) < end]
        top = max(d.ofs + (3 if d.type == EV_VECTOR else 1) for d in sysf)
        if any(d.ofs < top for d in self.fielddefs[1:] if gf.get(d.name, 1 << 30) >= end):
            sys.exit("h2_progs: a field of the game's own below the engine's last (%d)" % top)
        return top

    def global_marker(self, marker):
        for d in self.globaldefs:
            if d.name == marker:
                return d.ofs
        sys.exit("h2_progs: no %s def" % marker)


def load(path):
    return Progs(path)


KEYWORDS = None


def keywords(qcc_cpp):
    """qcc_cpp.c's cg_keywords (the names that get a `_`)."""
    src = open(qcc_cpp, encoding="latin-1").read()
    m = re.search(r"cg_keywords\[\]\s*=\s*\{(.*?)\};", src, re.S)
    return set(re.findall(r'"(\w+)"', m.group(1))) if m else set()


def sanitize(name, kw):
    """qcc_cpp.c's cg_sanitize."""
    out = "".join(c if (c.isascii() and (c.isalnum() or c == "_")) else "_" for c in name)
    if out in kw:
        out += "_"
    elif out and out[-1] != "_" and any(c.isupper() for c in out) and not any(c.islower() for c in out):
        out += "_"
    return out


def parse_members(path, struct_name):
    """A generated header's struct: [(name, ctype, dims, ofs)] and its size in ints (the static_assert)."""
    members, at, size = [], 0, None
    text = open(path, encoding="utf-8").read()
    body = text[text.index("struct %s\n{" % struct_name):]
    for line in body.split("\n")[2:]:
        if line.startswith("};"):
            break
        m = MEMBER.match(line)
        p = PAD.match(line)
        if p:
            if int(p.group(1)) != at:
                sys.exit("h2_progs: %s: padding _%s at %d" % (path, p.group(1), at))
            at += int(p.group(2))
        elif m:
            t, n, dims, o = m.group(1), m.group(2), m.group(3), int(m.group(4))
            if o != at:
                sys.exit("h2_progs: %s: %s at %d, its comment says %d" % (path, n, at, o))
            count = 1
            for d in re.findall(r"\d+", dims):
                count *= int(d)
            members.append((n, t, dims, o))
            at += count * (3 if t == "glm::vec3" else 1)
        else:
            sys.exit("h2_progs: %s: not a member: %r" % (path, line))
    m = re.search(r"static_assert \(sizeof \(%s\) == (\d+) \* 4\);" % struct_name, text)
    if m:
        size = int(m.group(1))
    if size is not None and size != at:
        sys.exit("h2_progs: %s: %d ints, its static_assert says %d" % (path, at, size))
    return members, at


def ctype_of(ev):
    return "glm::vec3" if ev == EV_VECTOR else "float" if ev == EV_FLOAT else "int"


def def_for_member(name, ofs, defs, kw):
    """The def a member at ofs is named after (its sanitized name, or that name + `_<ofs>`; an array's: its first
    element's def, `name[0]`, an array of one included), or None."""
    for d in defs:
        s = sanitize(d.name[:-3] if d.name.endswith("[0]") else d.name, kw)
        if name in (s, "%s_%d" % (s, ofs)):
            return d
    return None


def parse_table(path):
    text = open(path, encoding="utf-8").read()
    fs = text[text.index("qcpp_functions["):text.index("};", text.index("qcpp_functions["))]
    funcs = re.findall(r'^\t\{"([^"]*)", (nullptr|&qct::(\w+))\},$', fs, re.M)
    fl = text[text.index("qcpp_fields["):text.index("};", text.index("qcpp_fields["))]
    fields = [(n, int(o), int(t)) for n, o, t in re.findall(r'^\t\{"([^"]*)", (\d+), (\d+)\},$', fl, re.M)]
    m = re.search(r"qcpp_progs = \{0x([0-9a-f]+)u, (\d+), (\d+), (\d+), (\d+), qcpp_functions, qcpp_fields\};", text)
    return funcs, fields, tuple(int(x) for x in m.groups()[1:]) if m else None


def check(progs, outdir, kw):
    """The disagreements between progs and the translation's headers and table (empty: they agree)."""
    bad = []
    gm, gsize = parse_members(os.path.join(outdir, "qc_globals.h"), "qglobals")
    if gsize != progs.numglobals:
        bad.append("qc_globals.h: %d ints, the progs has %d globals" % (gsize, progs.numglobals))
    for n, t, dims, o in gm:
        d = def_for_member(n, o, progs.gdefs_at.get(o, []), kw)
        if not d:
            bad.append("qc_globals.h: %s at %d: no global def of that name there (%s)" % (n, o, progs.gdefs_at.get(o)))
        elif ctype_of(d.type) != t:
            bad.append("qc_globals.h: %s at %d is %s, its def %s" % (n, o, t, d))
    fm, fsize = parse_members(os.path.join(outdir, "qc_fields.h"), "qfields")
    if fsize != progs.entityfields:
        bad.append("qc_fields.h: %d ints, the progs has %d entity fields" % (fsize, progs.entityfields))
    for n, t, dims, o in fm:
        d = def_for_member(n, o, progs.fdefs_at.get(o, []), kw)
        if not d:
            bad.append("qc_fields.h: %s at %d: no field def of that name there" % (n, o))
        elif ctype_of(d.type) != t or dims:
            bad.append("qc_fields.h: %s at %d is %s%s, its def %s" % (n, o, t, dims, d))
    funcs, fields, counts = parse_table(os.path.join(outdir, "qc_table.cpp"))
    if len(funcs) != len(progs.functions):
        bad.append("qc_table.cpp: %d function rows, the progs has %d functions" % (len(funcs), len(progs.functions)))
    for k, ((name, fn, thunk), f) in enumerate(zip(funcs, progs.functions)):
        if name != f.name:
            bad.append("qc_table.cpp: function %d is %r, the progs' %r" % (k, name, f.name))
        if (fn == "nullptr") != (f.first <= 0):
            bad.append("qc_table.cpp: function %d %s: %s, its first statement %d" % (k, name, fn, f.first))
        if thunk and thunk != sanitize(f.name, kw) and not thunk.startswith(sanitize(f.name, kw) + "_"):
            bad.append("qc_table.cpp: function %d %s: thunk qct::%s" % (k, name, thunk))
    if len(fields) != len(progs.fielddefs):
        bad.append("qc_table.cpp: %d field rows, the progs has %d field defs" % (len(fields), len(progs.fielddefs)))
    for k, (row, d) in enumerate(zip(fields, progs.fielddefs)):
        if row != (d.name, d.ofs, d.type):
            bad.append("qc_table.cpp: field %d is %s, the progs' %s" % (k, row, d))
    if counts != (progs.numstatements, len(progs.functions), progs.numglobals, len(progs.fielddefs)):
        bad.append("qc_table.cpp: qcpp_progs counts %s, the progs' %s" % (counts, (
            progs.numstatements, len(progs.functions), progs.numglobals, len(progs.fielddefs))))
    return bad, gm, fm, funcs


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    progs = load(sys.argv[1])
    kw = keywords(os.path.join(os.path.dirname(os.path.abspath(__file__)), "qcc_cpp.c"))
    if not kw:
        sys.exit("h2_progs: no cg_keywords in qcc_cpp.c beside this script")
    bad, gm, fm, funcs = check(progs, sys.argv[2], kw)
    for b in bad[:20]:
        print("h2_progs: " + b)
    print("h2_progs: %s: %d globals (%d defs, %d members), %d fields (%d defs, %d members), %d functions (%d builtins)"
          ": %s" % (os.path.basename(sys.argv[1]), progs.numglobals, len(progs.globaldefs), len(gm),
                    progs.entityfields, len(progs.fielddefs), len(fm), len(progs.functions),
                    sum(1 for f in progs.functions[1:] if f.first <= 0),
                    "agree" if not bad else "%d disagreements" % len(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
