"""include_check.py [-j N] [--edit] [--ignore REGEXES] <file|dir|glob>... : runs clang-include-cleaner (the LLVM that
ships with VS 2026, the same clang as the build) over the given source files with the flags of compile_commands.json
(Misc/quakevr/compile_db.py writes it; make_compile_commands.py calls it) and lists, per file, the includes it would remove ("-") and add ("+").
A directory means its .c/.cpp files (not recursive with a trailing "/" ... recursive with "/**").
--edit applies the tool's edits (review them: it adds the header that declares a symbol, which may be a detail header
that an umbrella should provide). --ignore: comma-separated regexes of headers never to touch (default: the system and
SDL headers' internals are left to the tool's own mapping). Prints one summary line at the end:
  include_check: N files, R removals, A insertions, F failed."""
import concurrent.futures
import glob
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
TOOL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-include-cleaner.exe"

args = sys.argv[1:]
jobs = os.cpu_count() or 8
edit = False
ignore = ""
paths = []
i = 0
while i < len(args):
    a = args[i]
    if a == "-j":
        jobs = int(args[i + 1])
        i += 1
    elif a == "--edit":
        edit = True
    elif a == "--ignore":
        ignore = args[i + 1]
        i += 1
    else:
        paths.append(a)
    i += 1

cc_path = os.path.join(TREE, "compile_commands.json")
if not os.path.exists(cc_path):
    sys.exit("include_check: no compile_commands.json (run make_compile_commands.py)")
with open(cc_path, encoding="utf-8") as fh:
    known = {os.path.normcase(os.path.abspath(e["file"])) for e in json.load(fh)}

files = []
for p in paths:
    p = p if os.path.isabs(p) else os.path.join(TREE, p)
    if os.path.isdir(p):
        cand = glob.glob(os.path.join(p, "*.c")) + glob.glob(os.path.join(p, "*.cpp"))
    elif p.endswith("/**"):
        cand = glob.glob(os.path.join(p[:-3], "**", "*.c*"), recursive=True)
    else:
        cand = glob.glob(p)
    for c in cand:
        if os.path.normcase(os.path.abspath(c)) in known:
            files.append(os.path.abspath(c))
files = sorted(set(files))


def run(f):
    cmd = [TOOL, "-p", TREE, "--print=changes"]
    if edit:
        cmd.append("--edit")
    if ignore:
        cmd.append("--ignore-headers=" + ignore)
    cmd.append(f)
    r = subprocess.run(cmd, capture_output=True, text=True, check=False)
    return f, r.returncode, r.stdout, r.stderr


removals = insertions = failed = 0
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
    for f, rc, out, err in ex.map(run, files):
        lines = [ln for ln in out.splitlines() if ln[:1] in "+-"]
        rel = os.path.relpath(f, TREE).replace("\\", "/")
        if rc != 0:
            failed += 1
            first = next((ln for ln in err.splitlines() if "error" in ln), err.strip()[:200])
            print("%s: FAILED %s" % (rel, first[:200]))
            continue
        if lines:
            print("%s: %s" % (rel, "  ".join(lines)))
        removals += sum(1 for ln in lines if ln.startswith("-"))
        insertions += sum(1 for ln in lines if ln.startswith("+"))
print("include_check: %d files, %d removals, %d insertions, %d failed" % (len(files), removals, insertions, failed))
