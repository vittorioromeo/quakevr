"""crouchfps_test.py <agent> -- a flat-screen crouch against a thick wall costs no more than standing in the open
(docs/vr-port/ROUND28.md, "crouchfps"; his note 2026-12-10: "a huge FPS drop if you crouch and look at the wall").

e3m1 at his save's spot (the Termination Central passage, 1976 -296), -flatscreenmode, the shotgun in hand:
  open    standing, looking down the corridor (yaw 90): the gun meets nothing;
  wall    crouched (+flatcrouch) facing the wall (yaw 0): the weapon's pose against it (vr_flatsight.cpp pushBack) traces
          ~1,300 lines three times a frame, and every one meets the world.
Three of each, interleaved (open, wall, open, wall, ...), 150 frames each after 40 to settle; the profiler's CPU busy
(vr_profile 1) per phase. Passes when the wall's median is within 50% of the open's (next before the fix: 17 ms against
4, SV_MoveHoles probing the wall's thickness for every world hit, carved or not: vr_worldholes.cpp buildCarveRecord;
the world holes are removed since, geomodflag).
A timing test: run it alone (its ratio is taken within one run, so a busy machine slows both phases alike).
Then (flatsight1, ROUND28) the gun pose's wall searches, kept for the frame (vr_flat_wall_memo): crouched at the wall,
still and then turning, each pose made both ways and compared (vr_flat_wall_memo 2): none differs, and the frame's
later poses take the kept searches (more taken than made: still, one search a frame for three poses).
Prints "crouchfps_test: PASS/FAIL <what>" and "crouchfps_test: N passed, M failed"; the run ends on "crouchfps done".
"""

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvrtest  # noqa: E402

T = qvrtest.Tally("crouchfps_test")

ROUNDS = 3
LIMIT = 1.5  # the wall's median CPU busy at most this many times the open's
SPOT = "setpos 1976 -296 -85"
PHASES = {
    "open": "-flatcrouch;%s 0 90 0" % SPOT,
    "wall": "+flatcrouch;%s 0 0 0" % SPOT,
}

PHASE = re.compile(r"^crouchfps phase (\w+)", re.M)
BUSY = re.compile(r"frames in .*?CPU\s+busy\s+([\d.]+)", re.S)
MEMO = re.compile(r"^crouchfps memo\s*\n(?:.*\n)*?flatmemo: (\d+) searched, (\d+) reused, (\d+) checked, (\d+) differ",
                  re.M)


def script():
    s = ["map e3m1", "wait15", "god", "notarget", "vr_test_give_wid 4", "impulse 149", "wait30",
         "vr_profile_detail 1", "vr_profile_interval 0", "vr_profile 1"]
    for _ in range(ROUNDS):
        for name in ("open", "wall"):
            s += [PHASES[name], "wait40", "vr_profile_dump", "echo crouchfps phase " + name, "wait150", "vr_profile_dump"]
    s += ["+flatcrouch;%s 0 0 0" % SPOT, "wait60", "vr_flat_wall_memo 2", "vr_flat_wall_memo_report", "wait60",
          "+right", "wait20", "-right", "wait10", "echo crouchfps memo", "vr_flat_wall_memo_report", "vr_flat_wall_memo 1"]
    s += ["-flatcrouch", "echo crouchfps done", "toggleconsole", "quit"]
    return ";".join(s)


def parse(text):
    """Each phase's CPU busy (ms a frame): the first profile line after its marker."""
    out = {"open": [], "wall": []}
    marks = list(PHASE.finditer(text))
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        b = BUSY.search(text, m.end(), end)
        if b and m.group(1) in out:
            out[m.group(1)].append(float(b.group(1)))
    return out


def median(v):
    v = sorted(v)
    n = len(v)
    return (v[n // 2] + v[(n - 1) // 2]) / 2.0 if n else 0.0


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "crouchfps"
    text = qvrtest.run_sh(agent, ["-ExtraArgs", "-flatscreenmode", "-Script", script(),
                                  "-Filter", "frames in|CPU busy|^crouchfps|^flatmemo|rror", "-QuitOn", "crouchfps done",
                                  "-Timeout", "240"])
    p = parse(text)
    T.check(len(p["open"]) == ROUNDS and len(p["wall"]) == ROUNDS,
            "every phase measured (open %d, wall %d of %d)" % (len(p["open"]), len(p["wall"]), ROUNDS))
    o, w = median(p["open"]), median(p["wall"])
    T.check(o > 0.0 and w <= LIMIT * o,
            "crouched at the wall %.2f ms a frame (CPU busy, median of %s) against %.2f standing in the open (%s): "
            "%.2fx, at most %.2fx" % (w, " ".join("%.2f" % x for x in p["wall"]), o,
                                     " ".join("%.2f" % x for x in p["open"]), w / o if o > 0 else 0.0, LIMIT))
    m = MEMO.search(text)
    made, taken, checked, differ = (int(x) for x in m.groups()) if m else (0, 0, 0, -1)
    T.check(m is not None and checked > 0 and differ == 0,
            "the wall searches kept for the frame: %d poses compared with searching each, %d differ" % (checked, differ))
    T.check(taken > made, "the frame's later poses take them: %d searches made, %d taken" % (made, taken))
    return T.verdict()


if __name__ == "__main__":
    sys.exit(main())
