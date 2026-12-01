#!/usr/bin/env python3
"""game_idiom.py -- GAME_CPP_IDIOMS.md step 2: rewrites mechanically translated game files' frames, field stores and
`self` reads on game_ent.h, bit for bit the same behaviour.

    python Misc/quakevr/game_idiom.py Quake/game/ai.cpp Quake/game/fight.cpp ...   (rewrites them in place)
    python Misc/quakevr/game_idiom.py --dry <files>                               (prints what it would do)
    python Misc/quakevr/game_idiom.py --analysis                                  (the self analysis' counts)

What it does, per function of the translation (a function whose first statement is QCPP_ENTERF):
- The frame: `QCPP_ENTERF(N);` -> `QCPP_VM ();` (the translation's vm/qg/G locals, while the body still uses the
  macros) and `const FnFrame frame (fnum::name);` (name: game_table.cpp's line N, a constant in the file's
  `namespace fnum`); `QCPP_LEAVE(); return;` -> `return;`, `return QRET(x);` -> `return x;` (the frame's destructor
  leaves after the value is made, as QRET did), the last `return;` dropped, `QCPP_LOOP();` -> `frame.loop ();`.
  (No statement counts since qcprofile, 2026-12-01: FnFrame takes the number alone, a loop counts its iterations.)
  A function with any other QCPP_LEAVE or QRET form is left as it is.
- Field stores: `QSETF/QSETI/QSETV3(e, fld::f, s, v);` -> `Ent (e).set (&qfields::f, v);` when f is a qfields member
  of that type at that offset (a vector component, fld::angles_x, stays). The translation's call evaluated v before e
  (clang-cl's MS ABI evaluates arguments right to left); `Ent (e).set (...)` evaluates e first. So a store is rewritten
  only when that cannot matter: e makes no call, and v makes no call that could change what e reads (a game or engine
  call), unless e is a local (calls cannot change it) or the hoisted self.
- The self hoist: `const Ent self = game::self ();`, then `E(G->self)->f` reads -> `self->f` and stores on G->self ->
  `self.set (...)`, only in a function that never assigns G->self and whose every callee leaves G->self as it found it
  (the analysis below). Elsewhere a store on G->self is `game::self ().set (...)` (G->self read at the store, as before).

The self analysis (the whole game tree): a function preserves self when each `G->self = x;` it makes lies in a
save/restore region (`L = G->self;` earlier, enclosing; the region's assignment followed in the same block by
`G->self = L;` with no return, goto, break, continue or label between; L assigned nowhere else) and every call outside
those regions preserves self: a game function by this analysis (greatest fixed point: recursion is fine), a builtin
always (the engine restores self around the QuakeC it runs: touches, walkmove), a dynamic call (QCALLD: think, use,
th_*) when no function the game ever takes by value (G->name of a function: think/touch/use/th_* stores, QCPP_STATE)
fails to preserve it. A call the analysis cannot resolve fails it.

Mechanical and deterministic: run on a file twice, the second run changes nothing; each batch is its own commit (the
undo is the commit's revert: the dropped statement numbers only fed the world-store error's message).
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAME = os.path.join(ROOT, 'Quake', 'game')
SKIP = {'game_table.cpp', 'game_defs.cpp', 'game_frames.cpp'}
KEYWORDS = set('alignas alignof and asm auto bool break case catch char class const constexpr continue default delete '
               'do double else enum explicit export extern false float for friend goto if inline int long mutable '
               'namespace new noexcept not nullptr operator or private protected public register return short signed '
               'sizeof static struct switch template this throw true try typedef typeid typename union unsigned using '
               'virtual void volatile while xor self frame vm qg G'.split())

SIG = re.compile(r'^[A-Za-z].*\w \(.*\)$')
STRLIT = re.compile(r'"(?:\\.|[^"\\])*"')
SELF_ASSIGN = re.compile(r'(?:^\s*|[;{]\s*)G->self = ([^;]+);')
CAPTURE = re.compile(r'^\s*(\w+) = G->self;$')
CALLEE = re.compile(r'\bqct::(\w+)|\bqc::(\w+)\s*\(')
DYN = re.compile(r'\bQCALLD[FI]?\(|\bQCPP_CALLD\(|\bqcpp_calld\b|\bgame::call \(')
EXIT = re.compile(r'\breturn\b|\bgoto\b|\bbreak;|\bcontinue;|^\s*(?!default:)\w+:\s*$')
FNREF = re.compile(r'\bG->(\w+)')
# calls that cannot change a global or a field (what a store's entity expression reads): macros and pure math
PURE = {'E', 'QI', 'QF', 'I', 'F', 'V', 'QCPP_SNE', 'QCPP_SEQ', 'QCPP_SNOT', 'QCPP_ENOT', 'QSTR', 'vec3', 'float', 'int'}


def code_of(line):
    return STRLIT.sub('""', line)


def functions(lines):
    """(signature line index, '{' index, '}' index, name) of each function at column 0"""
    out = []
    i = 0
    while i < len(lines):
        if lines[i] != '{' or i == 0 or not SIG.match(lines[i - 1]):
            i += 1
            continue
        j = i + 1
        while j < len(lines) and lines[j] != '}':
            j += 1
        g = re.search(r'(\w+) \(', lines[i - 1])
        out.append((i - 1, i, j, g.group(1) if g else ''))
        i = j + 1
    return out


def depths(body):
    """each line's brace depth at its start (strings and comments ignored)"""
    d, out = 1, []
    for l in body:
        out.append(d)
        if l.lstrip().startswith('//'):
            continue
        c = code_of(l)
        d += c.count('{') - c.count('}')
    return out


