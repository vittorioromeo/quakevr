#!/usr/bin/env python3
# make_foley_sounds.py -- cuts recorded foley that replaced synthesised sounds he found too artificial (docs/vr-port/archive/ROUND26.md,
# "soundpass", 2026-12-06) into quakevr/sound/vr/:
#   shell_tink1..3.wav    a spent shotgun shell landing (vr_shells.cpp tink: one per bounce, so each is ONE impact, no bounces)
#   reload_mag_in.wav     a magazine seated in its gun (vr_attach.cpp, vr_flatreload.cpp; make_nailpistol_sounds.py times
#                         its rack slam from this file's peak: kept near the old one's, 0.05 s in)
#   reload_empty.wav      the ammo pouch found empty (QC vr_reload.qc; a hand meeting flat, empty leather)
#   reload_full.wav       the last shell in, the tube full (QC vr_reload.qc, vr_revolver.qc): layered under the last insert's
#                         bright click (reload_shell_in*.wav), so a dull, low thump: the weight, not another click
#   flashlight_attach.wav, flashlight_detach.wav  the flashlight's clamp latching onto a gun, and unlatched off it
#                         (vr_magholster.cpp)
#
# Sources, all CC0 1.0 (public domain; each page checked to say so; docs/vr-port/CREDITS.md). Not in the repository:
#   147261  "Shotgun shell ejection.aif", JohnDelayniKIng (spent shells falling on a hard surface)
#           https://freesound.org/people/JohnDelayniKIng/sounds/147261/
#   171209  "Magazine Insert", brianhanson2nd (a S&W 9 mm magazine seated)
#           https://freesound.org/people/brianhanson2nd/sounds/171209/
#   Kenney, "RPG Audio" (50 RPG sound effects): dropLeather.ogg, bookPlace2.ogg, metalLatch.ogg, metalClick.ogg
#           https://kenney.nl/assets/rpg-audio  (the same pack: https://opengameart.org/content/50-rpg-sound-effects,
#           RPGsounds_Kenney.zip)
# Freesound's HQ MP3 previews (the originals need a login). Decode each into one folder first, at the rate its row says:
#       ffmpeg -i <preview or .ogg> -ac 1 -ar <44100|22050> -c:a pcm_s16le <name>_<rate>.wav
#   (fs_147261_44100.wav, fs_171209_44100.wav, dropLeather_22050.wav, bookPlace2_22050.wav, metalLatch_44100.wav,
#    metalClick_44100.wav)
#
# Usage: python Misc/quakevr/make_foley_sounds.py <folder of decoded WAVs> [out folder, default quakevr/sound/vr]
#
# Each: cut at the times in CUTS (the source's seconds), high-passed at 30 Hz (first order), optionally low-passed, faded in
# over its first 3 ms and out over its last 30 ms (cosines), then brought to the A-weighted loudness of the synthesised file it
# replaces (over its loud frames, those within 20 dB of the loudest; make_reload_shell_sounds.py's measure) with the peaks
# rounded off under -1 dBFS by make_burst_sounds.py's soft knee. Bright clicks (the tinks, the magazine, the latches) stay at
# 44100 Hz, as make_autopump_sounds.py's; the dull ones at 22050 Hz.

import os
import struct
import sys
import wave

import numpy as np

CEILING = 10 ** (-1.0 / 20)
MAX_OVER = 2.0  # dB: the most a peak is driven over the -1 dBFS ceiling into the soft knee
FADE_IN = 0.003
FADE_OUT = 0.030

# name: source, rate, start s, length s, low-pass Hz (0: none), target A-weighted dB (the synthesised file's, measured
# 2026-12-06 before it was replaced)
CUTS = (
    ("shell_tink1.wav", "fs_147261", 44100, 2.716, 0.24, 0, -15.6),  # the drop at 2.72 s (next bounce 2.98)
    ("shell_tink2.wav", "fs_147261", 44100, 4.494, 0.22, 0, -16.4),  # at 4.50 s (next 4.73)
    ("shell_tink3.wav", "fs_147261", 44100, 8.145, 0.24, 0, -17.0),  # at 8.15 s (next 8.40)
    ("reload_mag_in.wav", "fs_171209", 44100, 1.185, 0.30, 0, -12.1),  # the catch's click peaks at 1.239 s
    ("reload_empty.wav", "dropLeather", 22050, 0.112, 0.25, 0, -19.3),
    ("reload_full.wav", "bookPlace2", 22050, 0.024, 0.26, 1500, -14.4),
    ("flashlight_attach.wav", "metalLatch", 44100, 0.032, 0.18, 0, -21.5),
    ("flashlight_detach.wav", "metalClick", 44100, 0.030, 0.37, 0, -19.4),
)


