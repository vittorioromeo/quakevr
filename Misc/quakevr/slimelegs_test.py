"""Exercise SlimeVR leg input with synthetic SlimeVR-style VMC bundles on Windows."""
import math
import re
import os
from pathlib import Path
import socket
import struct
import subprocess
import sys
import time

def string(s):
    b = s.encode() + b'\0'
    return b + b'\0' * (-len(b) % 4)

def element(addr, types, data):
    b = string('/VMC/Ext/' + addr) + string(',' + types) + data
    return struct.pack('>I', len(b)) + b

def frame(t, angle, axis, knee, side):
    packet = b'#bundle\0' + struct.pack('>Q', 1)
    packet += element('T', 'f', struct.pack('>f', t))
    packet += element('OK', 'i', struct.pack('>i', 1))
    bones = ['Hips', 'LeftUpperLeg', 'LeftLowerLeg', 'RightUpperLeg', 'RightLowerLeg']
    if side == 'Right':
        bones += ['LeftFoot','RightFoot']
        # Missing at alignment, then a short loss after calibration.
        if t > 2.5 and not 5.2 < t < 5.6:
            bones += ['Spine','Chest','UpperChest']
    for name in bones:
        a = angle if name == side + 'UpperLeg' else knee if name == side + 'LowerLeg' else 0
        h = math.radians(a) * 0.5
        q = (-math.sin(h)*math.cos(axis), 0, math.sin(h)*math.sin(axis), math.cos(h))
        if side == 'Right':
            # Different room heading at alignment. Later turn hips, chest
            # and just the right foot independently, keeping legs vertical.
            turns = {'Hips':60} if t < 11 else {'Hips':40, 'Spine':-5, 'Chest':-10, 'RightFoot':-10}
            if name in turns:
                h = math.radians(turns[name])*.5
                q = (0, math.sin(h), 0, math.cos(h))
        packet += element('Bone/Pos', 'sfffffff', string(name) + struct.pack('>7f', 0, 0, 0, *q))
    return packet

def pose(t, mode):
    # Forward strike, side strike, low arc and a raised knee followed by a stamp.
    for i, start in enumerate([3, 5, 7, 9.5]):
        x = t - start
        if not 0 <= x < 1.4:
            continue
        if i == 2:
            return 25*min(1,x/.5,(1.4-x)/.5), 1.05 - 2.1*min(1,max(0,(x-.55)/.2)), 0
        if i == 3:
            if mode == 2:  # high knee with hanging shin, fast drop
                h = 85*min(1,x/.25,max(0,(.96-x)/.18))
                return h, 0, -h
            h = 68*min(1,x/.5,max(0,(.96-x)/.16))
            return h, 0, -2*h
        return 55*min(1,x/.16,max(0,(.9-x)/.46)), i*math.pi/2, 0
    return 0,0,0

