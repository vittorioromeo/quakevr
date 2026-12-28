#!/usr/bin/env python3
"""game_frames.py -- writes Quake/vr/vr_mdl_frames.inc, the models' animation loops, from the game code itself.

vr_mdldequant.cpp's progs loops need the runs of frames the game plays round on a model. A frame function (QuakeC's
`void() knight_stand1 = [$stand1, knight_stand2] {...}`) is a row of its file's table (game_ent.h's Frame):
`{fnum::knight_stand1, 0, fnum::knight_stand2, <action>},`; a loop is what the rows' next functions lead round, and it is
the model's that the functions naming the loop's functions name too (string immediates of a ".mdl").

Run it after adding or changing frame functions or the models a function names (the build's source checks run
`--check`, which fails when vr_mdl_frames.inc is out of date, or when the tables' rows and game_table.cpp's
`&qct::frameStep` rows are not the same functions):
    python Misc/quakevr/game_frames.py          (rewrites Quake/vr/vr_mdl_frames.inc)
    python Misc/quakevr/game_frames.py --check  (exit 1 if it would change)
"""
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_src  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAME = os.path.join(ROOT, 'Quake', 'game')
OUT = os.path.join(ROOT, 'Quake', 'vr', 'vr_mdl_frames.inc')
SKIP = {'game_table.cpp', 'game_defs.cpp'}


def unescape(s):
    out, i = bytearray(), 0
    b = s.encode('latin1')
    while i < len(b):
        c = b[i]
        if c != 0x5c:
            out.append(c)
            i += 1
            continue
        n = b[i + 1:i + 2]
        if n in (b'0', b'1', b'2', b'3'):
            j = i + 1
            while j < i + 4 and j < len(b) and 0x30 <= b[j] <= 0x37:
                j += 1
            out.append(int(b[i + 1:j], 8))
            i = j
            continue
        out.append({b'n': 10, b'r': 13, b't': 9}.get(n, n[0]))
        i += 2
    return out.decode('latin1')


def members():
    """qglobals' members by offset (in ints), counted from their sizes (a member added at the end has no // comment)."""
    m = {}
    text = open(os.path.join(GAME, 'game_globals.h'), encoding='latin1').read()
    body = text[text.index('struct qglobals'):]
    body = body[:body.index('\n};')]
    at = 0
    for g in re.finditer(r'^[ \t]+(float|int|glm::vec3|game::Str|game::Ent|game::Fn|game::PrefHandle)\s+(\w+)\s*((?:\[\s*\d+\s*\])*)\s*;(?:[ \t]*//[ \t]*(\d+))?',
                         body, re.M):
        if g.group(4) is not None and int(g.group(4)) != at:
            raise SystemExit('game_globals.h: %s at %d, its comment says %s' % (g.group(2), at, g.group(4)))
        m[g.group(2)] = at
        n = 3 if g.group(1) == 'glm::vec3' else 1
        for d in re.findall(r'\[(\d+)\]', g.group(3)):
            n *= int(d)
        at += n
    return m


