#!/usr/bin/env python3
"""Moves the GLSL that stands in C strings and macros into files under Quake/shaders, as it is.

Quake/shaders/moved.txt says which string goes into which file (its head has the grammar): shader_merge.py and merge_next.py read it
through read_table(). `next` still has the strings when this tree has empty ones: --ref takes them from a commit.

  shader_move.py                              write the files (after --empty: the numbers alone)
  shader_move.py --check                      do the files still say what the strings say, and is there a text in C that no line of moved.txt names?
                                              (after --empty: are the strings empty, the numbers the same)
  shader_move.py --empty                      if the files say what the strings say: leave an empty string under each old name, its file named beside it
                                              (again, after a merge: those that came back and are what their file says; the others are named)
  shader_move.py --ref next --out <folder>    the files as a commit's strings give them, into another folder
  shader_move.py --prove <dumps> --out <folder> [--sdk <Vulkan SDK>]
        the proof: every word of each text, in every #if; then every stage that shader_dump.py's runs gave the driver, and those no run
        makes, as SPIR-V from the string and from the file, both through glsl_to_vk.py, names stripped: the same (about five minutes)
  shader_move.py --faults <dumps> --out <folder>   the same with three faults planted in the files: each must be found
"""
import argparse, collections, concurrent.futures, hashlib, json, os, re, struct, subprocess, sys

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, "..", "..", "..")).replace("\\", "/")
TABLE = "Quake/shaders/moved.txt"
NUMBERS = "common/constants.glsl"
STAGES = ("vert", "frag", "comp")
SAME_NUMBER = {"numStyles": "MAX_LIGHTSTYLES"}  # vr_envmap.cpp's count of a C array that has MAX_LIGHTSTYLES of them


class Bad(Exception):
    pass


# ---- the table

# file "-": stands in its users' files; "!": a text that stays in C, the name and why; source "=": text is a line of the file itself
Row = collections.namedtuple("Row", "file source text line")


def read_table(text):
    rows = []
    for n, line in enumerate(text.split("\n"), 1):
        if line.strip() and not line.startswith("#"):
            f = line.split(None, 2)
            if len(f) != 3:
                raise Bad(f"{TABLE}:{n}: a line has three columns")
            rows.append(Row(f[0], f[1], f[2].strip(), n))
    return rows


# ---- C strings

TOKEN = re.compile(r'''(?P<comment>//(?:\\\n|[^\n])*|/\*.*?\*/)|(?P<raw>R"(?P<d>[^\s()\\]{0,16})\((?P<r>.*?)\)(?P=d)")|(?P<str>"(?:[^"\\\n]|\\.)*")
    |(?P<join>\\\n)|(?P<nl>\n)|(?P<dir>(?<=\n)[ \t]*\#[^\n]*)|(?P<id>[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)|(?P<num>\d[\w.]*)|(?P<sp>[ \t\r]+)|(?P<p>.)''', re.S | re.X)
Token = collections.namedtuple("Token", "kind text line end")
ESCAPES = {"n": "\n", "t": "\t", '"': '"', "\\": "\\", "'": "'", "0": "\0", "r": "\r"}


def lex(text, at, line):
    while at < len(text):
        m = TOKEN.match(text, at)
        kind = m.lastgroup if m.lastgroup not in ("d", "r") else "raw"
        if m["raw"] is not None:
            kind = "raw"
        said = m["r"] if kind == "raw" else m[0]
        yield Token(kind, said, line, m.end())
        line += m[0].count("\n")
        at = m.end()


def unquoted(s):
    return re.sub(r"\\(.)", lambda m: ESCAPES[m[1]], s[1:-1])


LITERAL = re.compile(r'''//(?:\\\n|[^\n])*|/\*.*?\*/|R"(?P<d>[^\s()\\]{0,16})\((?P<raw>.*?)\)(?P=d)"|"(?P<str>(?:[^"\\\n]|\\.)*)"|'(?:[^'\\\n]|\\.)[^'\n]{0,6}?\'''', re.S)
KINDS = r"(?:[iub]?vec[234]|mat[234](?:x[234])?|[iu]?(?:sampler|image)(?:1D|2D|3D|Cube|Buffer)\w*)"
# What is a shader's text: a main that does something, a declaration, a block. Not the engine's empty stages, nor the lines it puts above a text.
SHADER = re.compile(rf"\bvoid\s+main\s*\(\s*(?:void)?\s*\)(?!\s*\{{\s*\}})|^[ \t]*(?:layout\s*\([^)]*\)\s*)?(?:\w+[ \t]+){{0,4}}{KINDS}[ \t]+\w+\s*[(;=\[]"
                    rf"|\b(?:buffer|uniform)\s+\w+\s*\{{", re.M)
MAYBE = r"main *\(|vec[234][^_A-Za-z0-9]|mat[234][^_A-Za-z0-9]|mat[234]x[234]|(sampler|image)(1D|2D|3D|Cube|Buffer)|(buffer|uniform) +[A-Za-z_0-9]+ *($|\{|\\n)"  # (of a line: git grep's)
# A line of code: enough in the files that the table names, where a piece may be statements alone.
STATEMENT = re.compile(r"[;{}][ \t]*(?://[^\n]*)?\n")
EMPTY_MAIN = re.compile(r"\bvoid\s+main\s*\(\s*(?:void)?\s*\)\s*\{\s*\}")
CODE = (".c", ".cc", ".cpp", ".cxx", ".h", ".hpp", ".inc", ".inl")


class Def:
    """One old name: a macro, a variable or a function that returns a text."""
    def __init__(self, source, name, params, tokens, above, span):
        self.source, self.name, self.params, self.tokens, self.above, self.span = source, name, params, tokens, above, span


def said_above(text, at):
    """The comment that stands right above a definition."""
    lines, out = text[:at].split("\n")[:-1], []
    while lines:
        line = lines.pop()
        if line.strip().startswith("//"):
            out.insert(0, line.strip())
        elif line.rstrip().endswith("*/") and not out:
            block = [line]
            while "/*" not in block[0] and lines:
                block.insert(0, lines.pop())
            return ["\n".join(block).strip()] if "Copyright" not in block[0] + "".join(block[1:3]) else []
        else:
            break
    return out


