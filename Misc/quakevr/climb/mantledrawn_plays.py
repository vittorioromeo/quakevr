# Mock-hand plays for mantledrawn_test.sh (ROUND28 "vrfeel2": the drawn hands and weapons out of the ledge while
# mantling): python mantledrawn_plays.py <out dir>  writes there (hands: x right, y up, z back, metres; pitch yaw roll):
#   hang_<hands>.txt  his note's case on vrmantle's 48 block: the hands (m main, mo both) raised over its top 0.9 m
#                     ahead (16 units in from the lip), pushed down 0.2 m (a hold; the head too low to mantle: a hang),
#                     held 1 s, the wrists turned 35 degrees down over 0.5 s (the weapon into the top), held 1 s, then
#                     pushed down 0.5 m more (the mantle), the hands left low
#   hang_fire.txt     hang_m with three shots (mantledrawn_test.sh's fire case)
#   grip.txt          an empty main hand gripping the 48 block's lip and pulling down 0.9 m in a second (the mantle)
import os
import sys

TOP48 = 1.55  # the 48 block's top as a mock hand's height, as vrmantle_plays.py has it (the mock's eyes are 7.5 units over it: a 64 top is over them, no push)


def write(path, lines):
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")


def done(L, t):
    return L + [f"{t:.3f} cmd viewpos", f"{t + 0.02:.3f} cmd echo VM_DONE"]


def hang(hands):
    L = []
    for h, x, roll in (("off", -0.15, -90), ("main", 0.15, 90)):
        if h[0] in hands:
            lvl, down = f"0 0 {roll}", f"35 0 {roll}"
            L += [f"0.000 {h} {x} 1.3 -0.3 {lvl}", f"0.600 {h} {x} {TOP48} -0.9 {lvl}", f"1.000 {h} {x} {TOP48} -0.9 {lvl}",
                  f"1.300 {h} {x} {TOP48 - 0.2:.3f} -0.9 {lvl}", f"2.300 {h} {x} {TOP48 - 0.2:.3f} -0.9 {lvl}",
                  f"2.800 {h} {x} {TOP48 - 0.2:.3f} -0.9 {down}", f"3.800 {h} {x} {TOP48 - 0.2:.3f} -0.9 {down}",
                  f"4.300 {h} {x} {TOP48 - 0.8:.3f} -0.9 {down}", f"9.000 {h} {x} {TOP48 - 0.8:.3f} -0.9 {down}"]
        else:
            L += [f"0.000 {h} {x * 2} 1.0 -0.1 0 0 0", f"9.000 {h} {x * 2} 1.0 -0.1 0 0 0"]
    return done(L, 6.5)


def grip():
    a = "0 0 90"
    L = [f"0.000 main 0.15 1.3 -0.3 {a}", f"0.600 main 0.15 1.49 -0.6 {a}", f"1.000 main 0.15 1.49 -0.6 {a}",
         f"2.000 main 0.15 0.59 -0.6 {a}", f"9.000 main 0.15 0.59 -0.6 {a}", "0.800 cmd +grabmain", "3.500 cmd -grabmain",
         "0.000 off -0.3 1.0 -0.1 0 0 0", "9.000 off -0.3 1.0 -0.1 0 0 0"]
    return done(L, 5.0)


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    for hands in ("m", "mo"):
        write(os.path.join(out, f"hang_{hands}.txt"), hang(hands))
    write(os.path.join(out, "grip.txt"), grip())
    # hang_fire.txt: hang_m with the trigger pulled three times: at 0.3 s (the hand free), at 2.0 s (it has held for
    # 0.7 s, the controller 0.2 m under the top and level, the drawn weapon resting on the top) and at 3.3 s (the wrist
    # turned down)
    fire = []
    for t in (0.3, 2.0, 3.3):
        fire += [f"{t:.3f} cmd +attack", f"{t:.3f} cmd vr_mock_button main trigger 1",
                 f"{t + 0.05:.3f} cmd -attack", f"{t + 0.05:.3f} cmd vr_mock_button main trigger 0"]
    write(os.path.join(out, "hang_fire.txt"), hang("m") + fire)


if __name__ == "__main__":
    main()
