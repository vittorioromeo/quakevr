"""game_types_explicit.py -- make a game file's int conversions of game::Str / Ent / Fn explicit (GAME_CPP_IDIOMS.md
step 3), driven by the compiler: the file is compiled alone with QVR_GAME_TYPES_STRICT (game_types_strict.py's flags)
and clang's source ranges, and each error the implicit forms would have hidden gets its named form:

  - a typed value where an int is wanted (a call's int parameter, an int local, a return, an arithmetic or comparison
    with an int, `!s`, `if (s)`): the value's number, `e.ofs ()`, `s.id ()`, `f.num ()` (the int the VM stores: the
    same comparisons, the same bits)
  - a typed value passed through a float's bits (`QF (self->enemy)`): `self->enemy.bits ()`
  - an int stored into a typed member (`G->self = t0`, `e.set (&qfields::enemy, QBUILTINI (...))`): the type's
    constructor, `Ent (t0)`

Each pass compiles, rewrites the errors it can place (innermost first, no overlaps) and repeats until the file compiles
or a pass places nothing; what is left is printed (by hand). Behaviour is unchanged by construction (each form is the
conversion the transitional build made implicitly); game_idiom_hash.sh proves it per batch.

    python Misc/quakevr/game_types_explicit.py [--dry] Quake/game/a.cpp ...
"""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_types_strict  # noqa: E402

TREE = game_types_strict.TREE
CWD = game_types_strict.CWD
GAME = os.path.join(TREE, 'Quake', 'game')
ACC = {'game::Ent': '.ofs ()', 'game::Str': '.id ()', 'game::Fn': '.num ()'}
DIAG = re.compile(r'^(.*?)\((\d+),(\d+)\):?((?:\{\d+:\d+-\d+:\d+\})*):? error: (.*)$')
RANGE = re.compile(r'\{(\d+):(\d+)-(\d+):(\d+)\}')
TYPED = re.compile(r"'(?:const )?(game::(?:Ent|Str|Fn))'")


def member_types(name, struct):
    out = {}
    for l in open(os.path.join(GAME, name), encoding='latin1'):
        g = re.match(r'\t(game::Str|game::Ent|game::Fn|game::PrefHandle|float|int|glm::vec3) (\w+)[;\[]', l)
        if g:
            out[g.group(2)] = g.group(1)
    return out


FIELDS = member_types('game_fields.h', 'qfields')
GLOBALS = member_types('game_globals.h', 'qglobals')


def compile_errors(path):
    cmd = game_types_strict.clang_cmd(path) + ['/DQVR_GAME_TYPES_STRICT', '/clang:-fdiagnostics-print-source-range-info',
                                           path]
    r = subprocess.run(cmd, cwd=CWD, capture_output=True, text=True, errors='replace')
    out = []
    base = os.path.normcase(os.path.abspath(path))
    for l in (r.stdout + r.stderr).split('\n'):
        m = DIAG.match(l.strip())
        if not m:
            continue
        if os.path.normcase(os.path.abspath(os.path.join(CWD, m.group(1)))) != base:
            out.append((None, 0, 0, [], m.group(5)))
            continue
        ranges = [tuple(int(x) for x in g) for g in RANGE.findall(m.group(4))]
        out.append((m.group(1), int(m.group(2)), int(m.group(3)), ranges, m.group(5)))
    return out


class Text:
    def __init__(self, s):
        self.s = s
        self.starts = [0]
        for i, c in enumerate(s):
            if c == '\n':
                self.starts.append(i + 1)

    def pos(self, line, col):
        return self.starts[line - 1] + col - 1


def simple(expr):
    """an expression a member call can follow without parentheses (a postfix chain)"""
    e = expr.strip()
    # each bracketed group collapsed to (), then a name followed by calls, subscripts and member accesses
    out = []
    i = 0
    while i < len(e):
        if e[i] in '([':
            c = close_of(e, i)
            if c < 0:
                return False
            out.append('()')
            i = c + 1
        else:
            out.append(e[i])
            i += 1
    flat = re.sub(r'\s+(?=\()', '', ''.join(out))
    return bool(re.match(r'^(?:[A-Za-z_][\w:]*|\(\))(?:\(\)|->\w+|\.\w+)*$', flat))


def close_of(s, i):
    depth = 0
    for j in range(i, len(s)):
        if s[j] in '([{':
            depth += 1
        elif s[j] in ')]}':
            depth -= 1
            if depth == 0:
                return j
    return -1


