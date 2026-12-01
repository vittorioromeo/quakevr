"""game_self.py -- GAME_CPP_IDIOMS.md step 7, `self` as a parameter: the scoped swaps, and the call graph's proposal.

--swaps <files|dirs>: QuakeC's `oself = self; self = e; ...; self = oself;` -> `const SelfScope selfScope (e);`
(game_ent.h: self is e until the scope ends, then what it was). A swap is converted only where that is the same writes
at the same points:
  - the save `o = G->self.ofs ();` (or `o = G->self;`) is followed by the swap `G->self = <e>;` (comments between), and
    <e> reads no state but self and locals (a name, `Ent (name)`, `G->x`, `E(..)->field`: no call), so reading it
    before the save is the same value;
  - the restore `G->self = Ent (o);` (`= o;`) is in the same block, and after it the block holds only comments and at
    most `return <name or literal>;` (the destructor runs where the restore did);
  - between the swap and the restore: no `return`, `break`, `continue`, and no `goto` to a label outside them (each
    would leave the scope and run the restore where QuakeC didn't);
  - `o` is used nowhere else (its declaration goes).
Each function is converted at most once per swap; a second swap in a block is `selfScope2`.

--plan <files|dirs>: the call graph's proposal for self as a parameter, bottom-up: a qc:: function that reads self
(`game::self ()`, `G->self`) and never writes it, and whose qc:: callees all are such (or don't use self), is a
candidate; printed with the number of callers (scratch/game_self_plan.txt). A human reviews (a callee that changes
self is the risk).

--apply <files|dirs>: step 7 proper (qcidiom12). The candidates defined in the given files take `Ent self` as their
first parameter: the call graph is --plan's, with every identifier called (`qc::f`, an unqualified `f (`, a `qct::f`
reference) counted as a callee and any `.self =` / `SelfScope` / `&G->self` as a write. A candidate is refused when it
is defined twice (overloads), has not exactly one qc:: declaration, is taken by address (the table's `&qc::f`), names
another `self`, or a call's arguments may change self (a dynamic call, QCPP_CALL or a callee that isn't pure). In the
body the hoist `const Ent self = game::self ();` goes and `G->self` / `game::self ()` read `self`; the declaration
gets `game::Ent`; each `qc::f (` call passes the caller's `self` where the caller has one that is the global's (its
own hoist, no swap, or a converted function), else `game::self ()` (`G->self` in a file without game_ent.h): the
qct:: thunks so read the global, the entry. Then `game_self_unqual.py` gives the unqualified calls (hand-written code)
the global's self, and `game_gview.py` regenerates the views (a file no longer naming G->self).

    python Misc/quakevr/game_self.py --swaps Quake/game/ai.cpp Quake/game/vr_armedgrunt.cpp ...
    python Misc/quakevr/game_self.py --plan Quake/game
    python Misc/quakevr/game_self.py --apply Quake/game
"""
import os
import re
import sys

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))

SAVE = re.compile(r'^([ \t]*)(\w+) = G->self(?:\.ofs \(\))?;\n')
SWAP = re.compile(r'[ \t]*G->self = ([^;\n]+);\n')  # (matched at a line's start: no ^, which pos ignores)
SIMPLE_E = re.compile(r'^(?:\w+|Ent \(\w+\)|G->\w+|E\((?:G->\w+|\w+)\)->\w+|game::other \(\))$')
FUNC = re.compile(r'^[\w:]+(?:\s*\*)? (\w+) \(([^()\n]*)\)\n\{', re.M)


def files_of(args):
    out = []
    for a in args:
        p = os.path.join(TREE, a)
        if os.path.isdir(p):
            for root, _, fs in os.walk(p):
                out += [os.path.join(root, f) for f in fs if f.endswith('.cpp')]
        else:
            out.append(p)
    return sorted(out)


