"""replace_umbrella.py [--apply] [--umbrella quakedef.h] [--keep-other-os] [files...]: replaces a file's
`#include "<umbrella>"` with the project headers it uses, as clang-include-cleaner finds them (its "+" insertions of
quoted headers that exist under Quake/; SDL's core headers too). q_stdinc.h stays the base (the C library headers come
with it), so the tool's <system> insertions are not added. The new includes go where the umbrella was, in quakedef.h's
order. Skipped: files with non-Windows branches (__ANDROID__, __linux__, __APPLE__, ...), which the tool, seeing the
Windows build only, cannot check, and files not in compile_commands.json. Default files: Quake/*.c that include it."""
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
args = sys.argv[1:]
apply = "--apply" in args
umbrella = "quakedef.h"
if "--umbrella" in args:
    umbrella = args[args.index("--umbrella") + 1]
    args.remove(umbrella)
files = [os.path.abspath(a) for a in args if not a.startswith("--")]
if not files:
    files = glob.glob(os.path.join(Q, "*.c"))
other_os = re.compile(r"__ANDROID__|__linux__|__APPLE__|__unix__|__FreeBSD__|PLATFORM_UNIX|PLATFORM_OSX|!\s*defined\s*\(?\s*_WIN32|#\s*ifndef\s+_WIN32")
inc_rx = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"(?:\.\./)?%s"[^\n]*\n' % re.escape(umbrella), re.M)
SDL_CORE = {"SDL_stdinc.h", "SDL_assert.h", "SDL_atomic.h", "SDL_version.h"}


def read(p):
    with open(p, encoding="utf-8", errors="replace", newline="") as fh:
        return fh.read()


# quakedef.h's order (nested includes expanded) for sorting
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
with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    known = {os.path.normcase(os.path.abspath(e["file"])) for e in json.load(fh)}
done = skipped = 0
for f in sorted(files):
    rel = os.path.relpath(f, TREE).replace("\\", "/")
    text = read(f)
    m = inc_rx.search(text)
    if not m:
        continue
    if os.path.normcase(f) not in known or other_os.search(text):
        skipped += 1
        continue
    r = subprocess.run([TOOL, "-p", TREE, "--print=changes", f], capture_output=True, text=True, check=False)
    if r.returncode != 0:
        print("%s: include-cleaner failed" % rel)
        continue
    adds = []
    for mm in re.finditer(r'^\+ "([^"]+)"', r.stdout, re.M):
        h = mm.group(1)
        if h in SDL_CORE or h.startswith("SDL_"):
            adds.append(h)
        elif os.path.exists(os.path.join(Q, h)):
            adds.append(h)
        elif os.path.exists(os.path.join(Q, "vr", h)):
            adds.append("vr/" + h)
    if "q_stdinc.h" not in adds:
        adds.append("q_stdinc.h")
    adds = sorted(set(adds), key=lambda h: (rank.get(h, rank.get(h.split("/")[-1], 900)), h))
    # already included elsewhere in the file: not again
    present = set(re.findall(r'^\s*#\s*include\s*"([^"]+)"', text, re.M))
    adds = [h for h in adds if h not in present]
    nl = "\r\n" if m.group(0).endswith("\r\n") else "\n"
    print("%s: %s -> %s" % (rel, umbrella, " ".join(adds)))
    done += 1
    if apply:
        text = text[:m.start()] + "".join('#include "%s"%s' % (h, nl) for h in adds) + text[m.end():]
        with open(f, "w", encoding="utf-8", newline="") as fh:
            fh.write(text)
print("replace_umbrella: %d files%s, %d skipped (other-OS branches / not in the Windows build)" % (
    done, "" if apply else " (dry run)", skipped))
