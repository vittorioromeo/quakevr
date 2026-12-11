#!/usr/bin/env python3
# make_drill_sounds.py -- the drill's sounds (drillgun, ROUND28 "drill"), synthesised here from nothing (no recordings):
# a heavy two-stroke motor (a pulse train at its firing rate through a resonant body, its exhaust's crackle) and the
# step bit's grind (bands of noise driven by the bit's turn, the motor bogging under the load).
#
# Usage: python Misc/quakevr/make_drill_sounds.py [output folder]   (default quakevr/sound/vr)
#
#   drill_start.wav       the cord's pull catching: the motor coughs, races, settles; then the idle's loop (cue)
#   drill_idle.wav        idling, the bit still (a loop, ~38 firings a second: a bigger, slower motor than the saw's)
#   drill_run.wav         the trigger held, the bit spinning free: the motor up and a gear whine (a loop)
#   drill_grind.wav       the bit in flesh: the motor loaded, a wet churn (a loop)
#   drill_bore.wav        the bit in stone, brick, wood: the motor straining, a gritty rasp, chips (a loop)
#   drill_bore_metal.wav  the bit on metal: a screech and a ring over the strain (a loop)
#   drill_bind.wav        the bit bound in a tough foe: a thunk and the motor bogging (one shot)
# The pull and the stall are the chainsaw's (the same cord).

import os
import sys

import numpy as np

from make_chainsaw_sounds import RATE, fades, soft_limit, write_wav

RNG = np.random.default_rng(1211)


def t_of(seconds):
    return np.arange(int(seconds * RATE)) / RATE


def lowpass(x, cutoff):
    a = np.exp(-2.0 * np.pi * cutoff / RATE)
    y = np.empty_like(x)
    acc = 0.0
    for i, v in enumerate(x):
        acc = (1.0 - a) * v + a * acc
        y[i] = acc
    return y


def bandpass(x, lo, hi):
    return lowpass(x, hi) - lowpass(x, lo)


def resonator(x, freq, q):
    """A two-pole resonance (the motor's body)."""
    w = 2.0 * np.pi * freq / RATE
    r = np.exp(-w / (2.0 * q))
    b1, b2 = 2.0 * r * np.cos(w), -r * r
    y = np.zeros_like(x)
    y1 = y2 = 0.0
    for i, v in enumerate(x):
        y0 = v + b1 * y1 + b2 * y2
        y[i] = y0
        y2, y1 = y1, y0
    return y * (1.0 - r)


def motor(seconds, rate_hz, wobble=0.03, load=0.0):
    """A pulse train at rate_hz (each firing a decaying thump, its timing wobbling), through the body's resonances."""
    n = int(seconds * RATE)
    x = np.zeros(n)
    rate = rate_hz if np.ndim(rate_hz) else np.full(n, float(rate_hz))
    phase = 0.0
    for i in range(n):
        phase += rate[i] * (1.0 + wobble * RNG.standard_normal() * 0.3) / RATE
        if phase >= 1.0:
            phase -= 1.0
            x[i] = 1.0 + 0.25 * RNG.standard_normal()
    pulse = np.exp(-np.arange(int(0.012 * RATE)) / (0.0025 * RATE))
    x = np.convolve(x, pulse)[:n]
    body = resonator(x, 95.0, 4.0) * 3.0 + resonator(x, 240.0, 6.0) * 1.6 + resonator(x, 610.0, 8.0) * 0.5
    crackle = bandpass(RNG.standard_normal(n), 1500.0, 5000.0) * np.convolve(x, np.ones(40) / 40)[:n] * (0.6 + load)
    y = body + crackle
    return y / (np.max(np.abs(y)) + 1e-9)


def loopable(y, xfade=0.08):
    """The tail crossfaded into the head: a seamless loop."""
    k = int(xfade * RATE)
    head, tail = y[:k], y[-k:]
    w = np.linspace(0.0, 1.0, k)
    body = y[k:].copy()
    body[-k:] = tail * (1.0 - w) + head * w
    return body


