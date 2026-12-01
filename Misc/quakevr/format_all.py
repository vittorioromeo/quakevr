#!/usr/bin/env python3
"""format_all.py -- the mechanical "clang-format first-party code" commit, re-runnable (docs/vr-port/CODE_STYLE.md,
"Formatting and clang-tidy").

    python Misc/quakevr/format_all.py                 clang-format every file in Misc/quakevr/clang_scope.txt in place
    python Misc/quakevr/format_all.py --commit        ... then commit the result as "clang-format first-party code" (only
                                                      the formatted files) and its hash to .git-blame-ignore-revs (a
                                                      second commit: a commit cannot name its own hash)
    python Misc/quakevr/format_all.py --redo [REF]    on a branch whose last two commits are those (a clean tree): drop
                                                      them, merge REF (default origin/next, fetched first), then
                                                      --commit again, so the reformat is fresh on the newer base
    python Misc/quakevr/format_all.py --check-tokens [REV]
                                                      the formatted files' tokens (comments and whitespace left out) are
                                                      REV's (default HEAD~1 of the reformat: HEAD~2 after --commit): no
                                                      code changed

A branch made before the reformat landed: merge the reformat's parent first, run format_all.py (no --commit) and commit,
then merge the reformat itself with "-X ours" for the formatted files, or simply reformat your changed files
(python Misc/quakevr/clang_checks.py format --fix) after merging.
"""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clang_checks  # noqa: E402

REPO = clang_checks.REPO
SUBJECT = "clang-format first-party code"
IGNORE_SUBJECT = "clangfmt: .git-blame-ignore-revs: the reformat"
IGNORE_FILE = os.path.join(REPO, ".git-blame-ignore-revs")


def git(*args, check=True):
    r = subprocess.run(["git", "-C", REPO, *args], capture_output=True, text=True, encoding="utf-8", errors="replace")
    if check and r.returncode:
        raise SystemExit("format_all: git %s failed:\n%s%s" % (" ".join(args), r.stdout, r.stderr))
    return r.stdout


def clean_tree():
    return not git("status", "--porcelain", "--untracked-files=no").strip()


def fmt():
    rc = clang_checks.main(["format", "--all", "--fix"])
    if rc:
        raise SystemExit("format_all: clang-format failed")


