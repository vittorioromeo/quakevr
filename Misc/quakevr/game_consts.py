"""game_consts.py -- GAME_CPP_IDIOMS.md step 4: the merged immediates named from the QuakeC comments.

FTEQCC merged every float constant with one value into one global slot, so the translation reads a constant as whatever
global shared its value (`G->TRUE_` for SOLID_TRIGGER, RANGE_NEAR, ... all 1; `G->QVR_HS_LEFT_SHOULDER_HOLSTER_` for
RANGE_FAR, 3). The QuakeC line above each statement still names the constant: where a statement reads exactly one such
global and its comment names exactly one constant (an all-caps name that is not a global of its own), the read becomes
`qk::<NAME>`, a constexpr float in Quake/game/game_consts.h with the global's initial value (game_defs.cpp's initfloats).

Behaviour is unchanged by construction: only globals the code never stores or takes the address of are named, and the
constant's value is the global's initial value (the same literal the engine stores there at load); a name the comments
give two values is left alone. game_idiom_hash.sh proves each batch.

    python Misc/quakevr/game_consts.py [--dry] Quake/game/a.cpp ...   (rewrites the files, regenerates game_consts.h
                                                                      from every qk:: name the tree uses)
"""
import glob
import os
import re
import sys

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAME = os.path.join(TREE, 'Quake', 'game')
HEADER = os.path.join(GAME, 'game_consts.h')
FLOAT = re.compile(r'^-?\d+(?:\.\d+)?(?:e[-+]?\d+)?f$')
CONST = re.compile(r'\b([A-Z][A-Z0-9_]*[A-Z0-9])\b')
# names a header (the engine's, Windows') defines as a macro would expand inside qk::
NOT_NAMES = {'TRUE', 'FALSE', 'NULL', 'MAX', 'MIN', 'PI', 'M_PI', 'EOF'}


def read(p):
    with open(p, encoding='latin-1', newline='') as f:
        return f.read()


def init_values():
    src = read(os.path.join(GAME, 'game_defs.cpp'))
    a = src.index('static const QCppInitF initfloats[] = {')
    b = src.index('\n};', a)
    out = {}
    for m in re.finditer(r'\{QG\((\w+)\), ([^,}]+)\}', src[a:b]):
        if FLOAT.match(m.group(2).strip()):
            out[m.group(1)] = m.group(2).strip()
    return out


def float_globals():
    out = set()
    for l in open(os.path.join(GAME, 'game_globals.h'), encoding='latin-1'):
        m = re.match(r'\tfloat (\w+);', l)
        if m:
            out.add(m.group(1))
    return out


def macros():
    out = set(NOT_NAMES)
    for p in glob.glob(os.path.join(TREE, 'Quake', '**', '*.h'), recursive=True):
        for m in re.finditer(r'^\s*#\s*define\s+(\w+)', read(p), re.M):
            out.add(m.group(1))
    return out


def stored(names):
    """the globals some file stores, takes the address of or names in a table: never a constant"""
    bad = set()
    pat = re.compile(r'G->(\w+)\s*(?:[-+*/|&^]?=(?!=)|\+\+|--)|&\s*G->(\w+)|QG\((\w+)\)')
    # (the whole engine: a VR file may store a game global too)
    for p in glob.glob(os.path.join(TREE, 'Quake', '**', '*.c*'), recursive=True) + \
            glob.glob(os.path.join(TREE, 'Quake', '**', '*.h'), recursive=True):
        if os.path.basename(p) in ('game_defs.cpp', 'game_table.cpp'):
            continue
        for m in pat.finditer(read(p)):
            bad.add(m.group(1) or m.group(2) or m.group(3))
    return bad


