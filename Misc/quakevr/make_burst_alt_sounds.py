#!/usr/bin/env python3
# make_burst_alt_sounds.py -- candidates for the burst rifle's rounds (vr/burst1..3.wav; make_burst_sounds.py made
# today's from an AK-47 recorded downrange: a crack and a thin blast, little under 200 Hz), with more low end and
# body, still a rifle (burstsound, ROUND28). Each candidate three rounds, distinct, 22050 Hz mono 16-bit, leveled as
# today's: a burst of them (0.1 s apart) as loud over its loudest 0.3 s as Quake's shotgun blast (-8.0 dBFS), the
# peaks under -1 dBFS by the same soft knee.
#   near    today's rounds heard from the shooter's side: the crack 6 dB down, the blast's low end up (a shelf +10 dB
#           under 220 Hz), a touch of saturation
#   synth   synthesised: a short crack, a mid "bark" of band-passed noise, a falling-sine body (110 -> 50 Hz) and a
#           little room; three seeds a semitone or so apart
#   punch   today's rounds with a low shelf (+6 dB) through a fast compressor (4:1, 2 ms attack, 60 ms release)
#           and a short kick (a sine falling 120 -> 60 Hz, 50 ms) under the crack: the body held up after it
#   heavy   today's rounds 25% slower (lower, longer: a bigger rifle), a low shelf (+9 dB under 250 Hz) and a
#           slower kick (90 -> 45 Hz, 80 ms)
#   idmix   today's crack over id's shotgun blast (weapons/guncock.wav) sped up 1.3x and darkened (A/B only: id's
#           sound may not be copied into ours; shipped, it would be a run-time layer, vr_sndlayer.cpp)
# Usage: python Misc/quakevr/make_burst_alt_sounds.py <out folder> [id1 pak0.pak]
# Writes <out>/<candidate>/burst1..3.wav and prints each one's levels.

import os
import struct
import sys
import wave

import numpy as np

RATE = 22050
HERE = os.path.dirname(os.path.abspath(__file__))
SND = os.path.join(HERE, "..", "..", "quakevr", "sound", "vr")
BURST_300MS_DB = -8.0
GAP = 0.1


def read(raw_or_path):
    w = wave.open(raw_or_path)
    n, ch, sw, rate = w.getnframes(), w.getnchannels(), w.getsampwidth(), w.getframerate()
    b = w.readframes(n)
    x = (np.frombuffer(b, np.uint8).astype(np.float64) - 128) / 128 if sw == 1 else np.frombuffer(b, "<i2") / 32768.0
    x = x.reshape(-1, ch)[:, 0] if ch > 1 else x
    if rate != RATE:
        x = resample(x, rate / RATE)
    return x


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


def one_pole_lp(x, hz):
    a = 1 - np.exp(-2 * np.pi * hz / RATE)
    y = np.empty_like(x)
    s = 0.0
    for i, v in enumerate(x):
        s += a * (v - s)
        y[i] = s
    return y


def shelf(x, hz, db):
    return x + (10 ** (db / 20) - 1) * one_pole_lp(x, hz)


def band(x, lo, hi):
    return one_pole_lp(x, hi) - one_pole_lp(x, lo)


def compress(x, ratio=4.0, attack=0.002, release=0.06, threshold_db=-24.0):
    env, out = 0.0, np.empty_like(x)
    aa, ar = np.exp(-1 / (RATE * attack)), np.exp(-1 / (RATE * release))
    th = 10 ** (threshold_db / 20)
    for i, v in enumerate(x):
        m = abs(v)
        env = aa * env + (1 - aa) * m if m > env else ar * env + (1 - ar) * m
        g = 1.0 if env <= th else (th * (env / th) ** (1 / ratio)) / env
        out[i] = v * g
    return out


def fade(y, out_s=0.12):
    i, o = int(0.001 * RATE), int(out_s * RATE)
    y = y.copy()
    y[:i] *= np.linspace(0, 1, i, endpoint=False)
    y[len(y) - o:] *= 0.5 + 0.5 * np.cos(np.linspace(0, np.pi, o))
    return y


def soft_limit(y, ceiling=0.89):
    knee = 0.7 * ceiling
    s, m = np.sign(y), np.abs(y).copy()
    over = m > knee
    m[over] = knee + (ceiling - knee) * np.tanh((m[over] - knee) / (ceiling - knee))
    return s * m


def loudest_db(y, seconds):
    w = int(seconds * RATE)
    c = np.concatenate([[0], np.cumsum(y * y)])
    return 10 * np.log10(np.max((c[w:] - c[:-w]) / w) + 1e-20) if len(y) > w else 10 * np.log10(np.mean(y * y) + 1e-20)


def burst(rounds):
    g = int(GAP * RATE)
    out = np.zeros(g * (len(rounds) - 1) + max(len(y) for y in rounds))
    for k, y in enumerate(rounds):
        out[k * g:k * g + len(y)] += y
    return out


def onset(x):
    return int(np.argmax(np.abs(x) > np.max(np.abs(x)) * 0.2))


