"""after game_self.py --apply: the unqualified calls of the functions that now take self (hand-written code calling
`f (...)` inside namespace qc) get the global's self as their first argument."""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_self as gs

names = set(open(os.path.join(gs.TREE, 'scratch', 'game_self_applied.txt')).read().split())
pat = re.compile(r'(?<![\w:.>~])(\w+)\s*\(')
total = 0
for p in gs.game_files('.cpp'):
    text = open(p, encoding='latin-1', newline='').read()
    code = gs.code_only(text)
    arg = 'game::self ()' if 'game_ent.h' in text else 'G->self'
    edits = []
    for m in pat.finditer(code):
        if m.group(1) not in names:
            continue
        ls = code.rfind('\n', 0, m.start()) + 1
        before = code[ls:m.start()]
        if re.match(r'^\s*(?:static |inline |const )*[\w:]+(?:\s*[*&])?\s+$', before) and not re.match(r'^\s*(?:return|else|case)\s+$', before):
            continue  # (a declaration or definition)
        i = m.end() - 1
        j = gs.arg_end(code, i)
        args = code[i + 1:j]
        if re.match(r'\s*(?:game::)?(?:self|G->self|game::self \(\))\s*[,)]', args + ')'):
            continue
        edits.append((i + 1, arg + (', ' if args.strip() else '')))
    if edits:
        for off, s in sorted(edits, reverse=True):
            text = text[:off] + s + text[off:]
        open(p, 'w', encoding='latin-1', newline='').write(text)
        total += len(edits)
        print(os.path.relpath(p, gs.TREE), len(edits))
print('unqualified calls given self:', total)
