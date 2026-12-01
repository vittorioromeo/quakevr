#!/usr/bin/env python3
"""game_strs.py <files|dirs> [--dry] -- GAME_CPP_IDIOMS.md step 8: the string immediates named.

The translation reads a QuakeC string immediate as `QSTR(ofs, "text")` (the int in the global slot at ofs: the
string_t the engine stored there at load) or, where a Str is wanted, `QSTRS(ofs, "text")` (`game::Str::imm (ofs)`).
This names each one per file: the file's `namespace qstr` (inside its anonymous namespace, beside g / fld / qb / fnum;
game_unity.py renames it per group member) gets one constant per distinct immediate,

    constexpr game::StrImm monster_army {53425}; // "monster_army"

(game_types.h's StrImm: the same slot, read each time it is used, so the value is exactly what QSTR read), and

    QSTRS(o, "t")             -> qstr::t
    QSTR(o, "t")              -> qstr::t.id ()          (the int, where the translation wanted one)
    Str (QSTR(o, "t"))        -> qstr::t                (a StrImm converts to Str)
    QCPP_SEQ/SNE/SNOT(.., QSTR(o, "t")) -> qstr::t      (game_types.h's qcpp_i (StrImm))
    QF(QSTR(o, "t"))          -> qstr::t.bits ()

The name comes from the text (its words lowercased and joined by `_`, at most 6 words / 40 characters; `\\n` is
`nl`; a text with no letters or digits spells its characters: `empty`, `space`, `rp_pct_lp`); a second immediate
with the same name in the file gets `_2`, `_3`. The QSTR text is the generator's (a long one cut with "..."): the
comment quotes it; the value never depends on it. Idempotent: a file's existing qstr names are kept and new immediates
added (after a merge, rerun it on the file). Skips game_defs/game_table/game_frames/game_gview_check and comment lines.
"""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
GAME = os.path.join(ROOT, "Quake", "game")
SKIP = {"game_defs.cpp", "game_table.cpp", "game_frames.cpp", "game_gview_check.cpp"}

IMM = re.compile(r'\bQSTR(S?)\((\d+), "((?:[^"\\\n]|\\.)*)"\)')
ENTRY = re.compile(r'^constexpr game::StrImm (\w+) \{(\d+)\}; // ')

KEYWORDS = set("""alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t char16_t char32_t
class compl concept const consteval constexpr constinit const_cast continue co_await co_return co_yield decltype default
delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable
namespace new noexcept not not_eq nullptr operator or or_eq private protected public register reinterpret_cast requires
return short signed sizeof static static_assert static_cast struct switch template this thread_local throw true try
typedef typeid typename union unsigned using virtual void volatile wchar_t while xor xor_eq
near far small interface min max errno stdin stdout stderr assert offsetof unix linux i386 id str bits""".split())

SYMBOLS = {" ": "space", "=": "eq", "%": "pct", ":": "colon", "(": "lp", ")": "rp", ",": "comma", ".": "dot",
           "/": "slash", "-": "dash", "+": "plus", "*": "star", "'": "quote", '"': "dquote", "!": "bang", "?": "qmark",
           "[": "lb", "]": "rb", "{": "lc", "}": "rc", "<": "lt", ">": "gt", "#": "hash", "$": "dollar", "&": "amp",
           "|": "bar", "^": "caret", "~": "tilde", ";": "semi", "@": "at", "_": "us", "\\": "bslash", "\t": "tab"}


def base_name(text):
    if text == "":
        return "empty"
    t = text.replace("\\n", " nl ")
    words = re.findall(r"[A-Za-z0-9]+", re.sub(r"\\(?:x[0-9a-fA-F]+|[0-7]{1,3}|.)", " ", t))
    if not words:
        raw = re.sub(r"\\(?:x[0-9a-fA-F]+|[0-7]{1,3})", "#", text).replace("\\t", "\t").replace('\\"', '"')
        raw = raw.replace("\\\\", "\\")
        words = [SYMBOLS.get(c, "c%02x" % (ord(c) & 0xFF)) for c in raw][:6]
    name = ""
    for w in words[:6]:
        if name and len(name) + 1 + len(w) > 40:
            break
        name = (name + "_" + w.lower()) if name else w.lower()[:40]
    if name[0].isdigit():
        name = "n" + name
    if name in KEYWORDS:
        name += "_"
    return name


def comment(text):
    q = text if len(text) <= 60 else text[:57] + "..."
    return '"%s"' % q


