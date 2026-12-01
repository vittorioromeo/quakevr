#!/usr/bin/env python3
"""game_flow.py: GAME_CPP_IDIOMS.md step 9, the translation's control flow to structured C++.

    py -3 Misc/quakevr/game_flow.py [--gotos] [--switch] [--state] [--dry] <files|dirs under the tree>

Each rewrite keeps the statements, their order and what runs on every path; only the spelling of the jumps changes
(proof per batch: game_idiom_hash.sh's scenes identical, saveload).

--gotos: FTEQCC's jumps the -cppout pass could not structure, by pattern, repeated to a fixed point per function:
  1. `goto L;` that reaches L by falling through (only comments and closing braces of if/else blocks between) -> gone;
  2. `if (C) goto L; S...; L:` (L later in the same block, S without labels reached from outside, case labels or
     declarations at S's level, which a new block would scope: a SelfScope's restore would move) -> `if (!C) { S... }`
     (`!(x)` / `!f (x)` drop the `!`, else `!(C)`);
  3. `if (C) { ...; goto L; } S...; L:` (the then-block's last statement, L after it in the if's block, S as in 2)
     -> `if (C) { ... } else { S... }`;
  4. a void function's `goto L;` with L just before the function's closing brace -> `return;` (after 1-3, which make
     if/else of what 4 would make early returns);
  5. the switch dispatch (`goto D; [Lk: frame.loop (); case k...]; D: if (x == k) goto Lk; ...`): every case body
     ends in a return and the dispatch tests one plain value against whole-number floats -> `switch (qcpp_case (x))`
     (qcpp_case: the int a whole float is, else no case; the `frame.loop ()` at each case was the dispatch's backward
     jump, one runaway count per call: dropped, so the check is never sooner).
  A label left with no goto is removed. Labels at loops (backward jumps) are left: the loops are by hand.
--switch: `if (x == 1.0f) {...} else if (x == 2.0f) {...} ... [else {...}]` with 3+ tests of the same plain value
  (a local, a field of a local or of self, a global) against distinct whole-number floats -> `switch (qcpp_case (x))`,
  a `break;` after each arm (refused when an arm has a `break;` of its own: a loop's). The chain read x once per test;
  the switch reads it once: the tests have no effects, so the same arm runs.
--state: `QCPP_STATE(f, G->next);` -> `self.state (f, G->next);` (game_ent.h's Ent::state: the same stores and hook)
  when it is the function's first statement and the function's `self` is the global's (step 7's `Ent self` first
  parameter, or the hoisted `const Ent self = game::self ();`); every other one -> `game::self ().state (f, G->next);`.
--dry: count, write nothing. Prints per mode: rewritten / refused by reason.
"""

import os
import re
import sys
from collections import Counter

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
SKIP = {'game_table.cpp', 'game_defs.cpp'}

LABEL = re.compile(r'^\s*(s\d+):\s*$')
GOTO = re.compile(r'^(\s*)goto (s\d+);\s*$')
IFGOTO = re.compile(r'^(\s*)if \((.*)\) goto (s\d+);\s*$')
SIG = re.compile(r'^[A-Za-z].*\w \(.*\)$')
KEYWORDS = ('return', 'goto', 'if', 'else', 'while', 'for', 'do', 'switch', 'case', 'break', 'continue', 'delete',
            'new', 'throw', 'default')
DECL = re.compile(r'^\s*(?:(?:const|constexpr|static|\[\[maybe_unused\]\])\s+)*([A-Za-z_][\w:<>]*)[\s*&]+[A-Za-z_]\w*\s*(?:[=;({,\[]|$)')
PLAIN = re.compile(r'^(?:[A-Za-z_]\w*|[A-Za-z_]\w*->\w+(?:\.[xyz])?|E\((?:G->)?\w+\)->\w+|G->\w+|game::self \(\)->\w+)$')
WHOLE = re.compile(r'^(-?\d+)\.0f$')

