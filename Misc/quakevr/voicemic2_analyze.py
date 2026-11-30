#!/usr/bin/env python3
"""voicemic2_analyze.py <capture.wav> [input_level] -- the frequency response of a vr_snd_capture of Test Microphone's
playback of vr_voicechat_test_tone -1 (twelve tones, each at input_level/12 of full scale; default level 0.5).

Prints one line per tone (its level in the capture, dBFS as a sine's amplitude, and its gain against the input), the
capture's RMS, and the signal-to-rest ratio (the tones' power against everything else's: noise, distortion, images).
Last line: `voicemic2_analyze: rms <dB> dBFS, gain@800 <dB>, -3 dB band <lo>-<hi> Hz, snr(>300 Hz) <dB> dB, rest <power>`.
"""
import sys
import wave

import numpy as np

SPREAD = int(sys.argv[3]) if len(sys.argv) > 3 else 4
TONES = [100.0, 200.0, 400.0, 800.0, 1600.0, 3150.0, 5000.0, 6300.0, 8000.0, 10000.0, 12500.0, 16000.0]


def main():
    path = sys.argv[1]
    level = float(sys.argv[2]) if len(sys.argv) > 2 else 0.5
    with wave.open(path, "rb") as w:
        rate = w.getframerate()
        ch = w.getnchannels()
        raw = w.readframes(w.getnframes())
    x = np.frombuffer(raw, dtype="<i2").astype(np.float64).reshape(-1, ch)[:, 0] / 32768.0
    x = x[len(x) // 4:]  # (the first quarter dropped: the playback's start)
    n = len(x)
    win = np.hanning(n)
    spec = np.fft.rfft(x * win)
    mag = np.abs(spec) * 2.0 / win.sum()  # a sine's amplitude
    power = np.abs(spec) ** 2
    binhz = rate / n
    input_db = 20 * np.log10(level / len(TONES))
    tone_power = 0.0
    used = np.zeros(len(spec), dtype=bool)
    gains = {}
    for f in TONES:
        if f >= rate / 2:
            gains[f] = -200.0
            continue
        b = int(round(f / binhz))
        lo, hi = max(0, b - SPREAD), min(len(spec), b + SPREAD + 1)
        amp = mag[lo:hi].max()
        tone_power += power[lo:hi].sum()
        used[lo:hi] = True
        db = 20 * np.log10(max(amp, 1e-9))
        gains[f] = db - input_db
        print(f"  {f:7.0f} Hz: {db:6.1f} dBFS, gain {gains[f]:6.1f} dB")
    hz = np.arange(len(spec)) * binhz
    tone_power = power[used & (hz >= 300)].sum()
    rest = power[~used & (hz >= 300)].sum()  # (above 300 Hz: the map's own low rumble left out)
    rms = 20 * np.log10(max(np.sqrt(np.mean(x * x)), 1e-9))
    ref = gains[800.0] if gains[800.0] > -150 else max(gains.values())
    band = [f for f in TONES if gains[f] > ref - 3.0]
    snr = 10 * np.log10(max(tone_power, 1e-18) / max(rest, 1e-18))
    print(f"voicemic2_analyze: rms {rms:.1f} dBFS, gain@800 {ref:.1f} dB, -3 dB band {band[0]:.0f}-{band[-1]:.0f} Hz, "
          f"snr(>300 Hz) {snr:.1f} dB, rest {10 * np.log10(max(rest, 1e-18)):.1f} ({path.replace(chr(92), '/').split('/')[-1]}, {rate} Hz)")


if __name__ == "__main__":
    main()
