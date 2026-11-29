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


# ---- andor (qcconv2): FTEQCC's short-circuit form back to && / || ----
# FTEQCC writes `a && b` as: t = a; if (t) { u = b; } (t && u) -- the second operand only when the first is true,
# then OP_AND over both. When t's truth as bits (the IF) is its truth as a float (OP_AND: never -0.0, so a
# comparison, a `!`, or a bool), and t and u are read nowhere else, that is C++'s `a && b` exactly (b runs when a
# is true; the value 0 or 1). `||` the same with `if (!t)`.
ASSIGN = re.compile(r"^(\t+)(t\d+|b\d+) = (.+);$")
TEST = re.compile(r"^(\t+)if \((!?)(?:QI\((\w+)\)|(\w+))\)$")
CMP_TOP = re.compile(r"(==|!=|<=|>=|<|>)")
BOOLCALL = re.compile(r"^(qveq|qvne|qvnot|QCPP_SEQ|QCPP_SNOT|QCPP_ENOT)\(")


def top_level(e):
    """e's text outside parentheses (operators at depth 0)."""
    out, depth = [], 0
    for c in e:
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif depth == 0:
            out.append(c)
    return "".join(out)


def is_truth(e, bools):
    """e's value is 0 or 1 (or a bool): its bits' truth is its float truth."""
    if e in bools:
        return True
    t = top_level(e)
    if "?" in t or "=" in t.replace("==", "").replace("!=", "").replace("<=", "").replace(">=", ""):
        return False
    if "&&" in t or "||" in t or CMP_TOP.search(t):
        return True
    if e.startswith("!") and (atomic(e[1:]) or wrapped(e[1:])):
        return True
    return bool(BOOLCALL.match(e)) and wrapped(e[e.index("("):])


def logic_operand(e):
    t = top_level(e)
    return f"({e})" if ("&&" in t or "||" in t or "?" in t) else e


def decl_names(body):
    """The function's local declarations: {name: (line index, is a bool)}."""
    names = {}
    for i, ln in enumerate(body):
        m = re.match(r"^\t(?:\[\[maybe_unused\]\] )?(float|int|bool|glm::vec3) (.+);( //.*)?$", ln)
        if not m or "(" in m.group(2).split("=")[0]:
            if ln.startswith("\t") and not ln.startswith("\t\t") and not m and not ln.startswith("\tQCPP_ENTER"):
                break
            continue
        for part in m.group(2).split(", ") if "=" not in m.group(2) else [m.group(2)]:
            names[part.split(" = ")[0].strip()] = (i, m.group(1) == "bool")
    return names


def drop_decl(body, name, idx):
    ln = body[idx]
    m = re.match(r"^(\t(?:\[\[maybe_unused\]\] )?(?:float|int|bool|glm::vec3) )(.+);( //.*)?$", ln)
    if " = " in m.group(2):
        body[idx] = None
        return
    rest = [p for p in m.group(2).split(", ") if p != name]
    body[idx] = (m.group(1) + ", ".join(rest) + ";") if rest else None


RETSTORE = re.compile(r"^(\t+)([FI]\(OFS_RETURN\)) = ((?:(?!QCPP_LEAVE).)+);$")
CALLTOK = re.compile(r"\bqc::|\bQBUILTIN|\bQCALL")


def later_ret_read(body, j):
    """OFS_RETURN read after line j before the next call (in text order): the stored value has another reader."""
    for ln in body[j:]:
        s = ln.strip()
        if s.startswith("//"):
            continue
        m = RETSTORE.match(ln)
        if m and "OFS_RETURN" not in m.group(3):
            return False  # (a new value stored there first)
        if "OFS_RETURN" in s:
            return True
        if CALLTOK.search(s) or s.startswith("return") or s in ("break;", "continue;") or s.startswith("goto"):
            return False
    return False


def indent(ln):
    return len(ln) - len(ln.lstrip("\t"))


def enclosing_loop(body, i):
    """The innermost `for (;;)` block around line i: (its `{` line, its `}` line), or None."""
    ind = indent(body[i])
    for j in range(i - 1, -1, -1):
        if body[j].strip() == "{" and indent(body[j]) < ind:
            ind = indent(body[j])
            if j > 0 and body[j - 1].strip() == "for (;;)":
                k = block_end(body, j, body[j][:ind])
                return (j, k) if k > i else None
    return None


JUMPY = re.compile(r"^s\d+:$|\bgoto \w+;|\bbreak;|\bcontinue;")


