#!/usr/bin/env python3
# make_drill_recorded.py -- the drill's recorded sounds (drillsound, ROUND28 "drillsound"): cut, layered and looped from
# recordings released under CC0 (public domain; credited in docs/vr-port/CREDITS.md, "Drill sounds"), into
# quakevr/sound/vr/drill/ (22050 Hz, mono, 16-bit PCM; the loops with a cue point Quake loops from).
# They replace make_drill_sounds.py's synthesised set (still made and kept: vr_drill_sound_old 1 plays it, an A/B).
#
# The sources are Freesound's high-quality OGG previews (the sound's page links them; no login needed), downloaded on
# 2026-12-11. Put them into one folder, named fs_<id>.ogg, and run
#   python Misc/quakevr/make_drill_recorded.py <that folder> [out folder, default quakevr/sound/vr/drill]
# The OGG files are decoded with the engine's own codec DLL (make_physics_sounds.decode: nothing to install). Each
# file's SHA-256 is checked against the one credited (a different download stops the script: the cuts' times are its).
#
#   637387  "construction concrete cutter saw close2 working, idle, spin up down", kyles: a petrol cut-off saw (the
#           motor: its idle, its spin up and down, flat out)  https://freesound.org/s/637387/
#   453260  "chainsaw start and saw nearby", kyles: a chainsaw's cord pulled and the motor catching  https://freesound.org/s/453260/
#   870687  "Drilling and Grinding through Cinder Block", CHallSmith: a large masonry (hammer) drill in concrete
#           https://freesound.org/s/870687/
#   339147  "Angle Grinder_Cutting Concrete", Beethovenboy  https://freesound.org/s/339147/
#   512992  "angle grinder, electric, big (230), Flex, grinding metal...", be_a_hero_not_a_patriot  https://freesound.org/s/512992/
#   501172  "Angle Grinder On Metal (2).wav", shelbyshark  https://freesound.org/s/501172/
#   501175  "Corded Drill Drilling Into Wood.wav", shelbyshark  https://freesound.org/s/501175/
#   185579  "Chainsaw Cutting.wav", lonemonk: a chainsaw in a log  https://freesound.org/s/185579/
#
# What is made (the game's: Quake/game/vr_chainsaw.cpp the one-shots and the flesh loop; the client's:
# Quake/vr/vr_drillsound.cpp the motor and the wall's layers, their volumes and rates following the bit):
#   start.wav        the cord pulled, the motor catching, racing, settling to its idle (453260, then 637387's idle)
#   idle.wav         the motor idling (loop; 637387)
#   run.wav          the motor flat out, the bit spinning free (loop; 637387)
#   stop.wav         out of fuel: the motor running down and dying (637387's spin down)
#   grind_stone.wav  the bit in stone, brick, rock, dirt: a hammer drill's pounding over a grinder's grit (loop; 870687
#                    and 339147)
#   grind_metal.wav  ... in metal: a big grinder's screech (loop; 512992 and 501172)
#   grind_wood.wav   ... in wood: a drill biting and a chainsaw's chips (loop; 501175 and 185579)
#   flesh.wav        the bit in a body: a chainsaw's chew, muffled and slowed (loop; 185579)
#   bind.wav         the bit bound in a tough foe: a jolt and the motor bogging down and catching (637387, a thump)
#   flesh_motor.wav  a monster's drill in a body (its one loop: no client's motor under it): run.wav bogged down to
#                    FLESH_BOG of its rate with flesh.wav's chew under it (loop). Made from those two as shipped, so
#                    `make_drill_recorded.py --flesh-motor [folder]` makes it alone, without the sources.
# The motor's layers are slowed to 0.85 of their speed (a bigger motor than the saw's) and given weight under 150 Hz;
# each is brought to a loudness (the RMS below) and soft-limited under -1 dBFS.

import hashlib
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from make_physics_sounds import decode  # noqa: E402

RATE = 22050
MOTOR_RATE = 0.85  # the motor's recordings slowed: a bigger, lower motor
FLESH_BOG = 0.86   # flesh_motor.wav: the motor's rate under the load of a body (its free run's 1)

