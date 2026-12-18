"""tests_for.py [--tree DIR] [--max N] [--all] [--top N] [--why] [file ...] -- the targeted tests for these changed files.

With no files: the files this branch changed against origin/next, plus uncommitted ones. For each file it prints a
fixed rule (tables, headers, generated files), then one list of the tests closest to all of them, at most --max (15),
each with the command that runs it, the changed file it is for and its last run's time when the kit knows it
(run_baseline.py's case_times.tsv). A change to a core file maps to half the suite: the list takes every file's best
test first, then its second, ...; --all prints each file's whole list (its best --top, 6). The tests are:
  - a Misc/quakevr *_test.sh/.py/.ps1 script (with its sibling *_check.py),
  - an mp_test.py scenario (`--only mp_x`),
  - a numbered in-engine test (Quake/game/test_numbers.txt: `vr_embed_test N`, ...) by the scripts that run its numbers,
  - an engine test command (*_test, *_selftest).
A test scores by the names it shares with the file (IDF-weighted, the rarest count most): the console commands the
file registers, the vr_* cvars it reads, and for the game code (Quake/game) the functions it defines (a numbered test's file calling them).
--why prints the shared names. Read only; a starting point, not a proof: run what it lists plus a smoke run, and add
what you know it misses (docs/vr-port/TESTING.md, "Which tests to run").
"""
import collections, math, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, "..", ".."))
TOP, MAX, ALL, WHY, files = 6, 15, False, False, []
args = sys.argv[1:]
while args:
    a = args.pop(0)
    if a == "--tree": TREE = args.pop(0)
    elif a == "--top": TOP = int(args.pop(0))
    elif a == "--max": MAX = int(args.pop(0))
    elif a == "--all": ALL = True
    elif a == "--why": WHY = True
    elif a in ("-h", "--help"): print(__doc__); sys.exit(0)
    else: files.append(a)
TREE = TREE.replace("\\", "/").rstrip("/")
MQ = TREE + "/Misc/quakevr"
SRC_EXT = (".c", ".cpp", ".h", ".hpp", ".inc")

# Files every change touches or that only declare: no test of their own picks them; the rule says what to run.
RULES = {
    "Quake/vr/vr_cvars.inc": "the test(s) of the cvar's own feature (tests_for.py the file that reads it); build + qvr_checks",
    "Quake/vr/vr_api.h": "build only (a declaration); the tests of the .cpp that defines the function",
    "Quake/game/test_numbers.txt": "build (qvr_checks: duplicate numbers)",
    "Quake/game/game_rt.h": "build + a smoke run (map e1m1): every game function",
    "Quake/game/game_table.cpp": "build + a smoke run (map e1m1)",
    "Quake/game/game_defs.cpp": "build + a smoke run (map e1m1) + saveload_test.sh (the globals the progs is built from)",
    "Quake/vr/vr_mdl_frames.inc": "game_frames.py --check; vr_mdl_dequant_check (map e1m1): the progs loops count",
    "Quake/vr/vr_tunables.inc": "tunables_test.sh + the tuned feature's test",
    "Quake/vr/vr_tunables_rows.inc": "tunables_test.sh; settings_page (release suite)",
    "Quake/vr/vr_menu_rows.inc": "settings_page (release suite), vr_menu_path_check maps/vrcalibration.map, menu_flat_panel_test.py",
    "Quake/vr/vr_menu_pages.inc": "settings_page, vr_menu_path_check, menu_flat_panel_test.py",
    "Quake/vr/vr_menu_debug.inc": "vr_menu_path_check; the debug tool's own test",
    "Quake/vr/vr_menu_debug_tests.inc": "the test the row starts (its command); vr_menu_path_check",
    "Quake/vr/vr_menu_instances.inc": "settings_page, vr_menu_path_check",
    "Quake/vr/vr_fields.inc": "build + a smoke run (edict fields: every mode)",
    "Quake/vr/vr_protocol.hpp": "mp_test.py --only mp_version,mp_coop,mp_bandwidth (the wire format) + changelevel_signon",
    "Quake/vr/vr_mapcheck.cpp": "mp_test.py --only mp_mapcheck",
    "Misc/quakevr/test_baseline.cfg": "a smoke run; every test reads it (the targeted ones of what the setting changes)",
    # The batch harness (TESTING.md "Batched test cases"): its self-test, then one batched suite both ways.
    "Quake/vr/vr_testbatch.cpp": "bash Misc/quakevr/testbatch/selftest.sh <agent>; a batched suite both ways "
                                 "(TB_SLOW=1 and batched: flatladder_test.sh, flatmove_test.sh)",
    "Misc/quakevr/testbatch/testbatch.py": "bash Misc/quakevr/testbatch/selftest.sh <agent>; a batched suite both ways "
                                           "(TB_SLOW=1 and batched: flatladder_test.sh, flatitems_test.sh)",
    "Misc/quakevr/testbatch/testbatch.sh": "bash Misc/quakevr/testbatch/selftest.sh <agent>; a batched suite both ways",
    "Misc/quakevr/testbatch/run_batch.sh": "bash Misc/quakevr/testbatch/selftest.sh <agent>; a batched suite both ways",
}