def dead_after(body, var, start, final):
    """The value var holds after line final (written between start and final) is read nowhere: every path from final
    meets a plain write of var first (in text order at the final's depth or shallower, nothing jumping), or ends."""
    wr = re.compile(r"^\t+%s = (.+);$" % re.escape(var))
    word = re.compile(r"\b%s\b" % re.escape(var))
    loop = enclosing_loop(body, final)
    end = loop[1] if loop else len(body)
    depth = indent(body[final])
    for j in range(final + 1, end):
        s = body[j].strip()
        if s.startswith("//"):
            continue
        if JUMPY.search(body[j]):
            return False
        if word.search(body[j]):
            m = wr.match(body[j])
            return bool(m) and indent(body[j]) <= depth and not word.search(m.group(1))
        if indent(body[j]) < depth and s != "}" and not s.startswith("else"):
            depth = indent(body[j])
    if not loop:
        return True
    # around the loop: its body from the top must write var before anything reads it
    top = indent(body[loop[0]]) + 1
    for j in range(loop[0] + 1, start):
        s = body[j].strip()
        if s.startswith("//"):
            continue
        if JUMPY.search(body[j]):
            return False
        if word.search(body[j]):
            m = wr.match(body[j])
            return bool(m) and indent(body[j]) == top and not word.search(m.group(1))
    return False


PURE_BI = re.compile(r"^qbi::(vlen|normalize|rint|floor|ceil|fabs|sin|cos|sqrt|min_|max_|cvar_hget)\(")
SIDE = re.compile(r"\bqc::|\bQBUILTIN|\bQCALL|\bQSET|\bqbi::random\b|\bQCPP_|\bqcpp_|\breturn\b|(?<![=!<>])=(?!=)")


def retfold_body(body, stats):
    """A side-effect-free builtin's value stored to OFS_RETURN and read once by the next line (FTEQCC's reader of a
    call it could not fold): `F(OFS_RETURN) = qbi::sin(a); t0 = F(OFS_RETURN);` -> `t0 = qbi::sin(a);`. The reader
    line has no side effect before the read (no call, no store but its own), and nothing reads OFS_RETURN after it
    before the next call."""
    i = 0
    while i + 1 < len(body):
        m = RETSTORE.match(body[i])
        if not m or not PURE_BI.match(m.group(3)) or SIDE.search(m.group(3)):
            i += 1
            continue
        ind, slot, x = m.group(1), m.group(2), m.group(3)
        rd = body[i + 1]
        if indent(rd) != len(ind) or rd.count("OFS_RETURN") != 1 or rd.count(slot) != 1:
            i += 1
            continue
        lhs, _, rhs = rd.strip().partition(" = ")
        rest = rd.replace(slot, "", 1)
        if SIDE.search(rest.replace(lhs + " = ", "", 1)) or later_ret_read(body, i + 2):
            i += 1
            continue
        body[i + 1] = rd.replace(slot, x, 1)
        del body[i]
        stats["retfold"] += 1
    return body


def andor_body(body, stats):
    body = retfold_body(body, stats)
    changed = True
    while changed:
        changed = False
        names = decl_names(body)
        bools = {n for n, (_, b) in names.items() if b}
        text = "\n".join(body)
        for i in range(len(body) - 5):
            a = ASSIGN.match(body[i])
            if not a:
                continue
            ind, t, ea = a.group(1), a.group(2), a.group(3)
            m = TEST.match(body[i + 1])
            if not m or m.group(1) != ind or (m.group(3) or m.group(4)) != t:
                continue
            neg = m.group(2) == "!"
            if body[i + 2] != ind + "{" or body[i + 4] != ind + "}":
                continue
            b = ASSIGN.match(body[i + 3]) or RETSTORE.match(body[i + 3])
            if not b or b.group(1) != ind + "\t":
                continue
            u, eb = b.group(2), b.group(3)
            op = "||" if neg else "&&"
            fin = body[i + 5]
            fm = re.match(r"^%sif \(%s %s %s\)$" % (re.escape(ind), t, re.escape(op), re.escape(u)), fin)
            fa = re.match(r"^%s(\w+) = %s %s %s;$" % (re.escape(ind), t, re.escape(op), re.escape(u)), fin)
            if not (fm or fa) or u == t or t not in names:
                continue
            if not is_truth(ea, bools):
                continue
            ret = u.endswith("(OFS_RETURN)")  # (a typed call's value, stored for the final read only)
            if ret and later_ret_read(body, i + 6):
                continue
            # t: its write, test and the final read (unless the final writes t again: then t stays); u: its write
            # and read (the declarations aside)
            # (a temp reused for another value later keeps its declaration: its value here must be dead after the
            # final read, every later read seeing a later write)
            keep_t = bool(fa) and fa.group(1) == t
            only_t = not keep_t and len(re.findall(r"\b%s\b" % t, text)) == 4
            if not keep_t and not only_t and not dead_after(body, t, i, i + 5):
                continue
            if not ret and u not in names:
                continue
            only_u = not ret and len(re.findall(r"\b%s\b" % u, text)) == 3
            if not ret and not only_u and not dead_after(body, u, i, i + 5):
                continue
            expr = f"{logic_operand(ea)} {op} {logic_operand(eb)}"
            body[i] = f"{ind}if ({expr})" if fm else f"{ind}{fa.group(1)} = {expr};"
            body[i + 1:i + 6] = []
            if only_t:
                drop_decl(body, t, names[t][0])
            if only_u:
                if not only_t or names[u][0] != names[t][0]:
                    drop_decl(body, u, names[u][0])
                elif body[names[t][0]] is not None:  # (both in one line: drop_decl rewrote it)
                    drop_decl(body, u, names[t][0])
            body[:] = [x for x in body if x is not None]
            stats["andor"] += 1
            changed = True
            break
    return drop_dead_temps(body)


