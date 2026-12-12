#!/usr/bin/env python3
"""checklist_tests_check.py [tree] -- offline check of the Checklist's Test buttons (no game run; the run-time check is
Misc/quakevr/scenario_check.sh: vr_scenario validate and runall).
For every "{test:<id>}" tag in quakevr/checklist.txt: quakevr/scenarios/<id>.txt exists and parses as vr_scenario.cpp
reads it (each line a known directive with its arguments, exactly one `map`, a `give` into main or off, a `spawn`'s
quoted name and offsets, a `start`'s numbers), and its map is one of ours (quakevr/maps/<map>.bsp) or an id, mission
pack or Arcane Dimensions map; an `mp coop|dm` line before any `bot passive|active <fwd> <left> ["<weapon>" [main|off]]`
(one mode a scene). Every item line must have a tag (an untagged one fails: at least a minimal scene, the map, the spawn
and what is given); lists the scene files no line uses (bench_* are the benchmarks').
Also the format: no "(agent/", "Test:" / "Test scene:" outside the tag, no scratch/ qvr-agents paths or .sh names, no
"[ ]" / "- [ ]" prefix, and the section headers in order ([New...] (a ship's unsorted lines), [Failed...], [Start here...]
(his latest voice notes' lines, VR and flat each under its "# Session:" line) and [0. ...] optional, then 1, 2, 3 with no
gap or duplicate). Sessions (cltidy3): every numbered section under a "# Session:
Flat-screen" or "# Session: VR" line; the Flat-screen session's lines start "Flat-screen:" or "Flat-screen or VR:", the VR
session's never "Flat-screen:". Tags (archive/ROUND26.md, "cltags"): the file's "# Tags: a b c" line names
them; every item line has a "{tags:a,b}" just before its {test:} with at least one of them and none other.
`checklist_tests_check.py --lines <file>` vets only the item lines of a cl_lines file (for cl_insert.py).
Prints "checklist_tests_check: N passed, M failed" and exits 1 on a failure."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cl_normalize import normalize_line

TREE = sys.argv[1] if len(sys.argv) > 1 and sys.argv[1] != "--lines" else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
GAME = os.path.join(TREE, "quakevr")
DIRECTIVES = {"title", "hint", "map", "start", "god", "notarget", "health", "give", "spawn", "spawnarmed", "cvar", "cmd",
              "mp", "bot", "campaign", "package"}
CAMPAIGNS = {"id1", "hipnotic", "rogue", "dopa", "mg1", "mg3", "ad", "dwell", "quoth"}
# (Quoth's own maps, quoth_maps.sh's OWN, as AD's ad_*: a scene on them needs Quoth installed, not a map of ours.)
EXTERNAL_MAP = re.compile(r"^(start|end|e[1-4]m[1-9]|dm[1-6]|hip[1-3]m[1-6]|hipdm1|hipend|r[12]m[1-8]|ctf\w*|ad_\w+|"
                          r"e1m[12]quoth|ne_basetest|kelltest[1-5]|kellbase1|breakable)$")
NUM = re.compile(r"^-?\d+(\.\d+)?$")

passed = 0
failed = 0


def check(ok, what):
    global passed, failed
    if ok:
        passed += 1
    else:
        failed += 1
        print(f"FAIL: {what}")


def words(line):
    """A directive line's words, "quoted" names as one."""
    return [a or b for a, b in re.findall(r'"([^"]*)"|(\S+)', line)]