def token_end(s, p):
    """the end (exclusive) of the token starting at p (clang's range ends at the last token's start)"""
    if p < len(s) and (s[p].isalnum() or s[p] == '_'):
        while p < len(s) and (s[p].isalnum() or s[p] == '_'):
            p += 1
        return p
    if p < len(s) and s[p] == '"':
        q = p + 1
        while q < len(s) and s[q] != '"':
            q += 2 if s[q] == '\\' else 1
        return q + 1
    return p + 1


def span(t, r):
    # (clang's printed range: the first column and one past the last)
    return t.pos(r[0], r[1]), t.pos(r[2], r[3])


def acc_edit(t, r, typ):
    a, b = span(t, r)
    e = t.s[a:b]
    if '\n' in e or not e.strip() or re.match(r'(QSET|QCPP_|QCALL|QRET|QBUILTIN|PROG_TO_EDICT)\w*\s*\(', e):
        return None  # (a macro's expansion: the error is inside its arguments)
    if simple(e):
        return (a, b, e + ACC[typ])
    return (a, b, '(' + e + ')' + ACC[typ])


def operand_edit(t, p, side, typ):
    """a comparison inside a macro's arguments (`float (w != G->world)` in a QBUILTIN): clang's ranges are the
    expansion's, its location the operator; the operand is the text from the operator back to the enclosing `(` / `,`
    (side 0) or on to the next `)` / `,` at the same depth (side 1)"""
    op = re.match(r'(==|!=|<=|>=|<|>)', t.s[p:p + 2])
    if not op:
        return None
    if side == 0:
        depth = 0
        a = p
        while a > 0:
            c = t.s[a - 1]
            if c in ')]':
                depth += 1
            elif c in '([':
                if depth == 0:
                    break
                depth -= 1
            elif c in ',;\n' and depth == 0:
                break
            a -= 1
        b = p
    else:
        a = p + len(op.group(1))
        depth = 0
        b = a
        while b < len(t.s):
            c = t.s[b]
            if c in '([':
                depth += 1
            elif c in ')]':
                if depth == 0:
                    break
                depth -= 1
            elif c in ',;\n' and depth == 0:
                break
            b += 1
    e = t.s[a:b]
    lead = len(e) - len(e.lstrip())
    trail = len(e) - len(e.rstrip())
    a, b = a + lead, b - trail
    e = t.s[a:b]
    if not e or not simple(e) or re.search(r'[?&|]', e):
        return None
    return (a, b, e + ACC[typ])


def ctor_name(text, typ):
    short = typ.split('::')[1]
    return short if re.search(r'^\s*using game::%s;' % short, text, re.M) else typ


def wrap_edit(t, a, b, typ):
    e = t.s[a:b]
    if '\n' in e or not e.strip():
        return None
    return (a, b, '%s (%s)' % (ctor_name(t.s, typ), e.strip()))


def lhs_type(e):
    e = e.strip()
    m = re.match(r'^G->(\w+)$', e)
    if m:
        return GLOBALS.get(m.group(1))
    m = re.search(r'->(\w+)$', e)
    if m:
        return FIELDS.get(m.group(1))
    return None


