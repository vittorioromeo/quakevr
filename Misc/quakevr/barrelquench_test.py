"""barrelquench_test.py -- quench2 (Quake/vr/vr_gunfx.cpp muzzleWet / quenchAt; archive/ROUND26.md, "quench2"): a glowing
barrel dipped in water is quenched as a hot blade is (a hiss, steam, a buzz once, scaled by its heat) and falls to cold
in 0.25 s; shots with the muzzle under water add no heat; back on dry land it heats as before; Barrel Heat off: none of it.

    python Misc/quakevr/barrelquench_test.py <agent> [--flat]   (the kit: qvrtest.KIT; --flat: -flatscreenmode)

One run on vrtesthall (fast mode, vr_debug_gunfx 1: "gunfx heat hand H wid W heat X glow Y" each shot, "gunfx quench hand H
wid W heat X vol V" at a quench, "gunfx heat cold hand H wid W after S s peak P" once cold), Heat-Up 1 s, Cool-Down 3 s:
- dry: the nailgun fired 0.75 s on the hall floor (dry): +0.1 a shot;
- dunk: taken into the pool (setpos 384 -256 -80): one quench line at its heat, then cold within 0.5 s of its last shot
  (not the 2.5 s it takes in air);
- under: 50 nails fired under water: every shot's heat 0, no quench line;
- back: on the hall floor again, fired: +0.1 a shot as before;
- shotgun: one shot (0.35) dunked: a quench quieter than the nailgun's (scaled by the heat);
- off: vr_gunfx_heat 0, the nailgun fired dry then dunked: no quench line.
Prints "barrelquench_test: PASS/FAIL <what>" lines and "barrelquench_test: N passed, M failed".
"""

import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvrtest  # noqa: E402

HEAT = re.compile(r"gunfx heat hand (\d+) wid (\d+) heat ([\d.]+) glow ([\d.]+)")
QUENCH = re.compile(r"gunfx quench hand (\d+) wid (\d+) heat ([\d.]+) vol ([\d.]+)")
COLD = re.compile(r"gunfx heat cold hand (\d+) wid (\d+) after ([\d.]+) s peak ([\d.]+)")
PHASE = re.compile(r"quenchtest (\w+)")

T = qvrtest.Tally("barrelquench_test")
check = T.check

DRY = "setpos -300 0 24 0 0 0"
POOL = "setpos 384 -256 -80 0 0 0"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("--flat", action="store_true")
    a = ap.parse_args()
    hand = "" if a.flat else "vr_mock_hand main 0.15 1.2 -0.45 70 0 0;wait5;"
    script = ("map vrtesthall;wait60;god;notarget;vr_debug_gunfx 1;vr_gunfx 1;vr_gunfx_heat 1;vr_gunfx_heat_time 1;"
              "vr_gunfx_cool_time 3;vr_gunfx_heat_glow 1;vr_hotblade_sound 1;vr_weapon_grip_mode 1;vr_reload_mode 0;vr_flat_reload 0;impulse 9;wait2;"
              + hand +
              "vr_test_give_wid 6;impulse 149;wait5;echo quenchtest dry;+attack;wait54;-attack;"
              "echo quenchtest dunk;" + POOL + ";wait72;"
              "echo quenchtest under;+attack;wait365;-attack;wait36;"
              "echo quenchtest back;" + DRY + ";wait36;+attack;wait54;-attack;wait300;"
              "vr_test_give_wid 4;impulse 149;wait5;echo quenchtest shotgun;+attack;wait3;-attack;wait5;"
              + POOL + ";wait72;" + DRY + ";wait36;"
              "vr_gunfx_heat 0;vr_test_give_wid 6;impulse 149;wait5;echo quenchtest off;+attack;wait54;-attack;"
              + POOL + ";wait72;vr_gunfx_heat 1;echo quenchtest end;toggleconsole;quit")
    args = (["-ExtraArgs", "-flatscreenmode"] if a.flat else []) + [
        "-Script", script, "-Filter", "^(gunfx (heat|quench)|quenchtest)", "-QuitOn", "quenchtest end", "-Timeout", "240"]
    lines = qvrtest.run_sh(a.agent, args, timeout=400).splitlines()
    phases = ("dry", "dunk", "under", "back", "shotgun", "off", "end")
    heats = {p: [] for p in phases}
    quenches = {p: [] for p in phases}
    colds = {p: [] for p in phases}
    phase = None
    for l in lines:
        m = PHASE.search(l)
        if m and m.group(1) in heats:
            phase = m.group(1)
            continue
        if not phase:
            continue
        m = HEAT.search(l)
        if m:
            heats[phase].append((int(m.group(2)), float(m.group(3))))
            continue
        m = QUENCH.search(l)
        if m:
            quenches[phase].append((int(m.group(2)), float(m.group(3)), float(m.group(4))))
            continue
        m = COLD.search(l)
        if m:
            colds[phase].append((int(m.group(2)), float(m.group(3)), float(m.group(4))))

    def steps_ok(hs):
        h = [x for _, x in hs]
        return len(h) >= 5 and abs(h[0] - 0.1) < 0.002 and all(abs((b - x) - 0.1) < 0.002 for x, b in zip(h, h[1:]))

    check(steps_ok(heats["dry"]), "dry: the nailgun heats +0.1 a shot (%s)" % [h for _, h in heats["dry"]])
    last = heats["dry"][-1][1] if heats["dry"] else 0.0
    q = quenches["dunk"]
    check(len(q) == 1 and q[0][0] == 6 and abs(q[0][1] - last) < 0.11 and q[0][2] > 0.0,
          "dunk: one quench at its heat %.2f (%s)" % (last, q))
    c = colds["dunk"]
    check(len(c) == 1 and c[0][1] < 0.5, "dunk: cold %s s after its last shot (< 0.5; in air ~2.5)" % (c and c[0][1]))
    u = heats["under"]
    check(len(u) >= 45 and all(h == 0.0 for _, h in u),
          "under: %d shots under water, every heat 0 (max %.3f)" % (len(u), max([h for _, h in u] or [0.0])))
    check(not quenches["under"], "under: no quench while it stays under (%s)" % quenches["under"])
    check(steps_ok(heats["back"]), "back: on dry land it heats +0.1 a shot again (%s)" % [h for _, h in heats["back"]])
    s = quenches["shotgun"]
    check(len(heats["shotgun"]) == 1 and abs(heats["shotgun"][0][1] - 0.35) < 0.002,
          "shotgun: one shot, heat 0.35 (%s)" % heats["shotgun"])
    check(len(s) == 1 and s[0][0] == 4 and q and s[0][2] < q[0][2],
          "shotgun: dunked, a quench quieter than the hot nailgun's (%s vs %s)" % (s, q[:1]))
    check(not quenches["off"] and not quenches["end"], "off: Barrel Heat off, no quench (%s)" % quenches["off"])
    return T.verdict()


if __name__ == "__main__":
    raise SystemExit(main())
