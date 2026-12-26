"""syntax_check.py: compiles files ALONE, syntax only (clang-cl /Zs: no objects, no link), each with its own flags of the
preset compdb (compile_db.py: the release build without unity groups or precompiled header, the tests in). The Windows
build compiles most files in groups, where a neighbour's include or using line hides a missing one; Android compiles
every game file alone, and stops on it.

    syntax_check.py --changed [--base REF] [--no-includers]
        the .c/.cpp files changed since the merge base with REF (default origin/next), committed or not, and new
        untracked ones; and every file whose includes reach a changed file (--no-includers: not those, quicker)
    syntax_check.py --all
        all our own files: Quake/*.c, Quake/game, Quake/vr without external
    syntax_check.py <path-regex>
        every entry whose path matches. In Git Bash give it without a leading '/' (MSYS rewrites it as a path):
        syntax_check.py "Quake", syntax_check.py "Quake.(?!game)" --grep glm.
    with each: [--grep TEXT] (only sources that contain TEXT) [--define NAME[=V]]... [--list] (name them, compile
    nothing) [-j N] (default 12)

Prints each failing file with its first error lines, then "syntax: N ok, F failed (...)". Exit 0: all compile; 1: one
does not (or the database could not be made); 2: bad options, or nothing to choose from. It is this PC's compiler and
defines: code under __ANDROID__ or GLES, and the link, need the real build."""
import argparse
import collections
import concurrent.futures
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import clang_checks  # noqa: E402
import compile_db  # noqa: E402

TREE = clang_checks.REPO
OURS = re.compile(r"Quake/([^/]+\.(c|cpp)|game/.*|vk/.*|vr/(?!external/).*)\Z")
SOURCE = (".c", ".cpp")
CODE = SOURCE + (".h", ".hpp", ".inc", ".inl")
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"\n]+)[>"]', re.M)


def rel(path):
    # (real paths: a tree on another drive, behind a junction, has both names in one run)
    return os.path.relpath(os.path.realpath(path), os.path.realpath(TREE)).replace("\\", "/")


def read(path):
    try:
        with open(os.path.join(TREE, path), encoding="utf-8", errors="replace") as fh:
            return fh.read()
    except OSError:
        return ""


def includers(changed):
    """The changed files and the code files whose includes reach one. An include counts for every file its text can name
    (the path's end), whatever the include folders say: a file too many now and then, never one too few."""
    listed = clang_checks.git("ls-files", "--cached", "--others", "--exclude-standard", "--", "Quake") or ""
    by_text = collections.defaultdict(set)  # an include's text, its ../ taken off -> the files that have it
    for f in listed.splitlines():
        if f.endswith(CODE):
            for inc in INCLUDE.findall(read(f)):
                by_text[re.sub(r"^(\.{1,2}/)+", "", inc.replace("\\", "/")).lower()].add(f)
    seen, todo = set(changed), list(changed)
    while todo:
        parts = todo.pop().lower().split("/")
        for i in range(len(parts)):
            new = by_text.get("/".join(parts[i:]), set()) - seen
            seen |= new
            todo += new
    return seen


def changed_sources(ref, with_includers):
    base = clang_checks.git("merge-base", "HEAD", ref)
    if not base:
        print("syntax_check: no merge base with %s" % ref)
        sys.exit(2)

    def sources(names):
        return {n for n in names if n.startswith("Quake/") and n.endswith(SOURCE)
                and os.path.isfile(os.path.join(TREE, n))}

    names = clang_checks.changed_names(base.strip())
    changed = sources(names)
    what = "%d changed since %s" % (len(changed), base[:10])
    if not with_includers:
        return changed, changed, what
    more = sources(includers(names)) - changed
    if all(not n.startswith(("Quake/vr/external/", "Quake/thirdparty/")) for n in names):
        more = {n for n in more if OURS.match(n)}  # (a library's own "common.h" is not our changed one)
    return changed, changed | more, what + ", %d include a changed file" % len(more)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("regex", nargs="?")
    ap.add_argument("--changed", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--base", default="origin/next")
    ap.add_argument("--no-includers", action="store_true")
    ap.add_argument("--grep")
    ap.add_argument("--define", action="append", default=[])
    ap.add_argument("--list", action="store_true")
    ap.add_argument("-j", type=int, default=12)
    a = ap.parse_args()
    if (a.regex is not None) + a.changed + a.all != 1:
        ap.error("one of --changed, --all or a path regex")
    t0 = time.time()
    picked = set()  # (by the lowercase path: git's spelling and CMake's can differ in case)
    if a.changed:
        changed, names, what = changed_sources(a.base, not a.no_includers)
        picked = {n.lower() for n in names}
        if not picked:
            print("syntax: 0 ok, 0 failed (%s)" % what)
            return 0
    else:
        what = "all ours" if a.all else a.regex
    sel, known = [], set()
    for e in compile_db.entries("compdb"):
        if "arguments" not in e:  # (the .rc; a source without a clang-cl line is named below, not passed over)
            continue
        f = rel(os.path.join(e["directory"], e["file"]))
        known.add(f.lower())
        if a.changed:
            take = f.lower() in picked
        elif a.all:
            take = OURS.match(f)
        else:
            take = re.search(a.regex, os.path.join(TREE, f).replace("\\", "/"))
        if take and (not a.grep or a.grep in read(f)):
            sel.append((f, e))
    if a.changed:
        left = sorted(n for n in changed if n.lower() not in known)
        if left:
            print("no compile of their own on Windows, %s: %s%s" % (
                "not checked" if a.no_includers else "checked only in the files that include them",
                ", ".join(left[:6]), " ..." if len(left) > 6 else ""))
    elif not sel:
        print("syntax_check: no file for %s" % what)
        return 2
    if a.list:
        print("\n".join(f for f, _ in sel))
        return 0

    def compile_alone(item):
        f, e = item
        argv = [x for x in e["arguments"] if x != "/c"]
        # (qvk_programs.h is generated: the compdb preset is only configured, the release build has made it)
        argv[-1:-1] = ["/Zs", "/I" + os.path.join(TREE, "build", "win-release", "qvr_shaders")] + ["/D" + d for d in a.define]
        r = subprocess.run(argv, cwd=e["directory"], capture_output=True, text=True, errors="replace", check=False)
        return f, r.returncode, r.stdout + r.stderr

    bad = 0
    with concurrent.futures.ThreadPoolExecutor(max(1, a.j)) as ex:
        for f, rc, out in ex.map(compile_alone, sel):
            if rc != 0:
                bad += 1
                print("FAIL %s" % f)
                for line in ([s for s in out.splitlines() if "error" in s] or out.splitlines())[:4]:
                    print("    " + line.strip()[:220])
    print("syntax: %d ok, %d failed (%s; %.0f s)" % (len(sel) - bad, bad, what, time.time() - t0))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
