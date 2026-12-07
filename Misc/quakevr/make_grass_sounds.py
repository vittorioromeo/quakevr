#!/usr/bin/env python3
# make_grass_sounds.py -- the grass's sounds (vr_grasssound.cpp; docs/vr-port/archive/ROUND26.md, "grasssound"), synthesised from
# filtered noise (no recordings: nothing to credit), into quakevr/sound/vr/grass/ (22050 Hz, mono, 16-bit PCM):
#   rustle1..5.wav  something moving through grass: leaves brushing past each other, a soft swish (band-passed hiss
#                   swelling and dying over a third of a second) carrying many tiny ticks of blades flicking back
#   crush1..4.wav   something coming down on grass or lying on it: a short dense crunch of stalks pressed flat, a few
#                   snaps of the stiffer ones, a soft low pat of the ground under them
# Every take is seeded (the same files every run) and differs in its bands, its length and its ticks. Levels: the
# loudest 50 ms at RUSTLE_DB / CRUSH_DB dBFS (the enemies' boots, step_boot*.wav, are about -15: these are quieter on
# purpose; the engine scales them by speed and by how much grass is there), peaks under -1 dBFS.
#
# Usage: python Misc/quakevr/make_grass_sounds.py [out_dir]   (default: quakevr/sound/vr/grass)

import math
import os
import struct
import sys

import numpy as np

RATE = 22050
RUSTLE_DB = -20.0
CRUSH_DB = -17.0


def write_wav(path, x):
    data = np.clip(np.round(x * 32767.0), -32767, 32767).astype("<i2").tobytes()
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVE")
        f.write(b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16))
        f.write(b"data" + struct.pack("<I", len(data)) + data)


def biquad(x, kind, f0, q):
    # RBJ cookbook band-pass (constant peak gain), low-pass or high-pass.
    w = 2.0 * math.pi * f0 / RATE
    alpha = math.sin(w) / (2.0 * q)
    c = math.cos(w)
    if kind == "bp":
        b = (alpha, 0.0, -alpha)
    elif kind == "lp":
        b = ((1 - c) / 2, 1 - c, (1 - c) / 2)
    else:
        b = ((1 + c) / 2, -(1 + c), (1 + c) / 2)
    a0, a1, a2 = 1 + alpha, -2 * c, 1 - alpha
    b0, b1, b2 = b[0] / a0, b[1] / a0, b[2] / a0
    a1, a2 = a1 / a0, a2 / a0
    y = np.zeros_like(x)
    x1 = x2 = y1 = y2 = 0.0
    for i in range(len(x)):
        v = b0 * x[i] + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2
        x2, x1 = x1, x[i]
        y2, y1 = y1, v
        y[i] = v
    return y