def derive():
    mem = members()

    def ofs(expr):
        expr = expr.strip()
        g = re.fullmatch(r'QG\((\w+)\)(?: \+ (\d+))?', expr)
        if g:
            return mem[g.group(1)] + int(g.group(2) or 0)
        return int(expr)

    defs = open(os.path.join(GAME, 'game_defs.cpp'), encoding='latin1').read()
    ints, strs, fdefs, alldefs = {}, {}, set(), set()
    sect = None
    for line in defs.split('\n'):
        if line.startswith('static const QCppInitI'):
            sect = 'i'
        elif line.startswith('static const QCppInitS'):
            sect = 's'
        elif line.startswith('static const'):
            sect = 'd' if 'QCppDef' in line else None
        g = re.match(r'\t\{([^,]+(?: \+ \d+)?), (.*)\},$', line)
        if not g or not sect:
            continue
        if sect == 'i':
            ints[ofs(g.group(1))] = int(g.group(2).replace('(-2147483647 - 1)', '-2147483648'))
        elif sect == 's':
            strs[ofs(g.group(1))] = unescape(g.group(2)[1:-1])
        elif sect == 'd':
            d = re.match(r'"(\w*)", ([^,]+), (\w+)', line.strip()[1:])
            if d:
                alldefs.add(ofs(d.group(2)))
            if d and d.group(3) == 'ev_function':
                fdefs.add(ofs(d.group(2)))
    # the function table's names (game_table.cpp, by function number)
    table = open(os.path.join(GAME, 'game_table.cpp'), encoding='latin1').read()
    table = table[table.index('qcpp_functions['):]
    table = table[table.index('\n') + 1:table.index('\n};')]
    funcs, marked = {}, set()
    for k, line in enumerate(table.split('\n')):
        g = re.match(r'\t(?:QVR_TEST_FN\(|\{)"(\w+)", &?(qct::\w+|game::entry(?:Self)?<qc::\w+>)', line)
        if g:
            funcs.setdefault(g.group(1), k)
            if g.group(2) == 'qct::frameStep':
                marked.add(k)
    # each function body: its number, its first QCPP_STATE, the QSTRs and G->x it names
    bodies, gconst, qstrs, states, order = [], {}, {}, {}, {}
    for p in sorted(glob.glob(os.path.join(GAME, '**', '*.cpp'), recursive=True)):
        if os.path.basename(p) in SKIP:
            continue
        text = open(p, encoding='latin1').read()
        lines = text.split('\n')
        where = os.path.relpath(p, ROOT)
        gconst[where] = {}
        # (the text read as tokens, whatever its spacing and line breaks: game_src.py, the files are clang-formatted)
        k = game_src.ns_block(text, 'g')
        if k:  # the file's offsets of globals (namespace g: arrays, a global without a qglobals member)
            for g in re.finditer(r'constexpr\s+int\s+(\w+)\s*=\s*(\d+)\s*;', k):
                gconst[where][g.group(1)] = int(g.group(2))
        qstr = qstrs[where] = {}
        k = game_src.ns_block(text, 'qstr')
        if k:  # the file's named string immediates (game_strs.py: GAME_CPP_IDIOMS.md step 8)
            for g in re.finditer(r'constexpr\s+game::StrImm\s+(\w+)\s*\{\s*(\d+)\s*\}\s*;', k):
                qstr[g.group(1)] = int(g.group(2))
        fnum = {}
        k = game_src.ns_block(text, 'fnum')
        if k:  # a rewritten file's function numbers (game_ent.h's FnFrame (fnum::x): GAME_CPP_IDIOMS.md)
            for g in re.finditer(r'constexpr\s+int\s+(\w+)\s*=\s*(\d+)\s*;', k):
                fnum[g.group(1)] = int(g.group(2))
        i = 0
        actions = {}  # (a row's own function, `static void army_run1_act (Ent)`: its code is the row's)
        while i < len(lines):
            # a function body: `{` alone at a line's start after its signature's `)` (a wrapped signature's last line)
            if lines[i].rstrip() != '{' or i == 0 or not re.search(r'\)\s*(?:const\s*)?$', game_src.code_part(lines[i - 1])) \
                    or lines[i - 1].lstrip().startswith('#'):
                i += 1
                continue
            j = i + 1
            while j < len(lines) and lines[j].rstrip() != '}':
                j += 1
            code = [game_src.tight(l) for l in game_src.logical_lines([l for l in lines[i + 1:j] if not l.lstrip().startswith('//')])]
            num = None
            for l in code[:40]:
                g = re.search(r'QCPP_ENTERF\((\d+)\)|QCCpp_EnterFn\(vm,(\d+)\)', l)
                if g:
                    num = int(g.group(1) or g.group(2))
                    break
                g = re.search(r'(?:FnFrame frame\(fnum::|QCPP_FN\()(\w+)\);', l)
                if g and g.group(1) in fnum:
                    num = fnum[g.group(1)]
                    break
            if num is not None:
                bodies.append((num, code, where))
            g = re.match(r'static void (\w+_act) \(', lines[i - 1])
            if g:
                actions[g.group(1)] = code
            i = j + 1
        for g in re.finditer(r'^\t\{fnum::(\w+), (\d+), (?:fnum::(\w+)|0)(?:, (.*?))?\},(?: //.*)?$', text, re.M):  # the frames' rows
            num, act = fnum[g.group(1)], g.group(4) or ''
            if num in states:
                raise SystemExit('game_frames: %s has two rows' % g.group(1))
            states[num] = (int(g.group(2)), fnum[g.group(3)] if g.group(3) else 0)
            order.setdefault(where, []).append(num)
            # (the next function first, as the function's first line named it)
            bodies.append((num, ['fnum::' + (g.group(3) or '')] + (actions[act] if act in actions else [game_src.tight(act)]), where))
    for p, nums in order.items():
        if nums != sorted(nums):
            raise SystemExit('game_frames: the frame rows of %s are not in number order' % p)
    if set(states) != marked:
        odd = sorted(set(states) ^ marked)
        names = {v: k for k, v in funcs.items()}
        raise SystemExit('game_frames: rows of the frame tables and of game_table.cpp (&qct::frameStep) differ: '
                         + ', '.join(names.get(n, str(n)) for n in odd[:10]))
    uses = []
    for num, code, where in sorted(bodies, key=lambda b: b[0]):
        models, refs = [], []
        for l in code:
            imms = [int(g.group(1)) for g in re.finditer(r'QSTRS?\((\d+),', l)]  # (QSTRS: a bi:: call's Str argument)
            imms += [qstrs[where][g.group(1)] for g in re.finditer(r'\bqstr::(\w+)', l) if g.group(1) in qstrs[where]]
            for o in imms:
                s = strs.get(o, '')
                if 5 <= len(s) < 64 and s.lower().endswith('.mdl') and s.lower() not in models:
                    models.append(s.lower())
            named = [mem.get(g.group(1)) for g in re.finditer(r'G->(\w+)', l)]
            named += [gconst[where][g.group(1)] + int(g.group(2) or 0) for g in re.finditer(r'\bg::(\w+)(?:\+(\d+))?', l)
                      if g.group(1) in gconst[where]]
            for o in named:
                if o is not None and o not in alldefs and o in strs:
                    s = strs[o]
                    if 5 <= len(s) < 64 and s.lower().endswith('.mdl') and s.lower() not in models:
                        models.append(s.lower())
                if o in fdefs and ints.get(o, 0) in states and ints[o] not in refs:
                    refs.append(ints[o])
            for g in re.finditer(r'\b(?:qct?|fnum)::(\w+)\b', l):  # a call (QuakeC's OP_CALL names the function's constant)
                f = funcs.get(g.group(1))
                if f in states and f not in refs:
                    refs.append(f)
        if models or refs:
            uses.append((num, models, refs))
    return states, uses


