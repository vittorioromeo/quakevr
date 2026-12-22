#!/usr/bin/env python3
"""clang_checks.py -- clang-format and clang-tidy over our first-party C/C++ code (docs/vr-port/CODE_STYLE.md,
"Formatting and clang-tidy"). The files: Misc/quakevr/clang_scope.txt. The tools: Visual Studio's LLVM
(qvr_paths.find_llvm: QVR_LLVM_DIR, else VC/Tools/Llvm/x64/bin). The configs: .clang-format and .clang-tidy at the root.

    python Misc/quakevr/clang_checks.py format [--all] [--fix] [--base REF] [-j N] [files...]
        clang-format --dry-run --Werror over the changed files in scope (or --all, or the files given); --fix formats
        them in place. Prints each file that is not formatted and a "format: ..." verdict; exit 1 when one is not.
    python Misc/quakevr/clang_checks.py tidy [--all] [--fix] [--base REF] [-j N] [--stats] [--no-baseline]
                                           [--write-baseline] [--checks LIST] [files...]
        clang-tidy (compile_commands.json at the root: Misc/quakevr/compile_db.py, made when missing) over the changed
        .c/.cpp files in scope (or --all, or the files given); the headers in scope they include are checked with them.
        The findings are compared with Misc/quakevr/clang_tidy_baseline.txt (a file's count of a check may not grow);
        --write-baseline rewrites it from an --all run (only to accept findings on purpose: prefer a fix or a NOLINT).
    python Misc/quakevr/clang_checks.py scope [--count]
        the files in scope, one a line.

"Changed": since the merge base with origin/next (--base REF: another), committed or not, and the new untracked files.
"""
import concurrent.futures
import fnmatch
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvr_paths  # noqa: E402

REPO = qvr_paths.REPO
SCOPE_FILE = os.path.join(REPO, "Misc", "quakevr", "clang_scope.txt")
BASELINE_FILE = os.path.join(REPO, "Misc", "quakevr", "clang_tidy_baseline.txt")
EXTS = (".c", ".cpp", ".h", ".hpp", ".inc")
TU_EXTS = (".c", ".cpp")


def git(*args):
    r = subprocess.run(["git", "-C", REPO, *args], capture_output=True, text=True, encoding="utf-8", errors="replace")
    return r.stdout if r.returncode == 0 else None


