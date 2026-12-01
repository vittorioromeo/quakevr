"""game_returns.py -- type the qc:: functions' int return values that are entities, strings or functions (GAME_CPP_IDIOMS.md
step 6, "the typed returns"): `int SelectSpawnPoint ()` -> `Ent SelectSpawnPoint ()`. game_params.py's shape, for returns.

The type is the QuakeC source's (git `ed5a18af4^`, game_params.qc_sources): `entity() SelectSpawnPoint =` /
`entity SelectSpawnPoint() =` -> Ent, string -> Str, a function type -> Fn. A function QuakeC doesn't have (written in
C++ since), a name with two different QuakeC return types, or a QuakeC float/vector/void return keeps its type.

What it rewrites, each a bit-preserving named form (game_types.h: Ent / Str / Fn are the VM's int):
  1. the declaration in decls/*.h and the definition's return type;
  2. each `return <e>;` in the definition: `x.ofs ()` (`.id ()`, `.num ()`) -> `x` (the typed value the int was read
     from), anything else -> `Ent (<e>)` (the int it was);
  3. every `Ent (qc::f (...))` (the copy game_params made of an int return) -> `qc::f (...)`;
then the files are compiled alone and every use of a call where an int is wanted gets its named form by
game_types_explicit.py's plan (`qc::f ().ofs ()`, the int it was), `game_params.py --fix`.

    python Misc/quakevr/game_returns.py --plan [--only name,name]     the returns it would type, counts
    python Misc/quakevr/game_returns.py --apply [--only ...] [--files a.cpp,...]
       (--files: only the functions defined in those files: a batch; the touched .cpp files go to
        scratch/game_returns_touched.txt for game_params.py --fix)
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_params as gp  # noqa: E402

TREE = gp.TREE
KIND = {'entity': 'game::Ent', 'string': 'game::Str'}

TYPE = r'(?:void|float|entity|string|vector|int|integer|__variant|\.\w+)'
# old style: entity(float a) name =   ; a function-typed return: void()(float a) name (rare)
OLD = re.compile(r'(?<![\w.])(' + TYPE + r'(?:\s*\(\s*\))?)\s*\(((?:[^()]|\([^()]*\))*)\)\s*([A-Za-z_]\w*)\s*(?=[=;{:\[])')
# C style: entity name(float a) =|{|;
NEW = re.compile(r'(?<![\w.])(' + TYPE + r'(?:\s*\(\s*\))?)\s+([A-Za-z_]\w*)\s*\(((?:[^()]|\([^()]*\))*)\)\s*(?=[={;:])')


def ret_kind(t):
    t = t.strip()
    if '(' in t:
        return 'game::Fn'
    return KIND.get(t, 'other')


def qc_returns():
    """{lowercased name: kind} (None for a name QuakeC declares with two different return kinds)"""
    out = {}
    for name, text in gp.qc_sources():
        s = gp.strip_comments(text)
        found = [(m.group(3), m.group(1)) for m in OLD.finditer(s)] + [(m.group(2), m.group(1)) for m in NEW.finditer(s)]
        for fn, rt in found:
            k = ret_kind(rt)
            key = fn.lower()
            if key in out and out[key] != k:
                out[key] = None
            elif key not in out:
                out[key] = k
    return out


def plan(rets, only=None):
    """{name: kind} for every qc:: declaration returning int that QuakeC types"""
    out = {}
    stats = {'int returns': 0, 'typed': 0, 'no qc': 0, 'other': 0}
    for h in gp.decl_headers():
        text = open(h, encoding='latin-1').read()
        for a, b in gp.qc_namespace_spans(text):
            for m in gp.DECL.finditer(text, a, b):
                if m.group('ret') != 'int':
                    continue
                name = m.group('name')
                if only and name not in only:
                    continue
                stats['int returns'] += 1
                k = rets.get(name.lower(), 'missing')
                if k == 'missing' or k is None:
                    stats['no qc'] += 1
                    continue
                if k in gp.ACC:
                    out[name] = k
                    stats['typed'] += 1
                else:
                    stats['other'] += 1
    return out, stats


def rewrite_decl(text, typed):
    n = 0
    for a, b in reversed(gp.qc_namespace_spans(text)):
        seg = text[a:b]

        def rep(m):
            nonlocal n
            name = m.group('name')
            if name not in typed or m.group('ret') != 'int':
                return m.group(0)
            n += 1
            return '%s %s (%s);' % (typed[name], name, m.group('params'))
        text = text[:a] + gp.DECL.sub(rep, seg) + text[b:]
    return text, n


def stmt_end(s, i):
    """the `;` ending the statement that starts at s[i] (brackets, string and char literals skipped)"""
    depth = 0
    j = i
    while j < len(s):
        c = s[j]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if depth < 0:
                return -1
        elif c in '"\'':
            j += 1
            while j < len(s) and s[j] != c:
                j += 2 if s[j] == '\\' else 1
        elif c == ';' and depth == 0:
            return j
        j += 1
    return -1


def typed_ret(text, e, typ):
    x = e.strip()
    acc = gp.ACC[typ]
    if x.endswith(acc):
        inner = x[:-len(acc)].rstrip()
        if gp.simple(inner) or (inner.startswith('(') and gp.close_of(inner, 0) == len(inner) - 1):
            return inner
    m = re.match(r'(?:game::)?(Ent|Str|Fn) \(', x)
    if m and 'game::' + m.group(1) == typ and gp.close_of(x, m.end() - 1) == len(x) - 1:
        return x
    return '%s (%s)' % (gp.short(text, typ), x)


def rewrite_defs(text, typed):
    """the definitions (a column-0 `int name (params)\\n{` whose name is typed): the return type and each `return e;`"""
    n = r = 0
    out = []
    pos = 0
    for m in gp.DEF.finditer(text):
        name = m.group('name')
        if name not in typed or m.group('ret') != 'int' or m.start() < pos:
            continue
        typ = typed[name]
        e = text.find('\n}', m.end())
        if e < 0:
            continue
        body = text[m.end():e]
        nb = []
        p = 0
        for rm in re.finditer(r'\breturn\b', body):
            if rm.start() < p:
                continue
            pre = body[body.rfind('\n', 0, rm.start()) + 1:rm.start()]
            if '//' in pre or '/*' in pre or pre.count('"') % 2 or not re.search(r'(?:^|[;{}]|\belse)\s*$', pre):
                continue  # a comment (the QuakeC line the translation kept), a string, or not a statement's start
            a = rm.end()
            if body[a:a + 1] == ';':
                continue
            b = stmt_end(body, a)
            if b < 0:
                continue
            new = typed_ret(text, body[a:b], typ)
            nb.append(body[p:a] + ' ' + new)
            p = b
            r += 1
        nb.append(body[p:])
        out.append(text[pos:m.start()])
        out.append('%s %s (%s)\n{' % (gp.short(text, typ), name, m.group('params')))
        out.append(''.join(nb))
        pos = e
        n += 1
    out.append(text[pos:])
    return ''.join(out), n, r


def unwrap_calls(text, typed):
    """`Ent (qc::f (...))` -> `qc::f (...)` for a typed f returning that type"""
    n = 0
    out = []
    pos = 0
    for m in re.finditer(r'\b(?:game::)?(Ent|Str|Fn) \(\s*qc::(\w+)\s*\(', text):
        if m.start() < pos or typed.get(m.group(2)) != 'game::' + m.group(1):
            continue
        a = text.index('(', m.start())
        b = gp.close_of(text, a)
        c = gp.close_of(text, m.end() - 1)
        if b < 0 or c < 0 or text[c + 1:b].strip():
            continue
        out.append(text[pos:m.start()])
        out.append(text[a + 1:b].strip())
        pos = b + 1
        n += 1
    out.append(text[pos:])
    return ''.join(out), n


def main():
    argv = sys.argv[1:]
    only = None
    if '--only' in argv:
        only = set(argv[argv.index('--only') + 1].split(','))
    rets = qc_returns()
    typed, stats = plan(rets, only)
    kinds = {}
    for t in typed.values():
        kinds[t] = kinds.get(t, 0) + 1
    print('game_returns: %d QuakeC names; %s; by type %s' % (len(rets), stats, kinds))
    if '--plan' in argv:
        if '--list' in argv:
            for k in sorted(typed):
                print('  %s %s' % (typed[k], k))
        return
    if '--apply' not in argv:
        return
    if '--files' in argv:
        names = set()
        for f in argv[argv.index('--files') + 1].split(','):
            t = open(os.path.join(TREE, f), encoding='latin-1').read()
            for m in gp.DEF.finditer(t):
                if m.group('name') in typed and m.group('ret') == 'int':
                    names.add(m.group('name'))
        typed = {k: v for k, v in typed.items() if k in names}
    nd = nf = nr = nu = 0
    touched = []
    for h in gp.decl_headers():
        t = open(h, encoding='latin-1', newline='').read()
        t2, k = rewrite_decl(t, typed)
        if k:
            open(h, 'w', encoding='latin-1', newline='').write(t2)
            nd += k
    for f in gp.game_files():
        t = open(f, encoding='latin-1', newline='').read()
        t2, k, r = rewrite_defs(t, typed)
        t2, u = unwrap_calls(t2, typed)
        calls = len(re.findall(r'\bqc::(%s)\s*\(' % '|'.join(map(re.escape, typed)), t2)) if typed else 0
        if t2 != t:
            open(f, 'w', encoding='latin-1', newline='').write(t2)
        if k or u or calls:
            nf += k
            nr += r
            nu += u
            touched.append(os.path.relpath(f, TREE).replace('\\', '/'))
    print('game_returns: %d declarations, %d definitions (%d returns), %d Ent (call) copies dropped, %d files call them'
          % (nd, nf, nr, nu, len(touched)))
    out = os.path.join(TREE, 'scratch', 'game_returns_touched.txt')
    open(out, 'w').write('\n'.join(t for t in touched if t.endswith('.cpp')) + '\n')
    print('game_returns: the touched .cpp files in scratch/game_returns_touched.txt (game_params.py --fix on them)')


if __name__ == '__main__':
    main()