def read(p):
    try:
        with open(p, encoding="utf-8", errors="replace") as f:
            return f.read()
    except OSError:
        return ""


def rel_of(p):
    p = p.replace("\\", "/")
    return p[len(TREE) + 1:] if p.lower().startswith(TREE.lower() + "/") else p


# Known names: cvars (vr_cvars.inc), commands (Cmd_AddCommand anywhere in Quake/), game functions (their defining
# file under Quake/game: the C++ converted from QuakeC).
known = set(re.findall(r"\b(vr_[a-z0-9_]+)\b", read(TREE + "/Quake/vr/vr_cvars.inc")))
cmd_owner = collections.defaultdict(set)
for dp, dn, fn in os.walk(TREE + "/Quake"):
    for f in fn:
        if f.endswith(SRC_EXT):
            p = os.path.join(dp, f)
            for c in re.findall(r'Cmd_AddCommand\w*\s*\(\s*"([A-Za-z0-9_]+)"', read(p)):
                known.add(c); cmd_owner[c].add(rel_of(p))
GAME = TREE + "/Quake/game"
QC_DEF = re.compile(r"^// \S+\.qc:\d+\n[\w:<>\s\*]*?\b(\w+)\s*\(", re.M)  # (a game function: its QuakeC line, then it; any spacing)
qc_defs = collections.defaultdict(set)  # file -> functions it defines
qc_text = {}
for dp, dn, fn in os.walk(GAME):
    for f in fn:
        if f.endswith(".cpp") and not f.startswith("game_"):
            r = rel_of(os.path.join(dp, f))
            t = qc_text[r] = read(TREE + "/" + r)
            for m in QC_DEF.finditer(t.split("\nnamespace qct\n", 1)[0]):
                qc_defs[r].add(m.group(1))
qc_funcs = set().union(*qc_defs.values()) if qc_defs else set()
by_base = {os.path.basename(k): k for k in qc_text}  # (test_numbers.txt names a test's file by its name)


def tokens_of_source(rel):
    t = read(TREE + "/" + rel)
    toks = set(re.findall(r'Cmd_AddCommand\w*\s*\(\s*"([A-Za-z0-9_]+)"', t))
    toks |= {n for n in re.findall(r"\b(vr_[a-z0-9_]+)\b", t) if n in known}
    if rel.startswith("Quake/game/"):
        toks |= set(re.findall(r'"(vr_[a-z0-9_]+)', t)) | qc_defs.get(rel, set())
    return toks


# The tests: name -> (body, how to run it).
tests = {}
for dp, dn, fn in os.walk(MQ):
    if "__pycache__" in dp or "testbatch" in dp:
        continue
    for f in fn:
        if re.search(r"_test\.(sh|py|ps1)$", f) and f != "mp_test.py":
            p = os.path.join(dp, f)
            r = rel_of(p)
            run = {"sh": "bash ", "py": "python ", "ps1": "powershell -File "}[f.rsplit(".", 1)[1]] + r
            body = read(p)
            if re.search(r"testbatch[./]|tb_main|two_pass\(", body):
                run += "  (batched; TB_SLOW=1: a game a run, as before)"
            tests[r] = (body + read(re.sub(r"_test\.(sh|py|ps1)$", "_check.py", p)), run)
