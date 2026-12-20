"""gunsound_test.py -- the burst rifle's round as you hear it (Quake/vr/vr_gunsfx.cpp's shots: archive or ROUND28
"gunsound"): it was a thin crack recorded downrange, played on a hand's channel that the gunfire layers never followed
(no thump, no action, no tail sized to the room: "only reverb"). One game (the kit's run.sh, VR mock, -Sound into the
dummy device, -RealTime: the captures follow the audio device's clock), volume 0.2 (the bus limiter idle), game-time
captures (vr_snd_capture_game) of your shotgun (CHAN_WEAPON), your burst round (CHAN_HAND, as QC VR_FireBurstRound
plays it) and a grunt's round 3 m ahead (CHAN_AUTO, as army_burst_round), in vrtesthall. Checks, from the WAVs:
- your burst round's loudest 50 ms within 6 dB of your shotgun's (before the fix: 8.8 dB under);
- its body: the share of its energy under 200 Hz at least 25% (before: 6%, after 71%);
- a grunt's round at 3 m within 10 dB of your shotgun (before: 12.8 dB under).
    python Misc/quakevr/gunsound_test.py <agent> [--kit C:/OHWorkspace/qvr-kit]
Prints "PASS/FAIL <what>" lines and "gunsound_test: N passed, M failed".
"""
import argparse
import os
import subprocess
import wave

import numpy as np

# Git's bash on Windows (a plain "bash" may be WSL's, which cannot run the kit).
BASH = "C:/Program Files/Git/bin/bash.exe" if os.path.exists("C:/Program Files/Git/bin/bash.exe") else "bash"
NAME = "gunsound_test"


def capture(tag, play):
    return [f"vr_snd_capture_game 1.3 {NAME}_{tag}", play, f"vr_waitprint 150 capture_game_{NAME}_{tag}.wav", "wait5"]


def levels(path):
    w = wave.open(path)
    rate = w.getframerate()
    x = np.frombuffer(w.readframes(w.getnframes()), "<i2").astype(np.float64).reshape(-1, 2) / 32768
    p = (x[:, 0] ** 2 + x[:, 1] ** 2) * 0.5
    n = int(rate * 0.05)
    c = np.concatenate([[0], np.cumsum(p)])
    loud = 10 * np.log10(np.max((c[n:] - c[:-n]) / n) + 1e-20)
    mono = x.mean(axis=1)
    spec = np.abs(np.fft.rfft(mono)) ** 2
    fr = np.fft.rfftfreq(len(mono), 1 / rate)
    return loud, spec[fr < 200].sum() / max(spec.sum(), 1e-20)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("--kit", default="C:/OHWorkspace/qvr-kit")
    a = ap.parse_args()
    steps = ["map vrtesthall", "wait15", "god", "notarget", "ambient_level 0", "bgmvolume 0", "volume 0.2", "wait30"]
    steps += capture("sg", "vr_snd_play_own weapons/guncock.wav 1 1")
    steps += capture("burst", "vr_snd_play_own vr/burst2.wav 8 1")
    steps += capture("grunt", "vr_snd_play_dir vr/burst2.wav 0 0 3 1 1 0")
    steps += ["echo GUNSOUND_DONE", "toggleconsole", "quit"]
    run = subprocess.run([BASH, f"{a.kit}/run.sh", a.agent, "-Sound", "-RealTime", "-Script", ";".join(steps), "-Filter",
                          f"capture_game_{NAME}|GUNSOUND_DONE|ERROR|TIMEOUT|exit=", "-QuitOn", "GUNSOUND_DONE",
                          "-Timeout", "180"], capture_output=True, text=True)
    print(run.stdout[-1500:])
    folder = f"{a.kit}/bases/{a.agent}/qbase/quakevr/sound_tests"
    passed = failed = 0

    def check(ok, what):
        nonlocal passed, failed
        print(f"{'PASS' if ok else 'FAIL'} {what}")
        passed, failed = passed + ok, failed + (not ok)

    got = {}
    for tag in ("sg", "burst", "grunt"):
        path = f"{folder}/capture_game_{NAME}_{tag}.wav"
        if os.path.exists(path) and os.path.getmtime(path) > __import__("time").time() - 600:
            got[tag] = levels(path)
    check(len(got) == 3, f"the three captures made ({len(got)} of 3)")
    if len(got) == 3:
        sg, burst, grunt = got["sg"], got["burst"], got["grunt"]
        check(burst[0] - sg[0] > -6, f"your burst round within 6 dB of your shotgun ({burst[0] - sg[0]:+.1f} dB)")
        check(burst[1] >= 0.25, f"your burst round's body: {burst[1] * 100:.0f}% of it under 200 Hz (25% or more)")
        check(grunt[0] - sg[0] > -10, f"a grunt's round at 3 m within 10 dB of your shotgun ({grunt[0] - sg[0]:+.1f} dB)")
    print(f"{NAME}: {passed} passed, {failed} failed")


main()