class Sources:
    """The C side: a tree's files, or a commit's."""
    def __init__(self, tree, ref=None):
        self.tree, self.ref, self.texts, self.defs, self.values = tree, ref, {}, {}, {}

    def read(self, path):
        if path not in self.texts:
            if self.ref:
                r = subprocess.run(["git", "-C", self.tree, "show", f"{self.ref}:{path}"], capture_output=True)
                if r.returncode:
                    raise Bad(f"{path}: not in {self.ref}")
                raw = r.stdout
            else:
                try:
                    with open(f"{self.tree}/{path}", "rb") as f:
                        raw = f.read()
                except OSError as e:
                    raise Bad(f"{path}: {e.strerror}")
            self.texts[path] = raw.decode("utf-8").replace("\r\n", "\n")
        return self.texts[path]

    def find(self, source, name):
        if (source, name) not in self.defs:
            self.defs[(source, name)] = self.parse(source, name)
        return self.defs[(source, name)]

    def parse(self, source, name):
        text, bare = self.read(source), re.escape(name.replace("()", "").split("::")[-1])
        if name.endswith("()"):
            m = re.search(rf"\b{bare}\s*\((?:void)?\)\s*\{{(?:(?!\n\}}).)*?\breturn\b", text, re.S)
            kind = ";"
        elif m := re.search(rf"^[ \t]*#[ \t]*define[ \t]+{bare}(?:\((?P<params>[^)]*)\))?(?=[\s\\])", text, re.M):
            kind = "nl"
        else:
            m = re.search(rf"\b(?:char|GLchar)\b[\w \t*:]*\b{bare}\s*(?:\[\s*\])?\s*=", text)
            kind = ";"
        if not m:
            return None
        tokens, end = [], m.end()
        for t in lex(text, m.end(), text.count("\n", 0, m.end()) + 1):
            if t.kind == "nl" and kind == "nl" or t.kind == "p" and t.text == kind:
                break
            end = t.end
            if t.kind not in ("sp", "join", "nl"):
                tokens.append(t)
        else:
            raise Bad(f"{source}: {name} has no end")
        if kind == ";":  # a remark behind the semicolon belongs to it
            rest = re.match(r";[ \t]*(//[^\n]*)", text[end:])
            if rest:
                tokens.append(Token("comment", rest[1], tokens[-1].line, 0))
        params = [p.strip() for p in m["params"].split(",")] if kind == "nl" and m["params"] is not None else None
        return Def(source, name, params, tokens, said_above(text, text.rfind("\n", 0, m.start() + 1) + 1), (m.end(), end))

    def with_line(self, what, where):
        """The C files that have such a line."""
        r = subprocess.run(["git", "-C", self.tree, "grep", "-lIE", *([] if self.ref else ["--no-index", "--exclude-standard"]), "-e", what, *([self.ref] if self.ref else []), "--", where],
                           capture_output=True, text=True)
        if r.returncode > 1:
            raise Bad(f"git grep: {r.stderr.strip()}")
        return {p for x in r.stdout.splitlines() if (p := x[len(self.ref) + 1:] if self.ref else x).endswith(CODE)}

    def fetch(self, paths):
        """A commit's files with one call of git (a hundred calls take minutes on a busy PC)."""
        want = [p for p in paths if p not in self.texts] if self.ref else []
        if want:
            r = subprocess.run(["git", "-C", self.tree, "cat-file", "--batch"], input="".join(f"{self.ref}:{p}\n" for p in want).encode(), capture_output=True)
            at = 0
            for p in want:
                end = r.stdout.find(b"\n", at)
                head = r.stdout[at:end].split()
                if len(head) != 3 or head[1] != b"blob":  # (read() says which one isn't there)
                    at = end + 1
                    continue
                at = end + 1 + int(head[2])
                self.texts[p] = r.stdout[end + 1:at].decode("utf-8").replace("\r\n", "\n")
                at += 1

    def number(self, source, name):
        if (source, name) not in self.values:
            m = re.search(rf"^[ \t]*#[ \t]*define[ \t]+{name}[ \t]+(?:\\\n[ \t]*)?([\w.]+)", self.read(source), re.M)
            self.values[(source, name)] = m[1] if m else None
        return self.values[(source, name)]


# ---- from strings to files

def plain_comment(c):
    """A C comment as lines of GLSL ones, without the marks that say what is Quake VR's in Ironwail's files."""
    if c.startswith("/*"):
        lines = [re.sub(r"^\s*\*?\s?", "", x).rstrip().rstrip("\\").rstrip() for x in c[2:-2].split("\n")]
        lines = [x for i, x in enumerate(lines) if x or 0 < i < len(lines) - 1]
    else:
        lines = [c.replace("\\\n", " ")[2:].strip()]
    if lines:
        lines[0] = re.sub(r"^QVR(?: (?:BEGIN|END))?\b(?:[:.,]\s*|\s+(?=\()|$)", "", lines[0].strip())
    if not any(lines) or re.match(r"clang-format|closes the Quake VR #if|/+$", lines[0]):
        return []
    return lines


class Said(str):
    """A line that was a C comment."""


class Writer:
    def __init__(self):
        self.lines, self.now, self.held = [], "", []

    def text(self, s):
        parts = s.split("\n")
        for i, p in enumerate(parts):
            self.now += p
            if i < len(parts) - 1:
                self.flush()

    def flush(self):
        line, self.now = self.now, ""
        if not re.fullmatch(r"\s*#\s*define\s+(\w+)\s+\1\s*", line):  # `#define N QS_STRINGIFY (N)`: constants.glsl has it
            self.lines.append(line)
            held, self.held = self.held, []
            for c in held:
                self.beside(c)
        self.held = []

    def above(self, lines):
        at = len(self.lines)
        self.lines[at:at] = [Said(("// " + x).rstrip()) for x in lines]

    def beside(self, lines):
        """A remark behind the last line, or above it where it can't stand there."""
        last = self.lines[-1] if self.lines else ""
        said = " ".join(lines)
        if said.lower() in re.sub(r"\bQVR: ", "", last).lower():
            return
        start = len(self.lines) - 1
        while start > 0 and self.lines[start - 1].endswith("\\"):
            start -= 1
        if not last.strip():
            self.above(lines)
        elif len(lines) > 1 or "//" in last or last.endswith("\\") or start < len(self.lines) - 1 or len(last) + len(said) > 200:
            self.lines[start:start] = [Said("// " + x) for x in lines]
        else:
            self.lines[-1] = f"{last.rstrip()} // {said}"


def once_said(lines):
    """Without the C comments that a line close by says too."""
    def bare(x):
        return re.sub(r"\W+", " ", x.replace("QVR:", "")).strip().lower()
    out = []
    for i, x in enumerate(lines):
        near = lines[max(i - 1, 0):i] + lines[i + 1:i + 6]
        if not isinstance(x, Said) or len(bare(x)) < 12 or not any(bare(x) in bare(y) and not (isinstance(y, Said) and y == x and i) for y in near):
            out.append(x)
    return out


