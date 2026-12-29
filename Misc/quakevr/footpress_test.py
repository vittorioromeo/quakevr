"""Buttons pressed with the feet: a tracked boot's touch, a tracked strike, the kick key in VR and on a flat screen.

python Misc/quakevr/footpress_test.py <tree> [<case> ...]     (no case: all of them, two games at a time)

Each case is a game of its own: vr_button_spawn puts a button in front of a player facing east in vrtesthall, synthetic
SlimeVR packets move the left leg (slimelegs_test.py), and vr_debug_wallbuttons tells who pressed what."""
import math
import os
import re
import socket
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

import qvrtest
from slimelegs_test import frame

PLACE = 'map vrtesthall;god;notarget;wait30;setpos 0 -288 25 0 0 0;wait30;developer 1;vr_debug_wallbuttons %d;vr_flatplay_debug 1;'
WAIT = 'wait60;'


def slow(t):  # a straight leg up to 45 degrees over 0.8 s, held for a moment and let down
    return 45 * max(0, min(1, (t - 3) / .8, (5 - t) / .8)), 0


def kick(t):  # the same up in 0.12 s: a front kick
    return 55 * max(0, min(1, (t - 3) / .12, (4 - t) / .5)), 0


def tread(t):  # the knee up, the boot put down ahead for a moment, and back the same way
    up = max(0, min(1, (t - 3) / .5, (6 - t) / .5))
    down = max(0, min(1, (t - 3.8) / .4, (5.2 - t) / .4))
    return 55 * up - 13 * down, -55 * up + 55 * down


def sweep(t):  # the straight leg out to the side, then a fast low arc across the front
    x = t - 3
    if not 0 <= x < 1.4:
        return 0, 0
    return 42 * min(1, x / .5, (1.4 - x) / .5), 0, 1.05 - 2.1 * min(1, max(0, (x - .55) / .14))


# name: (the buttons, the leg, physical kicks, the presses wanted (None: a report), more commands, flat screen)
CASES = {
    'slow': ('vr_button_spawn wall 21;', slow, 0, 1, '', False),
    'near': ('vr_button_spawn wall 26;', slow, 0, 0, '', False),
    'floor': ('vr_button_spawn floor 23 5 14;', tread, 0, 1, '', False),
    'scenefloor': ('vr_button_spawn floor 24 12 14;', tread, 0, 1, '', False),  # (scenarios/leg_button.txt's, for the left leg)
    'sweep': ('vr_button_spawn wall 20 0 8;', sweep, 1, 1, '', False),
    'off': ('vr_button_spawn off 21;', slow, 0, 0, '', False),
    'kick': ('vr_button_spawn wall 23;', kick, 1, 1, '', False),
    'nocontacts': ('vr_button_spawn wall 23;', kick, 1, 1, 'vr_bodytrack_slime_contacts 0;', False),
    'stand': ('vr_button_spawn wall 19;vr_button_spawn floor 23;', None, 1, 0, '', False),
    'walk': ('vr_button_spawn wall 19 -40;', None, 1, 0, 'vr_mock_stick off 1 0;' + WAIT * 2 + 'vr_mock_stick off 0 0;viewpos;', False),
    'walkin': ('vr_button_spawn wall 60 0 0;', None, 1, 0, 'vr_mock_stick off 0 1;' + WAIT * 3 + 'vr_mock_stick off 0 0;viewpos;', False),
    'vrkey': ('vr_button_spawn wall 27 0 18;', None, 0, 1, 'vr_flat_kick 1;wait10;vr_flat_kick_now;' + WAIT * 2, False),
    'flatkey': ('vr_button_spawn wall 27 0 18;', None, 0, 1, 'vr_flat_kick_now;' + WAIT * 2, True),
    'flatsweep': ('vr_button_spawn wall 27 0 4;', None, 0, 1, '+flatcrouch;' + WAIT + 'vr_flat_kick_now;' + WAIT * 2, True),
    'flatstomp': ('vr_button_spawn floor 24;', None, 0, 1, 'setpos 0 -288 25 55 0 0;wait10;vr_flat_kick_now;' + WAIT * 2, True),
}