def commit():
    files = clang_checks.scope_files()
    changed = [f for f in git("diff", "--name-only").splitlines() if f in set(files)]
    other = [f for f in git("diff", "--name-only").splitlines() if f not in set(files)]
    if other:
        raise SystemExit("format_all: changes outside the scope, commit or stash them first: %s" % " ".join(other[:5]))
    if not changed:
        print("format_all: nothing to format")
        return 0
    git("add", "--", *changed)
    git("commit", "-q", "-m", SUBJECT + "\n\nMechanical: python Misc/quakevr/format_all.py --commit (.clang-format, "
        "Misc/quakevr/clang_scope.txt); no other edits.\nIn .git-blame-ignore-revs (git config blame.ignoreRevsFile "
        ".git-blame-ignore-revs).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>")
    sha = git("rev-parse", "HEAD").strip()
    lines = []
    if os.path.isfile(IGNORE_FILE):
        with open(IGNORE_FILE, encoding="utf-8") as f:
            lines = f.read().splitlines()
    if not lines:
        lines = ["# Mechanical commits git blame skips: git config blame.ignoreRevsFile .git-blame-ignore-revs (GitHub",
                 "# reads this file by itself). Misc/quakevr/format_all.py adds its reformat here."]
    lines += ["# %s (%d files)" % (SUBJECT, len(changed)), sha]
    with open(IGNORE_FILE, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    git("add", "--", IGNORE_FILE)
    git("commit", "-q", "-m", IGNORE_SUBJECT + "\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>")
    print("format_all: %s %s (%d files), %s" % (sha[:9], SUBJECT, len(changed),
                                                 git("rev-parse", "--short", "HEAD").strip()))
    return 0


def redo(ref):
    if not clean_tree():
        raise SystemExit("format_all: the tree has changes: commit them first")
    subj = git("log", "-2", "--format=%s").splitlines()
    if subj != [IGNORE_SUBJECT, SUBJECT]:
        raise SystemExit("format_all: HEAD~1..HEAD are not the reformat and its blame-ignore commit: %s" % subj)
    # The ignore-revs file without the old reformat's lines: the parent's (they were added by the dropped commit).
    git("reset", "-q", "--hard", "HEAD~2")
    if ref == "origin/next":
        git("fetch", "-q", "origin")
    r = subprocess.run(["git", "-C", REPO, "merge", "--no-edit", ref], capture_output=True, text=True)
    if r.returncode:
        raise SystemExit("format_all: merging %s conflicts: resolve and commit, then run format_all.py --commit\n%s"
                         % (ref, r.stdout[-2000:]))
    fmt()
    return commit()


# -- token comparison -------------------------------------------------------------------------------------------------

TOKEN = re.compile(r'''
    (?P<ws>\s+)
  | (?P<lc>//[^\n]*)
  | (?P<bc>/\*.*?\*/)
  | (?P<raw>R"(?P<d>[^(\s]{0,16})\((?:.|\n)*?\)(?P=d)")
  | (?P<str>(?:u8|u|U|L)?"(?:\\.|[^"\\\n])*")
  | (?P<chr>(?:u8|u|U|L)?'(?:\\.|[^'\\\n])*')
  | (?P<pp>\#[ \t]*[a-z]+)
  | (?P<tok>[A-Za-z_][A-Za-z_0-9]*|\.?[0-9](?:[0-9A-Za-z_.']|[eEpP][-+])*|::|->|<<=|>>=|\.\.\.|[-+*/%&|^!=<>]=|&&|\|\||\+\+|--|<<|>>|\\\n|[^\s])
''', re.S | re.X)


def tokens(text):
    out = []
    for m in TOKEN.finditer(text):
        k = m.lastgroup
        if k in ("ws", "lc", "bc") or m.group(0) == "\\\n":
            continue
        t = m.group(0)
        if k == "pp":
            t = "#" + t[1:].strip()
        out.append(t)
    return sort_usings(out)


def sort_usings(toks):
    """Runs of using-declarations (using a::b;) sorted, as clang-format's SortUsingDeclarations does."""
    out, i = [], 0
    while i < len(toks):
        run = []
        while i < len(toks) and toks[i] == "using" and i + 1 < len(toks) and toks[i + 1] != "namespace":
            j = toks.index(";", i) if ";" in toks[i:i + 64] else -1
            if j < 0 or "=" in toks[i:j]:
                break
            run.append(tuple(toks[i:j + 1]))
            i = j + 1
        if run:
            for r in sorted(run):
                out.extend(r)
        else:
            out.append(toks[i])
            i += 1
    return out


def check_tokens(rev):
    files = clang_checks.scope_files()
    bad = 0
    for f in files:
        before = subprocess.run(["git", "-C", REPO, "show", "%s:%s" % (rev, f)], capture_output=True)
        if before.returncode:
            continue  # new since rev
        with open(os.path.join(REPO, f), encoding="utf-8", errors="replace") as fh:
            now = fh.read()
        a, b = tokens(before.stdout.decode("utf-8", "replace")), tokens(now)
        if a != b:
            bad += 1
            k = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)))
            print("  tokens differ: %s (token %d: %r vs %r)" % (f, k, a[k:k + 4], b[k:k + 4]))
    print("tokens: %d of %d files differ from %s" % (bad, len(files), rev))
    return 1 if bad else 0


def main(argv):
    if argv and argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    if argv and argv[0] == "--redo":
        return redo(argv[1] if len(argv) > 1 else "origin/next")
    if argv and argv[0] == "--check-tokens":
        return check_tokens(argv[1] if len(argv) > 1 else "HEAD~2")
    fmt()
    if argv and argv[0] == "--commit":
        return commit()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
