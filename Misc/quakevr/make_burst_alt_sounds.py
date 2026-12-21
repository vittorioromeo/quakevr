#!/usr/bin/env python3
# make_burst_alt_sounds.py -- candidates for the burst rifle's rounds (vr/burst1..3.wav) from a shot recorded at the
# shooter's side (burstsound, ROUND28; today's, make_burst_sounds.py, are an AK-47 heard downrange):
#
#   source:  Snake's Authentic Gun Sounds (SnakeF8), https://f8studios.itch.io/snakes-authentic-gun-sounds
#            "Isolated/7.62x39/WAV/762x39 Single Isolated WAV.wav" (44.1 kHz 16-bit, both channels the same, 1.0 s)
#            and, for the clack, "Reloads, Cycling & More/WAV/AK Rack WAV.wav". Terms on the page: "All sounds can be
#            used commercially, and credit is not needed"; the author calls the packs public domain. No licence file
#            in the download.
#
# The take, checked (scratch/bs_inspect*.py): not clipped (peak -4.2 dBFS, no flat tops, no full-scale samples), no
# DC; thin at the bottom as a USB mic is: 7% under 200 Hz (43% at 200-800 Hz; id's shotgun blast 78% under 200 Hz).
# The repair, for all: mono, high-passed at 30 Hz, a low shelf +5 dB under 160 Hz (the gunfire layers' thump,
# vr_gunsfx.cpp, adds the rest in the game).
#
# Each candidate: three rounds, a little apart in pitch and tail, 22050 Hz mono 16-bit, leveled as today's: a burst
# of them (0.1 s apart) as loud over its loudest 0.3 s as Quake's shotgun blast (-8.0 dBFS), the peaks under -1 dBFS
# by the same soft knee.
#   plain   the shot as it is (repaired), 0.45 s; speeds 1.0, 0.97, 1.03
#   dry     the first 0.12 s and a quick fade: the room left to our tail layer (shipped as burst1..3.wav, 2026-12-21)
#   body    more low end: a +9 dB shelf under 180 Hz and a short kick (90 -> 50 Hz, 60 ms) under the blast
#   snappy  ~10% higher and 0.25 s, the presence (2-5 kHz) up 3 dB: lighter, SMG-like
#   clack   plain with the AK's bolt slamming home (from the rack) 55 ms after the blast, 12 dB down
# Usage: python Misc/quakevr/make_burst_alt_sounds.py <folder with the two files> <out folder>
# Writes <out>/<candidate>/burst1..3.wav and prints each one's levels.

import os
import struct
import sys
import wave

import numpy as np

RATE = 22050
BURST_300MS_DB = -8.0
GAP = 0.1
SHOT = "762x39 Single Isolated WAV.wav"
RACK = "AK Rack WAV.wav"


def read(path):
    w = wave.open(path)
    n, ch, rate = w.getnframes(), w.getnchannels(), w.getframerate()
    assert w.getsampwidth() == 2, path
    x = np.frombuffer(w.readframes(n), "<i2").astype(np.float64).reshape(-1, ch).mean(axis=1) / 32768
    return resample(x, rate / RATE)


