"""xplat_hash_check.py -- the carved world's numbers on two machines (xplatmath, docs/vr-port/DEFORMATION.md "Cross-
platform math"): the same carve script run on each (a PC build, the Quest's APK), their hashes and brush dumps compared.

  python Misc/quakevr/xplat_hash_check.py script [--quest] [--out FILE]
      the console script: e1m1 (a cylinder cut through a wall, a scripted blast, the relight's blast, a flood, a door
      blown off, the protected walls stripped), e1m6 (a static func_wall carved), then vrstart (a blast, the drill's
      bore swept over a wall); after each map `vr_geomod_net
      xplat` (the hashes: world pieces, every brush, boxes, floods, relit light, the doors' last body) and `vr_geomod_net
      dump xplat_<map>.txt` (every brush's numbers as their bits). --quest: a cfg for `+exec` (the release build has no
      waitN: each wait on its own line), ending on "XPLAT DONE"; otherwise one line for run.sh -Script.
  python Misc/quakevr/xplat_hash_check.py script --host
      e1m1's part as a listen host (maxplayers 4, for run.sh -RealTime -ExtraArgs "-port N"): a remote client joins
      (the Quest: `connect <pc>:N`), replays every record and says `vr_geomod_net hash` / `stats` (0 mismatches).
  python Misc/quakevr/xplat_hash_check.py pc <tree> [--tag T]
      runs the script on <tree>'s build (the kit's run.sh), keeps its log and dumps in <tree>/scratch/xplat_<T>_*.
  python Misc/quakevr/xplat_hash_check.py compare <logA> <logB> [--dumps A_e1m1.txt,B_e1m1.txt ...]
      each map's xplat line field by field, and each pair of dumps brush by brush (the first number that differs: its
      brush, face and field). Ends on "xplat_hash_check: N passed, M failed".
Equal hashes say that two runs did the same, not that they did it all: each run's scenario (every test phase of the
script reached, none failed) is its own verdict, "xplat_scenario <log>: N passed, M failed", beside the hashes'.
"""

import argparse
import os
import re
import struct
import sys

import qvrtest
FIELDS = ["normal.x", "normal.y", "normal.z", "dist", "uAxis.x", "uAxis.y", "uAxis.z", "vAxis.x", "vAxis.y",
          "vAxis.z", "uOffset", "vOffset", "rotation", "scaleU", "scaleV"]
# The xplat line's fields that must be equal on both machines. relight: the world's relit light (cosmetic: compared,
# reported, not failed on -- a lightmap's last bit is no gameplay); door_body: Box3D's body where it lay at the end
# (real-time on the Quest, fixed frames on the PC: reported only).
# A save's load against the live world before it (in each log): the carved world's own.
ROUNDTRIP = ["pieces", "world", "brushes", "all", "boxes", "boxhash"]
MUST = ["pieces", "world", "brushes", "all", "boxes", "boxhash", "floods", "cells", "water", "doors"]
REPORT = ["relit", "relight", "door_body", "libm", "libm_vs_portable", "portable"]


