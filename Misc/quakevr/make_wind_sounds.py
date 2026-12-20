"""make_wind_sounds.py <out dir>: the wind's two loops (vr_windsound.cpp), made here from noise: wind_bed.wav, the quiet wind
between the gusts, and wind_gust.wav, a strong one that the game fades in and out with each gust.

A stand-in for recordings (ours, no licence to keep): until the author picks some. Noise shaped in its spectrum over the
whole loop, so it repeats without a seam; its bands swell each on its own, whole swells a loop, as wind in trees does.
"""
import os
import struct
import sys

import numpy as np

RATE = 44100


def noise(rng, n, shape):
    """n samples of noise with the amplitude shape(Hz), without a seam"""
    f = np.fft.rfftfreq(n, 1.0 / RATE)
    amp = shape(np.maximum(f, 1.0))
    spec = amp * np.exp(2j * np.pi * rng.random(len(f)))
    spec[0] = 0.0
    x = np.fft.irfft(spec, n)
    return x / np.sqrt(np.mean(x * x))


def band(lo, hi, steep=2.0):
    """between lo and hi Hz, falling off on both sides"""
    return lambda f: 1.0 / np.sqrt(f) / (1.0 + (lo / f) ** (2 * steep)) / (1.0 + (f / hi) ** (2 * steep))


def swell(rng, n, waves, deep):
    """a slow rise and fall about 1: a few sines with whole waves over the loop"""
    t = np.arange(n) / n
    x = sum(np.sin(2 * np.pi * (w * t + rng.random())) / np.sqrt(len(waves)) for w in waves)
    return np.exp(deep * x)


def write(path, x):
    """16 bits, mono, looped whole (a cue at 0: the game's loops)"""
    data = (np.clip(x, -1.0, 1.0) * 32767.0).astype("<i2").tobytes()
    fmt = struct.pack("<HHIIHH", 1, 1, RATE, RATE * 2, 2, 16)
    cue = struct.pack("<I", 1) + struct.pack("<II4sIII", 1, 0, b"data", 0, 0, 0)
    body = b"WAVE" + b"fmt " + struct.pack("<I", len(fmt)) + fmt + b"data" + struct.pack("<I", len(data)) + data
    body += b"cue " + struct.pack("<I", len(cue)) + cue
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)
    print("%s: %.1f s, rms %.3f, peak %.3f" % (path, len(x) / RATE, np.sqrt(np.mean(x * x)), np.abs(x).max()))


def level(x, rms):
    x = x * (rms / np.sqrt(np.mean(x * x)))
    return np.tanh(x * 1.1) / 1.1


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    rng = np.random.default_rng(1219)
    n = RATE * 14
    bed = noise(rng, n, band(90, 320)) * swell(rng, n, (2, 3, 5), 0.30)
    bed += 0.30 * noise(rng, n, band(400, 1400)) * swell(rng, n, (3, 4, 7), 0.45)
    write(out + "/wind_bed.wav", level(bed, 0.10))
    n = RATE * 12
    gust = noise(rng, n, band(70, 380)) * swell(rng, n, (3, 7, 11), 0.28)
    gust += 0.65 * noise(rng, n, band(450, 1500)) * swell(rng, n, (5, 9, 14), 0.40)
    gust += 0.30 * noise(rng, n, band(1800, 5200)) * swell(rng, n, (8, 13, 21, 34), 0.50)  # (the needles)
    for centre, waves in ((310, (2, 5)), (465, (3, 7))):  # (a faint howl: narrow bands that come and go)
        gust += 0.16 * noise(rng, n, lambda f, c=centre: np.exp(-(((f - c) / (c * 0.05)) ** 2))) * swell(rng, n, waves, 0.9)
    write(out + "/wind_gust.wav", level(gust, 0.16))


main()
