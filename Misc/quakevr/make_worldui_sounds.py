#!/usr/bin/env python3
# make_worldui_sounds.py -- the maps' world UI panels' sounds (func_vr_worldui, vr_worldui.cpp; menupause, his words
# 2026-12-03: "I would prefer some sort of a computer click or beep sound when you are pressing the menus widgets in the
# world, but keep the normal menu sounds the same just for the world UI panels"):
#   quakevr/sound/vr/worldui_move.wav    a row or a widget pointed at: a faint terminal tick
#   quakevr/sound/vr/worldui_select.wav  a press: a short two-tone computer beep, up
#   quakevr/sound/vr/worldui_adjust.wav  a value stepped or toggled: a key's click with a tiny blip
#   quakevr/sound/vr/worldui_deny.wav    refused: a low square buzz, two short pulses
# The menu's own sounds (misc/menu1..3.wav, doors/basetry.wav) are swapped for these while a world panel is the menu
# acted on (S_LocalSound: VR_MenuLocalSound, vr_menuui.cpp). Synthesized: no recordings.
#
# Usage: python make_worldui_sounds.py [<game dir>]   (default: ../../quakevr)

import math
import os
import random
import sys

import genguard
import make_flashlight as fl

RATE = fl.RATE


def env(t, attack, decay):
    """A fast rise and an exponential fall (seconds)."""
    return (t / attack if t < attack else 1.0) * math.exp(-max(0.0, t - attack) / decay)


def tone(freq, seconds, square=0.0, attack=0.002, decay=0.03):
    """A sine with some of a square's edge (square 0..1), shaped by env."""
    out = []
    for i in range(int(RATE * seconds)):
        t = i / RATE
        s = math.sin(2.0 * math.pi * freq * t)
        sq = 1.0 if s >= 0.0 else -1.0
        out.append(((1.0 - square) * s + square * sq * 0.6) * env(t, attack, decay))
    return out


def mix(*parts):
    """Parts (start seconds, samples, level) laid over each other."""
    n = max(int(at * RATE) + len(s) for at, s, _ in parts)
    out = [0.0] * n
    for at, s, level in parts:
        o = int(at * RATE)
        for i, x in enumerate(s):
            out[o + i] += x * level
    return out


def tick(seed):
    """A small relay's tick: a few samples of filtered noise."""
    rng = random.Random(seed)
    out, lp = [], 0.0
    for i in range(int(RATE * 0.012)):
        t = i / RATE
        lp += 0.55 * (rng.uniform(-1.0, 1.0) - lp)
        out.append(lp * math.exp(-t / 0.0025))
    return out


def finish(samples, peak):
    top = max(1e-6, max(abs(x) for x in samples))
    fade = int(RATE * 0.004)
    out = [x * peak / top for x in samples]
    for i in range(min(fade, len(out))):
        out[-1 - i] *= i / fade
    return out


def move():
    return finish(mix((0.0, tick(31), 1.0), (0.0, tone(3200.0, 0.025, 0.2, decay=0.006), 0.35)), 0.35)


def select():
    return finish(mix((0.0, tick(32), 0.6),
                      (0.002, tone(1320.0, 0.06, 0.35, decay=0.04), 1.0),
                      (0.055, tone(1980.0, 0.08, 0.35, decay=0.05), 1.0)), 0.6)


def adjust():
    return finish(mix((0.0, tick(33), 1.0), (0.004, tone(2400.0, 0.03, 0.3, decay=0.012), 0.6)), 0.5)


def deny():
    return finish(mix((0.0, tone(196.0, 0.07, 0.9, decay=0.08), 1.0),
                      (0.09, tone(165.0, 0.09, 0.9, decay=0.08), 1.0)), 0.55)


def main(args):
    here = os.path.dirname(os.path.abspath(__file__))
    game = args[0] if args else os.path.join(here, "..", "..", "quakevr")
    sounds = os.path.join(game, "sound", "vr")
    makers = (("worldui_move", move), ("worldui_select", select), ("worldui_adjust", adjust), ("worldui_deny", deny))
    guard = genguard.Guard("make_worldui_sounds.py", [os.path.join(sounds, n + ".wav") for n, _ in makers])
    os.makedirs(sounds, exist_ok=True)
    for name, make in makers:
        wav = os.path.join(sounds, name + ".wav")
        if wav in guard.kept:
            continue
        fl.write_wav(wav, make())
        print("%s.wav -> %s" % (name, os.path.normpath(wav)))
    guard.finish()


if __name__ == "__main__":
    main(sys.argv[1:])
