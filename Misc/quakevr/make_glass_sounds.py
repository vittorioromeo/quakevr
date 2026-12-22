#!/usr/bin/env python3
# make_glass_sounds.py -- the shot-out lights' glass sounds (Quake/vr/vr_shootlights_client.cpp glassSound;
# docs/vr-port/archive/ROUND28.md, "shootlights", "glasssounds"), cut from recordings (2026-12-18; until then synthesised,
# the old generator is in git history):
#   quakevr/sound/vr/glass_hit1..3.wav    a lamp's glass struck and holding: a tink or a knock with a crack
#   quakevr/sound/vr/glass_break1..3.wav  a lamp breaking: the bulb or tube going, then the shards falling
# 44100 Hz (glass is bright: most of it is over 5 kHz, which 22050 Hz would cut at 11 kHz), mono, 16 bit.
#
# Sources, all CC0 1.0 (each page checked to say so, 2026-12-18). Freesound's HQ MP3 previews: the originals need a
# login. Not in the repository:
#   hits
#       418194  "Hard Glass Impact", deleted_user_3656686           https://freesound.org/people/deleted_user_3656686/sounds/418194/
#       608677  "Small Crack", eben-frostey                         https://freesound.org/people/eben-frostey/sounds/608677/
#       778608  "Glass_Shards_Impact_05", BlondPanda               https://freesound.org/people/BlondPanda/sounds/778608/
#   breaks (his picks from qvr-kit/review/repo_review/glasssounds, 2026-12-18: break1 and break3 were the runners-up)
#       126465  "lightbulb_smash.wav", pillonoise                  https://freesound.org/people/pillonoise/sounds/126465/
#       558969  "Fluorescent Lightbulb Break.wav", sandb1ns         https://freesound.org/people/sandb1ns/sounds/558969/
#       365097  "Fluorescent Bulb Drop_Empty Room.wav", filmsndfx   https://freesound.org/people/filmsndfx/sounds/365097/
#   runners-up, cut only with --alts (the review page's "alt" column)
#       203381  "glass_shard_bounce_4.ogg", C_Rogers                https://freesound.org/people/C_Rogers/sounds/203381/
#       390730  "Glass Tinkle 2.mp3", FunWithSound                  https://freesound.org/people/FunWithSound/sounds/390730/
#       154468  "Lightbulb Shattering_1-2.aif", lucaslara           https://freesound.org/people/lucaslara/sounds/154468/
#       438320  "G26-03-Bulbs Break.wav", craigsmith               https://freesound.org/people/craigsmith/sounds/438320/
# Decode each into one folder first (the preview link is on each page: cdn.freesound.org/previews/<id/1000>/<id>_<user>-hq.mp3):
#       ffmpeg -i preview_hq.mp3 -ac 1 -ar 44100 -c:a pcm_s16le fs_<id>.wav
#
# Each take: cut at the times in TAKES, high-passed (the hits at 250 Hz, the crack at 1.5 kHz: no handling thump or
# room rumble under the glass; the breaks at 90 Hz: the bulb's pop kept), started 5 ms before the onset, faded in
# over 2 ms and out over its last FADE, then brought to the old synthesised files' loudness (the loudest 100 ms: hits
# -10, breaks -8 dBFS, round 28's "a bit louder", as loud as a crate's knock and smash) through a look-ahead limiter
# that takes at most MAX_LIMIT_DB off the peaks (peaks <= -1 dBFS; a take may allow more: the dropped tube's crash
# is a sharp spike over its shards, 10 dB brings it to -9.4 with the other breaks, 6 dB left it at -12.5). A take
# whose transient is too sharp to reach its target that way stays under it (printed).
#
# Usage: python Misc/quakevr/make_glass_sounds.py <folder of fs_<id>.wav> [--alts] [out_dir]   (default: quakevr/sound/vr;
#        --alts writes alt_glass_*.wav instead, for the review page)

import os
import sys
import wave

import numpy as np

RATE = 44100
HIT_LOUDNESS = -10.0
BREAK_LOUDNESS = -8.0
MAX_LIMIT_DB = 6.0
CEILING = 10 ** (-1.0 / 20)  # -1 dBFS: no sample louder
LEAD = 0.005  # s before the onset
FADE_IN = 0.002

# name: (source id, cut start s, cut end s, high-pass Hz, fade-out s, loudness dBFS[, limiter's most dB])
TAKES = {
    "glass_hit1": (418194, 0.00, 0.40, 250.0, 0.12, HIT_LOUDNESS),  # a hard knock, then the glass starring (cracks at 0.25-0.4)
    "glass_hit2": (608677, 0.20, 0.45, 1500.0, 0.10, HIT_LOUDNESS),  # a crisp crack (its room's 1 kHz rumble cut away)
    "glass_hit3": (778608, 0.00, 0.32, 250.0, 0.10, HIT_LOUDNESS),  # glass on a hard floor: a crunchy knock
    "glass_break1": (126465, 0.97, 2.20, 90.0, 0.40, BREAK_LOUDNESS),  # a bulb dropped on concrete
    "glass_break2": (558969, 0.00, 1.25, 90.0, 0.35, BREAK_LOUDNESS),  # a fluorescent tube bursting, a long tinkle
    "glass_break3": (365097, 0.40, 1.75, 90.0, 0.35, BREAK_LOUDNESS, 10.0),  # a fluorescent tube dropped: crash, shards falling
}
ALTS = {
    # the tinks: lighter and brighter, but short, so 7-9 dB under the target (a tink has no body to bring up)
    "glass_hit2": (203381, 0.00, 0.32, 250.0, 0.08, HIT_LOUDNESS),  # a bright tink and its bounce
    "glass_hit3": (390730, 0.02, 0.36, 250.0, 0.10, HIT_LOUDNESS),  # a sharp high tink
    "glass_break1": (154468, 0.08, 1.25, 90.0, 0.30, BREAK_LOUDNESS),  # a bulb struck and shattering, shards after
    "glass_break3": (438320, 8.63, 9.75, 90.0, 0.30, BREAK_LOUDNESS),  # a bulb smashed (one of a series)
}