def loudest_db(x):
    n = int(0.05 * RATE)
    best = 1e-12
    for i in range(0, max(1, len(x) - n), n // 4):
        best = max(best, float(np.sqrt(np.mean(x[i:i + n] ** 2))))
    return 20.0 * math.log10(best)


def finish(x, level_db, fade_in=0.004, fade_out=0.06):
    n = len(x)
    fi = int(fade_in * RATE)
    fo = int(fade_out * RATE)
    x = x.copy()
    x[:fi] *= np.linspace(0.0, 1.0, fi)
    x[n - fo:] *= np.linspace(1.0, 0.0, fo) ** 2
    x *= 10.0 ** ((level_db - loudest_db(x)) / 20.0)
    # soft knee under -1 dBFS
    lim = 10.0 ** (-1.0 / 20.0)
    return np.tanh(x / lim) * lim


def ticks(rng, n, env, rate_per_s, lo_ms, hi_ms):
    # Short decaying noise ticks, more where env is high: blades flicking back.
    out = np.zeros(n)
    t = 0
    while True:
        t += int(rng.exponential(RATE / rate_per_s))
        if t >= n:
            break
        if rng.random() > env[t]:
            continue
        ln = int(rng.uniform(lo_ms, hi_ms) * 0.001 * RATE)
        ln = min(ln, n - t)
        if ln <= 2:
            continue
        k = np.arange(ln)
        out[t:t + ln] += rng.normal(0, 1, ln) * np.exp(-k / (ln * 0.3)) * rng.uniform(0.3, 1.0)
    return out


def rustle(seed):
    rng = np.random.default_rng(1000 + seed)
    secs = rng.uniform(0.30, 0.46)
    n = int(secs * RATE)
    t = np.arange(n) / RATE
    attack = rng.uniform(0.06, 0.12)
    env = np.where(t < attack, (t / attack) ** 1.5, np.exp(-(t - attack) / (secs * rng.uniform(0.28, 0.4))))
    # two or three overlapping swishes (blades meeting the leg one after another)
    for _ in range(rng.integers(1, 3)):
        c = rng.uniform(0.05, secs * 0.6)
        env += 0.5 * np.exp(-((t - c) / rng.uniform(0.03, 0.07)) ** 2)
    env /= env.max()
    hiss = biquad(rng.normal(0, 1, n), "bp", rng.uniform(3000, 4200), 0.7)
    body = biquad(rng.normal(0, 1, n), "bp", rng.uniform(1100, 1600), 0.9) * 0.5
    tk = biquad(ticks(rng, n, env, rng.uniform(250, 400), 1.5, 5.0), "hp", 1800, 0.7)
    x = (hiss + body) * env * (0.55 + 0.45 * rng.random()) + tk * env * 0.9
    x = biquad(x, "lp", 7500, 0.7)
    return finish(x, RUSTLE_DB, 0.01, 0.08)


def crush(seed):
    rng = np.random.default_rng(2000 + seed)
    secs = rng.uniform(0.24, 0.34)
    n = int(secs * RATE)
    t = np.arange(n) / RATE
    env = np.where(t < 0.006, t / 0.006, np.exp(-(t - 0.006) / rng.uniform(0.05, 0.08)))
    crunch = biquad(rng.normal(0, 1, n), "bp", rng.uniform(1300, 2000), 0.6)
    tk = ticks(rng, n, np.exp(-t / 0.09), rng.uniform(500, 800), 1.0, 3.5)
    tk = biquad(tk, "hp", 1500, 0.7)
    # a few stiffer stalks snapping
    snaps = np.zeros(n)
    for _ in range(rng.integers(2, 5)):
        s = int(rng.uniform(0.0, 0.10) * RATE)
        ln = int(0.004 * RATE)
        k = np.arange(min(ln, n - s))
        snaps[s:s + len(k)] += rng.normal(0, 1, len(k)) * np.exp(-k / (ln * 0.25)) * rng.uniform(0.6, 1.2)
    snaps = biquad(snaps, "hp", 2500, 0.7)
    f = rng.uniform(85, 130)
    pat = np.sin(2 * math.pi * f * t) * np.exp(-t / 0.035) * 0.7
    x = crunch * env * 0.8 + tk * 0.9 + snaps * 0.8 + pat
    x = biquad(x, "lp", 6500, 0.7)
    return finish(x, CRUSH_DB, 0.002, 0.07)


def main():
    root = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, "quakevr", "sound", "vr", "grass")
    os.makedirs(out, exist_ok=True)
    for i in range(5):
        x = rustle(i)
        write_wav(os.path.join(out, "rustle%d.wav" % (i + 1)), x)
        print("rustle%d.wav %.2f s loudest %.1f dBFS" % (i + 1, len(x) / RATE, loudest_db(x)))
    for i in range(4):
        x = crush(i)
        write_wav(os.path.join(out, "crush%d.wav" % (i + 1)), x)
        print("crush%d.wav %.2f s loudest %.1f dBFS" % (i + 1, len(x) / RATE, loudest_db(x)))


if __name__ == "__main__":
    main()
