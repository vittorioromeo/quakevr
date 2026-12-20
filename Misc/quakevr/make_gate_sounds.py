#!/usr/bin/env python3
# make_gate_sounds.py -- generates the sounds of stepping through the hub's portal (quakevr/sound/vr/gate_*.wav;
# vr_gatetransition.cpp), synthesised (hubgate, 2026-12-19):
#   gate_rush.wav    stepping in: air drawn in, rising and swelling over half a second with a low hum under it, cut off as
#                    the view is covered (the map's load stops every sound then)
#   gate_arrive.wav  coming out: the same rush falling away, with a soft low thump
# Seeded: the same files every run.
#
# Usage: python Misc/quakevr/make_gate_sounds.py [out_dir]   (default: quakevr/sound/vr)

import math
import os
import random
import struct
import sys

RATE = 22050


def write_wav(path, samples):
    data = b"".join(struct.pack("<h", max(-32767, min(32767, int(s * 32767)))) for s in samples)
    body = b"WAVE" + b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16) + b"data" + struct.pack("<I", len(data)) + data
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def swept_noise(n, rng, centre, width):
    """Noise through a resonant band-pass whose middle moves: centre(t) Hz, width its bandwidth over its middle."""
    low = band = 0.0
    out = [0.0] * n
    for i in range(n):
        f = 2 * math.sin(math.pi * min(centre(i / RATE), RATE / 6.5) / RATE)
        low += f * band
        high = rng.uniform(-1, 1) - low - width * band
        band += f * high
        out[i] = band
    return out


def normalise(out, peak):
    m = max(abs(s) for s in out) or 1.0
    return [s * peak / m for s in out]


def hum(n, freq, gain):
    phase = phase2 = 0.0
    out = [0.0] * n
    for i in range(n):
        t = i / RATE
        phase += 2 * math.pi * freq(t) / RATE
        phase2 += 2 * math.pi * freq(t) * 1.505 / RATE
        out[i] = gain(t) * (math.sin(phase) + 0.45 * math.sin(phase2))
    return out


def rush(rng):
    length = 0.6
    n = int(length * RATE)
    air = normalise(swept_noise(n, rng, lambda t: 260 * (8.0 ** (t / length)), 0.55), 1.0)
    deep = normalise(swept_noise(n, rng, lambda t: 110 * (2.5 ** (t / length)), 0.5), 1.0)
    low = hum(n, lambda t: 46 + 60 * (t / length) ** 2, lambda t: (t / length) ** 1.5)
    out = [(0.75 * air[i] + 0.6 * deep[i]) * (0.06 + 0.94 * (i / n) ** 2.2) + 0.35 * low[i] for i in range(n)]
    for i in range(int(0.02 * RATE)):
        out[i] *= i / (0.02 * RATE)
        out[n - 1 - i] *= i / (0.02 * RATE)
    return normalise(out, 0.8)


def arrive(rng):
    length = 1.1
    n = int(length * RATE)
    air = normalise(swept_noise(n, rng, lambda t: 1500 * math.exp(-t / 0.28) + 170, 0.6), 1.0)
    thump = hum(n, lambda t: 44 + 40 * math.exp(-t / 0.05), lambda t: min(t / 0.005, 1.0) * math.exp(-t / 0.13))
    out = [0.8 * air[i] * min(i / (0.012 * RATE), 1.0) * math.exp(-i / RATE / 0.26) + 0.5 * thump[i] for i in range(n)]
    fade = int(0.2 * RATE)
    for i in range(fade):
        out[n - 1 - i] *= i / fade
    return normalise(out, 0.7)


def main():
    root = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
    out_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, "quakevr", "sound", "vr")
    rng = random.Random(20261219)
    for name, samples in (("gate_rush.wav", rush(rng)), ("gate_arrive.wav", arrive(rng))):
        write_wav(os.path.join(out_dir, name), samples)
        print("wrote %s: %.2f s" % (name, len(samples) / RATE))


if __name__ == "__main__":
    main()
