#!/usr/bin/env python3
"""qc_passes.py <dir> [--passes flow,nocount] [--check] -- the readable pass (QC_TO_CPP.md section 6, step 1) as
scripted rewrites of FTEQCC -cppout's C++ (build/qccpp), in place, re-runnable after every regeneration.

Each pass keeps the program the same statement for statement (proven by qc_cpp_compare and the smoke set: run.sh's
qc_convert.sh --fast):
  flow     structured control flow from the generator's labels and gotos: a backward `goto` to a label becomes a
           `for (;;)` loop (gotos to its start inside it `continue`, to the label right after it `break`), a forward
           conditional goto over a block `if (...) { }`, with `else` when the block ends in a goto over the next one.
           A jump that fits no pattern stays a goto (its label kept). QCPP_COUNT stays per block, so the `profile`
           totals and the runaway limit are the VM's exactly.
  nocount  drops the per-block QCPP_COUNT (step 1.5): no runaway limit and no `profile` statement counts in the C++
           (thinkcost() and `profile` read 0). qc_cpp_compare then needs --no-profile. Only for the proof of the
           state; the switch decides the runaway guard (call depth and loop iterations) first.
A file already rewritten by a pass says so on its second line and is skipped by that pass. Functions with a line of
a shape the parser does not know are left as they are (counted). --check: rewrite nothing, print the counts.
--keep-times: a file whose final text is unchanged since the last run gets its old time back (keep_times below).
Ends with "qc_passes: N files, M functions rewritten, K left as goto".
"""
import os
import re
import sys

LABEL = re.compile(r"^s(\d+):$")
GOTO = re.compile(r"^\t+goto s(\d+);$")
CGOTO = re.compile(r"^\t+if \((.*)\) goto s(\d+);$")
FUNC = re.compile(r"^(void|float|int|bool|glm::vec3) \w+ \([^;]*\)$")  # (typed functions too: step 1.8)
STMT = re.compile(r"^\t+(//.*|.*;( //.*)?)$")
COUNT = re.compile(r"^\t+QCPP_COUNT\(\d+, \d+\);$")


def atomic(e):
    """No operator outside parentheses (a name, a member path, a call): `!e` needs no parentheses."""
    depth, i = 0, 0
    if not e or not (e[0].isalnum() or e[0] == "_"):
        return False
    while i < len(e):
        c = e[i]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif depth == 0:
            if e.startswith("->", i) or e.startswith("::", i):
                i += 2
                continue
            if not (c.isalnum() or c in "_."):
                return False
        i += 1
    return depth == 0


def wrapped(e):
    """e is one parenthesized group: (...)."""
    if not e.startswith("(") or not e.endswith(")"):
        return False
    depth = 0
    for i, c in enumerate(e):
        depth += 1 if c == "(" else -1 if c == ")" else 0
        if depth == 0 and i < len(e) - 1:
            return False
    return True


def neg(cond):
    """The negation of a goto's condition (a jump over the block runs it when the condition is false)."""
    if cond.startswith("!") and atomic(cond[1:]):
        return cond[1:]
    if cond.startswith("!") and wrapped(cond[1:]):
        return cond[2:-1]
    if atomic(cond) or wrapped(cond):
        return "!" + cond
    return f"!({cond})"


# nodes: ["s", text] statement or comment, ["l", n] label, ["g", n, cond|None] goto, ["if", cond, then, else|None],
# ["loop", body], ["brk"|"cont", cond|None]
def is_comment(node):
    return node[0] == "s" and node[1].lstrip().startswith("//")


def count_refs(nodes, refs):
    for n in nodes:
        if n[0] == "g":
            refs[n[1]] = refs.get(n[1], 0) + 1
        elif n[0] == "if":
            count_refs(n[2], refs)
            if n[3] is not None:
                count_refs(n[3], refs)
        elif n[0] == "loop":
            count_refs(n[1], refs)


def next_real(nodes, i):
    while i < len(nodes) and is_comment(nodes[i]):
        i += 1
    return i


def last_real(nodes):
    i = len(nodes) - 1
    while i >= 0 and is_comment(nodes[i]):
        i -= 1
    return i


def find_label(nodes, n, start):
    for j in range(start, len(nodes)):
        if nodes[j][0] == "l" and nodes[j][1] == n:
            return j
    return -1


def drop_label(nodes, j, refs):
    if refs.get(nodes[j][1], 0) <= 0:
        del nodes[j]


