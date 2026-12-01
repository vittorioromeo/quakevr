"""game_params.py -- type the qc:: functions' int parameters that are entities, strings or functions (GAME_CPP_IDIOMS.md
step 6, "the untyped parameters"): `float VR_Hit_Discharge (int, int)` -> `(game::Ent, game::Ent)`.

The type of each parameter is the QuakeC source's (the last tree with QC/, git `ed5a18af4^`, read from its archive:
`float(entity xInflictor, entity xAttacker) VR_Hit_Discharge =` and the C-style `void f(entity e) =`): entity -> Ent,
string -> Str, a function type (`void() fn`) -> Fn; a field reference (`.float f`), float, vector, int and a function
QuakeC doesn't have (written in C++ since, or renamed) keep their type. A function whose parameter count differs from
QuakeC's is left whole.

What it rewrites, each a bit-preserving named form (game_types.h: Ent / Str / Fn are the VM's int):
  1. the declaration in decls/*.h and the definition's parameter list;
  2. every `qc::f (...)` call's argument at a typed position: `x.ofs ()` (`.id ()`, `.num ()`) -> `x` (the value the
     int was made from), anything else -> `Ent (x)` (the int it was: a local, the thunk's `I(OFS_PARM0)`);
then the files are compiled alone and the parameter's uses where an int is wanted get their named form by
game_types_explicit.py's plan (`p.ofs ()`), an int stored into the parameter `Ent (v)`.

    python Misc/quakevr/game_params.py --plan [--only name,name]     the parameters it would type, counts
    python Misc/quakevr/game_params.py --apply [--only ...] [--files a.cpp,...]
       (--files: only the functions defined in those files: a batch)
    python Misc/quakevr/game_params.py --fix <files>   the compile-driven naming pass (game_types_explicit) on files
"""
import io
import os
import re
import subprocess
import sys
import tarfile

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAME = os.path.join(TREE, 'Quake', 'game')
QC_REV = 'ed5a18af4^'
TYPEMAP = {'entity': 'game::Ent', 'string': 'game::Str'}
ACC = {'game::Ent': '.ofs ()', 'game::Str': '.id ()', 'game::Fn': '.num ()'}


def qc_sources():
    cache = os.path.join(TREE, 'scratch', 'game_params_qc.tar')
    if not os.path.isfile(cache):
        os.makedirs(os.path.dirname(cache), exist_ok=True)
        subprocess.run(['git', '-C', TREE, 'archive', '-o', cache, QC_REV, 'QC'], check=True)
    with tarfile.open(cache) as tf:
        for m in tf.getmembers():
            if m.name.endswith('.qc'):
                yield m.name, tf.extractfile(m).read().decode('latin-1')


def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    return re.sub(r'//[^\n]*', '', s)


def split_params(p):
    out, depth, cur = [], 0, ''
    for c in p:
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        if c == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    if cur.strip():
        out.append(cur)
    return [x.strip() for x in out]


def param_type(p):
    """a QuakeC parameter's kind: 'game::Ent' / 'game::Str' / 'game::Fn' / 'other' / None (unparsed)"""
    p = re.sub(r'\b(optional|const|__inout|__out|__in|local|var|noref)\b', ' ', p).strip()
    if p == '...' or p.startswith('...'):
        return None
    if p.startswith('.'):
        return 'other'
    if '(' in p:
        return 'game::Fn'  # a function type: void() fn, float(entity e) fn
    m = re.match(r'(\w+)\s+\w+(\s*\[.*\])?$', p)
    if not m:
        m = re.match(r'(\w+)$', p)
        if not m:
            return None
    t = m.group(1)
    if t in TYPEMAP:
        return TYPEMAP[t]
    if t in ('float', 'vector', 'int', 'void', '__variant', 'variant', 'bool', 'integer'):
        return 'other'
    return 'other'


