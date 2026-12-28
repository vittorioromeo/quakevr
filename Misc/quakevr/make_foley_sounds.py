#!/usr/bin/env python3
# make_foley_sounds.py -- cuts recorded foley that replaced synthesised sounds he found too artificial (docs/vr-port/archive/ROUND26.md,
# "soundpass", 2026-12-06) into quakevr/sound/vr/:
#   shell_tink1..3.wav    a spent shotgun shell landing (vr_shells.cpp tink: one per bounce, so each is ONE impact, no bounces)
#   reload_mag_in.wav     a magazine seated in its gun (vr_attach.cpp, vr_flatreload.cpp; make_nailpistol_sounds.py times
#                         its rack slam from this file's peak: kept near the old one's, 0.05 s in). Since soundpass2
#                         (2026-12-07, "a bit too subtle, something in-between"): the recording (its cut kept beside this
#                         script, Misc/quakevr/foley/reload_mag_in_recorded.wav, so a rerun needs no source) with the
#                         body of the old synthesised one under it (mag_in_blend())
#   reload_empty.wav      the ammo pouch found empty (QC vr_reload.qc; a hand meeting flat, empty leather)
#   reload_full.wav       the last shell in. A second knock follows the recorded thump so the full cue is
#                         audible over the insert (issue #92). See full_blend().
#   flashlight_attach.wav, flashlight_detach.wav  the flashlight's clamp latching onto a gun, and unlatched off it
#                         (vr_magholster.cpp). The attach is the detach played backwards, ending on its latch (his ask
#                         2026-12-07: "for consistency"; attach_from_detach(): made from the shipped flashlight_detach.wav)
#   flashlight_on.wav, flashlight_off.wav  the flashlight's push-button (vr_flashlight.cpp): a recorded switch's press
#                         and release, the on a semitone higher, the off a semitone lower (his ask 2026-12-07)
#
# Sources, all CC0 1.0 (public domain; each page checked to say so; docs/vr-port/CREDITS.md). Not in the repository:
#   147261  "Shotgun shell ejection.aif", JohnDelayniKIng (spent shells falling on a hard surface)
#           https://freesound.org/people/JohnDelayniKIng/sounds/147261/
#   171209  "Magazine Insert", brianhanson2nd (a S&W 9 mm magazine seated)
#           https://freesound.org/people/brianhanson2nd/sounds/171209/
#   Kenney, "RPG Audio" (50 RPG sound effects): dropLeather.ogg, bookPlace2.ogg, metalClick.ogg
#           https://kenney.nl/assets/rpg-audio  (the same pack: https://opengameart.org/content/50-rpg-sound-effects,
#           RPGsounds_Kenney.zip)
#   Kenney, "Interface Sounds": Audio/switch_002.ogg (kenney_interfaceSounds.zip, as make_disarm_sounds.py's)
#           https://kenney.nl/assets/interface-sounds
# Freesound's HQ MP3 previews (the originals need a login). Decode each into one folder first, at the rate its row says:
#       ffmpeg -i <preview or .ogg> -ac 1 -ar <44100|22050> -c:a pcm_s16le <name>_<rate>.wav
#   (fs_147261_44100.wav, fs_171209_44100.wav, dropLeather_22050.wav, bookPlace2_22050.wav, metalClick_44100.wav,
#    switch_002_44100.wav)
#
# Usage: python Misc/quakevr/make_foley_sounds.py <folder of decoded WAVs> [out folder, default quakevr/sound/vr]
#                                               [--only name.wav,name.wav]  (just these: the other sources not needed)
# The sounds made from files in the repository run after the cuts.
#
# Each: cut at the times in CUTS (the source's seconds), high-passed at 30 Hz (first order), optionally low-passed, faded in
# over its first 3 ms and out over its last 30 ms (cosines), then brought to the A-weighted loudness of the synthesised file it
# replaces (over its loud frames, those within 20 dB of the loudest; make_reload_shell_sounds.py's measure) with the peaks
# rounded off under -1 dBFS by make_burst_sounds.py's soft knee. Bright clicks (the tinks, the magazine, the latches) stay at
# 44100 Hz, as make_autopump_sounds.py's; the dull ones at 22050 Hz.

