#!/usr/bin/env python3
# make_burn_sounds.py -- the sounds of burning grass, hanging moss and cobwebs (vr_burnfx.cpp; docs/vr-port/archive/ROUND28.md,
# "burnfx"; his words 2026-12-12: "it would be nice to have like a burning sound"), synthesised from noise (no
# recordings: nothing to credit), into quakevr/sound/vr/ (22050 Hz, mono, 16-bit PCM):
#   burn_loop.wav    a small fire in dry stalks, 3 s, looped (a cue point): many cracks of every size (clicks of noise,
#                    none ringing at a pitch: those sounded like water dripping) over a soft, breathing rush of air;
#                    the engine sets its volume and rate by how much burns
#   burn_catch.wav   much of it going up at once: a soft rising whoosh that breaks into crackles, 0.8 s
# Seeded: the same files every run. The crackles wrap round the loop's end, its noise is made periodic (a spectrum of
# the loop's own length), so it has no seam. Levels: loudest 50 ms at LOOP_DB / CATCH_DB dBFS.
#
# Usage: python Misc/quakevr/make_burn_sounds.py [out_dir]   (default: quakevr/sound/vr)

import math
import os
import struct
import sys

import numpy as np

RATE = 22050
LOOP_DB = -19.0 # (its RMS as the first loop's, -23 dBFS: vr_burnfx_sound was set by that one)
CATCH_DB = -15.0


def write_wav(path, x, loop=False):
    data = np.clip(np.round(x * 32767.0), -32767, 32767).astype("<i2").tobytes()
    chunks = [b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16), b"data" + struct.pack("<I", len(data)) + data]
    if loop:
        # one cue point at the start (Quake's snd_mem.c GetWavinfo: the loop's start; it runs to the end)
        chunks.append(b"cue " + struct.pack("<II", 28, 1) + struct.pack("<II4sIII", 1, 0, b"data", 0, 0, 0))
    body = b"WAVE" + b"".join(chunks)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def band_noise(rng, n, lo, hi, tilt):
    """Periodic noise of n samples between lo and hi Hz (soft edges), falling `tilt` dB an octave."""
    f = np.fft.rfftfreq(n, 1.0 / RATE)
    mag = 1.0 / (1.0 + (lo / np.maximum(f, 1.0)) ** 4) / (1.0 + (f / hi) ** 4)
    mag *= np.maximum(f, 20.0) ** (-tilt / 6.02)
    mag[0] = 0.0
    x = np.fft.irfft(mag * np.exp(2j * math.pi * rng.random(len(f))), n)
    return x / np.max(np.abs(x))


def breath(rng, n, harmonics, depth):
    """A slow, periodic swell round 1 (the fire breathing)."""
    t = np.arange(n) / n
    x = sum(rng.uniform(0.4, 1.0) / k * np.sin(2 * math.pi * (k * t + rng.random())) for k in range(1, harmonics + 1))
    return 1.0 + depth * x / np.max(np.abs(x))


def shaped(rng, n, lo, hi):
    """White noise of n samples between lo and hi Hz, soft edges (a wide band: a colour, never a tone)."""
    f = np.fft.rfftfreq(n, 1.0 / RATE)
    mag = 1.0 / (1.0 + (lo / np.maximum(f, 1.0)) ** 2) / (1.0 + (f / hi) ** 2)
    mag[0] = 0.0
    x = np.fft.irfft(np.fft.rfft(rng.uniform(-1, 1, n)) * mag, n)
    return x / max(np.max(np.abs(x)), 1e-9)


def tick(rng, big):
    """One crack: a click of noise, all its frequencies at once and gone in a millisecond or two; a big one with a soft
    knock under it. No ringing tone (torchrope t1, his words 2026-12-12: "it sounds more like water dripping": the old
    ones rang at one pitch of 0.9..5 kHz for several cycles, which is what a drop is; measured, ROUND28 "torchrope")."""
    n = int((0.030 if big else 0.012) * RATE)
    t = np.arange(n) / RATE
    lo = rng.uniform(500, 1400) if big else rng.uniform(900, 3000)
    snap = shaped(rng, n, lo, lo * rng.uniform(5.0, 9.0)) * np.exp(-t / (rng.uniform(0.0012, 0.003) if big else rng.uniform(0.0004, 0.0015)))
    if not big:
        return snap
    knock = shaped(rng, n, 90, rng.uniform(350, 700)) * np.exp(-t / rng.uniform(0.004, 0.008)) * np.minimum(t / 0.0006, 1.0)
    return 0.8 * snap + 0.45 * knock


def crackle(rng, n, rate, wrap, density=None):
    """Pops at `rate` a second, in little flurries, most faint and a few sharp; `density`: their chance along the time."""
    out = np.zeros(n)
    at = 0.0
    while True:
        at += rng.exponential(1.0 / rate) * (0.25 if rng.random() < 0.45 else 1.6)
        i = int(at * RATE)
        if i >= n:
            return out
        if density is not None and rng.random() > density[i]:
            continue
        # (the cracks' sizes run into each other, 0.06 to 1: no few loud ones alone over the rest, which played softly
        # left about three a second standing out of silence)
        big = rng.random() < 0.10
        x = tick(rng, big) * (rng.uniform(0.35, 1.0) if big else 0.06 + 0.6 * rng.random() ** 2)
        idx = np.arange(i, i + len(x))
        if wrap:
            np.add.at(out, idx % n, x)
        else:
            keep = idx < n
            out[idx[keep]] += x[keep]


def level(x, db):
    """The loudest 50 ms at `db` dBFS, peaks held under -1 dBFS (a soft knee)."""
    w = int(0.05 * RATE)
    rms = math.sqrt(np.max(np.convolve(x * x, np.ones(w) / w, "same")))
    x = x * (10 ** (db / 20) / rms)
    return np.tanh(x / 0.89) * 0.89


def loop(rng):
    n = 3 * RATE
    air = band_noise(rng, n, 180, 900, 4.0) * breath(rng, n, 5, 0.45)
    hiss = band_noise(rng, n, 1500, 5000, 2.0) * breath(rng, n, 7, 0.5)
    # (more of the air's rush under the cracks than at first, and more cracks: played softly, a tuft's fire is still a
    # fire's rustle with cracks in it, not a few cracks alone)
    return level(0.36 * air + 0.09 * hiss + 1.0 * crackle(rng, n, 70, True), LOOP_DB)


def catch(rng):
    n = int(0.8 * RATE)
    t = np.arange(n) / RATE
    swell = np.minimum(t / 0.14, 1.0) ** 1.5 * np.exp(-np.maximum(t - 0.14, 0.0) / 0.19)
    low = band_noise(rng, n, 90, 420, 3.0)
    mid = band_noise(rng, n, 350, 1700, 3.0) * np.minimum(t / 0.2, 1.0)
    pops = crackle(rng, n, 80, False, np.clip(t / 0.12, 0, 1) * np.exp(-t / 0.5))
    x = (0.8 * low + 0.55 * mid) * swell + 0.45 * pops * np.exp(-t / 0.35)
    fade = int(0.06 * RATE)
    x[-fade:] *= np.linspace(1.0, 0.0, fade)
    return level(x, CATCH_DB)


def main():
    out_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "..", "..", "quakevr", "sound", "vr")
    rng = np.random.default_rng(1212)
    write_wav(os.path.join(out_dir, "burn_loop.wav"), loop(rng), loop=True)
    write_wav(os.path.join(out_dir, "burn_catch.wav"), catch(rng))
    print("burn sounds written to", os.path.normpath(out_dir))


if __name__ == "__main__":
    main()
