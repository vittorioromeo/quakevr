#!/usr/bin/env python3
# make_sounds.py -- generates Quake VR's own synthesised sounds (quakevr/sound/vr/):
#   headshot.wav  a headshot's confirmation (vr_headshot_sound): meaty -- a crack, a helmet dink, a low
#                 punch and a wet crunch of bone; short, so that it cuts through gunfire
#   shell_tink1..3.wav  a spent shotgun shell landing (vr_shells.cpp): a brass ring, a plastic tock and
#                 a softer second bounce
#   shell_plip1..3.wav  a spent shell dropping into water (vr_shells.cpp): the recorded plips (plip1, plip3,
#                 plip4, below) pitched up, for a smaller thing going in, their tails shortened
#   shove.wav, bash.wav, bash_parry.wav, parry.wav  melee contacts other than blows (vr_bash_sound): a
#                 shove (a whoosh into a thud), a weapon bash (a dull clang on a thud), a parry-bash (a
#                 scrape and ring over the bash) and a parry (a bright ring of steel)
#   counter_open.wav, counter.wav  counter-attacks (vr_counter_sound; QC vr_melee.qc): the window opening after a
#                 parry (a blade drawn off into a high ring) and a counter landing (a crack, a deep boom, a sting of
#                 steel), over the attack's own sound
#   dummy_windup.wav  the training dummy winding up a blow (vr_dummy_attacks; QC vr_dummy.qc): two clacks and a
#                 rising, growling swell, the tell before its blow
#   grenade_fuse.wav, grenade_tick.wav  a caught grenade (QC vr_grenade.qc): lit (the lever's clink and a fuse's
#                 crackling fizz), and its ticks, faster and faster until it goes off
#   grenade_pouch.wav, grenade_pin.wav  hand grenades (QC vr_grenade.qc): one taken from the pouch or put back (the
#                 leather's rustle and flap, iron knocking on iron), and its pin pulled (a rasp, then the ring's ping)
#   reload_pouch.wav, reload_empty.wav  immersive reloading (QC vr_reload.qc): a shell taken from the front ammo pouch
#                 or put back (a dry rustle, shells knocking), and the pouch found empty (soft pats on flat leather); (the
#                 shell pushed into the shotgun's port, reload_shell_in*.wav: recorded, cut by make_reload_shell_sounds.py)
#   reload_blocked.wav, reload_full.wav  a shell held to a full shotgun (the gate's dry click: it won't open), and the
#                 last shell in (the tube full: a heavier double knock)
#   pack_full.wav  a box put away while full up of it (QC vr_carry.qc VR_Carry_FullCue): a dull falling double pat on a
#                 stuffed pack
#   reload_mag_in.wav, reload_mag_out.wav  a magazine seated in its gun (a slide, the catch's click, a metal clack) and
#                 let go of (the catch's click, a falling scrape)
#   torch_pull.wav, torch_out.wav, torch_light.wav, torch_hit.wav  wall torches (QC vr_walltorch.qc): pulled out of
#                 its holder (a wooden scrape and a knock), its fire going out (a puff and a hiss), fire catching (a
#                 whoosh and crackles), a burning torch's blow (a burst of flame)
#   nail_sizzle1..2.wav  a nail turning into a lava nail in a torch's flame (QC vr_burning.qc, vr_burn_nail_sound): a
#                 very short fizz (a bright hiss snapping on and falling in pitch as it dies, a pop or two); two, apart
#   sync_beep.wav  the highlight log's sync mark (vr_highlights.cpp): a 1 kHz tone, 0.25 s
#   gadget_tap.wav, gadget_tap_on.wav  the wrist gadget's screen tap registering (vr_gadget.cpp tapFeedback,
#                 vr_bullettime_tap_sound): a double tap's first (a short, dry electronic tick, 40 ms) and the tap that
#                 starts or stops bullet time (two quick rising blips, brighter, 0.11 s)
#   visor_boot.wav  the flatscreen visor booting (vr_visor.cpp bootSound, vr_flat_visor_boot_seq): a power-up, 1 s, timed
#                 to the boot's steps: a hum rising, a whine charging, crackle and blips as the panels glitch in, a double
#                 blip as the sweep starts
#   grapple_reel.wav, grapple_taut.wav, grapple_unreel.wav  the grappling hook (QC vr_grapple.qc): the reel winding in
#                 (a ratchet's clicks over a whirr, played back to back while it reels), the rope snapping taut (a low
#                 twang, a chink) and the unreel paying it out (the ratchet backwards: reversed clicks, lighter, quicker)
#   (the ogres' chainsaw's saw_*.wav: recorded, cut by make_chainsaw_sounds.py)
#   pommel1..3.wav  a pommel, a hilt or a gun's butt striking (QC vr_melee.qc VR_Melee_HitSound): a blunt knock,
#                 short and dry, apart from the blades' cuts and the punches; three, a little apart in pitch
#   slap1..3.wav  an open hand's slap landing (QC vr_melee.qc VR_Melee_HitSound, vr_melee_slap): the sharp crack of
#                 skin on skin, the palm then the fingers, over a light smack of flesh; a little apart in pitch
#   slap_whoosh1..2.wav  an open hand swung to slap (QC vr_melee.qc VR_Melee_Whoosh): a light, quick swish of air, a
#                 hand's not a blade's (the knights' swings that punches and swords whoosh with); two, taken in turn
#   (the grunts' burst rifles' burst1..3.wav: recorded, cut by make_burst_sounds.py)
#   crowbar_hit1..3.wav, crowbar_wall1..2.wav  the crowbar (QC vr_crowbar.qc): its blow landing on a body (a steel bar's
#                 dull tonk, its ring stopped by the flesh, over a meaty smack) and on a wall (a hard clack of steel on
#                 stone and the bar ringing on); a little apart in pitch
#   rock1..3.wav, brick1..3.wav  a rock's thud and a brick's clack (QC vr_debris.qc): landing, knocked, thrown into
#                 something or struck with; three each, a little apart in pitch
#   swim_soft1..3.wav, swim_hard1..3.wav  a hand's swimming stroke under water (vr_physics.cpp strokeFeedback): water
#                 pushed aside, made from the recorded sloshes (slosh1..3.wav, read from the output folder): slowed,
#                 muffled, swelling in gently, with a few low bubbles; the brisk strokes' (_hard) quicker and brighter
#   squish1..4.wav, squish_s1..4.wav  a gib landing or sticking (QC vr_carry.qc VR_Gib_Touch, vr_smallgibs.qc;
#                 vr_physsound.cpp's flesh): a wet slap, a soft low thud and the squelch of bubbles popping in it; the
#                 small gibs' (_s) higher, shorter and lighter
#
# The water sounds in the same folder (splash_small*, splash_big*, splash_out*, plip*, slosh*, stroke*) are not
# made here: they are recordings (docs/vr-port/CREDITS.md), kept in the repository as they are.
#
# Usage: python Misc/quakevr/make_sounds.py [output sound folder [names of the headshot/melee sounds...]]

import math
import os
import random
import struct
import sys

RATE = 22050


def write_wav(path, samples):
    data = b"".join(struct.pack("<h", max(-32767, min(32767, int(s * 32767)))) for s in samples)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVE")
        f.write(b"fmt " + struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * 2, 2, 16))
        f.write(b"data" + struct.pack("<I", len(data)) + data)


class OnePole:
    """A one-pole low-pass at `cutoff` Hz (high-pass: the input minus it)."""

    def __init__(self, cutoff):
        self.a = 1.0 - math.exp(-2 * math.pi * cutoff / RATE)
        self.y = 0.0

    def __call__(self, x):
        self.y += self.a * (x - self.y)
        return self.y


def headshot():
    """Meaty, in layers: a sharp crack, a short helmet dink (inharmonic partials, dropping a
    little in pitch), a low punch sweeping down, a mid thwack, and a wet crunch of bone (grains of
    band-passed noise) tailing off; soft-clipped together for weight."""
    rng = random.Random(7)
    n = int(RATE * 0.42)
    crack_hp = OnePole(2500)
    thwack_lp, thwack_hp = OnePole(900), OnePole(250)
    crunch_lp, crunch_hp = OnePole(2200), OnePole(500)
    wet_lp = OnePole(700)
    grain = 0.0
    phase_punch = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)

        # The crack: 3 ms of bright noise.
        crack = (noise - crack_hp(noise)) * math.exp(-t / 0.003)

        # The dink: a struck helmet, partials that die fast (the high ones faster).
        drop = 1.0 - 0.06 * min(1.0, t / 0.08)
        dink = 0.0
        for f, amp, decay in ((1870, 0.55, 0.050), (2960, 0.45, 0.040), (4630, 0.30, 0.028), (6310, 0.18, 0.018)):
            dink += amp * math.sin(2 * math.pi * f * drop * t) * math.exp(-t / decay)
        dink *= min(1.0, t / 0.0008)

        # The punch: a sine sweeping 130 -> 50 Hz.
        phase_punch += 2 * math.pi * (50 + 80 * math.exp(-t / 0.03)) / RATE
        punch = math.sin(phase_punch) * math.exp(-t / 0.09) * min(1.0, t / 0.002)

        # The thwack: mid-band noise, 60 ms.
        thwack = thwack_hp(thwack_lp(noise)) * math.exp(-t / 0.035)

        # The crunch: sparse grains of band-passed noise, thinning out.
        if rng.random() < 0.035 * math.exp(-t / 0.08):
            grain = rng.uniform(0.5, 1.0) * (1 if rng.random() < 0.5 else -1)
        grain *= 0.93
        crunch_in = grain + noise * 0.15
        crunch = (crunch_lp(crunch_in) - crunch_hp(crunch_lp.y)) * math.exp(-t / 0.11) * min(1.0, t / 0.006)

        # The wet tail: low noise, swelling slightly after the hit.
        wet = wet_lp(noise) * (t / 0.02) * math.exp(-t / 0.05) * 0.6 if t < 0.3 else 0.0

        s = crack * 0.9 + dink * 0.5 + punch * 1.1 + thwack * 1.6 + crunch * 1.4 + wet * 1.2
        out.append(math.tanh(s * 1.6))
    peak = max(abs(s) for s in out)
    fade = int(RATE * 0.02)
    return [s * 0.97 / peak * (min(1.0, (n - i) / fade)) for i, s in enumerate(out)]


