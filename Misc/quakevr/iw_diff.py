#!/usr/bin/env python3
"""Audit our changes to the original Ironwail files (docs/vr-port/IRONWAIL_ISOLATION.md).

Ironwail-origin files = every file under Quake/ (top level only, nothing in vr/, game/, thirdparty/) that exists at
the port's upstream base commit.  For each one this diffs the base against the working tree with -U0 and reports:
lines added/removed, hunks, how many hunks carry a QVR marker, and a heuristic hunk class:
  a  hook    1-3 added lines that call into vr_*/VR_*          (fine once marked)
  b  block   4+ added lines that mention vr_*/VR_*, or a big pure addition: could move into a vr_* file behind a hook
  c  logic   in-place logic change that must stay (mark it)
  d  tidy    small change with no VR reference and no marker, or whitespace/comment only: revert or upstream it
A hunk is "marked" when a line of it, or the line just before/after it, contains `QVR`, or it lies inside a
`QVR BEGIN` .. `QVR END` pair.

usage: iw_diff.py [--base REV] [--md N] [--files] [--batches] [--check] [--strict]
  --batches per-batch totals of the isolation plan (BATCHES below)
  --md N    print the per-file table (top N by size) as markdown rows
  --files   print every file's row (text table)
  --check   print every unmarked hunk (file:line) and exit 1 if there is any (off by default; for qvr_checks later)
  --strict  with --check also fail on a marked block of 4+ lines that has only a one-line marker (no BEGIN/END)
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
DEFAULT_BASE = "1eabd0df2"  # "Change version to 0.8.2": merge-base of origin/next and ironwail/master (2026-12-01)
VRREF = re.compile(r"\bVR_|\bvr_|\bQVR|\"vr/|\bXR_|\bxr_|\bTRACY|\bZoneScoped|\bVR\b|\bQ?VR[A-Z]")
COMMENT = re.compile(r"^\s*(//|/\*|\*|\*/)")
BLOCK_MIN = 4


# The isolation plan's batches (docs/vr-port/IRONWAIL_ISOLATION.md): disjoint file sets for the move briefs.
# Anything not listed lands in the last batch.
BATCHES = [
    ("B1 menu", "menu.c menu.h"),
    ("B2 console/input/view", "console.c console.h keys.c keys.h in_sdl.c input.h sbar.c sbar.h view.c view.h "
                              "cl_input.c chase.c"),
    ("B3 net/client", "net_dgrm.c net_dgrm.h net_main.c net_loop.c net_loop.h net_defs.h net.h net_udp.c net_udp.h "
                      "net_wins.c net_wins.h net_wipx.c net_wipx.h net_win.c net_bsd.c net_sys.h host_cmd.c "
                      "protocol.h cl_parse.c cl_demo.c cl_main.c cl_tent.c client.h"),
    ("B4 model/world drawing", "r_alias.c r_world.c r_brush.c r_sprite.c r_part.c gl_mesh.c gl_model.c gl_model.h "
                               "gl_rlight.c gl_refrag.c gl_sky.c gl_fog.c gl_warp.c render.h"),
    ("B5 GL glue", "gl_shaders.h gl_shaders.c glquake.h gl_rmain.c gl_rmisc.c gl_screen.c gl_draw.c draw.h "
                   "gl_vidsdl.c gl_texmgr.c gl_texmgr.h image.c image.h screen.h vid.h"),
    ("B6 core + includes", "zone.c zone.h common.c common.h cmd.c cmd.h cvar.c cvar.h quakedef.h quakedef.c "
                           "q_stdinc.h q_sound.h sys.h mathlib.c mathlib.h crc.c crc.h wad.c wad.h bspfile.h "
                           "cfgfile.c json.c json.h default_cfg.h"),
    ("B7 server/QuakeC", "world.c world.h sv_phys.c sv_main.c sv_user.c sv_move.c server.h pr_cmds.c pr_edict.c "
                         "pr_exec.c pr_comp.h progs.h progdefs.h"),
    ("B8 host + audio", "host.c (and every snd_*, bgmusic*)"),
    ("B9 platform/build/rest", ""),
]


def batch_of(path):
    name = os.path.basename(path)
    if name == "host.c" or name.startswith(("snd_", "bgmusic")):
        return BATCHES[-2][0]
    for label, files in BATCHES:
        if name in files.split():
            return label
    return BATCHES[-1][0]


def git(*args):
    return subprocess.run(["git", "-C", ROOT, *args], capture_output=True, text=True, encoding="utf-8",
                          errors="replace", check=True).stdout


def origin_files(base):
    out = []
    for p in git("ls-tree", "-r", "--name-only", base, "--", "Quake").splitlines():
        if p.count("/") == 1:  # Quake/<file>: top level only
            out.append(p)
    return out


def parse_hunks(base, paths):
    """{path: [(new_start, new_len, removed_lines, added_lines)]}; binary/deleted files give a marker entry."""
    res = {p: [] for p in paths}
    # --minimal: the default Myers diff gives up on big edits (menu.c's cut menus) and pairs unchanged code with
    # deleted code, reporting spurious hunks in untouched upstream functions; as fast here.
    txt = git("diff", "-U0", "--minimal", "--no-color", "--no-ext-diff", "--text", base, "--", *paths)
    cur = None
    hunk = None
    for ln in txt.split("\n"):
        if ln.startswith("diff --git "):
            cur = ln.split(" b/", 1)[1]
            hunk = None
        elif ln.startswith("@@") and cur in res:
            m = re.match(r"@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@", ln)
            hunk = [int(m.group(1)), int(m.group(2)) if m.group(2) is not None else 1, [], []]
            res[cur].append(hunk)
        elif hunk is not None and cur in res:
            if ln.startswith("+") and not ln.startswith("+++"):
                hunk[3].append(ln[1:])
            elif ln.startswith("-") and not ln.startswith("---"):
                hunk[2].append(ln[1:])
    return res


def marked_set(path):
    """(lines carrying QVR, lines inside BEGIN/END blocks, one-line-marker flag source) as 1-based sets."""
    marks, blocks = set(), set()
    full = os.path.join(ROOT, path)
    if not os.path.exists(full):
        return marks, blocks
    inside = False
    with open(full, encoding="utf-8", errors="replace") as f:
        for i, ln in enumerate(f, 1):
            if "QVR" in ln:
                marks.add(i)
                if "QVR BEGIN" in ln:
                    inside = True
                if inside:
                    blocks.add(i)
                if "QVR END" in ln:
                    inside = False
            elif inside:
                blocks.add(i)
    return marks, blocks


def include_only(h):
    """A hunk of nothing but #include lines (the quakedef.h split's churn, not logic)."""
    lines = [s for s in h[2] + h[3] if s.strip()]
    return bool(lines) and all(re.match(r"\s*#\s*include\b", s) for s in lines)


