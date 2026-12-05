#!/usr/bin/env python3
# make_revspin_sounds.py -- the heavy revolver's spin round the trigger finger (revspin, vr_revspin.cpp), synthesised:
#   quakevr/sound/vr/revspin_whoosh.wav  a short airy whoosh, once a turn (as the barrel passes behind)
#   quakevr/sound/vr/revspin_catch.wav   the catch: the grip slapping into the palm, a metallic tick of the frame on it
#
# Usage: python make_revspin_sounds.py [<game dir>]   (default: ../../quakevr)

import math
import os
import random
import sys

import genguard
import make_flashlight as fl

RATE = fl.RATE


def whoosh(seed):
    """Band-limited noise swelling and fading over 0.16 s, its band sweeping up then down (the barrel's pass)."""
    rng = random.Random(seed)
    n = int(RATE * 0.16)
    out = []
    lp = bp = 0.0
    for i in range(n):
        t = i / n
        env = math.sin(math.pi * t) ** 2
        cut = 0.05 + 0.18 * math.sin(math.pi * t)  # a one-pole low-pass's share, sweeping
        x = rng.uniform(-1.0, 1.0)
        lp += cut * (x - lp)
        bp += 0.5 * (lp - bp)
        out.append((lp - bp) * env * 2.2)
    return out


def catch(seed):
    """A soft thump (the grip into the palm) with a short bright metallic ring over it."""
    rng = random.Random(seed)
    n = int(RATE * 0.12)
    out = []
    lp = 0.0
    for i in range(n):
        t = i / RATE
        thump = math.sin(2 * math.pi * 140 * t) * math.exp(-t * 55)
        lp += 0.3 * (rng.uniform(-1.0, 1.0) - lp)
        knock = lp * math.exp(-t * 120)
        ring = (math.sin(2 * math.pi * 2350 * t) + 0.6 * math.sin(2 * math.pi * 3710 * t)) * math.exp(-t * 70)
        out.append(0.55 * thump + 0.5 * knock + 0.22 * ring)
    return out


def main(args):
    here = os.path.dirname(os.path.abspath(__file__))
    game = args[0] if args else os.path.join(here, "..", "..", "quakevr")
    sounds = os.path.join(game, "sound", "vr")
    names = (("revspin_whoosh", whoosh, 41, 0.7), ("revspin_catch", catch, 42, 0.8))
    guard = genguard.Guard("make_revspin_sounds.py", [os.path.join(sounds, n + ".wav") for n, _, _, _ in names])
    os.makedirs(sounds, exist_ok=True)
    for name, make, seed, level in names:
        wav = os.path.join(sounds, name + ".wav")
        if wav in guard.kept:
            continue
        samples = make(seed)
        peak = max(abs(x) for x in samples) or 1.0
        fl.write_wav(wav, [x / peak * level for x in samples])
        print("%s.wav -> %s" % (name, os.path.normpath(wav)))
    guard.finish()


if __name__ == "__main__":
    main(sys.argv[1:])
