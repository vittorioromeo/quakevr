#!/usr/bin/env python3
"""Takes shader changes made in OpenGL's forms over into the ported texts of Quake/shaders.

  shader_merge.py --old <commit or folder> --new <commit or folder> [--write] [--out <folder>]
Both sides are the C strings' texts as files (shader_move.py --ref <commit> --out <folder> makes them; a commit whose Quake/shaders holds OpenGL's forms
does too). shader_port.py's rules and patches turn both into the prelude's forms; what differs between them is laid into the tree's texts (git
merge-file, first by lines, then by words). --write changes the tree, else the merged texts go to --out alone. A place that doesn't fit is marked <<<<<<< in the text and named; the
patches of a text whose old lines moved are the usual reason. Afterwards: shader_port.py --old <new> --record, pack.py, shader_same.py.

  shader_merge.py --last N [--branch next] [--out <folder>]
The proof that it works: the last N commits of the branch that changed a shader's text are taken out of the tree's texts one after another, the newest
first (the same merge, the other way round), and laid in again; each must fit, and the end be the tree's texts but for places that ask for a setting, which
were ported by hand and are named. --out gets the texts as they
were before the N (before/) and after each (1/, 2/ ...), for pack.py --shaders.
"""
import argparse, difflib, os, re, subprocess, sys, tempfile

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import shader_move, shader_port


def three_way(ours, base, theirs):
    names = []
    with tempfile.TemporaryDirectory() as t:
        for n, text in (("ported", ours), ("before", base), ("next", theirs)):
            names.append(os.path.join(t, n))
            with open(names[-1], "w", encoding="utf-8", newline="\n") as h:
                h.write(text)
        r = subprocess.run(["git", "merge-file", "-p", "--diff3", "-L", "ported", "-L", "before", "-L", "next", *names], capture_output=True)
    if r.returncode < 0 or r.returncode > 127:
        raise shader_port.Bad(r.stderr.decode())
    return r.stdout.decode(), r.returncode


def by_words(m):
    """A place that doesn't fit as lines, a word a line: it often does then."""
    def split(text):
        return "".join(w.replace("\n", "\r") + "\n" for w in re.findall(r"\w+|\s+|.", text))
    text, n = three_way(*(split(m[i]) for i in (1, 2, 3)))
    return m[0] if n else re.sub(r"\n", "", text).replace("\r", "\n")


def merged(ours, base, theirs):
    """(the text, its conflicts) of a change base -> theirs laid into ours."""
    if base == theirs or ours == theirs:
        return ours, 0
    if ours == base:
        return theirs, 0
    text, n = three_way(ours, base, theirs)
    if n:
        text = re.sub(r"^<<<<<<< ported\n(.*?)^\|\|\|\|\|\|\| before\n(.*?)^=======\n(.*?)^>>>>>>> next\n", by_words, text, flags=re.M | re.S)
        n = len(re.findall(r"^<<<<<<< ported$", text, re.M))
    return text, n


def merge(ours, base, theirs):
    """Three sets of texts {file: text} -> ({file: text}, {file: conflicts}, [files changed])."""
    out, bad, changed = dict(ours), {}, []
    for f in sorted(set(base) | set(theirs)):
        if base.get(f) == theirs.get(f):
            continue
        text, n = merged(ours.get(f, ""), base.get(f, ""), theirs.get(f, ""))
        if text != ours.get(f, ""):
            changed.append(f)
            out[f] = text
            if not text:
                del out[f]
        if n:
            bad[f] = n
    return out, bad, changed


def texts_at(commit, table):
    """A commit's C strings as files. (An older one has not all the names of today's table: those rows are left out.)"""
    rows = table.split("\n")
    while True:
        try:
            return shader_move.every_file(shader_move.Mover(shader_move.Sources(shader_port.TREE, commit), shader_move.read_table("\n".join(rows))))
        except shader_move.Bad as e:
            if m := re.match(r"(\S+): (\S+), a name of .*isn't there", str(e)):
                left = [x for x in rows if not (m[1] in x.split() and m[2] in x)]
            elif m := re.match(r"(\S+): not in ", str(e)):
                left = [x for x in rows if m[1] not in x.split()]
            else:
                raise
            if len(left) == len(rows):
                raise
            rows = left


OLD_WORDS = re.compile(r"\b(QVR_(?:LITE|APLAIN|ALITE)_\w+|QVR_MULTIVIEW|GL_ES|gl_FragCoord|gl_VertexID|gl_InstanceID|dFdy)\b")


def by_hand(text):
    """The lines that ask in OpenGL's way what the port asks otherwise (a setting: (QVR_SETTINGS & QVR_...)): no rule can write those."""
    return [(n, x.strip()) for n, x in enumerate(text.split("\n"), 1) if OLD_WORDS.search(re.sub(r"//.*", "", x))]


def git(*args):
    return subprocess.run(["git", "-C", shader_port.TREE, *args], capture_output=True, text=True, encoding="utf-8", check=True).stdout


