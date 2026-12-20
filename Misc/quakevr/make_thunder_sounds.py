"""make_thunder_sounds.py <out dir>: the thunder (vr_thundersound.cpp), made here: thunder_near1..4 (a hard crack
and a heavy low roll), thunder_mid1..4, thunder_far1..4 (a long dull rumble).

Ours, synthesised, no recording in it. As thunder comes about: the stroke is a crooked channel some kilometres long, every
piece of it bangs at once (an N-shaped wave), and the pieces' bangs arrive one after another, each as late, as weak and as
dull as its way to the ear is long. So the claps fall out of the channel's shape, another for each take. Under them the low
roll; over them rolling claps from 150 to 800 Hz (a laptop's, a TV's and a headset's speakers have little under 150 Hz: there
the thunder is these), for a near one a tearing crack up to some kHz. Then the land's echoes, the air's dulling, a soft limit.

Mono, 16 bit, no loop. near 44100 Hz, mid 22050, far 11025 (what they have above those rates' reach is next to nothing).
The same numbers give the same bytes. Prints each one's levels.
"""
import os
import struct
import sys

import numpy as np

WORK = 44100
SOUND = 340.0  # m/s


def shaped(x, curve):
    """x through a zero-phase filter whose gain at f Hz is curve(f)"""
    n = len(x) + WORK
    f = np.fft.rfftfreq(n, 1.0 / WORK)
    return np.fft.irfft(np.fft.rfft(x, n) * curve(f), n)[: len(x)]


def low(hz, steep):
    return lambda f: 1.0 / np.sqrt(1.0 + (f / hz) ** steep)


def high(hz, steep):
    return lambda f: 1.0 / np.sqrt(1.0 + (hz / np.maximum(f, 1e-3)) ** steep)


def channel(rng, length, piece, crook):
    """a crooked way down from the cloud: the middles and the directions of its pieces (metres)"""
    n = int(length / piece)
    way = np.array([0.0, 0.0, 1.0])
    at = np.zeros(3)
    mids, ways = [], []
    lean = rng.normal(0, 0.35, 3) * [1, 1, 0]
    big = np.zeros(3)
    for i in range(n):
        if i % 12 == 0:
            big = rng.normal(0, 0.55, 3)  # (the large bends: they make the claps)
        way = np.array([0, 0, 0.8]) + lean + big + rng.normal(0, crook, 3)
        way /= np.linalg.norm(way)
        mids.append(at + way * piece / 2)
        ways.append(way)
        at = at + way * piece
        at[2] = max(at[2], 5.0)
    return np.array(mids), np.array(ways)


