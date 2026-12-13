"""terrain_walk_test.py <agent> -- walk across nearby floor planes on vrstart, and check step and wall limits.
The first route uses the reported save's coordinates and heading. No save file is needed.
"""

import re
import sys

import qvrtest

START = "-936.478088 -906.011841 40.028133 15.545654 35.101318 0"
# Fixed 72 Hz movement intervals. Read the actual server position while still holding forward.
ROUTES = [
    ("vrstart", "seam_run", START, 72, lambda x, y, z: x > -740 and y > -780 and z > 55),
    ("vrstart", "seam_walk", START, 72, lambda x, y, z: x > -820 and y > -830 and z > 45),
    ("vrstart", "north", "-888 8 128.031 0 90 0", 60, lambda x, y, z: y > 150),
    ("vrtesthall", "ramp", "-160 400 24.1 0 90 0", 42, lambda x, y, z: y > 510 and z > 45),
    ("vrtesthall", "stairs16", "20 590 24.1 0 0 0", 54, lambda x, y, z: x > 140 and z > 70),
    ("vrtesthall", "step32", "0 240 24.1 0 90 0", 54, lambda x, y, z: 343 < y < 345 and z < 25),
    ("vrtesthall", "wall", "500 100 24.1 0 0 0", 54, lambda x, y, z: 631 < x < 633 and z < 25),
]


def main(agent):
    t = qvrtest.Tally("terrain_walk_test")
    for mode in ("flat", "vr"):
        args = ["-ExtraArgs", "-flatscreenmode"] if mode == "flat" else []
        press, release = ("+forward", "-forward") if mode == "flat" else ("vr_mock_stick off 0 1", "vr_mock_stick off 0 0")
        script = []
        current = ""
        for level, tag, pose, frames, _ in ROUTES:
            if current != level:
                script.append(f"map {level};wait15;god;notarget;vr_mock_look 0 0;wait5")
                current = level
            run = int(tag != "seam_walk")
            script.append(f"cl_alwaysrun {run};setpos {pose};noclip;wait15;{press};wait{frames};"
                          f"echo terrain {tag};vr_stuck_info;{release}")
        script.append("echo terrain done;toggleconsole;quit")
        text = qvrtest.run_sh(agent, args + ["-Script", ";".join(script), "-Filter", "^terrain |^vr_stuck_info: player|ERROR",
                                             "-QuitOn", "^terrain done", "-Timeout", "180"])
        results = dict(re.findall(r"^terrain (\w+)\s*\nvr_stuck_info: player at (.+)", text, re.M))
        for _, tag, _, _, test in ROUTES:
            line = results.get(tag, "")
            match = re.match(r"([-.\d]+) ([-.\d]+) ([-.\d]+), in nothing .*freed 0 times", line)
            t.check(match and test(*map(float, match.groups())), f"{mode} {tag} {line[:64]}")
        t.check("terrain done" in text, f"{mode} finished")
    return t.verdict()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