stats = Counter()
LEFT = None  # --left: each goto left, where its label is (scratch/game_flow_left.txt)


def files_of(args):
    out = []
    for a in args:
        p = a if os.path.isabs(a) else os.path.join(TREE, a)
        if os.path.isdir(p):
            for root, _, fs in os.walk(p):
                out += [os.path.join(root, f) for f in fs if f.endswith('.cpp') and f not in SKIP]
        elif os.path.basename(p) not in SKIP:
            out.append(p)
    return sorted(out)


def code_of(line):
    """the line without its // comment (string and char literals respected)"""
    i, n, q = 0, len(line), None
    while i < n:
        c = line[i]
        if q:
            if c == '\\':
                i += 2
                continue
            if c == q:
                q = None
        elif c in '"\'':
            q = c
        elif line.startswith('//', i):
            return line[:i].rstrip()
        i += 1
    return line.rstrip()


def balanced(s):
    d = 0
    for c in s:
        d += c == '('
        d -= c == ')'
        if d < 0:
            return False
    return d == 0


def negate(c):
    c = c.strip()
    if c.startswith('!'):
        r = c[1:].strip()
        if r.startswith('(') and r.endswith(')') and balanced(r[1:-1]):
            return r[1:-1]
        g = re.match(r'^[\w:]+\s*\((.*)\)$', r)
        if g and balanced(g.group(1)):
            return r
        if re.match(r'^[\w:.>-]+$', r):
            return r
    return '!(%s)' % c


class Body:
    """one function's lines (the slice between its braces) with each line's code and brace depth before it"""

    def __init__(self, lines):
        self.lines = lines
        self.refresh()

    def refresh(self):
        self.code = [code_of(l) for l in self.lines]
        self.depth = []
        d = 0
        for c in self.code:
            self.depth.append(d)
            d += c.count('{') - c.count('}')
        self.end_depth = d
        self.labels = {}
        self.gotos = {}
        for k, c in enumerate(self.code):
            g = LABEL.match(c)
            if g:
                self.labels[g.group(1)] = k
            for g in re.finditer(r'\bgoto (s\d+);', c):
                self.gotos.setdefault(g.group(1), []).append(k)

    def next_code(self, k):
        k += 1
        while k < len(self.lines) and not self.code[k].strip():
            k += 1
        return k

    def prev_code(self, k):
        k -= 1
        while k >= 0 and not self.code[k].strip():
            k -= 1
        return k

    def opener(self, close):
        """the line of the `{` a `}` line closes, and the code line before it (the block's head)"""
        d = self.depth[close]  # depth before the `}` line: the block's inside
        k = close - 1
        while k >= 0 and not (self.depth[k] == d - 1 and self.code[k].strip() == '{'):
            if self.depth[k] < d - 1:
                return None, None
            k -= 1
        if k < 0:
            return None, None
        return k, self.prev_code(k)

    def region_ok(self, a, b, d):
        """lines a..b-1 form whole statements at depth d that may go into a new block"""
        for k in range(a, b):
            if self.depth[k] < d:
                return 'leaves the block'
            c = self.code[k]
            if self.depth[k] == d:
                s = c.strip()
                if re.match(r'^(case\b|default\s*:)', s):
                    return 'case label'
                g = DECL.match(c)
                if g and g.group(1) not in KEYWORDS:
                    return 'declaration'
            g = LABEL.match(c)
            if g:
                for r in self.gotos.get(g.group(1), []):
                    if not a <= r < b:
                        return 'label reached from outside'
        if b > a and self.depth[b - 1] + self.code[b - 1].count('{') - self.code[b - 1].count('}') != d:
            return 'unbalanced'
        return None

    def indent(self, a, b):
        for k in range(a, b):
            if self.lines[k].strip():
                self.lines[k] = '\t' + self.lines[k]

    def drop_label(self, name):
        if not self.gotos.get(name) and name in self.labels:
            k = self.labels[name]
            if self.next_code(k) < len(self.lines) and self.code[self.next_code(k)].strip() == 'frame.loop ();':
                del self.lines[self.next_code(k)]
            del self.lines[k]
            self.refresh()


