"""replace_vr_cvars.py [--apply] [--add FILE...]: each file that includes vr_cvars.hpp gets the cvars/vr_cvars_<area>.hpp
headers of the cvars it names instead (includes-8; gen_cvar_areas.py writes them). A file that uses what else
vr_cvars.hpp has (QVR_RULE / QVR_PREF / QVR_OWN, qvrKindMask, vr_backend, weaponSlotCount, obs::hides,
recordingClean, reloadModeBest, the .inc itself) keeps vr_cvars.hpp. A file's words include those of the .inc pieces
it includes (not the data tables). Without --apply: prints what it would do.
--add FILE...: for files that name cvars they no longer get through a header (a syntax check's "undeclared identifier
'vr_...'"), add the area headers of every cvar they name after their last top-level include (a .inc piece's includer
gets them)."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
Q = os.path.join(TREE, "Quake")
sys.path.insert(0, HERE)
import gen_cvar_areas  # noqa: E402

KEEP = {"QVR_RULE", "QVR_PREF", "QVR_OWN", "qvrKindMask", "vr_backend", "weaponSlotCount", "hides", "recordingClean",
        "reloadModeBest", "QVR_CVAR"}
MAX_AREAS = 24  # more than this: the file keeps vr_cvars.hpp
WORD = re.compile(r"\b\w+\b")
INC = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
table = gen_cvar_areas.areas()
header_of = {n: h for h, ns in table.items() for n in ns}


def strip(t):
    t = re.sub(r"/\*.*?\*/", " ", t, flags=re.S)
    t = re.sub(r"//[^\n]*", " ", t)
    return re.sub(r'"(\\.|[^"\\\n])*"', '""', t)


def words(path, seen=None):
    seen = seen if seen is not None else set()
    if path in seen or not os.path.exists(path):
        return set()
    seen.add(path)
    with open(path, encoding="utf-8", errors="replace") as fh:
        raw = fh.read()
    w = set(WORD.findall(strip(raw)))
    for inc in INC.findall(raw):
        if inc.endswith(".inc") and inc not in ("vr_cvars.inc", "vr_tunables.inc", "vr_agholds.inc"):
            p = os.path.join(os.path.dirname(path), inc)
            if os.path.exists(p):
                with open(p, encoding="utf-8", errors="replace") as fh:
                    if "QVR_CVAR(" in fh.read():
                        continue  # a data table that names cvars to declare them
                w |= words(p, seen)
    return w


def includes_for(ws):
    return sorted({header_of[x] for x in ws if x in header_of})


def inc_lines(path, hs):
    rel = os.path.relpath(os.path.join(Q, "vr", "cvars"), os.path.dirname(path)).replace("\\", "/")
    return ['#include "%s/%s"' % (rel, h) for h in hs]


def replace(path, apply):
    with open(path, encoding="utf-8", newline="") as fh:
        t = fh.read()
    m = re.search(r'^[ \t]*#[ \t]*include[ \t]+"vr_cvars\.hpp"[^\r\n]*(\r?\n)', t, flags=re.M)
    if not m:
        return None
    ws = words(path)
    if ws & KEEP:
        return "keep"
    hs = includes_for(ws)
    if len(hs) > MAX_AREAS:
        return "keep"  # (a settings page that reads most areas: the whole list is as cheap)
    nl = m.group(1)
    new = "".join(l + nl for l in inc_lines(path, hs))
    t2 = t[:m.start()] + new + t[m.end():]
    if apply:
        with open(path, "w", encoding="utf-8", newline="") as fh:
            fh.write(t2)
    return "%d areas" % len(hs)


def add(path):
    """the area headers of every cvar the file names, after its last top-level include"""
    with open(path, encoding="utf-8", newline="") as fh:
        t = fh.read()
    hs = [h for h in includes_for(words(path)) if ("cvars/" + h) not in t]
    if not hs:
        return 0
    lines = t.split("\n")
    depth, last = 0, -1
    for i, l in enumerate(lines):
        s = l.strip()
        if re.match(r"#\s*if", s):
            depth += 1
        elif re.match(r"#\s*endif", s):
            depth -= 1
        elif depth == 0 and re.match(r'#\s*include\s*[<"]', s):
            last = i
        elif depth == 0 and s and not s.startswith(("#", "//", "/*", "*")):
            break
    cr = "\r" if lines[0].endswith("\r") else ""
    ins = [l + cr for l in inc_lines(path, hs)]
    lines[last + 1:last + 1] = ins
    with open(path, "w", encoding="utf-8", newline="") as fh:
        fh.write("\n".join(lines))
    return len(hs)


def main():
    a = sys.argv[1:]
    if a and a[0] == "--add":
        for f in a[1:]:
            print("%s: +%d" % (f, add(os.path.abspath(f))))
        return
    apply = "--apply" in a
    stats = {}
    for d, _, ns in os.walk(Q):
        if "external" in d or "thirdparty" in d or os.path.join("vr", "cvars") in d:
            continue
        for n in ns:
            if n.endswith((".cpp", ".hpp", ".h", ".c")):
                p = os.path.join(d, n)
                r = replace(p, apply)
                if r:
                    stats[r.split()[-1]] = stats.get(r.split()[-1], 0) + 1
                    if not apply:
                        print("%s: %s" % (os.path.relpath(p, Q), r))
    print("replace_vr_cvars: %s" % stats)


if __name__ == "__main__":
    main()
