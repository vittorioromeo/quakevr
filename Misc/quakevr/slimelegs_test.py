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
            return 40*min(1,x/.5,(1.4-x)/.5), 1.05 - 2.1*min(1,max(0,(x-.55)/.14)), 0
        if i == 3:
            if mode == 2:  # high knee with hanging shin, fast drop
                h = 85*min(1,x/.25,max(0,(.96-x)/.18))
                return h, 0, -h
            h = 68*min(1,x/.5,max(0,(.96-x)/.16))
            return h, 0, -2*h
        if i == 1 and mode == 2:  # knee up to the side, then the shin opens: a side kick
            h = 80*min(1,x/.25,max(0,(.9-x)/.4))
            return h, math.pi/2, -h*(1-max(0,min(1,(x-.35)/.13)))
        # (A straight leg swung out this low is a sweep; calves alone can't tell a raised knee.)
        return 55*min(1,x/.16,max(0,(.9-x)/.46)), i*math.pi/2, 0
    return 0,0,0

# `takes 0`: sweeps at a grunt that stays up; `takes 1`: one swept down, then stomped on.
TAKES = [['shin_2026-12-27_16-49-41', 'shin_2026-12-27_16-50-03', 'sweep_2026-12-27_16-51-05'],
         ['shin_2026-12-27_16-49-41', 'stomp_2026-12-27_16-52-50']]

def take_rows(name):
    """A recorded take (slimelegs/takes.txt): (seconds from its start, [left thigh, left shin, right thigh, right shin])."""
    text = (Path(__file__).parent / 'slimelegs' / 'takes.txt').read_text()
    body = text.split('\ntake ' + name)[1].split('\ntake ')[0].splitlines()[1:]
    out = []
    for line in body:
        v = [int(x) / 1000 for x in line.split()]
        out.append((v[0], [v[i:i+3] for i in (4, 7, 12, 15)]))
    return out

def toward(d):
    """The turn from straight down to a direction (forward, left, up), as Unity's quaternion (x, y, z, w)."""
    n = math.hypot(*d)
    x, y, z = -d[1]/n, d[2]/n, d[0]/n
    q = (-z, 0, x, 1 - y)  # (cross((0, -1, 0), to), 1 + dot)
    n = math.hypot(*q)
    return tuple(c/n for c in q)

def local(parent, child):
    """The child's turn as its parent sees it: conjugate(parent) * child."""
    (ax, ay, az, aw), (bx, by, bz, bw) = (-parent[0], -parent[1], -parent[2], parent[3]), child
    return (aw*bx + ax*bw + ay*bz - az*by, aw*by - ax*bz + ay*bw + az*bx,
            aw*bz + ax*by - ay*bx + az*bw, aw*bw - ax*bx - ay*by - az*bz)

def pose_packet(t, dirs):
    q = [toward(d) for d in dirs]
    bones = dict(Hips=(0, 0, 0, 1), LeftUpperLeg=q[0], LeftLowerLeg=local(q[0], q[1]),
                 RightUpperLeg=q[2], RightLowerLeg=local(q[2], q[3]))
    packet = b'#bundle\0' + struct.pack('>Q', 1) + element('T', 'f', struct.pack('>f', t))
    packet += element('OK', 'i', struct.pack('>i', 1))
    for name, turn in bones.items():
        packet += element('Bone/Pos', 'sfffffff', string(name) + struct.pack('>7f', 0, 0, 0, *turn))
    return packet