def steps(host=False):
    """The script: (command, waits after it) pairs. host: e1m1's only, as a listen host (maxplayers 4) that a remote
    client (the Quest) joins: his replay of every record (the history first if he joins late) against the host's."""
    s = []

    def add(cmd, waits=0):
        s.append((cmd, waits))

    add("vr_geomod 1")
    add("vr_geomod_protect 1")
    # (no permanent entities: a machine's own toolgun ladders on e1m1 would take brush ids before the carve's)
    add("vr_toolgun_permanent_dir xplat_none")
    if host:
        add("disconnect")  # (the start-up map, a server of 1, shut down first: else maxplayers stays 1)
        add("maxplayers 4")
        add("listen 1")
    add("map e1m1", 30)
    if host:
        add("echo XPLAT HOST UP", 72 * 25)  # (the client's launch and connect: he replays the history if later)
    add("god")
    add("notarget", 5)
    add("vr_geomoddoors_test before")  # (first: the doors as the map made them)
    add("vr_geomoddoors_test blast", 200)  # (the bodies thrown, left to fall: Box3D)
    add("vr_geomodx_test find")
    add("vr_geomod_test find")
    add("vr_geomod_test carve", 5)  # a cylinder cut through a wall (deform's icosphere/cylinder facets, the cut)
    add("vr_geomodx_test det1", 30)  # a scripted blast (blastcarve's random facets, the promote, the merges)
    add("vr_worldrelight_test find")
    add("vr_worldrelight_test blast 240")
    add("vr_worldrelight_test check")  # (waits until the relight is idle)
    add("vr_geomodwater_test blast water", 5)
    add("vr_geomodwater_test settle")  # (waits until the flood has risen)
    add("vr_geomodprotect_test on", 30)  # (the protected walls stripped: their cores)
    add("vr_geomod_net xplat e1m1")
    add("vr_geomod_net dump xplat_e1m1.txt")
    if host:
        add("vr_geomod_net hash")
        add("echo XPLAT HOST CARVED", 72 * 60)  # (the client's last records and his reports)
        add("vr_geomod_net hash")
        add("vr_geomod_net stats")
        add("echo XPLAT HOST DONE")
        return s
    # A save and its load: the carved world back to the bit (the pieces' planes, the boxes: exact lines in the save).
    add("save xplat_roundtrip", 5)
    add("load xplat_roundtrip", 60)
    add("vr_geomod_net xplat e1m1_loaded")
    add("vr_geomod_net dump xplat_e1m1_loaded.txt")
    add("vr_geomod_protect 0")
    add("map e1m6", 30)
    add("god")
    add("notarget", 5)
    add("vr_geomodents_test carve 55", 30)  # a static func_wall carved
    add("vr_geomod_net xplat e1m6")
    add("vr_geomod_net dump xplat_e1m6.txt")
    # questr29: vrstart (big brushes, many surfaces): a scripted blast, then the drill's bore swept over a wall (20
    # spheres, each after the one before is whole: carvefast6's cut-and-merge commits, carveislands' islands)
    add("map vrstart", 30)
    add("god")
    add("notarget", 5)
    add("vr_geomodx_test find 12")  # (its walls: e1m1's have 34 at least)
    add("vr_geomodx_test det1", 30)
    add("vr_geomodx_test sweep 0 20 6")  # (asks itself again each frame until its last sphere is carved)
    add("vr_geomod_net xplat vrstart")
    add("vr_geomod_net dump xplat_vrstart.txt")
    add("vr_geomod_protect 1")
    add("vr_toolgun_permanent_dir permanent")
    add("echo XPLAT DONE")
    return s


def script(quest, host=False):
    if quest:
        out = []
        for cmd, waits in steps(host):
            out.append(cmd)
            out += ["wait"] * waits
        return "\n".join(out) + "\n"
    return ";".join(cmd + (";wait%d" % waits if waits else "") for cmd, waits in steps(host))


