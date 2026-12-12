# Mock-hand plays for vrmantle_test.sh (ROUND28 "vrmantle": Automatic Mantling, the way out of water):
# python vrmantle_plays.py <out dir>  writes there (hands: x right, y up, z back, metres; pitch yaw roll):
#   push_<hands>_<rate>.txt   the hands (m main, o off, mo both) raised over a top 0.9 m ahead, then pushed straight
#                             down from 1.55 m (the 48 block's top) by 0.8 m at <rate> m/s x 100 (050: 0.5 m/s)
#   pushup.txt                the same at 1.33 m/s, both palms turned up
#   swing.txt                 the main hand swung down and forward over the top (as far ahead as down): no push
#   waist.txt, rung.txt       the main hand's push at 1.33 m/s onto the 32 block's top; onto a rung (56 up) and the trim
#   pool_<grip|push>_<n>.txt  swimming to pool n's north edge (the stick forward, the jump held), then the main hand
#                             raised over the edge: grip, pressed at the lip and pulled down 0.9 m in a second; push, no
#                             grip, pushed down on the top
#   pool_swim_<n>.txt         the same swim with both hands stroking down in the water, no grip: no lift out
#   sweep_<walk|rest|holster|chop|punch>.txt  the false-grab sweep beside the waist-high block: motions that must
#                             not take hold (each repeated; vrmantle_test.sh counts the holds)
import os
import sys

PALM = {"main": "0 0 90", "off": "0 0 -90"}  # the mock's hands turned palm down (vr_climb_debug 3: 0 degrees off)
UP = {"main": "0 0 -90", "off": "0 0 90"}
LEVEL = "0 0 0"
# Pool n's edge top as a mock hand's height, metres: a swimmer at the surface (the jump held) floats with the edge's
# top the water's height over the edge and 32.2 units over the mock's floor (probed: the hand's place as it grips),
# 37.8 units a metre (the mock's world scale 1.2).
POOL_TOP = [(s + 32.2) / 37.8 for s in (8, 16, 24, 32, 16)]


def write(path, lines):
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")


def done(L, t):
    return L + [f"{t:.3f} cmd viewpos", f"{t + 0.02:.3f} cmd echo VM_DONE"]


def push(hands, rate, top=1.55, turn=None, ahead=0.9):
    L = []
    t1 = 1.0 + 0.8 / rate
    for h, x in (("off", -0.15), ("main", 0.15)):
        if h[0] in hands:
            a = (turn or PALM)[h]
            L += [f"0.000 {h} {x} 1.2 -0.3 {a}", f"0.600 {h} {x} {top} -{ahead} {a}", f"1.000 {h} {x} {top} -{ahead} {a}",
                  f"{t1:.3f} {h} {x} {top - 0.8:.3f} -{ahead} {a}", f"{t1 + 4:.3f} {h} {x} {top - 0.8:.3f} -{ahead} {a}"]
        else:
            L += [f"0.000 {h} {x * 2} 1.0 -0.1 {LEVEL}", f"{t1 + 4:.3f} {h} {x * 2} 1.0 -0.1 {LEVEL}"]
    return done(L, t1 + 2.5)


def swing():
    a = PALM["main"]
    L = [f"0.000 main 0.15 1.75 -0.3 {a}", f"1.000 main 0.15 1.75 -0.3 {a}", f"1.500 main 0.15 1.15 -0.9 {a}",
         f"5.000 main 0.15 1.15 -0.9 {a}", f"0.000 off -0.3 1.0 -0.1 {LEVEL}", f"5.000 off -0.3 1.0 -0.1 {LEVEL}"]
    return done(L, 3.5)


def pool(n, how):
    top = POOL_TOP[n]
    a = PALM["main"]
    hand = "main 0.15 %.3f -%.2f " + a
    L = ["0.000 head 0 1.646 0", f"0.000 off -0.30 {top - 0.5:.3f} -0.2 {LEVEL}", "0.000 cmd +jump", "0.000 cmd vr_mock_stick off 0 1"]
    if how == "swim":
        # both hands stroke down in the water, three times, no grip
        for h, x in (("off", -0.25), ("main", 0.25)):
            L = [l for l in L if f" {h} " not in l]
            for k in range(3):
                t = 2.0 + k * 1.2
                L += [f"{t:.3f} {h} {x} {top - 0.1:.3f} -0.45 {PALM[h]}", f"{t + 0.4:.3f} {h} {x} {top - 0.8:.3f} -0.45 {PALM[h]}",
                      f"{t + 1.0:.3f} {h} {x} {top - 0.1:.3f} -0.45 {UP[h]}"]
        return done(L + ["5.600 cmd -jump", "5.600 cmd vr_mock_stick off 0 0"], 6.5)
    if how == "grip":
        L += ["0.000 " + hand % (top + 0.3, 0.2), "2.500 " + hand % (top + 0.3, 0.2), "2.900 " + hand % (top, 0.3),
              "3.100 " + hand % (top, 0.3), "4.100 " + hand % (top - 0.9, 0.3), "9.000 " + hand % (top - 0.9, 0.3),
              "3.000 cmd +grabmain", "3.050 cmd -jump", "3.050 cmd vr_mock_stick off 0 0"]
    else:
        L += ["0.000 " + hand % (top + 0.3, 0.2), "2.500 " + hand % (top + 0.3, 0.2), "2.900 " + hand % (top + 0.25, 0.6),
              "3.100 " + hand % (top + 0.25, 0.6), "4.100 " + hand % (top - 0.75, 0.6), "9.000 " + hand % (top - 0.75, 0.6),
              "3.600 cmd -jump", "3.600 cmd vr_mock_stick off 0 0"]
    return done(L, 6.5)