def code_only(s):
    """s with comments and string/char literals blanked (same length: offsets stay)"""
    out = list(s)
    i = 0
    n = len(s)
    while i < n:
        c = s[i]
        if s.startswith('//', i):
            j = s.find('\n', i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = ' '
            i = j
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != '\n':
                    out[k] = ' '
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == '\\' else 1
            for k in range(i + 1, min(j, n)):
                out[k] = ' '
            i = j + 1
        else:
            i += 1
    return ''.join(out)


def bodies(text):
    """(name, body start, body end) of each column-0 function: the body is text[start:end], `{` .. the `}` line"""
    for m in FUNC.finditer(text):
        e = text.find('\n}\n', m.end())
        if e < 0:
            continue
        yield m.group(1), m.end() - 1, e + 2


def block_end(code, i):
    """the offset of the `}` closing the block that contains code[i] (or -1)"""
    depth = 0
    j = i
    while j < len(code):
        c = code[j]
        if c == '{':
            depth += 1
        elif c == '}':
            if depth == 0:
                return j
            depth -= 1
        j += 1
    return -1


def convert_body(body):
    """the body with its provable swaps converted; (body, count, refusals {reason: n})"""
    n = 0
    refused = {}
    names = 0
    pos = 0
    while True:
        code = code_only(body)
        found = None
        for m in re.finditer(r'^[ \t]*(\w+) = G->self(?:\.ofs \(\))?;\n', code[pos:], re.M):
            found = m
            break
        if not found:
            break
        a = pos + found.start()
        save_end = pos + found.end()
        o = found.group(1)
        pos = save_end

        def refuse(why):
            refused[why] = refused.get(why, 0) + 1
        # the swap: the next code line
        k = save_end
        while True:
            line_end = code.find('\n', k)
            if line_end < 0 or code[k:line_end].strip():
                break
            k = line_end + 1
        sm = SWAP.match(code, k)
        if not sm:
            refuse('no swap after the save')
            continue
        e = body[sm.start(1):sm.end(1)].strip()
        if not SIMPLE_E.match(e):
            refuse('swap value not simple')
            continue
        swap_end = sm.end()
        # the restore in the same block
        close = block_end(code, swap_end)
        if close < 0:
            refuse('no block end')
            continue
        rest = code[swap_end:close]
        rm = None
        for r in re.finditer(r'^[ \t]*G->self = (?:Ent \(%s\)|%s);\n' % (o, o), rest, re.M):
            rm = r
        if not rm:
            refuse('no restore in the block')
            continue
        # the restore at the swap's depth
        depth = 0
        ok = True
        for c in rest[:rm.start()]:
            depth += 1 if c == '{' else -1 if c == '}' else 0
            if depth < 0:
                ok = False
                break
        if not ok or depth != 0:
            refuse('restore at another depth')
            continue
        after = rest[rm.end():]
        # statements after the restore: the swap gets its own block, `{ const SelfScope s (e); ... }`
        own_block = bool(after.strip()) and not re.match(r'^\s*return(?:\s+(?:\w+|-?[\d.]+f?))?;\s*$', after)
        region = rest[:rm.start()]
        if re.search(r'\b(?:return|break|continue)\b', region):
            refuse('leaves the region early')
            continue
        labels_in = set(re.findall(r'^(\w+):\s*$', region, re.M))
        if any(g not in labels_in for g in re.findall(r'\bgoto (\w+);', region)):
            refuse('goto out of the region')
            continue
        outside = code[:a] + code[swap_end + rm.end():]
        if any(re.search(r'\bgoto %s;' % l, outside) for l in labels_in):
            refuse('goto into the region')
            continue
        # o used only by the save, the restore and its declaration
        uses = len(re.findall(r'\b%s\b' % o, code))
        decl = re.search(r'^[ \t]*(?:int|Ent|game::Ent) ([\w, ]*\b%s\b[\w, ]*);\n' % o, code, re.M)
        if not decl or uses != 3:
            refuse('the saved name used elsewhere')
            continue
        names += 1
        var = 'selfScope' if names == 1 else 'selfScope%d' % names
        # (`s (Ent (x))` would declare a function, the vexing parse: braces then)
        decl = '%s{%s}' % (var, e) if e.startswith('Ent (') else '%s (%s)' % (var, e)
        indent = found.group(0)[:len(found.group(0)) - len(found.group(0).lstrip(' \t'))]
        r0 = swap_end + rm.start()
        r1 = swap_end + rm.end()
        if own_block:
            inner = ''.join(('\t' + l if l.strip() else l) for l in body[swap_end:r0].splitlines(True))
            new = (body[:a] + body[save_end:k] + '%s{\n%s\tconst SelfScope %s;\n' % (indent, indent, decl) + inner
                   + '%s}\n' % indent + body[r1:])
        else:
            new = (body[:a] + body[save_end:k] + '%sconst SelfScope %s;\n' % (indent, decl)
                   + body[swap_end:r0] + body[r1:])
        # the declaration: o dropped from its list
        d = re.search(r'^([ \t]*)(int|Ent|game::Ent) ([\w, ]*\b%s\b[\w, ]*);\n' % o, new, re.M)
        rest_names = [x.strip() for x in d.group(3).split(',') if x.strip() != o]
        rep = '%s%s %s;\n' % (d.group(1), d.group(2), ', '.join(rest_names)) if rest_names else ''
        body = new[:d.start()] + rep + new[d.end():]
        n += 1
        pos = 0
    return body, n, refused


def swaps(paths):
    total = 0
    refused = {}
    files = 0
    for p in paths:
        text = open(p, encoding='latin-1', newline='').read()
        out = []
        last = 0
        cnt = 0
        for name, a, b in bodies(text):
            body = text[a:b]
            if 'G->self = ' not in body:
                continue
            nb, k, rf = convert_body(body)
            for r, v in rf.items():
                refused[r] = refused.get(r, 0) + v
            if k:
                out.append(text[last:a])
                out.append(nb)
                last = b
                cnt += k
        if cnt:
            out.append(text[last:])
            open(p, 'w', encoding='latin-1', newline='').write(''.join(out))
            total += cnt
            files += 1
    print('game_self --swaps: %d swaps scoped in %d files; refused %s' % (total, files, refused))


def tidy(paths):
    """--tidy: in a function --apply gave `Ent self` (scratch/game_self_applied.txt), the reads of the global that a
    later round's calls passed (`qc::f (game::self ())`) read the parameter: it is the global throughout (pure)"""
    names = set(open(os.path.join(TREE, 'scratch', 'game_self_applied.txt')).read().split())
    total = 0
    for p in paths:
        text = open(p, encoding='latin-1', newline='').read()
        edits = []
        for ra, rb in regions(text, 'qc'):
            for m in FUNC.finditer(text, ra, rb):
                if m.group(1) not in names or not re.match(r'(?:game::)?Ent self\b', m.group(2)):
                    continue
                e = text.find('\n}\n', m.end())
                if e < 0:
                    continue
                a = m.end() - 1
                code = code_only(text[a:e + 2])
                if SELF_WRITE.search(code):
                    continue
                for r in re.finditer(r'\bgame::self \(\)|\bG->self\b', code):
                    edits.append((a + r.start(), r.end() - r.start()))
        if edits:
            for off, ln in sorted(edits, reverse=True):
                text = text[:off] + 'self' + text[off + ln:]
            open(p, 'w', encoding='latin-1', newline='').write(text)
            total += len(edits)
    print('game_self --tidy: %d reads of the global now read the self parameter' % total)


def plan(paths):
    funcs = {}
    for p in paths:
        text = open(p, encoding='latin-1').read()
        if 'namespace qc' not in text:
            continue
        thunks = text.find('\nnamespace qct\n')
        for name, a, b in bodies(text):
            if 0 <= thunks < a:
                break  # (the thunks, qct::, have the same names)
            code = code_only(text[a:b])
            reads = bool(re.search(r'\bgame::self \(\)|\bG->self\b|\bself\b', code))
            writes = bool(re.search(r'\bG->self = |SelfScope', code))
            callees = set(re.findall(r'\bqc::(\w+)\s*\(', code))
            dyn = bool(re.search(r'\bQCALLD?\b|\bgame::call \(|qcpp_calld', code))
            funcs[name] = (reads, writes, callees, dyn, os.path.relpath(p, TREE))
    callers = {}
    for f, (_, _, cs, _, _) in funcs.items():
        for c in cs:
            callers[c] = callers.get(c, 0) + 1
    # bottom-up: a function is "pure in self" when it doesn't write self, makes no dynamic call, and its callees are
    # pure in self (unknown callees -- builtins, C++ helpers -- are taken as not touching self)
    pure = {f for f, v in funcs.items() if not v[1] and not v[3]}
    changed = True
    while changed:
        changed = False
        for f in list(pure):
            if any(c in funcs and c not in pure for c in funcs[f][2]):
                pure.discard(f)
                changed = True
    cand = sorted((f for f in pure if funcs[f][0]), key=lambda f: (-callers.get(f, 0), f))
    out = os.path.join(TREE, 'scratch', 'game_self_plan.txt')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'w') as fo:
        for f in cand:
            fo.write('%s %d %s\n' % (f, callers.get(f, 0), funcs[f][4]))
    print('game_self --plan: %d functions, %d pure in self (no write, no dynamic call, callees pure), %d of them read '
          'self: candidates in scratch/game_self_plan.txt' % (len(funcs), len(pure), len(cand)))