def regions(body):
    """the save/restore regions [a, r] of a body's self assignments, or None when one is not in a region"""
    code = [None if l.lstrip().startswith('//') else code_of(l) for l in body]
    dep = depths(body)
    assigns = [k for k, c in enumerate(code) if c is not None and SELF_ASSIGN.search(c)]
    if not assigns:
        return []
    caps = {}
    for k, c in enumerate(code):
        if c is None:
            continue
        g = CAPTURE.match(c)
        if g:
            caps.setdefault(g.group(1), []).append(k)
    # a capture variable is assigned nowhere else
    for v in list(caps):
        for k, c in enumerate(code):
            if c is not None and k not in caps[v] and re.search(r'(?:^\s*|[;{]\s*)%s = ' % re.escape(v), c):
                del caps[v]
                break
    # each line's enclosing blocks, outermost first: (the opener's header line, a loop or switch: what break leaves)
    encl, stack = [], []
    for k, c in enumerate(code):
        encl.append(tuple(stack))
        if c is None:
            continue
        for ch in c:
            if ch == '{':
                h = k
                if c.strip() == '{':
                    h = max([x for x in range(k) if code[x] is not None and code[x].strip()], default=k)
                stack.append((h, re.match(r'^\s*(?:while|for|do|switch)\b', code[h] or '') is not None))
            elif ch == '}' and stack:
                stack.pop()

    def inside(x, k):
        """line x's block encloses line k (x's blocks a prefix of k's)"""
        return encl[k][:len(encl[x])] == encl[x]

    def restore_of(a):
        """the capture variable when line a restores self (`G->self = L;`, L saved before, its block enclosing)"""
        g = re.match(r'^\s*G->self = (\w+);$', code[a])
        if g and g.group(1) in caps and any(x < a and inside(x, a) for x in caps[g.group(1)]):
            return g.group(1)
        return None

    out = []
    for a in assigns:
        if any(r0 <= a <= r1 for r0, r1 in out) or restore_of(a):
            continue
        found, pending = None, set()
        for k in range(a + 1, len(body)):
            c = code[k]
            if c is None:
                continue
            if restore_of(k) and inside(k, a) and not any(b in pending for b in encl[k]):
                v = restore_of(k)
                cs = [x for x in caps[v] if x < a and inside(x, k)]
                if cs and not any(code[x] is not None and re.match(r'^\s*(?!default:)\w+:\s*$', code[x])
                                 for x in range(cs[-1], k)):
                    found = k
                    break
            if re.search(r'\bbreak;|\bcontinue;', c):
                loops = [b for b in encl[k] if b[1]]
                if not loops:
                    break
                if loops[-1][0] < a:  # it leaves a loop the region started in: the restore must be after that loop
                    pending.add(loops[-1])
                continue
            if EXIT.search(c):
                # a return right after a restore (`G->self = L; return;`: Killed's early exits) leaves self restored
                # (the last self assignment before it a restore whose block encloses the return)
                prev = [x for x in range(a + 1, k) if code[x] is not None and SELF_ASSIGN.search(code[x])]
                if (re.match(r'^\s*(?:QCPP_LEAVE\(\); )?return\b', c) and prev and restore_of(prev[-1])
                        and inside(prev[-1], k)):
                    continue
                break
        if found is None:
            return None
        out.append((a, found))
    # a capture inside a region would save the temporary self
    for v, ks in caps.items():
        for x in ks:
            if any(r0 < x < r1 for r0, r1 in out):
                return None
    return out


