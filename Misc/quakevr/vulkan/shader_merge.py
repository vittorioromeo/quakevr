#!/usr/bin/env python3
"""Takes shader changes made in OpenGL's forms over into the ported texts of Quake/shaders.

  shader_merge.py --old <commit or folder> --new <commit or folder> [--write] [--out <folder>]
Both sides are the C strings' texts as files (shader_move.py --ref <commit> --out <folder> makes them; a commit whose Quake/shaders holds OpenGL's forms
does too). shader_port.py's rules and patches turn both into the prelude's forms; what differs between them is laid into the tree's texts (git
merge-file). --write changes the tree, else the merged texts go to --out alone. A place that doesn't fit is marked <<<<<<< in the text and named; the
patches of a text whose old lines moved are the usual reason. Afterwards: shader_port.py --old <new> --record, pack.py, shader_same.py.
"""
import argparse, os, subprocess, sys, tempfile

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import shader_port


def merged(ours, base, theirs):
    """(the text, its conflicts) of a change base -> theirs laid into ours."""
    if base == theirs or ours == theirs:
        return ours, 0
    if ours == base:
        return theirs, 0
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


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--old", required=True)
    ap.add_argument("--new", required=True)
    ap.add_argument("--out")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--ported", action="store_true", help="the two sides are in the prelude's forms already (the rules changed, not the shaders)")
    args = ap.parse_args()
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
    if args.out:
        shader_port.put_folder(args.out, out)
    if args.write:
        shader_port.put_folder(home, {f: out.get(f, "") for f in changed})
    print(f"{len(changed)} texts changed, {len(bad)} with conflicts")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