HOIST = re.compile(r'^[ \t]*const (?:game::)?Ent self = game::self \(\);[ \t]*\n', re.M)
SELF_WRITE = re.compile(r'(?:->|\.)self\s*=(?!=)|SelfScope|&\s*G->self\b')
DYN = re.compile(r'\bQCALLD?\b|\bgame::call \(|qcpp_calld')
CALLEE = re.compile(r'(?<![\w.>:])(?:qc::|qct::)?(\w+)\s*\(')
SELF_DECL = re.compile(r'\b(?:game::)?(?:Ent|int|float|auto)\s+self\b')


def regions(text, ns):
    """[(start, end)] of each `namespace <ns>` block at column 0"""
    out = []
    for m in re.finditer(r'^namespace %s\n\{' % ns, text, re.M):
        e = text.find('\n} // namespace %s' % ns, m.end())
        if e < 0:
            e = len(text)
        out.append((m.end(), e))
    return out


def arg_end(code, i):
    """code[i] is `(`: the offset of its matching `)`"""
    depth = 0
    for j in range(i, len(code)):
        if code[j] == '(':
            depth += 1
        elif code[j] == ')':
            depth -= 1
            if depth == 0:
                return j
    return -1


def game_files(ext):
    out = []
    for root, _, fs in os.walk(os.path.join(TREE, 'Quake', 'game')):
        out += [os.path.join(root, f) for f in fs if f.endswith(ext)]
    return sorted(out)