def spans(line, macro):
    """[start, end) of each `macro(...)` call's parentheses in line (balanced; strings skipped)."""
    out = []
    for m in re.finditer(r"\b%s\(" % macro, line):
        depth, k, instr = 0, m.end() - 1, False
        while k < len(line):
            c = line[k]
            if instr:
                if c == "\\":
                    k += 1
                elif c == '"':
                    instr = False
            elif c == '"':
                instr = True
            elif c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    out.append((m.end(), k))
                    break
            k += 1
    return out


def tidy(line):
    line = re.sub(r"\b(?:game::)?Str \(qstr::(\w+)(?:\.id \(\))?\)", r"qstr::\1", line)
    line = re.sub(r"\bQF\(qstr::(\w+)\.id \(\)\)", r"qstr::\1.bits ()", line)
    for macro in ("QCPP_SEQ", "QCPP_SNE", "QCPP_SNOT"):
        while True:
            changed = False
            for a, b in reversed(spans(line, macro)):
                inner = re.sub(r"qstr::(\w+)\.id \(\)", r"qstr::\1", line[a:b])
                if inner != line[a:b]:
                    line = line[:a] + inner + line[b:]
                    changed = True
            if not changed:
                break
    return line


def convert(path, dry):
    text = open(path, encoding="utf-8", newline="").read()
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    # the file's existing constants (a rerun after a merge keeps their names)
    names, byofs = {}, {}
    ns_start = ns_end = None
    for k, l in enumerate(lines):
        if l == "namespace qstr":
            ns_start = k
        elif ns_start is not None and ns_end is None and l == "} // namespace qstr":
            ns_end = k
        elif ns_start is not None and ns_end is None:
            m = ENTRY.match(l)
            if m:
                names[m.group(1)] = (int(m.group(2)), l[m.end():])
                byofs[int(m.group(2))] = m.group(1)
    count = 0

    def name_for(ofs, txt):
        if ofs in byofs:
            return byofs[ofs]
        b = base_name(txt)
        n, k = b, 2
        while n in names:
            n, k = "%s_%d" % (b, k), k + 1
        names[n] = (ofs, comment(txt))
        byofs[ofs] = n
        return n

    def repl(m):
        nonlocal count
        count += 1
        n = name_for(int(m.group(2)), m.group(3))
        return "qstr::%s" % n if m.group(1) else "qstr::%s.id ()" % n

    for k, l in enumerate(lines):
        if l.lstrip().startswith("//") or "QSTR" not in l or (ns_start is not None and ns_start <= k <= (ns_end or k)):
            continue
        new = IMM.sub(repl, l)
        if new != l:
            lines[k] = tidy(new)
    if not count:
        return 0
    block = ["namespace qstr", "{"] + ["constexpr game::StrImm %s {%d}; // %s" % (n, names[n][0], names[n][1])
                                       for n in sorted(names)] + ["} // namespace qstr"]
    if ns_start is not None:
        lines[ns_start:ns_end + 1] = block
    else:
        head = "// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)"
        at = None
        for tag in ("} // namespace fnum", "} // namespace qb", "} // namespace fld", "} // namespace g"):
            if tag in lines:
                at = lines.index(tag) + 1
                break
        if at is not None:
            lines[at:at] = [head] + block
        else:
            inc = max(k for k, l in enumerate(lines) if l.startswith("#include"))
            lines[inc + 1:inc + 1] = ["", "namespace", "{", head] + block + ["} // namespace"]
    if not dry:
        open(path, "w", encoding="utf-8", newline="").write(nl.join(lines))
    return count


def files(args):
    for a in args:
        p = os.path.abspath(a)
        if os.path.isdir(p):
            for d, _, fs in os.walk(p):
                if os.path.basename(d) in ("decls", "gview"):
                    continue
                for f in sorted(fs):
                    if f.endswith(".cpp") and f not in SKIP:
                        yield os.path.join(d, f)
        elif p.endswith(".cpp") and os.path.basename(p) not in SKIP:
            yield p


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    dry = "--dry" in sys.argv
    top = "--top" in sys.argv  # a directory's own files only (Quake/game's top level without the mod folders)
    total = nfiles = 0
    for p in files(args):
        if top and os.path.dirname(p) not in [os.path.abspath(a) for a in args]:
            continue
        n = convert(p, dry)
        if n:
            total += n
            nfiles += 1
    print("game_strs: %d immediates named in %d files%s" % (total, nfiles, " (dry)" if dry else ""))


if __name__ == "__main__":
    main()
