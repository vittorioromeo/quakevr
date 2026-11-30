"""fix_vr_api_areas.py <syntax_check output> : for each failing file whose errors name a vr_api.h declaration it no longer
reaches (a file that had vr_api.h through another header, or a macro's use), adds the vr_api_<area>.h that declares it
after the file's other includes (includes12; split_vr_api.py made the areas). Then rerun syntax_check.py."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
VR = os.path.join(TREE, "Quake", "vr")
area_names = {}
for f in sorted(os.listdir(VR)):
    m = re.match(r"vr_api_(\w+)\.h$", f)
    if m and m.group(1) not in ("types", "render"):
        t = open(os.path.join(VR, f), encoding="utf-8").read()
        t = re.sub(r"//[^\n]*", " ", re.sub(r"/\*.*?\*/", " ", t, flags=re.S))
        for n in set(re.findall(r"#\s*define\s+(\w+)", t)) | set(re.findall(r"\b(\w+)\s*\(", t)) \
                | set(re.findall(r"\bextern\s+[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;", t)) \
                | set(re.findall(r"}\s*(\w+)\s*;", t)):
            area_names.setdefault(n, f)
need = {}
cur = None
for ln in open(sys.argv[1], encoding="utf-8", errors="replace"):
    m = re.match(r"^FAIL (\S+)", ln)
    if m:
        cur = os.path.join(TREE, "Quake", m.group(1))
        continue
    m = re.search(r"(?:undeclared identifier|undeclared function|unknown type name) '(\w+)'", ln)
    if cur and m and m.group(1) in area_names:
        need.setdefault(cur, set()).add(area_names[m.group(1)])
INC = re.compile(r'^\s*#\s*include\s*[<"]')
for p, hs in sorted(need.items()):
    t = open(p, encoding="utf-8", newline="").read()
    nl = "\r\n" if "\r\n" in t else "\n"
    lines = t.split(nl)
    hs = sorted(hs)
    lines = [ln for ln in lines if ln.strip() not in ['#include "%s"' % h for h in hs]]  # (re)placed below
    # before the file's first included source piece (a .c/.cpp/.inc that may call it), else after its last include
    pieces = [i for i, ln in enumerate(lines) if re.match(r'^\s*#\s*include\s*"[^"]+\.(c|cpp|inc)"', ln)]
    at = pieces[0] if pieces else max((i + 1 for i, ln in enumerate(lines) if INC.match(ln)), default=0)
    lines[at:at] = ['#include "%s"' % h for h in hs]
    open(p, "w", encoding="utf-8", newline="").write(nl.join(lines))
    print("%s: + %s" % (os.path.relpath(p, TREE), " ".join(hs)))
print("fix_vr_api_areas: %d files" % len(need))
