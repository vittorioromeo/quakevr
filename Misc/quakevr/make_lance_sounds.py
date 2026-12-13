#!/usr/bin/env python3
# Dwell's Crystal Lance (vr_lancecharge.cpp). A loop that rises with the charge, and a short
# discharge layered under Quake's lightning hit. Entirely procedural, deterministic mono PCM.
# Usage: python Misc/quakevr/make_lance_sounds.py [out_dir]   (default: quakevr/sound/vr)

import math
import os
import random
import struct
import sys

RATE = 22050


def write_wav(path, samples, loop=False):
    data = b"".join(struct.pack("<h", max(-32767, min(32767, int(s * 32767)))) for s in samples)
    chunks = [b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16), b"data" + struct.pack("<I", len(data)) + data]
    if loop:
        # one cue point at the start (Quake's snd_mem.c GetWavinfo: the loop's start; it runs to the end)
        chunks.append(b"cue " + struct.pack("<II", 28, 1) + struct.pack("<II4sIII", 1, 0, b"data", 0, 0, 0))
    body = b"WAVE" + b"".join(chunks)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


class OnePole:
    def __init__(self, cutoff):
        self.a = 1.0 - math.exp(-2 * math.pi * cutoff / RATE)
        self.y = 0.0

    def __call__(self, x):
        self.y += self.a * (x - self.y)
        return self.y


def crystal(rng, release):
    # Filter a gust through a few imperfectly ringing cavities. A spark rattles the same
    # glass much harder on discharge, then trails off in scattered little fractures.
    n = int(RATE * (0.65 if release else 2))
    overlap = 0 if release else RATE // 5
    out = []
    air, rumble = OnePole(1600), OnePole(210)
    smooth, grit = OnePole(5500), OnePole(2200)
    pulse = 0.0
    for i in range(n + overlap):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        if rng.random() < 0.0009:
            pulse = rng.uniform(0.35, 1.0)
        pulse *= 0.994
        gust = 0.76 + 0.16 * math.sin(13 * t) + 0.08 * math.sin(21 * t + 0.7)
        out.append(gust * (2.6 * rumble(noise) + 0.48 * air(noise))
                   + (pulse + (1.6 * math.exp(-45 * t) if release else 0)) * (smooth(noise) - grit(noise)))

    for hz, decay, gain in [(124, 0.015, 0.32), (193, 0.026, 0.22), (859, 0.052, 0.095),
                            (1441, 0.075, 0.067), (2387, 0.036, 0.044)]:
        radius = math.exp(-1 / (RATE * decay))
        a = 2 * radius * math.cos(2 * math.pi * hz / RATE)
        b = radius * radius
        scale = gain * math.sqrt(12 * (1 - radius)) * math.sin(2 * math.pi * hz / RATE)
        x = y = 0.0
        for i in range(len(out)):
            t = i / RATE
            # At full charge the engine plays the loop at 1.35x. The discharge starts there too.
            x, y = a * x - b * y + scale * rng.uniform(-1, 1), x
            out[i] += x * (1 + 0.33 * math.sin(t * (6 + hz * 0.005)))

    if release:
        # A steep pressure drop beneath the glass, then the high, airy ring by itself.
        phase = 0
        for i in range(n):
            t = i / RATE
            phase += 2 * math.pi * (68 + 135 * math.exp(-38 * t)) / RATE
            out[i] = (out[i] * math.exp(-7 * t) + 1.5 * math.sin(phase) * math.exp(-19 * t))
            out[i] *= min(1, i / 30, (n - 1 - i) / 700)
    else:
        # Equal-power overlap into the first 200 ms. The resonators start at rest.
        for i in range(overlap):
            angle = i * math.pi / (2 * overlap)
            out[i] = out[n + i] * math.cos(angle) + out[i] * math.sin(angle)
        out = out[:n]
    return [math.tanh(s * (0.95 if release else 0.65)) * (0.95 if release else 0.80) for s in out]


def main():
    out_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "..", "..", "quakevr", "sound", "vr")
    rng = random.Random(1123)
    write_wav(os.path.join(out_dir, "lance_charge.wav"), crystal(rng, False), loop=True)
    write_wav(os.path.join(out_dir, "lance_release.wav"), crystal(rng, True))
    print("lance sounds written to", os.path.normpath(out_dir))


if __name__ == "__main__":
    main()