class Analysis:
    def __init__(self):
        self.funcs = {}  # name -> list of (callees, fields called, [unknown dynamic call], regions ok)
        self.lines = []
        self.byvalue = set()
        self.fieldfn, self.fieldraw, self.fieldany, self.fieldcopy = {}, {}, set(), []
        for p in sorted(glob.glob(os.path.join(GAME, '**', '*.cpp'), recursive=True)):
            if os.path.basename(p) in SKIP:
                continue
            lines = open(p, encoding='latin1').read().split('\n')
            for s, b, e, name in functions(lines):
                body = lines[b + 1:e]
                self.add(name, body)
        names = set(self.funcs)
        self.byvalue &= names
        # the functions each field can hold: stores of a function (G->f), copies of another field, QCPP_STATE's think;
        # any other value (a local, a function global) makes the field's targets unknown
        for f, raw in self.fieldraw.items():
            if raw - names:  # a function global (a variable), not a function's constant
                self.fieldany.add(f)
        for f in list(self.fieldfn):
            self.fieldfn[f] &= names
        changed = True
        while changed:
            changed = False
            for src, dst in self.fieldcopy:
                if src in self.fieldany and dst not in self.fieldany:
                    self.fieldany.add(dst)
                    changed = True
                new = self.fieldfn.get(src, set()) - self.fieldfn.setdefault(dst, set())
                if new:
                    self.fieldfn[dst] |= new
                    changed = True
        self.solve()
        self.bad_byvalue = sorted(f for f in self.byvalue if not self.pres[f])

    def dyn_of(self, c):
        """the dynamic calls of a line: (fields called through, unknown call)"""
        flds, unknown = set(), False
        for m in DYN.finditer(c):
            g = re.match(r'QCALLD[FI]?\(E\([^()]*\)->(\w+)[,)]', c[m.start():])
            if g and g.group(1) not in self.fieldany:
                flds.add(g.group(1))
            else:
                unknown = True
        return flds, unknown

    def add(self, name, body):
        reg = regions(body)
        code = [None if l.lstrip().startswith('//') else code_of(l) for l in body]
        for c in code:
            if c is None:
                continue
            for g in FNREF.finditer(c):
                self.byvalue.add(g.group(1))
            g = re.match(r'\s*(?:QCPP_STATE\(|(?:self|game::self \(\))\.state \()[^,]+, G->(\w+)\);', c)
            if g:
                self.fieldfn.setdefault('think', set()).add(g.group(1))
            g = re.match(r'\s*QSETI\(', c)
            if g:
                args, end = split_args(c, g.end() - 1)
                if args and len(args) == 4 and args[1].startswith('fld::'):
                    self.store_fn(args[1][5:], args[3])
            g = re.search(r'\.set \(&qfields::(\w+), (.+)\);$', c)
            if g:
                self.store_fn(g.group(1), g.group(2))
        callees, flds, unknown = set(), set(), False
        self.funcs.setdefault(name, []).append((callees, flds, [unknown], reg is not None))
        self.lines.append((name, code, reg, callees, flds, len(self.funcs[name]) - 1))

    def store_fn(self, fld, v):
        v = v.strip()
        g = re.fullmatch(r'G->(\w+)', v)
        if g:
            self.fieldfn.setdefault(fld, set()).add(g.group(1))
            self.fieldraw.setdefault(fld, set()).add(g.group(1))
            return
        g = re.fullmatch(r'E\([^()]*\)->(\w+)', v)
        if g:
            self.fieldcopy.append((g.group(1), fld))
            return
        if re.fullmatch(r'I\(\d+\)|0|game::Fn \(fnum::\w+\)', v):
            g = re.search(r'fnum::(\w+)', v)
            if g:
                self.fieldfn.setdefault(fld, set()).add(g.group(1))
            return
        self.fieldany.add(fld)

    def finish_calls(self):
        """the calls outside each body's save/restore regions (after the fields are known)"""
        for name, code, reg, callees, flds, idx in self.lines:
            unknown = False
            for k, c in enumerate(code):
                if c is None or (reg and any(r0 <= k <= r1 for r0, r1 in reg)):
                    continue
                for g in CALLEE.finditer(c):
                    callees.add(g.group(1) or g.group(2))
                f, u = self.dyn_of(c)
                flds |= f
                unknown = unknown or u
            self.funcs[name][idx][2][0] = unknown

    def solve(self):
        self.finish_calls()
        pres = {n: all(d[3] for d in defs) for n, defs in self.funcs.items()}
        changed = True
        while changed:
            changed = False
            allsafe = all(pres[b] for b in self.byvalue)
            for n, defs in self.funcs.items():
                if not pres[n]:
                    continue
                for callees, flds, unknown, ok in defs:
                    if not self.calls_ok(pres, callees, flds, unknown[0], allsafe):
                        pres[n] = False
                        changed = True
                        break
        self.pres = pres

    def calls_ok(self, pres, callees, flds, unknown, allsafe):
        if unknown and not allsafe:
            return False
        if any(not pres.get(c, False) for c in callees):
            return False
        return all(pres.get(t, False) for f in flds for t in self.fieldfn.get(f, ()))

    def hoistable(self, body):
        code = [None if l.lstrip().startswith('//') else code_of(l) for l in body]
        callees, flds, unknown = set(), set(), False
        for c in code:
            if c is None:
                continue
            if SELF_ASSIGN.search(c) or re.search(r'(?<![\w>.:])self\b', c):
                return False
            for g in CALLEE.finditer(c):
                callees.add(g.group(1) or g.group(2))
            f, u = self.dyn_of(c)
            flds |= f
            unknown = unknown or u
        return self.calls_ok(self.pres, callees, flds, unknown, not self.bad_byvalue)


