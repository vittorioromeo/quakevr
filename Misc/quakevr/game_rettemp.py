"""game_rettemp.py -- GAME_CPP_IDIOMS.md step 9: OFS_RETURN as a function's temporary -> a local (qcidiom12).

The translation kept QuakeC's `&&`/`||` temporaries in the VM's return slot (`F(OFS_RETURN) = a; if (...) {
F(OFS_RETURN) = b; } x = F(OFS_RETURN);`), and game_calls.py rule 3 replaced only those read by the next statement.
This pass gives a function its own local for the slot (`float retF`, `int retI`, `glm::vec3 retV`, initialised from
the slot at entry, so a path that reads before writing reads the same value) when that is provably the same value at
every read:
  - the function uses one view of the slot only (F, I or QV/QSETV: they alias), not as an address, and is not in the
    translation's frame mode (`constexpr int l_` aliases);
  - every read's reaching writes are explicit: walking back from the read, the first write at the read's own scope (not
    inside a block entered through its `}`) is an explicit one (`F(OFS_RETURN) = e;`, `QSETV(OFS_RETURN, e);`), and no
    line in between is an implicit writer alone (a `bi::` wrapper, QCPP_CALL / QCPP_BUILTIN, an ArrayGet accessor,
    QBUILTIN, QCALL / qcpp_calld / game::call: they write the slot); a line with an explicit write is a write (the
    implicit writer on it runs first);
  - a function with a loop, a goto or a label has no implicit writer at all (a back edge could carry one);
  - nothing reads the slot after a direct qc:: call returns (checked over the tree when this was written: the thunks
    write it themselves; scratch scan in qcidiom12).
Usage: python Misc/quakevr/game_rettemp.py [--dry] <files|dirs>
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_self as gs  # noqa: E402

VIEWS = {'F': ('float', 'retF'), 'I': ('int', 'retI'), 'QV': ('glm::vec3', 'retV')}
ANY = re.compile(r'\b(F|I|QV|QF|QI|QSETV|QSETF|QSETI)\(OFS_RETURN\b|&\s*\w*\(?OFS_RETURN|\bOFS_RETURN\b')
IMPLICIT = re.compile(r'\bbi::\w+\s*\(|QCPP_CALL|QCPP_BUILTIN|ArrayGet_|QBUILTIN|\bQCALL|qcpp_calld|\bgame::call\b')
LOOPY = re.compile(r'\b(?:while|for|do|goto)\b|^\s*\w+:\s*$', re.M)


def plan_body(code):
    """the view letter to convert the body with, or (None, reason)"""
    if 'OFS_RETURN' not in code:
        return None, None
    if re.search(r'constexpr int l_', code):
        return None, 'frame mode'
    views = set()
    for m in re.finditer(r'OFS_RETURN', code):
        pre = code[max(0, m.start() - 6):m.start()]
        v = re.search(r'\b(QSETV|QV|F|I)\($', pre)
        if not v:
            return None, 'another use'
        views.add('QV' if v.group(1) in ('QSETV', 'QV') else v.group(1))
    if len(views) != 1:
        return None, 'two views'
    view = views.pop()
    lines = code.split('\n')
    wr = re.compile(r'\bF\(OFS_RETURN\)\s*=(?!=)' if view == 'F' else
                    r'\bI\(OFS_RETURN\)\s*=(?!=)' if view == 'I' else r'\bQSETV\(OFS_RETURN,')
    rd = re.compile(r'\bF\(OFS_RETURN\)(?!\s*=[^=])' if view == 'F' else
                    r'\bI\(OFS_RETURN\)(?!\s*=[^=])' if view == 'I' else r'\bQV\(OFS_RETURN\)')
    implicit_lines = [i for i, l in enumerate(lines) if IMPLICIT.search(l) and not wr.search(l)]
    if implicit_lines and LOOPY.search(code):
        return None, 'loop with an implicit writer'
    for i, l in enumerate(lines):
        if not rd.search(l):
            continue
        # a write on the read's own line before the read (`F(OFS_RETURN) = F(OFS_RETURN) ...`: the right side first)
        inner = 0
        j = i - 1
        while j >= 0:
            lj = lines[j]
            if wr.search(lj):
                prev = lines[j - 1].strip() if j > 0 else ''
                guarded = re.match(r'(?:\}\s*)?(?:if|else|for|while)\b', lj.strip()) or (
                    re.match(r'(?:\}\s*)?(?:else\b|(?:if|for|while)\s*\(.*\)$)', prev) and not prev.endswith(';'))
                if inner == 0 and not guarded:
                    break  # (a write under a braceless if is conditional: keep walking)
            elif IMPLICIT.search(lj):
                return None, 'an implicit writer reaches a read'
            for ch in reversed(lj):  # (walking back: a `{` leaves a block outward, a `}` enters one: `} else {`)
                if ch == '{':
                    inner = max(0, inner - 1)
                elif ch == '}':
                    inner += 1
            j -= 1
        if j < 0:
            return None, 'a read before any write'  # (it would read the caller's slot)
        if IMPLICIT.search(l) and not wr.search(l):
            return None, 'an implicit writer on the read line'
    return view, None


def convert(body, code, view):
    typ, name = VIEWS[view]
    edits = []
    if view == 'QV':
        for m in re.finditer(r'\bQSETV\(OFS_RETURN,\s*', code):
            i = m.start() + len('QSETV')
            j = gs.arg_end(code, i)
            edits.append((m.start(), j + 1 - m.start(), name + ' = ' + body[m.end():j]))
        for m in re.finditer(r'\bQV\(OFS_RETURN\)', code):
            edits.append((m.start(), m.end() - m.start(), name))
    else:
        for m in re.finditer(r'\b%s\(OFS_RETURN\)' % view, code):
            edits.append((m.start(), m.end() - m.start(), name))
    # the local, after the frame line (or QCPP_VM)
    fm = re.search(r'^[ \t]*const FnFrame frame [^\n]*\n|^[ \t]*QCPP_ENTERF\([^\n]*\n|^[ \t]*QCPP_VM \(\);\n', code, re.M)
    if not fm:
        return None
    reads = re.search(r'\bQV\(OFS_RETURN\)' if view == 'QV' else r'\b%s\(OFS_RETURN\)(?!\s*=[^=])' % view, code)
    init = '\t%s%s %s = %s(OFS_RETURN);\n' % ('' if reads else '[[maybe_unused]] ', typ, name,
                                              'QV' if view == 'QV' else view)
    edits.append((fm.end(), 0, init))
    for off, ln, s in sorted(edits, key=lambda x: (-x[0], -x[1])):
        body = body[:off] + s + body[off + ln:]
    return body


ANYWRITE = re.compile(r'\b(?:F|I)\(OFS_RETURN\)\s*=(?!=)|\bQSETV\(OFS_RETURN,')
ANYREAD = re.compile(r'\b(?:F|I)\(OFS_RETURN\)(?!\s*=[^=])|\bQV\(OFS_RETURN\)')


def entry_reader(code):
    """a read of the slot that may see the caller's value: walking back, no write at its scope before the start"""
    lines = code.split('\n')
    for i, l in enumerate(lines):
        if not ANYREAD.search(l):
            continue
        inner = 0
        j = i - 1
        while j >= 0:
            lj = lines[j]
            if (ANYWRITE.search(lj) or IMPLICIT.search(lj)) and inner == 0:
                prev = lines[j - 1].strip() if j > 0 else ''
                if not (re.match(r'(?:\}\s*)?(?:if|else|for|while)\b', lj.strip()) or (
                        re.match(r'(?:\}\s*)?(?:else\b|(?:if|for|while)\s*\(.*\)$)', prev) and not prev.endswith(';'))):
                    break
            for ch in reversed(lj):
                if ch == '{':
                    inner = max(0, inner - 1)
                elif ch == '}':
                    inner += 1
            j -= 1
        if j < 0:
            return True
    return False


