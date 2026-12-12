# vrmantle: the way out of a pool by the hands, swept in single player: the 5 pools of map vrmantle (edges 8, 16, 24,
# 32 over the water; the last shallow), an empty hand's grip pressed early (13 units over the bank, then pulled down
# past the lip) or late (at the lip, then pulled), the hand 6 units past the lip over the bank, at it, and 2, 4, 8
# units short of it (over the water); and the shotgun's hand pushed down (no grip) the same ways.
#   python vrmantle_poolsweep.py [extra console commands] [pools, e.g. 0,4] [offsets, e.g. m3,m1,1]
# A row per pool and way: for each offset "out" (he stands on the floor) or "in", and where the hand took its hold
# (h: units past the lip). Judged: a grip at the lip or past it gets him out of every pool, and a push 6 past it;
# the rest is reported (Grab Leniency's reach afloat is 4.3 units; a push wants the hand over the top). Exit 1 on a miss.
# (A swimmer against the wall floats with his middle 8.9 units from the lip, so 8 short is a hand beside his head.)
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import qvrtest  # noqa: E402

AGENT = os.path.basename(qvrtest.TREE)   # (the worktree this file is in)
OUT = qvrtest.TREE + "/scratch/vrmantle/poolsweep"
PALM = "0 0 90"
SURF = (8, 16, 24, 32, 16)
SHORT = (-6, 0, 2, 4, 8)   # units the hand is short of the lip (negative: past it, over the bank)
LIP_Y = -528.0             # the pools' north edge
BODY, AHEAD = 8.93, 31.5   # probed: the swimmer's middle to the lip, units; a metre ahead of the mock's head, units


def play(n, how, short):
    top = (SURF[n] + 32.2) / 37.8
    ahead = (BODY - short) / AHEAD
    hand = "main 0.15 %.3f -" + "%.3f " % ahead + PALM
    L = ["0.000 head 0 1.646 0", f"0.000 off -0.30 {top - 0.5:.3f} -0.2 0 0 0", "0.000 cmd +jump", "0.000 cmd vr_mock_stick off 0 1",
         "0.000 " + hand % (top + 0.35), "2.500 " + hand % (top + 0.35)]
    if how == "early":   # pressed 13 units over the bank, pulled down past the lip
        L += ["2.600 cmd +grabmain", "2.700 " + hand % (top + 0.35), "3.900 " + hand % (top - 0.9), "9.000 " + hand % (top - 0.9),
              "2.700 cmd viewpos", "3.000 cmd -jump", "3.000 cmd vr_mock_stick off 0 0"]
    elif how == "late":  # pressed at the lip, then pulled
        L += ["2.900 " + hand % top, "3.100 " + hand % top, "4.100 " + hand % (top - 0.9), "9.000 " + hand % (top - 0.9),
              "3.000 cmd +grabmain", "3.000 cmd viewpos", "3.050 cmd -jump", "3.050 cmd vr_mock_stick off 0 0"]
    else:                # the armed hand pushed down on the top, no grip of the ledge
        L += ["2.900 " + hand % (top + 0.25), "3.100 " + hand % (top + 0.25), "4.100 " + hand % (top - 0.75),
              "9.000 " + hand % (top - 0.75), "3.100 cmd viewpos", "3.600 cmd -jump", "3.600 cmd vr_mock_stick off 0 0"]
    return L + ["6.500 cmd viewpos", "6.520 cmd echo VM_DONE"]


def main():
    extra = sys.argv[1] if len(sys.argv) > 1 else ""
    pools = [int(v) for v in sys.argv[2].split(",")] if len(sys.argv) > 2 else list(range(5))
    global SHORT
    if len(sys.argv) > 3:   # (other offsets, e.g. m3,m1,1: m for minus)
        SHORT = tuple(int(v.replace("m", "-")) for v in sys.argv[3].split(","))
    os.makedirs(OUT, exist_ok=True)
    print("pool (edge over the water) way | " + " | ".join("%+d short" % s for s in SHORT) + "   (out/in, the body's z; the hand's y past the lip at its hold)")
    bad = judged = 0
    for n in pools:
        for how in ("early", "late", "push"):
            cells = []
            for short in SHORT:
                path = "%s/%d_%s_%d.txt" % (OUT, n, how, short)
                with open(path, "w", newline="\n") as f:
                    f.write("\n".join(play(n, how, short)) + "\n")
                gun = "+grabmain; wait2; vr_test_give_wid 5; impulse 149; wait10; " if how == "push" else ""
                script = ("map vrmantle; wait15; god; notarget; vr_climb_debug 1; vr_weapon_grip_mode 0; vr_water_jump 0; %s; %s"
                          "setpos %d -548 %d 0 90 0; noclip; wait20; vr_mock_play %s" % (extra, gun, n * 192 + 64, -SURF[n] - 10, path))
                text = qvrtest.run_sh(AGENT, ["-Script", script, "-QuitOn", "VM_DONE", "-Timeout", "120",
                                    "-Filter", "^climb:|Player pos|VM_DONE"])
                z, hold = None, ""
                for line in text.splitlines():
                    m = re.search(r"Player pos: \((\S+) (\S+) (\S+)\)", line)
                    if m:
                        z = float(m.group(3))
                    m = re.search(r"climb: main hand holds at \S+ \(out \S+ \S+; hand (\S+) (\S+) (\S+),", line)
                    if m and not hold.startswith("h"):
                        hold = "h%+.1f" % (float(m.group(2)) - LIP_Y)
                    m = re.search(r"climb: main hand at \((\S+) (\S+) (\S+)\): no hold", line)
                    if m and not hold:
                        hold = "m%+.1f" % (float(m.group(2)) - LIP_Y)
                    if "hand pushes" in line and not hold:
                        hold = "push"
                out = z is not None and z >= 20
                if short <= (-6 if how == "push" else 0):   # (judged: see the top)
                    judged += 1
                    bad += 0 if out else 1
                cells.append("%-3s z %4s %5s" % ("out" if out else "in", "?" if z is None else "%.0f" % z, hold))
            print("%d (%2d) %-5s | %s" % (n, SURF[n], how, " | ".join(cells)))
            sys.stdout.flush()
    print("vrmantle_poolsweep: %d passed, %d failed" % (judged - bad, bad))
    sys.exit(1 if bad else 0)


main()
