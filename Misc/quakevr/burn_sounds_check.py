#!/usr/bin/env python3
# burn_sounds_check.py -- the burning sounds (make_burn_sounds.py) measured: do their cracks sound like water drops?
# (torchrope t1, his words 2026-12-12: a torch lying on grass "sounds more like water dripping": the first loop's ticks
# each rang at one pitch.) In numbers: a drop's "plip" is ONE decaying tone of 1-5 kHz ringing for several cycles; a
# fire's crack is a click: all frequencies at once, gone in a millisecond or two, among many others. For every pop over
# 700 Hz: the share of its energy within a third of an octave of its strongest frequency, and how alike its wave is
# three periods on. Fails on any drop-like pop, on tonal pops, on a loop level away from what vr_burnfx_sound was set by.
#
# Usage: python Misc/quakevr/burn_sounds_check.py [--pak <id1/pak0.pak>] [wav ...]
#   default: quakevr/sound/vr/burn_loop.wav and burn_catch.wav. --pak: id's ambience/fire1.wav (a wall torch's own
#   crackle) measured beside them, read out of the pak in memory (nothing written). Ends "burn_sounds_check: N passed,
#   M failed". Needs numpy.
import math
import os
import struct
import sys

import numpy as np


def parse_wav(b):
    assert b[:4] == b"RIFF" and b[8:12] == b"WAVE"
    i = 12
    fmt = None
    data = None
    while i + 8 <= len(b):
        cid = b[i:i + 4]
        n = struct.unpack("<I", b[i + 4:i + 8])[0]
        body = b[i + 8:i + 8 + n]
        if cid == b"fmt ":
            fmt = struct.unpack("<HHIIHH", body[:16])
        elif cid == b"data":
            data = body
        i += 8 + n + (n & 1)
    _, ch, rate, _, _, bits = fmt
    if bits == 8:
        x = (np.frombuffer(data, dtype=np.uint8).astype(np.float64) - 128.0) / 128.0
    else:
        x = np.frombuffer(data, dtype="<i2").astype(np.float64) / 32768.0
    if ch > 1:
        x = x.reshape(-1, ch).mean(axis=1)
    return rate, x