SHA256 = {
    637387: "f02bc8ffb9f20f96ca69851c5273595038384971e2dbfdc27895ffe5f597e8f6",
    453260: "89f0819c22c14bb3815ffc8ce3c088daf3e98f9b72082f3716419fe015379a6b",
    870687: "b68866f0615740406192cf17115272b9f9438066025ac05a41e3685f338e1726",
    339147: "11495ce058e62c816066c967ec6c3de7d809a8aef82171f5747b56d6cbe462d0",
    512992: "81db955f82329fe8555b2fea7b105eeecfcd8c36fa9608621e67f97ce28d7632",
    501172: "a9a583bfdfd972da83a76b103c3931a53d2eb31c6c9cfc87a3d9c05ab4471657",
    501175: "6926859e270b0f10e3ac4ba9f034960dd816be023a0aa8153c6f7f0066ff3979",
    185579: "4b3b778cf5317207eb1c06fb046fadd1c182e728881dc04d0c17601d546d8057",
}

SOURCES = {}


def source(folder, sid):
    if sid not in SOURCES:
        path = os.path.join(folder, "fs_%d.ogg" % sid)
        digest = hashlib.sha256(open(path, "rb").read()).hexdigest()
        if not digest.startswith(SHA256[sid]):
            sys.exit("%s: SHA-256 %s, not the credited one (%s...)" % (path, digest, SHA256[sid]))
        x, rate = decode(path)
        SOURCES[sid] = (x - np.mean(x), rate)
    return SOURCES[sid]


def resample(x, ratio):
    """x stretched to len(x) * ratio samples (band-limited, by the FFT)."""
    n = len(x)
    m = max(2, int(round(n * ratio)))
    spec = np.fft.rfft(x)
    out = np.zeros(m // 2 + 1, dtype=complex)
    k = min(len(spec), len(out))
    out[:k] = spec[:k]
    return np.fft.irfft(out, m) * (m / n)


def cut(folder, sid, t0, t1, speed=1.0):
    """Seconds t0..t1 of source `sid` at RATE, played `speed` times as fast (0.85: slower and lower)."""
    x, rate = source(folder, sid)
    seg = x[int(t0 * rate):int(t1 * rate)]
    return resample(seg, RATE / (rate * speed))


def shape(x, lows=0.0, highs=0.0, hp=30.0, lp=0.0):
    """Spectral shaping (circular, by the FFT): a high-pass at hp Hz, `lows` dB under 150 Hz (a smooth shelf), `highs`
    dB over 4 kHz, a low-pass at lp Hz (0 none)."""
    f = np.fft.rfftfreq(len(x), 1.0 / RATE)
    g = np.ones_like(f)
    g *= 1.0 / np.sqrt(1.0 + (hp / np.maximum(f, 1e-3)) ** 4)
    g *= 10 ** ((lows / 20.0) / (1.0 + (f / 150.0) ** 2))
    g *= 10 ** ((highs / 20.0) * (f / 4000.0) ** 2 / (1.0 + (f / 4000.0) ** 2))
    if lp > 0:
        g *= 1.0 / np.sqrt(1.0 + (f / lp) ** 4)
    return np.fft.irfft(np.fft.rfft(x) * g, len(x))


def rms_db(x):
    return 20 * np.log10(np.sqrt(np.mean(x ** 2)) + 1e-12)


def at_rms(x, db):
    return x * 10 ** ((db - rms_db(x)) / 20.0)


def mix(*xs):
    """Layers summed, cut to the shortest."""
    n = min(len(x) for x in xs)
    return sum(x[:n] for x in xs)


def soft_limit(y, ceiling=0.89):
    """Peaks over half the ceiling bent softly under it (tanh), the rest as it is."""
    knee = ceiling * 0.5
    a = np.abs(y)
    over = a > knee
    out = y.copy()
    out[over] = np.sign(y[over]) * (knee + (ceiling - knee) * np.tanh((a[over] - knee) / (ceiling - knee)))
    return out


def loop(x, xfade=0.15):
    """The tail crossfaded (equal power) into the head: a seamless loop of len(x) - xfade s."""
    k = int(xfade * RATE)
    w = np.linspace(0.0, 1.0, k)
    body = x[k:].copy()
    body[-k:] = x[-k:] * np.cos(w * np.pi / 2) + x[:k] * np.sin(w * np.pi / 2)
    return body


def fades(y, fin=0.005, fout=0.05):
    y = y.copy()
    a, b = int(fin * RATE), int(fout * RATE)
    if a:
        y[:a] *= np.linspace(0.0, 1.0, a)
    if b:
        y[-b:] *= np.linspace(1.0, 0.0, b) ** 2
    return y


def varispeed(x, rate_at):
    """x played at a changing rate (rate_at(t) for t in output seconds; 1 as recorded): by linear interpolation."""
    out = []
    pos = 0.0
    t = 0
    while pos < len(x) - 2:
        out.append(pos)
        pos += rate_at(t / RATE)
        t += 1
    p = np.array(out)
    i = p.astype(int)
    f = p - i
    return x[i] * (1 - f) + x[i + 1] * f


def write_wav(path, y, loop_start=None):
    pcm = np.clip(np.round(y * 32767), -32768, 32767).astype("<i2").tobytes()
    chunks = [b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16), b"data" + struct.pack("<I", len(pcm)) + pcm]
    if loop_start is not None:
        n = len(y)
        chunks.append(b"cue " + struct.pack("<II", 28, 1) + struct.pack("<II4sIII", 1, loop_start, b"data", 0, 0, loop_start))
        ltxt = struct.pack("<II4s4H", 1, n - loop_start, b"mark", 0, 0, 0, 0)
        chunks.append(b"LIST" + struct.pack("<I", 4 + 8 + len(ltxt)) + b"adtl" + b"ltxt" + struct.pack("<I", len(ltxt)) + ltxt)
    body = b"WAVE" + b"".join(chunks)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def read_wav(path):
    """The samples of a wav this script wrote (its data chunk), -1..1."""
    b = open(path, "rb").read()
    at = b.index(b"data")
    n = struct.unpack("<I", b[at + 4:at + 8])[0]
    return np.frombuffer(b[at + 8:at + 8 + n], "<i2").astype(float) / 32767.0