Symbol = collections.namedtuple("Symbol", "name")  # a parameter of a macro that has a file: the name its user defines


class Mover:
    def __init__(self, sources, rows):
        self.src, self.rows, self.files, self.home = sources, rows, collections.OrderedDict(), {}
        self.numbers, self.macros, self.many = collections.OrderedDict(), {}, set()
        self.stay = {(r.source, r.text.split()[0]) for r in rows if r.file == "!"}
        self.rows = rows = [r for r in rows if r.file != "!"]
        sources.fetch(list(dict.fromkeys(r.source for r in rows if r.source != "=")))
        for r in rows:
            if r.file != "-":
                self.files.setdefault(r.file, []).append(r)
            if r.file == NUMBERS:
                # An optional constant can disappear with its ported owner.
                # Historical references still need the old binding numbers.
                name = r.text.removesuffix("?")
                if name == r.text or sources.number(r.source, name) is not None:
                    self.numbers[name] = r.source
            elif r.source != "=" and re.fullmatch(r"[\w:]+(\(\))?", r.text):
                key = (r.source, r.text)
                if key not in self.home or r.file.endswith(".glsl"):
                    self.home[key] = r.file
                self.macros.setdefault(r.text, key)
        for f in self.files:  # a macro with parameters that one stage uses twice is defined twice there
            if f.endswith(STAGES):
                uses = collections.Counter()
                try:
                    for r in self.files[f]:
                        if r.source != "=":
                            self.value(r.source, r.text, uses=uses)
                except Bad:  # (file() says it, when the file is asked for)
                    pass
                self.many |= {n for n, c in uses.items() if c > 1}

    def known(self, source, name):
        """The definition that a name in a string expression means, or None."""
        key = (source, name) if (source, name) in self.home else self.macros.get(name)
        if key:
            d = self.src.find(*key)
            if not d:
                raise Bad(f"{key[0]}: {name}, a name of {TABLE}, isn't there")
            return d
        for path in dict.fromkeys(r.source for r in self.rows if r.source not in ("=", "-") and r.source.endswith((".h", ".cpp"))):
            d = self.src.find(path, name)
            if d and any(t.kind in ("str", "raw", "id") for t in d.tokens):
                raise Bad(f"{path}: {name} is used in a shader's text and has no line in {TABLE}")
        return None

    def walk(self, d, tokens, env, on):
        """Calls on.text, on.comment, on.use, on.number, on.branch for the pieces of a string expression."""
        i = 0
        while i < len(tokens):
            t = tokens[i]
            i += 1
            if t.kind == "str":
                on.text(unquoted(t.text), t)
            elif t.kind == "raw":
                on.text(t.text, t)
            elif t.kind == "comment":
                on.comment(t)
            elif t.kind == "dir":
                m = re.match(r'\s*#\s*(\w+)\s*(.*?)\s*(//.*)?$', t.text)
                if m[1] == "include":
                    inner = os.path.dirname(d.source) + "/external/" + m[2].strip('"')
                    for x in lex(self.src.read(inner), 0, 1):
                        if x.kind == "raw":
                            on.text(x.text, x)
                elif (m[1], m[2]) in (("ifndef", "__ANDROID__"), ("ifdef", "__ANDROID__"), ("else", ""), ("endif", "")):
                    on.branch(m[1], t, m[3])
                else:
                    raise Bad(f"{d.source}:{t.line}: {t.text.strip()} in {d.name}")
            elif t.kind == "p" and t.text == "#":
                arg, i = tokens[i], i + 1
                on.word(env[arg.text])
            elif t.kind == "p" and t.text in "+{},":
                pass
            elif t.kind == "id" and i < len(tokens) and tokens[i].text == "(":
                args, depth, k = [[]], 0, i
                while True:
                    a = tokens[k]
                    depth += (a.text == "(" and a.kind == "p") - (a.text == ")" and a.kind == "p")
                    if depth == 0:
                        break
                    if a.kind == "p" and a.text == "," and depth == 1:
                        args.append([])
                    elif k > i:
                        args[-1].append(a)
                    k += 1
                i = k + 1
                if t.text in ("QS_STRINGIFY", "za::toString"):
                    name = args[0][0].text
                    on.word(env[name]) if name in env else on.number(SAME_NUMBER.get(name, name), t, d)
                else:
                    on.use(self.need(d, t), [(a, env) for a in args], t)
            elif t.kind == "id" and t.text in env:
                on.param(env[t.text], d)
            elif t.kind == "id":
                on.use(self.need(d, t), None, t)
            else:
                raise Bad(f"{d.source}:{t.line}: {t.text!r} in {d.name}")

    def need(self, d, t):
        found = self.known(d.source, t.text)
        if not found:
            raise Bad(f"{d.source}:{t.line}: {t.text} in {d.name}: not known")
        return found

    def expression(self, source, text):
        """(definition, tokens) of a row: a name's own text, or a call."""
        if re.fullmatch(r"[\w:]+(\(\))?", text):
            d = self.src.find(source, text)
            if not d:
                raise Bad(f"{source}: {text}, a name of {TABLE}, isn't there")
            return d, d.tokens
        tokens = [t for t in lex(text, 0, 0) if t.kind != "sp"]
        return Def(source, text, None, tokens, [], None), tokens

    def value(self, source, text, android=False, uses=None):
        """The string as the C compiler makes it."""
        mover, out = self, []

        class On:
            live = [True]
            def text(self, s, t):
                if all(self.live):
                    out.append(s)
            def comment(self, t):
                pass
            def branch(self, what, t, said):
                if what == "endif":
                    self.live = self.live[:-1]
                elif what == "else":
                    self.live = self.live[:-1] + [not self.live[-1]]
                else:
                    self.live = self.live + [android == (what == "ifdef")]
            def number(self, name, t, d):
                self.text(mover.number(name, d), t)
            def word(self, arg):
                tokens, env = arg
                if len(tokens) == 1 and tokens[0].text in env:
                    return self.word(env[tokens[0].text])
                self.text("".join(t.text for t in tokens), None)
            def param(self, arg, d):
                mover.walk(d, arg[0], arg[1], self)
            def use(self, d, args, t):
                if uses is not None and args:
                    uses[d.name] += 1
                mover.walk(d, d.tokens, dict(zip(d.params or [], args or [])), self)

        d, tokens = self.expression(source, text)
        self.walk(d, tokens, {}, On())
        return "".join(out)

    def number(self, name, d):
        if name not in self.numbers:
            raise Bad(f"{d.source}: {name}, a number in {d.name}, has no line in {TABLE} ({NUMBERS})")
        v = self.src.number(self.numbers[name], name)
        if v is None:
            raise Bad(f"{self.numbers[name]}: {name}, a number of {TABLE}, isn't there")
        return v

    def file(self, name):
        """The text of a file."""
        if name == NUMBERS:
            out = ["// Numbers that C and the shaders share: shader_move.py --check compares them.", "#pragma once"]
            for n, s in self.numbers.items():
                value = self.src.number(s, n)
                if value is None:
                    raise Bad(f"{s}: {n}, a number of {TABLE}, isn't there")
                out.append(f"#define {n} {value} // {s}")
            return "\n".join(out) + "\n"
        mover, w, wants = self, Writer(), []

        class On:
            last = 0
            word_end = None  # the number just written: C may put a letter behind it
            def text(self, s, t):
                if self.word_end and w.now.endswith(self.word_end) and re.match(r"\w", s):
                    if not re.match(r"u\b", s):
                        raise Bad(f"{name}: {self.word_end} and {s[:20]!r} make one word")
                    w.now, s = w.now[:-len(self.word_end)] + f"uint({self.word_end})", s[1:]
                self.word_end = None
                w.text(s)
                self.last = t.line + t.text.count("\n") if t else self.last
            def comment(self, t):
                said = plain_comment(t.text)
                if not said:
                    pass
                elif w.now:
                    w.held.append(said)
                elif t.line == self.last and w.lines:
                    w.beside(said)
                else:
                    w.above(said)
            def branch(self, what, t, said):
                w.text({"ifndef": "#ifndef QVR_QUEST", "ifdef": "#ifdef QVR_QUEST"}.get(what, "#" + what) + "\n")
                if said and what not in ("endif", "else") and plain_comment(said):
                    w.beside(plain_comment(said))
                self.last = t.line
            def number(self, n, t, d):
                mover.number(n, d)
                if re.search(r"\w$", w.now):
                    raise Bad(f"{name}: {w.now[-20:]!r} and {n} make one word")
                w.text(n)
                self.word_end = n
                wants.append(n)
            def word(self, arg):
                if isinstance(arg, Symbol):
                    w.text(arg.name)
                elif len(arg[0]) == 1 and arg[0][0].text in arg[1]:
                    self.word(arg[1][arg[0][0].text])
                else:
                    w.text("".join(t.text for t in arg[0]))
            def param(self, arg, d):
                self.word(arg) if isinstance(arg, Symbol) else mover.walk(d, arg[0], arg[1], self)
            def use(self, d, args, t):
                home = mover.home[(d.source, d.name)] if d.source != name else "-"
                if home == "-":
                    if not w.now and d.above:
                        for c in d.above:
                            w.above(plain_comment(c))
                    self.last = 0
                    mover.walk(d, d.tokens, dict(zip(d.params or [], args or [])), self)
                else:
                    if w.now:
                        raise Bad(f"{d.source}: {d.name} has a file and stands inside a line of {name}")
                    for p, a in zip(d.params or [], args or []):
                        inner = Writer()
                        parameter(inner, a, self, d)
                        sym = symbol(d, p)
                        w.text((f"#undef {sym}\n" if d.name in mover.many else "") + f"#define {sym} {inner.now}\n")
                    w.text(f'#include "{home}"\n')
                self.last = t.line

        def parameter(inner, arg, on, d):
            """What a macro's user gives for a parameter, written into `inner`."""
            nonlocal w
            w, keep = inner, w
            try:
                on.param(arg, d) if any(t.kind == "str" or t.text == "QS_STRINGIFY" for t in arg[0]) else on.word(arg)
            finally:
                w = keep
            if inner.lines:
                raise Bad(f"{d.source}: {d.name} has a file, and lines for a parameter in {name}")

        on = On()
        for r in self.files[name]:
            if r.source == "=":
                w.text(r.text + "\n")
                continue
            d, tokens = self.expression(r.source, r.text)
            if (r.source, r.text) in self.home and self.home[(r.source, r.text)] != name:
                on.use(d, None, Token("id", r.text, 0, 0))
                continue
            for c in d.above:
                w.above(plain_comment(c))
            on.last = 0
            self.walk(d, tokens, {p: Symbol(symbol(d, p)) for p in d.params or []}, on)
            if w.now and not name.endswith(".glsl"):
                raise Bad(f"{r.source}: {r.text} doesn't end with its line")
            w.text("\n" if w.now else "")
        lines = [x.rstrip() if not x.rstrip().endswith("\\") else x for x in once_said(w.lines) if not re.match(r"#version\b", x)]
        top = 0
        while top < len(lines) and (not lines[top] or lines[top].startswith("//")):
            top += 1
        head = [x for x in lines[:top] if x]
        if wants:
            head.append(f'#include "{NUMBERS}"')
        return "\n".join(head + lines[top:]).rstrip("\n") + "\n"


