"""engine_unity.py -- the engine's unity groups for CMake's own unity build (Quake/vr/vr.cmake, QVR_UNITY; docs/vr-port/
BUILD_SPEED.md, "Unity builds for the whole engine").

    python engine_unity.py N <items.txt> <outdir>        (in the repository's root; writes <outdir>/groups.txt)
    python engine_unity.py --check                       (qvr_checks engine_unity: the groups at N=QVR_UNITY_BATCH's
                                                          default must average MIN_AVG files or more)

<items.txt>: the files that may join a group (vr.cmake: the VR module's .cpp and the engine's .c files without source
properties of their own), relative to the current folder, one a line. The C++ and the C files are grouped apart (CMake
makes one unity file a language anyway), each in path order: consecutive files, at most N a group, balanced by their
compile weight (game_unity.weight). <outdir>/groups.txt gets `<group>\t<item>` for each grouped file; vr.cmake gives the
files their UNITY_GROUP (UNITY_BUILD_MODE GROUP) and CMake writes and compiles the unity files. A file in no group
compiles on its own.

CMake's BATCH mode would join any N neighbours; in one translation unit, though, a file sees what the files before it
left behind, so a group is cut where a file would see a name another member keeps to itself:
- an earlier member's internal names (an anonymous namespace's names, a file-scope `static`) or leftover macros (a
  #define never #undef'd) that the file mentions at all (a redefinition, an ambiguous call, or worse a call that binds
  to the other file's helper: so any mention cuts, not only a definition);
- a type, alias or variable both define in one named namespace (a redefinition in one TU; separate TUs never noticed).
A file that #defines something and then includes a header (it configures the header) starts a group; one with
`#pragma init_seg` (the whole TU's initialisation order) or `#pragma optimize`-like state compiles on its own. A
`using namespace` at file scope leaks into the members after it: harmless here (a clash it causes is a compile error,
which the build reports in the unity file; the fix is a rename, or teaching this script the case).
The scan is cached by file time and size (<outdir>/scan_cache.bin): a rerun after one edit reads one file; a rerun
with nothing changed (no time or size) reuses the last groups (<outdir>/plan_fp.txt). The compile weight is kept in
half-octave steps, so an ordinary edit doesn't move a group's boundary."""
import marshal
import math
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_unity  # noqa: E402  (weight(): the compile weight; local_names()' namespace tracking is mirrored below)

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
CACHE_VERSION = 18
COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
STRING = re.compile(r'"(?:\\.|[^"\\\n])*"')
# (A raw string literal, R"delim(...)delim": a shader's source. Blanked first, its lines kept: unitygrow f0f739372 read
# the GLSL `void main()` in 30 of them as a function the files share and renamed it, and every one failed to link.)
RAW_STRING = re.compile(r'(?<![A-Za-z0-9_])(?:u8|u|U|L)?R"([^()\\\s"]{0,16})\((.*?)\)\1"', re.S)


def blank_raw(text):
    return RAW_STRING.sub(lambda m: '""' + "\n" * m.group(0).count("\n"), text)
TOKEN = re.compile(r"(?<!::)(?<!\.)(?<!->)\b([A-Za-z_]\w*)\b")  # (unqualified: not after ::, . or ->)
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", re.M)
UNDEF = re.compile(r"^[ \t]*#[ \t]*undef[ \t]+(\w+)", re.M)
INCLUDE_NAME = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^>"]+)[>"]', re.M)
INC_DIRS = [os.path.join(ROOT, "Quake", d) for d in ("", "vr", "vr/external", "vr/external/zancle/include")]
CALLED = re.compile(r"(?<!::)(?<!\.)(?<!->)\b([A-Za-z_]\w*)\s*\(")  # (an unqualified call, or a declaration)
SOLO = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+(init_seg|optimize|clang[ \t]+optimize|pack)\b", re.M)
NS_OPEN = re.compile(r"^(?:inline\s+)?namespace(?:\s+(\w+(?:::\w+)*))?\s*(\{)?\s*(?://.*)?$")
TYPE_DEF = re.compile(r"^(?:template\s*<[^>]*>\s*)?(?:typedef\s+)?(?:struct|class|union|enum(?:\s+class|\s+struct)?)"
                      r"\s+(?:\[\[[^\]]*\]\]\s*)?(\w+)\s*(?!;)")