def stroke(rng, distance, seconds, length, dull):
    """the bangs of one stroke heard `distance` metres away"""
    piece = 6.0
    out = np.zeros(int(seconds * WORK))
    parts = [(channel(rng, length, piece, 0.55), np.zeros(3), 1.0)]
    for _ in range(rng.integers(3, 6)):  # the branches: weaker
        (mids, ways), _, _ = parts[0]
        root = mids[rng.integers(len(mids) // 6, len(mids))]
        parts.append((channel(rng, length * rng.uniform(0.1, 0.35), piece, 0.6), root, rng.uniform(0.25, 0.5)))
    ear = np.array([distance, 0.0, 0.0])
    first = None
    arrivals = []
    for (mids, ways), root, strong in parts:
        to = ear - (mids + root)
        r = np.linalg.norm(to, axis=1)
        side = np.abs(np.sum(ways * to, axis=1)) / r  # 0: seen from the side, the loudest
        amp = strong * np.exp(-((side / 0.42) ** 2)) * (distance / r) + 0.04 * strong * (distance / r)
        arrivals.append((r, amp * rng.uniform(0.5, 1.5, len(r))))
        first = r.min() if first is None else min(first, r.min())
    for r, amp in arrivals:
        for ri, ai in zip(r, amp):
            t = (ri - first) / SOUND + 0.004
            width = 0.0016 * (ri / 100.0) ** 0.25 * rng.uniform(0.7, 2.6)  # s: an N wave, longer from farther
            a, b = int(t * WORK), max(4, int(width * WORK))
            if a + b < len(out):
                out[a : a + b] += ai * np.linspace(1.0, -1.0, b)
    return shaped(out, low(dull, 2.0))


def land(rng, seconds, after, dull):
    """the land's and the clouds' echoes: thin noise dying away, duller the later"""
    n = int(seconds * WORK)
    t = np.arange(n) / WORK
    x = rng.normal(0, 1, n) * (rng.random(n) < 0.02)
    x *= np.exp(-t / after) * np.clip(t / 0.08, 0, 1)
    early = shaped(x, low(dull, 3.0))
    late = shaped(x, low(dull * 0.3, 3.0))
    k = np.clip(t / (after * 1.2), 0, 1)
    y = early * (1 - k) + late * k
    for _ in range(7):  # (hillsides: single returns)
        y[rng.integers(int(0.25 * WORK), n // 2)] += rng.normal(0, 0.25) * np.sqrt(np.sum(y * y)) * 0.6
    return y / np.sqrt(np.sum(y * y))


def convolve(x, h):
    n = len(x) + len(h)
    return np.fft.irfft(np.fft.rfft(x, n) * np.fft.rfft(h, n), n)[: len(x)]


def roll(rng, seconds, centre, lumps, start, fade):
    """the heavy low roll: noise round `centre` Hz that swells and sinks unevenly, dying away"""
    n = int(seconds * WORK)
    t = np.arange(n) / WORK
    x = shaped(rng.normal(0, 1, n), lambda f: (f / centre) ** 1.5 / (1.0 + (f / centre) ** 4.0))
    env = np.zeros(n)
    at = start
    while at < seconds * 0.85:
        up, down = rng.uniform(0.04, 0.22), rng.uniform(0.35, 1.1)
        strong = rng.uniform(0.35, 1.0) * np.exp(-(at - start) / fade)
        d = t - at
        env = np.maximum(env, strong * np.where(d < 0, np.exp(-((d / up) ** 2)), np.exp(-np.maximum(d, 0) / down)))
        at += rng.exponential(1.0 / lumps) + 0.12
    return x / np.sqrt(np.mean(x * x)) * env


def crack(rng, seconds):
    """the near stroke's tearing at its bang and in two or three claps after it: sharp snaps, thick at once, thinning out, over
    a ripping hiss up to some kHz"""
    n = int(seconds * WORK)
    out = np.zeros(n)
    starts = [(0.0, 1.0)]
    for _ in range(rng.integers(2, 4)):
        starts.append((starts[-1][0] + rng.uniform(0.22, 0.6), rng.uniform(0.3, 0.6)))
    for start, strong in starts:
        t = 0.0
        while t < 0.5:
            a = int((start + t) * WORK)
            b = int(rng.uniform(0.00012, 0.0011) * WORK)
            out[a : a + b] += strong * rng.uniform(0.3, 1.0) * np.exp(-t / 0.15) * rng.choice([-1, 1]) * np.linspace(1, -1, b)
            t += rng.exponential(0.0006 + t * 0.012)
    return shaped(out, lambda f: high(500.0, 2.0)(f) * low(5200.0, 4.0)(f))


def claps(rng, seconds, lo, hi, often, start, fade, sharp):
    """the body every speaker has: noise from `lo` to `hi` Hz in uneven claps that run into each other, each rolling"""
    n = int(seconds * WORK)
    t = np.arange(n) / WORK
    x = shaped(rng.normal(0, 1, n), lambda f: high(lo, 4.0)(f) * low(hi, 4.0)(f) / np.maximum(f, 30.0) ** 0.5)
    rough = shaped(rng.normal(0, 1, n), lambda f: high(5.0, 4.0)(f) * low(22.0, 4.0)(f))
    rough = np.clip(1.0 + 0.55 * rough / np.sqrt(np.mean(rough * rough)), 0.1, 2.6)
    env = np.zeros(n)
    at, strong = start, 1.0
    while at < seconds * 0.85:
        up, down = sharp * rng.uniform(0.6, 1.8), rng.uniform(0.14, 0.55)
        d = t - at
        env = np.maximum(env, strong * np.where(d < 0, np.exp(-((d / up) ** 2)), np.exp(-np.maximum(d, 0) / down)))
        at += rng.exponential(1.0 / often) + 0.09
        strong = rng.uniform(0.3, 1.0) * np.exp(-(at - start) / fade)
    return x / np.sqrt(np.mean(x * x)) * env * rough


def loudest(x):
    """the loudest 0.4 s (rms)"""
    win = int(0.4 * WORK)
    total = np.concatenate([[0.0], np.cumsum(x * x)])
    return np.sqrt((total[win:] - total[:-win]).max() / win)


def mix(*parts):
    """(how loud, sound) by how loud each one's loudest 0.4 s is, not by its peak"""
    return sum(much * x / loudest(x) for much, x in parts)


def finish(x, seconds, rms_top, peak):
    """the fade at the end, the loudest 0.4 s at rms_top through a soft limit, never over `peak`"""
    n = int(seconds * WORK)
    x = shaped(x[:n], high(24.0, 4.0))
    t = np.arange(n) / WORK
    x *= np.clip((seconds - t) / (seconds * 0.3), 0, 1) ** 1.5
    win = int(0.4 * WORK)
    least, most = 0.0, 200.0 / np.abs(x).max()
    for _ in range(40):  # (once through the limit, at the gain that gets there: the crack stays over the roll)
        gain = (least + most) / 2
        y = np.tanh(x * gain / peak) * peak
        total = np.concatenate([[0.0], np.cumsum(y * y)])
        if np.sqrt((total[win:] - total[:-win]).max() / win) < rms_top:
            least = gain
        else:
            most = gain
    y[: int(0.001 * WORK)] *= np.linspace(0, 1, int(0.001 * WORK))
    return y


def near(rng):
    s = 6.5
    d = rng.uniform(140, 260)
    bangs = stroke(rng, d, s, 2600, 9000)
    t = np.arange(int(s * WORK)) / WORK
    boom = np.sin(2 * np.pi * (46 * t + 34 * 0.16 * (1 - np.exp(-t / 0.16)))) * np.exp(-t / 0.42) * np.clip(t / 0.006, 0, 1)
    x = mix((0.5, bangs), (0.3, convolve(bangs, land(rng, 4.0, 0.9, 900))), (0.55, boom), (0.45, roll(rng, s, 62, 1.9, 0.12, 2.3)),
            (0.95, claps(rng, s, 170, 800, 2.6, 0.012, 1.5, 0.008)), (0.6, crack(rng, s)))
    return finish(x, s, 0.36, 0.9)


def mid(rng):
    s = 8.0
    bangs = stroke(rng, rng.uniform(900, 1500), s, 3600, 900)
    x = mix((0.45, bangs), (0.35, convolve(bangs, land(rng, 5.0, 1.4, 600))), (0.6, roll(rng, s, 56, 1.5, 0.15, 3.0)),
            (0.8, claps(rng, s, 160, 620, 2.0, 0.08, 2.2, 0.03)))
    return finish(x, s, 0.32, 0.88)


def far(rng):
    s = 11.0
    bangs = stroke(rng, rng.uniform(3500, 5500), s, 5200, 210)
    x = mix((0.35, bangs), (0.4, convolve(bangs, land(rng, 6.0, 2.2, 260))), (0.6, roll(rng, s, 50, 1.0, 0.7, 4.5)),
            (0.6, claps(rng, s, 140, 380, 1.1, 0.8, 3.6, 0.14)))
    t = np.arange(len(x)) / WORK
    return finish(x * np.clip(t / 0.6, 0, 1) ** 1.2, s, 0.27, 0.85)


KINDS = (("near", near, 1), ("mid", mid, 2), ("far", far, 4))


def write(path, x, rate):
    data = np.round(np.clip(x, -1.0, 1.0) * 32767.0).astype("<i2").tobytes()
    fmt = struct.pack("<HHIIHH", 1, 1, rate, rate * 2, 2, 16)
    body = b"WAVE" + b"fmt " + struct.pack("<I", len(fmt)) + fmt + b"data" + struct.pack("<I", len(data)) + data
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def share(x, rate, lo, hi):
    p = np.abs(np.fft.rfft(x)) ** 2
    f = np.fft.rfftfreq(len(x), 1.0 / rate)
    return p[(f >= lo) & (f < hi)].sum() / p.sum()


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    for k, (kind, make, down) in enumerate(KINDS):
        for i in range(4):
            x = make(np.random.default_rng(122000 + 100 * k + i))
            rate = WORK // down
            if down > 1:
                x = shaped(x, lambda f, e=rate * 0.46: np.where(f < e * 0.9, 1.0, np.clip((e - f) / (e * 0.1), 0, 1)))[::down]
            name = "thunder_%s%d" % (kind, i + 1)
            write("%s/%s.wav" % (out, name), x, rate)
            win = int(0.4 * rate)
            total = np.concatenate([[0.0], np.cumsum(x * x)])
            top = np.sqrt((total[win:] - total[:-win]).max() / win)
            print("%s: %.1f s, %d Hz, peak %.3f, loudest 0.4 s %.3f; energy under 150 Hz %.0f%%, 150-400 %.0f%%, 400-1000 %.0f%%, "
                  "over 1000 %.1f%%" % (name, len(x) / rate, rate, np.abs(x).max(), top, 100 * share(x, rate, 0, 150),
                                        100 * share(x, rate, 150, 400), 100 * share(x, rate, 400, 1000),
                                        100 * share(x, rate, 1000, 22050)))


main()
