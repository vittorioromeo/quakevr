#!/usr/bin/env python3
"""merge_next.py -- the author's branch `next` into the Vulkan port, every working day (docs/vr-port/vulkan/DESIGN.md, 11).

  merge_next.py [--ref next]     in the tree it lies in, on a piece's branch: merges, sorts what came, builds, plays a short game, commits.
                                 Ends on what a person still has to do; exit 0: nothing; 1: the list; 2: it can't go on
  merge_next.py --dry [--ref X]  says all that and changes nothing
  merge_next.py --continue       after a person's part (conflicts mended, or what stopped the build): the rest
  merge_next.py --sort OLD NEW   only the sorting of what came between two commits
  merge_next.py --reference      then: the reference tree (vkref) to the merged commit, built; the golden scenes in which ported files draw, the
                                 reference masked to these files against this tree, and once more with a pack of own textures under the layer
                                 (--dry: only says which; --own <files>: files a piece is about to port, beside Quake/ported.txt)
  merge_next.py --selftest       the last commits of `next` that changed shaders, merged again into the port's form of what was before them; and made-up
                                 ones (a new text, a ported file, a new file ...), each must be sorted as it should; then whole merges with
                                 conflicts, an aborted one too, in a small repository of its own. Nothing of the tree is touched; one to two minutes

What comes in goes one of these ways:
  unported files              merged; what they newly ask of GL is counted, and must be known to the null GL (Quake/gl_null.c)
  a file of ported.txt        its hunks to scratch/merge_next/<owner>_<file>.diff: the owner's to port, or M1's the same day
  a shader's text             stays a string in C on `next`, is a file here (Quake/shaders/moved.txt): both ends of the change are written as files, then
                              laid over ours by shader_merge.py (B5's) once that is there, line by line until then. In C the empty strings stay
  a new shader's text         needs its line in moved.txt first: nothing is merged before
  a new file that names GL    needs a row of section 11
A merge that a person has to mend stays open (git's own state): mend the marked places, and git add or git rm a file that has a conflict but can't
have marks (one side deleted it); then --continue. After git merge --abort it can begin again.
"""
import argparse
import collections
import contextlib
import difflib
import functools
import io
import json
import os
import re
import subprocess
import sys
import tempfile
import time

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.dirname(HERE)]
import gl_inventory as inv  # noqa: E402
import ledger  # noqa: E402
import shader_move  # noqa: E402
from qvrtest import KIT  # noqa: E402
from qvr_paths import KIT_VULKAN_SDK  # noqa: E402

TREE = inv.TREE.replace("\\", "/")
AGENTS = "C:/OHWorkspace/qvr-agents"
BASH = "C:/Program Files/Git/bin/bash.exe"
SDK = os.environ.get("QVR_VULKAN_SDK") or os.environ.get("VULKAN_SDK") or KIT_VULKAN_SDK
OUT = TREE + "/scratch/merge_next"
STATE = OUT + "/state.json"
SHADERS = "Quake/shaders/"
CO = "Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>"
MARK = re.compile(r"^(?:<{7}|\|{7}|>{7}) ", re.M)
TO_WINDOW = {"gl_rmain.c", "gl_texmgr.c"}  # GL_PostProcess, and the palette's table that it reads: without both a masked scene never shows
GENERATED = [("Quake/vr/tunables/", "Misc/quakevr/includes/gen_tunable_areas.py")]  # a conflict there: next's side, then the generator


class Stop(Exception):
    pass


def git(*args, stdin=None, ok=(0,)):
    r = subprocess.run(["git", "-C", TREE, *args], input=stdin, capture_output=True, check=False)
    if r.returncode not in ok:
        raise Stop(f"git {' '.join(args[:3])}: {(r.stderr or r.stdout).decode(errors='replace').strip()[:600]}")
    return r.stdout.decode("utf-8", errors="replace")


def commit_of(ref):
    return git("rev-parse", "--verify", ref + "^{commit}").strip()


def short(commit):
    return commit[:10]


# ---- texts