TYPE = r'(?:void|float|entity|string|vector|int|integer|__variant|\.\w+)'
# old style: float(entity a, entity b) name =   (the return may itself be a function type: void()(...) is rare)
OLD = re.compile(r'(?<![\w.])' + TYPE + r'\s*\(((?:[^()]|\([^()]*\))*)\)\s*([A-Za-z_]\w*)\s*(?=[=;{:\[])')
# C style: float name(entity a, entity b) =|{|;
NEW = re.compile(r'(?<![\w.])' + TYPE + r'\s+([A-Za-z_]\w*)\s*\(((?:[^()]|\([^()]*\))*)\)\s*(?=[={;:])')


def qc_signatures():
    sigs = {}
    clash = set()
    for name, text in qc_sources():
        s = strip_comments(text)
        found = [(m.group(2), m.group(1)) for m in OLD.finditer(s)] + [(m.group(1), m.group(2)) for m in NEW.finditer(s)]
        for fn, params in found:
            ps = split_params(params) if params.strip() not in ('', 'void') else []
            kinds = [param_type(re.sub(r'=.*', '', p, flags=re.S)) for p in ps]  # (a default value: `float x = 0`)
            if None in kinds:
                continue
            key = fn.lower()
            if key in sigs and sigs[key] != kinds:
                clash.add(key)
            sigs[key] = kinds
    for k in clash:
        sigs[k] = None  # two different signatures (a prototype and a definition disagreeing): left
    return sigs


DECL = re.compile(r'^(?P<ret>[\w:]+(?:\s*\*)?) (?P<name>\w+) \((?P<params>[^()]*)\);$', re.M)


def decl_headers():
    d = os.path.join(GAME, 'decls')
    return [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith('.h')]


def qc_namespace_spans(text):
    """the [start, end) spans of `namespace qc { ... }` blocks in a decls header"""
    out = []
    for m in re.finditer(r'^namespace qc\n\{\n', text, re.M):
        e = text.find('\n}', m.end())
        out.append((m.end(), e))
    return out


def plan(sigs, only=None):
    """{name: [(index, type)]} for every qc:: declaration with an int parameter QuakeC types"""
    out = {}
    stats = {'int params': 0, 'typed': 0, 'no qc': 0, 'count differs': 0, 'other': 0}
    for h in decl_headers():
        text = open(h, encoding='latin-1').read()
        for a, b in qc_namespace_spans(text):
            for m in DECL.finditer(text, a, b):
                ps = [p.strip() for p in m.group('params').split(',')] if m.group('params').strip() else []
                ints = [i for i, p in enumerate(ps) if p == 'int']
                if not ints:
                    continue
                name = m.group('name')
                if only and name not in only:
                    continue
                stats['int params'] += len(ints)
                k = sigs.get(name.lower(), 'missing')
                if k == 'missing' or k is None:
                    stats['no qc'] += len(ints)
                    continue
                if len(k) != len(ps):
                    stats['count differs'] += len(ints)
                    continue
                ty = [(i, k[i]) for i in ints if k[i] in ACC]
                stats['typed'] += len(ty)
                stats['other'] += len(ints) - len(ty)
                if ty:
                    out[name] = ty
    return out, stats


def game_files():
    out = []
    for root, _, files in os.walk(GAME):
        for f in files:
            if f.endswith(('.cpp', '.h')) and f not in ('game_table.cpp', 'game_defs.cpp', 'game_frames.cpp'):
                out.append(os.path.join(root, f))
    return sorted(out)


def close_of(s, i):
    """the bracket closing s[i] (string and char literals skipped)"""
    depth = 0
    j = i
    while j < len(s):
        c = s[j]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if depth == 0:
                return j
        elif c in '"\'':
            j += 1
            while j < len(s) and s[j] != c:
                j += 2 if s[j] == '\\' else 1
        j += 1
    return -1


