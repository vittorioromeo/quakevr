#!/usr/bin/env python3
# make_rain_sounds.py -- the rain's sounds (sound/vr/weather/), cut from recordings:
#   rain_light_bed                       light rain all round, outdoors
#   rain_roof_wood, rain_roof_stone      the same from under a roof
#   rain_on_water, _foliage, _stone      what it falls on, near
#   drop1..4                             single drops: stone, wood, water, deeper water
# 44100 Hz (the two roofs 22050: what they have over 11 kHz is 34 and 57 dB down), mono (snd_mem.c refuses stereo
# samples), 16 bit. The rain_* files are loops: a cue point at 0.
#
# Sources, all CC0 1.0: each recording's own page read to say so, 2026-12-19. Freesound's HQ MP3 previews (the
# originals need a login), untouched, as fs_<id>.mp3 in one folder; not in the repository:
#   200273  "Rain light 2 (rural)", jmbphilmes  https://freesound.org/people/jmbphilmes/sounds/200273/
#   414148  "Rain inside a small hut in the forest", felix.blume  https://freesound.org/people/felix.blume/sounds/414148/
#   466241  "Soft rain on a tile roof", richwise  https://freesound.org/people/richwise/sounds/466241/
#   827833  "Rain at Lake at Night - Easing Off", Sassaby  https://freesound.org/people/Sassaby/sounds/827833/
#   667775  "Pluie calme sur feuilles, Nuit, Foret.wav", yaya-dc  https://freesound.org/people/yaya-dc/sounds/667775/
#    81731  "Silencyo_RAIN_NIGHT_Village_Drips_Courtyard.aif", silencyo  https://freesound.org/people/silencyo/sounds/81731/
#   683783  "Water Dripping on Wood (off mic)", Elements-Library  https://freesound.org/people/Elements-Library/sounds/683783/
#   609772  "Water dripping mono clean", xkeril  https://freesound.org/people/xkeril/sounds/609772/
#   442480  "Water dripping under bridge in small town.wav", BonnyOrbit  https://freesound.org/people/BonnyOrbit/sounds/442480/
#
# Each loop: one channel (two spaced microphones added go hollow), rumble cut, the steadiest stretch; its last 2 s laid
# over its start with equal power, so that the end runs on into the start; slow swells evened out and the drops that
# stand out most turned down, so that nothing is known again each time round; then every loop to the same loudness
# (LOOP_LEVEL). Printed for each: the seam beside 200 other places in the loop, and what stands out.
# Needs numpy and ffmpeg (decoding only); the same downloads give the same bytes.
#
# Usage: python make_rain_sounds.py <folder of fs_<id>.mp3> <out folder>

import os
import struct
import subprocess
import sys

import numpy as np

RATE = 44100


def decode(path, channel="L"):
    """One channel of the recording, 44100 Hz, float: one microphone, not both added (two spaced ones cancel: hollow)."""
    pan = {"L": "pan=mono|c0=c0", "R": "pan=mono|c0=c1", "MIX": "pan=mono|c0=0.5*c0+0.5*c1"}[channel]
    cmd = ["ffmpeg", "-v", "error", "-i", path, "-af", pan, "-ar", str(RATE), "-f", "f32le", "-"]
    return np.frombuffer(subprocess.run(cmd, capture_output=True, check=True).stdout, "<f4").astype(np.float64)


def shaped(x, curve):
    """x through a zero-phase filter whose gain at f Hz is curve(f); padded, so that its ends don't wrap round."""
    pad = RATE // 2
    y = np.concatenate([x[pad:0:-1], x, x[-2:-pad - 2:-1]]) if len(x) > pad + 2 else np.concatenate([np.zeros(pad), x, np.zeros(pad)])
    f = np.fft.rfftfreq(len(y), 1 / RATE)
    y = np.fft.irfft(np.fft.rfft(y) * curve(f), len(y))
    return y[pad:pad + len(x)]


def high_pass(hz, steep=6):
    return lambda f: 1 / np.sqrt(1 + (hz / np.maximum(f, 1e-3)) ** steep)


def low_pass(hz, steep=4):
    return lambda f: 1 / np.sqrt(1 + (f / hz) ** steep)


