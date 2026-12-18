#!/usr/bin/env python3
# make_glass_sounds.py -- the shot-out lights' glass sounds (Quake/vr/vr_shootlights.hpp; docs/vr-port/ROUND28.md,
# "shootlights"), synthesised (no recording):
#   quakevr/sound/vr/glass_hit1..3.wav    a lamp's glass struck and holding: a bright inharmonic ring (a few thin
#                                         partials, 2.4-7 kHz, gone in a tenth of a second) on a sharp click, a short
#                                         crackle of the glass starring
#   quakevr/sound/vr/glass_break1..3.wav  a lamp breaking: a hard crack and a burst of hiss, a pop of the bulb, then a
#                                         shower of small tinkles thinning out over half a second (the shards falling)
# 22050 Hz, mono, 16 bit, as the other effect sounds. Deterministic (fixed seeds). Levels: HIT_LOUDNESS, BREAK_LOUDNESS.
#
# Usage: python Misc/quakevr/make_glass_sounds.py [output game folder]

import os
import sys
import wave

import numpy as np

RATE = 22050
# shootlights3 (his "a bit louder"): the loudest 100 ms of each, in dBFS. Were -16..-19 (hits) and -13..-15 (breaks),
# the game's other impacts -9..-5 (crate hits -8.6, crate breaks -8, a brick -9.4, a crowbar -5.5): now as loud as a
# crate's knock and smash, through a limiter (peaks <= -1 dBFS; a break reaches about -9.5, the limiter's most).
HIT_LOUDNESS = -10.0
BREAK_LOUDNESS = -8.0


def write(path, x):
    x = np.clip(x, -1, 1)
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes((x * 32767).astype(np.int16).tobytes())


def place(out, x, at):
    i = int(at * RATE)
    n = min(len(x), len(out) - i)
    if n > 0:
        out[i:i + n] += x[:n]


def highpass(x, cutoff):
    a = np.exp(-2 * np.pi * cutoff / RATE)
    y = np.zeros_like(x)
    prev_x = prev_y = 0.0
    for i, v in enumerate(x):
        prev_y = a * (prev_y + v - prev_x)
        prev_x = v
        y[i] = prev_y
    return y


def ring(rng, length, low, high, partials, decay):
    # a struck sliver of glass: inharmonic partials, each dying away on its own
    t = np.arange(int(length * RATE)) / RATE
    out = np.zeros_like(t)
    for _ in range(partials):
        f = rng.uniform(low, high)
        d = decay * rng.uniform(0.5, 1.3)
        out += rng.uniform(0.4, 1.0) * np.sin(2 * np.pi * f * t + rng.uniform(0, 6.28)) * np.exp(-t / d)
    attack = np.minimum(t / 0.0008, 1.0)
    return out * attack / partials


def click(rng, length, cutoff):
    n = int(length * RATE)
    x = rng.uniform(-1, 1, n) * np.exp(-np.arange(n) / (n * 0.25))
    return highpass(x, cutoff)


def crackle(rng, dur, count, loud):
    out = np.zeros(int(dur * RATE))
    for _ in range(count):
        c = click(rng, rng.uniform(0.001, 0.004), 3000) * loud * rng.uniform(0.3, 1.0)
        place(out, c, rng.uniform(0, dur * 0.9))
    return out


def normalise(x, peak):
    m = np.max(np.abs(x))
    return x * (peak / m) if m > 0 else x


CEILING = 10 ** (-1.0 / 20)  # -1 dBFS: no sample louder (shootlights3)


def loudness(x):
    # the loudest 100 ms's RMS, in dBFS (as tools' "short-term" level; the crates' hits read -8.6, a crowbar's -5.5)
    win = int(0.1 * RATE)
    sq = np.convolve(x * x, np.ones(win) / win, mode="valid") if len(x) >= win else np.array([np.mean(x * x)])
    return 20 * np.log10(max(np.sqrt(np.max(sq)), 1e-9))


def limit(x, ceiling=CEILING, release=0.01):
    # a look-ahead peak limiter: the gain falls ahead of each peak (1.5 ms) and comes back over `release` seconds, so
    # the crack's transient is held under the ceiling and the ring and the shards after it come up (no clipping)
    a = np.abs(x)
    ahead = int(0.0015 * RATE)
    held = np.array([np.max(a[i:i + ahead + 1]) for i in range(len(a))])
    k = np.exp(-1.0 / (release * RATE))
    env = np.zeros_like(held)
    e = 0.0
    for i, v in enumerate(held):
        e = v if v > e else e * k + v * (1 - k)
        env[i] = e
    gain = np.minimum(1.0, ceiling / np.maximum(env, 1e-9))
    return np.clip(x * gain, -ceiling, ceiling)


def louder(x, target):
    # the drive into the limiter that brings the loudest 100 ms to `target` dBFS (a bisection; peak <= -1 dBFS)
    x = normalise(x, CEILING)
    lo, hi = 1.0, 64.0
    for _ in range(18):
        mid = (lo + hi) * 0.5
        if loudness(limit(x * mid)) < target:
            lo = mid
        else:
            hi = mid
    return limit(x * lo)


def main():
    out_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
        os.path.dirname(os.path.abspath(__file__)), "..", "..", "quakevr")
    out_dir = os.path.join(out_dir, "sound", "vr")
    os.makedirs(out_dir, exist_ok=True)
    for k in range(3):
        rng = np.random.default_rng(1100 + k)
        out = np.zeros(int(0.32 * RATE))
        place(out, click(rng, 0.006, 2500) * 0.9, 0.0)
        place(out, ring(rng, 0.3, 2400 + 300 * k, 7000, 6, 0.045), 0.001)
        place(out, crackle(rng, 0.06, 6, 0.35), 0.004)
        write(os.path.join(out_dir, "glass_hit%d.wav" % (k + 1)), louder(out, HIT_LOUDNESS))
    for k in range(3):
        rng = np.random.default_rng(2200 + k)
        dur = 1.1
        out = np.zeros(int(dur * RATE))
        place(out, click(rng, 0.012, 1500) * 1.0, 0.0)  # the crack
        n = int(0.09 * RATE)
        hiss = highpass(rng.uniform(-1, 1, n), 2500) * np.exp(-np.arange(n) / (n * 0.3))
        place(out, hiss * 0.8, 0.002)
        t = np.arange(int(0.05 * RATE)) / RATE  # the bulb's pop: a low thud
        place(out, np.sin(2 * np.pi * 140 * t) * np.exp(-t / 0.012) * 0.5, 0.0)
        place(out, ring(rng, 0.25, 1800, 6500, 8, 0.05) * 1.2, 0.003)
        for i in range(70):  # the shards: tinkles thinning out
            at = 0.02 + (rng.uniform(0, 1) ** 2.2) * 0.75
            loud = rng.uniform(0.15, 0.6) * (1.0 - 0.7 * at / 0.8)
            place(out, ring(rng, 0.12, 3000, 9000, 3, rng.uniform(0.01, 0.03)) * loud, at)
        place(out, crackle(rng, 0.3, 30, 0.4), 0.005)
        fade = np.ones(len(out))
        tail = int(0.15 * RATE)
        fade[-tail:] = np.linspace(1, 0, tail)
        write(os.path.join(out_dir, "glass_break%d.wav" % (k + 1)), louder(out * fade, BREAK_LOUDNESS))
    print("glass_hit1..3.wav, glass_break1..3.wav -> " + out_dir)


if __name__ == "__main__":
    main()