def make_loops(nodes, refs):
    changed = True
    while changed:
        changed = False
        cands = [(i, b) for b, nb in enumerate(nodes) if nb[0] == "g" and len(nb) == 3 and nb[2] is None
                 for i in [find_label(nodes, nb[1], 0)] if 0 <= i < b]
        if not cands:
            return
        t = max(c[0] for c in cands)
        b = max(c[1] for c in cands if c[0] == t)
        # crossing: another back edge starting before t and ending inside (t, b): not a nested loop, left alone
        if any(c[0] < t < c[1] < b for c in cands):
            nodes[b] = ["g", nodes[b][1], None, "keep"]  # (marked: no longer a candidate)
            changed = True
            continue
        top = nodes[t][1]
        body = nodes[t + 1:b]
        refs[top] -= 1  # the back edge itself: the loop's own iteration
        e = next_real(nodes, b + 1)
        exit_label = nodes[e][1] if e < len(nodes) and nodes[e][0] == "l" else None
        for k, n in enumerate(body):
            if n[0] == "g" and n[1] == top:
                body[k] = ["cont", n[2]]
                refs[top] -= 1
            elif n[0] == "g" and exit_label is not None and n[1] == exit_label:
                body[k] = ["brk", n[2]]
                refs[exit_label] -= 1
        new = ([["l", top]] if refs[top] > 0 else []) + [["loop", body]]
        nodes[t:b + 1] = new
        if exit_label is not None:
            j = find_label(nodes, exit_label, t)
            if j >= 0:
                drop_label(nodes, j, refs)
        changed = True


def make_ifs(nodes, refs, end=None):
    """end: the label right after this block in its parent (a jump to it leaves the block at its end), or None."""

    def at(label, start):
        j = find_label(nodes, label, start)
        return len(nodes) if j < 0 and label == end else j

    changed = True
    while changed:
        changed = False
        lr = last_real(nodes)
        if end is not None and lr >= 0 and nodes[lr][0] == "g" and nodes[lr][2] is None and nodes[lr][1] == end:
            refs[end] -= 1  # a jump to the block's end at its end: falls through
            del nodes[lr]
            changed = True
            continue
        for i, n in enumerate(nodes):
            if n[0] != "g" or n[2] is None or len(n) > 3:
                continue
            j = at(n[1], i + 1)
            if j < 0:
                continue
            body = nodes[i + 1:j]
            lr = last_real(body)
            if refs[n[1]] == 1 and lr >= 0 and body[lr][0] == "g" and body[lr][2] is None and j < len(nodes):
                k = at(body[lr][1], j + 1)
                if k >= 0:
                    m = body[lr][1]
                    els = nodes[j + 1:k]
                    then = body[:lr] + body[lr + 1:]
                    refs[m] -= 1
                    refs[n[1]] -= 1
                    nodes[i:k] = [["if", neg(n[2]), then, els]]
                    if i + 1 < len(nodes):
                        drop_label(nodes, i + 1, refs)
                    changed = True
                    break
            refs[n[1]] -= 1
            nodes[i:j] = [["if", neg(n[2]), body, None]]
            if i + 1 < len(nodes):
                drop_label(nodes, i + 1, refs)
            changed = True
            break
    for idx, n in enumerate(nodes):
        # the label after this node (skipping comments), or the block's own end when this node is its last
        nx = next_real(nodes, idx + 1)
        after = nodes[nx][1] if nx < len(nodes) and nodes[nx][0] == "l" else (end if nx >= len(nodes) else None)
        if n[0] == "if":
            make_ifs(n[2], refs, after)  # (either branch ends where the if ends)
            if n[3] is not None:
                make_ifs(n[3], refs, after)
        elif n[0] == "loop":
            make_loops(n[1], refs)
            make_ifs(n[1], refs)
    # labels nothing jumps to any more (their gotos became the block's ends)
    nodes[:] = [n for n in nodes if not (n[0] == "l" and refs.get(n[1], 0) <= 0)]


def emit(nodes, depth, out):
    ind = "\t" * depth
    for n in nodes:
        if n[0] == "s":
            out.append(ind + n[1].lstrip("\t"))
        elif n[0] == "l":
            out.append(f"s{n[1]}:")
        elif n[0] == "g":
            out.append(f"{ind}if ({n[2]}) goto s{n[1]};" if n[2] is not None else f"{ind}goto s{n[1]};")
        elif n[0] in ("brk", "cont"):
            word = "break" if n[0] == "brk" else "continue"
            out.append(f"{ind}if ({n[1]}) {word};" if n[1] is not None else f"{ind}{word};")
        elif n[0] == "loop":
            body, tail = split_tail(n[1])
            out.append(ind + "for (;;)")
            out.append(ind + "{")
            emit(body, depth + 1, out)
            out.append(ind + "}")
            emit(tail, depth, out)
        elif n[0] == "if":
            out.append(f"{ind}if ({n[1]})")
            out.append(ind + "{")
            body, tail = split_tail(n[2]) if n[3] is None else (n[2], [])
            emit(body, depth + 1, out)
            out.append(ind + "}")
            emit(tail, depth, out)  # (the QuakeC line comment of what follows the block, after it)
            if n[3] is not None:
                if len(n[3]) == 1 and n[3][0][0] == "if":  # else if
                    sub = []
                    emit(n[3], depth, sub)
                    out.append(ind + "else " + sub[0].lstrip("\t"))
                    out.extend(sub[1:])
                else:
                    out.append(ind + "else")
                    out.append(ind + "{")
                    emit(n[3], depth + 1, out)
                    out.append(ind + "}")