def falls_through(b, k, label):
    """from the goto at k, only comments and closing braces of if/else blocks before the label"""
    j = b.next_code(k)
    while j < len(b.lines):
        s = b.code[j].strip()
        if LABEL.match(b.code[j]):
            return LABEL.match(b.code[j]).group(1) == label
        if s != '}':
            return False
        o, head = b.opener(j)
        if o is None or head is None or head < 0 or not re.match(r'^\s*(if \(|else\b)', b.code[head]):
            return False
        nx = b.next_code(j)
        if nx < len(b.lines) and re.match(r'^\s*else\b', b.code[nx]):
            return False
        j = nx
    return False


def step_gotos(b, void, refused):
    # 1. fall-through gotos
    for k, c in enumerate(b.code):
        g = GOTO.match(c)
        if g and falls_through(b, k, g.group(2)):
            del b.lines[k]
            b.refresh()
            b.drop_label(g.group(2))
            stats['gotos: fall-through dropped'] += 1
            return True
    # 2. if (C) goto L; S; L:
    for k, c in enumerate(b.code):
        g = IFGOTO.match(c)
        if not g:
            continue
        ind, cond, lab = g.groups()
        j = b.labels.get(lab)
        if j is None or j < k:
            continue
        why = b.region_ok(k + 1, j, b.depth[k]) if b.depth[j] == b.depth[k] else 'label at another depth'
        if why:
            refused['if-skip: ' + why] += 1
            continue
        if not any(b.code[x].strip() for x in range(k + 1, j)):
            refused['if-skip: empty'] += 1
            continue
        b.indent(k + 1, j)
        b.lines[j:j] = [ind + '}']
        b.lines[k:k + 1] = ['%sif (%s)' % (ind, negate(cond)), ind + '{']
        b.refresh()
        b.drop_label(lab)
        stats['gotos: if-skip -> if'] += 1
        return True
    # 3. if (C) { ...; goto L; } S; L:
    for k, c in enumerate(b.code):
        g = GOTO.match(c)
        if not g:
            continue
        lab = g.group(2)
        close = b.next_code(k)
        if close >= len(b.lines) or b.code[close].strip() != '}':
            continue
        o, head = b.opener(close)
        if o is None or head < 0 or not re.match(r'^\s*(?:else )?if \(', b.code[head]):
            continue
        j = b.labels.get(lab)
        if j is None or j < close:
            continue
        nx = b.next_code(close)
        if nx < len(b.lines) and re.match(r'^\s*else\b', b.code[nx]):
            continue
        d = b.depth[close] - 1
        why = b.region_ok(close + 1, j, d) if b.depth[j] == d else 'label at another depth'
        if why:
            refused['else-escape: ' + why] += 1
            continue
        ind = re.match(r'^(\s*)', b.lines[close]).group(1)
        b.indent(close + 1, j)
        b.lines[j:j] = [ind + '}']
        b.lines[close + 1:close + 1] = [ind + 'else', ind + '{']
        del b.lines[k]
        b.refresh()
        b.drop_label(lab)
        stats['gotos: else-escape -> else'] += 1
        return True
    # 5. the switch dispatch
    if switch_dispatch(b, refused):
        return True
    return False


# (any return: the goto ran nothing between it and the label, so the value is the same at the goto)
RETLIT = re.compile(r'^\s*((?:QCPP_LEAVE\(\); )?return\b[^;]*;)$')


def exit_after(b, j, void):
    """what running on from label j does when it only leaves: `return;`, `return <literal>;`, or the end of a void
    function (closing braces of if/else blocks with no else after them on the way), else None"""
    q = b.next_code(j)
    while True:
        if q >= len(b.lines):
            return 'return;' if void else None
        c = b.code[q]
        m = RETLIT.match(c)
        if m:
            return m.group(1)
        if c.strip() != '}':
            return None
        o, head = b.opener(q)
        if o is None or head is None or head < 0 or not re.match(r'^\s*(?:(?:else )?if \(|else$)', b.code[head]):
            return None
        nx = b.next_code(q)
        if nx < len(b.lines) and re.match(r'^\s*else\b', b.code[nx]):
            return None
        q = nx


