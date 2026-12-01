"""game_types.py -- the typed members of Quake/game/game_fields.h and game_globals.h (GAME_CPP_IDIOMS.md step 3).

A field or global that the tables type as a string, an entity or a function is a `game::Str`, `game::Ent` or
`game::Fn` member (game_types.h: each the int the VM stores, same size and layout); every other 4-byte member stays
`int`. The types come from the tables the engine builds the progs from: game_table.cpp's qcpp_fields (name, offset,
etype: 1 string, 4 entity, 6 function) and game_defs.cpp's globaldefs ({"name", QG(member), ev_x}). Saves, the engine's
entvars_t and the tables are untouched: only the C++ type of the member changes.

    python Misc/quakevr/game_types.py            rewrite the two headers' member types from the tables
    python Misc/quakevr/game_types.py --check    exit 1 (and list the members) when a header is not what the tables say
                                                 (qvr_checks game_types: a field or global added as `int`, or
                                                 game_types.h no longer strict: the compiler then keeps every file
                                                 on the named forms; a Str / Ent / Fn declared without an
                                                 initialiser outside the two headers: the types are trivial)
"""
import os
import re
import sys

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAME = os.path.join(TREE, 'Quake', 'game')

TYPES = {1: 'game::Str', 4: 'game::Ent', 6: 'game::Fn'}
EVNUM = {'ev_string': 1, 'ev_entity': 4, 'ev_function': 6}
# (any spacing: game_fields.h / game_globals.h are in the clang-format scope, gated whole: one member a line)
MEMBER = re.compile(r'^([ \t]+)(int|game::Str|game::Ent|game::Fn)([ \t]+)(\w+)([ \t]*;)([ \t]*//[ \t]*\d+.*)?$')


def read(path):
    with open(path, encoding='utf-8', newline='') as f:
        return f.read()


def field_types():
    """name -> etype from game_table.cpp's qcpp_fields."""
    src = read(os.path.join(GAME, 'game_table.cpp'))
    start = src.index('static const QCppField qcpp_fields[] = {')
    end = src.index('};', start)
    out = {}
    for m in re.finditer(r'\{"(\w+)", (\d+), (\d+)\}', src[start:end]):
        out[m.group(1)] = int(m.group(3))
    return out


def global_types():
    """qglobals member -> etype from game_defs.cpp's globaldefs (the QG(member) lines; 0 when not a typed one)."""
    src = read(os.path.join(GAME, 'game_defs.cpp'))
    start = src.index('static const QCppDef globaldefs[] = {')
    end = src.index('};', start)
    out = {}
    for m in re.finditer(r'\{"\w+", QG\((\w+)\), (ev_\w+)', src[start:end]):
        t = EVNUM.get(m.group(2), 0)
        if out.get(m.group(1), 0) and out[m.group(1)] != t:
            t = 0  # (two names of different types at one member: keep it an int)
        out[m.group(1)] = t
    return out


def retype(path, types):
    """The header with each int-sized member typed from types; (new text, [changed member names])."""
    src = read(path)
    lines = src.split('\n')
    changed = []
    for i, line in enumerate(lines):
        m = MEMBER.match(line.rstrip('\r'))
        if not m:
            continue
        want = TYPES.get(types.get(m.group(4), 0), 'int')
        if want != m.group(2):
            cr = '\r' if line.endswith('\r') else ''
            lines[i] = '%s%s%s%s%s%s%s' % (m.group(1), want, m.group(3), m.group(4), m.group(5), m.group(6) or '', cr)
            changed.append(m.group(4))
    return '\n'.join(lines), changed


def strict_header_problems():
    """game_types.h keeps Str / Ent / Fn strict: every constructor from an int explicit, no conversion operator to int
    and no compare with an int (the transition's forms, removed in qcidiom7), so the compiler keeps every game file on
    the named forms."""
    src = read(os.path.join(GAME, 'game_types.h'))
    out = []
    for m in re.finditer(r'^\s*(constexpr\s+)?(explicit\s+)?(Str|Ent|Fn)\s*\(\s*int\b', src, re.M):
        if not m.group(2):
            out.append('%s (int) is not explicit' % m.group(3))
    if re.search(r'\boperator\s+int\b', src):
        out.append('a conversion operator to int')
    if re.search(r'operator==\s*\(\s*(Str|Ent|Fn)\s+\w+\s*,\s*int\b|operator==\s*\(\s*int\b', src):
        out.append('a compare with an int')
    if 'QVR_GAME_TYPES_STRICT' in src or 'QVR_GAME_IMPLICIT' in src:
        out.append('the transitional switch (QVR_GAME_TYPES_STRICT)')
    for t in ('Str', 'Ent', 'Fn'):
        if not re.search(r'__is_trivially_constructible \(%s\)' % t, src):
            out.append('%s is not asserted trivially default-constructible' % t)
    return out