def norm(lines):
    return [re.sub(r"\s+", " ", s).strip() for s in lines if s.strip()]


def classify(h, marked):
    _, _, rem, add = h
    if norm(rem) == norm(add):
        return "d"  # whitespace / blank-line only
    ref = any(VRREF.search(s) for s in add)
    if all(COMMENT.match(s) or not s.strip() for s in rem + add) and not marked:
        return "d"
    na = len(add)
    if ref and na <= 3 and len(rem) <= 3:
        return "a"
    if ref and na >= BLOCK_MIN:
        return "b"
    if not rem and na >= 10:
        return "b"
    if marked or not ref and na + len(rem) > 6:
        return "c"
    if not ref and na + len(rem) <= 6 and not marked:
        return "d"
    return "c"


def analyse(base):
    paths = origin_files(base)
    hunks = parse_hunks(base, paths)
    rows = []
    unmarked, weak = [], []
    for p in paths:
        hs = hunks[p]
        if not hs:
            continue
        marks, blocks = marked_set(p)
        exists = os.path.exists(os.path.join(ROOT, p))
        r = dict(path=p, add=0, rem=0, hunks=len(hs), marked=0, mlines=0, a=0, b=0, c=0, d=0, deleted=not exists)
        for h in hs:
            s, n, rem, add = h
            r["add"] += len(add)
            r["rem"] += len(rem)
            lo, hi = s - 1, s + max(n, 1)
            near = [i for i in range(lo, hi + 1) if i in marks or i in blocks]
            mk = bool(near) or not exists  # a deleted file is a deliberate removal: nothing to mark
            if mk:
                r["marked"] += 1
                r["mlines"] += len(add) + len(rem)
                if exists and len(add) >= BLOCK_MIN and not any(i in blocks for i in range(s, s + max(n, 1))):
                    weak.append((p, s, len(add)))
            elif exists:
                unmarked.append((p, s, len(add), len(rem), include_only(h)))
            r[classify(h, mk)] += 1
        rows.append(r)
    return rows, unmarked, weak