def symbol(d, p):
    return re.sub(r"_GLSL$", "", d.name) + "_" + p.upper()


# ---- the four commands on the files

def every_file(mover):
    out, errors = collections.OrderedDict(), []
    for f in mover.files:
        try:
            out[f] = mover.file(f)
        except Bad as e:
            errors.append(str(e))
    if errors:
        raise Bad("\n".join(dict.fromkeys(errors)))
    return out


def is_empty(d):
    return all(t.kind == "comment" or t.kind == "str" and t.text == '""' or t.kind == "p" and t.text in "{}" for t in d.tokens)


def text_macros(text):
    """Where the macros stand that are strings and nothing else."""
    spans = [m.span(1) for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+\w+(?:\([^)]*\))?((?:\\\n|[^\n])*)", text, re.M)]
    return [(a, b) for a, b in spans if not re.search(r"[;=]", LITERAL.sub("", text[a:b]))]


def strays(mover):
    """The shaders' texts in C that no line of the table names: a merge of `next` brought them, and --empty would leave them there."""
    known, out, closely = collections.defaultdict(list), [], mover.src.with_line('"', "Quake/*glsl*.h")
    for source, name in mover.home:
        try:
            d = mover.src.find(source, name)
        except Bad:  # (its file is gone)
            d = None
        if d:
            known[source].append(d.span)
            closely.add(source)
    paths = sorted(closely | mover.src.with_line(MAYBE, "Quake"))
    mover.src.fetch(paths)
    for path in paths:
        text = mover.src.read(path)
        found, macros = [], text_macros(text) if path in closely else []
        for m in LITERAL.finditer(text):
            said = m["raw"] if m["raw"] is not None else re.sub(r"\\[nt]", "\n", m["str"] or "")
            is_text = SHADER.search(said) or path in closely and STATEMENT.search(EMPTY_MAIN.sub("", said)) or said and any(a <= m.start() < b for a, b in macros)
            if is_text and not any(a <= m.start() < b for a, b in known[path]):
                found.append(m.start())
        code, last = LITERAL.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text) if found else "", None
        for at in found:
            names = [m for form in (r"^[ \t]*#[ \t]*define[ \t]+(\w+)", r"\b(\w+)[ \t]*(?:\[[^\]\n]*\])?\s*=(?!=)", r"^[A-Za-z_][^\n;=]*?\b(\w+)[ \t]*\([^\n;]*$")
                     for m in list(re.finditer(form, code[:at], re.M))[-1:]]
            name = max(names, key=lambda m: m.start())[1] if names else "?"
            if name != last and (path, name) not in mover.stay:
                again = any(k[0] == path and k[1].replace("()", "").split("::")[-1] == name for k in mover.home)
                out.append(f"{path}:{text.count(chr(10), 0, at) + 1}: {name}: a shader's text that no line of {TABLE} names" + (" (a second one of this name)" if again else ""))
            last = name
    return out