def k_weight(f):
    """ITU-R BS.1770's weighting (how loud it is heard), as a gain at f Hz."""
    z = np.exp(-2j * np.pi * np.minimum(f, 23999.0) / 48000)
    a = (1.53512485958697 - 2.69169618940638 * z + 1.19839281085285 * z ** 2) / (1 - 1.69065929318241 * z + 0.73248077421585 * z ** 2)
    b = (1 - 2 * z + z ** 2) / (1 - 1.99004745483398 * z + 0.99007225036621 * z ** 2)
    return np.abs(a * b)


def loudness(x):
    f = np.fft.rfftfreq(len(x), 1 / RATE)
    y = np.fft.irfft(np.fft.rfft(x) * k_weight(f), len(x))
    return -0.691 + 10 * np.log10(max(np.mean(y * y), 1e-14))


def env_db(x, win, hop, wrap):
    """The level in dB of each `win` samples, every `hop`; wrap: the sound is a loop."""
    y = np.concatenate([x, x[:win]]) if wrap else x
    c = np.concatenate([[0.0], np.cumsum(y * y)])
    at = np.arange(0, len(y) - win, hop)
    return 10 * np.log10((c[at + win] - c[at]) / win + 1e-12)


def smooth_circular(g, n):
    k = np.hanning(n + 2)[1:-1]
    k /= k.sum()
    reps = np.concatenate([g[-n:], g, g[:n]])
    return np.convolve(reps, k, "same")[n:-n]