def step_return(b, void):
    for k, c in enumerate(b.code):
        g = GOTO.match(c)
        gi = IFGOTO.match(c) if not g else None
        if not g and not gi:
            continue
        lab = g.group(2) if g else gi.group(3)
        j = b.labels.get(lab)
        if j is None or j < k:
            continue
        r = exit_after(b, j, void)
        if r is None:
            continue
        if 'QCPP_LEAVE' not in r and any('QCPP_ENTERF' in x for x in b.code[:60]):
            continue  # (a function on the old frame macros: its returns need their QCPP_LEAVE)
        if g:
            b.lines[k] = g.group(1) + r
        else:
            ind = gi.group(1)
            b.lines[k:k + 1] = ['%sif (%s)' % (ind, gi.group(2)), ind + '{', ind + '\t' + r, ind + '}']
        b.refresh()
        b.drop_label(lab)
        stats['gotos: to the end -> return' + ('' if g else ' (if)')] += 1
        return True
    return False


def step_dowhile(b, refused):
    """L: frame.loop (); S...; if (C) goto L;  (L's only goto) -> do { frame.loop (); S... } while (C);"""
    for k, c in enumerate(b.code):
        g = IFGOTO.match(c)
        if not g:
            continue
        ind, cond, lab = g.groups()
        j = b.labels.get(lab)
        if j is None or j > k or b.gotos.get(lab) != [k]:
            continue
        if b.depth[j] != b.depth[k]:
            refused['do-while: label at another depth'] += 1
            continue
        why = b.region_ok(j + 1, k, b.depth[k])
        if why:
            refused['do-while: ' + why] += 1
            continue
        b.indent(j + 1, k)
        b.lines[k:k + 1] = ['%s} while (%s);' % (ind, cond)]
        b.lines[j:j + 1] = [ind + 'do', ind + '{']
        b.refresh()
        stats['gotos: do-while loops'] += 1
        return True
    return False


DISPATCH = re.compile(r'^\s*if \((?:(.+) == (-?\d+\.0f)|!\((.+) != (-?\d+\.0f)\))\) goto (s\d+);$')


