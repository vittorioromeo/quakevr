"""hoist_inc_includes.py [--apply] <file>... : a .inc piece included inside a namespace (the menu pages' `namespace
menu_detail { #include "vr_menu_props.inc" }`) may itself include headers for what it uses; those must already be
included at file scope, or their first inclusion lands inside the namespace (`menu_detail::za::Vector`). For each
file: the headers its .inc pieces include (recursively) that the file does not include itself are added before its
first namespace, after its last file-scope include (includes11, 2026-11-30, after header_prune.py made a header stop
bringing them)."""
import os
import re
import sys

INC_RE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')
args = sys.argv[1:]
apply = "--apply" in args
files = [a for a in args if a != "--apply"]


def read(p):
    with open(p, encoding="utf-8", errors="replace") as fh:
        return fh.read()


def inc_headers(p, seen):
    out = []
    for ln in read(p).splitlines():
        m = INC_RE.match(ln)
        if not m:
            continue
        q = os.path.join(os.path.dirname(p), m.group(2))
        if m.group(2).endswith(".inc"):
            if os.path.exists(q) and q not in seen:
                seen.add(q)
                out += inc_headers(q, seen)
        else:
            out.append((m.group(1), m.group(2)))
    return out


for f in files:
    lines = read(f).splitlines(keepends=True)
    first_ns = next((i for i, ln in enumerate(lines) if re.match(r"^\s*namespace\b", ln)), len(lines))
    have = {INC_RE.match(ln).group(2) for ln in lines[:first_ns] if INC_RE.match(ln)}
    want = []
    for i, ln in enumerate(lines[first_ns:], first_ns):
        m = INC_RE.match(ln)
        if m and m.group(2).endswith(".inc"):
            q = os.path.join(os.path.dirname(f), m.group(2))
            if os.path.exists(q):
                for qt, h in inc_headers(q, {q}):
                    if h not in have and (qt, h) not in want:
                        want.append((qt, h))
    if not want:
        continue
    print("%s: + %s" % (os.path.basename(f), " ".join(h for _, h in want)))
    if apply:
        at = max(i + 1 for i, ln in enumerate(lines[:first_ns]) if INC_RE.match(ln))
        nl = "\r\n" if lines[0].endswith("\r\n") else "\n"
        lines[at:at] = ["#include %s%s%s // (its .inc pieces, included inside a namespace)%s" % (
            qt, h, ">" if qt == "<" else '"', nl) for qt, h in want]
        with open(f, "w", encoding="utf-8", newline="") as fh:
            fh.write("".join(lines))
