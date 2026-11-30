"""header_cost.py [--c] [--like FILE] [--depth N] <header>... : what including <header> costs on its own, and where that
time goes. Compiles a one-line file that includes the header(s) (clang-cl, -fsyntax-only, -ftime-trace) with the flags of
a real file from compile_commands.json (default: a game file for C++, Quake/cl_main.c with --c; --like picks another),
three times, and prints the best total and the include tree's most expensive nodes down to --depth (default 2).
Example: header_cost.py quakedef.h ; header_cost.py --c --depth 1 quakedef.h"""
import json
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
args = sys.argv[1:]
lang_c = False
like = None
depth = 2
headers = []
i = 0
while i < len(args):
    a = args[i]
    if a == "--c":
        lang_c = True
    elif a == "--like":
        like = args[i + 1]
        i += 1
    elif a == "--depth":
        depth = int(args[i + 1])
        i += 1
    else:
        headers.append(a)
    i += 1
if not like:
    like = "Quake/cl_main.c" if lang_c else "Quake/game/world.cpp"
with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    entries = json.load(fh)
want = os.path.normcase(os.path.abspath(os.path.join(TREE, like)))
entry = next((e for e in entries if os.path.normcase(os.path.abspath(e["file"])) == want), None)
if not entry:
    sys.exit("header_cost: %s is not in compile_commands.json" % like)
tmpdir = os.path.join(TREE, "scratch", "header_cost")
os.makedirs(tmpdir, exist_ok=True)
src = os.path.join(tmpdir, "hc.c" if lang_c else "hc.cpp")
with open(src, "w") as fh:
    for h in headers:
        fh.write('#include "%s"\n' % h)
argv = entry["arguments"][:-1]
argv = [a for a in argv if a not in ("/TP", "/TC")] + ["/TC" if lang_c else "/TP", "/clang:-ftime-trace",
                                                      "/clang:-ftime-trace-granularity=0", "/Fo" + tmpdir + "/", src]
best = None
for _ in range(3):
    r = subprocess.run(argv, cwd=entry["directory"], capture_output=True, text=True, check=False)
    if r.returncode != 0:
        sys.exit("header_cost: compile failed:\n" + (r.stdout + r.stderr)[:3000])
    trace = os.path.splitext(src)[0] + ".json"
    with open(trace, encoding="utf-8") as fh:
        ev = json.load(fh)["traceEvents"]
    tot = next(e["dur"] for e in ev if e.get("name") == "Total ExecuteCompiler")
    if best is None or tot < best[0]:
        best = (tot, ev)
tot, ev = best
print("%s (%s, like %s): %.1f ms" % (" ".join(headers), "C" if lang_c else "C++", like, tot / 1000.0))
# "Source" spans are async begin/end pairs ("b" then its "e"), written as each header finishes
srcs = []
pending = None
for e in ev:
    if e.get("name") != "Source":
        continue
    if e.get("ph") == "b":
        pending = e
    elif e.get("ph") == "e" and pending is not None:
        srcs.append({"ts": pending["ts"], "dur": e["ts"] - pending["ts"], "args": pending.get("args", {})})
        pending = None
srcs.sort(key=lambda e: (e["ts"], -e["dur"]))
# nesting by time containment: a stack of open intervals
stack = []
rows = []
for e in srcs:
    while stack and e["ts"] >= stack[-1]["ts"] + stack[-1]["dur"]:
        stack.pop()
    d = len(stack)
    if d < depth:
        name = e.get("args", {}).get("detail", "?").replace("\\", "/")
        rows.append((d, e["dur"], name))
    stack.append(e)
for d, dur, name in rows:
    if dur >= 2000:
        short = name.split("/Include/")[-1].split("/include/")[-1]
        if "/Quake/" in name:
            short = name.split("/Quake/")[-1]
        print("%s%6.1f ms  %s" % ("  " * d, dur / 1000.0, short))
