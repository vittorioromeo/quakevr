"""replace_vr_engine.py [--apply] [-j N] [--rescan] [files...]: replaces a VR file's `#include "vr_engine.hpp"` (glm, all
of quakedef.h and the vr_engine_*.hpp parts) with what the file uses, as clang-include-cleaner finds it (its "+"
insertions, the flags of compile_commands.json; headers get a neighbour's flags):
  - glm: <glm/glm.hpp> when it uses glm, and <glm/gtc/quaternion.hpp> when it uses quaternions (the two vr_engine.hpp
    brought; the tool's detail headers are mapped back to them);
  - engine headers (Quake/*.h; SDL_opengl*.h -> q_gl.h), in quakedef.h's order, q_stdinc.h first whenever one is used;
  - the vr_engine_*.hpp parts, Zancle and other VR headers the file uses but gets through other headers;
  - C library headers (<math.h>, <string.h>, ...) the file used through q_stdinc.h / mathlib.h.
The new includes go where vr_engine.hpp was. A file whose analysis reports a compile error keeps vr_engine.hpp. The
tool's results are cached in scratch/replace_vr_engine.json (--rescan: run it again). Files with other-OS branches are
done too (the Android build checks them); a macro a file tests with #if/#ifdef that a header it no longer gets defines
is listed ("macro check"), since no build fails for it (obj_compare.py proves the Windows side).
--transitive --force=a.hpp,b.hpp: those VR headers forced in too (what a slimmed header stopped bringing). --drop
(includes-5): a .cpp also loses the project headers the tool finds unused (not with .inc pieces, other-OS branches,
an unmapped insertion or an #if on that header's macro; never in headers).
Default files: Quake/vr/*.{cpp,hpp,h} that include vr_engine.hpp (not vr_pch.hpp, the umbrella's one user)."""
import concurrent.futures
import glob
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
Q = os.path.join(TREE, "Quake")
V = os.path.join(Q, "vr")
ZAN = os.path.join(V, "external", "zancle", "include")
TOOL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-include-cleaner.exe"
transitive = "--transitive" in sys.argv
CACHE = os.path.join(TREE, "scratch", "replace_vr_engine%s.json" % ("_transitive" if transitive else ""))
# --force=a.hpp,b.hpp: more VR headers forced in beside vr_engine.hpp (includes-5: what a slimmed header stopped bringing)
FORCED = ["vr_engine.hpp"]
for a in sys.argv:
    if a.startswith("--force="):
        FORCED += a.split("=", 1)[1].split(",")
FORCE = ["--extra-arg=/FI" + os.path.join(TREE, "Quake", "vr", h) for h in dict.fromkeys(FORCED)] if transitive else []
drop = "--drop" in sys.argv
KEEP = {"vr_pch.hpp", "vr_engine.hpp", "vr_pch.cpp"}
STDINC = {h + ".h" for h in ("stdio", "stdlib", "string", "stdint", "stddef", "stdarg", "limits", "float", "ctype")}
STDINC |= {"c" + h[:-2] for h in STDINC} | {"sys/types.h", "climits"}
# the C library headers taken from the tool's insertions (never the Windows SDK's or the CRT's internals)
CLIB = {h + ".h" for h in ("assert", "ctype", "errno", "fenv", "float", "inttypes", "limits", "locale", "math",
                           "setjmp", "signal", "stdarg", "stdbool", "stddef", "stdint", "stdio", "stdlib", "string",
                           "time", "wchar", "wctype", "uchar")}
CLIB |= {"c" + h[:-2] for h in CLIB}
args = sys.argv[1:]
apply = "--apply" in args
rescan = "--rescan" in args
jobs = 8
if "-j" in args:
    jobs = int(args[args.index("-j") + 1])
    args.remove(args[args.index("-j") + 1])
files = [os.path.abspath(a) for a in args if not a.startswith("-")]
inc_rx = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"(?:vr/)?vr_engine\.hpp"[^\n]*\n', re.M)
if not files:
    # (--transitive: not the .h files, which C files include too: their C++-only insertions would break them)
    files = [p for p in glob.glob(os.path.join(V, "*.*")) if re.search(r"\.(cpp|hpp)$" if transitive else r"\.(cpp|hpp|h)$", p)]
