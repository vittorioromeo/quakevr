"""Foot strikes against map lights, a wall torch and a crate. Run footstrike_test.py <kit tree> [cases...]."""
import re
import sys

import footpress_test as feet
import qvrtest
from slimelegs_test import pose


def stomp(t):
    angle, axis, knee = pose(t + 6.5, 1) if t >= 3 else (0, 0, 0)
    # Lift the bent leg ahead of the hip and drive straight down over the crate.
    return angle + 20 * max(0, min(1, (t - 3) / .55, (4.6 - t) / .4)), knee, axis


SETUP = "god;notarget;wait45;developer 1;vr_flatplay_debug 2;vr_debug_stamina_hold 1;"
TORCH = "map vrfiringrange;" + SETUP
HALL = "map vrtesthall;" + SETUP + "setpos 0 -288 25 0 0 0;wait20;"
CRATE = "vr_crate_health 9999;vr_physics_spawn vr_crate 28;wait40;vr_physics_list vr_crate;"
# The glass at -1304 -112 115..129 has a three-unit metal lid. Test the contact, independent of lamp health.
LIGHTS = ("map vrstart;" + SETUP + "tune vr_shootlights_health 1;vr_shootlights_lamps;"
          "setpos -1276 -112 122 0 180 0;wait10;vr_flat_kick_now;wait69;vr_shootlights_lamps;"
          "vr_shootlights_lamps mend;setpos -1276 -112 140 0 180 0;wait10;impulse 113;wait60;vr_shootlights_lamps;"
          "vr_shootlights_lamps mend;setpos -1280 -112 140 55 180 0;wait10;impulse 114;wait60;vr_shootlights_lamps;"
          "vr_shootlights_lamps mend;setpos -1258 -112 140 55 180 0;wait10;impulse 114;wait60;vr_shootlights_lamps;")
PATTERN = 'walltorch: knocked|flatkick: foot pushed|foot strike:|flatstomp:|vr_crate .*health 99|vr_shootlights_lamps:'
CASES = {
    # setup, after alignment, tracking input, kick command, flat
    'lanterns': (LIGHTS, '', None, '', True),
    'crate': (HALL, CRATE, None, 'impulse 113;wait45;vr_physics_list vr_crate;', True),
    'torch': (TORCH + 'setpos -565 -760 76 0 180 0;', '', None, 'vr_flat_kick_now;wait60;', True),
    'controller': (TORCH + 'setpos -565 -760 72 0 180 0;vr_mock_look 0 0;', '', None, 'vr_flat_kick 1;vr_kick;wait75;', False),
    'tracked': (TORCH + 'setpos -566 -760 85 0 180 0;vr_mock_look 0 0;', '', feet.kick, '', False),
    'sweep': (HALL, CRATE, feet.sweep, '', False),
    'stomp': (HALL, CRATE, stomp, '', False),
}


def judge(name, out):
    if 'footdone' not in out or re.search('Host_Error|Unknown command|ENGINE CRASH', out):
        return False
    if name == 'lanterns':
        counts = [int(n) for n in re.findall(r'(\d+) broken', out)]
        return len(counts) == 5 and counts[0] == counts[-1] == 0 and min(counts[1:4]) > 0
    if name == 'crate':
        bodies = re.findall(r'(\d+) vr_crate ([-.\d]+) ([-.\d]+) .*health (99\d\d)', out)
        return (len(bodies) == 2 and bodies[0][0] == bodies[1][0] and bodies[0][1:3] != bodies[1][1:3]
                and int(bodies[1][3]) < int(bodies[0][3]) and out.count('flatkick: foot pushed vr_crate') == 1)
    if name == 'sweep':
        return 'impulse 113 ' in out and out.count('flatkick: foot pushed vr_crate') == 1
    if name == 'stomp':
        return 'impulse 114 ' in out and re.search(r'flatstomp: on \d+ \(a prop\).*pushed 1', out)
    return (name != 'tracked' or 'impulse 19 ' in out) and out.count('walltorch: knocked off its wall by player') == 1


def main():
    failed = 0
    cases = sys.argv[2:] or CASES
    for name in cases:
        scene, obj, motion, action, flat = CASES[name]
        out = feet.play_scene(sys.argv[1], qvrtest.lane(), scene + 'vr_bodytrack_slime_contacts 0;', obj,
                              motion, int(bool(motion)), action, flat, PATTERN)
        ok = judge(name, out)
        print('PASS' if ok else 'FAIL', name)
        if not ok:
            print(out)
            failed += 1
    print(f'footstrike_test: {len(cases) - failed} passed, {failed} failed')
    return int(bool(failed))


if __name__ == '__main__':
    sys.exit(main())
