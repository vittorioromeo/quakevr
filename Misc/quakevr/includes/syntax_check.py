"""syntax_check.py <path-regex> [--grep TEXT] [--define NAME[=V]]... [-j N]: syntax-only compile (clang-cl /Zs) of every compile_commands.json
entry whose path matches the regex (and whose source contains TEXT, if given). Prints each failing file with its first
error lines, then 'syntax: N ok, F failed'. The fastest "does every file still compile" loop for an include change
(includes-7): all 1380 files in ~4 min, no objects, no link. In Git Bash give the regex without a leading '/'
(MSYS rewrites it as a path): syntax_check.py "Quake", syntax_check.py "Quake.(?!game)" --grep glm."""
import concurrent.futures
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
args = sys.argv[1:]
grep = None
defines = []
jobs = 12
pat = None
i = 0
while i < len(args):
    if args[i] == "--grep":
        grep = args[i + 1]
        i += 2
    elif args[i] == "--define":
        defines.append("/D" + args[i + 1])
        i += 2
    elif args[i] == "-j":
        jobs = int(args[i + 1])
        i += 2
    else:
        pat = re.compile(args[i])
        i += 1
with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    entries = json.load(fh)
sel = []
for e in entries:
    f = os.path.abspath(os.path.join(e["directory"], e["file"])).replace("\\", "/")
    if pat and not pat.search(f):
        continue
    if grep:
        try:
            with open(f, encoding="utf-8", errors="replace") as fh:
                if grep not in fh.read():
                    continue
        except OSError:
            continue
    sel.append(e)


def run(e):
    argv = [a for a in e["arguments"] if not a.startswith("/Fo") and a != "/c"]
    argv.insert(-1, "/Zs")
    for d in defines:
        argv.insert(-1, d)
    r = subprocess.run(argv, cwd=e["directory"], capture_output=True, text=True, check=False)
    return e["file"], r.returncode, r.stdout + r.stderr


bad = 0
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    for f, rc, out in ex.map(run, sel):
        if rc != 0:
            bad += 1
            errs = [l for l in out.splitlines() if "error" in l][:4]
            print("FAIL %s" % f.replace("\\", "/").split("/Quake/")[-1])
            for l in errs:
                print("    " + l.strip()[:220])
print("syntax: %d ok, %d failed" % (len(sel) - bad, bad))
