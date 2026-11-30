"""header_selfcheck.py [--cpp] [-j N] [headers...]: does each header compile on its own (a file that includes only it,
with the flags of Quake/cl_main.c, or of a game file with --cpp)? A header that does not is not "include what you use"
ready: its includers must include its dependencies first. Default: every Quake/*.h. Prints the failing headers with the
first error, then "header_selfcheck: N headers, F not self-contained"."""
import concurrent.futures
import glob
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
args = sys.argv[1:]
cpp = "--cpp" in args
jobs = os.cpu_count() or 8
if "-j" in args:
    jobs = int(args[args.index("-j") + 1])
    del args[args.index("-j"):args.index("-j") + 2]
heads = [a for a in args if not a.startswith("--")]
if not heads:
    heads = sorted(os.path.basename(p) for p in glob.glob(os.path.join(TREE, "Quake", "*.h")))
like = os.path.normcase(os.path.join(TREE, "Quake", "game", "world.cpp") if cpp else os.path.join(TREE, "Quake", "cl_main.c"))
with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    entry = next(e for e in json.load(fh) if os.path.normcase(os.path.abspath(e["file"])) == like)
outdir = os.path.join(TREE, "scratch", "header_selfcheck")
os.makedirs(outdir, exist_ok=True)


def check(h):
    stem = h.replace("/", "_").replace(".", "_")
    src = os.path.join(outdir, stem + (".cpp" if cpp else ".c"))
    with open(src, "w") as fh:
        fh.write('#include "%s"\n' % h)
    argv = [a for a in entry["arguments"][:-1] if a not in ("/TP", "/TC", "/c")]
    argv += ["/TP" if cpp else "/TC", "/Zs", src]
    r = subprocess.run(argv, cwd=entry["directory"], capture_output=True, text=True, check=False)
    err = next((ln for ln in (r.stdout + r.stderr).splitlines() if "error" in ln), "")
    return h, r.returncode, err


bad = 0
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
    for h, rc, err in ex.map(check, heads):
        if rc != 0:
            bad += 1
            err = err.replace("\\", "/").split("/Quake/")[-1]
            print("%-22s %s" % (h, err[:160]))
print("header_selfcheck: %d headers, %d not self-contained" % (len(heads), bad))