def free_port():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        probe.bind(('127.0.0.1', 0))
        return probe.getsockname()


def waiting(host):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        try:
            probe.bind(host)
            return True
        except OSError:
            return False


def play(agent, name, lane):
    buttons, leg, kicks, _, more, flat = CASES[name]
    return play_scene(agent, lane, PLACE % (1 if flat else 2), buttons, leg, kicks, more, flat,
                      'button:|vr_button_spawn|flatkick: game|flatstomp|flatlegsweep|Player pos|no spawn')


def play_scene(agent, lane, script, buttons, leg, kicks, more, flat, pattern):
    host = free_port()
    if not flat:
        script += ('vr_flat_kick 0;vr_bodytrack_slime_port %d;vr_bodytrack_slime 2;vr_bodytrack_slime_kicks %d;'
                   'vr_bodytrack_slime_debug 1;wait30;vr_slime_align;' % (host[1], kicks)) + WAIT * 2
    script += buttons + 'wait30;' + more + (WAIT * 5 if not flat and not more.count('wait60') else '')
    script += 'echo footdone;quit'
    args = [qvrtest.BASH, qvrtest.KIT + '/run.sh', agent, '-Clean', '-Timeout', '90', '-Script', script,
            '-Filter', pattern + '|SlimeVR: .*impulse|footdone|Host_Error|Unknown|ENGINE CRASH']
    args += ['-ExtraArgs', '-flatscreenmode'] if flat else ['-RealTime']
    p = subprocess.Popen(args, env=dict(os.environ, QVR_LANE=str(lane)), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if not flat:
        while waiting(host) and p.poll() is None:
            time.sleep(.025)
        start = time.monotonic()
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as udp:
            while p.poll() is None and time.monotonic() - start < 9:
                t = time.monotonic() - start
                angle, knee, *axis = leg(t) if leg else (0, 0)
                udp.sendto(frame(t, angle, axis[0] if axis else 0, knee, 'Left'), host)
                time.sleep(.008)
    return p.communicate(timeout=100)[0].decode(errors='replace').replace('\r', '')


def judge(name, out):
    pressed = re.findall(r'button: \S+ \(target "[^"]*"\) pressed by .*', out)
    gaps = [float(g) for g in re.findall(r'button: (?:left|right) boot ([\d.]+) units from', out)]
    ok = 'footdone' in out and 'Host_Error' not in out and len(pressed) == CASES[name][3]
    ok = ok and all(line.endswith(('boot', 'a kick')) for line in pressed)
    pos = re.search(r'Player pos: \((-?\d+) (-?\d+)', out)
    if name == 'walk':  # (past the button)
        ok = ok and pos and int(pos[2]) < -350
    if name == 'walkin':  # (up against it)
        ok = ok and pos and int(pos[1]) > 38
    if name == 'near':  # (it did come close: within 10 cm or so)
        ok = ok and gaps and .5 < min(gaps) < 6
    print('%s %s: %d press(es)%s%s' % ('PASS' if ok else 'FAIL', name, len(pressed),
                                      ', the boot %.1f units off at the nearest' % min(gaps) if gaps else '',
                                      ''.join('\n    ' + line for line in pressed)))
    if not ok or '-v' in sys.argv:
        print('\n'.join('    | ' + line for line in out.splitlines() if ' units from' not in line))
    return ok


def main():
    names = [a for a in sys.argv[2:] if a != '-v'] or list(CASES)
    first = int(os.environ.get('QVR_LANE', '32'))
    lanes = [first, first + 1]

    def one(name):
        lane = lanes.pop()
        try:
            return name, play(sys.argv[1], name, lane)
        finally:
            lanes.append(lane)

    with ThreadPoolExecutor(2) as pool:
        good = [judge(*r) for r in pool.map(one, names)]
    print('footpress_test: %d passed, %d failed' % (sum(good), len(good) - sum(good)))
    return 0 if all(good) else 1


if __name__ == '__main__':
    sys.exit(main())
