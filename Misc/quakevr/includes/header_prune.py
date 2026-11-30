"""header_prune.py [--apply] [--keep REGEX] [-j N] <header> : drops the includes a header does not use itself, and gives
each file that relied on them through it the headers it actually uses (includes11, 2026-11-30).

1. clang-include-cleaner on the header (as its own main file) lists the includes no name in the header's text needs.
   --drop REGEX also drops the matching includes the header still uses: the ones it will forward-declare instead
   (run before adding the declarations, so the users' plans still see the names as the dropped headers'; includes12).
   Kept anyway: <system> includes (the tool maps their names to detail headers: glm/detail/..., ucrt internals) and any
   include matching --keep (a regex on the spelled name).
2. The header's users: every compile_commands.json file that includes it, directly or through another project header.
3. Each user, with the header still whole, goes through clang-include-cleaner; of its "+" insertions (names it uses from
   headers it does not include itself), the ones the pruned header no longer brings (its remaining includes' closure,
   from clang-cl /showIncludes) are added to that user, after its include of the header (or of the header that brings it).
Prints the plan; --apply edits the files. Then: syntax_check.py over the users, build, commit.
Example: header_prune.py Quake/vr/vr_box3d_internal.hpp ; header_prune.py --apply --keep "q_defs" Quake/vr/vr_menu_internal.hpp"""
import concurrent.futures
import json
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
TOOL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-include-cleaner.exe"
INC_RE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')

args = sys.argv[1:]
apply = False
keep = None
force = None
jobs = os.cpu_count() or 8
header = None
i = 0
while i < len(args):
    a = args[i]
    if a == "--apply":
        apply = True
    elif a == "--drop":
        force = re.compile(args[i + 1])
        i += 1
    elif a == "--keep":
        keep = re.compile(args[i + 1])
        i += 1
    elif a == "-j":
        jobs = int(args[i + 1])
        i += 1
    else:
        header = a
    i += 1
if not header:
    sys.exit(__doc__)
header = os.path.abspath(header if os.path.isabs(header) else os.path.join(TREE, header))
hname = os.path.basename(header)


def norm(p):
    return os.path.normcase(os.path.abspath(p)).replace("\\", "/")


with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    entries = json.load(fh)
by_file = {norm(os.path.join(e["directory"], e["file"])): e for e in entries}


def read(p):
    with open(p, encoding="utf-8", errors="replace") as fh:
        return fh.read()


def cleaner(path):
    r = subprocess.run([TOOL, "-p", TREE, "--print=changes", path], capture_output=True, text=True, check=False)
    rem, ins = [], []
    for ln in r.stdout.splitlines():
        m = re.match(r'^- ([<"])([^>"]+)[>"] @Line:(\d+)', ln)
        if m:
            rem.append((m.group(1), m.group(2), int(m.group(3))))
        m = re.match(r'^\+ ([<"])([^>"]+)[>"]', ln)
        if m:
            ins.append((m.group(1), m.group(2)))
    return rem, ins


# 1. The header's own unused includes.
rem, _ = cleaner(header)
drop = [(q, n, ln) for q, n, ln in rem if q == '"' and not (keep and keep.search(n))]
if force:  # --drop: includes the header will forward-declare instead (run it before adding the declarations)
    have = {ln for _, _, ln in drop}
    for n, txt in enumerate(read(header).splitlines(), 1):
        m = INC_RE.match(txt)
        if m and m.group(1) == '"' and force.search(m.group(2)) and n not in have:
            drop.append(('"', m.group(2), n))
# The tool does not count a using-directive as a use: keep a header that opens a namespace the header's
# `using namespace a::b;` names (vr_box3d_internal.hpp's qvr::progs, from vr_progs.hpp).
used_ns = set(re.findall(r"^\s*using\s+namespace\s+([\w:]+)\s*;", read(header), re.M))


def opens_used_ns(name):
    p = os.path.join(os.path.dirname(header), name)
    if not os.path.exists(p):
        return False
    txt = read(p)
    return any(re.search(r"namespace\s+(\w+::)*%s\b" % re.escape(ns.split("::")[-1]), txt) for ns in used_ns
               if ns.split("::")[-1] not in ("qvr", "detail"))


drop = [d for d in drop if not opens_used_ns(d[1])]
if not drop:
    sys.exit("header_prune: %s uses all its includes" % hname)
drop_lines = {ln for _, _, ln in drop}
hlines = read(header).splitlines(keepends=True)
kept_incs = []
for n, ln in enumerate(hlines, 1):
    m = INC_RE.match(ln)
    if m and n not in drop_lines and not m.group(2).endswith(".inc"):  # .inc pieces need the header's body
        kept_incs.append(ln.strip())

# 2. Users: files including the header directly or through project headers.
src_files = []
for root, _, names in os.walk(os.path.join(TREE, "Quake")):
    for nm in names:
        if nm.endswith((".c", ".cpp", ".h", ".hpp", ".inc")):
            src_files.append(os.path.join(root, nm))
includers = {}
for p in src_files:
    try:
        txt = read(p)
    except OSError:
        continue
    for ln in txt.splitlines():
        m = INC_RE.match(ln)
        if m:
            includers.setdefault(os.path.basename(m.group(2)), set()).add(norm(p))
via = {}  # user TU -> the include name it reaches the header by
todo = [(hname, hname)]
seen = set()
while todo:
    name, direct = todo.pop()
    if name in seen:
        continue
    seen.add(name)
    for p in includers.get(name, ()):
        if p == norm(header):
            continue
        if p in by_file:
            via.setdefault(p, name)
        elif p.endswith((".h", ".hpp")):
            todo.append((os.path.basename(p), direct))
users = sorted(via)

