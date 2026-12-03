#!/usr/bin/env python3
# make_wallkick_sounds.py -- generates the wall jump's kick (quakevr/sound/vr/wallkick1..4.wav; vr_physsound.cpp
# wallKick), synthesised (impacts, his words 2026-12-04: "the default wall jump sound ... sounds like a heavy step, maybe
# like a heavy step of a shambler or an ogre ... Just get a generic [...] concrete impact sound that is short and [...]
# normal dull impact against a wall"):
#   a boot's sole meeting a hard wall: a short low thump (a falling 150 -> 80 Hz body, gone in ~60 ms), a dull
#   low-passed knock of noise over it (~15 ms) and a faint gritty tick of the sole on the stone (~5 ms); 0.16 s, no tail.
# Four variants (a little higher or lower, a little brighter or duller). Seeded: the same files every run.
#
# Usage: python Misc/quakevr/make_wallkick_sounds.py [out_dir]   (default: quakevr/sound/vr)

import math
import os
import random
import struct
import sys

RATE = 22050
LENGTH = 0.16  # s


def write_wav(path, samples):
    data = b"".join(struct.pack("<h", max(-32767, min(32767, int(s * 32767)))) for s in samples)
    chunks = [b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16), b"data" + struct.pack("<I", len(data)) + data]
    body = b"WAVE" + b"".join(chunks)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


class OnePole:
    """A one-pole low-pass at `cutoff` Hz."""

    def __init__(self, cutoff):
        self.a = 1.0 - math.exp(-2.0 * math.pi * cutoff / RATE)
        self.y = 0.0

    def __call__(self, x):
        self.y += self.a * (x - self.y)
        return self.y


def kick(rng, pitch, bright):
    n = int(LENGTH * RATE)
    knockLp = OnePole(900.0 * bright)
    knockLp2 = OnePole(1400.0 * bright)
    tickLp = OnePole(4200.0)
    tickHp = OnePole(1800.0)
    phase = 0.0
    phase2 = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        attack = min(1.0, t / 0.0012)  # (no click at the very start)
        # The body: a low thump falling in pitch as the wall takes the blow.
        f = 80.0 * pitch + 70.0 * pitch * math.exp(-t / 0.018)
        phase += 2.0 * math.pi * f / RATE
        phase2 += 2.0 * math.pi * f * 2.3 / RATE
        body = (math.sin(phase) * math.exp(-t / 0.032) + 0.35 * math.sin(phase2) * math.exp(-t / 0.014)) * attack
        # The knock: dull noise, low-passed twice.
        noise = rng.uniform(-1.0, 1.0)
        knock = knockLp2(knockLp(noise)) * 3.2 * math.exp(-t / 0.014) * attack
        # The sole's gritty tick on the stone: a band of noise, very short.
        lo = tickLp(noise)
        tick = (lo - tickHp(lo)) * 1.4 * math.exp(-t / 0.0045) * attack
        s = 0.75 * body + 0.55 * knock + 0.2 * tick
        # The last 20 ms faded to silence.
        s *= min(1.0, (LENGTH - t) / 0.02)
        out.append(s)
    peak = max(abs(s) for s in out) or 1.0
    return [s * 0.85 / peak for s in out]


def main():
    out_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join("quakevr", "sound", "vr")
    os.makedirs(out_dir, exist_ok=True)
    variants = [(1.0, 1.0), (1.12, 1.1), (0.9, 0.9), (1.05, 0.8)]
    for k, (pitch, bright) in enumerate(variants):
        rng = random.Random(4711 + k)
        path = os.path.join(out_dir, "wallkick%d.wav" % (k + 1))
        write_wav(path, kick(rng, pitch, bright))
        print("wrote", path)


if __name__ == "__main__":
    main()