def sweep(kind):
    # beside the waist-high block (its top 32 units: about 1.02 m; its lip 18 units ahead: 0.57 m)
    L, n = [], 6
    for k in range(n):
        t = 0.5 + k * 1.5
        if kind == "walk":  # arms swinging as he walks along it, the hands passing over its top on their way down
            for h, x, ph in (("main", 0.22, 0.0), ("off", -0.22, 0.75)):
                L += [f"{t + ph:.3f} {h} {x} 1.25 -0.75 {LEVEL}", f"{t + ph + 0.35:.3f} {h} {x} 0.95 -0.45 {LEVEL}",
                      f"{t + ph + 0.75:.3f} {h} {x} 1.0 -0.1 {LEVEL}"]
        elif kind == "rest":  # hands lowered slowly onto the top, palms down (leaning on a table)
            for h, x in (("main", 0.2), ("off", -0.2)):
                L += [f"{t:.3f} {h} {x} 1.3 -0.8 {PALM[h]}", f"{t + 1.0:.3f} {h} {x} 0.98 -0.8 {PALM[h]}"]
        elif kind == "holster":  # the hand from over the top down and back to the hip, and up again
            L += [f"{t:.3f} main 0.2 1.3 -0.75 {LEVEL}", f"{t + 0.5:.3f} main 0.25 0.9 -0.05 {LEVEL}",
                  f"{t + 1.0:.3f} main 0.2 1.3 -0.75 {LEVEL}"]
        elif kind == "chop":  # the weapon's hand chopping down through the top's height, fast
            L += [f"{t:.3f} main 0.15 1.7 -0.6 -40 0 0", f"{t + 0.15:.3f} main 0.15 0.95 -0.85 40 0 0",
                  f"{t + 1.0:.3f} main 0.15 1.7 -0.6 -40 0 0"]
        elif kind == "punch":  # empty hands punching forward and down over the top
            for h, x, ph in (("main", 0.15, 0.0), ("off", -0.15, 0.6)):
                L += [f"{t + ph:.3f} {h} {x} 1.35 -0.25 {LEVEL}", f"{t + ph + 0.15:.3f} {h} {x} 1.0 -0.85 {LEVEL}",
                      f"{t + ph + 0.5:.3f} {h} {x} 1.35 -0.25 {LEVEL}"]
    if kind in ("holster", "chop"):
        L += [f"0.000 off -0.3 1.0 -0.1 {LEVEL}", f"{n * 1.5 + 2:.3f} off -0.3 1.0 -0.1 {LEVEL}"]
    return done(L, n * 1.5 + 1.5)


def main():
    out = sys.argv[1]
    if len(sys.argv) > 2:  # the probed pool tops, metres over the tracking floor
        for i, v in enumerate(sys.argv[2:7]):
            POOL_TOP[i] = float(v)
    for hands in ("m", "o", "mo"):
        for rate in (0.3, 1.33, 5.0):
            write(os.path.join(out, f"push_{hands}_{int(round(rate * 100)):03d}.txt"), push(hands, rate))
    write(os.path.join(out, "pushup.txt"), push("mo", 1.33, turn=UP))
    write(os.path.join(out, "swing.txt"), swing())
    write(os.path.join(out, "waist.txt"), push("m", 1.33, top=1.04))
    write(os.path.join(out, "rung.txt"), push("m", 1.33, top=1.80, ahead=0.66))
    write(os.path.join(out, "trim.txt"), push("m", 1.33, top=1.55, ahead=0.62))
    for n in range(5):
        for how in ("grip", "push", "swim"):
            write(os.path.join(out, f"pool_{how}_{n}.txt"), pool(n, how))
    for kind in ("walk", "rest", "holster", "chop", "punch"):
        write(os.path.join(out, f"sweep_{kind}.txt"), sweep(kind))


if __name__ == "__main__":
    main()