def from_pak(pak, name):
    with open(pak, "rb") as f:
        magic, off, size = struct.unpack("<4sII", f.read(12))
        f.seek(off)
        d = f.read(size)
        for k in range(size // 64):
            nm, o, n = struct.unpack("<56sII", d[k * 64:k * 64 + 64])
            if nm.split(b"\0")[0].decode() == name:
                f.seek(o)
                return f.read(n)
    raise SystemExit("not in the pak: " + name)


def highpass(x, rate, hz):
    X = np.fft.rfft(x)
    f = np.fft.rfftfreq(len(x), 1.0 / rate)
    X *= 1.0 / (1.0 + (hz / np.maximum(f, 1.0)) ** 6)
    return np.fft.irfft(X, len(x))


def measure(label, rate, x):
    n = len(x)
    secs = n / rate
    rms = math.sqrt(np.mean(x * x))
    peak = np.max(np.abs(x))
    X = np.abs(np.fft.rfft(x * np.hanning(n))) ** 2
    f = np.fft.rfftfreq(n, 1.0 / rate)
    tot = X.sum()
    cen = (X * f).sum() / tot
    bands = [(0, 300), (300, 1000), (1000, 2000), (2000, 4000), (4000, 12000)]
    share = ["%d-%d: %4.1f%%" % (lo, hi, 100 * X[(f >= lo) & (f < hi)].sum() / tot) for lo, hi in bands]
    print("%s: %.2f s at %d Hz, peak %.1f dBFS, RMS %.1f dBFS, crest %.1f dB" %
          (label, secs, rate, 20 * math.log10(peak), 20 * math.log10(rms), 20 * math.log10(peak / rms)))
    print("   spectrum: centroid %.0f Hz; %s" % (cen, ", ".join(share)))
    # the pops: onsets of the sound over 700 Hz (under it is the fire's rumble), 1 ms hops, 3x the 30 ms before
    h = highpass(x, rate, 700.0)
    hop = max(1, int(rate * 0.001))
    env = np.sqrt(np.array([np.mean(h[i:i + hop] ** 2) for i in range(0, n - hop, hop)]) + 1e-14)
    floor = np.percentile(env, 20)
    on = []
    for i in range(30, len(env) - 30):
        base = np.median(env[i - 30:i])
        if env[i] > base * 3.0 and env[i] > floor * 4.0 and (not on or i - on[-1] > 4):
            on.append(i)
    pops = []
    for i in on:
        j = i + int(np.argmax(env[i:i + 4]))
        top = env[j]
        k = j
        while k < len(env) - 1 and k - j < 40 and env[k] > top * 0.1:  # its ring: down 20 dB
            k += 1
        ring_ms = (k - j) * hop * 1000.0 / rate
        w = int(rate * 0.008)
        s = h[i * hop:i * hop + w]
        if len(s) < w:
            continue
        S = np.abs(np.fft.rfft(s * np.hanning(w), 2048)) ** 2
        ff = np.fft.rfftfreq(2048, 1.0 / rate)
        # the share of its energy within a third of an octave round its strongest frequency
        kmax = int(np.argmax(S))
        f0 = max(ff[kmax], 1.0)
        band = (ff > f0 / 1.122) & (ff < f0 * 1.122)
        # does it ring? the same wave again three periods later (1: a pure tone; 0: a click or noise)
        lag = int(round(3.0 * rate / f0))
        r3 = 0.0
        if 0 < lag < w // 2:
            r3 = float(np.dot(s[:-lag], s[lag:]) / max(np.dot(s, s), 1e-20))
        pops.append((top, S[band].sum() / S.sum(), f0, r3, r3))
    print("   pops over 700 Hz: %d = %.1f a second; the bed between them %.1f dB under the file's RMS" %
          (len(pops), len(pops) / secs, 20 * math.log10(rms / max(floor, 1e-9))))
    if not pops:
        return {"rms": 20 * math.log10(rms), "drops": 0, "third": 0.0, "pops": 0.0}
    p = np.array(pops)
    loud = p[p[:, 0] > p[:, 0].max() * 0.25]  # the ones left when it plays softly: within 12 dB of the loudest
    out = {"rms": 20 * math.log10(rms), "drops": 0, "third": 0.0, "pops": 0.0}
    for name, q in (("all", p), ("the loudest (within 12 dB)", loud)):
        drops = q[(q[:, 1] > 0.5) & (q[:, 4] >= 0.3) & (q[:, 2] > 800.0)]
        print("   %s: %d, %.1f a second; energy in a third-octave %.0f%% (median), the wave three periods on %.2f alike "
              "(median); DROP-LIKE (over half in one tone over 800 Hz, still 0.3 alike three periods on): %d = %.1f a second%s" %
              (name, len(q), len(q) / secs, 100 * np.median(q[:, 1]), np.median(q[:, 3]),
               len(drops), len(drops) / secs,
               ", tones %.0f..%.0f Hz" % (drops[:, 2].min(), drops[:, 2].max()) if len(drops) else ""))
        out = {"rms": out["rms"], "drops": max(out["drops"], len(drops)), "third": float(np.median(q[:, 1])), "pops": len(q) / secs}


    return out


def main():
    args = sys.argv[1:]
    pak = None
    if args and args[0] == "--pak":
        pak = args[1]
        args = args[2:]
    here = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "quakevr", "sound", "vr")
    files = args or [os.path.join(here, "burn_loop.wav"), os.path.join(here, "burn_catch.wav")]
    if pak:
        rate, x = parse_wav(from_pak(pak, "sound/ambience/fire1.wav"))
        measure("id ambience/fire1.wav", rate, x)
    passed = failed = 0

    def check(ok, what):
        nonlocal passed, failed
        passed += 1 if ok else 0
        failed += 0 if ok else 1
        print("burn_sounds_check: %s %s" % ("PASS" if ok else "FAIL", what))

    for p in files:
        name = p.replace("\\", "/").split("/")[-1]
        rate, x = parse_wav(open(p, "rb").read())
        m = measure(name, rate, x)
        check(m["drops"] == 0, "%s: no drop-like pop (%d)" % (name, m["drops"]))
        if "loop" in name:
            check(m["third"] < 0.4, "%s: its pops are clicks, not tones (%.0f%% of a pop within a third of an octave, under 40)" % (name, 100 * m["third"]))
            check(m["pops"] >= 8.0, "%s: a crackle, not a few pops alone (%.1f a second, 8 or more)" % (name, m["pops"]))
            check(-24.5 < m["rms"] < -21.5, "%s: its level as vr_burnfx_sound was set by (RMS %.1f dBFS, -23)" % (name, m["rms"]))
    print("burn_sounds_check: %d passed, %d failed" % (passed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