mp = read(MQ + "/mp/mp_test.py")
defs = list(re.finditer(r"^def (\w+)\(", mp, re.M))
suite = set(re.findall(r'\("(mp_\w+)"', mp[mp.find("\nSUITE = ["):][:8000]))
for i, m in enumerate(defs):
    name = "mp_" + m.group(1)
    if name in suite or name + "_listen" in suite:
        end = defs[i + 1].start() if i + 1 < len(defs) else len(mp)
        tests["mp " + name] = (mp[m.start():end], "python Misc/quakevr/mp/mp_test.py suite --only " + name)
aids = set(re.findall(r"^(\w+)\s+#", read(MQ + "/test_verdicts_allowlist.txt"), re.M))  # (they show something: no checks)
for c, owners in cmd_owner.items():
    if (c.endswith("_test") or c.endswith("_selftest")) and c not in aids:
        tests["engine " + c] = (c + " " + " ".join(owners), "the command %s (in %s)" % (c, ", ".join(sorted(owners))))

# Numbered in-engine tests: each test file of test_numbers.txt, its cvar and numbers, run by the scripts that set
# that cvar to one of the file's numbers.
claims = collections.defaultdict(list)  # (cvar, Quake/game/file) -> [(lo, hi)]
for line in read(GAME + "/test_numbers.txt").splitlines():
    m = re.match(r"^(vr_\w+)\s+(\d+)(?:-(\d+)|(\+))?\s+(\S+\.cpp)\s", line)
    if m:
        lo = int(m.group(2)); hi = int(m.group(3)) if m.group(3) else (10 ** 9 if m.group(4) else lo)
        claims[(m.group(1), by_base.get(os.path.basename(m.group(5)), m.group(5)))].append((lo, hi))
script_texts = {k: v[0] for k, v in tests.items() if not k.startswith(("mp ", "engine "))}


def runners(cvar, ranges):
    out = []
    for name, body in script_texts.items():
        nums = sorted({int(n) for n in re.findall(r"\b%s\s+(\d+)" % cvar, body)
                       if any(lo <= int(n) <= hi for lo, hi in ranges)})
        if nums:
            out.append((len(nums), name, nums))
    out.sort(reverse=True)
    return ["%s [%s]" % (n, ",".join(map(str, nums[:8])) + ("..." if len(nums) > 8 else "")) for _, n, nums in out[:3]]


def span_text(ranges):
    """[(1,1),(2,2),(3,3),(7,9),(20,10**9)] -> '1-3,7-9,20+'"""
    out = []
    for lo, hi in sorted(ranges):
        if out and lo <= out[-1][1] + 1:
            out[-1][1] = max(out[-1][1], hi)
        else:
            out.append([lo, hi])
    return ",".join(str(lo) if lo == hi else ("%d+" % lo if hi >= 10 ** 9 else "%d-%d" % (lo, hi)) for lo, hi in out)


for (cvar, qf), ranges in claims.items():
    if qf in qc_text:
        nums = span_text(ranges)
        r = runners(cvar, ranges)
        if cvar == "vr_agrunt_test":  # (every number: the kit's baseline, its agrunt group played as one batch)
            r = ["python <kit>/scratch/refactor/run_baseline.py <agent> --groups agrunt --only '^agrunt_(N|M)$' "
                 "(batched)"] + r[:2]
        how = "%s %s (%s): %s" % (cvar, nums if len(nums) < 40 else nums[:37] + "...", qf, "; ".join(r) if r else
                                  "no script: run.sh <agent> -Script \"map <its map>;%s N\" -QuitOn <its verdict>" % cvar)
        tests["numbered %s (%s)" % (cvar, qf)] = (qc_text[qf], how)

ident = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")
names = known | qc_funcs
test_toks = {k: set(t for t in ident.findall(v[0]) if t in names or t.startswith("vr_")) for k, v in tests.items()}
df = collections.Counter()
for s in test_toks.values():
    df.update(s)
N = len(tests)