def unsafe_callers():
    """the functions whose calls (transitively) reach an entry reader: converting them would change what it reads"""
    callees = {}
    readers = set()
    for p in gs.game_files('.cpp'):
        text = open(p, encoding='latin-1').read()
        for name, a, b in gs.bodies(text):
            code = gs.code_only(text[a:b])
            callees.setdefault(name, set()).update(gs.CALLEE.findall(code))
            if 'OFS_RETURN' in code and entry_reader(code):
                readers.add(name)
    bad = set(readers)
    changed = True
    while changed:
        changed = False
        for f, cs in callees.items():
            if f not in bad and cs & bad:
                bad.add(f)
                changed = True
    return bad


def main():
    argv = sys.argv[1:]
    dry = '--dry' in argv
    paths = gs.files_of([a for a in argv if not a.startswith('--')])
    bad = unsafe_callers()
    done = 0
    refused = {}
    files = 0
    for p in paths:
        text = open(p, encoding='latin-1', newline='').read()
        if 'OFS_RETURN' not in text:
            continue
        thunks = text.find('\nnamespace qct\n')
        out = []
        last = 0
        cnt = 0
        for name, a, b in gs.bodies(text):
            if 0 <= thunks < a:
                break
            body = text[a:b]
            code = gs.code_only(body)
            if re.search(r'\b(?:retF|retI|retV)\b', code):
                continue
            view, why = plan_body(code)
            if view and name in bad:
                view, why = None, 'a callee reads the caller slot'
            if why:
                refused[why] = refused.get(why, 0) + 1
            if not view:
                continue
            nb = convert(body, code, view)
            if nb is None:
                refused['no frame line'] = refused.get('no frame line', 0) + 1
                continue
            out.append(text[last:a])
            out.append(nb)
            last = b
            cnt += 1
        if cnt:
            out.append(text[last:])
            if not dry:
                open(p, 'w', encoding='latin-1', newline='').write(''.join(out))
            done += cnt
            files += 1
    print('game_rettemp: %d functions given a local for OFS_RETURN in %d files; refused %s' % (done, files, refused))


if __name__ == '__main__':
    main()
