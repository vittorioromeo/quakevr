"""drop_unused.py [--apply] [--skip REGEX] <include_check output> : removes the includes clang-include-cleaner calls
unused (include_check.py's "-" lines), keeping each file only if it still compiles (includes11, 2026-11-30).

Only quoted project headers are dropped; never: <system> and glm headers (the tool maps their names to detail headers),
q_defs.h / q_stdinc.h / q_windows.h / q_sdl.h / SDL / q_gl.h (bases and platform layers), headers matching --skip, and
nothing in a file with other-OS branches (__ANDROID__, __linux__, __APPLE__, ...: the tool sees the Windows build only)
or in an .inc-including file whose .inc pieces may need it. Removal only: a file that relied on a dropped header for
something else does not compile, and is put back whole. Each kept file compiles (clang-cl /Zs) in both flavours
(development and QVR_RELEASE). Prints per file what it dropped, then a summary. Then: build, commit."""
import concurrent.futures
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
NEVER = re.compile(r'^"(q_defs\.h|q_stdinc\.h|q_windows\.h|q_winsock\.h|q_sdl\.h|q_gl\.h|SDL.*|glm/.*|.*\.inc)"$')
NEVER_FILE = re.compile(r"(_pch\.(c|cpp)|[\\/]quakedef\.c)$")  # the PCH sources: each creates it from its include
# (an `#ifndef _WIN32` branch is another OS too: vr_runlogs.cpp's ZA_STRNCMP broke the Android build, includes11)
OTHER_OS = re.compile(r"^\s*#\s*(?:if|ifdef|ifndef|elif)\b.*\b(?:_WIN32|WIN32|_MSC_VER)\b|__ANDROID__|__linux__|__APPLE__|__unix__|__FreeBSD__|PLATFORM_|QVR_ANDROID|__EMSCRIPTEN__", re.M)

args = sys.argv[1:]
apply = "--apply" in args
skip = None
if "--skip" in args:
    skip = re.compile(args[args.index("--skip") + 1])
    del args[args.index("--skip"):args.index("--skip") + 2]
args = [a for a in args if a != "--apply"]
with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    by_file = {os.path.normcase(os.path.abspath(os.path.join(e["directory"], e["file"]))): e for e in json.load(fh)}

plan = {}
for ln in open(args[0], encoding="utf-8"):
    m = re.match(r"^(\S+): (.*)$", ln.rstrip("\n"))
    if not m or "FAILED" in m.group(2):
        continue
    f = os.path.join(TREE, m.group(1))
    rems = re.findall(r'(?:^|  )- ([<"][^>"]+[>"]) @Line:(\d+)', m.group(2))
    rems = [(h, int(n)) for h, n in rems if h.startswith('"') and not NEVER.match(h) and not (skip and skip.search(h))]
    if rems and not NEVER_FILE.search(f):
        plan[f] = rems


def read(p):
    with open(p, encoding="utf-8", errors="replace", newline="") as fh:
        return fh.read()


def syntax(e, extra):
    argv = [a for a in e["arguments"] if not a.startswith("/Fo") and a != "/c"]
    argv.insert(-1, "/Zs")
    argv[-1:-1] = extra
    r = subprocess.run(argv, cwd=e["directory"], capture_output=True, text=True, check=False)
    return r.returncode == 0


def work(item):
    f, rems = item
    txt = read(f)
    if OTHER_OS.search(txt) or re.search(r'#\s*include\s*"[^"]+\.inc"', txt):
        return f, "skipped", []
    lines = txt.splitlines(keepends=True)
    drop = []
    for h, n in rems:
        if n - 1 < len(lines) and h in lines[n - 1]:
            drop.append(n)
    if not drop:
        return f, "stale", []
    if not apply:
        return f, "plan", [h for h, _ in rems]
    with open(f, "w", encoding="utf-8", newline="") as fh:
        fh.write("".join(ln for i, ln in enumerate(lines, 1) if i not in drop))
    e = by_file.get(os.path.normcase(os.path.abspath(f)))
    if e and syntax(e, []) and syntax(e, ["/DQVR_RELEASE"]):
        return f, "dropped", [h for h, _ in rems]
    with open(f, "w", encoding="utf-8", newline="") as fh:
        fh.write(txt)
    return f, "kept", []


count = {"dropped": 0, "kept": 0, "skipped": 0, "stale": 0, "plan": 0}
n_inc = 0
with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 8) as ex:
    for f, what, hs in ex.map(work, sorted(plan.items())):
        count[what] += 1
        n_inc += len(hs)
        if hs:
            print("%s: %s %s" % (os.path.relpath(f, TREE).replace("\\", "/"), what, " ".join(hs)))
print("drop_unused: %d files dropped %d includes; %d put back (did not compile), %d skipped (other OS / .inc), %d planned"
      % (count["dropped"], n_inc, count["kept"], count["skipped"], count["plan"]))