IMPURE = re.compile(r"\bqc::|\bQBUILTIN|\bQCALL|\bQSET|\bQCPP_|\bqcpp_|\bqbi::|\(.*=")


def drop_dead_temps(body):
    """Temps the rewrites left written but never read (FTEQCC's dead `u = t != 0` before a branchless `t && x`): their
    side-effect-free stores and their declarations go (a store with a call in it stays)."""
    changed = True
    while changed:
        changed = False
        names = decl_names(body)
        for name, (di, _) in names.items():
            if not re.match(r"^[tb]\d+$", name):
                continue
            word = re.compile(r"\b%s\b" % name)
            wr = re.compile(r"^\t+%s = (.+);$" % name)
            uses = [i for i, ln in enumerate(body) if i != di and word.search(ln)]
            if any(not wr.match(body[i]) or word.search(wr.match(body[i]).group(1)) or
                   IMPURE.search(wr.match(body[i]).group(1)) for i in uses):
                continue
            for i in uses:
                body[i] = None
            drop_decl(body, name, di)
            body[:] = [x for x in body if x is not None]
            changed = True
            break
    return body


# ---- switch (qcconv2): a chain comparing one value with whole-number constants ----
# if (x == 1.0f) {...} else if (x == 2.0f) {...} else {...}, x a load (a local, a global, a field: nothing between
# the comparisons changes it), three or more whole-number constants, no `break` in an arm (it would leave the switch,
# not the loop): `switch (qcpp_case(x))`. qcpp_case is x as an int when x is exactly that whole number, else a value
# no case has (a fraction, NaN, out of range): the arm the chain takes.
IFEQ = re.compile(r"^(\t+)(else )?if \((.+) == (-?\d+(?:\.\d+)?)f\)$")
PURE_CALLS = {"E", "QI", "QF", "I", "F"}


def pure_load(x):
    if not re.match(r"^[\w\->\.\(\)\[\] ]+$", x) or " " in x.replace("->", ""):
        return False
    return set(re.findall(r"(\w+)\(", x)) <= PURE_CALLS


def block_end(body, i, ind):
    """body[i] is ind + '{': the index of its closing ind + '}'."""
    for j in range(i + 1, len(body)):
        if body[j] == ind + "}":
            return j
    return -1


