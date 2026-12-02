"""posepromote_test.py <tree root> <cfg> <dump file>: the checks of posepromote_test.sh (which see).

The dump: the game's vr_agrunt_pose_dump all with a fresh config ("posekey <code> <33 numbers>" lines). Prints one line
per failure and ends on "posepromote: N passed, M failed" (exit 1 on a failure).
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pose_defaults  # noqa: E402  (read_cfg, padded, close)

SUMMARY = re.compile(r"// pose keys: \d+ shipped, (\d+) new or changed")


def promote_count(tree, cfg):
    p = subprocess.run([sys.executable, "-I", os.path.join(HERE, "pose_defaults.py"), "--cfg", cfg, "--poses-only",
                        "--src", os.path.join(tree, "Quake", "vr")], capture_output=True, text=True)
    m = SUMMARY.search(p.stderr)
    return int(m.group(1)) if m else -1


def write_cfg(path, keys):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write('vr_agrunt_poses "%s;"\n' % ";".join(
            "%d %s" % (c, " ".join("%g" % round(x, 4) for x in v)) for c, v in keys))


def main():
    tree, cfg, dump = sys.argv[1:4]
    passed, failed = 0, 0

    def check(ok, what):
        nonlocal passed, failed
        if ok:
            passed += 1
        else:
            failed += 1
            print("posepromote: FAIL %s" % what)

    his, _ = pose_defaults.read_cfg(cfg)
    shipped = {}
    count = None
    last = None
    with open(dump, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.search(r"posekey (\d+) (.*)$", line)
            if m:
                last = int(m.group(1))
                shipped[last] = [float(x) for x in m.group(2).split()]
            elif last is not None and re.match(r"^\s*-?[0-9][-0-9. e+]*$", line):
                shipped[last] += [float(x) for x in line.split()]  # (the console wrapped the line)
            else:
                last = None
            m = re.search(r"vr_agrunt_pose_dump all: (\d+) keys", line)
            if m:
                count = int(m.group(1))
    shipped = {c: pose_defaults.padded(v) for c, v in shipped.items()}
    check(count is not None and len(his) > 0, "the dump ended (%s keys) and the cfg has keys (%d)" % (count, len(his)))
    for c in sorted(his):
        check(c in shipped and pose_defaults.close(shipped[c], his[c]),
              "key %d: fresh config %s, his %s" % (c, shipped.get(c), his[c]))
    print("posepromote: %d of his keys checked against a fresh config's" % len(his))

    n0 = promote_count(tree, cfg)
    check(n0 == 0, "pose_promote dry run on his cfg: %d to promote (want 0)" % n0)
    keys = sorted(his.items())
    changed = [(c, list(v)) for c, v in keys]
    for i in (0, len(changed) - 1):
        changed[i][1][0] += 1.0  # (two keys' right-hand x moved by a unit)
    scratch = os.path.join(tree, "scratch")
    os.makedirs(scratch, exist_ok=True)
    p2 = os.path.join(scratch, "posepromote_changed.cfg")
    write_cfg(p2, changed)
    n2 = promote_count(tree, p2)
    check(n2 == 2, "pose_promote dry run on a copy with two keys changed: %d (want 2)" % n2)
    p3 = os.path.join(scratch, "posepromote_fewer.cfg")
    write_cfg(p3, keys[1:])
    n3 = promote_count(tree, p3)
    check(n3 == 0, "pose_promote dry run on a copy with a key left out: %d (want 0: nothing removed)" % n3)
    print("posepromote: dry runs %d / %d / %d (his, two changed, one left out)" % (n0, n2, n3))

    # (posecheck: the promotion written, on a copy of the tables: the keys in effect read back with agpose's precedence
    # are the old ones with exactly the two changed keys his, the golden fingerprint recorded; a value changed by hand
    # after it fails qvr_checks pose_golden)
    src = os.path.join(tree, "Quake", "vr")
    copy = os.path.join(scratch, "posepromote_src")
    os.makedirs(copy, exist_ok=True)
    for name in ("vr_agpose.cpp", "vr_aggrip.cpp"):
        with open(os.path.join(src, name), encoding="utf-8", newline="") as f:
            text = f.read()
        with open(os.path.join(copy, name), "w", encoding="utf-8", newline="") as f:
            f.write(text)
    tool = [sys.executable, "-I", os.path.join(HERE, "pose_defaults.py")]

    def run(*args):
        return subprocess.run(tool + list(args) + ["--src", copy], capture_output=True, text=True).returncode

    with open(os.path.join(src, "vr_agpose.cpp"), encoding="utf-8", newline="") as f:
        before, _ = pose_defaults.effective_of(f.read())
    rc = run("--cfg", p2, "--in-place", "--write")
    with open(os.path.join(copy, "vr_agpose.cpp"), encoding="utf-8", newline="") as f:
        text = f.read()
    after, _ = pose_defaults.effective_of(text)
    moved = sorted(c for c in set(before) | set(after)
                   if c not in before or c not in after or not pose_defaults.close(before[c], after[c]))
    want = sorted(changed[i][0] for i in (0, len(changed) - 1))
    check(rc == 0 and moved == want and all(pose_defaults.close(after[c], dict(changed)[c]) for c in want),
          "the promotion written: keys in effect changed %s (want %s, his values)" % (moved, want))
    check(run("--check-golden") == 0 and run("--check") == 0, "the promotion written: pose_golden and pose_table pass")
    lines, a, b = pose_defaults.block(text, pose_defaults.SHIPPED_START)
    code, tokens, i, _ = pose_defaults.table_rows(lines[a:b])[0]
    nums = pose_defaults.floats(", ".join(tokens))
    lines[a + i] = pose_defaults.row_text(code, [nums[0] + 1.0] + nums[1:])
    with open(os.path.join(copy, "vr_agpose.cpp"), "w", encoding="utf-8", newline="") as f:
        f.write("\n".join(lines))
    check(run("--check-golden") == 1, "a key changed by hand after the promotion: pose_golden fails")
    print("posepromote: %d passed, %d failed" % (passed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