def switch_dispatch(b, refused):
    """goto D; (// case k: ... Lk: frame.loop (); body ending in return)...; D: if (x == k) goto Lk; ... [goto Ldef;]"""
    for k, c in enumerate(b.code):
        g = GOTO.match(c)
        if not g:
            continue
        dlab = g.group(2)
        dj = b.labels.get(dlab)
        if dj is None or dj < k or b.gotos.get(dlab) != [k]:
            continue
        # the dispatch: tests after D, each a goto to a label between k and D
        tests, x, t = [], None, b.next_code(dj)
        while t < len(b.lines):
            m = DISPATCH.match(b.code[t])
            if not m:
                break
            xv = (m.group(1) or m.group(3)).strip()
            if x is None:
                x = xv
            if xv != x:
                break
            tests.append((m.group(2) or m.group(4), m.group(5), t))
            t = b.next_code(t)
        if len(tests) < 2:
            continue
        if not PLAIN.match(x):
            refused['dispatch: value not plain'] += 1
            continue
        default = None
        gd = GOTO.match(b.code[t]) if t < len(b.lines) else None
        if gd:
            default = gd.group(2)
            t = b.next_code(t)
        # after the dispatch: the end of the function (or the default falls through to what follows)
        rest = t
        vals = [int(WHOLE.match(v).group(1)) for v, _, _ in tests]
        if len(set(vals)) != len(vals) or any(abs(v) > 16777216 for v in vals):
            refused['dispatch: duplicate or large case'] += 1
            continue
        # the case bodies: k+1..dj-1, split at the target labels, each label reached only from the dispatch
        targets = {lab for _, lab, _ in tests} | ({default} if default else set())
        ok = True
        for lab in targets:
            j = b.labels.get(lab)
            if j is None or not k < j < dj or any(not dj < r < rest for r in b.gotos.get(lab, [])):
                ok = False
        if not ok:
            refused['dispatch: labels'] += 1
            continue
        d = b.depth[k]
        why = None
        for q in range(k + 1, dj):
            if b.depth[q] < d:
                why = 'leaves the block'
            m = LABEL.match(b.code[q])
            if m and m.group(1) not in targets:
                why = 'other label'
            if re.search(r'\bbreak;', b.code[q]):
                why = 'break'  # (a loop's or an inner switch's: the new switch would take it)
            if b.depth[q] == d:
                gg = DECL.match(b.code[q])
                if gg and gg.group(1) not in KEYWORDS:
                    why = 'declaration'
        # each case's last statement before the next label (or D) must leave: return
        bounds = sorted(b.labels[l] for l in targets) + [dj]
        if bounds[0] != b.next_code(k) and any(b.code[q].strip() for q in range(k + 1, bounds[0])):
            why = why or 'code before the first case'
        breaks = []  # each case's closing `goto X;` to the first statement after the dispatch: `break;`
        for a, z in zip(bounds, bounds[1:]):
            last = b.prev_code(z)
            gl = GOTO.match(b.code[last]) if last > a else None
            if gl and gl.group(2) not in targets and not k < b.labels.get(gl.group(2), -1) < dj and b.depth[last] == d:
                if b.labels.get(gl.group(2)) == rest:
                    breaks.append(last)
                continue
            if last <= a or not re.match(r'^\s*(?:QCPP_LEAVE\(\); )?return\b', b.code[last]) or b.depth[last] != d:
                why = why or 'a case falls through'
        if why:
            refused['dispatch: ' + why] += 1
            continue
        ind = re.match(r'^(\s*)', b.lines[k]).group(1)
        bylab = {}
        for val, lab, _ in tests:
            bylab.setdefault(lab, []).append(int(WHOLE.match(val).group(1)))
        out = [ind + 'switch (qcpp_case (%s))' % x, ind + '{']
        q = k + 1
        while q < dj:
            m = LABEL.match(b.code[q])
            if m:
                for v in bylab.get(m.group(1), []):
                    out.append(ind + 'case %d:' % v)
                if m.group(1) == default:
                    out.append(ind + 'default:')
                q += 1
                if q < dj and b.code[q].strip() == 'frame.loop ();':
                    q += 1
                continue
            if q in breaks:
                out.append(ind + '\tbreak;')
            else:
                out.append(('\t' + b.lines[q]) if b.lines[q].strip() else b.lines[q])
            q += 1
        out.append(ind + '}')
        # anything after the dispatch's tests stays after the switch (what no case reached runs, as before)
        tail = b.lines[rest:]
        b.lines[k:] = out + tail
        b.refresh()
        for lab in set(LABEL.match(b.code[x]).group(1) for x in range(len(b.lines)) if LABEL.match(b.code[x])):
            b.drop_label(lab)
            b.refresh()
        stats['gotos: switch dispatch -> switch'] += 1
        stats['gotos: (dispatch gotos removed)'] += len(tests) + 1 + (1 if default else 0)
        return True
    return False


CHAIN_IF = re.compile(r'^(\s*)(?:else )?if \((?:(.+) == (-?\d+\.0f)|!\((.+) != (-?\d+\.0f)\))\)$')