import math
import os
import random
import struct
import sys
import wave

import numpy as np

from make_sounds import RATE as SYNTH_RATE, OnePole, finish, partials, pitched, thud

CEILING = 10 ** (-1.0 / 20)
MAX_OVER = 2.0  # dB: the most a peak is driven over the -1 dBFS ceiling into the soft knee
FADE_IN = 0.003
FADE_OUT = 0.030

HERE = os.path.dirname(os.path.abspath(__file__))
FOLEY = os.path.join(HERE, "foley")  # cuts kept in the repository as the input of a later step, not shipped

# name: source, rate, start s, length s, low-pass Hz (0: none), target A-weighted dB (the synthesised file's, measured
# 2026-12-06 before it was replaced), semitones (0: as recorded)
CUTS = (
    ("shell_tink1.wav", "fs_147261", 44100, 2.716, 0.24, 0, -15.6, 0),  # the drop at 2.72 s (next bounce 2.98)
    ("shell_tink2.wav", "fs_147261", 44100, 4.494, 0.22, 0, -16.4, 0),  # at 4.50 s (next 4.73)
    ("shell_tink3.wav", "fs_147261", 44100, 8.145, 0.24, 0, -17.0, 0),  # at 8.15 s (next 8.40)
    # (to FOLEY: mag_in_blend()'s recording; the catch's click peaks at 1.239 s)
    ("reload_mag_in_recorded.wav", "fs_171209", 44100, 1.185, 0.30, 0, -12.1, 0),
    ("reload_empty.wav", "dropLeather", 22050, 0.112, 0.25, 0, -19.3, 0),
    ("reload_full_recorded.wav", "bookPlace2", 22050, 0.024, 0.26, 1500, -14.4, 0),
    ("flashlight_detach.wav", "metalClick", 44100, 0.030, 0.37, 0, -19.4, 0),
    # the button pressed (0.000 s) and let go (0.108 s), each ~25 ms; at the synthesised clicks' levels
    ("flashlight_on.wav", "switch_002", 44100, -0.005, 0.165, 0, -20.0, 1),
    ("flashlight_off.wav", "switch_002", 44100, -0.005, 0.165, 0, -18.3, -1),
)
IN_FOLEY = ("reload_mag_in_recorded.wav", "reload_full_recorded.wav")

# flashlight_attach.wav: the detach backwards from where its tail is 50 dB under its loudest to the latch's onset (its
# first sample within 20 dB of the loudest), at the replaced attach's level
ATTACH_TARGET = -21.5
# reload_mag_in.wav: the recording with the old synthesised insert's catch and knock under it (its slide left out: the
# hiss was the gamey part), low-passed to its body and lined up on the recording's click, BLEND_BODY of the recording's
# peak (at 1.0, as loud as its click: its loudest 100 ms A-weighted -14.2 dB, midway between the recording's -18.6 and the old
# one's -10.0); then at the synthesised one's level as far as the knee lets it (the recording's was 1.2 dB under it)
BLEND_LOW = 1800.0
BLEND_BODY = 0.6  # his pick (2026-12-18), the review page's "lighter": -15.9 dB
MAG_IN_TARGET = -12.1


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


def fade(y, rate, fade_in=FADE_IN, fade_out=FADE_OUT):
    """Faded in over `fade_in` s and out over the last `fade_out` s (cosines)."""
    n_in, n_out = int(fade_in * rate), int(fade_out * rate)
    y[:n_in] *= 0.5 - 0.5 * np.cos(np.pi * np.arange(n_in) / n_in)
    y[len(y) - n_out:] *= 0.5 + 0.5 * np.cos(np.pi * np.arange(n_out) / n_out)
    return y


