"""obj_compare.py <base-rev> [files...]: proves an include change is mechanical: each file is compiled as it is at
<base-rev> and as it is now (Release flags of compile_commands.json, no debug info, /Brepro, the copies' folder mapped to
one name so __FILE__ matches) and the two objects must be byte-identical. A missing header that only changes an #ifdef
(a feature macro no longer defined) shows up here, where the build would still pass. Default files: the C/C++ files
changed since <base-rev>. Prints the differing files, then "obj_compare: N identical, D differ, F failed"."""
import concurrent.futures
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
base = sys.argv[1]
files = sys.argv[2:]
if not files:
    out = subprocess.run(["git", "-C", TREE, "diff", "--name-only", base, "--", "*.c", "*.cpp"], capture_output=True,
                         text=True, check=True).stdout
    files = [ln for ln in out.splitlines() if ln]
with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    entries = {os.path.normcase(os.path.abspath(e["file"])): e for e in json.load(fh)}
work = os.path.join(TREE, "scratch", "obj_compare")


def build(rel):
    e = entries.get(os.path.normcase(os.path.abspath(os.path.join(TREE, rel))))
    if not e:
        return rel, "skip"
    name = os.path.basename(rel)
    objs = []
    for side in ("old", "new"):
        d = os.path.join(work, side, os.path.dirname(rel))
        os.makedirs(d, exist_ok=True)
        if side == "old":
            r = subprocess.run(["git", "-C", TREE, "show", "%s:%s" % (base, rel)], capture_output=True, check=False)
            if r.returncode != 0:
                return rel, "new file"
            data = r.stdout
        else:
            with open(os.path.join(TREE, rel), "rb") as fh:
                data = fh.read()
        src = os.path.join(d, name)
        with open(src, "wb") as fh:
            fh.write(data)
        obj = src + ".obj"
        # the file's own folder first (its quoted includes), then the usual include paths
        argv = [a for a in e["arguments"][:-1] if a not in ("/Zi", "/Z7", "/ZI") and not a.startswith("/Fd")]
        argv += ["/I" + os.path.dirname(os.path.join(TREE, rel)), "/Brepro", "/clang:-ffile-prefix-map=%s=SRC" % d.replace("\\", "/"),
                 "/clang:-ffile-prefix-map=%s=SRC" % d, "/Fo" + obj, src]
        r = subprocess.run(argv, cwd=e["directory"], capture_output=True, text=True, check=False)
        if r.returncode != 0:
            return rel, "failed (%s): %s" % (side, (r.stdout + r.stderr).strip().splitlines()[-1][:160])
        objs.append(obj)
    with open(objs[0], "rb") as a, open(objs[1], "rb") as b:
        return rel, "same" if a.read() == b.read() else "DIFFER"


counts = {"same": 0, "DIFFER": 0, "failed": 0}
with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as ex:
    for rel, res in ex.map(build, files):
        if res == "same":
            counts["same"] += 1
        elif res == "DIFFER":
            counts["DIFFER"] += 1
            print("%s: DIFFER" % rel)
        elif res.startswith("failed"):
            counts["failed"] += 1
            print("%s: %s" % (rel, res))
print("obj_compare: %d identical, %d differ, %d failed" % (counts["same"], counts["DIFFER"], counts["failed"]))
