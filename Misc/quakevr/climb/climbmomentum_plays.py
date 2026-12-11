# Mock-hand plays for climbmomentum_test.sh (ROUND28 "climbmomentum"; vr_climb_momentum, vr_climb_push):
# python climbmomentum_plays.py <out dir>  writes fling.txt, push2.txt, pushmain.txt, water.txt there.
#   fling     e1m1's ledge (both hands on its lip, climb_plays' 1.95 m) gripped, held, then pulled down hard (0.6 m in
#             0.15 s: 4 m/s) and let go at the pull's end, in the air: the release's fling (vr_climb_momentum)
#   push2     both hands raised over a chest-high top ahead (0.9 m ahead, 1.55 m up), then pushed down onto it and on
#             to 0.75 m (0.8 m in 0.6 s), no grip pressed: the push's hold, the lift and the mantle (vr_climb_push)
#   pushmain  the same with the main hand alone (it holds the shotgun), the off hand down by the side
#   water     the start map's pool: swimming west to its edge (the stick forward, the jump held at the surface), the
#             main hand raised over the edge's top and pushed down 0.9 m in a second, no grip (mp_test's waterclimb
#             play without its +grabmain)
import os
import sys

GRIP_AT = 1.09  # s: grip2's press, the hands at the top's lip on their way down


def write(path, lines):
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")


def fling():
    L = []
    for h, x in (("off", -0.12), ("main", 0.12)):
        L += [f"0.000 {h} {x} 1.2 -0.3 0 0 0", f"0.500 {h} {x} 1.95 -0.69 0 0 0", f"1.200 {h} {x} 1.95 -0.69 0 0 0",
              f"1.350 {h} {x} 1.35 -0.69 0 0 0", f"4.000 {h} {x} 1.35 -0.69 0 0 0"]
    L += ["0.700 cmd +graboff", "0.750 cmd +grabmain", "1.350 cmd -graboff", "1.350 cmd -grabmain"]
    return L


def push(hands):
    L = []
    for h, x in (("off", -0.15), ("main", 0.15)):
        if h in hands:
            L += [f"0.000 {h} {x} 1.2 -0.3 0 0 0", f"0.600 {h} {x} 1.55 -0.9 0 0 0", f"1.000 {h} {x} 1.55 -0.9 0 0 0",
                  f"1.600 {h} {x} 0.75 -0.9 0 0 0", f"5.000 {h} {x} 0.75 -0.9 0 0 0"]
        else:
            L += [f"0.000 {h} {x * 2} 1.0 -0.1 0 0 0", f"5.000 {h} {x * 2} 1.0 -0.1 0 0 0"]
    return L


def water():
    hand = "main 0.15 %.2f -0.40 70 0 0"
    return ["0.000 head 0 1.646 0", "0.000 off -0.30 1.1 -0.2 70 0 0", "0.000 " + hand % 1.5, "2.500 " + hand % 1.5,
            "3.500 " + hand % 0.6, "6.000 " + hand % 0.6, "0.000 cmd +jump", "0.000 cmd vr_mock_stick off 0 1",
            "3.600 cmd -jump", "3.600 cmd vr_mock_stick off 0 0"]


def done(L, t):
    # the play's end: where he is, then the marker the test quits on (CM_DONE)
    return L + [f"{t:.3f} cmd viewpos", f"{t + 0.02:.3f} cmd echo CM_DONE"]


def main():
    out = sys.argv[1]
    write(os.path.join(out, "fling.txt"), done(fling(), 3.0))
    write(os.path.join(out, "push2.txt"), done(push(("off", "main")), 4.0))
    write(os.path.join(out, "pushmain.txt"), done(push(("main",)), 4.0))
    write(os.path.join(out, "water.txt"), done(water(), 5.5))
    # grip2: the push2 play gripped as the hands come down to the top (the old climb's way over, for its time)
    write(os.path.join(out, "grip2.txt"), done(push(("off", "main")) + [f"{GRIP_AT:.3f} cmd +graboff", f"{GRIP_AT:.3f} cmd +grabmain"], 4.0))


if __name__ == "__main__":
    main()