def resample(x, speed):
    """x played `speed` times as fast (FFT; the top tenth tapered)."""
    n = len(x)
    m = int(round(n / speed))
    X = np.fft.rfft(x)
    Y = np.zeros(m // 2 + 1, dtype=complex)
    k = min(len(X), len(Y))
    Y[:k] = X[:k]
    f = np.arange(len(Y)) / max(1, len(Y) - 1)
    Y *= np.where(f < 0.9, 1.0, 0.5 + 0.5 * np.cos(np.pi * np.clip((f - 0.9) / 0.1, 0, 1)))
    return np.fft.irfft(Y, m) * (m / n)


def lp(x, hz):
    a = 1 - np.exp(-2 * np.pi * hz / RATE)
    y = np.empty_like(x)
    s = 0.0
    for i, v in enumerate(x):
        s += a * (v - s)
        y[i] = s
    return y


def shelf(x, hz, db):
    return x + (10 ** (db / 20) - 1) * lp(x, hz)


def onset(x):
    return int(np.argmax(np.abs(x) > np.max(np.abs(x)) * 0.3))


def trim(x, length, fade, pre=0.002):
    o = max(0, onset(x) - int(pre * RATE))
    y = np.zeros(int(length * RATE))
    s = x[o:o + len(y)]
    y[:len(s)] = s
    f = int(fade * RATE)
    y[-f:] *= 0.5 + 0.5 * np.cos(np.linspace(0, np.pi, f))
    i = int(0.001 * RATE)
    y[:i] *= np.linspace(0, 1, i, endpoint=False)
    return y


def kick(n, f0, f1, tau):
    t = np.arange(n) / RATE
    f = f1 + (f0 - f1) * np.exp(-t / 0.02)
    return np.sin(2 * np.pi * np.cumsum(f) / RATE) * np.exp(-t / tau) * np.minimum(1, t / 0.001)


def soft_limit(y, ceiling=0.89):
    knee = 0.7 * ceiling
    s, m = np.sign(y), np.abs(y).copy()
    over = m > knee
    m[over] = knee + (ceiling - knee) * np.tanh((m[over] - knee) / (ceiling - knee))
    return s * m


def loudest_db(y, seconds):
    w = int(seconds * RATE)
    c = np.concatenate([[0], np.cumsum(y * y)])
    return 10 * np.log10(np.max((c[w:] - c[:-w]) / w) + 1e-20)


def burst(rounds):
    g = int(GAP * RATE)
    out = np.zeros(g * (len(rounds) - 1) + max(len(y) for y in rounds))
    for k, y in enumerate(rounds):
        out[k * g:k * g + len(y)] += y
    return out


def bolt_home(rack):
    """The rack's loudest 50 ms (the bolt slamming home), from 2 ms before its peak."""
    k = int(0.01 * RATE)
    env = np.convolve(rack * rack, np.ones(k), "same")
    i = max(0, int(np.argmax(env)) - k // 2 - int(0.002 * RATE))
    y = rack[i:i + int(0.05 * RATE)].copy()
    y[-int(0.015 * RATE):] *= np.linspace(1, 0, int(0.015 * RATE))
    return y / np.max(np.abs(y))


SPEEDS = (1.0, 0.97, 1.03)


def candidates(shot, rack):
    base = shelf(shot - lp(shot, 30), 160, 5)
    peak = np.max(np.abs(base))
    out = {}
    out["plain"] = [trim(resample(base, s), 0.45 - 0.05 * (k == 1) + 0.05 * (k == 2), 0.2) for k, s in enumerate(SPEEDS)]
    out["dry"] = [trim(resample(base, s), 0.12 + 0.01 * k, 0.05) for k, s in enumerate(SPEEDS)]
    body = []
    for k, s in enumerate(SPEEDS):
        y = trim(shelf(resample(base, s), 180, 9), 0.45, 0.2)
        o = int(0.002 * RATE)
        y[o:] += kick(len(y) - o, 90 * s, 50 * s, 0.06) * peak * 0.6
        body.append(y)
    out["body"] = body
    snappy = []
    for k, s in enumerate((1.1, 1.07, 1.13)):
        y = resample(base, s)
        y = y + 0.41 * (lp(y, 5000) - lp(y, 2000))  # +3 dB at 2-5 kHz
        snappy.append(trim(y, 0.25 + 0.02 * k, 0.12))
    out["snappy"] = snappy
    home = bolt_home(rack)
    clack = []
    for k, y in enumerate(out["plain"]):
        y = y.copy()
        i = int((0.055 + 0.004 * k) * RATE)
        y[i:i + len(home)] += home * peak * 10 ** (-12 / 20)
        clack.append(y)
    out["clack"] = clack
    return out


def write(path, y):
    pcm = np.clip(np.round(y * 32767), -32768, 32767).astype("<i2").tobytes()
    body = b"WAVE" + b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16) + b"data" + struct.pack("<I", len(pcm)) + pcm
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def bass(y):
    s = np.abs(np.fft.rfft(y)) ** 2
    f = np.fft.rfftfreq(len(y), 1 / RATE)
    return s[f < 200].sum() / s.sum()


def level(ys):
    g = 1.0
    for _ in range(30):
        g *= 10 ** ((BURST_300MS_DB - loudest_db(burst([soft_limit(y * g) for y in ys]), 0.3)) / 20)
    return g, [soft_limit(y * g) for y in ys]


def main():
    src, out = sys.argv[1], sys.argv[2]
    shot, rack = read(os.path.join(src, SHOT)), read(os.path.join(src, RACK))
    for name, ys in candidates(shot, rack).items():
        g, ys = level(ys)
        os.makedirs(os.path.join(out, name), exist_ok=True)
        for k, y in enumerate(ys, 1):
            write(os.path.join(out, name, f"burst{k}.wav"), y)
        print(f"{name}: gain {20 * np.log10(g):+.1f} dB, under 200 Hz {np.mean([bass(y) for y in ys]) * 100:.0f}%, "
              f"loudest 50 ms {np.mean([loudest_db(y, 0.05) for y in ys]):.1f} dBFS, lengths "
              + " ".join(f"{len(y) / RATE:.2f}" for y in ys))


if __name__ == "__main__":
    main()