def plan(t, errs):
    edits = []
    left = []
    for f, line, col, ranges, msg in errs:
        if f is None:
            left.append((line, msg))
            continue
        typs = TYPED.findall(msg)
        ed = None
        if msg.startswith('no matching function for call to \'QF\''):
            p = t.pos(line, col)
            q = t.s.find('(', p)
            c = close_of(t.s, q)
            if t.s[p:p + 2] == 'QF' and q > 0 and c > 0 and '\n' not in t.s[p:c]:
                arg = t.s[q + 1:c].strip()
                ed = (p, c + 1, (arg if simple(arg) else '(' + arg + ')') + '.bits ()')
        elif msg.startswith('no matching function for call to \'PR_GetString\''):
            p = t.pos(line, col)
            q = t.s.find('(', p)
            c = close_of(t.s, q)
            arg = t.s[q + 1:c].strip() if q > 0 and c > 0 else ''
            if t.s.startswith('PR_GetString', p) and arg and '\n' not in arg:
                ed = (p, c + 1, (arg if simple(arg) else '(' + arg + ')') + '.c_str ()')
        elif msg.startswith('no matching member function for call to \'set\''):
            p = t.pos(line, col)
            q = t.s.find('(', p)
            c = close_of(t.s, q)
            m = re.match(r'\(\s*&qfields::(\w+),\s*', t.s[q:c])
            typ = FIELDS.get(m.group(1)) if m else None
            if typ in ACC and '\n' not in t.s[q:c]:
                ed = wrap_edit(t, q + m.end(), c, typ)
        elif msg.startswith("no viable overloaded '='") and len(ranges) >= 2:
            la, lb = span(t, ranges[0])
            typ = lhs_type(t.s[la:lb])
            if typ in ACC:
                a, b = span(t, ranges[1])
                ed = wrap_edit(t, a, b, typ)
        elif typs and (msg.startswith('no viable conversion from') or msg.startswith('assigning to')
                       or msg.startswith('invalid argument type') or 'contextually convertible' in msg):
            r = ranges[-1] if ranges else None
            inmacro = msg.startswith('no viable conversion from') and r and (r[0], r[1]) != (line, col)
            if r and not inmacro:
                a, b = span(t, r)
                pre = t.s[t.s.rfind('\n', 0, a) + 1:a]
                d = re.search(r'\bint\s+$', pre)
                if d and re.match(r'\w+$', t.s[a:b]):
                    # a declaration `const int x = <typed>`: x takes the type (the range is its name)
                    p = a - len(pre) + d.start()
                    ed = (p, p + 3, typs[0])
                else:
                    ed = acc_edit(t, r, typs[0])
            if not ed and msg.startswith('no viable conversion from'):
                # inside a macro's arguments (QSETV (o, qc::f (G->self))): the range is the expansion's, the location
                # the argument's own; the expression is the postfix chain starting there
                p = t.pos(line, col)
                pre = t.s[t.s.rfind('\n', 0, p) + 1:p]
                d = re.search(r'\bint\s+$', pre)
                m = re.match(r'[A-Za-z_]\w*(?:\s*\((?:[^()]|\([^()]*\))*\)|->\w+|\.\w+)*', t.s[p:p + 200])
                if d and re.match(r'\w+\s*=', t.s[p:p + 80]):
                    # a declaration `const int x = <typed>` (the location is x): x takes the type
                    q = p - len(pre) + d.start()
                    ed = (q, q + 3, typs[0])
                elif m and simple(m.group(0)) and not m.group(0).startswith(('QSET', 'QCPP_', 'QCALL', 'QBUILTIN', 'PROG_TO_EDICT')):
                    ed = (p, p + m.end(), m.group(0) + ACC[typs[0]])
        elif msg.startswith('invalid operands to binary expression') and len(ranges) >= 2:
            m = re.match(r"invalid operands to binary expression \('([^']*)'(?: \(aka '[^']*'\))? and '([^']*)'", msg)
            if m:
                for side, ty in ((0, m.group(1)), (1, m.group(2))):
                    ty = ty.replace('const ', '')
                    if ty in ACC:
                        ed = acc_edit(t, ranges[side], ty)
                        if not ed:
                            ed = operand_edit(t, t.pos(line, col), side, ty)
                        break
        if ed:
            edits.append(ed)
        else:
            left.append((line, msg))
    # innermost first, no overlaps; the rest waits for the next pass
    edits.sort(key=lambda e: (e[1] - e[0], e[0]))
    chosen = []
    for e in edits:
        if all(e[1] <= c[0] or e[0] >= c[1] for c in chosen):
            chosen.append(e)
    return chosen, left


def convert(path, dry):
    total = 0
    left = []
    for _ in range(8):
        errs = compile_errors(path)
        if not errs:
            break
        with open(path, encoding='latin-1', newline='') as fh:
            t = Text(fh.read())
        edits, left = plan(t, errs)
        # an edit that already ends in its named form did not take (an error inside a macro's arguments: clang's
        # range is the expansion's): left by hand
        edits = [e for e in edits if not t.s[e[0]:e[1]].rstrip().endswith(('.ofs ()', '.id ()', '.num ()', '.bits ()'))]
        if not edits:
            break
        s = t.s
        for a, b, rep in sorted(edits, key=lambda e: -e[0]):
            s = s[:a] + rep + s[b:]
        total += len(edits)
        if dry:
            break
        with open(path, 'w', encoding='latin-1', newline='') as fh:
            fh.write(s)
    else:
        errs = compile_errors(path)
    rest = compile_errors(path) if not dry else []
    return total, rest


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    dry = '--dry' in sys.argv
    jobs = max(1, (os.cpu_count() or 8) // 2)
    grand = 0
    game_types_strict.commands()  # (made once, before the threads ask)
    import concurrent.futures
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        results = list(ex.map(lambda f: convert(os.path.join(TREE, f), dry), args))
    for f, (n, rest) in zip(args, results):
        grand += n
        print('%s: %d made explicit, %d left%s' % (f, n, len(rest), '' if not rest else ' (by hand)'))
        for _, line, col, _, msg in rest[:12]:
            print('   %d:%d %s' % (line, col, msg[:150]))
    print('game_types_explicit: %d conversions made explicit in %d files' % (grand, len(args)))


if __name__ == '__main__':
    main()