files = sorted(f for f in files if os.path.basename(f) not in KEEP)


def read(p):
    with open(p, encoding="utf-8", errors="replace", newline="") as fh:
        return fh.read()


order = []


def expand(name, seen):
    p = os.path.join(Q, name)
    if name in seen or not os.path.exists(p):
        return
    seen.add(name)
    for m in re.finditer(r'^\s*#\s*include\s*"([^"]+\.h)"', read(p), re.M):
        expand(m.group(1), seen)
    order.append(name)


expand("quakedef.h", set())
rank = {h: i for i, h in enumerate(order)}


def scan(f):
    r = subprocess.run([TOOL, "-p", TREE, "--print=changes"] + FORCE + [f], capture_output=True, text=True, check=False)
    errs = [l for l in r.stderr.splitlines() if "error:" in l and "argument unused during compilation" not in l]
    return {"adds": re.findall(r'^\+ ([<"][^>"]+[>"])', r.stdout, re.M), "drops": re.findall(r'^- "([^"]+)"', r.stdout, re.M),
            "errors": errs[:3]}


cache = {}
if os.path.exists(CACHE) and not rescan:
    cache = json.load(open(CACHE, encoding="utf-8"))
todo = [f for f in files if bool(inc_rx.search(read(f))) != transitive and os.path.relpath(f, TREE).replace("\\", "/") not in cache]
if todo:
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for f, res in zip(todo, ex.map(scan, todo)):
            cache[os.path.relpath(f, TREE).replace("\\", "/")] = res
    os.makedirs(os.path.dirname(CACHE), exist_ok=True)
    json.dump(cache, open(CACHE, "w", encoding="utf-8"), indent=0)

# macros defined by project headers (for the macro check)
macro_home = {}
for p in glob.glob(os.path.join(Q, "*.h")) + glob.glob(os.path.join(V, "*.hpp")):
    for m in re.finditer(r"^\s*#\s*define\s+(\w+)", read(p), re.M):
        macro_home.setdefault(m.group(1), set()).add(os.path.basename(p))
class At:
    """An insertion point (a zero-length match) for --transitive."""
    def __init__(self, pos):
        self.pos = pos

    def start(self):
        return self.pos

    def end(self):
        return self.pos