def split_tail(nodes):
    """A block's nodes and its trailing comments (the source line of the statement after the block)."""
    i = len(nodes)
    while i > 0 and is_comment(nodes[i - 1]):
        i -= 1
    return nodes[:i], nodes[i:]


def leftover_gotos(nodes):
    c = 0
    for n in nodes:
        if n[0] == "g":
            c += 1
        elif n[0] == "if":
            c += leftover_gotos(n[2]) + (leftover_gotos(n[3]) if n[3] is not None else 0)
        elif n[0] == "loop":
            c += leftover_gotos(n[1])
    return c


def flow_body(lines):
    """The body's lines (between the braces) structured, or None when a line has an unknown shape."""
    nodes = []
    for ln in lines:
        m = LABEL.match(ln)
        if m:
            nodes.append(["l", int(m.group(1))])
            continue
        m = GOTO.match(ln)
        if m:
            nodes.append(["g", int(m.group(1)), None])
            continue
        m = CGOTO.match(ln)
        if m:
            nodes.append(["g", int(m.group(2)), m.group(1)])
            continue
        if not STMT.match(ln) or re.match(r"^\t+(for|while|do|switch|if)\b.*[^;]$", ln):
            return None, 0
        nodes.append(["s", ln])
    refs = {}
    count_refs(nodes, refs)
    make_loops(nodes, refs)
    make_ifs(nodes, refs)
    out = []
    emit(nodes, 1, out)
    return out, leftover_gotos(nodes)


def rewrite(text, passname, stats):
    lines = text.split("\n")
    if len(lines) > 1 and lines[1].startswith("// qc_passes:") and passname in lines[1].split(":")[1].split():
        return None
    out, i = [], 0
    while i < len(lines):
        ln = lines[i]
        out.append(ln)
        if FUNC.match(ln) and i + 1 < len(lines) and lines[i + 1] == "{":
            end = lines.index("}", i + 2)
            body = lines[i + 2:end]
            out.append("{")
            if passname == "flow":
                new, left = flow_body(body)
                if new is None:
                    stats["unknown"] += 1
                    new = body
                else:
                    stats["functions"] += 1
                    stats["gotos"] += left
            else:  # nocount
                new = [b for b in body if not COUNT.match(b)]
                stats["functions"] += 1
            out.extend(new)
            out.append("}")
            i = end + 1
            continue
        i += 1
    tag = f"// qc_passes: {passname}"
    if len(out) > 1 and out[1].startswith("// qc_passes:"):
        out[1] += " " + passname
    else:
        out.insert(1, tag)
    return "\n".join(out)


def main():
    args = sys.argv[1:]
    d = args[0]
    passes = ["flow"]
    if "--passes" in args:
        passes = args[args.index("--passes") + 1].split(",")
    check = "--check" in args
    files = [f for f in sorted(os.listdir(d)) if f.startswith("qc_") and f.endswith(".cpp") and f != "qc_table.cpp"]
    stats = {"files": 0, "functions": 0, "gotos": 0, "unknown": 0}
    for p in passes:
        for f in files:
            path = os.path.join(d, f)
            with open(path, encoding="utf-8", newline="") as fh:
                text = fh.read()
            new = rewrite(text, p, stats)
            if new is None or new == text:
                continue
            stats["files"] += 1
            if not check:
                with open(path, "w", encoding="utf-8", newline="") as fh:
                    fh.write(new)
    kept = keep_times(d, files) if "--keep-times" in args and not check else 0
    print(f"qc_passes: {stats['files']} files, {stats['functions']} functions rewritten, {stats['gotos']} left as goto"
          f", {stats['unknown']} functions of unknown shape" + (f"; {kept} unchanged files' times kept" if kept else ""))
    return 0


def keep_times(d, files):
    """--keep-times (ironwail.vcxproj /p:QvrQcCppKeepTimes=1; docs/vr-port/BUILD_SPEED.md): FTEQCC's -cppout leaves a
    file alone when its text is unchanged, but it compares its raw output with the file on disk, which this script
    rewrote: every file a pass changes is written twice on every QC compile and gets a new time, so MSBuild compiled
    all ~820 generated files after any QC edit. Here a file whose final text is the same as after the last run gets
    that run's time back (.qc_passes_times.json: name -> text hash, time), so only the files that changed compile."""
    import hashlib
    import json
    db_path = os.path.join(d, ".qc_passes_times.json")
    try:
        with open(db_path, encoding="utf-8") as fh:
            db = json.load(fh)
    except (OSError, ValueError):
        db = {}
    kept = 0
    new_db = {}
    for f in files:
        path = os.path.join(d, f)
        with open(path, "rb") as fh:
            h = hashlib.sha1(fh.read()).hexdigest()
        st = os.stat(path)
        old = db.get(f)
        if old and old[0] == h:
            if st.st_mtime_ns != old[1]:
                os.utime(path, ns=(old[1], old[1]))
                kept += 1
            new_db[f] = old
        else:
            new_db[f] = [h, st.st_mtime_ns]
    with open(db_path, "w", encoding="utf-8") as fh:
        json.dump(new_db, fh)
    return kept


if __name__ == "__main__":
    sys.exit(main())