def load(path):
    with wave.open(path, "rb") as w:
        rate = w.getframerate()
        x = np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").astype(np.float64) / 32768.0
        if w.getnchannels() > 1:
            x = x.reshape(-1, w.getnchannels()).mean(axis=1)
    return x, rate


def one_pole(x, hz, rate, high):
    a = np.exp(-2 * np.pi * hz / rate)
    y = np.empty_like(x)
    s = 0.0
    for i, v in enumerate(x):
        s = (1 - a) * v + a * s
        y[i] = v - s if high else s
    return y


def soft_limit(y, ceiling=CEILING):
    """Below 0.7 x the ceiling untouched; above, a tanh knee up to the ceiling (make_burst_sounds.py's)."""
    knee = 0.7 * ceiling
    s = np.sign(y)
    m = np.abs(y)
    over = m > knee
    m[over] = knee + (ceiling - knee) * np.tanh((m[over] - knee) / (ceiling - knee))
    return s * m


def aweighted_db(y, rate, hop=None):
    """A-weighted RMS (0 dB at 1 kHz) over the frames within 20 dB of the loudest, in dBFS (make_reload_shell_sounds.py's)."""
    hop = hop or rate // 172  # ~5.8 ms frames at either rate
    f2 = np.fft.rfftfreq(len(y), 1 / rate) ** 2

    def ra(f2):
        return (12194 ** 2 * f2 ** 2) / ((f2 + 20.6 ** 2) * np.sqrt((f2 + 107.7 ** 2) * (f2 + 737.9 ** 2)) * (f2 + 12194 ** 2) + 1e-30)

    w = np.fft.irfft(np.fft.rfft(y) * ra(f2) / ra(1000.0 ** 2), len(y))
    fr = w[:len(w) // hop * hop].reshape(-1, hop)
    r = np.sqrt((fr ** 2).mean(axis=1))
    return 20 * np.log10(np.sqrt(np.mean(fr[r > r.max() * 0.1] ** 2)) + 1e-12)


def write_wav(path, y, rate):
    pcm = np.clip(np.round(y * 32767), -32768, 32767).astype("<i2").tobytes()
    body = b"WAVE" + b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, rate, rate * 2, 2, 16) + b"data" + struct.pack("<I", len(pcm)) + pcm
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


def main():
    if len(sys.argv) > 1 and sys.argv[1] == "--levels":  # the A-weighted loudness of WAVs (to measure a target)
        for path in sys.argv[2:]:
            x, rate = load(path)
            print("%s: %.1f dB A, peak %.1f dBFS, %.3f s" % (os.path.basename(path), aweighted_db(x, rate),
                                                            20 * np.log10(np.abs(x).max() + 1e-12), len(x) / rate))
        return
    src = sys.argv[1]
    out_dir = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..",
                                                                 "quakevr", "sound", "vr")
    for name, take, rate, start, length, low, target in CUTS:
        x, r = load(os.path.join(src, "%s_%d.wav" % (take, rate)))
        assert r == rate
        y = x[int(start * rate):int((start + length) * rate)].copy()
        y = one_pole(y, 30.0, rate, True)
        if low:
            y = one_pole(one_pole(y, low, rate, False), low, rate, False)
        n_in, n_out = int(FADE_IN * rate), int(FADE_OUT * rate)
        y[:n_in] *= 0.5 - 0.5 * np.cos(np.pi * np.arange(n_in) / n_in)
        y[-n_out:] *= 0.5 + 0.5 * np.cos(np.pi * np.arange(n_out) / n_out)
        g = 1.0
        for _ in range(30):  # the soft knee after the gain: iterated
            g *= 10 ** ((target - aweighted_db(soft_limit(y * g), rate)) / 20)
        # A click quieter than a dense synthesised body for the same peak: never driven more than MAX_OVER dB into the knee
        # (a squashed click is the "gamey" sound replaced), so a short one stays under its target.
        g = min(g, CEILING * 10 ** (MAX_OVER / 20) / np.max(np.abs(y)))
        y = soft_limit(y * g)
        write_wav(os.path.join(out_dir, name), y, rate)
        print("%s: %.3f s at %d Hz, gain %+.1f dB, A-weighted %.1f dB, peak %.1f dBFS" % (
            name, len(y) / rate, rate, 20 * np.log10(g), aweighted_db(y, rate), 20 * np.log10(np.max(np.abs(y)))))


if __name__ == "__main__":
    main()