def xplat_lines(log):
    """The log's `geomodnet_xplat:` lines -> [dict] in order (one a map, from its two lines)."""
    got = []
    with open(log, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.search(r"geomodnet_xplat: (.*)", line)
            if m:
                kv = dict(p.split("=", 1) for p in m.group(1).split() if "=" in p)
                if "label" in kv or not got:  # (a map's first line; the next ones add to it)
                    got.append({})
                got[-1].update(kv)
    return got


def verdicts(log):
    with open(log, encoding="utf-8", errors="replace") as f:
        return [m.group(0) for m in (re.search(r"\w+: \d+ passed, \d+ failed", l) for l in f) if m]


def scenario(log, host=False):
    """-> the verdict on `log`'s own scenario: each test phase of the script reached, and passed every time."""
    t = qvrtest.Tally("xplat_scenario %s" % os.path.basename(log))
    want = {}
    for cmd, _ in steps(host):
        m = re.match(r"vr_(\w+)_test (\w+)", cmd)
        if m:
            name = "%s_%s" % m.groups()
            want[name] = want.get(name, 0) + 1
    got = verdicts(log)
    for name, times in want.items():
        mine = [v for v in got if v.startswith(name + ": ")]
        t.check(len(mine) == times and all(v.endswith(" 0 failed") for v in mine),
                "%s x%d -- %s" % (name, times, "; ".join(v.split(": ", 1)[1] for v in mine) or "not reached"))
    return t.verdict()


def read_dump(path):
    """A dump -> (boxes, [(id, group, [(texture, [bits...])...])])."""
    boxes, brushes = [], []
    ids = set()
    remaining = 0
    expected_boxes = None
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            p = line.split()
            if line.startswith("// vr_geomod_net dump:"):
                expected_boxes = 2 * int(p[-1])  # min and max corners
                continue
            if not p or p[0].startswith("//"):
                continue
            if remaining:
                # Texture names can themselves be "box" or "brush".
                if len(p) != len(FIELDS) + 1:
                    raise ValueError("incomplete face on brush %d" % brushes[-1][0])
                brushes[-1][2].append((p[0], p[1:]))
                remaining -= 1
            elif p[0] == "box" and len(p) == 4:
                boxes.append(p[1:])
            elif p[0] == "brush" and len(p) == 6:
                key, group, remaining = map(int, p[1::2])
                if key in ids or remaining < 0:
                    raise ValueError("invalid or duplicate brush %d" % key)
                ids.add(key)
                brushes.append((key, group, []))
            else:
                raise ValueError("unexpected dump record: %s" % line.strip())
    if remaining or expected_boxes != len(boxes):
        raise ValueError("missing header, box corners or faces")
    return boxes, brushes


def bits_to_float(h):
    return struct.unpack("<d", struct.pack("<Q", int(h, 16)))[0]


def compare_dumps(a, b):
    """-> (equal, a line saying where they part)."""
    try:
        ba, pa = read_dump(a)
        bb, pb = read_dump(b)
    except ValueError as exc:
        return False, str(exc)
    if ba != bb:
        return False, "boxes differ (%d / %d)" % (len(ba), len(bb))
    differ, numbers, first, most = 0, 0, "", 0.0
    byid = {b[0]: b for b in pb}
    only = sorted(set(b[0] for b in pa) ^ set(byid))
    if only:
        first = "brush ids on one side only: %s" % only[:8]
    for ia, ga, fa in pa:  # (matched by id)
        if ia not in byid:
            continue
        ib, gb, fb = byid[ia]
        d = ga != gb or len(fa) != len(fb)
        if d and not first:
            first = "brush id %d: group %d/%d faces %d/%d" % (ia, ga, gb, len(fa), len(fb))
        for k in range(min(len(fa), len(fb))):
            (ta, na), (tb, nb) = fa[k], fb[k]
            if ta != tb:
                d = True
                first = first or "brush id %d face %d texture %s / %s" % (ia, k, ta, tb)
            for m in range(min(len(na), len(nb))):
                if na[m] != nb[m]:
                    d = True
                    numbers += 1
                    x, y = bits_to_float(na[m]), bits_to_float(nb[m])
                    most = max(most, abs(x - y))
                    first = first or "brush id %d face %d %s: %.17g (%s) / %.17g (%s)" % (
                        ia, k, FIELDS[m], x, na[m], y, nb[m])
        differ += 1 if d else 0
    same = not only and differ == 0
    return same, "%d / %d brushes, %d differ, %d numbers (most by %.3g)%s" % (
        len(pa), len(pb), differ, numbers, most, "; first: " + first if first else "")


def compare(args):
    t = qvrtest.Tally("xplat_hash_check")

    def check(ok, what, detail):
        t.check(ok, "%s -- %s" % (what, detail))

    xa, xb = xplat_lines(args.a), xplat_lines(args.b)
    check(len(xa) == len(xb) and len(xa) >= 1, "both runs reached each map's hashes", "%d / %d" % (len(xa), len(xb)))
    for i, (fa, fb) in enumerate(zip(xa, xb)):
        bad = [k for k in ["label", *MUST] if not fa.get(k) or fa[k] != fb.get(k)]
        check(not bad, "map %d's hashes equal" % (i + 1),
              " ".join("%s=%s/%s" % (k, fa.get(k), fb.get(k)) for k in MUST))
        for k in REPORT:
            print("  (reported) map %d %s: %s / %s%s" % (i + 1, k, fa.get(k), fb.get(k),
                                                       "" if fa.get(k) == fb.get(k) else "  DIFFERENT"))
    for name, log in (("A", args.a), ("B", args.b)):
        by = {x.get("label"): x for x in xplat_lines(log)}
        live, loaded = by.get("e1m1", {}), by.get("e1m1_loaded", {})
        if loaded:
            bad = [k for k in ROUNDTRIP if not live.get(k) or live[k] != loaded.get(k)]
            check(not bad, "%s: e1m1 after a save's load as before it" % name,
                  " ".join("%s=%s/%s" % (k, live.get(k), loaded.get(k)) for k in ROUNDTRIP))
            print("  (reported) %s's load: water %s/%s, relight %s/%s" % (name, live.get("water"), loaded.get("water"),
                                                                       live.get("relight"), loaded.get("relight")))
    for pair in args.dumps or []:
        a, b = pair.split(",")
        ok, line = compare_dumps(a, b)
        check(ok, "dumps %s / %s" % (os.path.basename(a), os.path.basename(b)), line)
    whole = [scenario(log) for log in (args.a, args.b)]
    return t.verdict() or max(whole)


def pc(args):
    tree = os.path.abspath(args.tree)
    out = os.path.join(tree, "scratch", "xplat_%s.log" % args.tag)
    text = qvrtest.run_sh(os.path.basename(tree), [
        "-Script", script(False) + ";toggleconsole;quit", "-Filter",
        r"geomodnet|geomodx: |worldrelight: |FAIL|passed, \d+ failed|XPLAT|ENGINE|exit=|TIMEOUT", "-QuitOn", "XPLAT DONE", "-Timeout", "600"] + (["-RealTime"] if args.realtime else []))
    with open(out, "w", encoding="utf-8") as f:
        f.write(text)
    for line in text.splitlines():
        m = re.search(r"geomodnet_dump: \d+ brushes into (\S+)", line)
        if m:
            src = m.group(1)
            dst = os.path.join(tree, "scratch", "xplat_%s_%s" % (args.tag, os.path.basename(src)))
            with open(src, "rb") as fi, open(dst, "wb") as fo:
                fo.write(fi.read())
            print("dump: %s" % dst)
    whole = scenario(out)
    rows = xplat_lines(out)
    for x in rows:
        print("xplat: %s" % " ".join("%s=%s" % kv for kv in x.items()))
    print("log: %s" % out)
    expected = [cmd.split()[-1] for cmd, _ in steps() if cmd.startswith("vr_geomod_net xplat ")]
    if [row.get("label") for row in rows] != expected or any(not row.get(k) for row in rows for k in MUST):
        print("Incomplete PC capture, expected hashes for " + ", ".join(expected))
        return 1
    return whole


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="what", required=True)
    s = sub.add_parser("script")
    s.add_argument("--quest", action="store_true")
    s.add_argument("--host", action="store_true", help="e1m1 as a listen host a remote client joins (run.sh -RealTime)")
    s.add_argument("--out")
    p = sub.add_parser("pc")
    p.add_argument("tree")
    p.add_argument("--tag", default="pc")
    p.add_argument("--realtime", action="store_true", help="wall-clock frames (as the Quest runs it)")
    c = sub.add_parser("compare")
    c.add_argument("a")
    c.add_argument("b")
    c.add_argument("--dumps", nargs="*")
    args = ap.parse_args()
    if args.what == "script":
        text = script(args.quest, args.host)
        if args.out:
            with open(args.out, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
        else:
            print(text)
        return 0
    if args.what == "pc":
        return pc(args)
    return compare(args)


if __name__ == "__main__":
    sys.exit(main())