def shell_tink(pitch, seed):
    """A spent shotgun shell dropping on stone: the brass head's bright ring (inharmonic partials,
    the high ones dying first), a hollow plastic tock of the hull and a tiny click, with a second,
    softer bounce 60-90 ms later. Quiet and short: vr_shells.cpp plays it at the shell."""
    rng = random.Random(seed)
    n = int(RATE * 0.26)
    out = [0.0] * n
    second = rng.uniform(0.06, 0.09)
    for at, level in ((0.0, 1.0), (second, rng.uniform(0.3, 0.45))):
        click_hp = OnePole(3000)
        tock_lp, tock_hp = OnePole(1600), OnePole(500)
        for i in range(int(RATE * 0.16)):
            j = int(at * RATE) + i
            if j >= n:
                break
            t = i / RATE
            noise = rng.uniform(-1, 1)
            click = (noise - click_hp(noise)) * math.exp(-t / 0.0007)
            ring = 0.0
            for f, amp, decay in ((3350, 0.5, 0.045), (5230, 0.35, 0.03), (7480, 0.22, 0.018), (9910, 0.12, 0.01)):
                ring += amp * math.sin(2 * math.pi * f * pitch * t + f) * math.exp(-t / decay)
            ring *= min(1.0, t / 0.0004)
            tock = tock_hp(tock_lp(noise)) * math.exp(-t / 0.008) + \
                math.sin(2 * math.pi * 1150 * pitch * t) * math.exp(-t / 0.012) * 0.5
            out[j] += level * (click * 0.5 + ring * 0.55 + tock * 0.9)
    peak = max(abs(s) for s in out)
    fade = int(RATE * 0.02)
    return [s * 0.9 / peak * min(1.0, (n - i) / fade) for i, s in enumerate(out)]


# ---- Shared ---------------------------------------------------------------------------------


class VarLowPass:
    """A one-pole low-pass whose cutoff may change every sample."""

    def __init__(self):
        self.y = 0.0

    def __call__(self, x, cutoff):
        a = 1.0 - math.exp(-2 * math.pi * max(cutoff, 20.0) / RATE)
        self.y += a * (x - self.y)
        return self.y


def finish(out, peak_to=0.9, fade=0.02):
    """Normalized to `peak_to`, faded out over the last `fade` seconds."""
    peak = max(abs(s) for s in out) or 1.0
    n = len(out)
    f = int(RATE * fade)
    return [s * peak_to / peak * min(1.0, (n - i) / f) for i, s in enumerate(out)]


# ---- Melee feedback (QC vr_juice.qc VR_Bash, combat.qc VR_Parry; ROUND18.md (removed 2026-10-06; git history)) ---
# Each kind of contact has its own sound, apart from the blows' (fist and weapon hits keep Quake's):
# a shove is flesh and air (a whoosh into a heavy thud), a weapon bash is metal driven into a body (a
# dull clang on a thud), a parry is steel on steel (a bright ring), and a parry-bash (a bash right
# after a parry) is both: the blade's scrape and ring over the bash's clang and thud.


def partials(t, pitch, table):
    """A struck metal body: inharmonic sine partials (f, amp, decay), the high ones dying first."""
    return sum(a * math.sin(2 * math.pi * f * pitch * t + f) * math.exp(-t / d) for f, a, d in table)


def thud(t, phase, f0=45.0, f1=70.0, tau=0.13):
    """A heavy low body hit: a sine sweeping from f0 + f1 Hz down to f0 (the phase is carried)."""
    phase[0] += 2 * math.pi * (f0 + f1 * math.exp(-t / 0.035)) / RATE
    return math.sin(phase[0]) * math.exp(-t / tau) * min(1.0, t / 0.002)


def shove():
    """Both hands (or an open palm) shoving a body: a short whoosh of air rising into the push, a
    heavy low thud, and the slap of cloth and flesh (mid noise). No metal."""
    rng = random.Random(83)
    n = int(RATE * 0.55)
    hit = 0.075  # the whoosh leads into the contact
    air = VarLowPass()
    air_hp = OnePole(250)
    slap_lp, slap_hp = OnePole(2600), OnePole(400)
    body_lp = OnePole(260)
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        swell = (t / hit) ** 2 if t < hit else math.exp(-(t - hit) / 0.06)
        w = air(noise, 400 + 1600 * swell)
        w -= air_hp(w)
        whoosh = w * swell * 2.2
        s = whoosh
        if t >= hit:
            u = t - hit
            slap = (slap_lp(noise) - slap_hp(slap_lp.y)) * math.exp(-u / 0.025) * min(1.0, u / 0.001)
            body = body_lp(noise) * math.exp(-u / 0.09) * 2.5
            s += thud(u, phase, 42, 75, 0.14) * 1.3 + slap * 1.1 + body
        out.append(math.tanh(s * 1.5))
    return finish(out, 0.92)


def bash_weapon():
    """A weapon's guard driven into a body: a short whoosh, a dull clang (low, heavy metal partials
    that die fast: a gun's body or a blade's flat, not a ring) on a heavy thud."""
    rng = random.Random(89)
    n = int(RATE * 0.55)
    hit = 0.05
    air = VarLowPass()
    air_hp = OnePole(300)
    click_hp = OnePole(2500)
    body_lp = OnePole(300)
    phase = [0.0]
    table = ((310, 0.55, 0.12), (740, 0.5, 0.09), (1290, 0.4, 0.06), (1980, 0.3, 0.04), (2870, 0.2, 0.025))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        swell = (t / hit) ** 2 if t < hit else math.exp(-(t - hit) / 0.04)
        w = air(noise, 500 + 1500 * swell)
        w -= air_hp(w)
        s = w * swell * 1.4
        if t >= hit:
            u = t - hit
            click = (noise - click_hp(noise)) * math.exp(-u / 0.002)
            clang = partials(u, 1.0, table) * min(1.0, u / 0.0005)
            s += click * 0.7 + clang * 0.9 + thud(u, phase, 48, 80, 0.12) * 1.2 + body_lp(noise) * math.exp(-u / 0.07) * 1.8
        out.append(math.tanh(s * 1.4))
    return finish(out, 0.92)


def parry():
    """A blow caught on the blade: a sharp strike, a bright ring of steel (high inharmonic partials,
    long), and a short scrape of edge on edge."""
    rng = random.Random(97)
    n = int(RATE * 0.8)
    click_hp = OnePole(3500)
    scrape = VarLowPass()
    scrape_hp = OnePole(1800)
    table = ((1480, 0.45, 0.30), (2310, 0.55, 0.26), (3390, 0.45, 0.18), (4870, 0.3, 0.12), (6620, 0.2, 0.07),
             (8150, 0.1, 0.04))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        click = (noise - click_hp(noise)) * math.exp(-t / 0.0025)
        ring = partials(t, 1.0 - 0.01 * min(1.0, t / 0.3), table) * min(1.0, t / 0.0004)
        sc = scrape(noise, 2500 + 4000 * min(1.0, t / 0.08))
        sc -= scrape_hp(sc)
        sc *= math.exp(-t / 0.05) * (0.6 + 0.4 * math.sin(2 * math.pi * 55 * t))
        out.append(click * 0.9 + ring * 0.75 + sc * 1.2)
    return finish([math.tanh(s * 1.2) for s in out], 0.9)


def bash_parry():
    """A parry-bash (a bash right after a parry): the blade's scrape rising and its bright ring, over
    the bash's clang and a heavier thud."""
    rng = random.Random(101)
    n = int(RATE * 0.8)
    hit = 0.06
    shing = VarLowPass()
    shing_hp = OnePole(2000)
    click_hp = OnePole(3000)
    body_lp = OnePole(280)
    phase = [0.0]
    ring_table = ((1720, 0.4, 0.28), (2650, 0.5, 0.22), (3980, 0.35, 0.15), (5710, 0.2, 0.09))
    clang_table = ((330, 0.5, 0.13), (790, 0.45, 0.1), (1370, 0.35, 0.07), (2090, 0.25, 0.045))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        # The scrape: band noise sweeping up into the hit.
        sw = min(1.0, t / hit)
        sh = shing(noise, 2200 + 5000 * sw)
        sh -= shing_hp(sh)
        s = sh * (sw ** 2 if t < hit else math.exp(-(t - hit) / 0.03)) * 1.3
        if t >= hit:
            u = t - hit
            click = (noise - click_hp(noise)) * math.exp(-u / 0.002)
            ring = partials(u, 1.0, ring_table) * min(1.0, u / 0.0004)
            clang = partials(u, 1.0, clang_table) * min(1.0, u / 0.0005)
            s += click * 0.8 + ring * 0.6 + clang * 0.7 + thud(u, phase, 44, 85, 0.15) * 1.3 + \
                body_lp(noise) * math.exp(-u / 0.08) * 2.0
        out.append(math.tanh(s * 1.4))
    return finish(out, 0.92)