def last(count, branch, out):
    with open(f"{shader_port.TREE}/{shader_move.TABLE}", encoding="utf-8") as f:
        table = f.read()
    files = sorted({w for x in table.split("\n") if not x.startswith("#") for w in x.split() if re.fullmatch(r"Quake/\S+\.(c|cpp|h|hpp)", w)})
    commits = []
    for line in git("log", "--no-merges", "--format=%h %s", branch, "--", *files).splitlines():
        commit, title = line.split(" ", 1)
        # (a shader's line is C's with a \\n" at its end, or one of a macro)
        if not re.search(r'^[-+].*(\\n"|\\$|GLSL)', git("show", "--format=", commit, "--", *files), re.M):
            continue
        sides = [texts_at(x, table) for x in (commit + "~1", commit)]
        if sides[0] != sides[1]:
            names = sorted(f for f in {*sides[0], *sides[1]} if sides[0].get(f) != sides[1].get(f))
            print(f"{commit} {title[:90]}: {', '.join(names)}", flush=True)
            ported = [shader_port.ported(s, bare=True)[0] for s in sides]
            commits.append((commit, [{f: t for f, t in p.items() if f not in shader_port.OURS} for p in ported]))
            if len(commits) == count:
                break
    tree = {f: t for f, t in shader_port.read_folder(f"{shader_port.TREE}/Quake/shaders").items() if f not in shader_port.OURS}
    own = {f: t for f, t in shader_port.read_folder(f"{shader_port.TREE}/Quake/shaders").items() if f in shader_port.OURS}
    texts, wrong = tree, 0
    for i, (commit, (old, new)) in enumerate(commits):
        texts, bad, changed = merge(texts, new, old)
        for f in bad:  # (what the tree has there by hand goes with it)
            texts[f] = re.sub(r"^<<<<<<< ported\n.*?^=======\n(.*?)^>>>>>>> next\n", r"\1", texts[f], flags=re.M | re.S)
        print(f"{commit} taken out: {len(changed)} texts" + "".join(f", with the tree's own change in {f}" for f in bad), flush=True)
    if out:
        shader_port.put_folder(f"{out}/before", {**texts, **own})
    for i, (commit, (old, new)) in enumerate(reversed(commits), 1):
        texts, bad, changed = merge(texts, old, new)
        wrong += len(bad)
        print(f"{commit} taken over: {len(changed)} texts" + "".join(f", CONFLICT in {f}" for f in bad), flush=True)
        if out:
            shader_port.put_folder(f"{out}/{i}", {**texts, **own})
    other, hand = 0, 0
    for f in sorted(f for f in {*texts, *tree} if texts.get(f) != tree.get(f)):
        a, b = texts.get(f, "").split("\n"), tree.get(f, "").split("\n")
        for what, i, j, k, m in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
            if what == "equal":
                continue
            asks = by_hand("\n".join(a[max(i - 3, 0):j + 3]))
            hand, other = hand + bool(asks), other + (not asks)
            print(f"{'by hand' if asks else 'OTHER'} {f}:{i + 1}: " + (f"{asks[0][1]}: {b[k].strip() if k < len(b) else ''}" if asks else "\n    ".join(["", *a[i:j], "is", *b[k:m]])))
    print(f"shader_merge: {len(commits)} commits out and in again, {wrong} conflicts, {hand} places that are the port's by hand (named above), {other} other differences: "
          + ("PASSED" if len(commits) == count and not wrong and not other else "FAILED"))
    return 1 if wrong or other or len(commits) < count else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--old")
    ap.add_argument("--new")
    ap.add_argument("--last", type=int)
    ap.add_argument("--branch", default="next")
    ap.add_argument("--out")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--ported", action="store_true", help="the two sides are in the prelude's forms already (the rules changed, not the shaders)")
    args = ap.parse_args()
    if args.last:
        return last(args.last, args.branch, args.out)
    if not args.old or not args.new:
        ap.error("--old and --new, or --last")
    home = f"{shader_port.TREE}/Quake/shaders"
    try:
        sides = []
        for where in (args.old, args.new):
            texts = shader_port.old_texts(where)
            sides.append(texts if args.ported else shader_port.ported(texts, bare=True)[0])
        ours = shader_port.read_folder(home)
        for s in sides:  # (the port's own files aren't next's)
            for f in shader_port.OURS:
                s.pop(f, None)
        out, bad, changed = merge(ours, *sides)
    except shader_port.Bad as e:
        print(f"shader_merge.py: {e}", file=sys.stderr)
        return 2
    for f in changed:
        print(f"{'CONFLICT' if f in bad else 'merged'} {f}" + (f": {bad[f]} places" if f in bad else ""))
    look = [(f, n, x) for f in changed for n, x in by_hand(out.get(f, "")) if (n, x) not in by_hand(ours.get(f, "")) and x not in ours.get(f, "")]
    for f, n, x in look:
        print(f"BY HAND {f}:{n}: {x}")
    if args.out:
        shader_port.put_folder(args.out, out)
    if args.write:
        shader_port.put_folder(home, {f: out.get(f, "") for f in changed})
    print(f"{len(changed)} texts changed, {len(bad)} with conflicts, {len(look)} lines to port by hand")
    return 1 if bad or look else 0


if __name__ == "__main__":
    sys.exit(main())
