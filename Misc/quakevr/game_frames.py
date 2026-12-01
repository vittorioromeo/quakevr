#!/usr/bin/env python3
"""game_frames.py -- writes Quake/game/game_frames.cpp, the game code's frame table, from the game code itself.

vr_mdldequant.cpp's progs loops need, for every frame function (QuakeC's `void() knight_stand1 = [$stand1,
knight_stand2] {...}`, in C++ a function whose first statement is QCPP_STATE (frame, G->next)), its frame and next
function, and for every function the models it names (QSTR immediates of a ".mdl") and the frame functions it names
(G->x of a function constant whose function has a state). The interpreter's image kept the statements this was read
from; the C++ is now the source (vmimage, docs/vr-port/QC_TO_CPP.md section 12).

Run it after adding or changing frame functions or the models a function names (the build's source checks run
`--check`, which fails when game_frames.cpp is out of date):
    python Misc/quakevr/game_frames.py          (rewrites Quake/game/game_frames.cpp)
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
OUT = os.path.join(GAME, 'game_frames.cpp')
SKIP = {'game_table.cpp', 'game_defs.cpp', 'game_frames.cpp'}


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
    for g in re.finditer(r'^[ \t]+(float|int|glm::vec3|game::Str|game::Ent|game::Fn)\s+(\w+)\s*((?:\[\s*\d+\s*\])*)\s*;(?:[ \t]*//[ \t]*(\d+))?',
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
    funcs = {}
    for k, line in enumerate(table.split('\n')):
        g = re.match(r'\t(?:QVR_TEST_FN\(|\{)"(\w+)", &?qct?::', line)
        if g:
            funcs.setdefault(g.group(1), k)
    # each function body: its number, its first QCPP_STATE, the QSTRs and G->x it names
    bodies, gconst, qstrs = [], {}, {}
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
                g = re.search(r'FnFrame frame\(fnum::(\w+)\);', l)
                if g and g.group(1) in fnum:
                    num = fnum[g.group(1)]
                    break
            if num is not None:
                bodies.append((num, code, where))
            i = j + 1
    states = {}
    for num, code, where in bodies:
        for l in code:
            s = l.strip()
            if not s or s.startswith('QCPP_ENTERF(') or s.startswith('QCCpp_EnterFn') or s == 'QCPP_VM();' or re.match(
                    r'^const (?:game::)?(?:FnFrame frame\(fnum::\w+\)|Ent self=game::self\(\));$', s) or re.match(
                    r'^(?:\[\[maybe_unused\]\])?[\w:]+ \w+(?:=[FIV]\(\d+\))?(?:,\w+(?:=[FIV]\(\d+\))?)*;(?://.*)?$', s) or re.match(
                    r'^(?:\[\[maybe_unused\]\])?(?:float|int|glm::vec3) ret[FIV]=(?:F|I|QV)\(OFS_RETURN\);$', s):  # (game_rettemp.py)
                continue
            g = re.match(r'(?:QCPP_STATE\(|(?:self|game::self\(\))\.state\()([-\d.e]+)f?,G->(\w+)\);$', s)
            if g:
                f = float(g.group(1))
                if 0 <= f < 65536 and float(int(f)) == f:
                    states[num] = (int(f), ints.get(mem[g.group(2)], 0))
            break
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
            for g in re.finditer(r'\bqct?::(\w+)\b', l):  # a call (QuakeC's OP_CALL names the function's constant)
                f = funcs.get(g.group(1))
                if f in states and f not in refs:
                    refs.append(f)
        if models or refs:
            uses.append((num, models, refs))
    return states, uses


def render(states, uses):
    out = ['// game_frames.cpp -- the game code\'s frame table (vr_mdldequant.cpp\'s progs loops): each frame function\'s frame and\n'
           '// next function (its QCPP_STATE), and the models (QSTR \".mdl\") and frame functions (G->x) each function names.\n'
           '// GENERATED by Misc/quakevr/game_frames.py from the game code: do not edit; run it after changing frame functions.\n'
           '#include "game_rt.h"\n\nstatic const QCppFrame states[] = {\n']
    for f in sorted(states):
        out.append('\t{%d, %d, %d},\n' % (f, states[f][0], states[f][1]))
    out.append('};\nstatic const QCppFrameUse uses[] = {\n')
    for num, models, refs in uses:
        for m in models:
            out.append('\t{%d, "%s", 0},\n' % (num, m.replace('\\', '\\\\').replace('"', '\\"')))
        for r in refs:
            out.append('\t{%d, nullptr, %d},\n' % (num, r))
    out.append('};\n\nextern const QCppFrames qcpp_frames = {states, (int)Q_COUNTOF (states), uses, (int)Q_COUNTOF (uses)};\n')
    return ''.join(out)


def main():
    text = render(*derive())
    old = open(OUT, encoding='latin1').read() if os.path.exists(OUT) else ''
    if '--check' in sys.argv:
        if old != text:
            print('game_frames.cpp is out of date: run python Misc/quakevr/game_frames.py')
            return 1
        return 0
    if old != text:
        open(OUT, 'w', encoding='latin1', newline='\n').write(text)
        print('wrote', OUT)
    return 0


if __name__ == '__main__':
    sys.exit(main())