def cycle(states, fn):
    """Match the first loop reached, including a lead-in from a different function."""
    chain = []
    seen = {}
    while fn in states and len(chain) < 1024:
        if fn in seen:
            loop = chain[seen[fn]:]
            if len(loop) < 3:
                return None
            frames = [states[n][0] for n in loop]
            first = min(frames)
            at = frames.index(first)
            if frames[at:] + frames[:at] == list(range(first, first + len(loop))):
                return min(loop), first, len(loop)
            return None
        seen[fn] = len(chain)
        chain.append(fn)
        fn = states[fn][1]
    return None


def model_loops(states, uses):
    # One vote per referring function, even if it mentions several steps of a loop.
    # A spawner referencing many models should not give them all each other's loops.
    votes, strongest = {}, {}
    for _, models, refs in uses:
        if not models:
            continue
        for loop in dict.fromkeys(cycle(states, fn) for fn in refs):
            if loop is None:
                continue
            for model in models:
                key = model, loop
                votes[key] = votes.get(key, 0) + 1
                strongest[loop] = max(strongest.get(loop, 0), votes[key])
    # Stable ties preserve source order. The loader still checks the actual model's frame
    # names, poses and overlaps before accepting a candidate, including replacement models.
    return sorted(((model, loop[1], loop[2], n) for (model, loop), n in votes.items()
                   if 2 * n > strongest[loop]), key=lambda row: (row[0], -row[3]))


def render(states, uses):
    out = ['// Generated from game code by Misc/quakevr/game_frames.py. Do not edit.\n'
           'constexpr QcLoop modelLoops[] = {\n']
    for model, first, count, _ in model_loops(states, uses):
        name = model.replace('\\', '\\\\').replace('"', '\\"')
        out.append('    {"%s", %d, %d},\n' % (name, first, count))
    out.append('};\n')
    return ''.join(out)


def main():
    text = render(*derive())
    old = open(OUT, encoding='latin1').read() if os.path.exists(OUT) else ''
    if '--check' in sys.argv:
        if old != text:
            print('vr_mdl_frames.inc is out of date: run python Misc/quakevr/game_frames.py')
            return 1
        return 0
    if old != text:
        open(OUT, 'w', encoding='latin1', newline='\n').write(text)
        print('wrote', OUT)
    return 0


if __name__ == '__main__':
    sys.exit(main())