def check_scene(sid):
    path = os.path.join(GAME, "scenarios", sid + ".txt")
    if not os.path.isfile(path):
        check(False, f"{sid}: no quakevr/scenarios/{sid}.txt")
        return
    maps = []
    problems = []
    mp = False
    bots = set()
    campaign = None
    package = None
    for n, raw in enumerate(open(path, encoding="utf-8-sig"), 1):
        line = raw.strip()
        if not line or line.startswith("#") or line.startswith("//"):
            continue
        w = words(line)
        d = w[0].lower()
        if d not in DIRECTIVES:
            problems.append(f"line {n}: unknown directive '{w[0]}'")
        elif d == "campaign":
            if len(w) != 2 or w[1].lower() not in CAMPAIGNS:
                problems.append(f"line {n}: campaign <" + "|".join(sorted(CAMPAIGNS)) + ">")
            else:
                campaign = w[1].lower()
        elif d == "package":
            # package <sha256 prefix> <name>: the map is in that Map Library package (before the map line)
            if len(w) < 3 or not re.match(r"^[0-9a-fA-F]{8,64}$", w[1]) or maps:
                problems.append(f"line {n}: package <sha256 prefix, 8+ hex digits> <name>, before the map line")
            else:
                package = w[1]
        elif d == "map":
            maps.append(w[1] if len(w) > 1 else "")
        elif d == "start" and not (2 <= len(w) - 1 <= 4 and all(NUM.match(x) for x in w[1:])):
            problems.append(f"line {n}: start needs 2 to 4 numbers")
        elif d == "give" and not (len(w) == 3 and w[2].lower() in ("main", "off")):
            problems.append(f"line {n}: give needs \"<entry>\" main|off")
        elif d == "spawn" and not (3 <= len(w) <= 6 and all(NUM.match(x) for x in w[2:])):
            problems.append(f"line {n}: spawn needs \"<entry>\" fwd left [up] [yaw]")
        elif d in ("cvar", "cmd", "title", "hint", "health") and len(w) < 2:
            problems.append(f"line {n}: {d} needs an argument")
        elif d == "mp":
            if len(w) != 2 or w[1].lower() not in ("coop", "dm"):
                problems.append(f"line {n}: mp coop|dm")
            mp = True
        elif d == "bot":
            if not (4 <= len(w) <= 6 and w[1].lower() in ("passive", "active") and NUM.match(w[2]) and NUM.match(w[3]) and
                    (len(w) < 6 or w[5].lower() in ("main", "off"))):
                problems.append(f"line {n}: bot passive|active <fwd> <left> [\"<weapon>\" [main|off]]")
            bots.add(w[1].lower() if len(w) > 1 else "")
    if bots and not mp:
        problems.append("bot lines need an mp line")
    if len(bots) > 1:
        problems.append("bots in two modes (one a scene)")
    if len(maps) != 1:
        problems.append(f"{len(maps)} map lines (one needed)")
    elif not (os.path.isfile(os.path.join(GAME, "maps", maps[0] + ".bsp")) or EXTERNAL_MAP.match(maps[0]) or campaign or
                                                                                               package):
        # (a scene naming its campaign: a package or Map Library map played by that campaign's rules; a `package`
        # line: the Map Library package the map is in)
        problems.append(f"map {maps[0]} not in quakevr/maps nor an id, mission pack, AD or Quoth map")
    check(not problems, f"{sid}: " + "; ".join(problems))


BAD_FORMS = [
    (re.compile(r"\(agent/"), "a branch name \"(agent/...\""),
    (re.compile(r"\bTest( scene)?:"), "\"Test:\" / \"Test scene:\" prose (use a {test:<id>} tag)"),
    (re.compile(r"scratch/|qvr-agents|qvr-kit"), "a scratch or tree path"),
    (re.compile(r"\b[\w.-]+\.sh\b"), "a script name (.sh)"),
    (re.compile(r"^(- )?\[ ?[xX]?\]"), "a checkbox prefix (lines are plain text)"),
]


SESSION_PREFIX = "# Session:"  # (vr_checklist.cpp reads the same line: the menu's Session row)
TAGS_RE = re.compile(r"\s*\{tags:([^{}]*)\}$")


def tag_list(path):
    """The checklist's "# Tags: a b c" line's tags (vr_checklist.cpp reads the same line), [] if none."""
    for raw in open(path, encoding="utf-8-sig"):
        if raw.startswith("# Tags:"):
            return [t for t in re.split(r"[\s,]+", raw[len("# Tags:"):].strip().lower()) if t]
    return []


def line_tags(line):
    """An item line's {tags:a,b} (just before its {test:} tag, or last): its tags, [] none."""
    body = re.sub(r"\s*\{test:[^{}]*\}$", "", line)
    m = TAGS_RE.search(body)
    return [t for t in re.split(r"[\s,]+", m.group(1).strip().lower()) if t] if m else []


def line_problems(line, known=None, need_tags=False):
    """What is wrong with one checklist item line (its {test:<id>} tag cut off first: the one place a test id goes; then
    its {tags:a,b}, just before it). `known`: the tags allowed (each one checked); need_tags: at least one."""
    body = re.sub(r"\s*\{test:[^{}]*\}$", "", line)
    has_test = body != line
    tags = line_tags(line)
    body = TAGS_RE.sub("", body)
    out = [what for rx, what in BAD_FORMS if rx.search(body)]
    if "{test:" in body:
        out.append("a {test:...} tag that is not at the very end")
    elif not has_test:
        out.append("no {test:<id>} tag (every line has a Test scene: at least the map, the spawn and what is given)")
    if "{tags:" in body:
        out.append("a {tags:...} that is not just before the {test:...} tag")
    if need_tags and not tags:
        out.append("no {tags:...} (every line has at least one tag from the file's \"# Tags:\" line)")
    if known is not None:
        bad = [t for t in tags if t not in known]
        if bad:
            out.append(f"unknown tag(s) {','.join(bad)} (the file's \"# Tags:\" line lists the tags)")
    return out


def check_sections(headers):
    """Optional unnumbered "[New..." (the lines ships add, not yet sorted), "[Failed..." and "[Start here..." first, an
    optional "[0. ..." next, then "[1. ...", "[2. ..." with no gap, duplicate or reorder."""
    nums = []
    for h in headers:
        m = re.match(r"^\[(\d+)\.\s", h)
        if m:
            nums.append(int(m.group(1)))
        else:
            check(h.startswith(("[New", "[Failed", "[Start here")) and not nums,
                  f"section '{h}': not numbered (only a leading [New...], [Failed...] or [Start here...] may be)")
    first = 0 if nums and nums[0] == 0 else 1
    check(nums == list(range(first, first + len(nums))), f"sections out of order, duplicated or with a gap: {nums}")


