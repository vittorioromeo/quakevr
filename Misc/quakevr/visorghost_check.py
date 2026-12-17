"""visorghost_check.py <log> -- visorghost_test.sh's verdict: each case's atlas check ("visor: atlas check: panels P,
texels T, differing D") with panels built and no texel differing from a fresh build of the atlas."""
import re
import sys

CASES = ["alive", "deadcon", "deadmenu", "load"]


def main():
    text = open(sys.argv[1], encoding="utf-8", errors="replace").read()
    results = {}
    case = None
    for line in text.splitlines():
        m = re.search(r"visorghost_test: case (\w+)", line)
        if m:
            case = m.group(1)
            continue
        m = re.search(r"visor: atlas check: panels (\d+), texels (\d+), differing (\d+)( \(not built again[^)]*\))?(.*)", line)
        if m and case:
            results[case] = (int(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(4) or "", m.group(5).strip())
            case = None
    passed = failed = 0
    for c in CASES:
        r = results.get(c)
        ok = r is not None and r[0] > 0 and r[1] > 0 and r[2] == 0 and not r[3]
        detail = "no atlas check" if r is None else "panels %d, texels %d, differing %d%s %s" % r
        print("%s %s: %s" % ("PASS" if ok else "FAIL", c, detail))
        passed += ok
        failed += not ok
    ended = "visorghost_test: end" in text
    if not ended:
        print("FAIL end: the run did not reach its end")
        failed += 1
    print("visorghost_test: %d passed, %d failed" % (passed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