def is_emptied(mover):
    """Was --empty here?"""
    return any(os.path.exists(f"{mover.src.tree}/{key[0]}") and (d := mover.src.find(*key)) and is_empty(d) for key in mover.home)


def on_disk(folder, f):
    try:
        with open(f"{folder}/{f}", encoding="utf-8", newline="") as h:
            return h.read().replace("\r\n", "\n")
    except OSError:
        return None


def came_back(mover, folder):
    """In an emptied tree: the names that a merge gave their text again, and whose file is that text but for comments."""
    def same(home):
        try:
            return home != "-" and without_comments(mover.file(home)).strip() == without_comments(on_disk(folder, home) or "").strip()
        except Bad:
            return False
    return {key for key, home in mover.home.items() if os.path.exists(f"{mover.src.tree}/{key[0]}") and (d := mover.src.find(*key)) and not is_empty(d) and same(home)}


def check(mover, folder):
    bad, empty, full = strays(mover), [], []
    for source, name in mover.home:
        try:
            d = mover.src.find(source, name)
        except Bad:  # (its file is gone)
            d = None
        if d:
            (empty if is_empty(d) else full).append(f"{source}: {name}")
    emptied = len(full) < len(mover.home)  # (--empty was here, or whoever has a file by now took the name away)
    if emptied:
        bad += [f"{x} has a text, and other names of {TABLE} are empty: the text belongs into its file" for x in full]
    files = [NUMBERS] if emptied else list(mover.files)
    for f in files:
        want, have = mover.file(f), on_disk(folder, f)
        if have != want:
            n = 0 if have is None else next((i for i, (a, b) in enumerate(zip(have.split("\n"), want.split("\n")), 1) if a != b), 0)
            bad.append(f"{folder}/{f}: " + ("isn't there" if have is None else f"line {n} isn't what its string says"))
    print("\n".join(bad) if bad else f"{len(files)} files say what the C side says" + (f"; {len(empty)} strings are empty, {len(mover.home) - len(empty)} names gone" if emptied else ""))
    return 1 if bad else 0


EMPTIED = "// QVR BEGIN: the texts are in Quake/shaders, by its moved.txt"


def empty(mover, only=None):
    cuts = collections.defaultdict(list)
    for (source, name), home in mover.home.items():
        if only is not None and (source, name) not in only:
            continue
        d = mover.src.find(source, name)
        if is_empty(d):
            continue
        a, b = d.span
        new, text = ' {""}' if d.tokens[0].text == "{" else ' ""', mover.src.read(source)
        said = " // in the files of the texts that name it" if home == "-" else f" // Quake/shaders/{home}"
        if text[b:b + 1] == ";":
            b += re.match(r";[ \t]*(?://[^\n]*)?", text[b:]).end()
            new += ";"
        new += said
        if text[:b].rstrip(" \t").endswith("\\\n"):
            new += "\n"  # (the empty line that ends a macro)
        cuts[source].append(((a, b), new))
    for source, list_ in cuts.items():
        with open(f"{mover.src.tree}/{source}", "rb") as f:
            crlf = b"\r\n" in f.read()
        text = mover.src.read(source)
        for (a, b), new in sorted(list_, reverse=True):
            text = text[:a] + new + text[b:]
        if not source.startswith(("Quake/vr/", "Quake/thirdparty/")) and EMPTIED not in text:  # Ironwail's: iw_diff.py wants a change marked, and marks don't nest
            top = text.rfind("\n", 0, min(a for (a, _), _ in list_)) + 1
            rest = re.sub(r"^// QVR END\n", "", text[top:], flags=re.M).replace("QVR BEGIN:", "QVR:")
            text = f"{text[:top]}{EMPTIED}\n{rest}// QVR END\n"
        with open(f"{mover.src.tree}/{source}", "w", encoding="utf-8", newline="\r\n" if crlf else "\n") as f:
            f.write(text)
        print(f"{source}: {len(list_)} texts out")
    return subprocess.run([sys.executable, "-B", f"{mover.src.tree}/Misc/quakevr/clang_checks.py", "format", "--fix"]).returncode


# ---- the proof

def expand(folder, name, planted=None):
    """A file with its includes in place, as pack.py puts them."""
    once = set()

    def read(f):
        with open(f"{folder}/{f}", encoding="utf-8") as h:
            text = h.read()
        if planted and f == planted[0]:
            if text.count(planted[1]) < 1:
                raise Bad(f"{f}: the fault's place, {planted[1]!r}, isn't there")
            text = text.replace(planted[1], planted[2], 1)
        out = []
        for line in text.split("\n")[:-1]:
            m = re.match(r'\s*#\s*include\s+"([^"]+)"', line)
            if m:
                if m[1] not in once:
                    out += read(m[1])
            elif re.match(r"\s*#\s*pragma\s+once\b", line):
                once.add(f)
            else:
                out.append(line)
        return out
    return "\n".join(read(name)) + "\n"


def without_version(text):
    return re.sub(r"\A#version[^\n]*\n", "", text)


