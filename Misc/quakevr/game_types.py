"""game_types.py -- the game's typed values (GAME_CPP_IDIOMS.md step 3): a string, an entity or a function is a `game::Str`,
`game::Ent` or `game::Fn` (game_types.h: each the int the VM stores, same size and layout). The definitions that the
engine and saves use come from the members' types (Misc/quakevr/game_gview.py definitions ()).

    python Misc/quakevr/game_types.py    exit 1 when a field is an int, game_types.h is no longer strict (the compiler
                                         then keeps every file on the named forms), or a Str / Ent / Fn is declared
                                         without an initialiser outside the two headers: the types are trivial
"""
import os
import re
import sys

TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAME = os.path.join(TREE, 'Quake', 'game')

def read(path):
    with open(path, encoding='utf-8', newline='') as f:
        return f.read()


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
    problems = ['Quake/game/game_fields.h: %s is an int (a field is a float, glm::vec3, game::Str, game::Ent or game::Fn)' % n
                for n in re.findall(r'^\tint ([a-zA-Z]\w*);', read(os.path.join(GAME, 'game_fields.h')), re.M)]
    problems += ["Quake/game/game_types.h: %s (the types are strict since qcidiom7: give the file's errors their named forms)" % p
                 for p in strict_header_problems()]
    problems += uninit_problems()
    for p in problems:
        print('game_types: ' + p)
    print('game_types: %s' % ('ok' if not problems else '%d problem(s)' % len(problems)))
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(main())