def near(x):
    o = onset(x)
    env = np.ones(len(x))
    a, b = o, o + int(0.015 * RATE)
    env[a:b] = 10 ** (-6 / 20)
    env[b:b + int(0.005 * RATE)] = np.linspace(10 ** (-6 / 20), 1, len(env[b:b + int(0.005 * RATE)]))
    y = shelf(x * env, 220, 10)
    return np.tanh(y * 1.6) / 1.6


def synth(seed, pitch):
    rnd = np.random.default_rng(seed)
    n = int(0.5 * RATE)
    t = np.arange(n) / RATE
    noise = rnd.uniform(-1, 1, n)
    crack = (noise - one_pole_lp(noise, 3000)) * np.exp(-t / 0.004) * 1.2
    bark = band(noise, 400 * pitch, 2200 * pitch) * np.exp(-t / 0.035) * 3.0
    f = (50 + 60 * np.exp(-t / 0.025)) * pitch
    body = np.sin(2 * np.pi * np.cumsum(f) / RATE) * np.exp(-t / 0.07) * np.minimum(1, t / 0.002) * 0.9
    room = one_pole_lp(rnd.uniform(-1, 1, n), 1200) * np.exp(-t / 0.12) * np.minimum(1, t / 0.02) * 0.6
    return np.tanh((crack + bark + body + room) * 1.4)


def kick(n, f0, f1, tau):
    t = np.arange(n) / RATE
    f = f1 + (f0 - f1) * np.exp(-t / 0.02)
    return np.sin(2 * np.pi * np.cumsum(f) / RATE) * np.exp(-t / tau) * np.minimum(1, t / 0.001)


def punch(x):
    y = compress(shelf(x, 200, 6))
    o = onset(y)
    k = kick(len(y) - o, 120, 60, 0.05)
    y[o:] += k * np.max(np.abs(y)) * 0.5
    return y


def heavy(x):
    y = shelf(resample(x, 0.75)[: int(0.6 * RATE)], 250, 9)
    o = onset(y)
    y[o:] += kick(len(y) - o, 90, 45, 0.08) * np.max(np.abs(y)) * 0.5
    return y


def pak_sound(pak, name):
    import io
    data = open(pak, "rb").read()
    ofs, ln = struct.unpack_from("<4xii", data, 0)
    for i in range(ln // 64):
        nm, fo, fl = struct.unpack_from("<56sii", data, ofs + i * 64)
        if nm.split(b"\0")[0].decode() == name:
            return read(io.BytesIO(data[fo:fo + fl]))
    raise SystemExit(f"{name} not in {pak}")


def idmix(x, blast):
    o = onset(x)
    b = one_pole_lp(resample(blast, 1.3), 1500)
    b = b[onset(b):][: len(x) - o] * np.exp(-np.arange(len(x) - o) / RATE / 0.12)
    y = x.copy()
    y[o:o + len(b)] += b * 1.2
    return y


def write(path, y):
    pcm = np.clip(np.round(y * 32767), -32768, 32767).astype("<i2").tobytes()
    body = b"WAVE" + b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16) + b"data" + struct.pack("<I", len(pcm)) + pcm
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def bass(y):
    s = np.abs(np.fft.rfft(y)) ** 2
    f = np.fft.rfftfreq(len(y), 1 / RATE)
    return s[f < 200].sum() / s.sum()


def main():
    out = sys.argv[1]
    pak = sys.argv[2] if len(sys.argv) > 2 else None
    now = [read(os.path.join(SND, f"burst{k}.wav")) for k in (1, 2, 3)]
    sets = {
        "near": [near(x) for x in now],
        "synth": [synth(s, p) for s, p in ((11, 1.0), (23, 0.94), (37, 1.06))],
        "punch": [punch(x) for x in now],
        "heavy": [heavy(x) for x in now],
    }
    if pak:
        blast = pak_sound(pak, "sound/weapons/guncock.wav")
        sets["idmix"] = [idmix(x, blast) for x in now]
    for name, ys in sets.items():
        ys = [fade(y) for y in ys]
        g = 1.0
        for _ in range(30):
            g *= 10 ** ((BURST_300MS_DB - loudest_db(burst([soft_limit(y * g) for y in ys]), 0.3)) / 20)
        ys = [soft_limit(y * g) for y in ys]
        os.makedirs(os.path.join(out, name), exist_ok=True)
        for k, y in enumerate(ys, 1):
            write(os.path.join(out, name, f"burst{k}.wav"), y)
        print(f"{name}: gain {20 * np.log10(g):+.1f} dB, under 200 Hz {np.mean([bass(y) for y in ys]) * 100:.0f}%, "
              f"loudest 50 ms {np.mean([loudest_db(y, 0.05) for y in ys]):.1f} dBFS, lengths "
              + " ".join(f"{len(y) / RATE:.2f}" for y in ys))
    print(f"now: under 200 Hz {np.mean([bass(y) for y in now]) * 100:.0f}%, loudest 50 ms "
          f"{np.mean([loudest_db(y, 0.05) for y in now]):.1f} dBFS")


if __name__ == "__main__":
    main()