def counter_open():
    """A counter's window opening (a parry just caught a blow; QC vr_melee.qc VR_Counter_Open): after the parry's
    strike (a short silence: it follows the parry's ring, it doesn't mask it), the blade drawn off the enemy's -- a
    scrape rising fast -- into a clean, high ring gliding up a little: steel ready to strike back. Lighter than the
    parry, and nothing low (no hit)."""
    rng = random.Random(137)
    lead = 0.07  # after the parry's strike
    rise = 0.11  # the scrape, rising into the ring
    n = int(RATE * 0.6)
    scrape = VarLowPass()
    scrape_hp = OnePole(2200)
    table = ((2630, 0.5, 0.22), (3940, 0.45, 0.17), (5310, 0.3, 0.11), (7020, 0.15, 0.06))
    out = []
    for i in range(n):
        t = i / RATE - lead
        if t < 0:
            out.append(0.0)
            continue
        noise = rng.uniform(-1, 1)
        sw = min(1.0, t / rise)
        sc = scrape(noise, 2500 + 6000 * sw)
        sc -= scrape_hp(sc)
        s = sc * (sw ** 1.5 if t < rise else math.exp(-(t - rise) / 0.025)) * 1.1
        if t >= rise:
            u = t - rise
            ring = partials(u, 1.0 + 0.025 * min(1.0, u / 0.2), table) * min(1.0, u / 0.003)
            s += ring * 0.8
        out.append(s)
    return finish([math.tanh(s * 1.2) for s in out], 0.8)


def counter_hit():
    """A counter landing (a blow, a bash or a shove in the window after a parry; QC vr_melee.qc VR_Counter_Use),
    over the attack's own sound: a hard crack, a deep boom under it (lower and longer than the bash's thud) and a
    short bright sting of steel on top -- the heaviest hit there is, and the only one with both the boom and the
    ring."""
    rng = random.Random(139)
    n = int(RATE * 0.7)
    crack_hp = OnePole(1500)
    crack_lp = OnePole(6000)
    body_lp = OnePole(220)
    mid_lp, mid_hp = OnePole(1300), OnePole(300)
    phase = [0.0]
    sting = ((1830, 0.45, 0.16), (2760, 0.5, 0.12), (4150, 0.35, 0.08), (5930, 0.2, 0.05))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        crack = (crack_lp(noise) - crack_hp(crack_lp.y)) * math.exp(-t / 0.006)
        boom = thud(t, phase, 36, 95, 0.22)
        body = body_lp(noise) * math.exp(-t / 0.11)
        smack = (mid_lp(noise) - mid_hp(mid_lp.y)) * math.exp(-t / 0.04)  # the flesh and the weapon's body
        ring = partials(t, 1.0, sting) * min(1.0, t / 0.0005)
        out.append(math.tanh((crack * 1.4 + boom * 0.6 + body * 1.0 + smack * 6.0 + ring * 1.2) * 1.4))
    return finish(out, 0.95)


def dummy_windup():
    """The training dummy winding up a blow (QC vr_dummy.qc, vr_dummy_attacks): the tell, as its wind-up begins. Two
    hard clacks (the rifle taken up: wood and a little metal), then a rising, growling swell -- a low buzz gliding up an
    octave and a half under a rush of air -- that breaks off just before the blow. Nothing like the parry's or the
    counter's rings (no clean high partials): it says "now", and "coming", in 0.45 s."""
    rng = random.Random(151)
    n = int(RATE * 0.45)
    clacks = (0.0, 0.065)
    knock = ((420, 0.6, 0.03), (1130, 0.45, 0.018), (2350, 0.3, 0.01))
    click_hp = OnePole(1800)
    air = VarLowPass()
    air_hp = OnePole(350)
    buzz_lp = VarLowPass()
    phase = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        s = 0.0
        for k, c in enumerate(clacks):
            if t >= c:
                u = t - c
                click = (noise - click_hp(noise)) * math.exp(-u / 0.003)
                s += (click * 0.8 + partials(u, 1.0 - 0.12 * k, knock) * min(1.0, u / 0.0005)) * (1.0 - 0.25 * k)
        # The swell: from 0.08 s, rising to the end, then cut (a 15 ms fade).
        rise = max(0.0, min(1.0, (t - 0.08) / 0.34))
        if rise > 0.0:
            f = 70.0 * 2 ** (1.5 * rise)  # 70 Hz up an octave and a half
            phase += 2 * math.pi * f / RATE
            saw = 2.0 * ((phase / (2 * math.pi)) % 1.0) - 1.0
            buzz = buzz_lp(saw, 300 + 1500 * rise) * 0.9
            w = air(noise, 500 + 3500 * rise)
            w -= air_hp(w)
            s += (buzz + w * 1.6) * rise ** 1.6
        out.append(math.tanh(s * 1.6))
    return finish(out, 0.9, 0.015)


def pommel(pitch, seed):
    """A pommel, a hilt or a gun's butt knocked into a body: blunt, short and dry. A hard tick, a wooden knock (low
    inharmonic modes of a dense knob damped in a few tens of ms: no ring, unlike the bash's clang or the parry's
    steel), a crunch of flesh and a short low thump; no whoosh (the shove's and the bash's), tighter than a punch."""
    rng = random.Random(seed)
    n = int(RATE * 0.3)
    click_hp = OnePole(2200)
    crunch_lp, crunch_hp = OnePole(1500), OnePole(180)
    body_lp = OnePole(330)
    phase = [0.0]
    table = ((290, 0.8, 0.03), (640, 0.7, 0.02), (1090, 0.45, 0.012), (1650, 0.25, 0.007))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        click = (noise - click_hp(noise)) * math.exp(-t / 0.0015)
        knock = partials(t, pitch, table) * min(1.0, t / 0.0004)
        crunch = crunch_lp(noise)
        crunch -= crunch_hp(crunch)
        crunch *= math.exp(-t / 0.02)
        body = body_lp(noise) * math.exp(-t / 0.045)
        s = click * 0.6 + knock * 1.6 + crunch * 1.1 + thud(t, phase, 58 * pitch, 95 * pitch, 0.05) * 0.6 + body * 0.8
        out.append(math.tanh(s * 1.6))
    return finish(out, 0.92)


def slap(pitch, seed):
    """An open hand slapping a face or a body (QC vr_melee.qc, vr_melee_slap): skin on skin. A bright crack (high
    noise in a few ms: the palm, then the fingers a few ms after it), a short smack of flesh in the mids and a small
    light thump; no whoosh, no knock (a punch's and a pommel's), and a short room tail."""
    rng = random.Random(seed)
    n = int(RATE * 0.28)
    crack_hp, crack_lp = OnePole(1700 * pitch), OnePole(7000 * pitch)
    smack_lp, smack_hp = OnePole(2400 * pitch), OnePole(450 * pitch)
    tail_lp = OnePole(1100 * pitch)
    phase = [0.0]
    fingers = 0.0045 / pitch  # the fingers land after the palm
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        hi = crack_lp(noise - crack_hp(noise))
        env = math.exp(-t / 0.009) * min(1.0, t / 0.0004)
        if t >= fingers:
            u = t - fingers
            env += 0.6 * math.exp(-u / 0.007) * min(1.0, u / 0.0004)
        crack = hi * env
        smack = smack_lp(noise)
        smack -= smack_hp(smack)
        smack *= math.exp(-t / 0.026) * min(1.0, t / 0.001)
        tail = tail_lp(noise) * math.exp(-t / 0.05) * min(1.0, t / 0.004)
        s = crack * 2.2 + smack * 1.3 + thud(t, phase, 115 * pitch, 110 * pitch, 0.028) * 0.35 + tail * 0.25
        out.append(math.tanh(s * 1.4))
    return finish(out, 0.9)


def slap_whoosh(pitch, seed):
    """An open hand swung to slap (QC vr_melee.qc VR_Melee_Whoosh; vrfiringrange_2026-10-08_10-48-14): a light, quick
    swish of air, whether or not it lands. Lighter than the knights' blade swings a punch whooshes with: higher (a flat
    hand cuts the air, no blade's hum), shorter (the hand passes in a fifth of a second) and thinner; the air's band
    sweeps up as the hand comes past and falls away after it, with a little flutter of the fingers."""
    rng = random.Random(seed)
    n = int(RATE * 0.26)
    peak = 0.085 / pitch  # the hand passing closest
    air_lo, air_lo2, air_hi = VarLowPass(), VarLowPass(), VarLowPass()
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        swell = (t / peak) ** 2 if t < peak else math.exp(-(t - peak) / 0.045)
        centre = (600 + 1500 * swell) * pitch  # the band rising and falling with the hand
        lo = air_lo2(air_lo(noise, centre * 1.3), centre * 1.3)
        band = lo - air_hi(lo, centre * 0.5)
        flutter = 1.0 + 0.18 * math.sin(2 * math.pi * 34 * pitch * t + rng.uniform(-0.3, 0.3))
        out.append(math.tanh(band * swell * flutter * 4.0))
    return finish(out, 0.55)