ALIAS = re.compile(r"^(?:using|namespace)\s+(\w+)\s*=\s*([^;]*);?")
VAR_DEF = re.compile(r"^(?:static\s+|inline\s+|thread_local\s+|extern\s+\"C\"\s+)*(?:constexpr|const|static)\b")
TYPEDEF = re.compile(r"^typedef\b[^;]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
ANY_USING_LINE = re.compile(r"^[ \t]*using\s+namespace\s+((?:::)?\w+(?:::\w+)*)\s*;", re.M)
ANY_USING = re.compile(r"\busing\s+namespace\s+((?:::)?\w+(?:::\w+)*)")
# a file that includes <windows.h> (q_windows.h, q_winsock.h, a Windows SDK header), X11 or GLX (Linux: X.h's
# Success, None, Bool...) leaves its macros (near, far, min, max...) to the members after it: it closes its group
HEADER_INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"][^>"]+\.(?:h|hpp)[>"]')
WINDOWS = re.compile(r'^[ \t]*#[ \t]*include[ \t]*(?:<(?:windows|winsock2?|ws2tcpip|shellapi|shlobj|dbghelp|psapi|mmsystem|d3d1[12]|dxgi\d?|pdh|wbemidl|objbase|tlhelp32|winternl|X11/\w+|GL/glx|openxr/openxr_platform)\.h>|"(?:q_win(?:dows|sock)|openxr/openxr_platform)\.h")', re.M | re.I)
USING_DECL = re.compile(r"^using\s+((?:::)?(?:\w+::)+)(\w+)\s*;")
GENERIC_VAR = re.compile(r"^(?:\[\[[^\]]*\]\]\s*)?(?:(?:[A-Za-z_][\w:]*)(?:\s*<[^;(){}]*>)?[\s*&]+)+([A-Za-z_]\w*)\s*"
                         r"(?:\[[^\]]*\])*\s*(?:=(?!=)|\{|;)")
KEYWORDS = game_unity.KEYWORDS | {"defined", "__attribute__", "__declspec", "alignas"}
USING_RULE = os.environ.get("QVR_EU_USING", "1") == "1"
MIN_AVG = 2.5  # --check: files a group, on average, at the default size (below it something splits every group)
DEFAULT_N = 8  # vr.cmake's QVR_UNITY_BATCH default


def scan(path):
    """A file's facts for grouping: internal names (an anonymous namespace's, a file-scope static's), shared
    definitions (types/aliases/variables in named namespaces, `ns::name` or `ns::name=target`), leftover macros, the
    identifiers it mentions, whether it configures a header (opener) or must stay alone (solo), its weight."""
    raw = open(path, encoding="utf-8", errors="replace").read()
    # (a file it includes that isn't a header, a .inc or Ironwail's vr/iw/*.c parts, is its own text)
    for inc in INCLUDE_NAME.finditer(raw):
        if inc.group(1) == '"' and not inc.group(2).endswith((".h", ".hpp")):
            for base in [os.path.dirname(path)] + INC_DIRS:
                p = os.path.join(base, inc.group(2))
                if os.path.isfile(p):
                    raw += "\n" + open(p, encoding="utf-8", errors="replace").read()
                    break
    txt = COMMENT.sub(lambda m: "\n" * m.group(0).count("\n"), blank_raw(raw))
    code = STRING.sub('""', txt)
    defined = DEFINE.findall(code)
    macros = sorted(set(defined) - set(UNDEF.findall(code)))
    # (a macro left defined before an include that reads it configures that header: WIN32_LEAN_AND_MEAN,
    # XR_USE_PLATFORM_WIN32...; an X-macro, #undef'd after its list, doesn't)
    opener = configures(path, txt, set(macros))
    solo = bool(SOLO.search(code)) or opener  # (its configuration, <windows.h>'s near/far..., would reach the members after it)
    internal, funcs, shared, usings, top, nsdecl, internal_ns = set(), set(), set(), set(), set(), set(), set()
    in_ns_include = False
    lines = code.split("\n")
    raw_lines = raw.split("\n")
    txt_lines = txt.split("\n")
    stack = []  # the open namespaces ("" an anonymous one)
    for k, line in enumerate(lines):
        if stack and HEADER_INC.match(txt_lines[k]):  # (a header included inside a namespace: it lands there)
            in_ns_include = True
        if not line or line[0] in " \t#":
            continue
        m = NS_OPEN.match(line)
        if m and not line.rstrip().endswith(";"):
            stack.append(m.group(1) or "")
            if m.group(1):
                nsdecl.add("::".join(x for x in stack if x))
            continue
        if line.startswith("}"):
            if k < len(raw_lines) and "// namespace" in raw_lines[k] and stack:
                stack.pop()
            continue
        anon = "" in stack
        is_static = line.startswith("static ") or line.startswith("static\t")
        ns = "::".join(s for s in stack if s) + "::"
        found, kind = [], "shared"
        t = TYPE_DEF.match(line)
        a = ALIAS.match(line)
        td = TYPEDEF.match(line)
        if t and not line.rstrip().endswith(";"):
            found.append(t.group(1))
            if line.startswith("typedef"):  # (typedef struct x {...} y;: y too, once the body closes)
                rest = "\n".join(lines[k:k + 400])
                e = re.search(r"^\}\s*(\w+)\s*;", rest, re.M)
                if e:
                    found.append(e.group(1))
        elif a:
            found.append(a.group(1) + "=" + re.sub(r"\s+", "", a.group(2)))
        elif td:
            found.append(td.group(1))
        elif line.startswith("using namespace"):
            usings.add(line[len("using namespace"):].strip().rstrip(";").strip().lstrip(":"))
            continue
        elif line.startswith("using ") and USING_DECL.match(line):  # (using a::b::X;: X in this scope, as an alias)
            u = USING_DECL.match(line)
            found.append(u.group(2) + "=" + u.group(1) + u.group(2))
        elif line.startswith(("extern", "using", "template", "}", "typedef", "struct", "class", "union", "enum")):
            continue
        elif VAR_DEF.match(line) and "(" not in line.split("=")[0]:
            found += [x for x in re.findall(r"(\w+)\s*(?:\[[^\]]*\])*\s*(?:=(?!=)|\{|;|,)", line)[:1]
                      if x not in ("struct", "union", "enum", "class")]
            found += re.findall(r",\s*(\w+)\s*(?:\[[^\]]*\])*\s*=(?!=)", line)
        elif GENERIC_VAR.match(line):  # (Type name; / Type name{...}; / Type name = ...;)
            found.append(GENERIC_VAR.match(line).group(1))
        else:
            c = next((x for x in CALL.findall(line) if x not in KEYWORDS), None)
            if c and "::" not in line.split("(")[0].split()[-1]:  # (a member defined outside its class: not new)
                rest = "\n".join(lines[k:k + 40])
                semi, brace = rest.find(";"), rest.find("\n{")
                if brace >= 0 and (semi < 0 or brace < semi):
                    found.append(c)
                    kind = "func"
        for n in found:
            if (anon or is_static) and "=" not in n:
                internal.add(n)
                internal_ns.add(ns[:-2] + "::" + n if ns != "::" else n)
                if ns == "::":
                    top.add(n)
                if kind == "func":
                    funcs.add(n)
            elif kind == "shared":
                shared.add(ns + n)
    tokens = set(TOKEN.findall(code))
    return {"internal": sorted(internal), "funcs": sorted(funcs), "shared": sorted(shared), "macros": macros,
            "usings": sorted(usings), "top": sorted(top), "nsdecl": sorted(nsdecl),
            "any_using": sorted(set(ANY_USING.findall(code))), "incs": sorted(set(
                m.group(2) for m in INCLUDE_NAME.finditer(txt) if m.group(1) == '"')), "internal_ns": sorted(internal_ns),
            "tokens": sorted(tokens), "calls": sorted(set(CALLED.findall(code))), "opener": opener, "solo": solo or in_ns_include, "closer": bool(WINDOWS.search(txt)),
            "weight": quantised(game_unity.weight(path))}


def quantised(w):
    """A weight in half-octave steps (an edit of a few lines keeps its step: the groups stay as they are)."""
    return int(round(2 ** (round(math.log2(max(w, 1)) * 2) / 2)))


def configures(path, code, macros):
    """Whether a macro the file leaves defined is defined before an include that reads it (the header names it, or
    it's a system header: <windows.h> after WIN32_LEAN_AND_MEAN): the file must start its group."""
    incs = list(INCLUDE_NAME.finditer(code))
    for d in DEFINE.finditer(code):
        name = d.group(1)
        if name not in macros:
            continue
        for inc in incs:
            if inc.start() < d.start():
                continue
            if inc.group(1) == "<":
                return True
            for base in [os.path.dirname(path)] + INC_DIRS:
                p = os.path.join(base, inc.group(2))
                if os.path.isfile(p):
                    if re.search(r"\b%s\b" % re.escape(name), open(p, encoding="utf-8", errors="replace").read()):
                        return True
                    break
    return False


def load(items, cache_path):
    cache = {}
    if cache_path:
        try:
            with open(cache_path, "rb") as fh:
                c = marshal.load(fh)
            if c.get("version") == CACHE_VERSION:
                cache = c["files"]
        except (OSError, ValueError, KeyError, EOFError, TypeError):
            pass
    facts, changed = {}, False
    headers = []
    for d, dirs, files in os.walk(os.path.join("Quake", "vr")):
        dirs[:] = sorted(x for x in dirs if x != "external")
        headers += [os.path.join(d, x) for x in sorted(files) if x.endswith((".hpp", ".h"))]
    for it in items + headers:
        st = os.stat(it)
        key = "%d:%d" % (st.st_mtime_ns, st.st_size)
        e = cache.get(it)
        if not e or e.get("key") != key:
            e = dict(scan_header(it) if it in headers else scan(it), key=key)
            cache[it] = e
            changed = True
        facts[it] = e
    # the names the VR headers declare in their namespaces: {name: {namespace}}
    index, hns, nsnames = {}, set(), set()
    for h in headers:
        for n in facts.pop(h)["declared"]:
            ns, _, name = n.rpartition("::")
            index.setdefault(name, set()).add(ns)
            hns.add(ns)
            p, _, last = ns.rpartition("::")
            index.setdefault(last, set()).add(p)
            nsnames.add(last)
    facts[INDEX] = index
    # a file's using-directives include those of the VR headers it includes
    hus = {os.path.normcase(os.path.abspath(h)): cache[h]["usings"] for h in headers if cache[h]["usings"]}
    names = {os.path.basename(h).lower() for h in hus}
    for it in items:
        f, extra = facts[it], set()
        for inc in f["incs"]:
            if os.path.basename(inc).lower() not in names:  # (the few headers with a using-directive)
                continue
            for base in [os.path.dirname(it)] + INC_DIRS:
                q = os.path.normcase(os.path.abspath(os.path.join(base, inc)))
                if q in hus:
                    extra.update(hus[q])
                    break
        f["usings_eff"] = sorted(set(f["usings"]) | extra)
    facts[INDEX_NS] = hns
    index[NSNAMES] = nsnames
    if cache_path and changed:
        for it in [x for x in cache if x not in facts and x not in headers]:
            cache.pop(it)
        tmp = cache_path + ".tmp"
        with open(tmp, "wb") as fh:
            marshal.dump({"version": CACHE_VERSION, "files": cache}, fh)
        os.replace(tmp, cache_path)
    return facts


INDEX = "?index"
INDEX_NS = "?namespaces"
NSNAMES = "?nsnames"  # (in the index: the names of header namespaces)


def scan_header(path):
    """The names a header declares at namespace scope inside a named namespace (`qvr::hands::State`): types (a
    forward declaration too), aliases, variables, functions (a prototype too)."""
    code = STRING.sub('""', COMMENT.sub(lambda m: "\n" * m.group(0).count("\n"),
                                        blank_raw(open(path, encoding="utf-8", errors="replace").read())))
    raw_lines = open(path, encoding="utf-8", errors="replace").read().split("\n")
    stack, out = [], set()
    for k, line in enumerate(code.split("\n")):
        if not line or line[0] in " \t#":
            continue
        m = NS_OPEN.match(line)
        if m and not line.rstrip().endswith(";"):
            stack.append(m.group(1) or "")
            continue
        if line.startswith("}"):
            if k < len(raw_lines) and "// namespace" in raw_lines[k] and stack:
                stack.pop()
            continue
        if not stack or "" in stack:
            continue
        ns = "::".join(stack)
        name = None
        t = TYPE_DEF.match(line) or re.match(r"^(?:struct|class|union|enum(?:\s+class)?)\s+(\w+)\s*;", line)
        a = ALIAS.match(line) or USING_DECL.match(line)
        if t:
            name = t.group(1)
        elif a:
            name = a.group(1) if a.re is ALIAS else a.group(2)
        elif line.startswith(("template", "using", "typedef")):
            continue
        else:
            v = GENERIC_VAR.match(re.sub(r"^extern\s+", "", line))
            c = next((x for x in CALL.findall(line) if x not in KEYWORDS), None)
            name = v.group(1) if v else c
        if name:
            out.add(ns + "::" + name)
    hus = {m.group(1).lstrip(":") for m in ANY_USING_LINE.finditer(code)}
    return {"declared": sorted(out), "usings": sorted(hus)}


def prep(f, index, header_ns):
    """The sets conflict() looks names up in (the cache keeps lists)."""
    f["_tokens"], f["_calls"], f["_usings"] = set(f["tokens"]), set(f["calls"]), set(f["usings_eff"])
    f["_shared_bare"] = {n.partition("=")[0].rpartition("::")[2] for n in f["shared"]}
    # its names at the top level (an anonymous namespace's or a static's there, an alias or using-declaration there)
    f["_top"] = set(f["top"]) | {n.partition("=")[0][2:] for n in f["shared"] if n.startswith("::")
                                 and "::" not in n.partition("=")[0][2:]}
    # a file with top-level names of its own and a top-level using-directive: an earlier member's headers can bring
    # the directive's namespace a declaration of the same name (an ambiguity: vr_rangerhead.cpp's Pose and qvr::Pose),
    # so it starts its group, where only its own includes come before it
    # the namespaces only .cpp files open (vr_audiotest.cpp's qvr::audio::testkit): their name, met unqualified
    # in a member that doesn't open the same one, finds it before the one meant (qvr::testkit)
    f["_nsdecl"] = set(f["nsdecl"])
    f["_localns"] = {n.rpartition("::")[2]: n for n in f["nsdecl"] if "::" in n and n not in header_ns}
    # the namespaces its using-directives name (relative ones resolved against its own namespaces) and its own
    used, own = set(), set(f["nsdecl"]) | ({""} if f["top"] else set())
    for n in list(f["usings_eff"]) + list(f["any_using"]):
        used.add(n.lstrip(":"))
        used.update(d + "::" + n.lstrip(":") for d in f["nsdecl"])
    # fragile: a name of its own that a header declares in a namespace it uses (vr_rangerhead.cpp's Pose with
    # `using namespace qvr;` and qvr::Pose), or a header namespace's name it mentions that headers also declare as
    # something else in a namespace it uses or opens (vr_audiotest.cpp's bench: the namespace qvr::audio::bench and
    # testkit's function): an earlier
    # member's includes could bring the other declaration in (an ambiguity), so it starts its group, where only its
    # own includes come before it
    parents = {"::".join(n.split("::")[:k]) for n in own if n for k in range(1, n.count("::") + 2)}
    f["_fragile"] = any(index.get(n, set()) & (used | own) for n in f["internal"]) or any(
        len(index[n] & (used | own | parents)) >= 2 for n in f["tokens"] if n in index[NSNAMES])


class Group:
    def __init__(self):
        self.members, self.weight, self.shared, self.sealed = [], 0, {}, False
        self.internal, self.funcs, self.macros, self.shared_bare, self.usings, self.top = (set() for _ in range(6))
        self.localns = {}

    def conflict(self, f):
        """The names that keep file f out of this group ([] when it can join): an internal name it defines too, an
        internal function it calls unqualified (overload resolution could pick the other file's quietly; a type or
        variable found twice is an ambiguity, a compile error, and a local of the same name just hides it), a
        leftover macro it mentions, a shared definition it repeats."""
        out = [n for n in f["internal"] if n in self.internal or n in self.shared_bare]
        out += [b for b in f["_shared_bare"] if b in self.internal]
        if USING_RULE and not self.usings <= f["_usings"]:
            out += sorted(self.usings - f["_usings"])[:1]
        calls = f["_calls"]
        out += [n for n in self.funcs if n in calls]
        toks = f["_tokens"]
        out += [n for n in self.macros if n in toks]
        if f["any_using"] or f["usings_eff"]:  # (its using-directives' names meet the members' top-level names in the global scope)
            out += [n for n in self.top if n in toks]
        out += [n for n, path in self.localns.items() if n in toks and path not in f["_nsdecl"]]
        for n in f["shared"]:
            base, _, target = n.partition("=")
            if base in self.shared and (not target or self.shared[base] != target):
                out.append(base)
        return out

    def add(self, it, f):
        self.members.append(it)
        self.sealed = self.sealed or f["closer"]
        self.weight += f["weight"]
        self.internal.update(f["internal"])
        self.funcs.update(f["funcs"])
        self.macros.update(f["macros"])
        self.shared_bare.update(f["_shared_bare"])
        self.usings.update(f["_usings"])
        self.top.update(f["_top"])
        self.localns.update(f["_localns"])
        for n in f["shared"]:
            base, _, target = n.partition("=")
            self.shared[base] = target or None


WINDOW = 16  # the groups open at a time: a file joins the oldest one it fits (path order within a group)


def pack(items, facts, limit, cap, why=None):
    """Files in path order into groups of at most `cap` files and `limit` weight (a heavier file alone): each joins
    the oldest of the last WINDOW groups it fits without a conflict (Group.conflict), else starts a new one. So two
    neighbours that clash land in two groups running side by side, not in a cut that halves both."""
    groups = []
    for it in items:
        f = facts[it]
        if f["solo"]:
            continue
        home, reason = None, None
        if not (f["opener"] or f["_fragile"]):
            for g in groups[-WINDOW:]:
                if g.sealed or g.weight + f["weight"] > limit or len(g.members) >= cap:
                    continue
                c = g.conflict(f)
                if not c:
                    home = g
                    break
                reason = reason or c[0]
        elif groups:
            reason = "(configures a header)" if f["opener"] else "(top-level names and a using-directive)"
        if home is None:
            if why is not None and reason:
                why[reason] = why.get(reason, 0) + 1
            home = Group()
            groups.append(home)
        home.add(it, f)
    return groups


def balanced(items, facts, n, why=None):
    """Groups of about n files' weight: a group holds up to n times the files' mean weight (a heavy file fills one
    sooner: the longest compile stays short) and at most 2n files. One pass, no search: an edit that keeps the
    weights' steps keeps the groups."""
    items = [it for it in items if not facts[it]["solo"]]
    if not items:
        return []
    limit = n * sum(facts[it]["weight"] for it in items) / len(items)
    return pack(items, facts, limit, 2 * n, why)


def plan(n, items, cache_path=None, why=None):
    items = sorted(set(items), key=lambda s: s.replace("\\", "/").lower())
    facts = load(items, cache_path)
    for it, f in facts.items():
        if it not in (INDEX, INDEX_NS):
            prep(f, facts[INDEX], facts[INDEX_NS])
    out = []
    for lang, ext in (("cxx", (".cpp", ".cc", ".cxx")), ("c", (".c",))):
        part = [it for it in items if it.lower().endswith(ext)]
        for g in balanced(part, facts, n, why):
            out.append((lang, g.members))
    return items, facts, out


def group_name(lang, members):
    return "qvr_%s_%s" % (lang, re.sub(r"\W", "_", os.path.splitext(os.path.basename(members[0]))[0]))


def write_if_changed(path, text):
    try:
        if open(path, encoding="utf-8").read() == text:
            return False
    except OSError:
        pass
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    return True


def check():
    os.chdir(ROOT)
    items = [os.path.join("Quake", "vr", f) for f in os.listdir(os.path.join("Quake", "vr")) if f.endswith(".cpp")
             and not f.startswith("vr_menu")]
    items += [os.path.join("Quake", f) for f in os.listdir("Quake") if f.endswith(".c")]
    why = {}
    items, facts, groups = plan(DEFAULT_N, items, why=why)
    grouped = sum(len(m) for _, m in groups)
    avg = grouped / max(len(groups), 1)
    print("engine_unity --check: %d files in %d groups at QVR_UNITY_BATCH=%d (%.1f a group, at least %.1f wanted)"
          % (grouped, len(groups), DEFAULT_N, avg, MIN_AVG))
    if avg < MIN_AVG:
        top = sorted(why.items(), key=lambda kv: -kv[1])[:10]
        print("engine_unity --check: FAILED: groups too small; names splitting them: %s"
              % ", ".join("%s (%d)" % kv for kv in top))
        return 1
    return 0


def main():
    if sys.argv[1:2] == ["--check"]:
        sys.exit(check())
    if sys.argv[1:2] == ["--why"]:  # (a report: what cuts the groups most)
        n = int(sys.argv[2])
        items = [l.strip() for l in open(sys.argv[3], encoding="utf-8") if l.strip()]
        why = {}
        _, _, groups = plan(n, items, why=why)
        print("%d groups; cuts: %s" % (len(groups), ", ".join("%s (%d)" % kv for kv in
                                                             sorted(why.items(), key=lambda kv: -kv[1])[:40])))
        for lang, m in groups:
            print(group_name(lang, m), len(m))
        return
    n, items_txt, outdir = int(sys.argv[1]), sys.argv[2], sys.argv[3]
    items = [l.strip() for l in open(items_txt, encoding="utf-8") if l.strip()]
    os.makedirs(outdir, exist_ok=True)
    # nothing changed since the last run (the files' times and sizes, the script, N): the same groups
    fp = [str(CACHE_VERSION), str(n), str(os.stat(os.path.abspath(__file__)).st_mtime_ns)]
    for d, dirs, files in os.walk(os.path.join("Quake", "vr")):
        dirs[:] = sorted(x for x in dirs if x != "external")
        fp += ["%s:%d:%d" % (x, st.st_mtime_ns, st.st_size) for x in sorted(files)
               for st in [os.stat(os.path.join(d, x))] if x.endswith((".hpp", ".h"))]
    for it in sorted(items):
        st = os.stat(it)
        fp.append("%s:%d:%d" % (it, st.st_mtime_ns, st.st_size))
    fp = "\n".join(fp) + "\n"
    fp_path, summary_path = os.path.join(outdir, "plan_fp.txt"), os.path.join(outdir, "summary.txt")
    try:
        if open(fp_path, encoding="utf-8").read() == fp and os.path.isfile(os.path.join(outdir, "groups.txt")):
            print(open(summary_path, encoding="utf-8").read().strip() + " (unchanged)")
            return
    except OSError:
        pass
    items, facts, groups = plan(n, items, os.path.join(outdir, "scan_cache.bin"))
    lines = []
    for lang, m in groups:
        name = group_name(lang, m)
        lines += ["%s\t%s" % (name, it.replace("\\", "/")) for it in m]
    write_if_changed(os.path.join(outdir, "groups.txt"), "\n".join(lines) + "\n")
    grouped = sum(len(m) for _, m in groups)
    summary = ("engine_unity: %d of %d files in %d groups (up to %d files a group), %d on their own"
               % (grouped, len(items), len(groups), 2 * n, len(items) - grouped))
    write_if_changed(summary_path, summary + "\n")
    write_if_changed(fp_path, fp)
    print(summary)


if __name__ == "__main__":
    main()
