"""replace_stdinc.py [--apply] [--rescan] [-j N] [files...]: q_stdinc.h -> q_defs.h + the C library headers each file
calls (includes-6). q_stdinc.h was Quake's types and attributes plus <stdio.h>, <stdlib.h>, <string.h>, <ctype.h> and
<sys/types.h> (~40 ms a parse), reaching every engine and VR file through the engine headers. Now q_defs.h holds the
first part; this gives every file the C library headers it uses itself, as clang-include-cleaner finds them (its
insertions; the UCRT's internal headers mapped to the public ones: vcruntime_string.h -> string.h, corecrt_malloc.h ->
stdlib.h, ...), then replaces `#include "q_stdinc.h"` with `#include "q_defs.h"`.
  - A file with other-OS branches (the tool sees only Windows'), or whose analysis fails, or that needs an unmapped
    C library header, keeps (or gets) q_stdinc.h instead.
  - New includes go where q_stdinc.h was, else before the file's first include at its outermost #if level.
Results are cached in scratch/replace_stdinc.json (--rescan: run again).
Default files: Quake/*.{c,h} and Quake/vr/*.{cpp,hpp,h} that include a project header (not the third-party ones)."""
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
TOOL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-include-cleaner.exe"
CACHE = os.path.join(TREE, "scratch", "replace_stdinc.json")
SKIP = re.compile(r"^(q_stdinc|q_defs|q_types|q_endian|stb_.*|miniz|lodepng|qs_.*|anorms|.*_sin|wsaerror|vr_pch|vr_engine)\.(h|hpp)$|^quakedef\.c$")
HEAVY = {"stdio.h", "stdlib.h", "string.h", "ctype.h", "sys/types.h"}
MAP = {"cstdio": "stdio.h", "cstdlib": "stdlib.h", "cstring": "string.h", "cctype": "ctype.h",
       "vcruntime_string.h": "string.h", "corecrt_memory.h": "string.h", "corecrt_memcpy_s.h": "string.h",
       "corecrt_wstring.h": "string.h", "corecrt_malloc.h": "stdlib.h", "corecrt_search.h": "stdlib.h",
       "corecrt_wstdlib.h": "stdlib.h", "corecrt_wstdio.h": "stdio.h", "corecrt_stdio_config.h": "stdio.h",
       "corecrt_wctype.h": "ctype.h", "corecrt_terminate.h": "stdlib.h"}
# what q_defs.h (or the compiler) already gives: not inserted
GIVEN = {"stddef.h", "stdint.h", "limits.h", "stdarg.h", "float.h", "stdbool.h", "vcruntime.h", "corecrt.h", "cstddef",
         "cstdint", "climits", "cstdarg", "cfloat", "vadefs.h", "vcruntime_new.h"}
os_rx = re.compile(r"^\s*#\s*(?:if|ifdef|ifndef|elif)\b[^\n]*\b(?:__ANDROID__|__linux__|__unix__|__APPLE__|_WIN32|PLATFORM_|__FreeBSD__)", re.M)
inc_rx = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^>"]+)[>"][^\n]*\n', re.M)
args = sys.argv[1:]
apply = "--apply" in args
rescan = "--rescan" in args
jobs = 8
if "-j" in args:
    jobs = int(args[args.index("-j") + 1])
    args.remove(args[args.index("-j") + 1])
files = [os.path.abspath(a) for a in args if not a.startswith("-")]
if not files:
    files = glob.glob(os.path.join(Q, "*.c")) + glob.glob(os.path.join(Q, "*.h")) + \
        [p for p in glob.glob(os.path.join(Q, "vr", "*.*")) if re.search(r"\.(cpp|hpp|h)$", p)]


def read(p):
    with open(p, encoding="utf-8", errors="replace", newline="") as fh:
        return fh.read()


files = sorted(f for f in files if not SKIP.match(os.path.basename(f)) and re.search(r'^\s*#\s*include\s*"', read(f), re.M))


def scan(f):
    r = subprocess.run([TOOL, "-p", TREE, "--print=changes", f], capture_output=True, text=True, check=False)
    errs = [l for l in r.stderr.splitlines() if "error:" in l and "argument unused during compilation" not in l]
    return {"adds": re.findall(r"^\+ <([^>]+)>", r.stdout, re.M), "errors": errs[:3]}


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


def insert_at(text, f):
    """Before the first include at the file's outermost #if level (a header's guard is one level)."""
    depth = 0
    cands = []
    for m in re.finditer(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|endif|include)\b[^\n]*\n", text, re.M):
        k = m.group(1)
        if k.startswith("if"):
            depth += 1
        elif k == "endif":
            depth -= 1
        else:
            cands.append((depth, m.start()))
    if not cands:
        return None
    lo = min(d for d, _ in cands)
    return next(p for d, p in cands if d == lo)


changed = kept = 0
unmapped = {}
for f in files:
    rel = rel_of[f]
    res = cache[rel]
    text = read(f)
    present = {m.group(2) for m in inc_rx.finditer(text)}
    want = set()
    bad = []
    for h in res["adds"]:
        h2 = MAP.get(h, h)
        if h2 in HEAVY:
            want.add(h2)
        elif h2 not in GIVEN and (h2.startswith(("corecrt", "vcruntime")) or h2 in ("cmath", "cwchar")):
            bad.append(h)
    conservative = bool(res["errors"]) or bool(bad) or bool(os_rx.search(text))
    for h in bad:
        unmapped.setdefault(h, []).append(rel)
    nl = "\r\n" if "\r\n" in text else "\n"
    m = re.search(r'^[ \t]*#[ \t]*include[ \t]*"q_stdinc\.h"[^\n]*\n', text, re.M)
    if conservative:
        if m or not want:
            kept += bool(m)
            continue
        lines = ['"q_stdinc.h"']
    else:
        lines = (['"q_defs.h"'] if m and "q_defs.h" not in present else []) + ["<%s>" % h for h in sorted(want - present)]
    if not lines and not m:
        continue
    block = "".join("#include %s%s" % (l, nl) for l in lines)
    if m:
        text = text[:m.start()] + block + text[m.end():]
    else:
        pos = insert_at(text, f)
        if pos is None:
            print("%s: no include to insert at (needs %s)" % (rel, " ".join(lines)))
            continue
        if f.endswith((".c", ".cpp")):  # after the file's own header when that comes first
            mm = inc_rx.match(text, pos)
            if mm and os.path.splitext(os.path.basename(mm.group(2)))[0] == os.path.splitext(os.path.basename(f))[0]:
                pos = mm.end()
        text = text[:pos] + block + text[pos:]
    changed += 1
    if not apply:
        print("%s: %s%s" % (rel, "q_stdinc.h -> " if m else "+ ", " ".join(lines) or "(nothing)"))
        continue
    with open(f, "w", encoding="utf-8", newline="") as fh:
        fh.write(text)
for h, users in sorted(unmapped.items()):
    print("unmapped %s (%d files, e.g. %s)" % (h, len(users), users[0]))
print("replace_stdinc: %d files changed%s, %d kept q_stdinc.h (other-OS branches, analysis errors, unmapped)" %
      (changed, "" if apply else " (dry run)", kept))
