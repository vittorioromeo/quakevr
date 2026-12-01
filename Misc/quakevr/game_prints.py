#!/usr/bin/env python3
"""game_prints.py <files|dirs> [--dry] -- GAME_CPP_IDIOMS.md step 8: the prints typed (game_bicore.h's game::dprint /
game::bprint).

QuakeC printed a line piece by piece: `dprint ("x="); dprint (ftos (x)); dprint ("\\n");`, which the translation keeps
as one `bi::dprint (...)` statement per piece, each number through `bi::ftos` (a tempstring) and the VM's dispatch.
This rewrites a run of such statements (the same builtin, one after another, only comment lines between; the QuakeC
comments are kept above it) into one call:

    game::dprint (qstr::x_eq, x, qstr::nl);

each piece printed as its own one-argument builtin call printed it (game_bicore.h): a Str as it is, `bi::ftos (x)`
as `x` (a float, ftos's text), `bi::vtos (v)` as `v` (vtos's text). The output is the same text in the same calls.

A run is rewritten only when it has two pieces or more, or an ftos/vtos, and:
1. every piece is a plain read (fields, globals, locals, qstr constants, the typed casts): no call, no store, no
   OFS_RETURN / OFS_PARM slot. The pieces are evaluated before the first is printed, where QuakeC printed between
   them; with reads only and prints that change no game state, the text is the same;
2. the function reads no parameter slot (no `F(OFS_PARM0)` read, no frame-mode `F(4)`): the builtins this drops
   wrote OFS_PARM0 (the argument). A number piece still makes ftos's tempstring and leaves it in OFS_RETURN, as the
   builtin did (game_bicore.h: the tempstring ring numbers the engine strings, which the state hashes see).
The game state hashes prove a batch; a developer-1 console diff proves the text.
"""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SKIP = {"game_defs.cpp", "game_table.cpp", "game_frames.cpp", "game_gview_check.cpp"}
KINDS = ("dprint", "bprint")
STMT = re.compile(r"^(\t*)bi::(dprint|bprint) \((.*)\);$")
ALLOWED_CALLS = [r"\bE\(", r"\bQF\(", r"\bQI\(", r"\b(?:game::)?Str \(", r"\bEnt \(", r"\bfloat \(", r"\bint \(",
                 r"\.bits \(\)", r"\.ofs \(\)", r"\.id \(\)", r"\bgame::self \(\)", r"\bgame::other \(\)",
                 r"\bqbi::(?:min_|max_|vlen|fabs|floor|ceil|rint) ?\("]  # (pure math: qbi's value functions)


def whole_call(a, name):
    """X when a is exactly `name (X)` (balanced), else None."""
    if not a.startswith(name + " (") or not a.endswith(")"):
        return None
    depth, instr = 0, False
    for k in range(len(name) + 1, len(a)):
        c = a[k]
        if instr:
            if c == "\\":
                continue
            if c == '"':
                instr = False
        elif c == '"':
            instr = True
        elif c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0 and k != len(a) - 1:
                return None
    return a[len(name) + 2:-1]


def pure(x):
    if '"' in x or "OFS_" in x or "++" in x or "--" in x or re.search(r"(?<![=!<>])=(?!=)", x):
        return False
    if re.search(r"\b[FIV]\(\d", x):
        return False
    y = x
    for p in ALLOWED_CALLS:
        y = re.sub(p, " ", y)
    return not re.search(r"[\w>)\]]\s*\(", y)


def piece(a):
    # (the step 5 form of a builtin's Str result through a float slot: the same string)
    m = re.match(r"^Str \(QI ?\((bi::[fv]tos \(.*\))\.bits \(\)\)\)$", a)
    if m:
        a = m.group(1)
    for name in ("bi::ftos", "bi::vtos"):
        x = whole_call(a, name)
        if x is not None:
            return (x, True) if pure(x) else None
    return (a, False) if pure(a) else None


def function_bounds(lines, k):
    a = k
    while a > 0 and lines[a] != "{":
        a -= 1
    b = k
    while b < len(lines) - 1 and lines[b] != "}":
        b += 1
    return a, b