def apply(only):
    """step 7 proper: the candidates defined in `only` (files) take `Ent self` as their first parameter"""
    texts = {p: open(p, encoding='latin-1', newline='').read() for p in game_files('.cpp') + game_files('.h')}
    funcs = {}   # name -> [(path, header match start, params, body a, body b)]
    info = {}    # name -> (reads, writes, callees, dyn, other self decl)
    for p, text in texts.items():
        if not p.endswith('.cpp'):
            continue
        for ra, rb in regions(text, 'qc'):
            for m in FUNC.finditer(text, ra, rb):
                e = text.find('\n}\n', m.end())
                if e < 0 or e > rb:
                    continue
                a, b = m.end() - 1, e + 2
                name = m.group(1)
                code = code_only(text[a:b])
                hoists = len(HOIST.findall(code))
                reads = bool(re.search(r'\bgame::self \(\)|\bG->self\b', code))
                writes = bool(SELF_WRITE.search(code))
                callees = set(CALLEE.findall(code)) | set(re.findall(r'\bqct::(\w+)', code))
                dyn = bool(DYN.search(code))
                decl = len(SELF_DECL.findall(code)) - hoists > 0 or re.search(r'\bself\b', m.group(2))
                funcs.setdefault(name, []).append((p, m.start(), m.group(2), a, b))
                old = info.get(name)
                if old:  # (an overload: the union, refused below anyway)
                    info[name] = (old[0] or reads, old[1] or writes, old[2] | callees, old[3] or dyn, True)
                else:
                    info[name] = (reads, writes, callees, dyn, bool(decl))
    decls = {}   # name -> [(path, match)]
    for p, text in texts.items():
        if not p.endswith('.h'):
            continue
        for ra, rb in regions(text, 'qc'):
            for m in re.finditer(r'^[ \t]*[\w:]+(?:\s*\*)? (\w+) \(([^()\n]*)\);', text[ra:rb], re.M):
                decls.setdefault(m.group(1), []).append((p, ra + m.start(2), m.group(2)))
    pointers = set()
    for text in texts.values():
        # (the table's `&qc::f`, QVR_TEST_FN's bare `qc::f`: any reference that isn't a call)
        pointers |= set(re.findall(r'\bqc::(\w+)\b(?!\s*\()', text))
    pure = {f for f, v in info.items() if not v[1] and not v[3]}
    changed = True
    while changed:
        changed = False
        for f in list(pure):
            if any(c in info and c not in pure for c in info[f][2]):
                pure.discard(f)
                changed = True
    onlyset = {os.path.normcase(os.path.abspath(o)) for o in only}
    refused = {}

    def refuse(why):
        refused[why] = refused.get(why, 0) + 1
    cand = set()
    for f in pure:
        defs = funcs[f]
        if not info[f][0]:
            continue
        if os.path.normcase(defs[0][0]) not in onlyset:
            continue
        if len(defs) != 1:
            refuse('defined twice')
        elif len(decls.get(f, [])) != 1:
            refuse('not one qc:: declaration')
        elif f in pointers:
            refuse('taken by address')
        elif info[f][4]:
            refuse('another self in scope')
        else:
            cand.add(f)
    # the call sites, and the refusals by argument
    codes = {}
    sites = []   # (path, `(` offset, ')' offset, callee)
    for p, text in texts.items():
        code = codes[p] = code_only(text)
        for m in re.finditer(r'\bqc::(\w+)\s*\(', code):
            if m.group(1) in cand:
                i = m.end() - 1
                j = arg_end(code, i)
                sites.append((p, i, j, m.group(1)))
    bad = set()
    for p, i, j, f in sites:
        args = codes[p][i + 1:j]
        if DYN.search(args) or 'QCPP_CALL' in args or any(c in info and c not in pure for c in CALLEE.findall(args)):
            bad.add(f)
    for f in bad:
        refuse('an argument may change self')
    cand -= bad
    # the edits: (offset, length, text) per file
    edits = {}

    def edit(p, off, ln, s):
        edits.setdefault(p, []).append((off, ln, s))
    for f in cand:
        p, hs, params, a, b = funcs[f][0]
        text = texts[p]
        po = text.index('(', hs)
        edit(p, po + 1, 0, ('Ent self' if 'using game::Ent;' in text else 'game::Ent self') + (', ' if params.strip() else ''))
        code = code_only(text[a:b])
        hm = HOIST.search(code)
        if hm:
            edit(p, a + hm.start(), hm.end() - hm.start(), '')
        for m in re.finditer(r'\bgame::self \(\)|\bG->self\b', code):
            if hm and hm.start() <= m.start() < hm.end():
                continue
            edit(p, a + m.start(), m.end() - m.start(), 'self')
        dp, do, dparams = decls[f][0]
        edit(dp, do, 0, 'game::Ent' + (', ' if dparams.strip() else ''))
    # a caller passes its own self where it has one that is the global's (hoisted or a parameter, no swap)
    selfok = {}
    for p, text in texts.items():
        if p.endswith('.cpp'):
            spans = []
            code = codes[p]
            for m in FUNC.finditer(text):
                e = text.find('\n}\n', m.end())
                if e < 0:
                    continue
                body = code[m.end() - 1:e + 2]
                ok = m.group(1) in cand and any(x[0] == p and x[1] == m.start() for x in funcs.get(m.group(1), []))
                ok = ok or (bool(HOIST.search(body)) and not SELF_WRITE.search(body))
                spans.append((m.end() - 1, e + 2, ok))
            selfok[p] = spans
    calls = 0
    for p, i, j, f in sites:
        if f not in cand:
            continue
        # a call that already passes one argument more than the definition takes passes self (a merge of a file
        # converted on one side and taken from the other: rerun --apply after taking it)
        nparams = 0 if not funcs[f][0][2].strip() else funcs[f][0][2].count(',') + 1
        depth = 0
        nargs = 0 if not codes[p][i + 1:j].strip() else 1
        for ch in codes[p][i + 1:j]:
            depth += ch in '([{'
            depth -= ch in ')]}'
            nargs += ch == ',' and depth == 0
        if nargs == nparams + 1:
            continue
        ok = any(a <= i < b and k for a, b, k in selfok.get(p, []))
        arg = 'self' if ok else ('game::self ()' if 'game_ent.h' in texts[p] else 'G->self')
        empty = not codes[p][i + 1:j].strip()
        edit(p, i + 1, 0, arg + ('' if empty else ', '))
        calls += 1
    for p, es in edits.items():
        text = texts[p]
        for off, ln, s in sorted(es, key=lambda x: (-x[0], -x[1])):
            text = text[:off] + s + text[off + ln:]
        open(p, 'w', encoding='latin-1', newline='').write(text)
    print('game_self --apply: %d functions take self (%d calls, %d files); refused %s'
          % (len(cand), calls, len(edits), refused))
    with open(os.path.join(TREE, 'scratch', 'game_self_applied.txt'), 'a') as fo:
        for f in sorted(cand):
            fo.write(f + '\n')


def main():
    argv = sys.argv[1:]
    if not argv:
        print(__doc__)
        return
    paths = files_of([a for a in argv if not a.startswith('--')])
    if '--swaps' in argv:
        swaps(paths)
    elif '--plan' in argv:
        plan(paths)
    elif '--tidy' in argv:
        tidy(paths)
    elif '--apply' in argv:
        apply(paths)


if __name__ == '__main__':
    main()