def table_names():
    t = open(os.path.join(GAME, 'game_table.cpp'), encoding='latin1').read()
    t = t[t.index('qcpp_functions['):]
    t = t[t.index('\n') + 1:t.index('\n};')]
    out = []
    for line in t.split('\n'):
        g = re.search(r'"(\w*)"', line)
        out.append(g.group(1) if g else '')
    return out


def fields():
    """qfields member -> (type, offset); a typed string, entity or function field (game_types.py) is QSETI's int"""
    out = {}
    for l in open(os.path.join(GAME, 'game_fields.h'), encoding='latin1'):
        g = re.match(r'\t(float|int|glm::vec3|game::Str|game::Ent|game::Fn) (\w+); // (\d+)$', l.rstrip())
        if g:
            out[g.group(2)] = ('int' if g.group(1).startswith('game::') else g.group(1), int(g.group(3)))
    return out


def split_args(s, start):
    """the arguments of the call whose '(' is at s[start], and the index after its ')'"""
    depth, args, cur, i = 0, [], start + 1, start
    in_str = False
    while i < len(s):
        ch = s[i]
        if in_str:
            if ch == '\\':
                i += 1
            elif ch == '"':
                in_str = False
        elif ch == '"':
            in_str = True
        elif ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
            if depth == 0:
                args.append(s[cur:i].strip())
                return args, i + 1
        elif ch == ',' and depth == 1:
            args.append(s[cur:i].strip())
            cur = i + 1
        i += 1
    return None, None


def impure_call(expr):
    for g in re.finditer(r'([\w:]+)\s*\(', code_of(expr)):
        n = g.group(1)
        if n in PURE or n.startswith('qbi::') or n.startswith('glm::'):
            continue
        return True
    return False


STORE = {'QSETF': 'float', 'QSETI': 'int', 'QSETV3': 'glm::vec3'}


def convert_store(line, fld, qf, hoisted, stats):
    g = re.match(r'^(\s*)(QSETF|QSETI|QSETV3)\(', line)
    if not g:
        return line
    args, end = split_args(line, g.end() - 1)
    if not args or len(args) != 4 or line[end:].strip() != ';':
        return line
    e, f, _s, v = args
    m = re.fullmatch(r'fld::(\w+)', f)
    if not m:
        stats['store_kept'] += 1
        return line
    name = m.group(1)
    if name not in qf or qf[name][0] != STORE[g.group(2)] or fld.get(name) != qf[name][1]:
        stats['store_kept'] += 1
        return line
    if impure_call(e):
        stats['store_kept'] += 1
        return line
    local = re.fullmatch(r'[a-z_]\w*', e) is not None and e not in ('self',)
    if e == 'G->self':
        if hoisted:
            obj = 'self'
        else:
            obj = 'game::self ()'
    else:
        obj = 'Ent (%s)' % e
    if impure_call(v) and not local and not (e == 'G->self' and hoisted):
        stats['store_kept'] += 1
        return line
    stats['store'] += 1
    return '%s%s.set (&qfields::%s, %s);' % (g.group(1), obj, name, v)


