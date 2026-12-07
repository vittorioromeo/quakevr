#!/usr/bin/env python3
# make_amb_sounds.py -- the ambient effects' sounds (vr_amb_flies.cpp; docs/vr-port/archive/ROUND26.md, "ambwebs"), synthesised
# (no recordings: nothing to credit), into quakevr/sound/vr/amb/ (22050 Hz, mono, 16-bit PCM):
#   flies.wav  a small swarm of flies buzzing: four or five flies, each a buzzing tone (a wing beat about 170-230 Hz,
#              its harmonics) that wanders in pitch and swells and fades as it loops past; a faint band-passed hiss of
#              wings under them. 1.6 s, seamless when played again end to end (the engine re-triggers it; the
#              fades at its ends overlap the next take's start), quiet: the loudest 50 ms at FLIES_DB dBFS.
# Seeded: the same file every run.
#
# Usage: python Misc/quakevr/make_amb_sounds.py [out_dir]   (default: quakevr/sound/vr/amb)

import math
import os
import struct
import sys

import numpy as np

RATE = 22050
FLIES_DB = -24.0
SECONDS = 1.6


def write_wav(path, x):
    data = np.clip(np.round(x * 32767.0), -32767, 32767).astype("<i2").tobytes()
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVE")
        f.write(b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16))
        f.write(b"data" + struct.pack("<I", len(data)) + data)


def loudest_db(x):
    n = int(0.05 * RATE)
    best = 1e-12
    for i in range(0, len(x) - n, n // 2):
        best = max(best, float(np.sqrt(np.mean(x[i:i + n] ** 2))))
    return 20.0 * math.log10(best)


def smooth_noise(rng, n, points):
    # A slow random curve: points random values eased between (periodic over n, so the loop joins).
    k = rng.uniform(-1.0, 1.0, points)
    t = np.arange(n) * points / n
    i = np.floor(t).astype(int)
    f = t - i
    f = f * f * (3 - 2 * f)
    return k[i % points] * (1 - f) + k[(i + 1) % points] * f


def fly(rng, n):
    base = rng.uniform(170.0, 235.0)
    wander = smooth_noise(rng, n, int(rng.integers(3, 6))) * rng.uniform(12.0, 30.0)
    jitter = smooth_noise(rng, n, 24) * 4.0
    freq = base + wander + jitter
    phase = 2.0 * math.pi * np.cumsum(freq) / RATE
    # A wing beat: a buzzy wave, its odd and even harmonics falling off
    x = np.zeros(n)
    for h, a in ((1, 1.0), (2, 0.55), (3, 0.42), (4, 0.22), (5, 0.18), (6, 0.08), (7, 0.07)):
        x += a * np.sin(h * phase + rng.uniform(0, 2 * math.pi))
    # It swells and fades as it loops past (periodic: the loop joins)
    env = 0.35 + 0.65 * (0.5 + 0.5 * smooth_noise(rng, n, int(rng.integers(2, 4))))
    return x * env


def biquad_bp(x, f0, q):
    w = 2.0 * math.pi * f0 / RATE
    alpha = math.sin(w) / (2.0 * q)
    c = math.cos(w)
    a0, a1, a2 = 1 + alpha, -2 * c, 1 - alpha
    b0, b2 = alpha / a0, -alpha / a0
    a1, a2 = a1 / a0, a2 / a0
    y = np.zeros_like(x)
    x1 = x2 = y1 = y2 = 0.0
    for i in range(len(x)):
        v = b0 * x[i] + b2 * x2 - a1 * y1 - a2 * y2
        x2, x1 = x1, x[i]
        y2, y1 = y1, v
        y[i] = v
    return y


def flies(rng):
    n = int(SECONDS * RATE)
    x = np.zeros(n)
    for _ in range(5):
        x += fly(rng, n) * rng.uniform(0.5, 1.0)
    hiss = biquad_bp(rng.normal(0.0, 1.0, n), 1800.0, 1.2) * 0.25
    x = x + hiss
    # Short fades at the ends (a re-trigger overlaps them: no click)
    f = int(0.03 * RATE)
    ramp = np.sin(np.linspace(0, math.pi / 2, f)) ** 2
    x[:f] *= ramp
    x[-f:] *= ramp[::-1]
    x *= 10 ** ((FLIES_DB - loudest_db(x)) / 20.0)
    peak = np.max(np.abs(x))
    if peak > 0.89:
        x *= 0.89 / peak
    return x


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join("quakevr", "sound", "vr", "amb")
    os.makedirs(out, exist_ok=True)
    rng = np.random.default_rng(0xF11E5)
    x = flies(rng)
    path = os.path.join(out, "flies.wav")
    write_wav(path, x)
    print("%s: %.2f s, loudest 50 ms %.1f dBFS" % (path, len(x) / RATE, loudest_db(x)))


if __name__ == "__main__":
    main()