def leveled(y, rate, target):
    """At `target` dB A-weighted with its peaks under the soft knee, never driven more than MAX_OVER dB into it; and the
    gain."""
    g = 1.0
    for _ in range(30):  # the soft knee after the gain: iterated
        g *= 10 ** ((target - aweighted_db(soft_limit(y * g), rate)) / 20)
    # A click quieter than a dense synthesised body for the same peak: never driven more than MAX_OVER dB into the knee
    # (a squashed click is the "gamey" sound replaced), so a short one stays under its target.
    g = min(g, CEILING * 10 ** (MAX_OVER / 20) / np.max(np.abs(y)))
    return soft_limit(y * g), g


def attach_from_detach(detach_path):
    """flashlight_attach.wav: flashlight_detach.wav backwards, ending on its latch (see ATTACH_TARGET)."""
    x, rate = load(detach_path)
    a = np.abs(x)
    loudest = int(a.argmax())
    onset = int(np.argmax(a[:loudest + 1] > a[loudest] * 0.1))
    end = len(a) - int(np.argmax(a[::-1] > a[loudest] * 10 ** (-50 / 20)))
    y = x[onset:end][::-1].copy()
    return fade(y, rate, FADE_OUT, FADE_IN), rate  # (the tail now leads in: the long fade first)


def full_blend(recorded_path):
    """Keep the recorded hit. Let the follower knock after the shell's latch (80 ms on all three takes)."""
    y, rate = load(recorded_path)
    assert rate == SYNTH_RATE
    # The second knock of the original reload_full, with a shorter tail so it fits the same 260 ms cue.
    start = round(0.125 * rate)
    rng = random.Random(641)
    lp = OnePole(2000)
    knock = ((620, 0.9, 0.009), (980, 0.6, 0.006), (1450, 0.3, 0.004), (330, 0.6, 0.02))
    phase = [0.0]
    for i in range(start, len(y)):
        t = (i - start) / rate
        hit = partials(t, 0.86, knock) * min(1.0, t / 0.0004)
        hit += rng.uniform(-1, 1) * math.exp(-t / 0.003) * 0.4
        hit += thud(t, phase, 55.0, 90.0, 0.045) * 0.9
        y[i] += 0.72 * math.tanh(lp(hit) * 1.7)
    return fade(y, rate), rate


def synth_mag_in():
    """The synthesised magazine insert reload_mag_in.wav was until soundpass (make_sounds.py's, 22050 Hz): a short slide
    of steel on steel, then at 0.05 s the catch snapping over (a hard click) and the magazine knocking home."""
    rng = random.Random(619)
    n = int(SYNTH_RATE * 0.3)
    slide_lp, slide_hp = OnePole(4200), OnePole(900)
    click = ((2870, 0.9, 0.012), (4410, 0.6, 0.008), (6230, 0.35, 0.005))
    clack = ((940, 0.8, 0.05), (1530, 0.55, 0.035), (2270, 0.35, 0.025), (610, 0.4, 0.06))
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / SYNTH_RATE
        noise = rng.uniform(-1, 1)
        slide = slide_lp(noise)
        slide -= slide_hp(slide)
        env = min(1.0, t / 0.01) * (1.0 if t < 0.045 else math.exp(-(t - 0.045) / 0.005))
        hit = 0.0
        tc = t - 0.05
        if tc >= 0:
            hit = partials(tc, 1.0, click) * min(1.0, tc / 0.0002) * 0.9
            hit += partials(tc, 1.0, clack) * min(1.0, tc / 0.0004) + thud(tc, phase, 80.0, 140.0, 0.05) * 0.8
        out.append(math.tanh(slide * env * 0.6 + hit * 1.2))
    return finish(out, 0.9)