SELF_READ = re.compile(r'(?<!&)E\(G->self\)->(\w+)(?!(?:\.[xyz])?\s*(?:[-+*/]?=(?!=)|\+\+|--))')


def convert_function(body, fnname, fld, qf, analysis, stats, sig=''):
    """the rewritten body, or None to keep it (sig: the signature line, for the names the body may not take)"""
    code_idx = [k for k, l in enumerate(body) if l.strip() and not l.lstrip().startswith('//')]
    if not code_idx:
        return None
    first = code_idx[0]
    g = re.fullmatch(r'(\s*)QCPP_ENTERF\((\d+)\);', body[first])
    if not g:
        return None
    indent, num = g.group(1), int(g.group(2))
    names = analysis.table
    if num <= 0 or num >= len(names) or not re.fullmatch(r'[A-Za-z_]\w*', names[num]) or names[num] in KEYWORDS:
        stats['skip_name'] += 1
        return None
    tname = names[num]
    joined = '\n'.join(l for l in body if not l.lstrip().startswith('//'))
    if joined.count('QCPP_LEAVE()') != joined.count('QCPP_LEAVE(); return;'):
        stats['skip_leave'] += 1
        return None
    if len(re.findall(r'\bQRET\(', joined)) != len(re.findall(r'\breturn QRET\(', joined)):
        stats['skip_leave'] += 1
        return None
    # a parameter or local already named `frame` (vr_rigseq's VR_RigSeq_Event (..., float frame)) would clash with
    # the FnFrame: such a function keeps its QCPP_ENTERF; one naming `self` keeps E(G->self) (qcidiom5)
    own = sig + '\n' + joined.replace('E(G->self)', '').replace('G->self', '')
    if re.search(r'(?<![\w:>.])frame\b', own):
        stats['skip_name'] += 1
        return None
    hoisted = analysis.hoistable(body) and not re.search(r'(?<![\w:>.])self\b', own)
    out = []
    for k, l in enumerate(body):
        if k == first or l.lstrip().startswith('//'):
            out.append(l)
            continue
        l = l.replace('QCPP_LEAVE(); return;', 'return;')
        while True:
            m = re.search(r'\breturn QRET\(', l)
            if not m:
                break
            args, end = split_args(l, m.end() - 1)
            if not args or len(args) != 1:
                return None
            l = l[:m.start()] + 'return ' + args[0] + l[end:]
        l = re.sub(r'\bQCPP_LOOP\(\);', r'frame.loop ();', l)
        l = convert_store(l, fld, qf, hoisted, stats)
        if hoisted:
            l = SELF_READ.sub(r'self->\1', l)
        out.append(l)
    # the last `return;` of the body
    last = [k for k, l in enumerate(out) if l.strip() and not l.lstrip().startswith('//')]
    if last and out[last[-1]] == indent + 'return;':
        del out[last[-1]]
    rest = '\n'.join(l for k, l in enumerate(out) if k != first and not l.lstrip().startswith('//'))
    head = []
    if re.search(r'\b(G|qg|vm)\b|\bQ[A-Z][A-Z0-9_]*\b|\b[IFV]\(|\bOFS_', rest):
        head.append(indent + 'QCPP_VM ();')
    head.append(indent + 'const FnFrame frame (fnum::%s);' % tname)
    uses_self = re.search(r'(?<![\w>.:])self(?:->|\.set \()', rest) is not None
    if hoisted and uses_self:
        head.append(indent + 'const Ent self = game::self ();')
        stats['hoisted'] += 1
    out[first:first + 1] = head
    stats['frames'] += 1
    stats['fnum'][tname] = num
    stats['self_reads'] += rest.count('self->')
    return out


