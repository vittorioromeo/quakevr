#!/usr/bin/env python3
"""check_calls.py <out dir> -- every Hexen II call with arguments sets them up as the VM does.

Hexen II passes a call's first two arguments in the statement's b and c (OP_CALLnH); the VM copies c to OFS_PARM1 and
b to OFS_PARM0 just before the call. The backend writes those copies on the call's own line, c first, each as a store
by name of the argument's own width (`F(OFS_PARM1) = G->x;`, `I(OFS_PARM0) = e;`, `QSETV(OFS_PARM0, v);`). This checks
every call in the generated C++ (QCPP_BUILTIN / QCPP_CALL / QCPP_CALLD with n arguments): PARM1 then PARM0 for n >= 2,
PARM0 for n == 1, nothing for n == 0. A call written without them runs with stale parameters (the bug it guards).
"""
import glob
import re
import sys

CALL = re.compile(r"QCPP_(?:BUILTIN|CALL|CALLD)\(\d+, (\d+),")
SETUP = re.compile(r"(?:QSETV\(OFS_PARM(\d)|\b[FI]\(OFS_PARM(\d)\) =)")
RAW = re.compile(r"QCPP_H2_ARG\(")  # the old copy by raw offset: an offset the merge would have to find


def check(path):
    bad = []
    n_calls = 0
    for ln, line in enumerate(open(path), 1):
        if RAW.search(line):
            bad.append("%s:%d: a copy by raw offset (QCPP_H2_ARG): %s" % (path, ln, line.strip()[:140]))
        m = CALL.search(line)
        if not m:
            continue
        n_calls += 1
        n = int(m.group(1))
        before = line[: m.start()]
        parms = [int(next(g for g in x if g)) for x in SETUP.findall(before)]
        want = [1, 0] if n >= 2 else [0] if n == 1 else []
        ok = parms[-len(want):] == want if want else not (parms and parms[-1] in (0, 1))
        if not ok:
            bad.append("%s:%d: %d arguments, sets %s: %s" % (path, ln, n, parms, line.strip()[:140]))
    return n_calls, bad


def main():
    total, bad = 0, []
    for f in sorted(glob.glob(sys.argv[1] + "/qc_*.cpp")):
        n, b = check(f)
        total += n
        bad += b
    for b in bad[:20]:
        print(b)
    print("check_calls: %d calls, %d without the VM's argument copies" % (total, len(bad)))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
