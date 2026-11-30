"""split_vr_api.py [--apply] : splits Quake/vr/vr_api.h by hook area (includes12, 2026-11-30) into vr_api_<area>.h (each
area's declarations as they were, in their own extern "C") over vr_api_types.h (the base includes and the forward
declarations); vr_api.h becomes the umbrella that includes them all. Then each file that includes vr_api.h includes the
areas whose names it uses instead (a regex over its text: functions, macros, externs, types, enumerators); a file
naming none keeps vr_api.h. One run, on the whole header (the areas' first lines are the AREAS table's section
comments); after it, syntax_check.py over the users, and fix_vr_api_areas.py for any file an error shows needing
another area (a macro's or another header's use the regex does not see).
Without --apply: prints the areas (names, users) and the plan."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
VR = os.path.join(TREE, "Quake", "vr")
H = os.path.join(VR, "vr_api.h")
# (area, the line its first section comment starts with, what it holds)
AREAS = [
    ("core", "// Teleporter brushes use water contents", "liquids, the VR protocol's flags and network version"),
    ("host", "// Host lifetime and pacing", "host lifetime, pacing, lockstep, LAN servers, slow motion, frame cap, console"),
    ("runtime", "// Automated test runs", "build info, start-up timing and trace, screenshots, jobs, loose files, flat-screen views, images, GL programs' cache, the loading panel"),
    ("fs", "// Filesystem (common.c)", "filesystem, GL safe mode, run logs, diagnostics"),
    ("progs", "// Server QuakeC", "server QuakeC, the edict index, saves"),
    ("proto", "// Protocol (cl_input.c", "protocol, snapshots, model identities, broadcasts"),
    ("phys", "// Server physics", "server physics, hulls, body contacts, hit models"),
    ("client", "// Client effects", "client effects, view, console, screen, sound, menu"),
    ("content", "// Hardcoded limits", "limits, spatial audio, campaigns, continue and autosaves, music"),
]
apply = "--apply" in sys.argv[1:]


def read(p):
    with open(p, encoding="utf-8", newline="") as fh:
        return fh.read()


def strip(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    return re.sub(r"//[^\n]*", " ", s)


text = read(H)
nl = "\r\n" if "\r\n" in text else "\n"
lines = text.split(nl)
starts = []
for _, head, _ in AREAS:
    starts.append(next(i for i, ln in enumerate(lines) if ln.startswith(head)))
# The preamble: up to the first area; the body ends at the closing extern "C".
end = max(i for i, ln in enumerate(lines) if ln.strip() == "#ifdef __cplusplus")
pre = lines[:starts[0]]
bodies = [lines[starts[k]:(starts[k + 1] if k + 1 < len(starts) else end)] for k in range(len(starts))]
assert all(b.count("{") == b.count("}") for b in ("\n".join(x) for x in bodies)), "an area cuts a brace"

KEYWORDS = {"void", "float", "int", "double", "char", "unsigned", "const", "struct", "sizeof", "defined", "long",
            "short", "signed", "if", "while", "for", "return", "do", "typedef", "extern", "Sys_DoubleTime"}
names = []
for b in bodies:
    s = strip("\n".join(b))
    ns = set(re.findall(r"#\s*define\s+(\w+)", s))
    ns |= set(re.findall(r"\b(\w+)\s*\(", s))
    ns |= set(re.findall(r"}\s*(\w+)\s*;", s))
    ns |= set(re.findall(r"\bstruct\s+(\w+)\s*{", s))
    ns |= set(re.findall(r"\bextern\s+[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;", s))
    ns |= set(re.findall(r"^\s*(\w+)\s*(?:=[^,]*)?,", s, re.M))
    names.append(ns - KEYWORDS)
# An area naming another area's types includes it.
deps = []
for k, b in enumerate(bodies):
    ids = set(re.findall(r"\b\w+\b", strip("\n".join(b))))
    deps.append([j for j in range(len(bodies)) if j != k and ids & {n for n in names[j] if n.endswith("_t")}])

# Users: every file including vr_api.h by that name.
INC = re.compile(r'^(\s*#\s*include\s*")((?:vr/)?vr_api\.h)(".*)$')
users = {}
for root, _, fs in os.walk(os.path.join(TREE, "Quake")):
    for f in fs:
        p = os.path.join(root, f)
        if f.endswith((".c", ".cpp", ".h", ".hpp", ".inc")) and os.path.normcase(p) != os.path.normcase(H) \
                and not f.startswith("vr_api_"):
            t = read(p)
            if re.search(r'#\s*include\s*"(vr/)?vr_api\.h"', t):
                ids = set(re.findall(r"\b\w+\b", strip(t)))
                users[p] = [k for k in range(len(AREAS)) if ids & names[k]]
for k, (a, _, what) in enumerate(AREAS):
    print("vr_api_%s.h: %d lines, %d names, %d users, needs %s" % (
        a, len(bodies[k]), len(names[k]), sum(k in u for u in users.values()), [AREAS[j][0] for j in deps[k]]))
print("split_vr_api: %d users; %d name no area (keep vr_api.h)" % (len(users), sum(not u for u in users.values())))
if not apply:
    sys.exit(0)

GUARD = "QVR_VR_API_%s_H"
pre_txt = nl.join(pre)
# vr_api_types.h: the preamble without the umbrella's guard and extern "C" (forward declarations need none).
m = re.search(r"#ifndef QVR_VR_API_H.*?#define QVR_VR_API_H" + re.escape(nl), pre_txt, re.S)
lic = pre_txt[:pre_txt.index("// vr_api.h --")]
types = pre_txt[m.end():]
types = types.replace("#ifdef __cplusplus" + nl + 'extern "C" {' + nl + "#endif" + nl, "")
with open(os.path.join(VR, "vr_api_types.h"), "w", encoding="utf-8", newline="") as fh:
    fh.write(lic + "// vr_api_types.h -- vr_api.h's base (includes12): the few engine headers every area needs and the"
             + nl + "// engine types they name, forward. Each vr_api_<area>.h includes it." + nl + nl
             + "#ifndef QVR_VR_API_TYPES_H" + nl + "#define QVR_VR_API_TYPES_H" + nl + types.rstrip() + nl + nl
             + "#endif // QVR_VR_API_TYPES_H" + nl)
for k, (a, _, what) in enumerate(AREAS):
    g = GUARD % a.upper()
    inc = ['#include "vr_api_types.h"'] + ['#include "vr_api_%s.h"' % AREAS[j][0] for j in deps[k]]
    body = nl.join(bodies[k]).rstrip()
    with open(os.path.join(VR, "vr_api_%s.h" % a), "w", encoding="utf-8", newline="") as fh:
        fh.write(lic + "// vr_api_%s.h -- vr_api.h's %s hooks (includes12: vr_api.h by area; a file includes the areas it"
                 % (a, a) + nl + "// calls): %s." % what + nl + nl + "#ifndef %s" % g + nl + "#define %s" % g + nl + nl
                 + nl.join(inc) + nl + nl + "#ifdef __cplusplus" + nl + 'extern "C" {' + nl + "#endif" + nl + nl
                 + body + nl + nl + "#ifdef __cplusplus" + nl + "}" + nl + "#endif" + nl + nl + "#endif // %s" % g + nl)
head = pre_txt[:m.end()]
with open(H, "w", encoding="utf-8", newline="") as fh:
    fh.write(head + nl + "// QVR (includes12): by area, vr_api_<area>.h (Misc/quakevr/includes/split_vr_api.py); a file includes the"
             + nl + "// areas it calls, this header all of them." + nl
             + nl.join('#include "vr_api_%s.h" // %s' % (a, what) for a, _, what in AREAS) + nl + nl
             + "#endif // QVR_VR_API_H" + nl)
changed = 0
for p, ks in users.items():
    if not ks:
        continue
    t = read(p)
    fnl = "\r\n" if "\r\n" in t else "\n"
    out = []
    for ln in t.split(fnl):
        mm = INC.match(ln)
        if mm:
            pfx = mm.group(2)[:-len("vr_api.h")]
            out.extend('%s%svr_api_%s.h"' % (mm.group(1), pfx, AREAS[k][0]) for k in ks)
            continue
        out.append(ln)
    with open(p, "w", encoding="utf-8", newline="") as fh:
        fh.write(fnl.join(out))
    changed += 1
print("split_vr_api: applied; %d files include their areas" % changed)