def switch_body(body, stats):
    i = 0
    while i < len(body):
        m = IFEQ.match(body[i])
        if not m or m.group(2) or not pure_load(m.group(3)):
            i += 1
            continue
        ind, x = m.group(1), m.group(3)
        arms, j, ok = [], i, True
        while True:
            mm = IFEQ.match(body[j])
            if not mm or mm.group(1) != ind or mm.group(3) != x or (j != i and not mm.group(2)):
                break
            if j + 1 >= len(body) or body[j + 1] != ind + "{":
                ok = False
                break
            e = block_end(body, j + 1, ind)
            if e < 0:
                ok = False
                break
            arms.append((mm.group(4), body[j + 2:e]))
            j = e + 1
            if j >= len(body) or not body[j].startswith(ind + "else"):
                break
        if not ok or len(arms) < 3:
            i += 1
            continue
        vals = []
        for c, _ in arms:
            v = float(c)
            if v != int(v) or abs(v) >= 1 << 24:
                ok = False
            vals.append(int(v))
        if not ok or len(set(vals)) != len(vals):
            i += 1
            continue
        # the rest of the chain (an `else if` on something else, or an `else`): the default
        default, k = None, j
        if j < len(body) and body[j] == ind + "else":
            e = block_end(body, j + 1, ind)
            default, k = body[j + 2:e], e + 1
        elif j < len(body) and body[j].startswith(ind + "else if"):
            # (an `else if` chain on another condition: re-indented as the default arm, to its end)
            k = j
            rest = [ind + body[k][len(ind) + 5:]]  # ("else if" -> "if")
            k += 1
            while True:
                e = block_end(body, k, ind)
                rest += body[k:e + 1]
                k = e + 1
                if k < len(body) and body[k].startswith(ind + "else"):
                    rest.append(body[k])
                    if body[k] == ind + "else":
                        e = block_end(body, k + 1, ind)
                        rest += body[k + 1:e + 1]
                        k = e + 1
                        break
                    k += 1
                    continue
                break
            default = ["\t" + r for r in rest]
        allarms = [a for _, a in arms] + ([default] if default is not None else [])
        if any(re.search(r"^\t*(if \(.*\) )?break;", ln) for a in allarms for ln in a):
            i += 1
            continue
        out = [f"{ind}switch (qcpp_case({x}))", ind + "{"]
        for (c, a), v in zip(arms, vals):
            out.append(f"{ind}case {v}:")
            out += a
            if not ends_flow(a):
                out.append(ind + "\tbreak;")
        if default is not None:
            out.append(f"{ind}default:")
            out += default
            if not ends_flow(default):
                out.append(ind + "\tbreak;")
        out.append(ind + "}")
        body[i:k] = out
        stats["switch"] += 1
        stats["cases"] += len(arms)
        i += len(out)
    return body


def ends_flow(arm):
    real = [ln for ln in arm if ln.strip() and not ln.strip().startswith("//")]
    return bool(real) and re.match(r"^\t+(return\b|goto |continue;)", real[-1]) is not None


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
            elif passname == "andor":
                new = andor_body(list(body), stats)
            elif passname == "switch":
                new = switch_body(list(body), stats)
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


def rewrite_file(work):
    """One generated file through the passes (main's worker): returns its counts. Writes the file when a pass changed
    it, unless checking; when checking, each pass sees the file as it is on disk (nothing was written)."""
    path, passes, check = work
    stats = {"files": 0, "functions": 0, "gotos": 0, "unknown": 0, "andor": 0, "switch": 0, "cases": 0, "retfold": 0}
    with open(path, encoding="utf-8", newline="") as fh:
        orig = fh.read()
    text = orig
    for p in passes:
        new = rewrite(orig if check else text, p, stats)
        if new is None or new == (orig if check else text):
            continue
        stats["files"] += 1
        text = new
    if not check and text != orig:
        with open(path, "w", encoding="utf-8", newline="") as fh:
            fh.write(text)
    return stats


def main():
    args = sys.argv[1:]
    d = args[0]
    passes = ["flow"]
    if "--passes" in args:
        passes = args[args.index("--passes") + 1].split(",")
    check = "--check" in args
    # (not the table, nor the built-in image: data, and its timestamp decides whether the image is rebuilt)
    files = [f for f in sorted(os.listdir(d)) if f.startswith("qc_") and f.endswith(".cpp")
             and f not in ("qc_table.cpp", "qc_image.cpp")]
    stats = {"files": 0, "functions": 0, "gotos": 0, "unknown": 0, "andor": 0, "switch": 0, "cases": 0, "retfold": 0}
    # Each file is read once, every pass applied in order, written once (a file's passes don't read other files), the
    # files spread over worker processes (BUILD_SPEED.md, buildprof: ~11 s -> a few on every QC edit); --jobs 1: in
    # this process. The output and the counts are the same either way.
    jobs = int(args[args.index("--jobs") + 1]) if "--jobs" in args else min(16, os.cpu_count() or 1)
    work = [(os.path.join(d, f), passes, check) for f in files]
    if jobs > 1 and len(work) > 32:
        from concurrent.futures import ProcessPoolExecutor
        with ProcessPoolExecutor(max_workers=jobs) as ex:
            results = list(ex.map(rewrite_file, work, chunksize=max(1, len(work) // (jobs * 4))))
    else:
        results = [rewrite_file(w) for w in work]
    for s in results:
        for k, v in s.items():
            stats[k] += v
    kept = keep_times(d, files) if "--keep-times" in args and not check else 0
    print(f"qc_passes: {stats['files']} files, {stats['functions']} functions rewritten, {stats['gotos']} left as goto"
          f", {stats['unknown']} functions of unknown shape; retfold {stats['retfold']}, andor {stats['andor']} chains, "
          f"switch {stats['switch']} ({stats['cases']} cases)" + (f"; {kept} unchanged files' times kept" if kept else ""))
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