def plan_file(text, values, globals_, skip):
    """[(line index, global, name)] for the statements that read one merged immediate under a one-constant comment"""
    lines = text.split('\n')
    out = []
    for i, l in enumerate(lines):
        if l.lstrip().startswith('//') or 'G->' not in l:
            continue
        # (a float global only: a vector's initfloats line is its first component)
        imms = set(g for g in re.findall(r'G->(\w+)\b', l) if g in values and g in globals_ and g not in skip)
        if len(imms) != 1:
            continue
        j = i - 1
        if j < 0 or not lines[j].lstrip().startswith('//'):
            continue
        comment = lines[j].lstrip()[2:]
        comment = re.sub(r'"(?:[^"\\]|\\.)*"', '""', comment)  # (not inside its strings)
        names = set(n for n in CONST.findall(comment) if n not in globals_ and not n.isdigit())
        if len(names) != 1:
            continue
        # the comment must not also hold a bare number (the immediate could be that literal)
        if re.search(r'(?<![\w.])\d+(?:\.\d+)?(?![\w.])', comment):
            continue
        out.append((i, imms.pop(), names.pop()))
    return out


def main():
    dry = '--dry' in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith('--')]
    values = init_values()
    globals_ = float_globals()
    mac = macros()
    skip = stored(values)
    plans = {}
    named = {}
    for f in files:
        p = os.path.join(TREE, f)
        plans[f] = plan_file(read(p), values, globals_, skip)
        for _, g, n in plans[f]:
            named.setdefault(n, set()).add(values[g])
    # the header's existing names keep their values (a later batch must agree)
    old = {}
    if os.path.isfile(HEADER):
        for m in re.finditer(r'inline constexpr float (\w+) = ([^;]+);', read(HEADER)):
            old[m.group(1)] = m.group(2)
            named.setdefault(m.group(1), set()).add(m.group(2))
    bad = set(n for n, v in named.items() if len(v) != 1 or n in mac)
    total = 0
    for f in files:
        p = os.path.join(TREE, f)
        lines = read(p).split('\n')
        n = 0
        for i, g, name in plans[f]:
            if name in bad:
                continue
            lines[i] = re.sub(r'G->%s\b' % g, 'qk::' + name, lines[i])
            n += 1
        total += n
        print('%s: %d immediates named' % (f, n))
        if n and not dry:
            s = '\n'.join(lines)
            if '#include "game_consts.h"' not in s:
                s = s.replace('#include "game_rt.h"', '#include "game_rt.h"\n#include "game_consts.h"', 1)
            with open(p, 'w', encoding='latin-1', newline='') as fh:
                fh.write(s)
    if dry and '--pairs' in sys.argv:
        pairs = {}
        for f in files:
            for _, g, n in plans[f]:
                if n not in bad:
                    pairs.setdefault((n, g, values[g]), 0)
                    pairs[(n, g, values[g])] += 1
        for (n, g, v), c in sorted(pairs.items()):
            print('  qk::%s = %s (G->%s) x%d' % (n, v, g, c))
    print('game_consts: %d immediates named in %d files; %d name(s) left ambiguous or a macro: %s' %
          (total, len(files), len(bad), ', '.join(sorted(bad))[:400]))
    if dry:
        return 0
    # the header: every qk:: name the tree uses
    used = set()
    for p in glob.glob(os.path.join(GAME, '**', '*.cpp'), recursive=True):
        used.update(re.findall(r'\bqk::(\w+)', read(p)))
    vals = dict(old)
    for n, v in named.items():
        if n not in bad:
            vals[n] = next(iter(v))
    nl = '\r\n' if '\r\n' in read(os.path.join(GAME, 'game_types.h')) else '\n'
    body = ['// game_consts.h -- the QuakeC constants the translation read through a merged immediate (a global that',
            '// shared the value), named from the QuakeC comments: written by Misc/quakevr/game_consts.py (GAME_CPP_IDIOMS.md',
            '// step 4); each the value the engine stores in that global at load. Do not edit by hand.',
            '#pragma once', '', 'namespace qk', '{', '']
    for n in sorted(used):
        body.append('inline constexpr float %s = %s;' % (n, vals[n]))
    body += ['', '} // namespace qk', '']
    with open(HEADER, 'w', encoding='latin-1', newline='') as fh:
        fh.write(nl.join(body))
    print('game_consts: Quake/game/game_consts.h: %d constants' % len(used))
    return 0


if __name__ == '__main__':
    sys.exit(main())
