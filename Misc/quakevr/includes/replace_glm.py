"""replace_glm.py [--apply] [--rescan] [-j N] [files...]: replaces each VR file's GLM includes (<glm/glm.hpp>, the whole
library, ~90 ms a parse; <glm/gtc/quaternion.hpp>) with the GLM headers the file itself uses, as clang-include-cleaner
finds them (its insertions; the flags of compile_commands.json, headers get a neighbour's). GLM has no IWYU pragmas, so
the tool names GLM's internal headers; they are mapped to the public ones:
  - ext/vector_<type>N[_precision].hpp, detail/type_vecN.hpp       -> <glm/vecN.hpp>      (N = 2..4)
  - ext/matrix_<type>CxR[_precision].hpp, detail/type_matCxR.hpp  -> <glm/matCxR.hpp>
  - ext/quaternion_{float,double,common,geometric,trigonometric,transform,relational}*.hpp, detail/type_quat.hpp
                                                                  -> <glm/gtc/quaternion.hpp>
  - the GLSL function headers (geometric, trigonometric, common, exponential, matrix, ...), ext/*, gtc/*: as named.
A GLM include the file has and the tool finds used stays; the rest go. A file's .inc pieces (the tool sees only the
main file) add the headers of the glm:: names they spell (NAMES); a name outside NAMES keeps every GLM include. A file whose analysis fails, or that needs an unmapped
GLM detail header, is left as it is (listed). Results are cached in scratch/replace_glm.json (--rescan: run again).
Default files: Quake/vr/*.{cpp,hpp} except vr_pch.hpp / vr_engine.hpp (his path's PCH umbrella keeps all of GLM)."""
import concurrent.futures
import glob
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
V = os.path.join(TREE, "Quake", "vr")
TOOL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-include-cleaner.exe"
CACHE = os.path.join(TREE, "scratch", "replace_glm.json")
KEEP = {"vr_pch.hpp", "vr_engine.hpp", "vr_pch.cpp"}
args = sys.argv[1:]
apply = "--apply" in args
rescan = "--rescan" in args
jobs = 8
if "-j" in args:
    jobs = int(args[args.index("-j") + 1])
    args.remove(args[args.index("-j") + 1])
files = [os.path.abspath(a) for a in args if not a.startswith("-")]
if not files:
    files = [p for p in glob.glob(os.path.join(V, "*.*")) if re.search(r"\.(cpp|hpp)$", p)]