def swim_stroke(source, pitch, seed, hard):
    """A hand pushing water aside as it swims (vr_physics.cpp strokeFeedback; vrfiringrange_2026-10-08_22-26-37: "sounds
    like moving water with your hands"; 2026-10-10: the noise swell it was "sounds more like melee swings"): water itself,
    not air. A recorded slosh (`source`, slosh1..4.wav: wading in shallow water) played slower and lower (`pitch`: the
    water's mass, heard through water) and muffled (a two-pole low-pass: no airy hiss, no whoosh) is the texture: its
    loudness evened out (over 50 ms: its gurgles and churning kept, its splashes' sharp edges rounded off) and laid on
    a stroke's own shape, swelling in gently (a raised-cosine onset, no transient) and rolling off, with a few low
    bubbles shed from the fingers (decaying sines chirping up softly, as bubbles ring). `hard`: a brisk stroke's, a
    little brighter, quicker to swell and shorter, more bubbles; else a gentle one's, darker, slower and longer."""
    rng = random.Random(seed)
    src = pitched(read_wav(source), pitch)
    n = min(len(src), int(RATE * (0.62 if hard else 0.75)))
    cut = 850.0 if hard else 520.0
    lp1, lp2, hp = OnePole(cut), OnePole(cut), OnePole(70.0)
    y = []
    for i in range(n):
        v = lp2(lp1(src[i]))
        y.append(v - hp(v))  # (no rumble under it)
    # Its loudness over 50 ms (centred), to even it out.
    w = int(RATE * 0.05)
    acc = [0.0]
    for v in y:
        acc.append(acc[-1] + v * v)
    level = [math.sqrt((acc[min(n, i + w // 2)] - acc[max(0, i - w // 2)]) / w) for i in range(n)]
    floor = max(level) * 0.05
    onset = 0.09 if hard else 0.15   # (the old noise swell's half came in 20-25 ms: a swing's)
    decay = 0.16 if hard else 0.22
    bubbles = []
    for _ in range(6 if hard else 4):
        at = rng.uniform(0.06, 0.4 if hard else 0.5)
        f0 = rng.uniform(260.0, 700.0 if hard else 520.0)
        bubbles.append((at, f0, rng.uniform(0.02, 0.045), rng.uniform(0.3, 0.7), rng.uniform(3.0, 8.0)))
    out = []
    for i in range(n):
        t = i / RATE
        texture = math.tanh(0.6 * y[i] / max(level[i], floor)) / 0.6
        shape = 0.5 - 0.5 * math.cos(math.pi * t / onset) if t < onset else math.exp(-(t - onset) / decay)
        bub = 0.0
        for at, f0, d, amp, rise in bubbles:
            u = t - at
            if 0.0 <= u < d * 6:
                bub += amp * math.sin(2 * math.pi * f0 * (u + rise * u * u)) * math.exp(-u / d) * min(1.0, u / 0.006)
        out.append(shape * (texture + 0.25 * bub))
    return finish(out, 0.75 if hard else 0.65, 0.05)


# ---- The crowbar (QC vr_crowbar.qc; docs/vr-port/archive/ROUND21.md, "The crowbar"): a hexagonal steel bar 67 cm long rings
# with a free bar's bending modes (1 : 2.76 : 5.40 : 8.93 : 13.3 over about 200 Hz), a pair of each a few hertz apart (the
# hook and the chisel make the bar a little uneven: a slow beat). On a body the flesh stops the ring in a few tens of ms,
# under a smack and a crunch; on a wall it rings on after a hard clack and a spray of grit.

CROWBAR_MODES = (1.0, 2.756, 5.404, 8.933, 13.34)


def crowbar_modes(t, pitch, amps, decays, f0=205.0):
    s = 0.0
    for k, (r, a, d) in enumerate(zip(CROWBAR_MODES, amps, decays)):
        f = f0 * r * pitch
        s += a * math.exp(-t / d) * (math.sin(2 * math.pi * f * t + k) + 0.6 * math.sin(2 * math.pi * (f + 3.0 + k) * t))
    return s


def crowbar_hit(pitch, seed):
    """The crowbar landing on a body: a click, the bar's modes damped fast, a smack and a crunch, a low thump."""
    rng = random.Random(seed)
    n = int(RATE * 0.38)
    click_hp = OnePole(2600)
    crunch_lp, crunch_hp = OnePole(1800), OnePole(240)
    smack_lp = OnePole(900)
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        click = (noise - click_hp(noise)) * math.exp(-t / 0.0012)
        ring = crowbar_modes(t, pitch, (0.55, 0.7, 0.45, 0.25, 0.12), (0.08, 0.055, 0.035, 0.02, 0.012))
        ring *= min(1.0, t / 0.0003)
        crunch = crunch_lp(noise)
        crunch -= crunch_hp(crunch)
        crunch *= math.exp(-t / 0.028)
        smack = smack_lp(noise) * math.exp(-t / 0.018)
        s = click * 0.5 + ring * 0.9 + crunch * 1.2 + smack * 0.9 + thud(t, phase, 55 * pitch, 90 * pitch, 0.07) * 0.9
        out.append(math.tanh(s * 1.5))
    return finish(out, 0.92)


def crowbar_wall(pitch, seed):
    """The crowbar striking a wall: a hard clack, grit, and the bar ringing on (its high modes dying first)."""
    rng = random.Random(seed)
    n = int(RATE * 0.95)
    click_hp = OnePole(3500)
    grit_lp, grit_hp = OnePole(6000), OnePole(1200)
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        click = (noise - click_hp(noise)) * math.exp(-t / 0.0018)
        grit = grit_lp(noise)
        grit -= grit_hp(grit)
        grit *= math.exp(-t / 0.02) * (0.6 + 0.4 * rng.random())
        ring = crowbar_modes(t, pitch, (0.35, 0.8, 0.65, 0.45, 0.3), (0.42, 0.33, 0.22, 0.14, 0.08))
        ring *= min(1.0, t / 0.0002)
        s = click * 0.9 + grit * 0.8 + ring * 0.75
        out.append(math.tanh(s * 1.3))
    return finish(out, 0.9, 0.08)


# ---- Rocks and bricks (QC vr_debris.qc; docs/vr-port/archive/ROUND21.md, "Rocks and bricks"): a piece landing, knocked,
# thrown into something, or struck with. Stone is dense and dead: a sharp tick of grit, a low knock whose few modes die
# in a few tens of ms, a short scatter of grit after. Fired clay rings a little: a brighter, hollower clack, its modes
# higher and longer, less low end.


def stone_knock(pitch, seed, brick):
    rng = random.Random(seed)
    n = int(RATE * (0.32 if brick else 0.28))
    click_hp = OnePole(2600 if brick else 1800)
    grit_lp, grit_hp = OnePole(5200), OnePole(900)
    body_lp = OnePole(420 if brick else 260)
    phase = [0.0]
    if brick:
        table = ((780, 0.8, 0.028), (1330, 0.75, 0.022), (2110, 0.5, 0.016), (3050, 0.3, 0.01), (470, 0.4, 0.02))
    else:
        table = ((210, 0.9, 0.022), (390, 0.8, 0.016), (640, 0.5, 0.011), (1120, 0.3, 0.007), (1900, 0.15, 0.004))
    table = tuple((f * rng.uniform(0.95, 1.05), a, d) for f, a, d in table)
    # A few grains of grit scattering after the knock.
    grains = [(rng.uniform(0.012, 0.09), rng.uniform(0.15, 0.5)) for _ in range(rng.randint(4, 7))]
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        click = (noise - click_hp(noise)) * math.exp(-t / (0.0009 if brick else 0.0012))
        knock = partials(t, pitch, table) * min(1.0, t / 0.0003)
        body = body_lp(noise) * math.exp(-t / (0.02 if brick else 0.035))
        g = grit_lp(noise)
        g -= grit_hp(g)
        grit = 0.0
        for at, level in grains:
            if t >= at:
                grit += level * math.exp(-(t - at) / 0.004)
        s = click * 0.7 + knock * (1.3 if brick else 1.5) + body * (0.5 if brick else 0.9) + g * grit * 0.8 + \
            thud(t, phase, (70 if brick else 52) * pitch, 60 * pitch, 0.03 if brick else 0.045) * (0.25 if brick else 0.55)
        out.append(math.tanh(s * 1.4))
    return finish(out, 0.9)


# ---- Gibs (QC vr_carry.qc, vr_smallgibs.qc; docs/vr-port/archive/ROUND21.md, "Small gibs"): wet meat landing.


def squish(pitch, seed, small):
    """A gib landing: a wet slap (band-passed noise, a few ms), a soft low thud, then the squelch: short bubbles popping
    (sines rising in pitch as they burst) in a low-passed, grainy slop that dies away. Small: higher, shorter, lighter."""
    rng = random.Random(seed)
    n = int(RATE * (0.26 if small else 0.42))
    slap_lp, slap_hp = OnePole(3200 if small else 2400), OnePole(700 if small else 450)
    slop_lp = OnePole(1500 if small else 900)
    phase = [0.0]
    bubbles = []
    for _ in range(rng.randint(4, 7) if small else rng.randint(6, 10)):
        at = rng.uniform(0.006, 0.12 if small else 0.22)
        f = rng.uniform(700, 1600) if small else rng.uniform(260, 800)
        bubbles.append((at, f * pitch, rng.uniform(0.012, 0.03), rng.uniform(0.3, 1.0), rng.uniform(0, 6.28)))
    grains = [(rng.uniform(0.0, 0.2 if small else 0.32), rng.uniform(0.2, 0.7)) for _ in range(rng.randint(8, 14))]
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        sl = slap_lp(noise)
        sl -= slap_hp(sl)
        slap = sl * math.exp(-t / (0.004 if small else 0.007)) * min(1.0, t / 0.0005)
        body = thud(t, phase, (95 if small else 55) * pitch, (90 if small else 70) * pitch, 0.03 if small else 0.06)
        pops = 0.0
        for at, f, life, level, ph in bubbles:
            if at <= t < at + life:
                u = t - at
                pops += level * math.sin(ph + 2 * math.pi * f * u * (1 + 0.8 * u / life)) * math.exp(-u / (life * 0.35)) *                     min(1.0, u / 0.0015)
        grain = 0.0
        for at, level in grains:
            if t >= at:
                grain += level * math.exp(-(t - at) / 0.012)
        slop = slop_lp(noise) * (0.35 + grain) * math.exp(-t / (0.06 if small else 0.11))
        s = slap * (1.4 if small else 1.6) + body * (0.35 if small else 0.8) + pops * 0.32 + slop * 1.3
        out.append(math.tanh(s * 1.3))
    return finish(out, 0.8 if small else 0.9, 0.03)


# ---- Caught grenades (QC vr_grenade.qc; docs/vr-port/archive/ROUND21.md, "Deflection by blows and bashes; catching grenades;
# ogre aim"): a caught grenade is lit (its fuse set again) and ticks until it goes off.


def grenade_fuse():
    """A caught grenade lit: the lever's metal clink, then a fuse's fizz (bright hiss that flutters, crackling with
    sparks) that dies away over half a second; the ticks (grenade_tick) carry on from there."""
    rng = random.Random(211)
    n = int(RATE * 0.7)
    click_lp = OnePole(2500)
    hiss_lp, hiss_hp = OnePole(7000), OnePole(2600)
    spark_lp = OnePole(4000)
    table = ((2150, 0.8, 0.035), (3420, 0.55, 0.022), (5230, 0.35, 0.012), (1380, 0.3, 0.05))
    flutter = 1.0
    spark = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        click = (noise - click_lp(noise)) * math.exp(-t / 0.002)
        clink = partials(t, 1.0, table) * min(1.0, t / 0.0003)
        if i % 300 == 0:
            flutter = 0.55 + 0.45 * rng.random()  # (about 70 times a second)
        hiss = hiss_lp(noise)
        hiss -= hiss_hp(hiss)  # (2.6 to 7 kHz)
        env = min(1.0, max(0.0, (t - 0.01) / 0.05)) * (1.0 if t < 0.35 else math.exp(-(t - 0.35) / 0.12))
        if rng.random() < 350.0 / RATE:
            spark = rng.uniform(0.6, 1.0) * (1 if rng.random() < 0.5 else -1)
        spark *= 0.93
        crackle = spark_lp(spark * rng.uniform(0.5, 1.0))
        s = click * 0.5 + clink * 1.2 + hiss * env * flutter * 0.55 + crackle * env * 1.4
        out.append(math.tanh(s * 1.3))
    return finish(out, 0.85)


def grenade_tick():
    """A lit grenade's tick: a hard, tiny metal tick (a click and a short high ring) with a breath of fizz; played
    faster and faster as it goes off."""
    rng = random.Random(223)
    n = int(RATE * 0.08)
    click_lp = OnePole(3000)
    fizz_hp = OnePole(3500)
    table = ((3180, 0.8, 0.012), (4710, 0.5, 0.008), (6350, 0.3, 0.005), (1900, 0.25, 0.02))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        click = (noise - click_lp(noise)) * math.exp(-t / 0.0012)
        ring = partials(t, 1.0, table) * min(1.0, t / 0.0002)
        fizz = (noise - fizz_hp(noise)) * math.exp(-t / 0.03) * 0.25
        out.append(math.tanh((click * 0.7 + ring * 1.4 + fizz) * 1.4))
    return finish(out, 0.8, 0.01)


# ---- Hand grenades (QC vr_grenade.qc; docs/vr-port/archive/ROUND21.md, "Hand grenades from the back pouch"): one taken from
# the pouch at the small of the back (or put back), and its pin pulled; the fuse is then grenade_fuse's.


def grenade_pouch():
    """A grenade taken out of the leather pouch (or put back): the leather's dry rustle and flap, and the grenade's
    iron knocking against the other in it (a dull clack with a short ring)."""
    rng = random.Random(241)
    n = int(RATE * 0.38)
    lp1, hp1 = OnePole(2200), OnePole(350)
    lp2 = OnePole(900)
    table = ((1180, 0.7, 0.03), (2630, 0.45, 0.018), (4010, 0.25, 0.01), (620, 0.5, 0.05))
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        # The rustle: band-passed noise in a few quick swells (the leather dragged over the rim), then the flap.
        band = lp1(noise)
        band -= hp1(band)
        swell = sum(a * math.exp(-((t - c) / w) ** 2) for c, a, w in ((0.02, 0.6, 0.012), (0.07, 1.0, 0.02),
                                                                      (0.13, 0.5, 0.015)))
        flap = lp2(noise) * math.exp(-max(0.0, t - 0.2) / 0.025) * (1.0 if t >= 0.2 else 0.0) * 1.6
        # The clack: iron on iron, 0.09 s in.
        tc = t - 0.09
        clack = 0.0
        if tc >= 0:
            clack = partials(tc, 1.0, table) * min(1.0, tc / 0.0004) + thud(tc, phase, 90.0, 120.0, 0.03) * 0.5
        out.append(math.tanh(band * swell * 1.2 + flap + clack * 1.1))
    return finish(out, 0.8)


def grenade_pin():
    """A grenade's pin pulled: the split pin scraping out of its hole (a thin metal rasp, rising), then the ring
    swinging free with a bright ping and a little rattle."""
    rng = random.Random(251)
    n = int(RATE * 0.32)
    rasp_hp = OnePole(3800)
    rasp_lp = OnePole(9000)
    table = ((3720, 0.8, 0.07), (5630, 0.5, 0.045), (7410, 0.3, 0.03), (2480, 0.35, 0.09))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        rasp = rasp_lp(noise)
        rasp -= rasp_hp(rasp)
        # Stick-slip: the rasp comes in grains, faster as it comes out (0 .. 0.07 s).
        grains = 0.5 + 0.5 * math.sin(2 * math.pi * (180 + 900 * t) * t)
        env = min(1.0, t / 0.01) * (1.0 if t < 0.06 else math.exp(-(t - 0.06) / 0.01))
        ping = 0.0
        tp = t - 0.065
        if tp >= 0:
            ping = partials(tp, 1.0, table) * min(1.0, tp / 0.0003)
            for k, (at, a) in enumerate(((0.05, 0.35), (0.11, 0.2), (0.16, 0.1))):  # the ring's rattle
                tr = tp - at
                if tr >= 0:
                    ping += a * partials(tr, 1.08 + 0.05 * k, table) * min(1.0, tr / 0.0003)
        out.append(math.tanh(rasp * grains * env * 0.9 + ping * 1.2))
    return finish(out, 0.8)


# ---- Immersive reloading (QC vr_reload.qc; docs/vr-port/RELOAD.md) --------------------------------------------


def reload_pouch():
    """A shell taken out of the front ammo pouch (or put back): fingers in the leather (a short dry rustle, lighter than
    the grenade pouch's), the shells in it knocking together (two small plastic tocks with a brass tick on them)."""
    rng = random.Random(611)
    n = int(RATE * 0.24)
    lp1, hp1 = OnePole(3000), OnePole(600)
    tock_lp = OnePole(2400)
    table = ((2950, 0.5, 0.012), (4630, 0.35, 0.008), (6210, 0.2, 0.005))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        band = lp1(noise)
        band -= hp1(band)
        swell = sum(a * math.exp(-((t - c) / w) ** 2) for c, a, w in ((0.015, 0.7, 0.01), (0.05, 1.0, 0.016)))
        clicks = 0.0
        for at, a, p in ((0.045, 1.0, 1.0), (0.085, 0.6, 1.13)):
            tc = t - at
            if tc >= 0:
                # A plastic tock (filtered noise burst, very short) and the brass heads' tick.
                tock = rng.uniform(-1, 1) * math.exp(-tc / 0.004)
                clicks += a * (tock * 0.8 + partials(tc, p, table) * min(1.0, tc / 0.0003))
        out.append(math.tanh(band * swell * 1.3 + tock_lp(clicks) * 0.6 + clicks * 0.5))
    return finish(out, 0.75)


def reload_blocked():
    """A shell held to a full shotgun's port: the loading gate won't give: a small dry metallic click (a flap knocked
    against its stop), short and dull, no follow-through."""
    rng = random.Random(631)
    n = int(RATE * 0.09)
    lp = OnePole(3200)
    tick = ((1520, 0.9, 0.004), (2380, 0.5, 0.003), (960, 0.4, 0.006))
    out = []
    for i in range(n):
        t = i / RATE
        grit = rng.uniform(-1, 1) * math.exp(-t / 0.002)
        out.append(math.tanh(lp(partials(t, 1.0, tick) * min(1.0, t / 0.0003) + grit * 0.4) * 2.0))
    return finish(out, 0.6)


def reload_full():
    """The last shell in, the tube full: the shell's "chk", then the follower bottoming against a full tube (a deeper,
    heavier double knock: the spring compressed solid)."""
    rng = random.Random(641)
    n = int(RATE * 0.26)
    lp = OnePole(2000)
    knock = ((620, 0.9, 0.009), (980, 0.6, 0.006), (1450, 0.3, 0.004), (330, 0.6, 0.02))
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / RATE
        x = 0.0
        for at, a, pitch in ((0.0, 1.0, 1.0), (0.085, 0.8, 0.86)):
            tc = t - at
            if tc >= 0:
                x += a * (partials(tc, pitch, knock) * min(1.0, tc / 0.0004) +
                          rng.uniform(-1, 1) * math.exp(-tc / 0.003) * 0.4)
        tt = t - 0.085
        if tt >= 0:
            x += thud(tt, phase, 55.0, 90.0, 0.06) * 0.9
        out.append(math.tanh(lp(x) * 2.0))
    return finish(out, 0.85)


def pack_full():
    """A box put away while full up of it (QC vr_carry.qc VR_Carry_FullCue): a dull double pat on a stuffed leather pack
    that won't give, falling in pitch ("no room"), soft and low, unlike any metal knock: the box drops, not a miss."""
    rng = random.Random(733)
    n = int(RATE * 0.3)
    lp = OnePole(900)
    body = ((150, 1.0, 0.05), (235, 0.55, 0.035), (330, 0.3, 0.02))
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / RATE
        x = 0.0
        for at, a, pitch in ((0.0, 1.0, 1.0), (0.11, 0.85, 0.78)):
            tc = t - at
            if tc >= 0:
                x += a * (partials(tc, pitch, body) * min(1.0, tc / 0.002) +
                          rng.uniform(-1, 1) * math.exp(-tc / 0.012) * 0.5)
                x += a * thud(tc, phase, 40.0 * pitch, 70.0 * pitch, 0.07) * 0.8
        out.append(math.tanh(lp(x) * 1.6))
    return finish(out, 0.8)


def reload_mag_in():
    """A magazine seated in its gun: a short slide of steel on steel, then the catch snapping over it (a hard click) and
    the magazine's own weight knocking home (a dull metal clack, a short ring)."""
    rng = random.Random(619)
    n = int(RATE * 0.3)
    slide_lp, slide_hp = OnePole(4200), OnePole(900)
    click = ((2870, 0.9, 0.012), (4410, 0.6, 0.008), (6230, 0.35, 0.005))
    clack = ((940, 0.8, 0.05), (1530, 0.55, 0.035), (2270, 0.35, 0.025), (610, 0.4, 0.06))
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / RATE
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


def reload_mag_out():
    """A magazine let go of by its gun: the catch's click, then the magazine sliding out (a falling scrape)."""
    rng = random.Random(621)
    n = int(RATE * 0.26)
    slide_lp, slide_hp = OnePole(3600), OnePole(700)
    click = ((3120, 0.9, 0.01), (4870, 0.5, 0.007), (2050, 0.4, 0.015))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        hit = partials(t, 1.0, click) * min(1.0, t / 0.0002)
        slide = slide_lp(noise)
        slide -= slide_hp(slide)
        ts = t - 0.02
        env = 0.0
        if ts >= 0:
            env = min(1.0, ts / 0.01) * math.exp(-ts / 0.07)
        out.append(math.tanh(hit * 1.1 + slide * env * 0.8))
    return finish(out, 0.8)


def reload_ssg_eject():
    """The super shotgun broken open throws its shells out (the ejectors' springs): a hollow pop as the hulls leave the
    chambers (air out of the tubes), two quick plastic-and-brass clacks a few ms apart, and their whisper past the breech.
    Under the recorded break-open (reload_ssg_open.wav, which carries the metal)."""
    rng = random.Random(651)
    n = int(RATE * 0.16)
    pop_lp, pop_hp = OnePole(1400), OnePole(380)
    air_lp = OnePole(5200)
    clack = ((1850, 0.8, 0.006), (2900, 0.5, 0.004), (1230, 0.5, 0.009))
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        pop = pop_lp(noise)
        pop -= pop_hp(pop)
        pop *= min(1.0, t / 0.0015) * math.exp(-t / 0.018)
        x = pop * 2.4
        for at, a, pitch in ((0.004, 0.9, 1.0), (0.011, 0.7, 1.07)):
            tc = t - at
            if tc >= 0:
                x += a * partials(tc, pitch, clack) * min(1.0, tc / 0.0003)
        ta = t - 0.02
        if ta >= 0:
            x += air_lp(noise) * min(1.0, ta / 0.01) * math.exp(-ta / 0.04) * 0.25
        out.append(math.tanh(x * 1.2))
    return finish(out, 0.7)


def reload_empty():
    """A hand finding the ammo pouch empty: fingers patting flat leather (two soft dull pats, no shell to knock)."""
    rng = random.Random(617)
    n = int(RATE * 0.2)
    lp = OnePole(900)
    phase = [0.0]
    out = []
    for i in range(n):
        t = i / RATE
        noise = lp(rng.uniform(-1, 1))
        s = 0.0
        for at, a in ((0.0, 1.0), (0.07, 0.6)):
            tp = t - at
            if tp >= 0:
                s += a * (noise * 2.2 * math.exp(-tp / 0.018) + thud(tp, phase, 70.0, 90.0, 0.03) * 0.35)
        out.append(math.tanh(s))
    return finish(out, 0.6)


# ---- Wall torches (QC vr_walltorch.qc; docs/vr-port/archive/ROUND21.md, "Wall torches you can take") ----------------------------


def crackles(rng, rate, n, lp_cut=3500):
    """Fire's crackle: sparse sharp pops (a click through a low-pass), `rate` a second, over `n` samples."""
    lp = OnePole(lp_cut)
    out = []
    pop = 0.0
    for _ in range(n):
        if rng.random() < rate / RATE:
            pop = rng.uniform(0.5, 1.0) * (1 if rng.random() < 0.5 else -1)
        pop *= 0.9
        out.append(lp(pop * rng.uniform(0.6, 1.0)))
    return out


def torch_pull():
    """A wall torch pulled out of its iron holder: a dry wooden scrape (stick-slip: grains of band-passed noise at an
    uneven 50-110 a second, speeding up as it slides), a faint squeak of the iron, and the knock of the stick coming
    free."""
    rng = random.Random(301)
    n = int(RATE * 0.5)
    free_at = 0.34
    grain_lp, grain_hp = OnePole(2600), OnePole(420)
    knock_table = ((230, 0.9, 0.05), (540, 0.6, 0.03), (910, 0.35, 0.015))
    phase = [0.0]
    grain_env = 0.0
    next_grain = 0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        if t < free_at and i >= next_grain:
            grain_env = rng.uniform(0.6, 1.0)
            rate = 50 + 60 * (t / free_at)
            next_grain = i + int(RATE / (rate * rng.uniform(0.7, 1.3)))
        grain_env *= 0.994
        g = grain_lp(noise)
        g -= grain_hp(g)
        scrape = g * grain_env * min(1.0, t / 0.02) * (1.0 if t < free_at else 0.0)
        squeak = math.sin(2 * math.pi * (1750 + 300 * t) * t) * 0.06 * grain_env * (1.0 if t < free_at else 0.0)
        tk = t - free_at
        knock = 0.0
        if tk >= 0:
            knock = partials(tk, 1.0, knock_table) * min(1.0, tk / 0.0005) + thud(tk, phase, 70, 90, 0.04) * 0.5
        out.append(math.tanh((scrape * 1.8 + squeak + knock * 1.2) * 1.3))
    return finish(out, 0.85)


def torch_out():
    """A torch's fire going out: a soft low puff, then a hiss dying away over half a second, fluttering, with a few
    last crackles."""
    rng = random.Random(311)
    n = int(RATE * 0.8)
    hiss_lp, hiss_hp = OnePole(6000), OnePole(1800)
    puff_lp = OnePole(300)
    pops = crackles(rng, 25, n)
    flutter = 1.0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        if i % 400 == 0:
            flutter = 0.6 + 0.4 * rng.random()
        hiss = hiss_lp(noise)
        hiss -= hiss_hp(hiss)
        hiss *= min(1.0, t / 0.03) * math.exp(-t / 0.22) * flutter
        puff = puff_lp(noise) * math.exp(-t / 0.06) * 2.5
        pop = pops[i] * math.exp(-t / 0.3) * 1.5
        out.append(math.tanh((hiss * 0.9 + puff + pop) * 1.2))
    return finish(out, 0.75)


def torch_light():
    """Fire catching (a torch lit again; a monster set alight): a whoosh rising through the flame's roar (band-passed
    noise sweeping up), and crackles as it takes."""
    rng = random.Random(321)
    n = int(RATE * 0.7)
    lp, hp = OnePole(400), OnePole(150)
    pops = crackles(rng, 60, n)
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        lp.a = 1.0 - math.exp(-2 * math.pi * (400 + 1800 * min(1.0, t / 0.25)) / RATE)
        roar = lp(noise)
        roar -= hp(roar)
        env = min(1.0, t / 0.12) * (1.0 if t < 0.25 else math.exp(-(t - 0.25) / 0.15))
        pop = pops[i] * min(1.0, t / 0.1) * math.exp(-t / 0.35)
        out.append(math.tanh((roar * env * 2.2 + pop * 1.4) * 1.1))
    return finish(out, 0.8)


def torch_hit():
    """A burning torch's head striking: a short burst of flame (a low whoomph of noise) and a shower of crackles."""
    rng = random.Random(331)
    n = int(RATE * 0.4)
    lp, hp = OnePole(900), OnePole(120)
    pops = crackles(rng, 140, n, 4500)
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        burst = lp(noise)
        burst -= hp(burst)
        burst *= min(1.0, t / 0.01) * math.exp(-t / 0.08)
        pop = pops[i] * math.exp(-t / 0.15)
        out.append(math.tanh((burst * 2.4 + pop * 1.6) * 1.2))
    return finish(out, 0.8)


def nail_sizzle(pitch, seed):
    """A nail catching fire in a torch's flame as it flies through: a very short fizz, about a tenth of a second (a
    bright hiss, 3 to 9 kHz, snapping on and falling in pitch as it dies away, with a pop or two at its start)."""
    rng = random.Random(seed)
    n = int(RATE * 0.13)
    lp, hp = OnePole(9000 * pitch), OnePole(3000 * pitch)
    pops = crackles(rng, 180, n, 6000)
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        lp.a = 1.0 - math.exp(-2 * math.pi * pitch * (9000 - 4500 * min(1.0, t / 0.1)) / RATE)
        hiss = lp(noise)
        hiss -= hp(hiss)
        env = min(1.0, t / 0.003) * math.exp(-t / 0.035) * (0.75 + 0.25 * math.sin(2 * math.pi * 90 * t))
        pop = pops[i] * math.exp(-t / 0.02)
        out.append(math.tanh((hiss * env * 2.6 + pop * 1.2) * 1.2))
    return finish(out, 0.8, 0.015)


# ---- Grappling hook (QC vr_grapple.qc; docs/vr-port/archive/ROUND21.md, "Grappling hook: rope, reel on demand...") -------------


def grapple_reel():
    """The grapple's reel winding the rope in (played again every 0.25 s while it reels, a little slower with a heavy
    load): a ratchet's pawl clicking over its teeth (a hard click and a short steel ring, 28 a second, each a little
    apart in pitch), over the drum's low whirr and the chain's faint rattle. 0.25 s: its clicks run on from one to the
    next."""
    rng = random.Random(411)
    n = int(RATE * 0.25)
    click_lp, rattle_lp, rattle_hp = OnePole(4200), OnePole(5000), OnePole(1800)
    table = ((2350, 0.7, 0.006), (3900, 0.45, 0.004), (5600, 0.25, 0.003), (1250, 0.3, 0.01))
    rate = 28.0
    clicks = [(k / rate + rng.uniform(-0.002, 0.002), rng.uniform(0.94, 1.06), rng.uniform(0.7, 1.0)) for k in range(7)]
    phase = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        c = 0.0
        for at, pitch, amp in clicks:
            tc = t - at
            if 0 <= tc < 0.03:
                c += amp * (partials(tc, pitch, table) * min(1.0, tc / 0.0002) + (noise - click_lp(noise)) * math.exp(-tc / 0.001))
        phase += 2 * math.pi * (95 + 8 * math.sin(2 * math.pi * 7 * t)) / RATE
        whirr = (math.sin(phase) + 0.35 * math.sin(2 * phase + 0.7)) * 0.18
        r = rattle_lp(noise)
        r -= rattle_hp(r)
        rattle = r * (0.5 + 0.5 * math.sin(2 * math.pi * rate * t)) * 0.35
        out.append(math.tanh((c * 1.2 + whirr + rattle) * 1.3))
    # No fade at the ends (played back to back); only the first and last millisecond eased.
    peak = max(abs(v) for v in out) or 1.0
    e = int(RATE * 0.001)
    return [v * 0.8 / peak * min(1.0, (i + 1) / e, (n - i) / e) for i, v in enumerate(out)]


def grapple_unreel():
    """The grapple's unreel paying the rope out (QC vr_grapple.qc VR_Grapple_Unwind; played again every 0.25 s while
    the rope runs out): the reel's ratchet run backwards, its pawl freewheeling: each click reversed (the steel's ring
    swelling into the snap), lighter, higher and quicker (38 a second), over a thinner whirr falling a little as the
    drum spins up and the chain's lighter rattle. 0.25 s, its clicks running on from one to the next."""
    rng = random.Random(419)
    n = int(RATE * 0.25)
    click_lp, rattle_lp, rattle_hp = OnePole(4200), OnePole(6500), OnePole(2600)
    table = ((2750, 0.6, 0.005), (4500, 0.4, 0.0035), (6400, 0.2, 0.0025), (1500, 0.25, 0.008))
    rate = 38.0
    span = int(RATE * 0.018)  # a click's length, reversed
    clicks = [(k / rate + rng.uniform(-0.0015, 0.0015), rng.uniform(0.95, 1.05), rng.uniform(0.55, 0.8)) for k in range(10)]
    buf = [0.0] * (n + span)
    for at, pitch, amp in clicks:
        start = int(at * RATE)
        forward = []
        for j in range(span):
            tc = j / RATE
            noise = rng.uniform(-1, 1)
            forward.append(amp * (partials(tc, pitch, table) * min(1.0, tc / 0.0002) +
                                  (noise - click_lp(noise)) * math.exp(-tc / 0.0008)))
        for j, v in enumerate(reversed(forward)):  # backwards: the ring swells into the snap
            if 0 <= start + j < len(buf):
                buf[start + j] += v
    phase = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        phase += 2 * math.pi * (150 - 12 * t / 0.25 + 6 * math.sin(2 * math.pi * 9 * t)) / RATE
        whirr = (math.sin(phase) + 0.3 * math.sin(2 * phase + 0.4)) * 0.13
        r = rattle_lp(noise)
        r -= rattle_hp(r)
        rattle = r * (0.5 + 0.5 * math.sin(2 * math.pi * rate * t)) * 0.25
        out.append(math.tanh((buf[i] * 1.1 + whirr + rattle) * 1.3))
    peak = max(abs(v) for v in out) or 1.0
    e = int(RATE * 0.001)
    return [v * 0.7 / peak * min(1.0, (i + 1) / e, (n - i) / e) for i, v in enumerate(out)]


def grapple_taut():
    """The grapple's rope snapping taut (a fall caught, a swing's end, a load taking the strain): a low twang of the
    rope (a short sagging tone), the hook's metal chinking and a dull creak."""
    rng = random.Random(433)
    n = int(RATE * 0.35)
    table = ((780, 0.5, 0.03), (1330, 0.35, 0.02), (2210, 0.2, 0.012))
    creak_lp, creak_hp = OnePole(900), OnePole(250)
    phase = [0.0]
    tw = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        tw += 2 * math.pi * (70 + 50 * math.exp(-t / 0.05)) / RATE
        twang = (math.sin(tw) + 0.4 * math.sin(3 * tw)) * math.exp(-t / 0.12) * min(1.0, t / 0.003)
        chink = partials(t, 1.0, table) * min(1.0, t / 0.0003)
        c = creak_lp(noise)
        c -= creak_hp(c)
        creak = c * (0.6 + 0.4 * math.sin(2 * math.pi * 31 * t)) * math.exp(-t / 0.08) * 1.5
        out.append(math.tanh((twang * 1.1 + chink * 0.6 + creak + thud(t, phase, 50, 60, 0.06) * 0.6) * 1.4))
    return finish(out, 0.85)


def read_wav(path):
    """A 16-bit mono WAV's samples, -1..1."""
    with open(path, "rb") as f:
        data = f.read()
    at = 12
    while at + 8 <= len(data):
        tag, size = data[at:at + 4], struct.unpack("<I", data[at + 4:at + 8])[0]
        if tag == b"data":
            raw = data[at + 8:at + 8 + size]
            return [v / 32768.0 for v in struct.unpack("<%dh" % (len(raw) // 2), raw)]
        at += 8 + size + (size & 1)
    raise ValueError("no data in " + path)


def pitched(samples, factor, taps=16):
    """`samples` played `factor` times faster (higher and shorter), band-limited: a Hann-windowed sinc low-pass at
    the new Nyquist, so nothing folds back."""
    cutoff = min(1.0, 1.0 / factor) * 0.95
    out = []
    n = len(samples)
    for j in range(int(n / factor)):
        t = j * factor
        k0 = int(t)
        acc = 0.0
        for k in range(k0 - taps * int(math.ceil(factor)) + 1, k0 + taps * int(math.ceil(factor)) + 1):
            if 0 <= k < n:
                x = (t - k) * cutoff
                w = 0.5 + 0.5 * math.cos(math.pi * (t - k) / (taps * math.ceil(factor)))
                acc += samples[k] * cutoff * (math.sin(math.pi * x) / (math.pi * x) if x else 1.0) * w
        out.append(acc)
    return out


def shell_plip(source, factor, length):
    """A recorded plip pitched up by `factor` (a spent shell is smaller than a stone or a shot), cut to `length`
    seconds with a 40 ms fade."""
    s = pitched(read_wav(source), factor)[:int(RATE * length)]
    fade = int(RATE * 0.04)
    n = len(s)
    return [v * min(1.0, (n - i) / fade) for i, v in enumerate(s)]


# ---- The highlight log's sync mark (vr_highlights.cpp; docs/vr-port/TRAILER.md) ------------------------------------
# A plain 1 kHz tone, 0.25 s, with 5 ms ramps (no click): the trailer script finds its start in a recording's sound
# (Misc/quakevr/trailer/sync_detect.py: the energy at 1 kHz).


def sync_beep():
    n = int(RATE * 0.25)
    ramp = int(RATE * 0.005)
    return [0.8 * math.sin(2 * math.pi * 1000.0 * i / RATE) * min(1.0, i / ramp, (n - 1 - i) / ramp) for i in range(n)]


# ---- The wrist gadget's screen tap (vr_gadget.cpp tapFeedback) ----------------------------------------------
# Electronic, not mechanical: the gadget answering the tap. The first of a double tap: a short tick (a 2.6 kHz blip
# with a click of noise at its start, dying in a few milliseconds). The activation: two blips rising a fifth apart
# (1.8 then 2.7 kHz, a little square: a third harmonic), the second longer, so that the two are told apart at once.


def blip(f, length, tau, square=0.0):
    n = int(RATE * length)
    ramp = int(RATE * 0.002)
    out = []
    for i in range(n):
        t = i / RATE
        w = 2 * math.pi * f * t
        s = math.sin(w) + square * math.sin(3 * w) / 3
        out.append(s * math.exp(-t / tau) * min(1.0, i / ramp if ramp else 1.0, (n - 1 - i) / ramp))
    return out


def gadget_tap():
    rng = random.Random(911)
    out = blip(2600.0, 0.04, 0.012, 0.2)
    hp = OnePole(3000)
    for i in range(int(RATE * 0.003)):
        x = rng.uniform(-1, 1)
        out[i] += 0.5 * (x - hp(x)) * (1 - i / (RATE * 0.003))
    return finish(out, 0.7, 0.005)


def gadget_tap_on():
    gap = [0.0] * int(RATE * 0.012)
    out = blip(1800.0, 0.035, 0.03, 0.35) + gap + blip(2700.0, 0.06, 0.04, 0.35)
    return finish(out, 0.8, 0.01)


def visor_boot():
    """The flatscreen visor booting (vr_visor.cpp bootSound): timed to its default steps (dark 0.3 s, the fade in 0.5 s,
    then the sweep). A power-up: a low hum swelling and rising, a capacitor's whine charging up (a sine sweeping 220 Hz to
    1.8 kHz), sparse digital crackle and two stuttering blips through the glitching fade in, and a bright double blip as
    the sweep starts (the gadget's tap-on, lower and softer)."""
    rng = random.Random(1128)
    length = 1.05
    n = int(RATE * length)
    out = [0.0] * n
    hum_phase = 0.0
    whine_phase = 0.0
    hp = OnePole(2500)
    lp = OnePole(5000)
    for i in range(n):
        t = i / RATE
        # The hum: a soft saw-ish tone (three harmonics) from 55 Hz up to 110 Hz, swelling in, gone by the end.
        f_hum = 55.0 * 2.0 ** min(1.0, t / 0.7)
        hum_phase += 2 * math.pi * f_hum / RATE
        hum = math.sin(hum_phase) + 0.45 * math.sin(2 * hum_phase) + 0.2 * math.sin(3 * hum_phase)
        hum_env = min(1.0, t / 0.18) * max(0.0, 1.0 - max(0.0, t - 0.75) / 0.3)
        # The whine: charging up from 0.05 s to 0.8 s, louder as it climbs, cut as the sweep starts.
        whine = 0.0
        if 0.05 <= t < 0.85:
            x = (t - 0.05) / 0.75
            f = 220.0 * (1760.0 / 220.0) ** x
            whine_phase += 2 * math.pi * f / RATE
            whine = (math.sin(whine_phase) + 0.15 * math.sin(3 * whine_phase)) * (0.15 + 0.35 * x) * min(1.0, (0.85 - t) / 0.02)
        # The crackle: sparse high clicks through the fade in (0.3 .. 0.8 s).
        crackle = 0.0
        if 0.3 <= t < 0.8 and rng.random() < 0.004:
            crackle = rng.uniform(-1.0, 1.0) * 1.6
        x = crackle + 0.05 * rng.uniform(-1.0, 1.0) * (1.0 if 0.3 <= t < 0.8 else 0.0)
        out[i] = 0.32 * hum * hum_env + 0.5 * whine + lp(x - hp(x))
    # The glitch's stuttering blips, and the sweep's double blip at 0.8 s.
    for at, f, dur, tau, amp in ((0.34, 2300.0, 0.025, 0.012, 0.35), (0.37, 2300.0, 0.02, 0.01, 0.25),
                                 (0.58, 3100.0, 0.02, 0.01, 0.25), (0.8, 1500.0, 0.04, 0.03, 0.5), (0.855, 2250.0, 0.09, 0.05, 0.5)):
        b = blip(f, dur, tau, 0.35)
        start = int(RATE * at)
        for k, s in enumerate(b):
            if start + k < n:
                out[start + k] += amp * s
    return finish(out, 0.7, 0.15)


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(here, "..", "..", "quakevr", "sound", "vr")
    os.makedirs(out, exist_ok=True)
    sounds = {
        "headshot.wav": headshot,
        "shove.wav": shove,
        "bash.wav": bash_weapon,
        "bash_parry.wav": bash_parry,
        "parry.wav": parry,
        "counter_open.wav": counter_open,
        "counter.wav": counter_hit,
        "dummy_windup.wav": dummy_windup,
        "grenade_fuse.wav": grenade_fuse,
        "grenade_tick.wav": grenade_tick,
        "grenade_pouch.wav": grenade_pouch,
        "grenade_pin.wav": grenade_pin,
        "reload_pouch.wav": reload_pouch,
        "reload_empty.wav": reload_empty,
        "reload_blocked.wav": reload_blocked,
        "reload_full.wav": reload_full,
        "pack_full.wav": pack_full,
        "reload_mag_in.wav": reload_mag_in,
        "reload_mag_out.wav": reload_mag_out,
        "reload_ssg_eject.wav": reload_ssg_eject,
        "torch_pull.wav": torch_pull,
        "torch_out.wav": torch_out,
        "torch_light.wav": torch_light,
        "torch_hit.wav": torch_hit,
        "grapple_reel.wav": grapple_reel,
        "grapple_taut.wav": grapple_taut,
        "grapple_unreel.wav": grapple_unreel,
        "sync_beep.wav": sync_beep,
        "gadget_tap.wav": gadget_tap,
        "gadget_tap_on.wav": gadget_tap_on,
        "visor_boot.wav": visor_boot,
    }
    only = sys.argv[2:]  # optional: just these
    for name, make in sounds.items():
        if not only or name in only:
            write_wav(os.path.join(out, name), make())
            print(name + " -> " + os.path.normpath(out))
    # Spent shells landing (vr_shells.cpp): three, a little apart in pitch.
    for k, pitch in enumerate((1.0, 0.92, 1.09)):
        name = "shell_tink%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), shell_tink(pitch, 31 + k))
        print(name + " -> " + os.path.normpath(out))
    # Nails catching fire (QC vr_burning.qc): two, a little apart in pitch, picked at random.
    for k, pitch in enumerate((1.0, 0.85)):
        name = "nail_sizzle%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), nail_sizzle(pitch, 341 + k))
        print(name + " -> " + os.path.normpath(out))
    # Pommel, hilt and butt strikes (QC vr_melee.qc): three, a little apart in pitch, picked at random.
    for k, pitch in enumerate((1.0, 0.89, 1.12)):
        name = "pommel%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), pommel(pitch, 131 + k))
        print(name + " -> " + os.path.normpath(out))
    # Slaps (QC vr_melee.qc): three, a little apart in pitch, picked at random.
    for k, pitch in enumerate((1.0, 0.9, 1.1)):
        name = "slap%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), slap(pitch, 151 + k))
        print(name + " -> " + os.path.normpath(out))
    # A slap's whoosh (QC vr_melee.qc VR_Melee_Whoosh): two, a little apart in pitch, taken in turn.
    for k, pitch in enumerate((1.0, 1.1)):
        name = "slap_whoosh%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), slap_whoosh(pitch, 171 + k))
        print(name + " -> " + os.path.normpath(out))
    # Swimming strokes under water (vr_physics.cpp strokeFeedback): three gentle, three brisk, a little apart in pitch.
    # (Made from the recorded sloshes in the folder they are in: slower and lower, the gentle ones more so.)
    for kind, hard, seed, pitches in (("swim_soft", False, 811, (0.62, 0.58, 0.66)), ("swim_hard", True, 821, (0.74, 0.7, 0.78))):
        for k, pitch in enumerate(pitches):
            name = "%s%d.wav" % (kind, k + 1)
            source = os.path.join(out, "slosh%d.wav" % (k + 1))
            write_wav(os.path.join(out, name), swim_stroke(source, pitch, seed + k, hard))
            print(name + " -> " + os.path.normpath(out))
    # The crowbar (QC vr_crowbar.qc): three blows on a body, two on a wall, a little apart in pitch.
    for k, pitch in enumerate((1.0, 0.93, 1.07)):
        name = "crowbar_hit%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), crowbar_hit(pitch, 431 + k))
        print(name + " -> " + os.path.normpath(out))
    for k, pitch in enumerate((1.0, 1.06)):
        name = "crowbar_wall%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), crowbar_wall(pitch, 531 + k))
        print(name + " -> " + os.path.normpath(out))
    # Rocks and bricks (QC vr_debris.qc): three knocks each, a little apart in pitch, picked at random.
    for kind, brick, seed in (("rock", False, 231), ("brick", True, 331)):
        for k, pitch in enumerate((1.0, 0.9, 1.11)):
            name = "%s%d.wav" % (kind, k + 1)
            write_wav(os.path.join(out, name), stone_knock(pitch, seed + k, brick))
            print(name + " -> " + os.path.normpath(out))
    # Gibs landing (QC vr_carry.qc, vr_smallgibs.qc; vr_physsound.cpp): four each, a little apart in pitch.
    for kind, small, seed in (("squish", False, 631), ("squish_s", True, 731)):
        for k, pitch in enumerate((1.0, 0.9, 1.1, 0.95)):
            name = "%s%d.wav" % (kind, k + 1)
            write_wav(os.path.join(out, name), squish(pitch, seed + k, small))
            print(name + " -> " + os.path.normpath(out))
    # And dropping into water (vr_shells.cpp): the recordings' plips higher, from the folder they are in.
    for k, (plip, factor) in enumerate((("plip1.wav", 1.5), ("plip3.wav", 1.4), ("plip4.wav", 1.65))):
        name = "shell_plip%d.wav" % (k + 1)
        write_wav(os.path.join(out, name), shell_plip(os.path.join(out, plip), factor, 0.2))
        print(name + " -> " + os.path.normpath(out))


if __name__ == "__main__":
    main()