class Matcher:
    """Which file a text that the driver got is: a pattern a file, made of the strings themselves."""
    def __init__(self, mover, android=False):
        self.files, self.found = [], {}
        for f, rows in mover.files.items():
            if not f.endswith(STAGES):
                continue
            pattern, names, size = "", [], 0
            for r in rows:
                m = re.match(r"#if (\w+)$", r.text) if r.source == "=" else None
                if m:
                    pattern += f"(?:(?P<yes{len(names)}>"
                    names.append(m[1])
                elif r.source == "=":
                    pattern += {"#else": ")|(?:", "#endif": "))" if "|(?:" in pattern[pattern.rfind("(?P<yes"):] else ")|)"}[r.text]
                else:
                    text = mover.value(r.source, r.text, android)
                    text = without_version(text) if r is rows[0] else text
                    pattern += re.escape(text)
                    size += len(text)
            self.files.append((size, f, re.compile(pattern + r"\Z"), names, "" if names else text))
        self.files.sort(key=lambda x: -x[0])

    def of(self, ext, text):
        """[(file, what stands above it)], the longest first."""
        key = (ext, text)
        if key not in self.found:
            out = []
            for size, f, pattern, names, whole in self.files:
                if not f.endswith(ext) or out and size < out[0][2] or whole and not text.endswith(whole):
                    continue
                m = pattern.search(text)
                if m:
                    head = text[:m.start()]
                    head += "".join(f"#define {n} {int(m[f'yes{i}'] is not None)}\n" for i, n in enumerate(names) if not re.search(rf"#define {n}\b", head))
                    out.append((f, head, size))
            self.found[key] = [(f, h) for f, h, _ in out]
        return self.found[key]


def stripped(spv):
    """A module without names, sources and lines."""
    w = struct.unpack(f"<{len(spv) // 4}I", spv)
    out, i = list(w[:5]), 5
    while i < len(w):
        n = w[i] >> 16
        if w[i] & 0xFFFF not in (2, 3, 4, 5, 6, 7, 8, 317, 330):  # SourceContinued, Source, SourceExtension, Name, MemberName, String, Line, NoLine, ModuleProcessed
            out += w[i:i + n]
        i += n
    return struct.pack(f"<{len(out)}I", *out)


def every_word(mover, folder, quest, planted=None):
    """The files whose words aren't their strings', in every #if at once: also what no program asks for is there."""
    numbers = {n: mover.src.number(f, n) for n, f in mover.numbers.items()}
    params = {symbol(d, p) for key in mover.home if (d := mover.src.find(*key)) for p in d.params or []}
    bad = []

    def plain(text, values):
        out, open_ifs = [], []
        for line in re.sub(r"//[^\n]*", "", text.replace("\\\n", " ")).split("\n"):
            m = re.match(r"\s*#\s*(\w+)\s*(\w*)\s*(.*)", line)
            if m and m[1] in ("if", "ifdef", "ifndef"):
                open_ifs.append(None if m[2] != "QVR_QUEST" else quest == (m[1] == "ifdef"))
                if m[2] == "QVR_QUEST":
                    continue
            elif m and m[1] in ("else", "endif") and open_ifs and open_ifs[-1] is not None:
                yes = open_ifs.pop()
                if m[1] == "else":
                    open_ifs.append(not yes)
                continue
            elif m and m[1] == "endif" and open_ifs:
                open_ifs.pop()
            if False in open_ifs or m and (m[1] == "version" or m[1] in ("define", "undef") and m[2] in numbers):
                continue
            if m and m[2] in params:
                if m[1] == "define":
                    values[m[2]] = re.sub(r"\w+", lambda w: values.get(w[0], w[0]), m[3].strip())
                continue
            line = re.sub(r"[A-Za-z_]\w*", lambda w: values.get(w[0], w[0]), line)
            out.append(re.sub(r"\s+", " ", re.sub(r"\buint\((\d+)\)", r"\1u", line)).strip())
        return [x for x in out if x]
    for f, rows in mover.files.items():
        if f.endswith(STAGES):
            old = "\n".join(r.text if r.source == "=" else mover.value(r.source, r.text, quest) for r in rows)
            old, new = plain(old, dict(numbers)), plain(expand(folder, f, planted), dict(numbers))
            if old != new:
                at = next((i for i, (a, b) in enumerate(zip(old, new)) if a != b), min(len(old), len(new)))
                bad.append(f"{f}: the string: {old[at:at + 1]}, the file: {new[at:at + 1]}")
    return bad


def words(path, sdk):
    r = subprocess.run([f"{sdk}/Bin/glslang.exe" if os.name == "nt" else f"{sdk}/bin/glslang", "-E", path], capture_output=True, text=True, errors="replace")
    if r.returncode or not r.stdout.strip():
        raise Bad(f"glslang -E {path}: {(r.stdout + r.stderr)[-400:]}")
    return re.sub(r"\s+", " ", re.sub(r"^\s*#line[^\n]*$", "", r.stdout, flags=re.M))


def listed_programs(folder):
    """programs.txt's lines, the commented ones too: (name, {ext: file}, defines without a condition, axes with their first value)."""
    out = []
    with open(f"{folder}/programs.txt", encoding="utf-8") as f:
        for line in f:
            line = re.sub(r"^# (?=program |    )", "", line.rstrip("\n"))
            m = re.match(r"program (\w+)((?: \w+=\S+)+)", line)
            if m:
                out.append((m[1], {{"vs": "vert", "fs": "frag", "cs": "comp"}[k]: v for k, v in re.findall(r"(\w+)=(\S+)", m[2])}, [], {}))
            elif out and (m := re.match(r"\s+define (\w+)(?: (\S+))?(?: if (\w+)=(\w+))?", line)):
                out[-1][2].append((m[1], m[2] or "1", m[3], m[4]))
            elif out and (m := re.match(r"\s+(?:only \w+ )?axis (\w+) ([^#]+)", line)):
                out[-1][3][m[1]] = m[2].split()
    return out


