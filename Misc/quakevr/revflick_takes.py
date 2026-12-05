#!/usr/bin/env python3
"""revflick (2026-12-05): his recorded revolver flicks as test data for vr_revolver_twirl2_test.

Reads his voice notes' instant replays (quakevr/notes/vrtesthall_2026-12-05_*_replay.csv: the main hand's angles as the
game uses them, every frame) and writes Quake/vr/vr_revflick_takes.inc: the hand's angles (the play space's turn taken
out) and the real frame time of every frame of each flick he made, labelled:
  'u' a spin flick up   (a pitch stretch barrel-up peaking at >= 1000 deg/s, the cylinder shut and no close near)
  'd' a spin flick down (barrel-down, peaking at >= 1250 deg/s)
  'c' a cylinder close  (a roll right run of >= 25 deg at >= 300 deg/s while the cylinder is out: his settings), with
      the cylinder's state each frame (out until the close, one frame of the stat's lag) and the 0.6 s after it.
The cylinder is simulated from the roll (his open 350 deg/s 30 deg, close 300 deg/s 25 deg), as the replays don't
record it. The rates are measured as vr_revspin.cpp flicks() does (Quake angle vectors, the hand's frame).

usage: python Misc/quakevr/revflick_takes.py <notes folder> [out.inc]
"""
import csv
import math
import os
import sys

import numpy as np

TAKES = ["18-49-20", "16-49-09"]  # the up-flick note and the cylinder-close note
OPEN_SPEED, OPEN_ANGLE, CLOSE_SPEED, CLOSE_ANGLE = 350.0, 30.0, 300.0, 25.0


def vectors(p, y, r):
    p, y, r = map(math.radians, (p, y, r))
    sp, cp, sy, cy, sr, cr = math.sin(p), math.cos(p), math.sin(y), math.cos(y), math.sin(r), math.cos(r)
    fwd = np.array([cp * cy, cp * sy, -sp])
    up = np.array([cr * sp * cy + sr * sy, cr * sp * sy - sr * cy, cr * cp])
    return fwd, up


def turn_of(before, after):
    m = after @ before.T
    angle = math.acos(max(-1.0, min(1.0, (np.trace(m) - 1.0) / 2.0)))
    axis = np.array([m[2, 1] - m[1, 2], m[0, 2] - m[2, 0], m[1, 0] - m[0, 1]])
    n = np.linalg.norm(axis)
    return axis * (angle / n) if n > 1e-9 else np.zeros(3)


def load(path):
    with open(path, newline="") as f:
        rows = list(csv.DictReader(l for l in f if not l.startswith("#")))
    frames = []  # (pitch, yaw, roll, dt, rate, yawRate, rollRate)
    last = None
    for r in rows:
        p, y, ro = float(r["m_pitch"]), float(r["m_yaw"]) - float(r["play_yaw"]), float(r["m_roll"])
        t = float(r["realtime"])
        fwd, up = vectors(p, y, ro)
        basis = np.column_stack([fwd, np.cross(up, fwd), up])
        if last is None:
            last = (basis, t)
            continue
        dt = t - last[1]
        turn = turn_of(last[0], basis) if 1e-4 < dt <= 0.1 else np.zeros(3)
        last = (basis, t)
        d = max(dt, 1e-4)
        rates = [math.degrees(turn @ basis[:, i]) / d for i in (1, 2, 0)]  # pitch (about left), yaw, roll
        frames.append((p, y, ro, dt, *rates))
    return frames


def stretches(frames, col, thr):
    out, cur = [], []
    for k, f in enumerate(frames):
        v = f[col]
        if abs(v) > thr and (not cur or (v > 0) == (frames[cur[0]][col] > 0)):
            cur.append(k)
        else:
            if cur:
                out.append(cur)
            cur = [k] if abs(v) > thr else []
    if cur:
        out.append(cur)
    return out


def cylinder(frames):
    isout, closes = [], []
    cyl, run, peak, start = False, 0.0, 0.0, 0
    for k, f in enumerate(frames):
        r = f[6]
        if abs(r) < 150 or (run != 0 and (r > 0) != (run > 0)):
            run, peak, start = 0.0, 0.0, k
        if abs(r) >= 150:
            run += r * f[3]
            peak = max(peak, abs(r))
        if not cyl and run <= -OPEN_ANGLE and peak >= OPEN_SPEED:
            cyl = True
        elif cyl and run >= CLOSE_ANGLE and peak >= CLOSE_SPEED:
            cyl = False
            closes.append((start, k))
        isout.append(cyl)
    return isout, closes


def flicks(frames):
    isout, closes = cylinder(frames)
    got = []
    for s in stretches(frames, 4, 600):
        peak = max(abs(frames[k][4]) for k in s)
        down = frames[s[0]][4] > 0
        if any(c0 - 4 <= s[-1] and s[0] <= c1 + 40 for c0, c1 in closes):
            continue
        if any(isout[k] for k in range(max(s[0] - 4, 0), s[-1] + 1)):
            continue
        if peak >= (1250 if down else 1000):
            got.append(("d" if down else "u", max(s[0] - 5, 0), min(s[-1] + 5, len(frames) - 1), None))
    for c0, c1 in closes:
        first, end = max(c0 - 5, 0), c1
        t = 0.0
        while end + 1 < len(frames) and t < 0.6:
            end += 1
            t += frames[end][3]
        outs = [isout[k] or k <= c1 + 1 for k in range(first, end + 1)]
        got.append(("c", first, end, outs))
    return sorted(got, key=lambda g: g[1])


def main():
    notes = sys.argv[1]
    dest = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(__file__), "../../Quake/vr/vr_revflick_takes.inc")
    lines, index = [], []
    for take in TAKES:
        frames = load(os.path.join(notes, "vrtesthall_2026-12-05_%s_replay.csv" % take))
        for kind, a, b, outs in flicks(frames):
            index.append('    {"%s", \'%s\', %d, %d, %d},' % (take, kind, a, len(lines), b - a + 1))
            for k in range(a, b + 1):
                p, y, r, dt = frames[k][:4]
                out = 1 if outs and outs[k - a] else 0
                lines.append("{%d,%d,%d,%d,%d}," % (round(p * 100), round(y * 100), round(r * 100), round(min(max(dt, 0.0), 0.1) * 1e5), out))
    with open(dest, "w", newline="\n") as f:
        f.write("// vr_revflick_takes.inc -- generated by Misc/quakevr/revflick_takes.py from his voice notes' replays (2026-12-05\n")
        f.write("// vrtesthall 16:34 .. 18:49): his real revolver flicks, the main hand's angles every frame. Do not edit.\n")
        f.write("// clang-format off\n")
        f.write("// RecFrame: pitch, yaw, roll (hundredths of a degree), the frame's real time (10 us), the cylinder out (a close's)\n")
        rows = ["    " + " ".join(lines[i:i + 6]) for i in range(0, len(lines), 6)]
        f.write("constexpr RecFrame recFrames[] = {\n" + "\n".join(rows) + "\n};\n")
        f.write("constexpr RecFlick recFlicks[] = {\n" + "\n".join(index) + "\n};\n")
        f.write("// clang-format on\n")
    kinds = [i.split("'")[1] for i in index]
    print("revflick_takes: %d flicks (%d up, %d down, %d closes), %d frames -> %s" % (
        len(index), kinds.count("u"), kinds.count("d"), kinds.count("c"), len(lines), dest))


if __name__ == "__main__":
    main()