def pct(a, b):
    return "%.0f%%" % (100.0 * a / b) if b else "-"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default=DEFAULT_BASE)
    ap.add_argument("--md", type=int, metavar="N")
    ap.add_argument("--files", action="store_true")
    ap.add_argument("--batches", action="store_true", help="per-batch totals of the isolation plan")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--strict", action="store_true")
    a = ap.parse_args()
    rows, unmarked, weak = analyse(a.base)
    rows.sort(key=lambda r: -(r["add"] + r["rem"]))
    T = {k: sum(r[k] for r in rows) for k in ("add", "rem", "hunks", "marked", "mlines", "a", "b", "c", "d")}
    if a.md:
        print("| # | file | +/- | hunks | marked | a hook | b block | c logic | d tidy |")
        print("|--:|------|----:|------:|-------:|-------:|--------:|--------:|-------:|")
        for i, r in enumerate(rows[: a.md], 1):
            print("| %d | %s | +%d/-%d | %d | %s | %d | %d | %d | %d |" % (
                i, r["path"][6:], r["add"], r["rem"], r["hunks"], pct(r["marked"], r["hunks"]),
                r["a"], r["b"], r["c"], r["d"]))
        return 0
    if a.batches:
        print("%-30s %5s %8s %8s %6s %7s %5s %5s" % ("batch", "files", "+", "-", "hunks", "marked", "b", "c+d"))
        for label, _ in BATCHES:
            rs = [r for r in rows if batch_of(r["path"]) == label]
            print("%-30s %5d %8d %8d %6d %7s %5d %5d" % (
                label, len(rs), sum(r["add"] for r in rs), sum(r["rem"] for r in rs), sum(r["hunks"] for r in rs),
                pct(sum(r["marked"] for r in rs), sum(r["hunks"] for r in rs)), sum(r["b"] for r in rs),
                sum(r["c"] + r["d"] for r in rs)))
        return 0
    if a.files:
        for r in rows:
            print("%-28s +%-6d -%-6d hunks %-4d marked %-5s a%-3d b%-3d c%-3d d%-3d%s" % (
                r["path"][6:], r["add"], r["rem"], r["hunks"], pct(r["marked"], r["hunks"]),
                r["a"], r["b"], r["c"], r["d"], "  (deleted)" if r["deleted"] else ""))
    print("iw_diff: base %s, %d ironwail-origin files touched (of %d)" % (a.base, len(rows), len(origin_files(a.base))))
    print("  lines    +%d / -%d" % (T["add"], T["rem"]))
    print("  hunks    %d, marked %d (%s); changed lines in marked hunks %s" % (
        T["hunks"], T["marked"], pct(T["marked"], T["hunks"]), pct(T["mlines"], T["add"] + T["rem"])))
    print("  classes  a hook %d, b block %d, c logic %d, d tidy %d" % (T["a"], T["b"], T["c"], T["d"]))
    print("  blocks of %d+ lines with a one-line marker only (no BEGIN/END): %d" % (BLOCK_MIN, len(weak)))
    print("  unmarked hunks: %d (of them #include-only %d)" % (len(unmarked), sum(1 for u in unmarked if u[4])))
    if a.check:
        for p, s, na, nr, inc in unmarked:
            print("UNMARKED %s:%d (+%d/-%d)%s" % (p, s, na, nr, " includes only" if inc else ""))
        bad = len(unmarked) + (len(weak) if a.strict else 0)
        if a.strict:
            for p, s, na in weak:
                print("NO-BEGIN-END %s:%d (+%d)" % (p, s, na))
        print("iw_diff --check: %d unmarked hunk(s)%s" % (len(unmarked), ", %d unbracketed block(s)" % len(weak) if a.strict else ""))
        return 1 if bad else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