def run(agent, mode, slow=False, weapon=False, record=False, stretch=False):
    side = 'Left' if mode == 1 else 'Right'
    def free(port):
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
            try:
                probe.bind(('127.0.0.1', port))
            except OSError:
                return False
            return True
    # Another tree's run of this test may hold the first ones.
    port = next(p for p in range(39700 + os.getpid() % 60, 39791) if free(p))
    host = ('127.0.0.1', port)
    def available():
        return free(port)
    setup = ('wait30;vr_flat_kick 0;vr_bodytrack_slime_port %d;vr_bodytrack_slime %d;vr_bodytrack_slime_kicks 1;'
             'vr_bodytrack_slime_debug 1;vr_flatplay_debug 1;wait30;vr_slime_align;' % (port, mode))
    cmd = 'map vrtesthall;god;notarget;wait30;'
    if stretch:
        assert mode == 2 and not slow and not weapon and not record
        cmd += setup + 'vr_bodytrack_slime_smooth 0;' + 'wait60;'*5
        for amount in (0, .1, .25):
            cmd += f'vr_bodytrack_slime_stretch {amount};wait30;vr_slime_status;vr_slime_shape_test;'
        # The bodies that push things against the drawn legs, one held out: every stretch, then every build at the default one.
        cmd += 'vr_bodytrack_slime_stretch .1;' + ''.join(f'vr_body_build {b};wait30;vr_slime_shape_test;' for b in range(4)) + 'vr_body_build 0;'
    elif record:
        assert mode == 2 and not slow and not weapon
        cmd = 'map vrmelee-recording;god;notarget;wait30;' + setup
        cmd += 'wait60;'*2 + 'vr_motion_record foot_thai;' + 'wait60;'*4 + 'vr_motion_stop;' + 'wait60;'*3
    elif weapon:
        assert mode == 2 and not slow
        cmd = 'sv_random_seed 1;vr_map_seed 1;' + cmd
        cmd += ('vr_agrunt_repl_dual 0;vr_agrunt_repl_gunaxe 0;vr_agrunt_dual_chance 0;'
                'vr_test_spawn_facing 1;vr_physics_spawn monster_army 40 -13;')
        cmd += setup + 'wait60;'*7
    elif slow:
        cmd += 'vr_physics_spawn vr_crate 32;' + setup + 'vr_bodytrack_slime_kicks 0;' + 'wait60;'*3
        cmd += 'vr_motion_record foot_nudge;vr_physics_list vr_crate;' + 'wait60;'*3
        cmd += 'vr_motion_stop;vr_bodytrack_slime_kicks 1;vr_physics_list vr_crate;vr_timescale 0.25;' + 'wait60;'*9
    else:
        cmd += 'vr_test_spawn 0;vr_test_spawn_dist 35;impulse 241;' + setup
        cmd += 'wait60;vr_slime_status;'*4 + 'vr_flat_kick_report;wait60;wait60;'
        if mode == 2:
            cmd += 'vr_mock_hand head 0 1.12 0;'
        # Keep the second target at the specified distance until contact.
        # An idle grunt can wander beyond reach during the wait for VMC.
        cmd += 'vr_test_spawn 0;vr_test_spawn_dist 40;impulse 241;wait10;vr_freeze_monsters 1;' + 'wait60;vr_slime_status;'*13
        cmd += 'vr_freeze_monsters 0;vr_flat_legsweep_report;'
    cmd += 'vr_flat_kick_report;echo slimedone;quit'
    if mode == 2:
        cmd = cmd.replace('vr_slime_align;', 'vr_bodytrack_slime_torso 0.5;vr_slime_align;')
    kit = Path(__file__).resolve().parents[4] / 'qvr-kit'
    args = ['C:/Program Files/Git/bin/bash.exe', kit/'run.sh', agent, '-Clean', '-RealTime', '-Timeout','120',
            '-Script',cmd,'-Filter','SlimeVR:|legshape|ankle target|alignment |displacement |Motion recorder|foot_thai|vr_crate|vr_physics_spawn|slimedone|flatkick: game|flatstomp:|flatlegsweep:|flatkick:|legsweep:|unknown command|Host_Error']
    p = subprocess.Popen(args, env=dict(os.environ,QVR_LANE='32'), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    start = time.monotonic()
    # A low-priority mock may start late while a real headset is active.
    # Never play the trace into an unopened socket.
    while available() and p.poll() is None and time.monotonic()-start < 540:
        time.sleep(.025)
    if available():
        output = p.communicate(timeout=135)[0].decode(errors='replace')
        raise RuntimeError('mock did not open its VMC socket: ' + output[-500:])
    start = time.monotonic()
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as udp:
        while p.poll() is None:
            t = time.monotonic()-start
            if t > 12.35:
                break
            angle, axis, knee = pose(t, mode)
            if stretch:
                angle, axis, knee = 90*max(0,min(1,(t-3)/.15)),0,0
            if record:
                # A chambered thigh followed by a fast, high arc across the body.
                x = t - 3
                angle = 72*max(0,min(1,x/.3,(1.25-x)/.4))
                axis = 1.3 - 1.6*max(0,min(1,(x-.4)/.15))
                knee = -angle*(1-max(0,min(1,(x-.4)/.13)))
            if weapon:
                angle, axis, knee = 94*max(0,min(1,(t-3)/.10,(4-t)/.55)),0,0
            if not slow and mode == 1 and t >= 11.6:
                # A direct sideways kick kept at shin height.
                x = t - 11.6
                angle, axis, knee = 26*max(0,min(1,x/.11,(.6-x)/.3)),math.pi/2,0
            if slow:
                # The same extension twice, below threshold at 1x, a strong hit at 1/4 speed.
                x = t - (3 if t < 6 else 7)
                angle, axis, knee = 55*max(0,min(1,x/.8,(1.6-x)/.8)),0,0
            if mode == 1:  # no thigh measurements
                angle, knee = 0, angle + knee
            if t < .15:
                udp.sendto(b'#bundle\0' + bytes(8) + b'\xff'*4, host)
            else:
                udp.sendto(frame(t,angle, -axis if mode == 1 else axis, knee,side),host)
            time.sleep(.008)
    out = p.communicate(timeout=135)[0].decode(errors='replace')
    print(out)
    events = re.findall(side.lower()+r' impulse (\d+) angle (-?\d+)', out)
    if stretch:
        targets = re.findall(r'ankle target ([\d.]+) m horizontal ([\d.]+) m high, stretch ([\d.]+)', out)
        assert [i for i, a in events] == ['19'], events
        # cm off, away from the joints and at them: the default build within 1, the others 1.2, the longest stretch 2.
        worst = [tuple(map(float, w)) for w in re.findall(r'legshape: 6 parts, worst ([\d.]+) cm, at the joints ([\d.]+) cm', out)]
        limits = [(1, 3), (1, 3), (2, 5), (1.2, 3), (1.2, 3), (1.2, 3), (1.2, 3)]
        assert len(worst) == 7 and all(w <= l and k <= m for (w, k), (l, m) in zip(worst, limits)), worst
        assert len(targets) == 6 and 'slimedone' in out and 'Host_Error' not in out
        for j, scale in enumerate((1, 1.1, 1.25)):
            assert tuple(map(float, targets[j*2])) == (0, 0, 1), targets
            reach, height, gain = map(float, targets[j*2+1])
            assert abs(reach-.86*scale)<.002 and height == .86 and gain == scale, targets
        return p.returncode
    if record:
        assert [i for i, a in events] == ['19'], events
        assert 'foot_thai' in out and 'slimedone' in out and 'Host_Error' not in out
        return p.returncode
    if weapon:
        assert events == [('19', '0')], events
        assert 'disarms 1' in out and 'slimedone' in out and 'Host_Error' not in out
        return p.returncode
    if slow:
        assert events == [('19', '0')], events
        first, second = out.split('impulse 19')
        assert 'foot contact vr_crate' in first
        crate = re.search(r'vr_physics_spawn: (\d+) vr_crate', first)[1]
        points = re.findall(r'\s'+crate+r' vr_crate ([-.\d]+) ([-.\d]+) ', first)
        assert len(points) == 2 and math.dist(*[tuple(map(float, xy)) for xy in points]) > 3, points
        assert 'flatkick: game kicks 1' in second
        assert 'slimedone' in out and 'Host_Error' not in out
        assert float(re.search(r'impulse 19 .*power ([\d.]+)',out)[1]) > 1.15
        return p.returncode
    assert [i for i, a in events] == ['19', '19', '113', '114'] + (['113'] if mode == 1 else []), events
    assert [int(events[i][1]) for i in [0,1,3]] == [0,90 if mode == 1 else -90,0], events
    # Both swings can saturate at full power. Check every measured speed
    # against the configured curve, allowing for two-decimal console output.
    strikes = re.findall(r'impulse \d+ .*speed ([\d.]+) power ([\d.]+)', out)
    assert len(strikes) == len(events)
    for speed, power in strikes:
        expected = .55 + min(1, max(0, (float(speed)-1.4)/(4-1.4)))
        assert float(speed) >= 1.4 and .55 <= float(power) <= 1.55
        assert abs(float(power)-expected) < .008, (speed, power, expected)
    if mode == 1:
        assert events[-1][1] == '90'
    if mode == 2:
        assert re.search(r'alignment 60\.0 hip 20\.0 chest 35\.0 blend 0\.50',out)
        assert 'toe 0.87 0.50 0.00' in out or 'toe 0.87 0.50 -0.00' in out
        assert 'height 0.00' in re.search(r'impulse 113 .*',out)[0]
    assert 'flatkick: game kicks 2' in out and 'flatstomp: the game' in out
    sweeps = 2 if mode == 1 else 1
    assert f'flatlegsweep: game sweeps {sweeps}' in out
    assert re.search(r'game kicks 1 .*hits 1', out)
    assert re.search(rf'game sweeps {sweeps} .*met 1 down 1', out)
    assert re.search(r'[1-9]\d* rejected', out)
    assert re.search(r'Waiting for VMC .*weight 0.00',out[out.index('impulse 114'):])
    assert 'slimedone' in out and 'Host_Error' not in out
    return p.returncode

if __name__ == '__main__':
    sys.exit(run(sys.argv[1], int(sys.argv[2]), '--slow' in sys.argv, '--weapon' in sys.argv, '--record' in sys.argv, '--stretch' in sys.argv))