# Uninitialised declarations (trivtypes): Str / Ent / Fn are trivially default-constructible, so `Ent e;` holds
# garbage like an `int e;` does. Every declaration outside game_fields.h / game_globals.h (the VM's memory, never
# constructed) says its value: `Ent e{};` for world. A file that defines its own Ent / Str / Fn (vr_agarms.cpp's
# struct Ent) is skipped for that name.
DECL_SKIP = {'game_fields.h', 'game_globals.h'}
DECL_STRIP = re.compile(r'//[^\n]*|/\*.*?\*/|R"(\w*)\(.*?\)\1"|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
DECL_START = re.compile(r'(?:^|(?<=[;{}(])|(?<=[^:]:)(?!:))\s*(?:(?:static|const|constexpr|inline|mutable|extern|'
                        r'thread_local)\s+)*(?:::)?(?:game\s*::\s*)?(Ent|Str|Fn)\s+(?=[A-Za-z_])')
DECL_NAME = re.compile(r'[A-Za-z_]\w*')


def _blank(m):
    return re.sub(r'[^\n]', ' ', m.group(0))


def uninit_declarations(text):
    """[(offset, type)] of each Str / Ent / Fn declarator in text without an initialiser."""
    s = DECL_STRIP.sub(_blank, text)
    own = set(re.findall(r'\b(?:struct|class|using)\s+(Ent|Str|Fn)\b', s))
    out = []
    for m in DECL_START.finditer(s):
        if m.group(1) in own:
            continue
        i, depth, start, decls = m.end(), 0, m.end(), []
        while i < len(s):
            c = s[i]
            if c in '([{':
                depth += 1
            elif c in ')]}':
                depth -= 1
                if depth < 0:
                    break  # a parameter (`(Ent e)`), not a declaration
            elif c == ',' and depth == 0:
                decls.append((start, i))
                start = i + 1
            elif c == ';' and depth == 0:
                decls.append((start, i))
                break
            i += 1
        else:
            continue
        if i >= len(s) or s[i] != ';':
            continue
        for a, b in decls:
            d = s[a:b].strip()
            n = DECL_NAME.match(d)
            if not n:
                break  # not a variable (an operator, a qualified name)
            rest = re.sub(r'^(\[[^\]]*\]\s*)*', '', d[n.end():].strip())
            if not rest:
                out.append((a + len(s[a:b]) - len(s[a:b].lstrip()), m.group(1)))
    return out


def uninit_problems():
    out = []
    for root in (os.path.join(TREE, 'Quake', 'game'), os.path.join(TREE, 'Quake', 'vr')):
        for dp, dn, files in os.walk(root):
            dn[:] = [d for d in dn if d not in ('external', 'thirdparty', 'gview')]  # (gview: views of qglobals)
            for f in files:
                if not f.endswith(('.cpp', '.h', '.hpp')) or f in DECL_SKIP:
                    continue
                p = os.path.join(dp, f)
                text = read(p)
                if not re.search(r'\b(?:Ent|Str|Fn)\s+[A-Za-z_]\w*\s*[;,\[]', text):
                    continue
                for ofs, t in uninit_declarations(text):
                    out.append('%s:%d: a %s declared without an initialiser (write `%s x{};`: the type is trivial, an '
                               'unset one holds garbage)' % (os.path.relpath(p, TREE).replace('\\', '/'),
                                                             text.count('\n', 0, ofs) + 1, t, t))
    return out


def main():
    check = '--check' in sys.argv[1:]
    bad = 0
    for name, types in (('game_fields.h', field_types()), ('game_globals.h', global_types())):
        path = os.path.join(GAME, name)
        text, changed = retype(path, types)
        if not changed:
            continue
        if check:
            bad += len(changed)
            print('game_types: Quake/game/%s: %d member(s) not typed as the tables say (%s%s): run python '
                  'Misc/quakevr/game_types.py' % (name, len(changed), ', '.join(changed[:6]),
                                                    ', ...' if len(changed) > 6 else ''))
        else:
            with open(path, 'w', encoding='utf-8', newline='') as f:
                f.write(text)
            print('game_types: Quake/game/%s: %d member(s) retyped' % (name, len(changed)))
    if check:
        strict = strict_header_problems()
        for p in strict:
            print('game_types: Quake/game/game_types.h: %s (the types are strict since qcidiom7: give the file\'s '
                  'errors their named forms, Misc/quakevr/game_types_explicit.py)' % p)
        bad += len(strict)
        uninit = uninit_problems()
        for p in uninit:
            print('game_types: ' + p)
        bad += len(uninit)
        print('game_types: %s' % ('ok' if not bad else '%d problem(s)' % bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