def prove(mover, folder, dumps, out, sdk, planted=None):
    import shader_dump
    matcher, droid = Matcher(mover), Matcher(mover, True)
    os.makedirs(out, exist_ok=True)
    notes, programs = [], []  # programs: (name, {ext: (old text, new text)}, set)
    seen, unknown, ignored = set(), collections.Counter(), collections.Counter()
    texts, twin_files = {}, collections.defaultdict(set)

    def expanded(f):
        if f not in texts:
            texts[f] = expand(folder, f, planted)
        return texts[f]

    def pair(ext, text, quest=False):
        """(the string's text, the file's), or None."""
        files = matcher.of(ext, text)
        if not files:
            return None
        news = {h + expanded(f) for f, h in files}
        seen.update(f for f, _ in files)
        twin_files[files[0][0]] |= {f for f, _ in files}
        if len({without_comments(n) for n in news}) > 1:
            raise Bad(f"{[f for f, _ in files]}: the same string and different files")
        return text, files[0][1] + expanded(files[0][0]), files[0]

    wanted = [n for n in shader_dump.SETS if not planted or n.startswith("pc_")]
    lacking = [f"{n}: {why}" for n in wanted if (why := shader_dump.lacks(dumps, n))]
    if lacking:
        raise Bad(f"{dumps}: runs of shader_dump.py's are missing:\n  " + "\n  ".join(lacking))
    sets = {n: shader_dump.load(dumps, n) for n in wanted}
    for s, progs in sets.items():
        for p in progs:
            stages = {}
            for ext, (raw, final) in p.stages.items():
                got = pair(ext, raw)
                if got is None:
                    if raw.strip().endswith(("void main() {}", "void main () {}")):
                        ignored["an empty fragment stage"] += 1
                    elif p.name in ("?", "") or "nothing" in p.name:
                        ignored[p.name] += 1
                    else:
                        unknown[f"{p.name} ({ext}, {s})"] += 1
                    got = (raw, raw, None)
                stages[ext] = got + (final,)
            programs.append((p.name, stages, s))
    if unknown:
        raise Bad("the driver got texts that no string of the table is:\n" + "\n".join(f"  {n} {c}" for n, c in unknown.items()))

    # What no run makes: every program of programs.txt whose file wasn't seen, and the ones only a headset of another kind has.
    engine = next(raw for p in sets["pc_vr"] for ext, (raw, _) in p.stages.items() if matcher.of(ext, raw) and matcher.of(ext, raw)[0][0] == "common/gui.vert")
    engine = matcher.of("vert", engine)[0][1]
    made_names = {n for n, _, _ in programs}
    for name, files, defines, axes in listed_programs(folder):
        if name.startswith("forms_") or not (set(files.values()) - seen or name in ("alias_min", "sun_volume_fetch")):
            continue
        axes = {k: "0" if not v[0].isdigit() else v[0] for k, v in axes.items()}
        head = engine + "".join(f"#define {k} {v}\n" for k, v in axes.items()) + "".join(f"#define {k} {v}\n" for k, v, a, x in defines if a is None and k != "QVR_TILE_READS")
        stages = {}
        for ext, f in files.items():
            text = "".join(mover.value(r.source, r.text) for r in mover.files[f] if r.source != "=")
            old = head + without_version(text)
            stages[ext] = pair(ext, old) + (old,)
        programs.append((name, stages, "made"))
        notes.append(f"{name}: in no run, made here")
    # The Quest's own build: the texts between its #ifndef __ANDROID__ lines, with a head of the OpenGL ES runs.
    for name, stages, s in [p for p in programs if p[2].startswith("es_")]:
        twins, differs = {}, False
        for ext, got in stages.items():
            twins[ext] = got[:3] + (None,)
            if got[2]:
                f, head = got[2]
                rows = mover.files[f]
                if len(rows) == 1 and (text := mover.value(rows[0].source, rows[0].text, True)) != mover.value(rows[0].source, rows[0].text):
                    quest = re.sub(r"\A(#version[^\n]*\n)?", r"\1#define QVR_QUEST 1\n", head, count=1)
                    twins[ext], differs = (head + without_version(text), quest + expanded(f), got[2], None), True
        if differs:
            programs.append((name, twins, s + " as built for Android"))

    # OpenGL ES's forms of both, by the game's own code
    want = collections.defaultdict(dict)
    for name, stages, s in programs:
        if s.startswith("es_"):
            for old, new, _, final in stages.values():
                want[s.split()[0]].setdefault(old, None)
                want[s.split()[0]].setdefault(new, None)
    forms = {s: shader_dump.convert(dumps, s, list(t), f"{out}/es") for s, t in want.items()}
    corpus = {"old": [], "new": []}
    distinct = set()
    names = {}
    for side in corpus:
        os.makedirs(f"{out}/{side}", exist_ok=True)

    def put(side, ext, text):
        h = hashlib.sha1((ext + text).encode()).hexdigest()[:16]
        if (side, ext, h) not in names:
            names[(side, ext, h)] = True
            with open(f"{out}/{side}/{h}.{ext}", "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
        return h

    done = {}
    for name, stages, s in programs:
        ids = {"old": {}, "new": {}}
        for ext, (old, new, _, final) in stages.items():
            if s.startswith("es_"):
                old, new = forms[s.split()[0]][old], forms[s.split()[0]][new]
                if final is not None and final != old:
                    raise Bad(f"{s}: {name}: the game's OpenGL ES form of a text isn't the one it gave the driver")
            ids["old"][ext], ids["new"][ext] = put("old", ext, old), put("new", ext, new)
        key = (tuple(sorted(ids["old"].items())), tuple(sorted(ids["new"].items())))
        if key in done or planted and not any(st[2] and expanded(st[2][0]) != expand(folder, st[2][0]) for st in stages.values()):
            continue
        done[key] = (name, s, {e: st[2][0] if st[2] else None for e, st in stages.items()})
        corpus["old"].append(dict(name=name, stages=ids["old"]))
        corpus["new"].append(dict(name=name, stages=ids["new"]))
    spv = {}
    for side in corpus:
        with open(f"{out}/{side}.json", "w") as f:
            json.dump(dict(programs=corpus[side]), f)
    jobs = max(4, (os.cpu_count() or 8) // 2)

    def convert(side):
        # each side in a folder of its own: glsl_to_vk.py keeps what it preprocessed
        r = subprocess.run([sys.executable, "-B", f"{HERE}/glsl_to_vk.py", "--programs", f"{out}/{side}.json", "--stages", f"{out}/{side}", "--out", f"{out}/{side}_vk",
                            "--sdk", sdk, "-j", str(jobs)], capture_output=True, text=True, errors="replace")
        with open(f"{out}/{side}_vk.log", "w", encoding="utf-8") as f:
            f.write(r.stdout + r.stderr)
        if not os.path.exists(f"{out}/{side}_vk/report.json"):
            raise Bad(f"glsl_to_vk.py: {(r.stdout + r.stderr)[-600:]}")
        with open(f"{out}/{side}_vk/report.json") as f:
            return json.load(f)
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        reports = dict(zip(corpus, pool.map(convert, corpus)))
    code = {}

    def module(side, key):
        if (side, key) not in code:
            path = f"{out}/{side}_vk/{key}.spv"
            code[(side, key)] = None
            if reports[side]["stages"][key]["ok"]:
                with open(path, "rb") as f:
                    code[(side, key)] = hashlib.sha1(stripped(f.read())).hexdigest()
        return code[(side, key)]

    by = {side: {tuple(sorted(p["source"].items())): p["stages"] for p in reports[side]["programs"]} for side in corpus}
    pairs, wrong, uncompiled, by_text, files = {}, [], [], [], collections.Counter()
    for (old, new), (name, s, where) in done.items():
        a = by["old"][tuple(sorted((e, f"{h}.{e}") for e, h in old))]
        b = by["new"][tuple(sorted((e, f"{h}.{e}") for e, h in new))]
        for ext in a:
            k = (f"{a[ext]}.{ext}", f"{b[ext]}.{ext}")
            if k in pairs:
                continue
            x, y = module("old", k[0]), module("new", k[1])
            if x is None and y is None:  # glsl_to_vk.py or glslang doesn't know something in it: the same words after the preprocessor
                texts_of = [words(f"{out}/{side}/{ids}", sdk) for side, ids in (("old", dict(old)[ext] + "." + ext), ("new", dict(new)[ext] + "." + ext))]
                if texts_of[0] == texts_of[1]:
                    pairs[k] = True
                    files[where[ext]] += 1
                    by_text.append(f"{where[ext]} ({name}): {reports['old']['stages'][k[0]]['error'].splitlines()[0].split(': ', 2)[-1]}")
                    continue
            pairs[k] = x == y and x is not None
            files[where[ext]] += 1
            if x is None:
                uncompiled.append(f"{where[ext]} ({name}, {s}): the string: {reports['old']['stages'][k[0]]['error'].splitlines()[0]}" + ("" if y is None else "; the file compiles"))
            elif x != y:
                wrong.append(f"{where[ext]} ({name}, {s}): " + ("the file: " + reports["new"]["stages"][k[1]]["error"].splitlines()[0] if y is None else "other SPIR-V"))
    proven = {t for f in files if f for t in twin_files[f]}
    left = [f for f in mover.files if f.endswith(STAGES) and f not in proven]
    result = dict(programs=len(done), old=len({k[0] for k in pairs}), new=len({k[1] for k in pairs}), same=sum(pairs.values()), pairs=len(pairs), wrong=wrong,
                  uncompiled=uncompiled, left=left, notes=notes, ignored=dict(ignored), by_text=by_text, files=len(proven))
    return result


def without_comments(text):
    return re.sub(r"\s+", " ", re.sub(r"//[^\n]*", " ", text))


FAULTS = [  # (file, what stands there, what is put there): two fields swapped, a wrong binding, a sign
    ("common/framedata.glsl", "\tvec4\tFog;\n\tvec4\tSkyFog;\n", "\tvec4\tSkyFog;\n\tvec4\tFog;\n"),
    ("world/world.frag", "layout(binding=2) uniform QVR_MP sampler2D LMTex;", "layout(binding=4) uniform QVR_MP sampler2D LMTex;"),
    ("common/tone.glsl", "kw.x + (hi - kw.x)", "kw.x - (hi - kw.x)"),
]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--empty", action="store_true")
    ap.add_argument("--prove", metavar="DUMPS")
    ap.add_argument("--faults", metavar="DUMPS")
    ap.add_argument("--tree", default=TREE)
    ap.add_argument("--ref", help="take the strings from this commit (the table from the tree)")
    ap.add_argument("--out")
    ap.add_argument("--sdk", default=os.environ.get("VULKAN_SDK", ""))
    args = ap.parse_args()
    folder = f"{args.tree}/Quake/shaders"
    try:
        with open(f"{args.tree}/{TABLE}", encoding="utf-8") as f:
            rows = read_table(f.read())
        mover = Mover(Sources(args.tree, args.ref), rows)
        if args.check:
            return check(mover, folder)
        if args.empty and is_emptied(mover):
            back = came_back(mover, folder)
            failed = empty(mover, back) if back else 0
            return check(Mover(Sources(args.tree), rows), folder) or failed
        if args.empty:
            if check(mover, folder):
                raise Bad("the files don't say what the strings say: nothing is taken out")
            return empty(mover)
        if args.prove or args.faults:
            if not args.ref and is_emptied(mover):
                raise Bad("this tree's strings are empty: there is nothing to compare. --ref <commit> takes them from one that has them")
            if not args.out:
                raise Bad("--prove and --faults need --out, a folder for some 2 GB")
            if args.prove:
                unlike = [x for quest in (False, True) for x in every_word(mover, folder, quest)]
                for x in unlike:
                    print("OTHER WORDS " + x)
                print(f"every word of {sum(f.endswith(STAGES) for f in mover.files)} texts in every #if, the PC's and Android's: " + ("others" if unlike else "the same"), flush=True)
                r = prove(mover, folder, args.prove, args.out, args.sdk)
                for x in r["notes"]:
                    print("  " + x)
                for x in r["by_text"]:
                    print("  by its preprocessed text, no SPIR-V: " + x)
                for x in r["uncompiled"][:40]:
                    print("NOT COMPILED " + x)
                for x in r["wrong"][:40]:
                    print("DIFFERENT " + x)
                for x in r["left"]:
                    print("NOT PROVEN " + x)
                for x, c in r["ignored"].items():
                    print(f"  not a text of {TABLE}: {x}, {c} times")
                ok = not (unlike or r["uncompiled"] or r["wrong"] or r["left"])
                print(f"{r['programs']} programs, {r['old']} distinct stages from the strings, {r['new']} from the files, {r['files']} files: {r['same']} of {r['pairs']} the same: "
                      + ("PROVEN" if ok else "NOT PROVEN"))
                return 0 if ok else 1
            missed = 0
            for i, fault in enumerate(FAULTS):
                r = prove(mover, folder, args.faults, f"{args.out}/fault{i}", args.sdk, fault)
                hit = sorted({x.split(" ")[0] for x in r["wrong"]})
                missed += not hit
                print(f"{fault[0]}: {fault[1].strip()!r} -> {fault[2].strip()!r}: " + (f"FOUND in {len(r['wrong'])} stages of {', '.join(hit)}" if hit else "MISSED"))
            print("every fault found" if not missed else f"{missed} faults missed")
            return 1 if missed else 0
        out = args.out or folder
        if args.ref and not args.out:
            raise Bad("--ref without --check needs --out: this tree's files are not that commit's")
        new = strays(mover)
        if new:
            raise Bad("\n".join(new))
        if not args.ref and is_emptied(mover):  # the files are the texts now
            texts = {NUMBERS: mover.file(NUMBERS)}
        else:
            texts = every_file(mover)
        for f, text in texts.items():
            os.makedirs(os.path.dirname(f"{out}/{f}"), exist_ok=True)
            with open(f"{out}/{f}", "w", encoding="utf-8", newline="\n") as h:
                h.write(text)
        print(f"{len(texts)} files written to {out}")
        return 0
    except Bad as e:
        print(f"shader_move.py: {e}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