def lines_file_main(path):
    """--lines <file>: vet the item lines a ship is about to insert; headers and comments are skipped."""
    bad = 0
    known = tag_list(os.path.join(GAME, "checklist.txt")) or None  # (tags optional here: the ship adds them by prefix)
    for raw in open(path, encoding="utf-8-sig"):
        line = raw.strip()
        if not line or line.startswith("#") or (line[0] == "[" and line[-1] == "]"):
            continue
        for p in line_problems(line, known):
            bad += 1
            print(f"BAD LINE ({p}): {line[:90]}")
    print(f"checklist_tests_check --lines: {bad} problems")
    return 1 if bad else 0


def main():
    if len(sys.argv) > 2 and sys.argv[1] == "--lines":
        return lines_file_main(sys.argv[2])
    headers = []
    tags = []
    untagged = []
    known = tag_list(os.path.join(GAME, "checklist.txt"))
    check(bool(known), "the checklist names its tags (a \"# Tags: a b c\" line)")
    per_tag = {t: 0 for t in known}
    session = ""  # the "# Session: <name>" line above (cltidy3): the flat session's lines are flat or either-mode ones
    # (a39bisect: the lines' section is the last [header] above, not the last "# Session:" line: a ship's lines in
    # [New...] or [Failed...] are any mode's until the next tidy sorts them, even when a "# Session:" line comes
    # between the header and them, as cl_ship_insert.py left it on 2026-12-06: the session applies from its first
    # numbered section on.)
    unsorted = False
    for raw in open(os.path.join(GAME, "checklist.txt"), encoding="utf-8-sig"):
        line = raw.strip()
        if line.startswith(SESSION_PREFIX):
            session = line[len(SESSION_PREFIX):].strip().lower()
            check(session in ("flat-screen", "vr"), f"session '{session}': Flat-screen or VR")
        if line and line[0] == "[" and line[-1] == "]":
            headers.append(line)
            unsorted = line.startswith("[New") or line.startswith("[Failed")
            check(session or line.startswith("[New") or line.startswith("[Failed"),
                  f"section '{line}': not under a \"# Session:\" line")
        if not line or line.startswith("#") or line.startswith("//") or (line[0] == "[" and line[-1] == "]"):
            continue
        check(bool(headers), f"item line before any [section] header (no category): {line[:80]}")
        check(normalize_line(line) == line, f"markup not in the canonical place (cl_normalize.py would move it): {line[:80]}")
        flat = line.startswith("Flat-screen:") or line.startswith("Flat-screen or VR:")
        check(unsorted or session != "flat-screen" or flat, f"Flat-screen session: not a Flat-screen line: {line[:80]}")
        check(unsorted or session != "vr" or not line.startswith("Flat-screen:"), f"VR session: a Flat-screen line: {line[:80]}")
        for p in line_problems(line, known, need_tags=True):
            check(False, f"{p}: {line[:80]}")
        for t in line_tags(line):
            per_tag[t] = per_tag.get(t, 0) + 1
        m = re.search(r"\{test:([^{}]*)\}$", line)
        if m:
            tags.append(m.group(1).strip())
        else:
            untagged.append(line)
    check_sections(headers)
    # the normalizer itself: a worker's misplaced markup goes to the end, tags first, a bare id, no ".sh"
    check(normalize_line("VR: {tags:vr} {test:geomodx_test.sh} text here")
          == "VR: text here {tags:vr} {test:geomodx_test}", "cl_normalize: markup after the prefix")
    check(normalize_line("Flat-screen: text {test:e1m1 more words} {tags:flatscreen}")
          == "Flat-screen: text {tags:flatscreen} {test:e1m1}", "cl_normalize: order and one-word id")
    for sid in sorted(set(tags)):
        check(bool(re.match(r"^[A-Za-z0-9_]+$", sid)), f"'{sid}': a scene id is one word")
        check_scene(sid)
    scenes = {f[:-4] for f in os.listdir(os.path.join(GAME, "scenarios")) if f.endswith(".txt")}
    unused = sorted(s for s in scenes - set(tags) if not s.startswith("bench_"))
    print(f"checklist_tests_check: {len(tags)} of {len(tags) + len(untagged)} lines tagged, {len(set(tags))} scenes")
    print("checklist_tests_check: lines per tag: " + ", ".join(f"{t} {n}" for t, n in per_tag.items()))
    for line in untagged:
        print(f"  untagged: {line[:90]}")
    if unused:
        print(f"  scenes no line uses: {' '.join(unused)}")
    print(f"checklist_tests_check: {passed} passed, {failed} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