def step_switch(b, refused):
    for k, c in enumerate(b.code):
        m = CHAIN_IF.match(c)
        if not m:
            continue
        ind = m.group(1)
        x = (m.group(2) or m.group(4)).strip()
        is_else = c.lstrip().startswith('else')  # the chain's tail after other tests: `else { switch ... }`
        if is_else:
            p = b.prev_code(k)
            o, head = b.opener(p) if p >= 0 and b.code[p] == ind + '}' else (None, None)
            m0 = CHAIN_IF.match(b.code[head]) if head is not None and head >= 0 else None
            if o is None or (m0 and (m0.group(2) or m0.group(4)).strip() == x):
                continue  # (not after an if's block, or inside a run of the same tests: its start is the run's)
        arms, q = [], k
        default = None
        while True:
            m2 = CHAIN_IF.match(b.code[q]) if q < len(b.lines) else None
            if m2 and (m2.group(2) or m2.group(4)).strip() == x and m2.group(1) == ind:
                v = m2.group(3) or m2.group(5)
            elif q < len(b.lines) and b.code[q] == ind + 'else' and arms:
                v = None
            else:
                break
            o = q + 1
            if o >= len(b.lines) or b.code[o] != ind + '{':
                arms = []
                break
            z = o + 1
            while z < len(b.lines) and not (b.code[z] == ind + '}' and b.depth[z] == b.depth[o] + 1):
                z += 1
            if z >= len(b.lines):
                arms = []
                break
            if v is None:
                default = (o, z)
                q = z + 1
                break
            arms.append((int(WHOLE.match(v).group(1)), o, z))
            q = z + 1
            if q >= len(b.lines) or not re.match(r'^\s*else\b', b.code[q]):
                break
        if len(arms) < 3:
            continue
        # a chain followed by `else if (<something else>)`: the last else-if is not ours
        if q < len(b.lines) and re.match(r'^\s*else\b', b.code[q]) and default is None:
            refused['switch: chain ends in another test'] += 1
            continue
        if not PLAIN.match(x):
            refused['switch: value not plain'] += 1
            continue
        if default and (re.match(r'^//\s*(?:\}\s*)?else\s+if\b', b.lines[arms[-1][2] - 1].strip()) or
                        re.match(r'^\s*t\d+ = ', b.code[b.next_code(default[0])])):
            # the final else is QuakeC's `else if (<another test>)` (its temporaries): qvr_checks test_numbers reads
            # the dispatch from that comment and the if after it
            refused['switch: chain ends in another test'] += 1
            continue
        vals = [a[0] for a in arms]
        if len(set(vals)) != len(vals) or any(abs(v) > 16777216 for v in vals):
            refused['switch: duplicate or large case'] += 1
            continue
        spans = [(o, z) for _, o, z in arms] + ([default] if default else [])
        if any(re.search(r'\bbreak;', b.code[t]) for o, z in spans for t in range(o, z)):
            refused['switch: an arm breaks a loop'] += 1
            continue
        if any(LABEL.match(b.code[t]) or re.match(r'^\s*(case\b|default\s*:)', b.code[t]) for o, z in spans
               for t in range(o, z)):
            refused['switch: label in an arm'] += 1
            continue
        out = [ind + 'switch (qcpp_case (%s))' % x, ind + '{']
        for (v, o, z) in arms + ([(None,) + default] if default else []):
            out.append(ind + ('case %d:' % v if v is not None else 'default:'))
            inner = b.lines[o + 1:z]
            decl = any(b.depth[t] == b.depth[o] + 1 and DECL.match(b.code[t]) and
                       DECL.match(b.code[t]).group(1) not in KEYWORDS for t in range(o + 1, z))
            last = b.prev_code(z)
            leaves = last > o and b.depth[last] == b.depth[o] + 1 and re.match(r'^\s*(return\b|goto )', b.code[last])
            if decl:
                out.append(ind + '{')
                out += inner
                if not leaves:
                    out.append(ind + '\tbreak;')
                out.append(ind + '}')
            else:
                out += inner
                if not leaves:
                    out.append(ind + '\tbreak;')
        out.append(ind + '}')
        if is_else:
            out = [ind + 'else', ind + '{'] + [('\t' + l) if l.strip() else l for l in out] + [ind + '}']
            stats['switch: (chain tails)'] += 1
        b.lines[k:q] = out
        b.refresh()
        stats['switch: chains'] += 1
        stats['switch: (tests)'] += len(arms)
        return True
    return False