def convert(path, dry, stats):
    text = open(path, encoding="utf-8", newline="").read()
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    out, k, changed = [], 0, 0
    bad_fn = {}
    while k < len(lines):
        m = STMT.match(lines[k])
        if not m:
            out.append(lines[k])
            k += 1
            continue
        indent, kind = m.group(1), m.group(2)
        run, comments, j = [], [], k
        while j < len(lines):
            mm = STMT.match(lines[j])
            if mm and mm.group(1) == indent and mm.group(2) == kind:
                run.append(mm.group(3))
                j += 1
            elif lines[j].startswith(indent + "//") and j + 1 < len(lines) and run:
                # a comment between: part of the run only when a print of the run follows (comments after the run stay)
                n = j
                while n < len(lines) and lines[n].startswith(indent + "//"):
                    n += 1
                mm = STMT.match(lines[n]) if n < len(lines) else None
                if mm and mm.group(1) == indent and mm.group(2) == kind:
                    comments += lines[j:n]
                    j = n
                else:
                    break
            else:
                break
        pieces = [piece(a) for a in run]
        fa, fb = function_bounds(lines, k)
        if fa not in bad_fn:
            body = nl.join(l.split("//")[0] for l in lines[fa:fb])
            frame = bool(re.search(r"\b[FIV]\(\d", body)) or "constexpr int l_" in body
            parm = bool(re.search(r"\b[FIV]\(OFS_PARM\d\)(?!\s*=[^=])", body))
            ret = bool(re.search(r"\b[FIV]\(OFS_RETURN\)(?!\s*=[^=])|qcpp_retv|QCALL[FIV]", body))
            bad_fn[fa] = (frame or parm, ret)
        # (OFS_RETURN: a number piece still leaves ftos's string there, game_bicore.h, so only the parameter slots count)
        slot = bad_fn[fa][0]
        ok = all(p is not None for p in pieces) and (len(run) > 1 or pieces[0][1]) and not slot
        if not ok:
            if len(run) > 1 or any(p and p[1] for p in pieces):
                stats["refused"] += 1
                why = "slot" if slot else "piece"
                stats[why] = stats.get(why, 0) + 1
                if "--why" in sys.argv and why == "piece":
                    print("  %s:%d %s" % (os.path.basename(path), k + 1, [a for a, p in zip(run, pieces) if p is None][0]))
            out += lines[k:j]
            k = j
            continue
        out += comments
        out.append("%sgame::%s (%s);" % (indent, kind, ", ".join(p[0] for p in pieces)))
        stats[kind] += 1
        stats["pieces"] += len(run)
        stats["nums"] += sum(1 for p in pieces if p[1])
        changed += 1
        k = j
    if changed and not dry:
        open(path, "w", encoding="utf-8", newline="").write(nl.join(out))
    return changed


def files(args):
    for a in args:
        p = os.path.abspath(a)
        if os.path.isdir(p):
            for d, _, fs in os.walk(p):
                if os.path.basename(d) in ("decls", "gview"):
                    continue
                for f in sorted(fs):
                    if f.endswith(".cpp") and f not in SKIP:
                        yield os.path.join(d, f)
        elif p.endswith(".cpp") and os.path.basename(p) not in SKIP:
            yield p


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    dry = "--dry" in sys.argv
    top = "--top" in sys.argv
    stats = {"dprint": 0, "bprint": 0, "pieces": 0, "nums": 0, "refused": 0}
    nfiles = 0
    tops = [os.path.abspath(a) for a in args]
    for p in files(args):
        if top and os.path.dirname(p) not in tops:
            continue
        if convert(p, dry, stats):
            nfiles += 1
    print("game_prints: %d dprint + %d bprint calls from %d statements (%d ftos/vtos) in %d files; %d runs refused "
          "(%d a VM slot in the function, %d a piece not a plain read)%s"
          % (stats["dprint"], stats["bprint"], stats["pieces"], stats["nums"], nfiles, stats["refused"],
             stats.get("slot", 0), stats.get("piece", 0), " (dry)" if dry else ""))


if __name__ == "__main__":
    main()
