"""header_fix.py [--apply] [headers...]: makes engine headers self-contained (compilable on their own), so that a file
can include exactly the headers it uses instead of quakedef.h. Headers are taken in quakedef.h's include order (an order
that compiles); for each one, the headers it needs are found by compiling it alone and adding, one at a time, the
earlier header that defines the first unknown name the compiler reports (a symbol index of Quake/*.h). The result is
written at the top of the header (after its include guard), in quakedef.h's order. Default headers: quakedef.h's.
Prints per header what it would add, or why it gave up."""
import glob
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
Q = os.path.join(TREE, "Quake")
apply = "--apply" in sys.argv
only = [a for a in sys.argv[1:] if not a.startswith("--")]


def read(p):
    with open(p, encoding="utf-8", errors="replace", newline="") as fh:
        return fh.read()


# quakedef.h's order, its nested includes expanded (host.h etc.), SDL lines dropped
order = []


def expand(name, seen):
    p = os.path.join(Q, name)
    if name in seen or not os.path.exists(p):
        return
    seen.add(name)
    for m in re.finditer(r'^\s*#\s*include\s*"([^"/]+\.h)"', read(p), re.M):
        expand(m.group(1), seen)
    if name != "quakedef.h":
        order.append(name)


expand("quakedef.h", set())
rank = {h: i for i, h in enumerate(order)}

# symbol index: name -> headers that define it
index = {}
pats = [r"^\s*typedef\s+(?:struct|union|enum)\s+(\w+)\s*\{?\s*$",r"^\s*#\s*define\s+(\w+)", r"^\s*typedef\b[^;{]*?\b(\w+)\s*;", r"^\s*}\s*(\w+)\s*;", r"^\s*(?:struct|enum|union)\s+(\w+)\s*\{?\s*$",
        r"^\s*(?:extern\s+)?[\w\s\*]+?\b(\w+)\s*(?:\[[^\]]*\])?\s*;", r"^[\w\s\*]+?\b(\w+)\s*\(", r"^\s+(\w+)\s*(?:=[^,]*)?,"]
for h in order:
    text = read(os.path.join(Q, h))
    for pat in pats:
        for m in re.finditer(pat, text, re.M):
            index.setdefault(m.group(1), []).append(h)

for p in glob.glob(os.path.join(Q, "*.h")):  # the other engine headers too (after quakedef.h's own)
    hn = os.path.basename(p)
    if hn not in rank:
        rank[hn] = 500 + len(rank)
        for pat in pats:
            for m in re.finditer(pat, read(p), re.M):
                index.setdefault(m.group(1), []).append(hn)
for h in order:
    for m in re.finditer(r"\benum\s+(\w+)\s*\{", read(os.path.join(Q, h))):
        index.setdefault(m.group(1), []).append(h)
# SDL's core headers (quakedef.h's): their names -> the header, ranked before everything
sdl_names = {}
for sh in ("SDL_atomic.h", "SDL_assert.h", "SDL_version.h", "SDL_stdinc.h"):
    for m in re.finditer(r"\b(SDL_\w+)", read(os.path.join(TREE, "Windows", "SDL2", "include", sh))):
        sdl_names.setdefault(m.group(1), sh)
    rank[sh] = -10 + len(sdl_names) % 1
enum_rx = re.compile(r"(\w+\.h)\((\d+),\d+\): error: forward references to 'enum'")
with open(os.path.join(TREE, "compile_commands.json"), encoding="utf-8") as fh:
    like = os.path.normcase(os.path.join(Q, "cl_main.c"))
    entry = next(e for e in json.load(fh) if os.path.normcase(os.path.abspath(e["file"])) == like)
outdir = os.path.join(TREE, "scratch", "header_fix")
os.makedirs(outdir, exist_ok=True)
name_rx = re.compile(r"error: (?:unknown type name|use of undeclared identifier|call to undeclared function|"
                     r"declaration of 'struct|variable has incomplete type 'struct|field has incomplete type '(?:struct )?)"
                     r"\s*'?(\w+)'?")


def compile_with(pre, h):
    src = os.path.join(outdir, h.replace(".", "_").replace("/", "_") + ".c")
    with open(src, "w") as fh:
        for x in pre:
            fh.write('#include "%s"\n' % x)
        fh.write('#include "%s"\n' % h)
    argv = [a for a in entry["arguments"][:-1] if a not in ("/TP", "/TC", "/c")] + ["/TC", "/Zs", src]
    r = subprocess.run(argv, cwd=entry["directory"], capture_output=True, text=True, check=False)
    return r.returncode, r.stdout + r.stderr


def insert(h, adds):
    p = os.path.join(Q, h)
    text = read(p)
    nl = "\r\n" if "\r\n" in text else "\n"
    m = re.search(r"^#if(?:ndef\s+|\s+!\s*defined\s*\(\s*)(\w+)\s*\)?\s*\r?\n\s*#define\s+\1\b[^\n]*\n", text, re.M) or \
        re.search(r"^#pragma once[^\n]*\n", text, re.M)
    if not m:
        return False
    block = nl + "".join('#include "%s"%s' % (a, nl) for a in adds)
    text = text[:m.end()] + block + text[m.end():]
    with open(p, "w", encoding="utf-8", newline="") as fh:
        fh.write(text)
    return True


targets = only or order
for h in targets:
    pre = []
    rc, out = compile_with(pre, h)
    gave_up = None
    for _ in range(25):
        if rc == 0:
            break
        m = name_rx.search(out)
        name = m.group(1) if m else None
        e = enum_rx.search(out)
        if e and (not m or e.start() < m.start()):  # `enum tag` named before its definition: the tag's header
            ep = os.path.join(Q, e.group(1))
            ep = ep if os.path.exists(ep) else os.path.join(Q, "vr", e.group(1))
            line = read(ep).split("\n")[int(e.group(2)) - 1]
            t = re.search(r"\benum\s+(\w+)", line)
            name = t.group(1) if t else None
        if not name:
            gave_up = next((ln for ln in out.splitlines() if "error" in ln), out[:200]).replace("\\", "/").split("/Quake/")[-1]
            break
        cands = [c for c in index.get(name, []) if c != h and c not in pre and rank.get(c, 999) < rank.get(h, 999)]
        if not cands and re.match(r"^(GL|gl[A-Z]|PFNGL)", name) and h != "q_gl.h":
            cands = ["q_gl.h"]
        if not cands and name in sdl_names and name not in pre:
            cands = [sdl_names[name]]
        if not cands and "q_stdinc.h" not in pre and h != "q_stdinc.h":
            cands = ["q_stdinc.h"]  # (a C library name: stdint.h, stdio.h, ... come with q_stdinc.h)
        if not cands:
            gave_up = "no earlier header defines '%s'" % name
            break
        pre.append(min(cands, key=lambda c: rank[c]))
        pre.sort(key=lambda c: rank[c])
        rc, out = compile_with(pre, h)
    if rc != 0:
        print("%-16s GAVE UP: %s (so far: %s)" % (h, (gave_up or "too many steps")[:150], " ".join(pre)))
        continue
    if pre:
        ok = insert(h, pre) if apply else True
        print("%-16s + %s%s" % (h, " ".join(pre), "" if ok else "  (NO GUARD FOUND: not written)"))