def convert_file(path, analysis, qf, dry):
    text = open(path, encoding='latin1').read()
    lines = text.split('\n')
    fld = {}
    k = text.find('namespace fld\n{')
    if k >= 0:
        for g in re.finditer(r'constexpr int (\w+) = (\d+);', text[k:text.find('} // namespace fld', k)]):
            fld[g.group(1)] = int(g.group(2))
    stats = {'frames': 0, 'store': 0, 'store_kept': 0, 'hoisted': 0, 'skip_name': 0, 'skip_leave': 0,
             'self_reads': 0, 'fnum': {}}
    for s, b, e, name in reversed(functions(lines)):
        body = lines[b + 1:e]
        new = convert_function(body, name, fld, qf, analysis, stats, lines[s])
        if new is not None:
            lines[b + 1:e] = new
    # nothing rewritten: the file stays as it is (hip_clock.cpp, written by hand, keeps its own fnum block; qcidiom5)
    if not stats['frames']:
        return stats
    original = text
    text = '\n'.join(lines)
    # the fld:: offsets no store names any more (a file compiled alone, outside the unity groups, warns on them)
    k = text.find('namespace fld\n{')
    if k >= 0:
        e = text.find('} // namespace fld', k)
        block = text[k:e]
        keep = [l for l in block.split('\n')
                if not re.match(r'constexpr int (\w+) = \d+;$', l)
                or re.search(r'\bfld::%s\b' % re.match(r'constexpr int (\w+)', l).group(1), text[e:])]
        text = text[:k] + '\n'.join(keep) + text[e:]
    uses_ent = re.search(r'\bEnt\b', text) is not None
    # the file's function numbers, merged with any already there
    k = text.find('namespace fnum\n{')
    fn = dict(stats['fnum'])
    if k >= 0:
        e = text.find('} // namespace fnum\n', k)
        for g in re.finditer(r'constexpr int (\w+) = (\d+);', text[k:e]):
            fn[g.group(1)] = int(g.group(2))
        text = text[:k] + text[e + len('} // namespace fnum\n'):]
    block = ('// the functions\' numbers (their game_table.cpp lines): their VM frames (game_ent.h\'s FnFrame)\n'
             'namespace fnum\n{\n' +
             ''.join('constexpr int %s = %d;\n' % (nm, v) for nm, v in sorted(fn.items(), key=lambda x: x[1])) +
             '} // namespace fnum\n')
    usings = ['using game::FnFrame;\n'] + (['using game::Ent;\n'] if uses_ent else [])
    for u in usings:
        text = text.replace(u, '')
    text = text.replace('// the functions\' numbers (their game_table.cpp lines): their VM frames (game_ent.h\'s FnFrame)\n', '')
    anon = re.search(r'^namespace\n\{\n', text, re.M)
    if anon:
        close = text.index('\n} // namespace\n', anon.end())
        text = text[:close + 1] + block + ''.join(usings) + text[close + 1:]
    else:
        q = text.index('\nnamespace qc\n')
        text = text[:q + 1] + 'namespace\n{\n' + block + ''.join(usings) + '} // namespace\n\n' + text[q + 1:]
    if '#include "game_ent.h"' not in text:
        if '#include "game_fields.h"\n' in text:
            text = text.replace('#include "game_fields.h"\n', '#include "game_fields.h"\n#include "game_ent.h"\n', 1)
        else:
            last = [m.end() for m in re.finditer(r'^#include .*\n', text, re.M)][-1]
            text = text[:last] + '#include "game_ent.h"\n' + text[last:]
    if not dry and text != original:
        open(path, 'w', encoding='latin1', newline='\n').write(text)
    return stats


def main():
    args = sys.argv[1:]
    dry = '--dry' in args
    args = [a for a in args if a != '--dry']
    analysis = Analysis()
    analysis.table = table_names()
    if '--analysis' in args:
        n = len(analysis.pres)
        print('game_idiom: %d functions, %d preserve self; fields with unknown functions: %d; by-value functions that do '
              'not: %d %s' % (n, sum(analysis.pres.values()), len(analysis.fieldany), len(analysis.bad_byvalue),
                              ' '.join(analysis.bad_byvalue[:12])))
        for f in args[1:]:
            print('  %s: preserves %s; field targets %d' % (f, analysis.pres.get(f), len(analysis.fieldfn.get(f, ()))))
        return 0
    qf = fields()
    total = {}
    for p in args:
        st = convert_file(os.path.abspath(p), analysis, qf, dry)
        print('%s: %d frames, %d stores (%d kept), %d self hoisted (%d reads), skipped %d name / %d leave' % (
            os.path.relpath(p, ROOT), st['frames'], st['store'], st['store_kept'], st['hoisted'], st['self_reads'],
            st['skip_name'], st['skip_leave']))
        for kk, vv in st.items():
            if isinstance(vv, int):
                total[kk] = total.get(kk, 0) + vv
    if len(args) > 1:
        print('total: %s' % ', '.join('%s %d' % kv for kv in sorted(total.items())))
    return 0


if __name__ == '__main__':
    sys.exit(main())
