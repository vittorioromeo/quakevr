# Mock-hand plays for physbugs_climb_test.sh: python physbugs_climb_plays.py <folder>
#   pbc_stand  both hands on a lip 48 over the feet, held still           pbc_hang   the same, pulled up 15 cm
#   pbc_bank   swimming to vrmantle's pool 1 bank, the armed hand pushed down on it, some 4 units further once it holds
#   pbc_flush  both hands on e1m1's ledge (the body flush against its wall) pulled down 0.7 m, let go at 3.6 s
#   pbc_low    the same pulled down 0.45 m: too low for a mantle         pbc_jump   pbc_flush, a jump at 3.3 s instead
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import climb_plays as c  # noqa: E402
import vrmantle_plays as v  # noqa: E402


def bank(n, further):
    top, palm = v.POOL_TOP[n], v.PALM["main"]
    L = [f"0.000 head 0 1.646 0", f"0.000 off -0.30 {top - 0.5:.3f} -0.2 {v.LEVEL}", "0.000 cmd +jump", "0.000 cmd vr_mock_stick off 0 1"]
    for t, y, z in ((0, top + 0.3, 0.2), (2.5, top + 0.3, 0.2), (2.9, top + 0.25, 0.6), (3.1, top + 0.25, 0.6),
                    (3.35 + further, top - further, 0.6), (9, top - further, 0.6)):
        L.append(f"{t:.3f} main 0.15 {y:.3f} -{z:.2f} {palm}")
    return L + ["3.600 cmd -jump", "3.600 cmd vr_mock_stick off 0 0"]


def ledge(low, end):
    L, _ = c.pullup(1.95, low, -0.69, -0.69, 6.0)
    return [line for line in L if "-grab" not in line] + end


LET_GO = ["3.600 cmd -graboff", "3.600 cmd -grabmain"]
out = sys.argv[1]
os.makedirs(out, exist_ok=True)
for name, lines in (("stand", c.pullup(1.52, 1.52, -0.69, -0.69)[0]), ("hang", c.pullup(1.52, 1.37, -0.69, -0.69)[0]), ("bank", bank(1, 0.1)),
                    ("flush", ledge(1.25, LET_GO)), ("low", ledge(1.5, LET_GO)), ("jump", ledge(1.25, ["3.300 cmd +jump", "3.400 cmd -jump"]))):
    c.write(f"{out}/pbc_{name}.txt", lines)