def evened(x, amount, span=2.5):
    """A loop's slow swells taken back by `amount` (0..1): a swell that comes back every loop is what gives it away."""
    hop = RATE // 20
    n = len(x) // hop
    e = env_db(x, hop, hop, True)[:n]
    k = int(span * 20) | 1
    med = np.median(np.stack([np.roll(e, s) for s in range(-(k // 2), k // 2 + 1)]), axis=0)  # the median: single drops don't count
    g = smooth_circular((np.median(med) - med) * amount, k)
    t = np.arange(len(x)) / hop
    return x * 10 ** (np.interp(t, np.arange(n) + 0.5, g, period=n) / 20)


def tamed(x, over, ratio=0.35, win=0.006):
    """Drops that stand more than `over` dB out of the rain are turned down to `ratio` of what they are over it, so that
    no single one is known again each time round."""
    f = np.fft.rfftfreq(len(x), 1 / RATE)
    heard = np.fft.irfft(np.fft.rfft(x) * k_weight(f), len(x))
    w = int(win * RATE)
    hop = w // 2
    n = len(x) // hop
    e = env_db(heard, w, hop, True)[:n]
    ref = np.median(e) + over
    cut = np.minimum(0, (ref - e) * (1 - ratio))
    cut = np.minimum.reduce([np.roll(cut, s) for s in range(-2, 4)])  # held from just before to just after
    cut = smooth_circular(cut, 5)
    t = np.arange(len(x)) / hop
    return x * 10 ** (np.interp(t, np.arange(n) + 1.0, cut, period=n) / 20)


def looped(x, length, cross):
    """`length` samples whose end runs on into their start: the `cross` samples after them laid over the start (equal power)."""
    t = np.linspace(0, np.pi / 2, cross)
    y = x[:length].copy()
    y[:cross] = x[:cross] * np.sin(t) + x[length:length + cross] * np.cos(t)
    return y


def to_level(x, target, ceiling_db, wrap):
    """To `target` LUFS; peaks over the ceiling are rounded by a short look-ahead gain, not clipped."""
    for _ in range(4):
        x = x * 10 ** ((target - loudness(x)) / 20)
        ceiling = 10 ** (ceiling_db / 20)
        if np.max(np.abs(x)) <= ceiling:
            break
        w = int(0.003 * RATE)
        y = np.concatenate([x[-w:], x, x[:w]]) if wrap else np.concatenate([np.zeros(w), x, np.zeros(w)])
        need = np.minimum(1.0, ceiling / np.maximum(np.abs(y), 1e-9))
        held = np.min(np.lib.stride_tricks.sliding_window_view(np.pad(need, (w, w), constant_values=1.0), 2 * w + 1), axis=1)
        k = np.hanning(w + 2)[1:-1]
        g = np.convolve(held, k / k.sum(), "same")
        x = np.clip((y * g)[w:-w], -ceiling, ceiling)
    return x


def halved(x):
    """A loop at half the rate: the upper half of its spectrum left out (it runs round, so there is no edge)."""
    return np.fft.irfft(np.fft.rfft(x)[:len(x) // 4 + 1], len(x) // 2) / 2


def write_wav(path, x, loop, rate=RATE):
    data = np.clip(np.round(x * 32767.0), -32767, 32767).astype("<i2").tobytes()
    chunks = [b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, rate, rate * 2, 2, 16), b"data" + struct.pack("<I", len(data)) + data]
    if loop:
        # one cue point at the start (snd_mem.c GetWavinfo: where the loop starts; it runs to the end)
        chunks.append(b"cue " + struct.pack("<II", 28, 1) + struct.pack("<II4sIII", 1, 0, b"data", 0, 0, 0))
    body = b"WAVE" + b"".join(chunks)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


BANDS = [(60, 250), (250, 500), (500, 1000), (1000, 2000), (2000, 4000), (4000, 8000), (8000, 16000)]


def bands_db(x):
    s = np.abs(np.fft.rfft(x * np.hanning(len(x)))) ** 2
    f = np.fft.rfftfreq(len(x), 1 / RATE)
    return np.array([10 * np.log10(s[(f >= a) & (f < b)].sum() + 1e-12) for a, b in BANDS])


def seam_report(x):
    """The seam in numbers, over three repeats: the step in level and in spectrum (the worst band) from the 0.4 s before
    the seam to the 0.4 s after it, and the jump from the last sample to the first, each beside what the same measure
    gives at 200 other places in the loop (median and 95 %); and what could be known again: the drop that stands out
    most, how many come within 3 dB of it, and the range of the 1 s levels."""
    n, w = len(x), int(0.4 * RATE)
    y = np.concatenate([x, x, x])

    def step(at):
        a, b = y[at - w:at], y[at:at + w]
        ba, bb = bands_db(a), bands_db(b)
        return abs(10 * np.log10(np.mean(b * b) / np.mean(a * a))), np.max(np.abs(ba - bb))

    others = np.array([step(int(p)) for p in np.linspace(n + w, 2 * n - w, 200)])
    s1, s2 = step(n), step(2 * n)
    d = np.abs(np.diff(x))
    heard = np.fft.irfft(np.fft.rfft(x) * k_weight(np.fft.rfftfreq(n, 1 / RATE)), n)
    e = env_db(heard, int(0.02 * RATE), int(0.01 * RATE), True)
    out = e - np.median(e)
    peaks = out[(out >= np.roll(out, 1)) & (out > np.roll(out, -1))]
    slow = env_db(heard, RATE, RATE // 4, True)
    return dict(level=max(s1[0], s2[0]), level_mid=np.median(others[:, 0]), level_95=np.percentile(others[:, 0], 95),
                band=max(s1[1], s2[1]), band_mid=np.median(others[:, 1]), band_95=np.percentile(others[:, 1], 95),
                jump=abs(x[0] - x[-1]), jump_99=np.percentile(d, 99), stands_out=out.max(), alike=int((peaks > out.max() - 3).sum()),
                slow=slow.max() - slow.min())


# ---------------------------------------------------------------------------------------------------------------------
# the cuts

LOOP_LEVEL = -24.0  # LUFS, every loop the same: the game sets how loud each is
DROP_LEVEL = -22.0  # dBFS, a drop's loudest 50 ms (as the ambient taps, make_drip_sounds.py)
CEILING = -3.0  # dBFS
CROSS = 2.0  # s of crossfade at a loop's seam


def under_stone(f):
    """What a thick stone vault leaves of a rain recording: the top gone, the low patter kept."""
    return low_pass(900, 3)(f) * high_pass(90)(f)


def night_lake(f):
    """That lake's faint far call at 882 Hz taken out."""
    return high_pass(150)(f) * (1 - 0.95 * np.exp(-(((f - 882) / 14) ** 4)))


# clang-format off
# role: [(letter, Freesound id, channel, start s, length s, filter, evened 0..1, tamed over dB, what it is)], the first is the pick
LOOPS = {
    "rain_light_bed": [
        ("a", 200273, "L", 32.1, 18.0, high_pass(120), 0.6, 6.0, "light rain in open country, nothing else around; single drops can be told apart"),
    ],
    "rain_roof_wood": [
        ("a", 414148, "L", 52.3, 16.0, high_pass(90), 0.8, 7.0, "inside a small hut in the forest, drops knocking on it here and there"),
    ],
    "rain_roof_stone": [
        ("a", 466241, "L", 289.0, 16.0, under_stone, 0.9, 7.0, "soft rain on a tile roof, from the loft, dulled as if through thicker stone"),
    ],
    "rain_on_water": [
        ("a", 827833, "L", 75.0, 16.0, night_lake, 0.8, 6.0, "a lake at night, the rain easing off; single drops plop"),
    ],
    "rain_on_foliage": [
        ("a", 667775, "L", 4.9, 16.0, high_pass(150), 0.6, 6.0, "calm rain on leaves, a forest at night"),
    ],
    "rain_on_stone": [
        ("a", 81731, "L", 7.9, 18.0, high_pass(150), 0.8, 8.0, "night rain on a stone pavement in a silent village; clear single splats"),
    ],
}
# drops: (letter, id, channel, peak at s, length s, filter, what it is)
DROPS = {
    "drop1": [
        ("a", 81731, "L", 90.050, 0.30, high_pass(150), "on wet paving: a splat, a little of the yard round it"),
    ],
    "drop2": [
        ("a", 683783, "L", 7.348, 0.22, high_pass(120), "on a board: a soft low knock"),
    ],
    "drop3": [
        ("a", 609772, "L", 8.196, 0.22, high_pass(150), "into water: a small round plink"),
    ],
    "drop4": [
        ("a", 442480, "L", 10.376, 0.45, high_pass(150), "into water under a bridge: its echo is in it"),
    ],
}
# clang-format on


def cut_loop(raw, spec):
    _, sid, ch, start, length, curve, even, tame, _ = spec
    x = decode(os.path.join(raw, "fs_%d.mp3" % sid), ch)
    cross, n, a = int(CROSS * RATE), int(length * RATE), int(start * RATE)
    if a + n + cross > len(x):
        sys.exit("%d: too short for %.1f + %.1f s" % (sid, start, length + CROSS))
    # filtered with a second of the recording on each side, then cut: the filter sees no edge
    lo, hi = max(0, a - RATE), min(len(x), a + n + cross + RATE)
    y = shaped(x[lo:hi], curve)[a - lo:a - lo + n + cross]
    return to_level(tamed(evened(looped(y, n, cross), even), tame), LOOP_LEVEL, CEILING, True)


def cut_drop(raw, spec):
    _, sid, ch, at, length, curve, _ = spec
    x = decode(os.path.join(raw, "fs_%d.mp3" % sid), ch)
    p = int(at * RATE)
    lo = max(0, p - RATE)
    y = shaped(x[lo:p + int((length + 0.5) * RATE)], curve)
    p -= lo
    near = np.abs(y[max(0, p - int(0.02 * RATE)):p + int(0.02 * RATE)])
    first = max(0, p - int(0.02 * RATE)) + int(np.argmax(near > 0.15 * near.max()))  # where it starts
    y = y[max(0, first - int(0.003 * RATE)):][:int(length * RATE)].copy()
    n_in, n_out = int(0.002 * RATE), int(len(y) * 0.6)
    y[:n_in] *= np.linspace(0, 1, n_in)
    y[len(y) - n_out:] *= 0.5 + 0.5 * np.cos(np.linspace(0, np.pi, n_out))
    top = env_db(y, int(0.05 * RATE), RATE // 400, False).max()
    y *= 10 ** ((DROP_LEVEL - top) / 20)
    return y * min(1.0, 10 ** (CEILING / 20) / np.max(np.abs(y)))


HALF_RATE = ("rain_roof_wood", "rain_roof_stone")


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 2:
        sys.exit("usage: make_rain_sounds.py <folder of fs_<id>.mp3> <out folder>")
    raw, out = args
    os.makedirs(out, exist_ok=True)
    for role, specs in LOOPS.items():
        x = cut_loop(raw, specs[0])
        r = seam_report(x)
        half = role in HALF_RATE
        write_wav(os.path.join(out, role + ".wav"), halved(x) if half else x, True, RATE // 2 if half else RATE)
        print("%-16s %5.1f s  %.1f LUFS  seam %.1f dB (elsewhere %.1f, 95 %% %.1f)" % (
            role, len(x) / RATE, loudness(x), r["level"], r["level_mid"], r["level_95"]))
    for role, specs in DROPS.items():
        x = cut_drop(raw, specs[0])
        write_wav(os.path.join(out, role + ".wav"), x, False)
        print("%-16s %5.2f s" % (role, len(x) / RATE))


if __name__ == "__main__":
    main()