def three_way(ours, base, theirs):
    """(text, conflicts): the change base -> theirs laid over ours."""
    if base == theirs:
        return ours, 0
    with tempfile.TemporaryDirectory() as t:
        names = []
        for name, text in (("ported", ours), ("before", base), ("next", theirs)):
            names.append(f"{t}/{name}")
            with open(names[-1], "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
        r = subprocess.run(["git", "merge-file", "-p", "--diff3", "-L", "ported", "-L", "before", "-L", "next", *names], capture_output=True, check=False)
    if not 0 <= r.returncode <= 127:
        raise Stop(f"git merge-file: {r.stderr.decode(errors='replace')}")
    return r.stdout.decode("utf-8"), r.returncode


class Side:
    """One commit: its files, and its shaders' strings by the lines of moved.txt."""

    def __init__(self, commit, table, like=None, but=()):
        """`like`: another side with the same files except `but`: they aren't read again."""
        self.commit, self.src = commit, shader_move.Sources(TREE, commit)
        if like:
            self.src.texts = {p: t for p, t in like.src.texts.items() if p not in but}
        self.mover = shader_move.Mover(self.src, shader_move.read_table(table))

    def strays(self, paths):
        """The shaders' texts in these files that no line of moved.txt names."""
        paths = sorted(p for p in paths if p.startswith("Quake/") and p.endswith(shader_move.CODE))
        self.src.fetch(paths)
        self.src.with_texts = lambda: [p for p in paths if self.read(p) is not None]
        return shader_move.strays(self.mover)

    def read(self, path):
        try:
            return self.src.read(path)
        except shader_move.Bad:
            return None

    def find(self, key):
        try:
            return self.src.find(*key)
        except shader_move.Bad:
            return None

    def emptied(self):
        return any((d := self.find(key)) and shader_move.is_empty(d) for key in self.mover.home)

    @functools.cached_property
    def files(self):
        """({file: the text that the strings give}, {file: why there is none})."""
        out, bad = {}, {}
        for f in self.mover.files:
            try:
                out[f] = self.mover.file(f)
            except shader_move.Bad as e:
                bad[f] = str(e)
        return out, bad

    def without_strings(self, path):
        """A C file with "" in the place of each text that has a file."""
        text = self.read(path)
        found = [d for key in self.mover.home if key[0] == path and (d := self.find(key)) and not shader_move.is_empty(d)]
        for d in sorted(found, key=lambda d: -d.span[0]):
            a, b = d.span
            new = ' {""}' if d.tokens[0].text == "{" else ' ""'
            if text[b : b + 1] == ";":
                b += re.match(r";[ \t]*(?://[^\n]*)?", text[b:]).end()
                new += ";"
            text = text[:a] + new + ("\n" if text[:b].rstrip(" \t").endswith("\\\n") else "") + text[b:]
        return text


@functools.lru_cache(maxsize=2)  # (the self-test asks for the same two again and again)
def side(commit, table):
    return Side(commit, table)


@functools.lru_cache(maxsize=1)
def gl_header():
    return inv.header_enums(TREE)[1]


@functools.lru_cache(maxsize=1)
def tree_headers():
    """The texts of the tree's headers (for the names that they give to a plain number)."""
    return [ledger.read(path) for _, path in ledger.header_paths()]


def shader_files(commit):
    """{file: text} of a commit's Quake/shaders."""
    names = git("ls-tree", "-r", "--name-only", commit, "--", SHADERS).split("\n")
    src = shader_move.Sources(TREE, commit)
    names = [n for n in names if n and "/forms/" not in n]
    src.fetch(names)
    return {n[len(SHADERS) :]: src.read(n) for n in names}


# ---- what comes


# hard: the merge can't be committed (or not begun) before that; the word says how still_open() sees that it's done
Todo = collections.namedtuple("Todo", "owner where what hard")


def conflicts_of(ours, new):
    """{path: "" when it gets marks, else why it can't have any}: all that git's own merge leaves to a person."""
    tree, *lines = git("merge-tree", "--write-tree", "--no-messages", "-z", ours, new, ok=(0, 1)).split("\0")
    stages, out = collections.defaultdict(set), {}
    for line in lines:
        if "\t" in line:
            what, path = line.split("\t", 1)
            stages[path].add(what[-1])  # 1: before, 2: ours, 3: next's
    for path, there in stages.items():
        if there == {"1", "2"}:
            out[path] = "deleted by next, changed here"
        elif there == {"1", "3"}:
            out[path] = "deleted here, changed by next"
        elif there >= {"2", "3"}:
            out[path] = "" if MARK.search(git("show", f"{tree}:{path}")) else "changed on both sides, and not a text that git can mark"
        else:
            out[path] = "moved or deleted on both sides"
    return out


class Plan:
    """All that a merge of `new` into `ours` does, worked out without touching a file."""

    def __init__(self, ours, new, old=None, ported=None):
        self.ours, self.new = ours, new
        self.old = old or git("merge-base", ours, new).strip()
        with open(f"{TREE}/{shader_move.TABLE}", encoding="utf-8") as f:  # (the file, not the commit: a line may have been added for this merge)
            table = f.read()
        self.status = {}
        for line in git("diff", "--name-status", "--no-renames", self.old, new).splitlines():
            what, path = line.split("\t", 1)
            self.status[path] = what[0]
        self.a, self.c = side(self.old, table), side(ours, table)
        self.b = Side(new, table, self.a, self.status)
        self.owners = ledger.Owners()
        self.ported = set(ledger.ported() if ported is None else ported)
        self.first, self.todo, self.notes = [], [], []  # first: before anything is merged
        self.put, self.conflicts, self.generate = {}, [], []  # path -> the text that the merge gets; paths left to a person
        self.unmarked = {}  # those of them that have no marks -> why
        self.counts = collections.Counter()

    def owner(self, path):
        rel = path[len("Quake/") :] if path.startswith("Quake/") else path
        return self.owners.of(rel) or "M1"

    def need(self, owner, where, what, hard=""):
        self.todo.append(Todo(owner, where, what, hard))

    # -- shaders

    def texts(self):
        """The shaders' texts: what `next` changed in its strings, as changes of our files."""

        def bare(line):
            return re.sub(r":\d+:", ":", line, count=1)

        known = {bare(x) for x in self.a.strays(self.status)}
        for x in self.b.strays(self.status):
            if bare(x) not in known:
                self.first.append(Todo("M1", x.split(" ")[0].rstrip(":"), x.split(": ", 1)[1] + ": give it one", "first"))
        (old, _), (new, bad) = self.a.files, self.b.files
        for f, why in bad.items():
            if f in old:
                self.first.append(Todo("M1", SHADERS + f, f"its line in moved.txt no longer fits next: {why}", "first"))
        changed = sorted(f for f in {*old, *new} if old.get(f) != new.get(f) and f != shader_move.NUMBERS and f not in bad)
        self.counts["texts"] = len(changed)
        self.counts["shaderlines"] = sum(
            line[0] in "+-" and line[:3] not in ("+++", "---")
            for f in changed
            for line in difflib.unified_diff(old.get(f, "").split("\n"), new.get(f, "").split("\n"), lineterm="", n=0)
        )
        self.emptied = self.c.emptied()
        self.changed_texts = changed
        if not self.emptied or not changed:
            return
        mine = shader_files(self.ours)
        out, wrong, hand = dict(mine), {}, []
        if os.path.isfile(f"{HERE}/shader_merge.py"):
            import shader_merge
            import shader_port

            try:
                sides = [{f: t for f, t in shader_port.ported(s, bare=True)[0].items() if f not in shader_port.OURS} for s in (old, new)]
            except shader_port.Bad as e:
                self.first.append(Todo("M1", SHADERS, f"shader_port.py's rules don't take next's text: {e}", "first"))
                return
            out, wrong, _ = shader_merge.merge(mine, *sides)
            hand = [(f, n, x) for f in out for n, x in shader_merge.by_hand(out[f]) if x not in mine.get(f, "")]
        else:
            for f in changed:
                text, n = three_way(mine.get(f, ""), old.get(f, ""), new.get(f, ""))
                out[f] = text
                if n:
                    wrong[f] = n
        for f in sorted({*out, *mine}):
            if out.get(f, "") != mine.get(f, ""):
                self.put[SHADERS + f] = out.get(f, "")
        for f, n in wrong.items():
            self.conflicts.append(SHADERS + f)
            self.need(self.owner(SHADERS + f), SHADERS + f, f"{n} places of next's change don't fit ours: marked in the file", "marks")
        for f, n, x in hand:
            self.need(self.owner(SHADERS + f), f"{SHADERS}{f}:{n}", f"asks in OpenGL's way, to be ported by hand: {x}")
        if os.path.isfile(f"{HERE}/shader_same.py"):
            self.need("M1", SHADERS, "texts changed: shader_same.py over them")
        for f in changed:
            if f not in new:
                self.need("M1", SHADERS + f, "next has this text no more: the file, its programs and its line in moved.txt can go")

    def strings(self, paths):
        """The C files with texts in them: merged as if both sides of `next` had the empty strings that ours has."""
        if not self.emptied:
            return
        for path in sorted({key[0] for key in self.c.mover.home} & set(paths)):
            ours, a, b = self.c.read(path), self.a.read(path), self.b.read(path)
            if None in (ours, a, b):
                continue
            text, n = three_way(ours, self.a.without_strings(path), self.b.without_strings(path))
            self.put[path] = text
            self.unmarked.pop(path, None)
            if path in self.conflicts:
                self.conflicts.remove(path)
            if n:
                self.conflicts.append(path)

    # -- code

    def code(self, status):
        """What `next` changed in C and C++, by who has to do something about it."""
        paths = [p for p in status if p.startswith("Quake/") and p.endswith(inv.EXTS) and not re.search(r"/(external|thirdparty)/", p)]
        for side, gone in ((self.a, "A"), (self.b, "D")):
            side.src.fetch([p for p in paths if status[p] != gone])
        null = self.c.read("Quake/gl_null.c") or ""
        tables = [set(re.findall(r"\bx\([^,()]+,\s*(\w+),", s.read("Quake/glquake.h") or "")) for s in (self.a, self.b)]
        fresh = {"gl" + n for n in tables[1] - tables[0]}
        gained = {}
        for path in paths:
            rel = path[len("Quake/") :]
            was, now = (gl_uses(s.read(path) if status[path] != gone else None, rel, gl_header()) for s, gone in ((self.a, "A"), (self.b, "D")))
            more = now - was
            if rel in self.ported:
                self.of_ported(path, rel, status[path], more)
                continue
            if status[path] == "D" and self.owners.files.get(rel):
                self.need("M1", path, f"next has deleted it: out of {self.owners.files[rel][0]}'s row in section 11")
            if not more:
                continue
            fresh |= {re.sub(r"^GL_(\w+?)Func$", r"gl\1", n) for n in more if re.match(r"gl[A-Z]|GL_\w+Func$", n)}
            self.counts["uses"] += sum(more.values())
            said = ", ".join(n + (f" x{c}" if c > 1 else "") for n, c in more.most_common(6)) + (" ..." if len(more) > 6 else "")
            gained[path] = said
            if self.owners.of(rel) is None and rel not in ledger.NOT_COUNTED:
                self.need("M1", path, f"{'a new file' if status[path] == 'A' else 'a file'} that names GL ({said}) and no row of section 11 owns: give it to one")
        for path, said in gained.items():
            self.notes.append(f"new uses of GL, nothing to do: {path} ({self.owner(path)}'s): {said}")
        if null:
            for name in sorted(n for n in fresh if not re.search(rf"\b{n}\b", null)):
                self.need("M1", "Quake/gl_null.c", f"the null GL has no {name}, which came with next: give it an empty body", f"null {name}")
        changed = [p for p in paths if p.endswith((".h", ".hpp")) and status[p] != "D" and p[6:] not in ledger.NOT_COUNTED | ledger.NO_TEXTURES]
        numbers = ledger.aliases([*tree_headers(), *(self.b.read(p) or "" for p in changed)]) if changed else []
        for path in changed:
            old, new = ({n for _, n in ledger.plain_in(inv.File(s.read(path) or "", path[6:]), numbers)} for s in (self.a, self.b))
            for name in sorted(new - old):
                self.need(self.owner(path), path, f"{name}: a texture or framebuffer as a plain number, new in a shared header (ledger.py --headers)")

    def of_ported(self, path, rel, status, more):
        owner = self.owner(path)
        diff = git("diff", "--no-renames", self.old, self.new, "--", path)
        if path in {key[0] for key in self.c.mover.home}:  # (the texts go their own way)
            a, b = (s.without_strings(path) if s.read(path) is not None else "" for s in (self.a, self.b))
            if a == b:
                return
            diff = "\n".join(difflib.unified_diff(a.split("\n"), b.split("\n"), path, path, lineterm="")) + "\n"
        hunks = diff.count("\n@@") + diff.startswith("@@")
        lines = sum(x[:1] in "+-" and x[:3] not in ("+++", "---") for x in diff.split("\n"))
        self.counts["portedhunks"] += hunks
        self.counts["portedlines"] += lines
        where = f"{OUT}/{owner}_{rel.replace('/', '_')}.diff"
        self.put[where] = diff
        said = f"ported, next changed {hunks} places ({lines} lines): {where}: "
        if status == "D":
            self.need(owner, path, said + "deleted there: out of ported.txt, and what replaces it?", "ported")
        elif path in self.conflicts:
            self.need(owner, path, said + "they don't fit ours", "staged" if path in self.unmarked else "marks")
        elif more:
            self.need(owner, path, said + f"they call GL ({', '.join(sorted(more))}): to be ported", "gl " + " ".join(sorted(more)))
        else:
            self.need(owner, path, said + "merged by themselves, no GL in them: read them once")

    # -- all

    def make(self):
        self.commits = int(git("rev-list", "--count", f"{self.old}..{self.new}"))
        status = self.status
        self.counts["files"] = len(status)
        self.texts()
        if self.first:
            return self
        found = conflicts_of(self.ours, self.new)
        self.conflicts += found
        self.unmarked = {p: why for p, why in found.items() if why}
        self.strings(status)
        for folder, script in GENERATED:
            mine = [p for p in self.conflicts if p.startswith(folder) and p not in self.unmarked]
            if mine:
                self.generate.append((script, mine))
                self.conflicts = [p for p in self.conflicts if p not in mine]
                self.notes.append(f"{len(mine)} generated files of {folder} disagree: next's side, then {os.path.basename(script)}")
        self.code(status)
        for p in self.conflicts:
            if p in self.unmarked:
                self.need(self.owner(p), p, f"conflict without marks: {self.unmarked[p]}: put it right, then git add it (or git rm)", "staged")
            elif not p.startswith(SHADERS) and p[len("Quake/") :] not in self.ported:
                self.need(self.owner(p), p, "conflict: marked in the file", "marks")
        self.quiet = len(status) - len({t.where.split(":")[0] for t in self.todo} & set(status))
        return self

    def say(self):
        c = self.counts
        print(f"next {short(self.old)}..{short(self.new)}: {self.commits} commits, {c['files']} files")
        print(f"  shaders' texts changed: {c['texts']} ({c['shaderlines']} lines); ported files: {c['portedhunks']} places, {c['portedlines']} lines; new uses of GL in unported files: {c['uses']}")
        if not self.first:
            print(f"  {self.quiet} files need nothing")
        for n in self.notes:
            print("  " + n)


def gl_uses(src, rel, header):
    """Every name of GL's in a file's code, as ledger.py counts them. `src` None: there is no such file."""
    if src is None or not inv.RELEVANT.search(src):
        return collections.Counter()
    f = inv.File(src, rel)
    out = collections.Counter(m.group(1) for m in inv.NAME.finditer(f.code) if m.group(1) in header)
    out.update(m.group(0) for m in inv.FUNC.finditer(f.code))
    out.update(m.group(1) for m in ledger.WRAPPER.finditer(f.code))
    out.update(s for _, s in f.strings if inv.FETCHED.match(s))
    return out


def say_todo(todo):
    print(f"\nTO DO by a person: {len(todo) or 'nothing'}")
    for i, t in enumerate(sorted(todo, key=lambda t: not t.hard), 1):
        print(f"  {i} [{t.owner}]{' FIRST' if t.hard else ''} {t.where}: {t.what}")


# ---- doing it


def write(path, text):
    full = path if os.path.isabs(path) or path[1:2] == ":" else f"{TREE}/{path}"
    os.makedirs(os.path.dirname(full), exist_ok=True)
    crlf = False
    if os.path.isfile(full):
        with open(full, "rb") as f:
            crlf = b"\r\n" in f.read()
    with open(full, "w", encoding="utf-8", newline="\r\n" if crlf else "\n") as f:
        f.write(text)


def run(name, cmd, log):
    t0 = time.time()
    r = subprocess.run(cmd, cwd=TREE, env=dict({"SLOTS": "6"}, **os.environ), stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8", errors="replace", check=False)
    write(f"{OUT}/{log}", r.stdout)
    print(f"{name}: {'ok' if r.returncode == 0 else 'FAILED'} ({time.time() - t0:.0f} s; {OUT}/{log})", flush=True)
    if r.returncode:
        found = [x for x in r.stdout.split("\n") if re.search(r"error|FAIL|refused|undefined|GL's, in a ported", x)]
        print("\n".join("    " + x[:220] for x in (found or r.stdout.strip().split("\n")[-6:])[:12]))
    return r.returncode == 0


def on_disk(path):
    """A file of the tree, or None."""
    if not os.path.isfile(f"{TREE}/{path}"):
        return None
    with open(f"{TREE}/{path}", encoding="utf-8", errors="replace") as f:
        return f.read()


def merging():
    """The commit that an open merge brings, or ""."""
    return git("rev-parse", "-q", "--verify", "MERGE_HEAD", ok=(0, 1)).strip()


def unmerged():
    """The files that git waits for a person's git add or git rm of."""
    return {x.split("\t", 1)[1] for x in git("ls-files", "-u", "-z").split("\0") if x}


def is_in(commit):
    return git("merge-base", commit, "HEAD").strip() == commit


def dirty():
    return [x[3:] for x in git("status", "--porcelain", "--untracked-files=no").splitlines()]


def save(state):
    os.makedirs(OUT, exist_ok=True)
    with open(STATE, "w", encoding="utf-8") as f:
        json.dump(state, f, indent=1)


def saved():
    """What the last start() left for go_on(), or None."""
    if not os.path.isfile(STATE):
        return None
    with open(STATE, encoding="utf-8") as f:
        return json.load(f)


def put_aside(state):
    os.replace(STATE, f"{OUT}/aborted.json")
    return f"the merge of next {short(state['new'])} was aborted: nothing of it is in this branch"


def still_open(t):
    """Is what a FIRST item asks for still to do? (A good build doesn't tell: a ported file that next deleted builds as well.)"""
    kind, _, names = t.hard.partition(" ")
    text, rel = on_disk(t.where), t.where[len("Quake/") :]
    if kind == "marks":
        return bool(MARK.search(text or ""))
    if kind == "staged":
        return t.where in unmerged()
    if kind == "null":
        return not re.search(rf"\b{names}\b", text or "")
    if kind == "ported":
        return rel in ledger.ported()
    if kind == "gl":
        return rel in ledger.ported() and bool({*names.split()} & {*gl_uses(text, rel, gl_header())})
    return True


def lost_beside(marked, now):
    """The lines that stood outside the marks and aren't in the mended file: gone when one side's file is taken whole."""
    beside, inside = collections.Counter(), False
    for line in marked.split("\n"):
        if line.startswith("<<<<<<< "):
            inside = True
        elif line.startswith(">>>>>>> "):
            inside = False
        elif not inside and line.strip():
            beside[line.strip()] += 1
    return list((beside - collections.Counter(x.strip() for x in now.split("\n"))).elements())


def start(args):
    branch = git("rev-parse", "--abbrev-ref", "HEAD").strip()
    if not args.dry:
        state = saved()
        if merging():
            raise Stop("a merge is open here: --continue (or git merge --abort)")
        if state and is_in(state["new"]):
            raise Stop("the last merge hasn't passed its build yet: --continue")
        if state:
            print(put_aside(state))
        if branch in ("next", "master", "agent/vulkan", "HEAD"):
            raise Stop(f"this tree is on {branch}: merge on a piece's branch, vk_land.sh lands it")
        changed = [p for p in dirty() if p != shader_move.TABLE]
        if changed:
            raise Stop(f"uncommitted changes: {', '.join(changed[:5])}")
    ours, new = commit_of("HEAD"), commit_of(args.ref)
    if git("merge-base", ours, new).strip() == new:
        print(f"{args.ref} {short(new)} is in already: nothing to merge")
        return 0
    plan = Plan(ours, new).make()
    plan.say()
    if plan.first or args.dry:
        say_todo(plan.first + plan.todo)
        print("nothing is changed" + ("" if args.dry else ": first the lines above, then again"))
        return 1 if plan.first or plan.todo else 0
    for path, text in plan.put.items():
        if path.startswith(OUT):
            write(path, text)
    subprocess.run(["git", "-C", TREE, "merge", "--no-ff", "--no-commit", new], capture_output=True, check=False)
    if not merging():
        raise Stop(f"git merge {short(new)} didn't begin: run it by hand to see why")
    save(dict(old=plan.old, new=plan.new, conflicts=plan.conflicts, unmarked=plan.unmarked, generate=plan.generate, todo=plan.todo, commits=plan.commits,
              counts=plan.counts, texts=plan.changed_texts, committed=False))
    for path, text in plan.put.items():
        if not path.startswith(OUT):
            write(path, text)
            if path not in plan.conflicts:
                git("add", "--", path)
    for path in plan.conflicts:
        if path not in plan.unmarked:
            write(marked_copy(new, path), on_disk(path) or "")
    if plan.conflicts:
        say_todo(plan.todo)
        print("the merge is open: do what is FIRST, then merge_next.py --continue")
        return 1
    return finish(saved())


def marked_copy(new, path):
    return f"{OUT}/marked_{short(new)}/{path}"


def finish(state):
    """The merge lies in the tree, open, maybe with conflicts that a person has mended by now: what is made from it, the commit."""
    marked = [p for p in state["conflicts"] if p not in state["unmarked"]]
    waiting = unmerged() - {p for _, paths in state["generate"] for p in paths}
    left = sorted(p for p in {*marked, *waiting} if MARK.search(on_disk(p) or ""))
    undecided = sorted(waiting - {*marked, *left})
    if left or undecided:
        say_todo([t for t in (Todo(*t) for t in state["todo"]) if t.where in left + undecided])
        raise Stop("; ".join(([f"marks are left in {', '.join(left)}"] if left else []) + ([f"neither git add nor git rm yet: {', '.join(undecided)}"] if undecided else [])))
    if marked:
        git("add", "-A", "--", *(p for p in marked if p in waiting or on_disk(p) is not None))
    tool = [sys.executable, "-B"]
    good = True
    for script, paths in state["generate"]:
        ours = sorted(unmerged() & set(paths))
        if ours:
            git("checkout", "--theirs", "--", *ours)
        good = good and run(os.path.basename(script), [*tool, f"{TREE}/{script}"], "generate.log")
        if good:
            git("add", "--", *paths)
    good = good and run("the shaders' files and numbers", [*tool, f"{HERE}/shader_move.py"], "shaders.log")
    if good and state["texts"] and os.path.isfile(f"{HERE}/shader_port.py"):  # (B5's patches are the differences from the rules' texts)
        good = (run("next's texts as files", [*tool, f"{HERE}/shader_move.py", "--ref", state["new"], "--out", f"{OUT}/texts"], "texts.log")
                and run("the port's own changes of them", [*tool, f"{HERE}/shader_port.py", "--old", f"{OUT}/texts", "--record"], "record.log"))
    if not good or not run("shader_move.py --check", [*tool, f"{HERE}/shader_move.py", "--check"], "check.log"):
        print("the merge isn't done: mend that, then merge_next.py --continue")
        return 1
    git("add", "-u")
    git("add", "-A", "--", SHADERS, "Misc/quakevr/vulkan")
    owner = {t[1]: t[0] for t in state["todo"]}
    for p in marked:
        copy = marked_copy(state["new"], p)
        if os.path.isfile(copy):
            with open(copy, encoding="utf-8") as f:
                gone = lost_beside(f.read(), on_disk(p) or "")
            if gone:
                state["todo"].append(Todo(owner.get(p, "M1"), p, f"{len(gone)} lines that stood outside the marks are gone (one side's file taken whole?), "
                                          f"see git show --remerge-diff: {' / '.join(x[:90] for x in gone[:3])}", ""))
    c = state["counts"]
    text = (f"Merge next {short(state['new'])}: {state['commits']} commits, {c['files']} files\n\n{c.get('texts', 0)} shader texts, {c.get('portedhunks', 0)} places "
            f"in ported files, {c.get('uses', 0)} new uses of GL in unported ones (merge_next.py)\n\n{CO}\n")
    if merging():
        git("commit", "-q", "-F", "-", stdin=text.encode())
    else:  # (a person has committed the merge)
        mended(state)
    state["committed"] = True
    save(state)
    return prove(state)


def mended(state):
    if dirty():
        git("commit", "-q", "-a", "-F", "-", stdin=f"Mended after merging next {short(state['new'])}\n\n{CO}\n".encode())


def prove(state):
    """The build and a short game, of the committed merge: the checks look at what differs from `next`, and must not count what came from there."""
    good = run("build", [BASH, f"{KIT}/build.sh", os.path.basename(TREE)], "build.log")
    good = good and run("a short game", [sys.executable, f"{KIT}/check.py", os.path.basename(TREE), "--no-build", "--only", "^$"], "play.log")
    todo = [t for t in (Todo(*t) for t in state["todo"]) if not t.hard or still_open(t)]
    if good:
        os.replace(STATE, f"{OUT}/last.json")
    say_todo(todo)
    print(f"next {short(state['new'])} is merged and committed; the last commit: {git('log', '-1', '--format=%h %s').strip()}")
    print("now: merge_next.py --reference" if good else "it doesn't pass yet: mend it, then merge_next.py --continue (commits the mends, builds again)")
    return 1 if todo or not good else 0


def go_on():
    state, coming = saved(), merging()
    if not state:
        raise Stop(f"the open merge of {short(coming)} isn't merge_next.py's: finish or abort it by hand" if coming else "no merge is open here")
    if coming and coming != state["new"]:
        raise Stop(f"the open merge is of {short(coming)}, merge_next.py's was of next {short(state['new'])}: finish or abort it by hand first")
    if not coming and not is_in(state["new"]):
        raise Stop(put_aside(state) + ". Begin it again: merge_next.py")
    if not state["committed"]:
        return finish(state)
    mended(state)
    return prove(state)


# ---- the reference


def landed():
    with open(f"{TREE}/docs/vr-port/vulkan/PROGRESS.md", encoding="utf-8") as f:
        return set(re.findall(r"^\|[^|]*\| (\w+) \| [0-9a-f]{7,}", f.read(), re.M))


def scenes_of(files, label):
    """The scenes in which one of these files draws, by a counted set of the reference (golden.py record --count)."""
    import golden

    drew = {s: set(r.get("drew") or {}) for s, r in golden.scene_records(label).items()}
    if not any(drew.values()):
        raise Stop(f"the set {label} doesn't say which files draw: golden.py record --tree vkref --label {label} --count")
    return sorted(s for s, names in drew.items() if names & {f.lower() for f in files})


def reference(args):
    ref = f"{AGENTS}/{args.ref_tree}"
    merged = git("merge-base", "HEAD", args.ref).strip()

    def there(*a, ok=(0,)):
        r = subprocess.run(["git", "-C", ref, *a], capture_output=True, text=True, encoding="utf-8", errors="replace", check=False)
        if r.returncode not in ok:
            raise Stop(f"{args.ref_tree}: git {a[0]}: {(r.stderr or r.stdout).strip()[:400]}")
        return r.stdout.strip()

    stands = there("merge-base", "HEAD", args.ref)
    good = True
    if stands == merged:
        print(f"the reference {args.ref_tree} stands at {short(merged)}, with ours on top: {there('diff', '--shortstat', merged, 'HEAD')}")
    elif there("merge-base", stands, merged) != stands:
        raise Stop(f"the reference {args.ref_tree} stands at {short(stands)}, which this tree hasn't merged: it is at {short(merged)}")
    elif args.dry:
        print(f"the reference {args.ref_tree} stands at {short(stands)}, the merged commit is {short(merged)}: it would move there")
    else:
        if there("status", "--porcelain", "--untracked-files=no"):
            raise Stop(f"{args.ref_tree} has uncommitted changes")
        # (a merge, not a rebase: the commits that GL_NUMBERS.md and the golden sets name stay. The tree is the same)
        there("merge", "--no-ff", "-q", "-m", f"The reference to next {short(merged)}", "-m", CO, merged, ok=(0, 1))
        marked = there("diff", "--name-only", "--diff-filter=U").split()
        if marked:
            raise Stop(f"the merge into {args.ref_tree} is open, marked: {', '.join(marked)}. Mend it there, git commit --no-edit, then --reference again")
        print(f"the reference {args.ref_tree} moved to {short(merged)}")
    # (built whenever it isn't the commit that was built last: a person may have finished its merge)
    head, last = there("rev-parse", "HEAD"), f"{OUT}/{args.ref_tree}_built"
    if not args.dry and not (os.path.isfile(last) and open(last, encoding="utf-8").read() == head):
        good = run("its build", [BASH, f"{KIT}/build.sh", args.ref_tree], "reference_build.log")
        if good:
            write(last, head)
    files = ledger.ported() + args.own
    if not files:
        print("no ported file yet: no golden scene to compare")
        return 0 if good else 1
    if TO_WINDOW - set(files):  # (else the pictures hold what the loading screen left there, on the reference's side, or nothing, and compare that)
        print(f"no golden scene proves anything yet: {', '.join(sorted(TO_WINDOW - set(files)))}, needed to bring a scene into the window, is neither ported nor named with --own")
        return 0 if good and not args.own else 1
    scenes = scenes_of([f for f in files if f not in TO_WINDOW] or files, args.scenes_from)  # (those two draw in all of them)
    if not scenes:
        raise Stop(f"no scene of {args.scenes_from} draws any of {', '.join(files)}")
    print(f"files that are ported{' or asked for' if args.own else ''}: {len(files)}; they draw in {len(scenes)} scenes: {' '.join(scenes)}")
    eyes = "E2" in landed()
    only = "^(" + "|".join(scenes) + ")$"
    name = short(merged)[:7]
    record = [sys.executable, f"{HERE}/golden.py", "record", "--jobs", str(args.jobs), "--only", only] + ([] if eyes else ["--flat"])
    judge = [sys.executable, f"{HERE}/golden.py", "compare", f"m_{name}_ref", "", "--allow-empty", "--only", only] + ([] if eyes else ["--flat"])
    mask = ["--files", f"{TREE}/Quake/ported.txt", *args.own]
    tree = ["--tree", args.tree] + (mask if args.tree == args.ref_tree else [])
    steps = [("the reference, masked", [*record, "--tree", args.ref_tree, "--label", f"m_{name}_ref", *mask], "golden_ref.log")]
    kinds = [("", [])] + ([("_single", ["--single"])] if eyes else [])
    for end, more in kinds:
        steps += [(f"this tree{end}", [*record, *tree, "--label", f"m_{name}{end}", *more], f"golden{end}.log"),
                  (f"compared{end}", [x or f"m_{name}{end}" for x in judge], f"compare{end}.log")]
    if "B2" in landed():  # (the core that reads a pack: before it there is nothing to run the layer on)
        pack = f"{OUT}/own"
        layer = ["VK_ADD_LAYER_PATH=" + SDK + "/Bin", "VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation", "VK_LOADER_LAYERS_DISABLE=~implicit~", "VK_LAYER_VALIDATE_SYNC=1",
                 "VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC=1"]
        steps += [("a pack of own textures", [sys.executable, f"{HERE}/pack.py", "--platform", "pc", "--textures", "own", "--out", pack, "--stamp", f"{pack}.stamp"], "pack_own.log"),
                  ("this tree with it, under the layer", [*record, *tree, "--label", f"m_{name}_own", f"--extra-args=-vkdebug -vkpack {pack}/shaders.qvkpack", "--to-end",
                                                          "--expect", r"vk validation: 0 errors", "--env", *layer], "golden_own.log"),
                  ("compared, own textures", [x or f"m_{name}_own" for x in judge], "compare_own.log")]
    else:
        print("B2 hasn't landed: no run with a pack of own textures under the layer")
    for title, cmd, log in steps:
        if args.dry:
            print(f"  {title}: {' '.join(cmd[1:])}")
        else:
            fine = run(title, cmd, log)
            with open(f"{OUT}/{log}", encoding="utf-8") as f:
                said = f.read()
            if not fine and "record" in cmd:  # (a scene may well be black behind the mask, if it is on both sides: the comparison judges that)
                fine = all(re.fullmatch(r"\S+ is black \(mean [\d.]+\)", x) for line in re.findall(r"PROBLEM: (.*)", said) for x in line.split("; ")) and "PROBLEM: " in said
                print("    black pictures alone: " + ("the comparison judges them" if fine else "no"))
            shows = re.search(r": (\d+) passed, (\d+) failed(?:, (\d+) empty)?", said) if "compare" in cmd else None
            if shows:
                print(f"    {shows[1]} pictures passed, {shows[2]} failed, {shows[3] or 0} black on both sides")
                fine = fine and shows[1] != "0"
            good = good and fine
    print("reference: " + ("nothing was run" if args.dry else "PASSED" if good else "FAILED"))
    return 0 if good else 1


# ---- the self-test


def made_up(parent, changes, parents=()):
    """A commit that no branch has: `parent` with some files changed ({path: text, or None for deleted})."""
    index = f"{OUT}/index_{os.getpid()}"
    env = dict(os.environ, GIT_INDEX_FILE=index)

    def g(*a, stdin=None):
        r = subprocess.run(["git", "-C", TREE, *a], input=stdin, env=env, capture_output=True, check=False)
        if r.returncode:
            raise Stop(f"git {a[0]}: {r.stderr.decode(errors='replace')[:300]}")
        return r.stdout.decode().strip()

    g("read-tree", parent)
    for path, text in changes.items():
        if text is None:
            g("update-index", "--force-remove", path)
        else:
            blob = g("hash-object", "-w", "--stdin", stdin=text.encode("utf-8"))
            g("update-index", "--add", "--cacheinfo", f"100644,{blob},{path}")
    who = [x for p in (parent, *parents) for x in ("-p", p)]
    return g("commit-tree", g("write-tree"), *who, "-m", "made up for merge_next.py --selftest")


def merges():
    """[(name, what is wrong or "")]: start and go_on themselves, in a small repository of their own; the scripts and the build are left out."""
    gl_header()  # (of the real tree)
    keep = {n: globals()[n] for n in ("TREE", "OUT", "STATE", "run")}
    keep_ported, out = ledger.PORTED, []
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as folder:
        tree = folder.replace("\\", "/")
        globals().update(TREE=tree, OUT=f"{tree}/scratch/merge_next", STATE=f"{tree}/scratch/merge_next/state.json", run=lambda name, cmd, log: True)
        ledger.PORTED = f"{tree}/Quake/ported.txt"
        lines = [f"int line{i};" for i in range(30)]
        base = {"Quake/a.c": "\n".join(lines) + "\n", "Quake/b.c": "int b;\n", "Quake/r_sprite.c": "int sprite;\n", "Quake/ported.txt": "r_sprite.c\n", shader_move.TABLE: "",
                "Misc/quakevr/vulkan/tool.txt": "a tool\n", ".gitignore": "scratch/\n"}

        def commit(files):
            for path, text in files.items():
                git("rm", "-q", "--", path) if text is None else write(path, text)
            git("add", "-A")
            git("commit", "-q", "-m", "made up")
            return commit_of("HEAD")

        def call(fn, *args):
            """(exit code or None when it stopped, what it said)"""
            said = io.StringIO()
            with contextlib.redirect_stdout(said):
                try:
                    code = fn(*args)
                except Stop as e:
                    code = None
                    print(e)
            return code, said.getvalue()

        def begin(theirs, ours):
            git("checkout", "-q", "-f", "-B", "theirs", first)
            new = commit(theirs)
            git("checkout", "-q", "-B", "trial", first)
            commit(ours)
            return new, call(start, argparse.Namespace(ref=new, dry=False))

        def judge(name, *steps):
            """steps: (what came back, the code wanted, a part of what it says; !part: not that)"""
            bad = [f"exit {got[0]} and {got[1].strip()[-300:]!r}, not {code} with {part!r}" for got, code, part in steps
                   if got[0] != code or (part[1:] in got[1] if part[:1] == "!" else part not in got[1])]
            out.append((name, bad[0] if bad else ""))

        def edited(**at):
            return "\n".join(at.get(f"line{i}", x) for i, x in enumerate(lines)) + "\n"

        try:
            git("init", "-q", "-b", "trial")
            for key, value in (("user.name", "selftest"), ("user.email", "selftest@localhost"), ("core.autocrlf", "false"), ("commit.gpgsign", "false"), ("rerere.enabled", "false")):
                git("config", key, value)
            first = commit(base)
            theirs, ours = edited(line5="next5"), edited(line5="ours5", line25="ours25")

            new, begun = begin({"Quake/a.c": theirs}, {"Quake/a.c": ours})
            early = call(go_on)
            write("Quake/a.c", edited(line5="both5", line25="ours25"))
            judge("a conflict: open while marks are left, then committed", (begun, 1, "conflict: marked in the file"), (early, None, "marks are left in Quake/a.c"),
                  (call(go_on), 0, "TO DO by a person: nothing"), ((is_in(new), ""), True, ""))
            begun = begin({"Quake/a.c": theirs}, {"Quake/a.c": ours})[1]
            write("Quake/a.c", theirs)
            judge("... mended with next's whole file: our line elsewhere is missed", (begun, 1, "FIRST"), (call(go_on), 1, "1 lines that stood outside the marks are gone"))

            new, begun = begin({"Quake/b.c": None}, {"Quake/b.c": "int b, ours;\n"})
            early = call(go_on)
            git("rm", "-q", "--", "Quake/b.c")
            judge("a file that next deleted and ours changed: open until it is staged", (begun, 1, "deleted by next, changed here"), (early, None, "neither git add nor git rm yet: Quake/b.c"),
                  (call(go_on), 0, "TO DO by a person: nothing"), ((is_in(new), ""), True, ""))
            begun = begin({"Quake/r_sprite.c": None}, {"Quake/r_sprite.c": "int ported;\n"})[1]
            git("add", "--", "Quake/r_sprite.c")
            judge("... a ported one, kept: still in the list after the build", (begun, 1, "deleted there"), (call(go_on), 1, "deleted there: out of ported.txt"))

            new, begun = begin({"Quake/a.c": theirs}, {"Quake/a.c": ours})
            git("merge", "--abort")
            after = call(go_on)
            judge("a merge that was aborted isn't called merged, and can begin again", (begun, 1, "FIRST"), (after, None, "was aborted"), ((is_in(new), ""), False, ""),
                  (call(go_on), None, "no merge is open"), (call(start, argparse.Namespace(ref=new, dry=False)), 1, "conflict: marked in the file"))
            git("merge", "--abort")
            judge("... begun again without --continue", (call(start, argparse.Namespace(ref=new, dry=False)), 1, "was aborted"))
            git("merge", "--abort")
            other = made_up(first, {"Quake/a.c": edited(line5="other5")})
            git("merge", "--no-commit", "--no-ff", other, ok=(0, 1))
            judge("... and another merge begun by hand isn't taken for it", (call(go_on), None, "finish or abort it by hand"))
        finally:
            globals().update(keep)
            ledger.PORTED = keep_ported
    return out


def selftest(args):
    os.makedirs(OUT, exist_ok=True)
    base = commit_of(args.ref)
    src = shader_move.Sources(TREE, base)
    wrong = 0

    def text(path):
        return src.read(path)

    def change(path, old, new):
        t = text(path)
        if old not in t:
            raise Stop(f"{path} of {args.ref} has no {old!r} any more: change the self-test")
        return {path: t.replace(old, new, 1)}

    def case(name, changes, judge, ours=None, ported=()):
        nonlocal wrong
        plan = Plan(ours or strings_out, made_up(base, changes), ported=ported).make()
        why = judge(plan)
        wrong += bool(why)
        print(f"{'FAIL' if why else 'PASS'} {name}{': ' + why if why else ''}", flush=True)
        if why:
            plan.say()
            say_todo(plan.first + plan.todo)

    def expect(*wanted, put=(), hard=None):
        """The to-do list has these (owner, a part of its line) and no other; the merge writes these texts: (path, a part of it, or !part)."""

        def judge(plan):
            lines = [f"[{t.owner}] {t.where}: {t.what}" for t in plan.first + plan.todo]
            for owner, part in wanted:
                hit = [x for x in lines if x.startswith(f"[{owner}]") and part in x]
                if not hit:
                    return f"no line for {owner} with {part!r}"
                lines = [x for x in lines if x not in hit]
            if lines:
                return "a line too many: " + lines[0]
            if hard is not None and any(t.hard for t in plan.first + plan.todo) != hard:
                return "it should stop the merge" if hard else "it stops the merge"
            for path, part in put:
                have = plan.put.get(path)
                if have is None or (part[0] == "!" and part[1:] in have) or (part[0] != "!" and part not in have):
                    return f"{path} doesn't get {part!r}"
            return ""

        return judge

    with open(f"{TREE}/{shader_move.TABLE}", encoding="utf-8") as f:
        table = f.read()

    def as_ours(whole):
        """A commit of `next` as the port has it: the strings out, the texts as files. (The tree's own state may be before or after that.)"""
        files = whole.files[0]
        if os.path.isfile(f"{HERE}/shader_port.py"):
            import shader_port

            files = shader_port.ported(files, bare=True)[0]
        out = {SHADERS + f: t for f, t in files.items()}
        out.update({path: whole.without_strings(path) for path in {key[0] for key in whole.mover.home} if whole.read(path) is not None})
        return out

    whole = side(base, table)
    if whole.files[1]:
        raise Stop(f"{shader_move.TABLE} doesn't fit {args.ref}: {next(iter(whole.files[1].values()))}")
    out = {**as_ours(whole), shader_move.TABLE: table}
    strings_out = made_up(base, out)

    # What really came: the last ten commits that touched the headers full of texts, merged into the port's form of what was before them. Ours has no change of
    # its own there, so the end must be the port's form of `next`, to the byte.
    homes = sorted({key[0] for key in whole.mover.home if re.search(r"gl_shaders\.h|vr_glsl", key[0])})
    before = commit_of(git("log", "--no-merges", "-10", "--format=%H", base, "--", *homes).split()[-1] + "~1")
    then = as_ours(side(before, table))
    plan = Plan(made_up(before, {**then, shader_move.TABLE: table}), base, ported=()).make()
    got = {p: plan.put.get(p, then.get(p, "")) for p in {*out, *then} if p not in (shader_move.TABLE, SHADERS + shader_move.NUMBERS)}
    off = sorted(p for p, t in got.items() if t != out.get(p, ""))
    texts = sum(p.startswith(SHADERS) for p in plan.put)
    fine = not off and texts and not plan.first and not [c for c in plan.conflicts if c in got]
    wrong += not fine
    print(f"{'PASS' if fine else 'FAIL'} next since {short(before)} replayed ({plan.commits} commits): {texts} texts and {len(plan.put) - texts} C files taken over, "
          f"{len(off)} not as next has them{': ' + ', '.join(off[:6]) if off else ''}", flush=True)

    for name, why in merges():
        wrong += bool(why)
        print(f"{'FAIL' if why else 'PASS'} {name}{': ' + why if why else ''}", flush=True)

    def comment(path, old):
        return change(path, old, "// a comment of the self-test\n" + old)

    tone, bloom = "Quake/vr/vr_tonemap.h", "Quake/vr/vr_bloom.cpp"
    sprite = "Quake/r_sprite.c"
    same = SHADERS + "common/tone.glsl"
    case("nothing of ours: nothing to do", comment("Quake/sv_move.c", "/*\n"), expect())
    case("a shader's text: into its file, the string stays empty", change(tone, "kw.x + (hi - kw.x)", "kw.x + 0.25 * (hi - kw.x)"),
         expect(*([("M1", "shader_same.py")] if os.path.isfile(f"{HERE}/shader_same.py") else []), put=[(same, "0.25 * (hi - kw.x)"), (tone, "!0.25 * (hi")]))
    theirs = made_up(strings_out, {same: out[same].replace("kw.x + (hi - kw.x)", "kw.x + 0.5 * (hi - kw.x)")})
    case("... which ours has changed at the same place: marked", change(tone, "kw.x + (hi - kw.x)", "kw.x + 0.25 * (hi - kw.x)"),
         lambda p: "" if same in p.conflicts and MARK.search(p.put[same]) and any(t.hard == "marks" and same in t.where for t in p.todo) else "no conflict said", ours=theirs)
    case("a new text without a line in moved.txt: first that", {bloom: text(bloom) + '\nstatic const char* const NEW_FS = R"(uniform sampler2D Tex;\nvoid main() { gl_FragColor = vec4(1.0); }\n)";\n'},
         expect(("M1", "NEW_FS"), hard=True))
    case("a comment in a ported file: read it", comment(sprite, "#include"), expect(("D4", "no GL in them")), ported=["r_sprite.c"])
    case("a GL call in a ported file: port it", {sprite: text(sprite) + "\nvoid R_Try (void) { glFlush (); }\n"}, expect(("D4", "glFlush"), hard=True), ported=["r_sprite.c"])
    case("a GL call in an unported file: counted", {sprite: text(sprite) + "\nvoid R_Try (void) { glFlush (); }\n"}, lambda p: "" if p.counts["uses"] == 1 and not p.todo else "not counted")
    case("a GL call that the null GL doesn't know", {sprite: text(sprite) + "\nvoid R_Try (void) { glRasterPos2i (0, 0); }\n"},
         expect(("M1", "glRasterPos2i"), hard=True), ours=made_up(strings_out, {"Quake/gl_null.c": "void glFlush (void) {}\n"}))
    move = "Quake/sv_move.c"
    case("a conflict in an unported file", comment(move, "/*\n"), expect(("M1", "conflict: marked"), hard=True), ours=made_up(strings_out, {move: "// ours\n" + text(move)}))
    case("... which next has deleted", {move: None}, expect(("M1", "deleted by next, changed here"), hard=True), ours=made_up(strings_out, {move: "// ours\n" + text(move)}))
    case("a new file that names GL: a row for it", {"Quake/vr/vr_madeup.cpp": "void madeUp() { glFlush(); }\n"}, expect(("M1", "no row of section 11")))
    case("a new file without GL: nothing to do", {"Quake/vr/vr_madeup.cpp": "void madeUp() {}\n"}, expect())
    case("a ported file is gone", {sprite: None}, expect(("D4", "deleted there"), hard=True), ported=["r_sprite.c"])
    header = "Quake/vr/vr_water.hpp"
    case("a texture as a plain number in a shared header", {header: text(header) + "\nvoid madeUp(unsigned newTexture);\n"}, expect((ledger.Owners().of("vr/vr_water.hpp"), "newTexture")))
    print(f"merge_next selftest: {'PASSED' if not wrong else f'{wrong} FAILED'}")
    return 1 if wrong else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ref", default="next")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--continue", dest="go_on", action="store_true")
    ap.add_argument("--sort", nargs=2, metavar=("OLD", "NEW"))
    ap.add_argument("--reference", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--ref-tree", default="vkref")
    ap.add_argument("--scenes-from", default="ref_a", help="the reference's counted golden set")
    ap.add_argument("--own", nargs="*", default=[], help="--reference: files beside ported.txt's")
    ap.add_argument("--tree", default=os.path.basename(TREE), help="--reference: whose game is compared (this tree's; the reference's own must pass)")
    ap.add_argument("--jobs", type=int, default=2)
    args = ap.parse_args()
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")
    try:
        if args.selftest:
            return selftest(args)
        if args.reference:
            return reference(args)
        if args.sort:
            plan = Plan(commit_of("HEAD"), commit_of(args.sort[1]), commit_of(args.sort[0])).make()
            plan.say()
            say_todo(plan.first + plan.todo)
            return 1 if plan.first or plan.todo else 0
        if args.go_on:
            return go_on()
        return start(args)
    except (Stop, shader_move.Bad) as e:
        print(f"merge_next.py: {e}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