def norm(y, peak=0.8):
    return y / (np.max(np.abs(y)) + 1e-9) * peak


def grind(seconds, bands, turn_hz, depth):
    n = int(seconds * RATE)
    noise = sum(bandpass(RNG.standard_normal(n), lo, hi) * g for lo, hi, g in bands)
    t = t_of(seconds)[:n]
    mod = 1.0 + depth * np.sin(2.0 * np.pi * turn_hz * t) * np.sin(2.0 * np.pi * 2.3 * t + 1.0)
    return noise * mod


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    out_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join(here, '..', '..', 'quakevr', 'sound', 'vr')
    files = {}
    idle = norm(loopable(motor(2.2, 38.0)), 0.55)
    # The start: a few coughs, a race to 70 Hz, down to the idle.
    t = t_of(1.6)
    race = 38.0 + 34.0 * np.exp(-((t - 0.55) / 0.35) ** 2) * (t > 0.25)
    coughs = motor(1.6, race, wobble=0.12) * np.clip(t / 0.25, 0.2, 1.0)
    start = np.concatenate([norm(coughs, 0.75), idle])
    files["drill_start.wav"] = (fades(start, 0.003, 0.0), int(len(coughs)))
    files["drill_idle.wav"] = (idle, 0)
    run_m = motor(2.0, 72.0, load=0.2)
    whine = np.sin(2.0 * np.pi * 860.0 * t_of(2.0)) * 0.08 + np.sin(2.0 * np.pi * 1720.0 * t_of(2.0)) * 0.03
    files["drill_run.wav"] = (norm(loopable(run_m + whine[:len(run_m)]), 0.7), 0)
    load_m = motor(2.0, 58.0 + 5.0 * np.sin(2.0 * np.pi * 1.7 * t_of(2.0)), wobble=0.08, load=0.6)
    churn = grind(2.0, [(120.0, 600.0, 1.0), (600.0, 1800.0, 0.4)], 14.0, 0.6)
    files["drill_grind.wav"] = (norm(loopable(load_m * 0.8 + norm(churn, 0.5)), 0.8), 0)
    rasp = grind(2.0, [(500.0, 2500.0, 1.0), (2500.0, 7000.0, 0.5)], 18.0, 0.5)
    chips = (RNG.random(len(rasp)) > 0.9993) * RNG.standard_normal(len(rasp)) * 4.0
    chips = bandpass(np.convolve(chips, np.exp(-np.arange(200) / 30.0))[:len(rasp)], 1200.0, 6000.0)
    files["drill_bore.wav"] = (norm(loopable(load_m * 0.7 + norm(rasp, 0.55) + norm(chips, 0.3)), 0.8), 0)
    tt = t_of(2.0)
    screech = np.sin(2.0 * np.pi * (2900.0 + 180.0 * np.sin(2.0 * np.pi * 3.1 * tt)) * tt) * 0.25
    ring = np.sin(2.0 * np.pi * 4700.0 * tt) * 0.08 * (1.0 + np.sin(2.0 * np.pi * 7.0 * tt))
    hiss = grind(2.0, [(3000.0, 9000.0, 1.0)], 22.0, 0.4)
    files["drill_bore_metal.wav"] = (norm(loopable(load_m * 0.6 + screech + ring + norm(hiss, 0.3)), 0.8), 0)
    bog = motor(0.7, 58.0 * np.exp(-t_of(0.7) / 0.5) + 18.0, wobble=0.1, load=0.4)
    thunk = resonator(np.concatenate([np.ones(30), np.zeros(len(bog) - 30)]), 70.0, 3.0) * 30.0
    files["drill_bind.wav"] = (fades(norm(bog * 0.7 + norm(thunk, 0.8)), 0.002, 0.15), None)
    for name, (y, loop) in files.items():
        write_wav(os.path.join(out_dir, name), soft_limit(y), loop)
        print('%s: %.2f s%s' % (name, len(y) / RATE, '' if loop is None else ', loop from %d' % loop))


if __name__ == '__main__':
    main()