def read_wav(path):
    with wave.open(path, "rb") as w:
        if w.getnchannels() != 1 or w.getsampwidth() != 2 or w.getframerate() != RATE:
            sys.exit("%s: decode to %d Hz mono 16-bit first (see the header)" % (path, RATE))
        return np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).astype(np.float64) / 32768


def write_wav(path, x):
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes((np.clip(x, -1, 1) * 32767).astype(np.int16).tobytes())


def high_passed(x, cutoff, passes=2):
    # one-pole high-pass, run `passes` times (12 dB/octave)
    a = np.exp(-2 * np.pi * cutoff / RATE)
    for _ in range(passes):
        y = np.zeros_like(x)
        prev_x = prev_y = 0.0
        for i, v in enumerate(x):
            prev_y = a * (prev_y + v - prev_x)
            prev_x = v
            y[i] = prev_y
        x = y
    return x


def loudness(x):
    # the loudest 100 ms's RMS, in dBFS (as tools' "short-term" level; the crates' hits read -8.6, a crowbar's -5.5)
    win = int(0.1 * RATE)
    sq = np.convolve(x * x, np.ones(win) / win, mode="valid") if len(x) >= win else np.array([np.mean(x * x)])
    return 20 * np.log10(max(np.sqrt(np.max(sq)), 1e-9))


def limit(x, ceiling=CEILING, release=0.01):
    # a look-ahead peak limiter: the gain falls ahead of each peak (1.5 ms) and comes back over `release` seconds
    a = np.abs(x)
    ahead = int(0.0015 * RATE)
    held = np.array([np.max(a[i:i + ahead + 1]) for i in range(len(a))])
    k = np.exp(-1.0 / (release * RATE))
    env = np.zeros_like(held)
    e = 0.0
    for i, v in enumerate(held):
        e = v if v > e else e * k + v * (1 - k)
        env[i] = e
    gain = np.minimum(1.0, ceiling / np.maximum(env, 1e-9))
    return np.clip(x * gain, -ceiling, ceiling)


def louder(x, target, most_db=MAX_LIMIT_DB):
    # the drive into the limiter that brings the loudest 100 ms to `target` dBFS, at most `most_db` over the peak
    x = x * (CEILING / max(np.max(np.abs(x)), 1e-9))
    lo, hi = 1.0, 10 ** (most_db / 20)
    if loudness(limit(x * hi)) < target:
        return limit(x * hi)
    for _ in range(16):
        mid = (lo + hi) * 0.5
        if loudness(limit(x * mid)) < target:
            lo = mid
        else:
            hi = mid
    return limit(x * lo)


def take(src, spec):
    _, a, b, hp, fade, target = spec[:6]
    x = src[int(a * RATE):int(b * RATE)]
    x = high_passed(x - np.mean(x), hp)
    onset = int(np.argmax(np.abs(x) > 0.1 * np.max(np.abs(x))))
    x = x[max(0, onset - int(LEAD * RATE)):].copy()
    n_in, n_out = int(FADE_IN * RATE), min(int(fade * RATE), len(x))
    x[:n_in] *= np.linspace(0, 1, n_in)
    x[len(x) - n_out:] *= 0.5 + 0.5 * np.cos(np.linspace(0, np.pi, n_out))
    return louder(x, target, spec[6] if len(spec) > 6 else MAX_LIMIT_DB)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    alts = "--alts" in sys.argv
    if not args:
        sys.exit(__doc__ or "usage: make_glass_sounds.py <folder of fs_<id>.wav> [--alts] [out_dir]")
    src_dir = args[0]
    out_dir = args[1] if len(args) > 1 else os.path.join(os.path.dirname(__file__), "..", "..", "quakevr", "sound", "vr")
    for name, spec in (ALTS if alts else TAKES).items():
        y = take(read_wav(os.path.join(src_dir, "fs_%d.wav" % spec[0])), spec)
        out = os.path.join(out_dir, ("alt_" if alts else "") + name + ".wav")
        write_wav(out, y)
        print("%s: %.2f s, loudest 100 ms %.1f dBFS (target %.0f), peak %.1f dBFS" % (
            os.path.basename(out), len(y) / RATE, loudness(y), spec[5], 20 * np.log10(np.max(np.abs(y)))))


main()