def first_include(text, f):
    """--transitive: where the new includes go: before the file's first #include, after its own header if that comes
    first (a .cpp's "vr_x.hpp")."""
    own = os.path.splitext(os.path.basename(f))[0]
    for mm in re.finditer(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)[>"][^\n]*\n', text, re.M):
        if os.path.splitext(os.path.basename(mm.group(1)))[0] == own and f.endswith(".cpp"):
            return At(mm.end())
        return At(mm.start())
    return None


cond_rx = re.compile(r"^\s*#\s*(?:if|ifdef|ifndef|elif)\b([^\n]*)", re.M)
os_rx = re.compile(r"^\s*#\s*(?:if|ifdef|ifndef|elif)\b[^\n]*\b(?:__ANDROID__|__linux__|__unix__|__APPLE__|_WIN32|PLATFORM_)", re.M)

done = failed = 0
unknown = {}
for f in files:
    rel = os.path.relpath(f, TREE).replace("\\", "/")
    text = read(f)
    m = inc_rx.search(text)
    if transitive and not m:
        m = first_include(text, f)
    elif transitive:
        continue
    if not m or rel not in cache:
        continue
    res = cache[rel]
    if res["errors"]:
        failed += 1
        print("%s: kept (analysis error: %s)" % (rel, res["errors"][0][:150]))
        continue
    glm = quat = False
    n_unknown = sum(len(v) for v in unknown.values())
    sysh, eng, other = [], [], []
    for a in res["adds"]:
        h = a[1:-1]
        if h.startswith("glm/"):
            glm = True
            quat = quat or "quat" in h
        elif h.startswith("SDL_opengl") or h.lower() in ("gl/gl.h", "gl/glext.h"):
            eng.append("q_gl.h")
        elif a[0] == "<" or h.startswith(("corecrt", "vcruntime")):
            if h in CLIB:
                sysh.append(h[1:] + ".h" if h in CLIB and not h.endswith(".h") else h)  # (<X.h>: std_uses allows the C library, not <cX>)
            else:
                unknown.setdefault(h, []).append(rel)
        elif os.path.exists(os.path.join(Q, h)):
            eng.append(h)
        elif h.startswith("SDL_"):
            eng.append(h)
        elif os.path.exists(os.path.join(V, h)) or os.path.exists(os.path.join(ZAN, h)):
            other.append(h)
        else:
            unknown.setdefault(h, []).append(rel)
    if eng and "q_stdinc.h" not in eng and not drop:  # (--drop: the engine headers bring it themselves)
        eng.append("q_stdinc.h")
    present = set(re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', text, re.M))
    stdinc_kept = "q_stdinc.h" in present and not (drop and "q_stdinc.h" in res.get("drops", []))
    if (eng and not drop) or stdinc_kept:  # the C library headers q_stdinc.h (and mathlib.h) bring: not again
        sysh = [h for h in sysh if h not in STDINC and not ("mathlib.h" in eng and h in ("math.h", "cmath"))]
    eng = sorted(set(eng), key=lambda h: (rank.get(h, 900), h))
    other = sorted(set(other), key=lambda h: (not h.startswith("Zancle/"), not h.startswith("vr_engine_"), h))
    lines = []
    if glm:
        lines += ["<glm/glm.hpp>"] + (["<glm/gtc/quaternion.hpp>"] if quat else [])
    lines += ["<%s>" % h for h in sorted(set(sysh))]
    lines += ['"%s"' % h for h in eng + other]
    lines = [l for l in lines if l[1:-1] not in present]
    # macro check: macros tested here whose defining headers are all outside the new direct includes
    new_direct = {l[1:-1].split("/")[-1] for l in lines} | {p.split("/")[-1] for p in present}
    for c in cond_rx.finditer(text):
        for ident in re.findall(r"\b([A-Z_][A-Z0-9_]{2,})\b", c.group(1)):
            homes = macro_home.get(ident)
            if homes and not (homes & new_direct) and not ident.startswith(("QVR_", "_")):
                print("%s: macro check: %s (defined in %s)" % (rel, ident, ", ".join(sorted(homes))))
    nl = "\r\n" if "\r\n" in text else "\n"
    # --drop (includes-5): the project headers the tool finds unused go too; not the file's own header, not in files
    # with .inc pieces (the tool sees only the main file's uses) or other-OS branches (the tool sees only Windows')
    dropped = []
    # (and only in .cpp files the tool fully mapped: a header may be its .cpp files' bundle, an unmapped insertion may be
    # what a dropped header provided)
    mapped = sum(len(v) for v in unknown.values()) == n_unknown
    if drop and f.endswith(".cpp") and mapped and not re.search(r'^\s*#\s*include\s*"[^"]+\.inc"', text, re.M) and not os_rx.search(text):
        own = os.path.splitext(os.path.basename(f))[0]
        for h in res.get("drops", []):
            base = h.split("/")[-1]
            if os.path.splitext(base)[0] == own or h.startswith(("glm/", "Zancle/", "SDL")):
                continue
            if not (os.path.exists(os.path.join(Q, h)) or os.path.exists(os.path.join(V, h))):
                continue
            for c in cond_rx.finditer(text):  # a macro of it tested here: kept (no build sees a lost #if)
                if any(base in macro_home.get(i, ()) for i in re.findall(r"\b([A-Z_][A-Z0-9_]{2,})\b", c.group(1))):
                    break
            else:
                dropped.append(h)
    if transitive and not lines and not dropped:
        continue
    done += 1
    if not apply:
        print("%s: %s%s" % (rel, " ".join(lines) or "(nothing)", "".join(" -" + h for h in dropped)))
        continue
    text = text[:m.start()] + "".join("#include %s%s" % (l, nl) for l in lines) + text[m.end():]
    for h in dropped:
        text = re.sub(r'^[ \t]*#[ \t]*include[ \t]*"%s"[^\n]*\n' % re.escape(h), "", text, count=1, flags=re.M)
    with open(f, "w", encoding="utf-8", newline="") as fh:
        fh.write(text)
for h, users in sorted(unknown.items()):
    print("unmapped insertion %s (%d files, e.g. %s)" % (h, len(users), users[0]))
print("replace_vr_engine: %d files%s, %d kept (analysis errors)" % (done, "" if apply else " (dry run)", failed))