files = sorted(f for f in files if os.path.basename(f) not in KEEP)
glm_inc_rx = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"](glm/[^>"]+)[>"][^\n]*\n', re.M)


def read(p):
    with open(p, encoding="utf-8", errors="replace", newline="") as fh:
        return fh.read()


def scan(f):
    r = subprocess.run([TOOL, "-p", TREE, "--print=changes", f], capture_output=True, text=True, check=False)
    errs = [l for l in r.stderr.splitlines() if "error:" in l and "argument unused during compilation" not in l]
    return {"adds": re.findall(r'^\+ [<"](glm/[^>"]+)[>"]', r.stdout, re.M),
            "drops": re.findall(r'^- [<"](glm/[^>"]+)[>"]', r.stdout, re.M), "errors": errs[:3]}


QUAT = r"(?:float|double|common|geometric|trigonometric|transform|relational)"


def public(h):
    """The public GLM header for one the tool names (None: an unmapped internal header)."""
    m = re.fullmatch(r"glm/ext/vector_(?:float|double|int|uint|bool)([2-4])(?:_precision)?\.hpp", h) or \
        re.fullmatch(r"glm/detail/type_vec([2-4])\.hpp", h)
    if m:
        return "glm/vec%s.hpp" % m.group(1)
    m = re.fullmatch(r"glm/ext/matrix_(?:float|double)([2-4])x([2-4])(?:_precision)?\.hpp", h) or \
        re.fullmatch(r"glm/detail/type_mat([2-4])x([2-4])\.hpp", h)
    if m:
        return "glm/mat%sx%s.hpp" % (m.group(1), m.group(2))
    if re.fullmatch(r"glm/ext/quaternion_%s(?:_precision)?\.hpp" % QUAT, h) or h == "glm/detail/type_quat.hpp":
        return "glm/gtc/quaternion.hpp"
    if h.startswith("glm/detail/"):
        return None
    return h


# the GLM names an .inc piece (a data table, an X-macro list) may use, by the public header that declares them
NAMES = {**{"%svec%d" % (p, n): "glm/vec%d.hpp" % n for p in ("", "i", "u", "b", "d") for n in (2, 3, 4)},
         "mat3": "glm/mat3x3.hpp", "mat4": "glm/mat4x4.hpp", "quat": "glm/gtc/quaternion.hpp",
         **{n: "glm/trigonometric.hpp" for n in ("radians", "degrees", "sin", "cos", "tan", "atan", "asin", "acos")},
         **{n: "glm/geometric.hpp" for n in ("dot", "cross", "normalize", "length", "distance")},
         **{n: "glm/common.hpp" for n in ("min", "max", "clamp", "mix", "abs", "floor", "ceil", "round", "sign")},
         **{n: "glm/gtc/constants.hpp" for n in ("pi", "half_pi", "two_pi", "epsilon")}}


def inc_uses(f, incs):
    """The GLM headers a file's .inc pieces need (their glm:: names, by NAMES), or None for a name not in NAMES.
    (The tool sees only the main file; .inc pieces here are data tables and X-macro lists.)"""
    out = set()
    for inc in incs:
        p = os.path.join(os.path.dirname(f), inc)
        if not os.path.exists(p):
            return None
        for name in re.findall(r"glm::(\w+)", read(p)):
            if name not in NAMES:
                return None
            out.add(NAMES[name])
    return out


def order(h):
    for k, rx in enumerate((r"glm/vec\d", r"glm/mat\d", r"glm/[a-z_]+\.hpp$", r"glm/ext/", r"glm/gtc/", r"glm/gtx/")):
        if re.match(rx, h):
            return (k, h)
    return (9, h)


cache = {}
if os.path.exists(CACHE) and not rescan:
    cache = json.load(open(CACHE, encoding="utf-8"))
rel_of = {f: os.path.relpath(f, TREE).replace("\\", "/") for f in files}
todo = [f for f in files if rel_of[f] not in cache]
if todo:
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for f, res in zip(todo, ex.map(scan, todo)):
            cache[rel_of[f]] = res
    os.makedirs(os.path.dirname(CACHE), exist_ok=True)
    json.dump(cache, open(CACHE, "w", encoding="utf-8"), indent=0)

changed = kept = 0
unmapped = {}
for f in files:
    rel = rel_of[f]
    res = cache[rel]
    text = read(f)
    present = glm_inc_rx.findall(text)
    if res["errors"]:
        if present:
            kept += 1
            print("%s: kept (analysis error: %s)" % (rel, res["errors"][0][:150]))
        continue
    want = set()
    bad = [h for h in res["adds"] if public(h) is None]
    if bad:
        for h in bad:
            unmapped.setdefault(h, []).append(rel)
        kept += 1
        continue
    want |= {public(h) for h in res["adds"]}
    incs = re.findall(r'^\s*#\s*include\s*"([^"]+\.inc)"', text, re.M)
    inc_glm = inc_uses(f, incs)
    if inc_glm is None:  # an .inc piece uses GLM names this can't map: every GLM include stays
        want |= set(present)
    else:
        want |= inc_glm | {h for h in present if h not in res["drops"]}
    if set(present) == want:
        continue
    lines = sorted(want, key=order)
    nl = "\r\n" if "\r\n" in text else "\n"
    block = "".join("#include <%s>%s" % (h, nl) for h in lines)
    ms = list(glm_inc_rx.finditer(text))
    if ms:
        pos = ms[0].start()
        for m in reversed(ms):
            text = text[:m.start()] + text[m.end():]
    else:
        own = os.path.splitext(os.path.basename(f))[0]
        pos = None
        for mm in re.finditer(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)[>"][^\n]*\n', text, re.M):
            if os.path.splitext(os.path.basename(mm.group(1)))[0] == own and f.endswith(".cpp"):
                pos = mm.end()
            else:
                pos = mm.start()
            break
        if pos is None:
            print("%s: no include to insert at (needs %s)" % (rel, " ".join(lines)))
            continue
    changed += 1
    if not apply:
        print("%s: %s -> %s" % (rel, " ".join(present) or "(none)", " ".join(lines) or "(none)"))
        continue
    text = text[:pos] + block + text[pos:]
    with open(f, "w", encoding="utf-8", newline="") as fh:
        fh.write(text)
for h, users in sorted(unmapped.items()):
    print("unmapped %s (%d files, e.g. %s)" % (h, len(users), users[0]))
print("replace_glm: %d files changed%s, %d kept" % (changed, "" if apply else " (dry run)", kept))
