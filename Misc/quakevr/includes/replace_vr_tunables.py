"""replace_vr_tunables.py [--apply] [--add FILE...]: each file that includes vr_tunables.hpp gets the
tunables/vr_tunables_<area>.hpp headers of the tuning constants it names instead (includes-9; gen_tunable_areas.py writes
them), plus vr_tunables_api.hpp when it calls the constants' functions (tunableFind, settingByName, the Tunables page's).
A file that uses the numbers (TunableId, tunableId_*, tunableCount, tunables[]) or reads more than MAX_AREAS areas
keeps vr_tunables.hpp. A file's words include those of the .inc pieces it includes (replace_vr_cvars.words).
Without --apply: prints what it would do.
--add FILE...: for files that name constants they no longer get through a header (a syntax check's "undeclared identifier
'vr_...'"), add the area headers of every constant they name after their last top-level include."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
Q = os.path.join(TREE, "Quake")
sys.path.insert(0, HERE)
import gen_tunable_areas  # noqa: E402
import replace_vr_cvars  # noqa: E402

KEEP = {"TunableId", "tunableCount", "tunables", "QVR_TUNABLE"}
API = {"tunableFind", "settingByName", "tunablesInit", "tunablesLoad", "tunablesTakeConfigLines", "tunableTakeConfigLine",
       "TunableChoice", "TunableRow", "tunableIndex", "tunableDefault", "tunableChanged", "tunablesChanged", "tunableRow",
       "tunableGroup", "tunableRows", "tunableStandIn", "tunableSet", "tunableReset", "tunablesResetAll",
       "tunablesShowChangedCvar"}
MAX_AREAS = 20
table = gen_tunable_areas.areas()
header_of = {n: h for h, es in table.items() for n, _, _ in es}


def includes_for(ws):
    return sorted({header_of[x] for x in ws if x in header_of})


def inc_lines(path, hs):
    rel = os.path.relpath(os.path.join(Q, "vr", "tunables"), os.path.dirname(path)).replace("\\", "/")
    return ['#include "%s/%s"' % (rel, h) for h in hs]


def replace(path, apply):
    with open(path, encoding="utf-8", newline="") as fh:
        t = fh.read()
    m = re.search(r'^[ \t]*#[ \t]*include[ \t]+"vr_tunables\.hpp"[^\r\n]*(\r?\n)', t, flags=re.M)
    if not m or os.path.basename(path) in ("vr_tunables.hpp", "vr_tunables.cpp"):
        return None
    ws = replace_vr_cvars.words(path)
    if any(w in ws or w.startswith("tunableId_") for w in KEEP) or any(w.startswith("tunableId_") for w in ws):
        return "keep"
    hs = includes_for(ws)
    if len(hs) > MAX_AREAS:
        return "keep"
    nl = m.group(1)
    lines = inc_lines(path, hs)
    if ws & API and '"vr_tunables_api.hpp"' not in t:
        lines.append('#include "vr_tunables_api.hpp"')
    new = "".join(l + nl for l in lines)
    t2 = t[:m.start()] + new + t[m.end():]
    if apply:
        with open(path, "w", encoding="utf-8", newline="") as fh:
            fh.write(t2)
    return "%d areas" % len(hs)


def add(path):
    """the area headers of every constant the file names, after its last top-level include"""
    with open(path, encoding="utf-8", newline="") as fh:
        t = fh.read()
    hs = [h for h in includes_for(replace_vr_cvars.words(path)) if ("tunables/" + h) not in t]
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
    lines[last + 1:last + 1] = [l + cr for l in inc_lines(path, hs)]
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
        if "external" in d or "thirdparty" in d or os.path.join("vr", "tunables") in d:
            continue
        for n in ns:
            if n.endswith((".cpp", ".hpp", ".h", ".c")):
                p = os.path.join(d, n)
                r = replace(p, apply)
                if r:
                    stats[r.split()[-1]] = stats.get(r.split()[-1], 0) + 1
                    if not apply:
                        print("%s: %s" % (os.path.relpath(p, Q), r))
    print("replace_vr_tunables: %s" % stats)


if __name__ == "__main__":
    main()