def flesh_motor(out):
    """flesh_motor.wav from the folder's run.wav and flesh.wav: as long as the chew's loop, the motor crossfaded at its
    ends."""
    chew = read_wav(os.path.join(out, "flesh.wav"))
    run = read_wav(os.path.join(out, "run.wav"))
    motor = resample(np.tile(run, 3), 1.0 / FLESH_BOG)
    motor = loop(motor[:len(chew) + int(0.15 * RATE)])
    y = soft_limit(at_rms(mix(at_rms(motor, -14.0), at_rms(chew, -21.0)), -13.0))
    write_wav(os.path.join(out, "flesh_motor.wav"), y, 0)
    print("%-16s %5.2f s  rms %6.1f dB  peak %5.2f, loop" % ("flesh_motor.wav", len(y) / RATE, rms_db(y), np.max(np.abs(y))))


def main():
    shipped = os.path.join(HERE, "..", "..", "quakevr", "sound", "vr", "drill")
    if len(sys.argv) > 1 and sys.argv[1] == "--flesh-motor":
        flesh_motor(sys.argv[2] if len(sys.argv) > 2 else shipped)
        return
    if len(sys.argv) < 2:
        sys.exit(__doc__ or "usage: make_drill_recorded.py <sources folder> [out folder]")
    src = sys.argv[1]
    out = sys.argv[2] if len(sys.argv) > 2 else shipped
    os.makedirs(out, exist_ok=True)
    m = MOTOR_RATE

    # The motor (637387): idle 4-110 s (its firing ~48 Hz), spin up 111.5-113, flat out from 113 (~150 Hz), a spin down
    # at 0-3.5. Slowed to 0.85: ~41 and ~128 Hz.
    idle = loop(shape(cut(src, 637387, 20.0, 23.2, m), lows=6.0, highs=-4.0))
    run = loop(shape(cut(src, 637387, 140.0, 143.2, m), lows=5.0, highs=-3.0))
    idle, run = at_rms(idle, -18.0), at_rms(run, -13.0)

    # The start (453260): quiet until the cord's pull at ~6.0, the catch at 6.6, a race to ~9, down to its idle at 10.5;
    # then 637387's idle (the loop's head) crossfaded in over 0.4 s: it ends where the client's idle takes over.
    st = shape(cut(src, 453260, 5.9, 10.7, 1.0), lows=6.0, highs=-3.0)
    st = at_rms(st, -16.0)
    tail = at_rms(shape(cut(src, 637387, 23.2, 24.4, m), lows=6.0, highs=-4.0), -18.0)
    k = int(0.4 * RATE)
    w = np.linspace(0.0, 1.0, k)
    st[-k:] = st[-k:] * np.cos(w * np.pi / 2) + tail[:k] * np.sin(w * np.pi / 2)
    start = fades(np.concatenate([st, tail[k:]]), 0.01, 0.6)  # (the client's idle comes in over its last 0.6 s: vr_drillsnd_start_delay 5.2)

    # The stop: 637387's spin down (0-3.4 s), the last of it dying away.
    stop = shape(cut(src, 637387, 0.0, 3.6, m), lows=6.0, highs=-3.0)
    stop = fades(at_rms(stop, -15.0), 0.02, 1.4)

    # The wall's layers: each the bit's grind alone (the motor is its own layer), looped.
    stone = loop(mix(at_rms(shape(cut(src, 870687, 48.0, 54.2), lows=3.0, hp=60.0), -18.0),
                     at_rms(shape(cut(src, 339147, 100.0, 106.2), hp=200.0, highs=-4.0), -24.0)))
    metal = loop(mix(at_rms(shape(cut(src, 512992, 120.0, 126.2), hp=120.0), -18.0),
                     at_rms(shape(cut(src, 501172, 8.0, 14.2), hp=300.0), -22.0)))
    wood = loop(mix(at_rms(shape(cut(src, 501175, 10.0, 16.2), hp=80.0, lows=2.0), -19.0),
                    at_rms(shape(cut(src, 185579, 44.0, 49.8, 0.9), hp=80.0, highs=-3.0), -22.0)))
    flesh = loop(at_rms(shape(cut(src, 185579, 52.0, 56.2, 0.8), lows=4.0, lp=1400.0), -14.0))
    stone, metal, wood = at_rms(stone, -15.0), at_rms(metal, -15.0), at_rms(wood, -16.0)

    # The bind: the motor flat out, then bogged down to 0.45 of its speed in 0.3 s, catching back up over 0.5 s; under it
    # a jolt: a low thump (60 Hz, 0.25 s) with a knock of the hammer drill's blow (870687), muffled.
    def bog_rate(t):
        if t < 0.05:
            return m
        if t < 0.35:
            return m * (1.0 - 0.55 * (t - 0.05) / 0.3)
        return m * (0.45 + 0.5 * min(1.0, (t - 0.35) / 0.5))

    bog = shape(varispeed(cut(src, 637387, 150.0, 152.0, 1.0), bog_rate)[:int(1.0 * RATE)], lows=6.0, highs=-6.0)
    tt = np.arange(int(0.3 * RATE)) / RATE
    thump = np.sin(2 * np.pi * (70.0 - 40.0 * tt) * tt) * np.exp(-tt / 0.07)
    knock = shape(cut(src, 870687, 50.0, 50.3), lp=900.0) * np.exp(-tt / 0.05)[:int(0.3 * RATE)]
    jolt = np.zeros(len(bog))
    j = int(0.05 * RATE)
    jolt[j:j + len(thump)] += thump * 0.7 + at_rms(knock, -14.0)
    bind = fades(at_rms(bog, -13.0) + jolt, 0.003, 0.2)

    loops = {"idle.wav": idle, "run.wav": run, "grind_stone.wav": stone, "grind_metal.wav": metal,
             "grind_wood.wav": wood, "flesh.wav": flesh}
    shots = {"start.wav": start, "stop.wav": stop, "bind.wav": bind}
    for name, y in list(loops.items()) + list(shots.items()):
        y = soft_limit(y)
        write_wav(os.path.join(out, name), y, 0 if name in loops else None)
        print("%-16s %5.2f s  rms %6.1f dB  peak %5.2f%s" % (name, len(y) / RATE, rms_db(y), np.max(np.abs(y)),
                                                           ", loop" if name in loops else ""))
    flesh_motor(out)


if __name__ == "__main__":
    main()