def mag_in_body(rate):
    """The old insert from its catch on (no slide), at `rate`, low-passed to its body (two poles at BLEND_LOW); and
    where its catch is (s)."""
    syn = np.array(pitched(synth_mag_in(), SYNTH_RATE / rate))  # (as many samples as at `rate`: the same pitch)
    at = int(0.049 * rate)
    ramp = int(0.001 * rate)
    body = syn.copy()
    body[:at] = 0.0
    body[at:at + ramp] *= np.linspace(0.0, 1.0, ramp)
    return one_pole(one_pole(body, BLEND_LOW, rate, False), BLEND_LOW, rate, False), 0.050


def mag_in_blend(recorded_path):
    """reload_mag_in.wav: the recording with the old one's body under it (see BLEND_BODY), its click where it was."""
    rec, rate = load(recorded_path)
    a = np.abs(rec)
    after = int(0.045 * rate)  # (the catch, after the slide's own peak)
    click = int(np.argmax(a[after:] > a.max() * 0.3)) + after
    body, at = mag_in_body(rate)
    shift = click - int(at * rate)
    lined = np.zeros_like(rec)
    lined[shift:] = body[:len(rec) - shift]
    y = rec + lined * (BLEND_BODY * a.max() / np.abs(lined).max())
    return fade(y, rate, 0.0, FADE_OUT), rate


def report(name, y, rate, g):
    print("%s: %.3f s at %d Hz, gain %+.1f dB, A-weighted %.1f dB, peak %.1f dBFS" % (
        name, len(y) / rate, rate, 20 * np.log10(g), aweighted_db(y, rate), 20 * np.log10(np.max(np.abs(y)))))


def main():
    if len(sys.argv) > 1 and sys.argv[1] == "--levels":  # the A-weighted loudness of WAVs (to measure a target)
        for path in sys.argv[2:]:
            x, rate = load(path)
            print("%s: %.1f dB A, peak %.1f dBFS, %.3f s" % (os.path.basename(path), aweighted_db(x, rate),
                                                            20 * np.log10(np.abs(x).max() + 1e-12), len(x) / rate))
        return
    args = list(sys.argv[1:])
    only = None
    if "--only" in args:
        k = args.index("--only")
        only = args[k + 1].split(",")
        del args[k:k + 2]
    src = args[0]
    out_dir = args[1] if len(args) > 1 else os.path.join(HERE, "..", "..", "quakevr", "sound", "vr")
    for name, take, rate, start, length, low, target, semitones in CUTS:
        if only is not None and name not in only:
            continue
        x, r = load(os.path.join(src, "%s_%d.wav" % (take, rate)))
        assert r == rate
        if start < 0:  # (a take starting on its sound: silence before it, under the fade-in)
            x = np.concatenate((np.zeros(int(-start * rate)), x))
            start = 0.0
        y = x[int(start * rate):int((start + length) * rate)].copy()
        y = one_pole(y, 30.0, rate, True)
        if low:
            y = one_pole(one_pole(y, low, rate, False), low, rate, False)
        if semitones:  # (higher: played faster, shorter)
            y = np.array(pitched(list(y), 2.0 ** (semitones / 12.0)))
        y, g = leveled(fade(y, rate), rate, target)
        write_wav(os.path.join(FOLEY if name in IN_FOLEY else out_dir, name), y, rate)
        report(name, y, rate, g)
    # From files in the repository (after the cuts: a rerun of the detach also remakes the attach)
    for name, make, arg, target in (("flashlight_attach.wav", attach_from_detach,
                                     os.path.join(out_dir, "flashlight_detach.wav"), ATTACH_TARGET),
                                    ("reload_mag_in.wav", mag_in_blend, os.path.join(FOLEY, "reload_mag_in_recorded.wav"),
                                     MAG_IN_TARGET),
                                    ("reload_full.wav", full_blend, os.path.join(FOLEY, "reload_full_recorded.wav"),
                                     -14.4)):
        if only is not None and name not in only:
            continue
        y, rate = make(arg)
        y, g = leveled(y, rate, target)
        write_wav(os.path.join(out_dir, name), y, rate)
        report(name, y, rate, g)


if __name__ == "__main__":
    main()