# 3. What the pruned header still brings (its kept includes' closure) and what it brought whole (the whole header's):
# a user gets only the headers the dropped includes used to bring it (not the ones it reaches by its other includes).
e0 = by_file[users[0]]


def closure(lines):
    with tempfile.NamedTemporaryFile("w", suffix=".cpp", delete=False, dir=os.path.dirname(header)) as tf:
        tf.write("".join(k + "\n" for k in lines))
        probe = tf.name
    argv = [a for a in e0["arguments"][:-1] if not a.startswith("/Fo") and a != "/c"] + ["/Zs", "/showIncludes", probe]
    r = subprocess.run(argv, cwd=e0["directory"], capture_output=True, text=True, check=False)
    with open(probe, "w") as fh:  # emptied, left for the caller's scratch cleanup (no deletes in this workflow)
        fh.write("")
    os.replace(probe, os.path.join(TREE, "scratch", "header_prune_probe.cpp"))
    if r.returncode != 0:
        errs = [ln for ln in (r.stdout + r.stderr).splitlines() if "error" in ln][:8]
        sys.exit("header_prune: the kept includes do not compile alone:\n" + "\n".join(errs))
    out = set()
    for ln in r.stdout.splitlines():
        m = re.match(r"^Note: including file:\s*(.*)$", ln)
        if m:
            out.add(norm(m.group(1).strip()))
    return out


reach = closure(kept_incs)
reach_old = closure(['#include "%s"' % header.replace("\\", "/")]) | {norm(header)}


def reached(spelled, where=None):
    s = "/" + spelled.replace("\\", "/").lower()
    return any(p.endswith(s) for p in (reach if where is None else where))


def user_plan(p):
    _, ins = cleaner(p)
    txt = read(p)
    have = {m.group(2) for m in map(INC_RE.match, txt.splitlines()) if m}
    add = [(q, n) for q, n in ins
           if q == '"' and n not in have and not reached(n) and reached(n, reach_old)]
    return p, add


plan = {}
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    for p, add in ex.map(user_plan, users):
        if add:
            plan[p] = add

rel = lambda p: os.path.relpath(p, TREE).replace("\\", "/")
print("%s: drop %d of its includes: %s" % (hname, len(drop), " ".join(n for _, n, _ in drop)))
for p in users:
    if p in plan:
        print("  %s (via %s): + %s" % (rel(p), via[p], " ".join(n for _, n in plan[p])))
print("header_prune: %d users, %d get includes, %d added" % (len(users), len(plan), sum(len(v) for v in plan.values())))
if not apply:
    sys.exit(0)

with open(header, "w", encoding="utf-8", newline="") as fh:
    fh.write("".join(ln for n, ln in enumerate(hlines, 1) if n not in drop_lines))
for p, add in plan.items():
    lines = read(p).splitlines(keepends=True)
    at = None
    for n, ln in enumerate(lines):
        m = INC_RE.match(ln)
        if m and os.path.basename(m.group(2)) == via[p]:
            at = n + 1
            break
    if at is None:
        at = max((n + 1 for n, ln in enumerate(lines) if INC_RE.match(ln)), default=0)
    nl = "\r\n" if lines and lines[0].endswith("\r\n") else "\n"
    lines[at:at] = ['#include "%s"%s' % (n, nl) for _, n in add]
    with open(p, "w", encoding="utf-8", newline="") as fh:
        fh.write("".join(lines))
print("header_prune: applied")

# 4. The tool misses uses it cannot see from the header alone (names in .inc pieces the header includes, macros a
# user expands, using-directives): syntax-check the users and put back the dropped header that declares each name
# an error asks for, until they all compile (or nothing more can be put back).
NAME_RE = re.compile(r"error: (?:use of undeclared identifier|unknown type name|no member named|no template named|"
                     r"unknown class name|expected namespace name|use of undeclared label)[^']*'([\w:]+)'|"
                     r"error: '([\w:]+)' is not a class, namespace")


def syntax(p):
    e = by_file[p]
    argv = [a for a in e["arguments"] if not a.startswith("/Fo") and a != "/c"]
    argv.insert(-1, "/Zs")
    r = subprocess.run(argv, cwd=e["directory"], capture_output=True, text=True, check=False)
    return p, r.returncode, r.stdout + r.stderr


def declares(name, txt):
    n = re.escape(name.split("::")[-1])
    return re.search(r"(\b(struct|class|enum|union|namespace|using|typedef|define)\s+(class\s+)?%s\b)|"
                     r"(\b%s\s*(\(|;|=|\[|\{|,))" % (n, n), txt) is not None


dropped = {ln: n for _, n, ln in drop}
for rnd in range(8):
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        res = list(ex.map(syntax, users))
    bad = [(p, out) for p, rc, out in res if rc != 0]
    if not bad:
        print("header_prune: %d users compile" % len(users))
        break
    names = set()
    for _, out in bad:
        for t in NAME_RE.findall(out):
            names.update(x for x in t if x)
    back = set()
    for ln, n in dropped.items():
        p = os.path.join(os.path.dirname(header), n)
        txt = read(p) if os.path.exists(p) else ""
        if any(declares(x, txt) for x in names):
            back.add(ln)
    if not back:
        print("header_prune: %d users still fail, nothing left to put back (fix by hand):" % len(bad))
        for p, out in bad:
            print("  %s: %s" % (rel(p), next((l for l in out.splitlines() if "error" in l), "")[:200]))
        break
    for ln in back:
        drop_lines.discard(ln)
        print("  put back %s (round %d)" % (dropped.pop(ln), rnd + 1))
    with open(header, "w", encoding="utf-8", newline="") as fh:
        fh.write("".join(ln for n, ln in enumerate(hlines, 1) if n not in drop_lines))
