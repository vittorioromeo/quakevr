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
    for name in ['Hips', 'LeftUpperLeg', 'LeftLowerLeg', 'RightUpperLeg', 'RightLowerLeg']:
        a = angle if name == side + 'UpperLeg' else knee if name == side + 'LowerLeg' else 0
        h = math.radians(a) * 0.5
        q = (-math.sin(h)*math.cos(axis), 0, math.sin(h)*math.sin(axis), math.cos(h))
        packet += element('Bone/Pos', 'sfffffff', string(name) + struct.pack('>7f', 0, 0, 0, *q))
    return packet

def pose(t):
    # Forward strike, side strike, low arc and a raised knee followed by a stamp.
    for i, start in enumerate([3, 5, 7, 9.5]):
        x = t - start
        if not 0 <= x < 1.4:
            continue
        if i == 2:
            return 25*min(1,x/.5,(1.4-x)/.5), 1.05 - 2.1*min(1,max(0,(x-.55)/.2)), 0
        if i == 3:
            h = 68*min(1,x/.5,max(0,(.96-x)/.16))
            return h, 0, -2*h
        return 55*min(1,x/.16,max(0,(.9-x)/.46)), i*math.pi/2, 0
    return 0,0,0

def run(agent, mode):
    port = 39671
    host = ('127.0.0.1', port)
    side = 'Left' if mode == 1 else 'Right'
    def available():
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
            try:
                probe.bind(host)
            except OSError:
                return False
            return True
    assert available()
    cmd = ('map vrtesthall;god;notarget;wait30;vr_test_spawn 0;vr_test_spawn_dist 40;impulse 241;wait30;vr_bodytrack_slime_port %d;vr_bodytrack_slime %d;vr_bodytrack_slime_kicks 1;'
           'vr_bodytrack_slime_debug 1;vr_flatplay_debug 1;wait30;vr_slime_align;' % (port, mode)
           + 'wait60;vr_slime_status;'*4 + 'vr_flat_kick_report;wait60;wait60;vr_test_spawn 0;vr_test_spawn_dist 40;impulse 241;' + 'wait60;vr_slime_status;'*11 + 'vr_flat_kick_report;vr_flat_legsweep_report;echo slimedone;quit')
    kit = Path(__file__).resolve().parents[4] / 'qvr-kit'
    args = ['C:/Program Files/Git/bin/bash.exe', kit/'run.sh', agent, '-Clean', '-RealTime', '-Timeout','65',
            '-Script',cmd,'-Filter','SlimeVR:|slimedone|flatkick: game|flatstomp:|flatlegsweep:|flatkick:|legsweep:|unknown command|Host_Error']
    p = subprocess.Popen(args, env=dict(os.environ,QVR_LANE='32'), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    start = time.monotonic()
    while available() and p.poll() is None and time.monotonic()-start<20:
        time.sleep(.025)
    start = time.monotonic()
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as udp:
        while p.poll() is None:
            t = time.monotonic()-start
            if t > 11.6:
                break
            angle, axis, knee = pose(t)
            if mode == 1:  # no thigh measurements
                angle, knee = 0, angle + knee
            if t < .15:
                udp.sendto(b'#bundle\0' + bytes(8) + b'\xff'*4, host)
            else:
                udp.sendto(frame(t,angle, -axis if mode == 1 else axis, knee,side),host)
            time.sleep(.008)
    out = p.communicate(timeout=80)[0].decode(errors='replace')
    print(out)
    events = re.findall(side.lower()+r' impulse (\d+) angle (-?\d+)', out)
    assert [i for i, a in events] == ['19', '19', '113', '114'], events
    assert [int(events[i][1]) for i in [0,1,3]] == [0,90 if mode == 1 else -90,0], events
    assert 'flatkick: game kicks 2' in out and 'flatstomp: the game' in out
    assert 'flatlegsweep: game sweeps 1' in out
    assert re.search(r'game kicks 1 .*hits 1', out)
    assert re.search(r'game sweeps 1 .*met 1', out)
    assert re.search(r'[1-9]\d* rejected', out)
    assert re.search(r'Waiting for VMC .*weight 0.00',out[out.index('impulse 114'):])
    assert 'slimedone' in out and 'Host_Error' not in out
    return p.returncode

if __name__ == '__main__':
    sys.exit(run(sys.argv[1], int(sys.argv[2])))