def first_statement(b):
    for k, c in enumerate(b.code):
        s = c.strip()
        if not s or s == 'QCPP_VM ();' or re.match(r'^const (?:game::)?FnFrame frame \(fnum::\w+(?:, \d+)?\);$', s) or \
                s == 'const Ent self = game::self ();' or s == 'const game::Ent self = game::self ();' or \
                re.match(r'^(?:\[\[maybe_unused\]\] )?[\w:]+ \w+(?:, \w+)*;$', s):
            continue
        return k
    return None


def step_state(b, sig):
    n = 0
    hoist = any(c.strip() in ('const Ent self = game::self ();', 'const game::Ent self = game::self ();')
                for c in b.code[:40])
    param = re.search(r'\((?:game::)?Ent self\b', sig) is not None
    first = first_statement(b)
    for k, c in enumerate(b.code):
        g = re.match(r'^(\s*)QCPP_STATE\((.+), (G->\w+)\);$', c)
        if not g:
            continue
        who = 'self' if k == first and (hoist or param) else 'game::self ()'
        b.lines[k] = '%s%s.state (%s, %s);' % (g.group(1), who, g.group(2), g.group(3))
        stats['state: ' + who] += 1
        n += 1
    if n:
        b.refresh()
    return n


def process(path, modes, dry):
    text = open(path, encoding='latin1', newline='').read()
    nl = '\r\n' if '\r\n' in text else '\n'
    lines = text.split(nl)
    refused = Counter()
    out, i, changed = [], 0, False
    while i < len(lines):
        if lines[i] == '{' and i > 0 and SIG.match(lines[i - 1]):
            j = i + 1
            while j < len(lines) and lines[j] != '}':
                j += 1
            b = Body(lines[i + 1:j])
            sig = lines[i - 1]
            void = re.match(r'^(?:static |inline )*void ', sig) is not None
            before = list(b.lines)
            if 'gotos' in modes and b.gotos:
                for _ in range(10000):
                    last = Counter()
                    if not step_gotos(b, void, last) and not step_return(b, void) and not step_dowhile(b, last):
                        break
                refused.update(last)
                if LEFT is not None:
                    for lab, refs in b.gotos.items():
                        lj = b.labels.get(lab, -1)
                        for r in refs:
                            after = ' | '.join(b.code[x].strip() for x in range(lj + 1, min(lj + 3, len(b.lines))))
                            LEFT.append('%s:%s %s d%+d -> %s' % (os.path.relpath(path, TREE), sig.split('(')[0],
                                        'fwd' if lj > r else 'back', b.depth[lj] - b.depth[r], after[:90]))
            if 'switch' in modes:
                for _ in range(1000):
                    if not step_switch(b, refused):
                        break
            if 'state' in modes:
                step_state(b, sig)
            if b.lines != before:
                changed = True
            out += lines[i:i + 1] + b.lines + [lines[j]] if j < len(lines) else lines[i:]
            i = j + 1
            continue
        out.append(lines[i])
        i += 1
    for r, n in refused.items():
        stats['refused ' + r] += n
    if changed:
        stats['files'] += 1
        if not dry:
            open(path, 'w', encoding='latin1', newline='').write(nl.join(out))


def main(argv):
    modes = {a[2:] for a in argv if a in ('--gotos', '--switch', '--state')}
    dry = '--dry' in argv
    global LEFT
    if '--left' in argv:
        LEFT = []
    paths = [a for a in argv if not a.startswith('--')]
    if not modes or not paths:
        print(__doc__)
        return 2
    for p in files_of(paths):
        process(p, modes, dry)
    for k in sorted(stats):
        print('%7d  %s' % (stats[k], k))
    if LEFT is not None:
        open(os.path.join(TREE, 'scratch', 'game_flow_left.txt'), 'w').write('\n'.join(LEFT) + '\n')
        print('%7d  gotos left (scratch/game_flow_left.txt)' % len(LEFT))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
