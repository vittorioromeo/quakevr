#!/usr/bin/env python3
# make_drip_sounds.py -- the ambient drips' sounds (vr_amb_fx.cpp; docs/vr-port/archive/ROUND26.md, "ambfx"), synthesised
# (no recordings: nothing to credit), into quakevr/sound/vr/ambient/ (22050 Hz, mono, 16-bit PCM):
#   plink1..4.wav  a drop falling into a pool: a tiny click as it breaks the surface, then the air bubble it traps
#                  ringing (a damped sine whose pitch rises as the bubble shrinks, 0.9-1.9 kHz), a faint wet tail
#   tap1..3.wav    a drop hitting stone: a short bright tick of band-passed noise with a low soft body under it and a
#                  short damp room tail
# Every take is seeded (the same files every run) and differs in its pitch, sweep and length. Levels: the loudest
# 50 ms at PLINK_DB / TAP_DB dBFS: quiet on purpose (ambience under the game; the engine plays them softer still and
# fades them with distance), peaks under -1 dBFS.
#
# Usage: python Misc/quakevr/make_drip_sounds.py [out_dir]   (default: quakevr/sound/vr/ambient)

import math
import os
import struct
import sys

import numpy as np

RATE = 22050
PLINK_DB = -18.0
TAP_DB = -22.0


def write_wav(path, x):
    data = np.clip(np.round(x * 32767.0), -32767, 32767).astype("<i2").tobytes()
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVE")
        f.write(b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16))
        f.write(b"data" + struct.pack("<I", len(data)) + data)


def bandpass(x, f0, q):
    w = 2.0 * math.pi * f0 / RATE
    alpha = math.sin(w) / (2.0 * q)
    c = math.cos(w)
    b0, b1, b2 = alpha, 0.0, -alpha
    a0, a1, a2 = 1.0 + alpha, -2.0 * c, 1.0 - alpha
    y = np.zeros_like(x)
    x1 = x2 = y1 = y2 = 0.0
    for i in range(len(x)):
        v = (b0 * x[i] + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2) / a0
        x2, x1, y2, y1 = x1, x[i], y1, v
        y[i] = v
    return y


def level(x, db):
    # The loudest 50 ms window's RMS at `db` dBFS, peaks kept under -1 dBFS.
    n = int(0.05 * RATE)
    sq = np.convolve(x * x, np.ones(n) / n, mode="same")
    rms = math.sqrt(max(sq.max(), 1e-12))
    x = x * (10.0 ** (db / 20.0) / rms)
    peak = np.abs(x).max()
    lim = 10.0 ** (-1.0 / 20.0)
    return x * (lim / peak) if peak > lim else x


def tail(x, rng, secs, decay):
    # A short damp room: the sound smeared by decaying noise (a cave's small echo), mixed low.
    n = int(secs * RATE)
    ir = rng.standard_normal(n) * np.exp(-np.arange(n) / (decay * RATE))
    ir = bandpass(ir, 1400.0, 0.7)
    wet = np.convolve(x, ir)[: len(x) + n]
    out = np.zeros(len(wet))
    out[: len(x)] += x
    return out + wet * (0.25 / max(np.abs(wet).max(), 1e-9)) * np.abs(x).max()


def plink(rng):
    secs = rng.uniform(0.11, 0.17)
    n = int(secs * RATE)
    t = np.arange(n) / RATE
    f0 = rng.uniform(900.0, 1500.0)
    f1 = f0 * rng.uniform(1.25, 1.6)
    # The bubble's ring: its pitch rising quickly then settling, damped.
    f = f0 + (f1 - f0) * (1.0 - np.exp(-t / 0.03))
    ph = 2.0 * math.pi * np.cumsum(f) / RATE
    ring = np.sin(ph) * np.exp(-t / rng.uniform(0.025, 0.045))
    ring[: int(0.004 * RATE)] *= np.linspace(0.0, 1.0, int(0.004 * RATE))
    click = bandpass(rng.standard_normal(int(0.006 * RATE)), 3500.0, 1.2) * np.hanning(int(0.006 * RATE))
    x = ring * 0.9
    x[: len(click)] += click * 0.6
    return level(tail(x, rng, 0.25, 0.05), PLINK_DB)


def tap(rng):
    n = int(rng.uniform(0.035, 0.05) * RATE)
    t = np.arange(n) / RATE
    tick = bandpass(rng.standard_normal(n), rng.uniform(2600.0, 3600.0), 1.6) * np.exp(-t / 0.006)
    body = np.sin(2.0 * math.pi * rng.uniform(220.0, 320.0) * t) * np.exp(-t / 0.01) * 0.35
    return level(tail(tick + body, rng, 0.2, 0.04), TAP_DB)


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..",
                                                             "quakevr", "sound", "vr", "ambient")
    os.makedirs(out, exist_ok=True)
    for i in range(4):
        write_wav(os.path.join(out, "plink%d.wav" % (i + 1)), plink(np.random.default_rng(0xD12 + i)))
    for i in range(3):
        write_wav(os.path.join(out, "tap%d.wav" % (i + 1)), tap(np.random.default_rng(0x7A9 + i)))
    print("drip sounds written to", os.path.abspath(out))


if __name__ == "__main__":
    main()
