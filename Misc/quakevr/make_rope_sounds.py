#!/usr/bin/env python3
# make_rope_sounds.py -- a climbable rope taking a player's weight (quakevr/sound/vr/rope_creak1..3.wav,
# rope_strain1..3.wav; Quake/vr/vr_physsound.cpp ropeStrain; docs/vr-port/ROPES.md, "Sounds"). A player's words
# (2026-12-20): "the rope could have a satisfying tensing".
#
# Made only from recordings already in the game (docs/vr-port/CREDITS.md):
#   pack_rip.wav       cloth torn: its last pops, one thread bundle at a time, are the rope's fibres slipping
#   phys/scrape_wood*  wood dragged: the strands rubbing under it
#   reload_empty.wav   a leather pouch dropped: the rope drawn tight, under a strain only
# A creak is stick and slip: the fibres hold, slip, hold again, faster as the load grows and slower as it settles. So the
# pops are laid one after another at that rate (SLIPS a second at the start, the top and the end), each a little apart in
# time, pitch and loudness, through two resonances (the taut rope's body), over the rubbing.
#   rope_creak*   a light load (standing weight, a small swing): short, slow, dull
#   rope_strain*  a heavy one (caught in a fall, the low point of a big swing): longer, quicker, brighter, with the thump
# Seeded: the same files every run.
#
# Usage: python Misc/quakevr/make_rope_sounds.py [out_dir]   (default: quakevr/sound/vr)

import math
import os
import random
import sys

from make_sounds import RATE, OnePole, finish, pitched, read_wav, write_wav

HERE = os.path.dirname(os.path.abspath(__file__))
VR = os.path.normpath(os.path.join(HERE, "..", "..", "quakevr", "sound", "vr"))

# length (s); slips a second at the start, the top and the end; where the top is (share of it); the pops' speed; the two
# resonances (Hz) and how sharp; the rubbing's share; the thump's; the peak
KINDS = {
    "creak": dict(length=0.5, slips=(28.0, 50.0, 20.0), top=0.45, speed=0.42, body=(340.0, 820.0), q=5.0, rub=0.16, thump=0.0, peak=0.6),
    "strain": dict(length=0.75, slips=(34.0, 72.0, 22.0), top=0.35, speed=0.55, body=(410.0, 1080.0), q=5.0, rub=0.2, thump=0.5, peak=0.8),
}
PITCHES = (1.0, 0.92, 1.09)


class Resonance:
    """A two-pole band-pass at `f` Hz (its peak at 1)."""

    def __init__(self, f, q):
        w = 2.0 * math.pi * f / RATE
        alpha = math.sin(w) / (2.0 * q)
        a0 = 1.0 + alpha
        self.b, self.a1, self.a2 = alpha / a0, -2.0 * math.cos(w) / a0, (1.0 - alpha) / a0
        self.x1 = self.x2 = self.y1 = self.y2 = 0.0

    def __call__(self, x):
        y = self.b * (x - self.x2) - self.a1 * self.y1 - self.a2 * self.y2
        self.x2, self.x1, self.y2, self.y1 = self.x1, x, self.y1, y
        return y


def pops(samples):
    """The tear's separate pops: where its 2 ms loudness jumps, 14 ms from each, faded out, all as loud."""
    w = int(RATE * 0.002)
    level = [math.sqrt(sum(v * v for v in samples[i:i + w]) / w) for i in range(0, len(samples) - w, w)]
    size, out, last = int(RATE * 0.014), [], -99
    for i in range(int(0.12 * RATE / w), len(level) - 1):  # (before it: one solid tear)
        if level[i] > 1.8 * level[i - 1] and level[i] > 0.04 and i - last >= 5:
            last = i
            cut = samples[max(0, i * w - 8):i * w - 8 + size]
            peak = max(abs(v) for v in cut) or 1.0
            out.append([v / peak * math.exp(-j / (size * 0.35)) * min(1.0, j / 8.0) for j, v in enumerate(cut)])
    return out


def rope(kind, pitch, seed, tear, rubbing, drop):
    k = KINDS[kind]
    rng = random.Random(seed)
    n = int(RATE * k["length"] / pitch)
    first, top, end = k["slips"]
    grains = [pitched(g, k["speed"] * pitch) for g in pops(tear)]

    def load(x):  # 0..1: the rope's load over the sound
        return math.sin(0.5 * math.pi * x / k["top"]) if x < k["top"] else math.cos(0.5 * math.pi * (x - k["top"]) / (1.0 - k["top"]))

    out, at, last = [0.0] * (n + RATE), 0.004, -1
    while at < 0.94 * n / RATE:
        x = at * RATE / n
        up = load(x)
        g = rng.randrange(len(grains))
        g = (g + 1) % len(grains) if g == last else g
        last = g
        amp = (0.25 + 0.75 * up) * rng.uniform(0.55, 1.0)
        i0 = int(at * RATE)
        for j, v in enumerate(grains[g]):
            out[i0 + j] += amp * v
        rate = (first if x < k["top"] else end) * (1.0 - up) + top * up
        at += rng.uniform(0.72, 1.28) / (rate * pitch)
    out = out[:n]
    rub = pitched(rubbing, 0.6 * pitch)
    low, high = Resonance(k["body"][0] * pitch, k["q"]), Resonance(k["body"][1] * pitch, k["q"])
    lp, rlp, rhp = OnePole(2600.0), OnePole(1100.0), OnePole(220.0)
    thump = pitched(drop, 0.7 * pitch) if k["thump"] else []
    y = []
    for i, v in enumerate(out):
        r = rlp(rub[i % len(rub)])
        r -= rhp(r)
        # (The rubbing louder as each pop slips: they are one motion.)
        s = 2.2 * low(v) + 1.6 * high(v) + 0.22 * lp(v) + k["rub"] * 4.0 * r * load(i / n)
        y.append(s)
    peak = max(abs(v) for v in y)
    y = [math.tanh(1.3 * v / peak + (k["thump"] * thump[i] * 0.8 if i < len(thump) else 0.0)) for i, v in enumerate(y)]
    return finish(y, k["peak"], 0.06)


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else VR
    os.makedirs(out, exist_ok=True)
    tear, drop = read_wav(os.path.join(VR, "pack_rip.wav")), read_wav(os.path.join(VR, "reload_empty.wav"))
    for kind, seed in (("creak", 911), ("strain", 921)):
        for k, pitch in enumerate(PITCHES):
            rubbing = read_wav(os.path.join(VR, "phys", "scrape_wood%d.wav" % (k + 1)))
            name = "rope_%s%d.wav" % (kind, k + 1)
            write_wav(os.path.join(out, name), rope(kind, pitch, seed + k, tear, rubbing, drop))
            print(name + " -> " + os.path.normpath(out))


if __name__ == "__main__":
    main()