def rank(rel):
    toks = tokens_of_source(rel)
    scores = []
    for name, s in test_toks.items():
        shared = toks & s
        if not shared:
            continue
        sc = sum(math.log(N / df[t]) for t in shared)
        if name.startswith("engine ") and rel in tests[name][0]: sc += 20
        if name.startswith("numbered ") and name.endswith("(%s)" % rel): sc += 20  # (the test file itself)
        if tests[name][1].endswith(" " + rel): sc += 20  # (a test script itself)
        scores.append((sc, name, sorted(shared, key=lambda t: df[t])[:4]))
    scores.sort(reverse=True)
    return toks, scores[:TOP]


# The cases' last times, if this machine's kit has them: a script's, a scenario's, a command's seconds.
def load_times():
    kit = os.environ.get("QVR_KIT", os.path.join(TREE, "..", "..", "qvr-kit"))
    out = {}
    for line in read(os.path.join(kit, "scratch", "refactor", "case_times.tsv")).splitlines():
        w = line.split("\t")
        if len(w) > 6 and w[5].isdigit() and not line.startswith("#"):
            out.setdefault(w[1], int(w[5]))
            for script in re.findall(r"([\w-]+_test\.(?:sh|py|ps1))", w[6]):
                out.setdefault(script, int(w[5]))
    return out


TIMES = load_times()


def seconds_of(name):
    """A test's last time: a script's own (its case in the baseline: <x>_test.sh is "x"), an mp scenario's, a command's."""
    if name.startswith("numbered "):
        return None  # (its numbers: many cases)
    base = os.path.basename(name.split(" ")[-1])
    return next((TIMES[k] for k in (base, re.sub(r"_test\.(sh|py|ps1)$", "", base), re.sub(r"^vr_|_test$", "", base))
                 if k in TIMES), None)


def line_of(sc, n, sh, of=""):
    s = seconds_of(n)
    return "    %5.1f  %s%s%s%s" % (sc, tests[n][1], "   ~%d s" % s if s is not None else "", of,
                                   "   [%s]" % ", ".join(sh) if WHY else "")


if not files:
    git = lambda *a: subprocess.run(["git", "-C", TREE] + list(a), capture_output=True, text=True).stdout.split()
    files = sorted(set(git("diff", "--name-only", "origin/next...HEAD") + git("diff", "--name-only", "HEAD")))
    if not files:
        print("tests_for: no changed files (against origin/next); pass files")
picks = []  # (a changed file, its best tests)
for f in files:
    rel = rel_of(os.path.abspath(f) if os.path.exists(f) and os.path.isabs(f) else f)
    if rel in RULES:
        print("%s\n    RULE: %s" % (rel, RULES[rel]))
        continue
    if not rel.endswith(SRC_EXT) and not re.search(r"_test\.(sh|py|ps1)$", rel):
        if rel.startswith("Misc/quakevr/mp/"):
            print("%s\n    python Misc/quakevr/mp/mp_test.py suite (the harness; or --only the scenarios it touches)" % rel)
        elif not rel.endswith((".md", ".txt")):
            print("%s\n    (not source: no mapping; a smoke run if the game reads it)" % rel)
        continue
    toks, best = rank(rel)
    if best and not ALL:
        picks.append((rel, best))
        continue
    print("%s  (%d names)" % (rel, len(toks)))
    if not best:
        print("    no test names its commands, cvars or functions: a smoke run (map e1m1), and a test of your own")
    for sc, n, sh in best:
        print(line_of(sc, n, sh))
if picks:
    # Every file's best test first (the closest file's first), then every file's second, ...: a test once.
    short, seen = [], set()
    for k in range(TOP):
        for (sc, n, sh), rel in sorted(((best[k], rel) for rel, best in picks if len(best) > k), reverse=True):
            if n not in seen:
                seen.add(n)
                short.append((sc, n, sh, rel))
    left = len(short) - MAX
    short = short[:MAX]
    known_s = [s for s in (seconds_of(n) for _, n, _, _ in short) if s is not None]
    print("%d changed files with tests: the %d closest%s" % (
        len(picks), len(short), " (%d more with --all)" % left if left > 0 else ""))
    for sc, n, sh, rel in short:
        print(line_of(sc, n, sh, "   <- " + os.path.basename(rel)))
    print("their last times: %d s one after another (%d of %d known)" % (sum(known_s), len(known_s), len(short)))