def read_scope(tidy=False):
    """The scope's rules; tidy: with its `-tidy glob` lines (out of clang-tidy's scope only), which come last."""
    rules, tidy_out = [], []
    with open(SCOPE_FILE, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            if line.startswith("-tidy "):
                glob = line[len("-tidy "):].strip()
                tidy_out.append((False, glob_regex(glob), glob))
                continue
            sign, glob = line[0], line[1:].strip()
            if sign not in "+-" or not glob:
                raise SystemExit("clang_checks: bad line in clang_scope.txt: %s" % line)
            rules.append((sign == "+", glob_regex(glob), glob))
    return rules + tidy_out if tidy else rules


def glob_regex(glob):
    """A scope glob as a regex over a /-separated repository path: ** spans folders, * and ? stay in one."""
    out, i = "", 0
    while i < len(glob):
        c = glob[i]
        if glob.startswith("**", i):
            out += ".*"
            i += 2
            continue
        out += "[^/]*" if c == "*" else "[^/]" if c == "?" else re.escape(c)
        i += 1
    return re.compile(out + r"\Z")


def in_scope(path, rules):
    path = path.replace("\\", "/")
    if not path.endswith(EXTS):
        return False
    ok = False
    for inc, rx, _ in rules:
        if rx.match(path):
            ok = inc
    return ok


def scope_files(rules=None):
    rules = rules or read_scope()
    return [p for p in (git("ls-files") or "").splitlines() if in_scope(p, rules)]


def changed_names(base):
    """Every path changed since the commit base, committed or not (a removed or renamed file's old one too), and the
    new untracked files."""
    names = set((git("diff", "--name-only", "--no-renames", base) or "").splitlines())
    return names | set((git("ls-files", "--others", "--exclude-standard") or "").splitlines())


def changed_files(base, rules):
    if not base:
        mb = git("merge-base", "HEAD", "origin/next")
        base = mb.strip() if mb else "HEAD"
    names = changed_names(base)
    return sorted(p for p in names if in_scope(p, rules) and os.path.isfile(os.path.join(REPO, p)))


def pick_files(opts, rules):
    if opts["files"]:
        out = []
        for f in opts["files"]:
            p = f if os.path.isabs(f) or not os.path.exists(os.path.join(REPO, f)) else os.path.join(REPO, f)
            rel = os.path.relpath(os.path.abspath(p), REPO).replace("\\", "/")
            if in_scope(rel, rules):
                out.append(rel)
            else:
                print("clang_checks: not in scope (Misc/quakevr/clang_scope.txt): %s" % rel)
        return out
    if opts["all"]:
        return scope_files(rules)
    return changed_files(opts["base"], rules)


def tool(name):
    exe = os.path.join(qvr_paths.find_llvm(), name + ".exe")
    if not os.path.isfile(exe):
        raise SystemExit("clang_checks: no %s (Visual Studio's C++ Clang tools; or QVR_LLVM_DIR)" % exe)
    return exe


def run_pool(fn, items, jobs):
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
        return list(ex.map(fn, items))


# -- format ---------------------------------------------------------------------------------------------------------

def cmd_format(opts):
    rules = read_scope()
    files = pick_files(opts, rules)
    exe = tool("clang-format")
    what = "all" if opts["all"] else "given" if opts["files"] else "changed"
    if not files:
        print("format: 0 files to check (%s)" % what)
        return 0
    chunks = [files[i:i + 40] for i in range(0, len(files), 40)]

    def one(chunk):
        args = [exe, "-i"] if opts["fix"] else [exe, "--dry-run", "--Werror", "--ferror-limit=1"]
        r = subprocess.run(args + chunk, cwd=REPO, capture_output=True, text=True, encoding="utf-8",
                           errors="replace")
        return r.returncode, r.stderr

    bad, errors = set(), []
    for rc, err in run_pool(one, chunks, opts["jobs"]):
        for line in err.splitlines():
            m = re.match(r"(.+?):(\d+):(\d+): (error|warning): code should be clang-formatted", line)
            if m:
                bad.add(os.path.relpath(os.path.join(REPO, m.group(1)), REPO).replace("\\", "/") + ":" + m.group(2))
            elif opts["fix"] and line.strip():
                errors.append(line)
        if rc and not err.strip():
            errors.append("clang-format exit %d" % rc)
    if opts["fix"]:
        for e in errors[:20]:
            print(e)
        if errors:
            return 1
        # clang-format is not always idempotent (an alignment settles on the second pass): again until it is.
        for _ in range(3):
            again = dict(opts, fix=False, files=files, all=False)
            if cmd_format_quiet(again) == 0:
                break
            run_pool(one, chunks, opts["jobs"])
        print("format: %d files formatted (%s)" % (len(files), what))
        return 0
    for b in sorted(bad):
        print("  not formatted: %s" % b)
    if bad:
        print("format: %d of %d files not clang-formatted (%s): python Misc/quakevr/clang_checks.py format --fix "
              "(or qvr format -Fix); a table: // clang-format off / on" % (len(bad), len(files), what))
        return 1
    print("format: %d files clang-formatted (%s)" % (len(files), what))
    return 0


def cmd_format_quiet(opts):
    """cmd_format's check, its output swallowed: 0 when every file is formatted."""
    import contextlib
    import io
    with contextlib.redirect_stdout(io.StringIO()):
        return cmd_format(opts)


# -- tidy -----------------------------------------------------------------------------------------------------------

def header_filters(rules):
    """--header-filter / --exclude-header-filter regexes from the scope (absolute paths, either separator)."""
    root = re.escape(REPO.replace("\\", "/")).replace("/", "[/\\\\]")
    def rx(glob):
        return glob_regex(glob).pattern[:-2].replace("[^/]", "[^/\\\\]").replace("/", "[/\\\\]")
    inc = [rx(g) for i, _, g in rules if i]
    exc = [rx(g) for i, _, g in rules if not i]
    # The pattern is matched against the whole path; clang-tidy's regexes are POSIX extended (no \Z).
    return "^%s[/\\\\](%s)$" % (root, "|".join(inc)), "^%s[/\\\\](%s)$" % (root, "|".join(exc))


DIAG = re.compile(r"^(.+?):(\d+):(\d+): (warning|error): (.*?) \[([\w.,-]+)\]$")


def ensure_compdb():
    db = os.path.join(REPO, "compile_commands.json")
    if not os.path.isfile(db):
        print("tidy: no compile_commands.json: Misc/quakevr/compile_db.py")
        r = subprocess.run([sys.executable, os.path.join(REPO, "Misc", "quakevr", "compile_db.py")], cwd=REPO)
        if r.returncode or not os.path.isfile(db):
            raise SystemExit("tidy: compile_db.py failed")
    with open(db, encoding="utf-8") as f:
        entries = json.load(f)
    known = set()
    for e in entries:
        p = os.path.normpath(os.path.join(e.get("directory", REPO), e["file"]))
        known.add(os.path.relpath(p, REPO).replace("\\", "/").lower())
    return known


def load_baseline():
    base = {}
    if os.path.isfile(BASELINE_FILE):
        with open(BASELINE_FILE, encoding="utf-8") as f:
            for line in f:
                parts = line.split()
                if len(parts) == 3 and not line.startswith("#"):
                    base[(parts[0], parts[1])] = int(parts[2])
    return base


def cmd_tidy(opts):
    rules = read_scope(tidy=True)
    known = ensure_compdb()
    files = pick_files(opts, rules)
    tus = [f for f in files if f.endswith(TU_EXTS) and f.lower() in known]
    skipped = [f for f in files if f.endswith(TU_EXTS) and f.lower() not in known]
    what = "all" if opts["all"] else "given" if opts["files"] else "changed"
    if not tus:
        print("tidy: 0 files to check (%s)" % what)
        return 0
    exe = tool("clang-tidy")
    hf, xhf = header_filters(rules)
    args = [exe, "-p", REPO, "--quiet", "--use-color=false", "--header-filter=" + hf, "--exclude-header-filter=" + xhf]
    if opts["checks"]:
        args.append("--checks=" + opts["checks"])
        args.append("--warnings-as-errors=-*")
    if opts["fix"]:
        args.append("--fix")

    def one(tu):
        r = subprocess.run(args + [os.path.join(REPO, tu)], cwd=REPO, capture_output=True, text=True,
                           encoding="utf-8", errors="replace")
        return tu, r.returncode, r.stdout, r.stderr

    found = {}  # (file, line, col, check) -> message (a header's findings once, whichever TU saw it)
    hard = []
    done = 0
    for tu, rc, out, err in run_pool(one, tus, opts["jobs"]):
        done += 1
        n0 = len(found)
        for line in out.splitlines():
            m = DIAG.match(line.strip())
            if not m:
                continue
            rel = os.path.relpath(os.path.normpath(m.group(1)), REPO).replace("\\", "/")
            if not in_scope(rel, rules):
                continue
            for chk in m.group(6).split(","):
                if chk.startswith(("clang-diagnostic-", "-")):  # (",-warnings-as-errors": not a check)
                    continue
                found.setdefault((rel, int(m.group(2)), int(m.group(3)), chk), m.group(5))
        if rc and len(found) == n0 and "error:" in (out + err) and "clang-diagnostic-error" in (out + err):
            hard.append(tu)
        if opts["progress"] and done % 50 == 0:
            print("tidy: %d/%d" % (done, len(tus)), flush=True)

    counts = {}
    for (rel, _, _, chk) in found:
        counts[(rel, chk)] = counts.get((rel, chk), 0) + 1
    if opts["stats"]:
        per = {}
        for (rel, chk), n in counts.items():
            per[chk] = per.get(chk, 0) + n
        for chk, n in sorted(per.items(), key=lambda kv: -kv[1]):
            print("  %6d %s" % (n, chk))
    if opts["write_baseline"]:
        if not opts["all"]:
            raise SystemExit("tidy: --write-baseline needs --all")
        with open(BASELINE_FILE, "w", encoding="utf-8", newline="\n") as f:
            f.write("# clang_tidy_baseline.txt -- clang-tidy's accepted findings (Misc/quakevr/clang_checks.py tidy): "
                    "<file> <check> <count>.\n# A file's count may only shrink: fix new findings or NOLINT them "
                    "with a reason. Rewritten by clang_checks.py tidy --all --write-baseline.\n")
            for (rel, chk), n in sorted(counts.items()):
                f.write("%s %s %d\n" % (rel, chk, n))
        print("tidy: baseline written, %d findings in %d file/check pairs" % (sum(counts.values()), len(counts)))
        return 0
    base = {} if opts["no_baseline"] else load_baseline()
    new = []
    for (rel, chk), n in sorted(counts.items()):
        if n > base.get((rel, chk), 0):
            items = sorted((k, v) for k, v in found.items() if k[0] == rel and k[3] == chk)
            for k, msg in items:
                new.append("%s:%d:%d: %s [%s]" % (k[0], k[1], k[2], msg, chk))
            if base.get((rel, chk)):
                new.append("  (%s: %d %s findings, the baseline allows %d)" % (rel, n, chk, base[(rel, chk)]))
    for line in new[:60]:
        print(line)
    if len(new) > 60:
        print("  ... %d more" % (len(new) - 60))
    for tu in skipped:
        print("  not in compile_commands.json (Misc/quakevr/compile_db.py): %s" % tu)
    for tu in hard:
        print("  did not compile under clang-tidy: %s" % tu)
    nnew = sum(1 for l in new if not l.startswith("  "))
    if nnew or hard:
        print("tidy: %d new findings in %d files (%s; %d findings in all, the baseline's included)"
              % (nnew, len(tus), what, len(found)))
        return 1
    print("tidy: %d files clean (%s; %d baseline findings)" % (len(tus), what, len(found)))
    return 0


# -- main -----------------------------------------------------------------------------------------------------------

def parse(argv):
    opts = {"all": False, "fix": False, "base": None, "jobs": max(1, (os.cpu_count() or 4) - 2), "files": [],
            "stats": False, "no_baseline": False, "write_baseline": False, "checks": None, "progress": False,
            "count": False}
    i = 0
    while i < len(argv):
        a = argv[i]
        if a in ("--all", "--fix", "--stats", "--no-baseline", "--write-baseline", "--progress", "--count"):
            opts[a[2:].replace("-", "_")] = True
        elif a in ("--base", "-j", "--checks") and i + 1 < len(argv):
            key = {"--base": "base", "-j": "jobs", "--checks": "checks"}[a]
            opts[key] = int(argv[i + 1]) if key == "jobs" else argv[i + 1]
            i += 1
        elif a.startswith("-"):
            raise SystemExit("clang_checks: unknown option %s" % a)
        else:
            opts["files"].append(a)
        i += 1
    return opts


def main(argv):
    if not argv or argv[0] in ("-h", "--help", "help"):
        print(__doc__)
        return 0
    cmd, opts = argv[0], parse(argv[1:])
    if cmd == "format":
        return cmd_format(opts)
    if cmd == "tidy":
        return cmd_tidy(opts)
    if cmd == "scope":
        files = scope_files()
        print(len(files) if "--count" in argv else "\n".join(files))
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
