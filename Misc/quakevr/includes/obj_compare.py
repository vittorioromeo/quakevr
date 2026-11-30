"""obj_compare.py <base-rev> [files...]: proves an include change is mechanical: each file is compiled as it is at
<base-rev> and as it is now (Release flags of compile_commands.json, no debug info, /Brepro, the copies' folder mapped to
one name so __FILE__ matches) and the two objects must be byte-identical. A missing header that only changes an #ifdef
(a feature macro no longer defined) shows up here, where the build would still pass. Default files: the C/C++ files
changed since <base-rev>. Prints the differing files, then "obj_compare: N identical, D differ, F failed".
--old-tree: the old side compiles against <base-rev>'s headers too (Quake/ and the Windows include folders exported to
scratch/obj_compare/tree_<rev>/ once), for a change that also moved what headers include (includes-3: a file that got
the engine through a header). --align-lines: the new side gets a `#line` before the part both versions share (the
file's body after its include lines), so __LINE__ in asserts and messages compares equal (includes-3).
--od: both sides without optimisation (/Od): when an optimised pair differs only because the inliner saw the functions
in another order (the include order changed the order of declarations), the /Od pair still shows a different overload
or a lost #ifdef, without that noise (includes-6)."""
import concurrent.futures
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
opts = {a for a in sys.argv[1:] if a.startswith("--")}
args = [a for a in sys.argv[1:] if not a.startswith("--")]
base = args[0]
files = args[1:]
old_tree = None
if "--old-tree" in opts:
    old_tree = os.path.join(TREE, "scratch", "obj_compare", "tree_" + base.replace("/", "_"))
    if not os.path.isdir(os.path.join(old_tree, "Quake")):
        os.makedirs(old_tree, exist_ok=True)
        paths = ["Quake", "Windows/VisualStudio", "Windows/SDL2/include", "Windows/codecs/include",
                 "Windows/curl/include"]
        tar = subprocess.run(["git", "-C", TREE, "archive", "--format=tar", base] + paths, capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", old_tree.replace("\\", "/")], input=tar, check=True)


def align(old, new):
    """new with a #line before the lines it shares with old at the end, numbered as in old."""
    o = old.split(b"\n")
    n = new.split(b"\n")
    k = 0
    while k < min(len(o), len(n)) and o[-1 - k] == n[-1 - k]:
        k += 1
    if k == 0 or k == len(n):
        return new
    return b"\n".join(n[:len(n) - k] + [b"#line %d" % (len(o) - k + 1)] + n[len(n) - k:])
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
    olddata = None
    for side in ("old", "new"):
        # both sides compile from the same path (the anonymous namespaces' mangled names hash it; __FILE__)
        d = os.path.join(work, "src", os.path.dirname(rel))
        od = os.path.join(work, side, os.path.dirname(rel))
        os.makedirs(od, exist_ok=True)
        os.makedirs(d, exist_ok=True)
        if side == "old":
            r = subprocess.run(["git", "-C", TREE, "show", "%s:%s" % (base, rel)], capture_output=True, check=False)
            if r.returncode != 0:
                return rel, "new file"
            data = r.stdout
            olddata = data
        else:
            with open(os.path.join(TREE, rel), "rb") as fh:
                data = fh.read()
            if "--align-lines" in opts:
                data = align(olddata, data)
        src = os.path.join(d, name)
        with open(src, "wb") as fh:
            fh.write(data)
        obj = os.path.join(od, name + ".obj")
        # the file's own folder first (its quoted includes), then the usual include paths
        root = old_tree if (side == "old" and old_tree) else TREE
        argv = [a for a in e["arguments"][:-1] if a not in ("/Zi", "/Z7", "/ZI") and not a.startswith("/Fd")]
        if "--od" in opts:
            argv = [a for a in argv if not re.fullmatch(r"/O[12xs]", a)] + ["/Od"]
        if root != TREE:
            argv = [a.replace(TREE, root).replace(TREE.replace("\\", "/"), root.replace("\\", "/")) for a in argv]
        argv += ["/I" + os.path.dirname(os.path.join(root, rel)), "/Brepro", "/clang:-ffile-prefix-map=%s=SRC" % d.replace("\\", "/"),
                 "/clang:-ffile-prefix-map=%s=SRC" % d, "/clang:-ffile-prefix-map=%s=ROOT" % root,
                 "/clang:-ffile-prefix-map=%s=ROOT" % root.replace("\\", "/"), "/Fo" + obj, src]
        cwd = e["directory"] if root == TREE else os.path.join(root, os.path.relpath(e["directory"], TREE))
        r = subprocess.run(argv, cwd=cwd, capture_output=True, text=True, check=False)
        if r.returncode != 0:
            errs = [l for l in (r.stdout + r.stderr).splitlines() if "error" in l] or (r.stdout + r.stderr).strip().splitlines()[-1:]
            return rel, "failed (%s): %s" % (side, errs[0][:220])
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