def run_takes(agent, takes, knockdown, slow=0, rough=False):
    """Recorded strikes through the whole game: every sweep has to meet the grunt in front (one that stays up without
    knockdown), and the stomp to land on it once it is down. `slow`: every frame that many ms longer; from 1000 on
    none of the strikes may count. `rough`: packets swapped, doubled and broken, and a server that starts anew."""
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        probe.bind(('127.0.0.1', 0))
        host = probe.getsockname()
    cmd = ('map vrtesthall;god;notarget;wait30;vr_flat_kick 0;vr_bodytrack_slime_port %d;vr_bodytrack_slime 2;'
           'vr_bodytrack_slime_kicks 1;vr_bodytrack_slime_debug 1;vr_flatplay_debug 1;vr_test_spawn 0;vr_test_spawn_dist 36;'
           'vr_flat_legsweep_chance %d;wait30;vr_slime_align;wait60;wait60;' % (host[1], knockdown))
    cmd += 'impulse 241;wait10;vr_freeze_monsters 1;'
    cmd += f'vr_debug_frame_stall_ms {slow};' + 'wait10;'*(2800//(slow + 5)) if slow else 'wait60;'*20
    cmd += 'vr_slime_status;vr_flat_legsweep_report;echo slimedone;quit'
    kit = Path(__file__).resolve().parents[4] / 'qvr-kit'
    p = subprocess.Popen(['C:/Program Files/Git/bin/bash.exe', kit/'run.sh', agent, '-Clean', '-RealTime', '-Timeout', '120',
                          '-Script', cmd, '-Filter', 'SlimeVR:|slimedone|flatstomp:|flatlegsweep:|legsweep:|Host_Error'],
                         env=dict(os.environ, QVR_LANE=os.environ.get('QVR_LANE','32')), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    def waiting():
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
            try:
                probe.bind(host)
                return True
            except OSError:
                return False
    while waiting() and p.poll() is None:
        time.sleep(.025)
    start = time.monotonic()
    # As a server sends: a pose each 15 ms, the recorded ones at their own times, each once and stamped with its time,
    # however late this process gets to it. From one take's last pose to the next one's first the legs move in 0.4 s.
    plan, last = [], [(0, 0, -1)]*4
    def hold(seconds, to=None):
        nonlocal last
        first, begin, steps = plan[-1][0] if plan else 0., last, round(seconds / .015)
        for i in range(1, steps + 1):
            share = min(1, i * .015 / .4)
            last = [tuple(a + (b - a)*share for a, b in zip(*d)) for d in zip(begin, to or begin)]
            plan.append((first + i*.015, last))
    hold(3.)
    for name in takes:
        rows = take_rows(name)
        hold(1., rows[0][1])
        at = plan[-1][0] + .015 - rows[0][0]
        plan += [(at + t, dirs) for t, dirs in rows]
        last = rows[-1][1]
    hold(.6)
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as udp:
        packets = [pose_packet(t if not rough or t < 7.5 else t - 7.5, dirs) for t, dirs in plan]
        if rough:
            for i in range(0, len(packets) - 1, 7):
                packets[i], packets[i+1] = packets[i+1], packets[i]
        for i, (t, dirs) in enumerate(plan):
            if p.poll() is not None:
                break
            time.sleep(max(0., start + t - time.monotonic()))
            udp.sendto(packets[i], host)
            if rough and i % 5 == 0:
                udp.sendto(packets[i], host)
            if rough and i % 11 == 0:
                udp.sendto(packets[i][:-9] if i % 2 else b'\xff'*20000, host)
    out = p.communicate(timeout=135)[0].decode(errors='replace')
    print(out)
    print('samples sent', len(plan))
    got = [int(i) for i in re.findall(r'impulse (\d+) angle', out)]
    if slow >= 1000:
        assert not got and 'slimedone' in out and 'Host_Error' not in out, got
        return p.returncode
    sweeps = 3 - 2*knockdown
    assert got == [113]*sweeps + [114]*knockdown, got
    assert re.search(rf'game sweeps {sweeps} .*met {sweeps}', out)
    assert not knockdown or re.search(r'flatstomp: on \d+', out)
    assert 'slimedone' in out and 'Host_Error' not in out
    return p.returncode

def check_costs(out, events):
    """The tracked strikes cost half of the button's; the button does nothing until the stream stops."""
    assert [i for i, a in events] == ['19', '19', '113', '114'], events
    tracked, button = out[:out.index('Waiting for VMC')], out[out.index('Waiting for VMC'):]
    def paid(text):
        return [float(x) for x in re.findall(r'stamina: .* left \(.*, -([\d.]+)\)', text)]
    print('stamina paid, tracked legs', paid(tracked), 'button', paid(button))
    kick, side, sweep, stomp = paid(tracked)
    # (No button sweeps in VR: its cost against the kick's, vr_flat_legsweep_stamina.)
    assert kick == side and paid(button) == [2*kick, 2*stomp] and sweep == 1.5*kick
    assert 'flatkick (vr_kick): not while the tracked legs kick' in tracked and ' leg, aim ' not in tracked
    assert 'flatkick (vr_kick): not while' not in button and len(re.findall(r'flatkick \(vr_kick\): the \w+ leg', button)) == 2
    assert 'slimedone' in out and 'Host_Error' not in out

def run(agent, mode, slow=False, weapon=False, record=False, stretch=False, costs=False):
    # A free port of its own: other trees run this test too.
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        probe.bind(('127.0.0.1', 0))
        host = probe.getsockname()
    port = host[1]
    side = 'Left' if mode == 1 else 'Right'
    def available():
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
            try:
                probe.bind(host)
            except OSError:
                return False
            return True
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
    elif costs:
        # Every strike misses. The kick button between two strikes, then again (a kick, a stomp) without a stream.
        assert mode == 2 and not slow and not weapon and not record
        cmd += 'developer 1;' + setup + 'vr_flat_kick 1;' + 'wait60;'*6 + 'vr_kick;' + 'wait60;'*2 + 'vr_mock_hand head 0 1.12 0;' + 'wait60;'*9
        cmd += 'vr_slime_status;vr_kick;' + 'wait60;'*3 + 'vr_mock_look 80 0;wait30;vr_kick;' + 'wait60;'*3
    elif record:
        assert mode == 2 and not slow and not weapon
        cmd ='map vrmelee-recording;god;notarget;wait30;' + setup
        cmd += 'wait60;'*2 + 'vr_motion_record foot_no_thai;' + 'wait60;'*4 + 'vr_motion_stop;' + 'wait60;'*3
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
            cmd += 'wait60;wait60;vr_mock_hand head 0 1.12 0;'  # (crouched once the side kick is over)
        # Keep the second target at the specified distance until contact.
        # An idle grunt can wander beyond reach during the wait for VMC.
        cmd += 'vr_test_spawn 0;vr_test_spawn_dist 40;impulse 241;wait10;vr_freeze_monsters 1;' + 'wait60;vr_slime_status;'*13
        cmd += 'vr_freeze_monsters 0;vr_flat_legsweep_report;'
    cmd += 'vr_flat_kick_report;echo slimedone;quit'
    if mode == 2:
        cmd = cmd.replace('vr_slime_align;', 'vr_bodytrack_slime_torso 0.5;vr_slime_align;')
    kit = Path(__file__).resolve().parents[4] / 'qvr-kit'
    args = ['C:/Program Files/Git/bin/bash.exe', kit/'run.sh', agent, '-Clean', '-RealTime', '-Timeout','120',
            '-Script',cmd,'-Filter','SlimeVR:|legshape|ankle target|alignment |displacement |Motion recorder|foot_no_thai|stamina: |flatkick \\(|vr_crate|vr_physics_spawn|slimedone|flatkick: game|flatstomp:|flatlegsweep:|flatkick:|legsweep:|unknown command|Host_Error']
    p = subprocess.Popen(args, env=dict(os.environ,QVR_LANE=os.environ.get('QVR_LANE','32')), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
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
                angle = 88*max(0,min(1,x/.3,(1.25-x)/.4))
                axis = 1.3 - 1.6*max(0,min(1,(x-.4)/.15))
                knee = -angle*(1-max(0,min(1,(x-.4)/.13)))
            if weapon:
                angle, axis, knee = 94*max(0,min(1,(t-3)/.10,(4-t)/.55)),0,0
            if not slow and mode == 1 and t >= 11.6:
                # A direct sideways kick kept at shin height.
                x = t - 11.6
                angle, axis, knee = 26*max(0,min(1,x/.07,(.6-x)/.3)),math.pi/2,0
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
        # cm off, away from the joints and at them, at every stretch and in every build.
        worst = [tuple(map(float, w)) for w in re.findall(r'legshape: 6 parts, worst ([\d.]+) cm, at the joints ([\d.]+) cm', out)]
        assert len(worst) == 7 and all(w <= 1 and k <= 3 for w, k in worst), worst
        assert len(targets) == 6 and 'slimedone' in out and 'Host_Error' not in out
        for j, scale in enumerate((1, 1.1, 1.25)):
            assert tuple(map(float, targets[j*2])) == (0, 0, 1), targets
            reach, height, gain = map(float, targets[j*2+1])
            assert abs(reach-.86*scale)<.002 and height == .86 and gain == scale, targets
        return p.returncode
    if record:
        assert [i for i, a in events] == ['19'], events
        # (A roundhouse under a negative's name: slimelegs_review.py has to say what it was taken for.)
        assert 'foot_no_thai' in out and 'slimedone' in out and 'Host_Error' not in out
        return p.returncode
    if costs:
        check_costs(out, events)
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
        assert float(re.search(r'impulse 19 .*power ([\d.]+)',out)[1]) > 0.85
        return p.returncode
    assert [i for i, a in events] == (['19', '113', '113', '114', '113'] if mode == 1 else ['19', '19', '113', '114']), events
    assert [int(events[i][1]) for i in [0,1,3]] == [0,90 if mode == 1 else -90,0], events
    # Both swings can saturate at full power. Check every measured speed
    # against the configured curve, allowing for two-decimal console output.
    strikes = re.findall(r'impulse \d+ .*speed ([\d.]+) power ([\d.]+)', out)
    assert len(strikes) == len(events)
    for speed, power in strikes:
        expected = .55 + min(1, max(0, (float(speed)-1.4)/(8-1.4)))
        assert float(speed) >= 1.4 and .55 <= float(power) <= 1.55
        assert abs(float(power)-expected) < .008, (speed, power, expected)
    if mode == 1:
        assert events[-1][1] == '90'
    if mode == 2:
        assert re.search(r'alignment 60\.0 hip 20\.0 chest 35\.0 blend 0\.50',out)
        assert 'toe 0.87 0.50 0.00' in out or 'toe 0.87 0.50 -0.00' in out
        assert float(re.search(r'impulse 113 .*height ([-.\d]+)',out)[1]) < .3
    assert f'flatkick: game kicks {mode}' in out
    assert 'flatstomp: the game' in out
    sweeps = 3 if mode == 1 else 1
    assert f'flatlegsweep: game sweeps {sweeps}' in out
    assert re.search(r'game kicks 1 .*hits 1 .*stamina 15\.0', out)  # (half of the button's 30: Physical Kick Stamina)
    assert re.search(rf'game sweeps {sweeps} .*met [1-9] down [1-9]', out)
    assert re.search(r'[1-9]\d* rejected', out)
    assert re.search(r'Waiting for VMC .*weight 0.00',out[out.index('impulse 114'):])
    assert 'slimedone' in out and 'Host_Error' not in out
    return p.returncode

if __name__ == '__main__':
    if sys.argv[2] == 'takes':
        slow = int(sys.argv[sys.argv.index('--slow') + 1]) if '--slow' in sys.argv else 0
        sys.exit(run_takes(sys.argv[1], TAKES[int(sys.argv[3])], int(sys.argv[3]), slow, '--rough' in sys.argv))
    sys.exit(run(sys.argv[1], int(sys.argv[2]), '--slow' in sys.argv, '--weapon' in sys.argv, '--record' in sys.argv, '--stretch' in sys.argv, '--costs' in sys.argv))