def args_of(s, a, b):
    """the argument spans of the call whose parentheses are s[a] .. s[b]"""
    out, depth, start = [], 0, a + 1
    i = a + 1
    while i < b:
        c = s[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        elif c == '"':
            i += 1
            while s[i] != '"':
                i += 2 if s[i] == '\\' else 1
        elif c == "'":
            i += 1
            while s[i] != "'":
                i += 2 if s[i] == '\\' else 1
        elif c == ',' and depth == 0:
            out.append((start, i))
            start = i + 1
        i += 1
    if s[a + 1:b].strip():
        out.append((start, b))
    return out


def short(text, typ):
    n = typ.split('::')[1]
    return n if re.search(r'^\s*using game::%s;' % n, text, re.M) else typ


def simple(e):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import game_types_explicit
    return game_types_explicit.simple(e)


def typed_arg(text, e, typ):
    lead = e[:len(e) - len(e.lstrip())]
    trail = e[len(e.rstrip()):]
    x = e.strip()
    acc = ACC[typ]
    if x.endswith(acc):
        inner = x[:-len(acc)].rstrip()
        if inner.endswith(' ()') or inner.endswith('()'):
            pass
        if simple(inner) or (inner.startswith('(') and close_of(inner, 0) == len(inner) - 1):
            return lead + inner + trail
    return lead + '%s (%s)' % (short(text, typ), x) + trail


def rewrite_calls(text, typed, lines=None):
    """every qc::name ( call of a typed function: its typed arguments named; innermost calls rewritten first
    (lines: also the unqualified calls on those lines, a hand-written file inside namespace qc)"""
    calls = []
    for m in re.finditer(r'\bqc::(\w+)\s*\(', text):
        if m.group(1) in typed:
            calls.append((m.end() - 1, m.group(1)))
    if lines:
        for m in re.finditer(r'(?<![\w:.>])(\w+)\s*\(', text):
            if m.group(1) in typed and text.count('\n', 0, m.start()) + 1 in lines:
                calls.append((m.end() - 1, m.group(1)))
    n = 0
    # outermost last: rewrite from the end so earlier offsets stay valid; nested calls inside an argument are
    # rewritten first because they start later
    for a, name in sorted(calls, key=lambda c: -c[0]):
        b = close_of(text, a)
        if b < 0:
            continue
        spans = args_of(text, a, b)
        for i, typ in sorted(typed[name], key=lambda t: -t[0]):
            if i >= len(spans):
                continue
            x, y = spans[i]
            new = typed_arg(text, text[x:y], typ)
            if new != text[x:y]:
                text = text[:x] + new + text[y:]
                n += 1
    return text, n


def rewrite_decl(text, typed, names):
    n = 0
    for a, b in reversed(qc_namespace_spans(text)):
        seg = text[a:b]

        def rep(m):
            nonlocal n
            name = m.group('name')
            if name not in typed or (names and name not in names):
                return m.group(0)
            ps = [p.strip() for p in m.group('params').split(',')]
            for i, typ in typed[name]:
                if ps[i] == 'int':
                    ps[i] = typ
                    n += 1
            return '%s %s (%s);' % (m.group('ret'), name, ', '.join(ps))
        text = text[:a] + DECL.sub(rep, seg) + text[b:]
    return text, n


DEF = re.compile(r'^(?P<ret>[\w:]+(?:\s*\*)?) (?P<name>\w+) \((?P<params>[^()\n]*)\)\n\{', re.M)


def rewrite_defs(text, typed, names):
    """the definitions inside `namespace qc` (a definition at column 0 whose name is typed)"""
    n = 0
    defined = set()

    def rep(m):
        nonlocal n
        name = m.group('name')
        if name not in typed or (names and name not in names):
            return m.group(0)
        # only a qc:: definition: the thunks have no parameters
        ps = [p.strip() for p in m.group('params').split(',')] if m.group('params').strip() else []
        changed = False
        for i, typ in typed[name]:
            if i < len(ps) and re.match(r'int(?: \w+)?$', ps[i]):
                ps[i] = short(text, typ) + ps[i][3:]
                n += 1
                changed = True
        if changed:
            defined.add(name)
        return '%s %s (%s)\n{' % (m.group('ret'), name, ', '.join(ps))
    text = DEF.sub(rep, text)
    return text, n, defined


FUNC = re.compile(r'^(?:[\w:]+(?:\s*\*)?) (?:\w+) \((?P<params>[^()\n]*)\)\n\{', re.M)
TYPED_NAME = re.compile(r'(?:^|[(,;{]|\bconst)\s*(?:game::)?(Ent|Str|Fn) (\w+)\s*(?=[=;,)])', re.M)


def tidy(text):
    """inside each function, `Ent (x)` where x is already an Ent (a parameter or local the function declares with that
    type, and no other) -> `x`: the copy the call-site rewrite made of a value that was typed already"""
    out = []
    pos = 0
    n = 0
    for m in FUNC.finditer(text):
        if m.start() < pos:
            continue
        a = m.end() - 1
        b = close_of(text, a)
        # the body ends at the first column-0 `}` (a brace in a string or char literal can't fool it)
        e = text.find('\n}', a)
        if e < 0:
            continue
        b = e + 1
        seg = text[m.start():b + 1]
        kinds = {}
        for t in TYPED_NAME.finditer(seg):
            kinds.setdefault(t.group(2), set()).add(t.group(1))
        # an int of the same name declared too (a shadowing block local): left
        for t in re.finditer(r'\b(?:int|float) (\w+)\b', seg):
            kinds.setdefault(t.group(1), set()).add('int')

        def rep(r):
            nonlocal n
            if kinds.get(r.group(2)) == {r.group(1)}:
                n += 1
                return r.group(2)
            return r.group(0)
        new = re.sub(r'\b(?:game::)?(Ent|Str|Fn) \((\w+)\)', rep, seg)

        def rep_bits(r):
            # `Str (QI(E(x)->model.bits ()))`: the typed member's own value, read back through its float bits
            nonlocal n
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
            import game_types_explicit as gte
            if gte.lhs_type(r.group(2)) == 'game::' + r.group(1):
                n += 1
                return r.group(2)
            return r.group(0)
        new = re.sub(r'\b(?:game::)?(Ent|Str|Fn) \(QI\(((?:E\(\w+\)|G|\w+)->\w+)\.bits \(\)\)\)', rep_bits, new)
        # `Ent (G->self)`, `Ent (E(x)->enemy)`: a typed member is its own type already
        new = re.sub(r'\b(?:game::)?(Ent|Str|Fn) \(((?:E\s?\(\w+\)|G|\w+)->\w+)\)', rep_bits, new)
        # `Ent (Ent (x))`
        new = re.sub(r'\b((?:game::)?(?:Ent|Str|Fn)) \(\1 \(((?:[^()]|\([^()]*\))*)\)\)', r'\1 (\2)', new)
        # `Str (QSTR(...))` / `Str (QSTRS(...))`: QSTR is a Str already? (only when game_rt says so: left)
        out.append(text[pos:m.start()])
        out.append(new)
        pos = b + 1
    out.append(text[pos:])
    return ''.join(out), n


def norm(msg):
    """clang names a parameter's type as written (`'Ent' (aka 'game::Ent')`): game_types_explicit reads `game::Ent`"""
    msg = re.sub(r"'(const )?(?:game::)?(Ent|Str|Fn)'(?: \(aka '[^']*'\))?", r"'\1game::\2'", msg)
    return msg


def fix_file(path):
    """compile-driven: each error of the typed parameters gets its named form (game_types_explicit's plan, plus: a
    comparison of a typed value with an already named one, `xTarg == G->hit_targ.ofs ()`, drops the `.ofs ()`; an
    int stored into a typed parameter or local, `xTarg = t0`, is `Ent (t0)`)"""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import game_types_explicit as gte
    total = 0
    for _ in range(10):
        errs = [(f, l, c, r, norm(m)) for f, l, c, r, m in gte.compile_errors(path)]
        if not errs:
            break
        t = gte.Text(open(path, encoding='latin-1', newline='').read())
        pre = []
        rest = []
        for e in errs:
            f, line, col, ranges, msg = e
            ed = None
            m = re.match(r"invalid operands to binary expression \('([^']*)' and '([^']*)'", msg)
            if f and m and len(ranges) >= 2:
                ty = [m.group(1).replace('const ', ''), m.group(2).replace('const ', '')]
                for side in (0, 1):
                    if ty[side] in ACC and ty[1 - side] == 'int':
                        a, b = gte.span(t, ranges[1 - side])
                        x = t.s[a:b]
                        acc = ACC[ty[side]]
                        if x.endswith(acc) and '\n' not in x and gte.simple(x[:-len(acc)].rstrip()):
                            ed = (a, b, x[:-len(acc)].rstrip())
            if f and msg.startswith("no viable overloaded '='") and ranges:
                a, b = gte.span(t, ranges[0])
                lhs = t.s[a:b]
                if re.match(r'\w+$', lhs) and len(ranges) >= 2:
                    d = None
                    for d in re.finditer(r'\b(?:game::)?(Ent|Str|Fn) %s\b' % lhs, t.s[:a]):
                        pass
                    if d:
                        a2, b2 = gte.span(t, ranges[1])
                        x = t.s[a2:b2]
                        acc = ACC['game::' + d.group(1)]
                        if x.endswith(acc) and gte.simple(x[:-len(acc)].rstrip()):
                            ed = (a2, b2, x[:-len(acc)].rstrip())
                        else:
                            ed = gte.wrap_edit(t, a2, b2, 'game::' + d.group(1))
            if ed:
                pre.append(ed)
            else:
                rest.append(e)
        edits, left = gte.plan(t, rest)
        edits = [e for e in edits if not t.s[e[0]:e[1]].rstrip().endswith(('.ofs ()', '.id ()', '.num ()', '.bits ()'))]
        allx = sorted(pre + edits, key=lambda e: (e[1] - e[0], e[0]))
        chosen = []
        for e in allx:
            if all(e[1] <= c[0] or e[0] >= c[1] for c in chosen):
                chosen.append(e)
        if not chosen:
            break
        s = t.s
        for a, b, rep in sorted(chosen, key=lambda e: -e[0]):
            s = s[:a] + rep + s[b:]
        open(path, 'w', encoding='latin-1', newline='').write(s)
        total += len(chosen)
    rest = gte.compile_errors(path)
    return total, rest


def main():
    argv = sys.argv[1:]
    if '--fix' in argv:
        import concurrent.futures
        files = [a for a in argv if not a.startswith('--')]
        if len(files) == 1 and files[0].endswith('.txt'):
            files = [l.strip() for l in open(os.path.join(TREE, files[0])) if l.strip()]
        jobs = max(1, (os.cpu_count() or 8) // 2)
        with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
            results = list(ex.map(lambda f: fix_file(os.path.join(TREE, f)), files))
        grand = 0
        bad = 0
        for f, (n, rest) in zip(files, results):
            grand += n
            if rest:
                bad += 1
                print('%s: %d named, %d left' % (f, n, len(rest)))
                for _, line, col, _, msg in rest[:6]:
                    print('   %d:%d %s' % (line, col, msg[:150]))
        print('game_params --fix: %d forms named in %d files, %d files left with errors' % (grand, len(files), bad))
        return
    if '--tidy' in argv:
        total = 0
        for f in game_files():
            t = open(f, encoding='latin-1', newline='').read()
            t2, k = tidy(t)
            if k:
                open(f, 'w', encoding='latin-1', newline='').write(t2)
                total += k
        print('game_params: %d redundant constructors dropped' % total)
        return
    only = None
    files = None
    if '--only' in argv:
        only = set(argv[argv.index('--only') + 1].split(','))
    if '--files' in argv:
        files = [os.path.normcase(os.path.abspath(os.path.join(TREE, f)))
                 for f in argv[argv.index('--files') + 1].split(',')]
    if '--unqualified' in argv:
        # the calls the compiler refused in hand-written files (`VR_AGMZ_Fire (g.ofs (), pr.ofs ())` inside namespace
        # qc): the typed functions' declarations, read from decls/*.h as they are now
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import game_types_explicit as gte
        now = {}
        for h in decl_headers():
            text = open(h, encoding='latin-1').read()
            for a, b in qc_namespace_spans(text):
                for m in DECL.finditer(text, a, b):
                    ps = [p.strip() for p in m.group('params').split(',')]
                    ty = [(i, p) for i, p in enumerate(ps) if p in ACC]
                    if ty:
                        now[m.group('name')] = ty
        if '--defs' in argv:
            # the definitions whose parameter list still says int where the declaration is typed (an unnamed one)
            tot = 0
            for f in game_files():
                t = open(f, encoding='latin-1', newline='').read()
                t2, k, _ = rewrite_defs(t, now, None)
                if k:
                    open(f, 'w', encoding='latin-1', newline='').write(t2)
                    tot += k
            print('game_params: %d definitions\' parameters typed' % tot)
            return
        for f in [a for a in argv if not a.startswith('--')]:
            p = os.path.join(TREE, f)
            errs = gte.compile_errors(p)
            lines = {l for _, l, _, _, msg in errs if msg.startswith('no matching function for call to')}
            t = open(p, encoding='latin-1', newline='').read()
            t2, n = rewrite_calls(t, now, lines)
            t2 = re.sub(r'\b(?:qc::)?(\w+)\s*\(', lambda m: m.group(0), t2)
            open(p, 'w', encoding='latin-1', newline='').write(t2)
            print(f, n, 'arguments')
        return
    sigs = qc_signatures()
    typed, stats = plan(sigs, only)
    print('game_params: %d QuakeC signatures; %s; %d functions to type' % (len(sigs), stats, len(typed)))
    if '--plan' in argv:
        kinds = {}
        for name, ps in typed.items():
            for _, t in ps:
                kinds[t] = kinds.get(t, 0) + 1
        print('   by type: %s' % kinds)
        return
    if '--apply' not in argv:
        return
    gf = game_files()
    # a batch: only the functions defined in the given files
    names = None
    if files:
        names = set()
        for f in files:
            t = open(f, encoding='latin-1').read()
            for m in DEF.finditer(t):
                if m.group('name') in typed and m.group('params').strip():
                    names.add(m.group('name'))
        typed = {k: v for k, v in typed.items() if k in names}
    nd = nc = nf = 0
    touched = []
    for h in decl_headers():
        t = open(h, encoding='latin-1', newline='').read()
        t2, k = rewrite_decl(t, typed, names)
        if k:
            open(h, 'w', encoding='latin-1', newline='').write(t2)
            nd += k
    for f in gf:
        t = open(f, encoding='latin-1', newline='').read()
        t2, k, _ = rewrite_defs(t, typed, names)
        t2, c = rewrite_calls(t2, typed)
        if k or c:
            open(f, 'w', encoding='latin-1', newline='').write(t2)
            nf += k
            nc += c
            touched.append(os.path.relpath(f, TREE).replace('\\', '/'))
    print('game_params: %d declarations, %d definitions\' parameters, %d call arguments in %d files'
          % (nd, nf, nc, len(touched)))
    out = os.path.join(TREE, 'scratch', 'game_params_touched.txt')
    open(out, 'w').write('\n'.join(t for t in touched if t.endswith('.cpp')) + '\n')
    print('game_params: the touched .cpp files in scratch/game_params_touched.txt (run --fix on them)')


if __name__ == '__main__':
    main()
