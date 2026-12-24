#!/usr/bin/env python3
"""flash_grab_test.py <agent> [mounted|returning|timing|moving|options|gunzone|pergun|clipon|otherweapon|all, comma-separated;
mounted:A-B the torso turns A..B only, timing:1+timescale0.3 those time scales only]

"Highlighted implies grabbable" for the flashlight (archive/ROUND21.md, "Flashlight: lit but not taken"): in the mock, with
the torso turned several ways (the head's yaw, the main hand held out or across: the torso faces between the head and
the hands), the off hand is swept round the lamp and at each spot `vr_flashlight_probe pre` records whether the lamp is
lit for it; the grip is then pressed from an open, still hand and `vr_flashlight_probe post` records whether it took
the lamp. A spot lit and not taken is a failure (its pre-press probe says why: the game's grip winning, the hand not
at the lamp as the game reads it, moving).

  mounted    the lamp on the body (the belt/chest mount)
  timing     a reach to the lamp at several speeds, the grip pressed at several moments round the arrival, at a
             time scale of 1, 0.3 (vr_timescale) and in bullet time; and presses that must not take it (a punch)
  options    vr_flashlight_grab_range, _head_range, _gun_range, _auto_head and _auto_gun
  gunzone    the gun's clip zone round the torch's place on it (not along the whole gun): the held torch swept along
             the shotgun, lit only there; let go there it clips on (Clip on Gun When Let Go, on by default), at the
             butt or mid-gun it goes home; the weapon's own Torch Forward moves the zone
  pergun     each weapon's own place for the torch clipped on it (Weapon Offsets > Flashlight, vr_wofs_torch_*):
             the shotgun and the nailgun set apart, the super nailgun inheriting the nailgun's
  clipon     clipping on eased in (vr_flashlight_clip_time): on at once, drawn coming in from where it was (from the
             hand, the belt, onto the head), at once with 0; Flashlight Can Clip On (vr_wofs_torch_clip_NN) off
  moving     the same reaches and a still hand at the lamp while the thumbsticks move and turn the player
  otherweapon the torso torch with a weapon in the main hand (a dagger without a two-handed grip and with one, the
             super shotgun one-handed at the chest, the shotgun at the belt): taken at it, the weapon held at its grip
  returning  the lamp let go of and springing home: the main hand, still, at spots along its way, grips at several
             moments of the flight (a catch)
  slot       round 26: the belt torch as a holster slot (a quick grab, a hand arriving closed) and Holster Setup's
             torch (dragged, turned, its grab zone enlarged; the grab follows); verdict "flash_grab_test slot: N passed"

Runs e1m1 (id1) in the kit's mock (vr_fixed_frames 1, vr_mock_fast 2: about 30 s a pass). Exit status 1 on a failure.
"""
import math
import os
import re
import subprocess
import sys

KIT = os.environ.get("KIT", "C:/OHWorkspace/qvr-kit")
BASH = os.environ.get("QVR_BASH", "C:/Program Files/Git/bin/bash.exe")  # (not WSL's)
TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))


def grab_zone():
    """Metres from the belt torch's axis its grab zone reaches: 9 cm (vr_flashlight.cpp) times the shipped
    vr_flashlight_grab_range. A grip pressed farther out is a hand arriving closed: no grab."""
    with open(f"{TREE}/Quake/vr/vr_cvars.inc", encoding="utf-8") as f:
        return 0.09 * float(re.search(r'QVR_CVAR\(vr_flashlight_grab_range, "([\d.]+)"', f.read()).group(1))


GRAB_ZONE = grab_zone()
UNITS_PER_METRE = 32.67  # the mock's tracking space to the world (e1m1 start: +x world x, +y world z, +z world -y)

# The torso's turns: (the head's pitch and yaw, the main hand's pose or None for the standing pose's).
CONFIGS = [
    (50, 0, None), (50, 25, None), (50, -25, None), (50, 45, None), (50, -45, None),
    (30, 0, "0.45 1.35 -0.55 0 0 0"),   # the main arm straight out to the right front
    (30, 0, "-0.25 1.2 -0.35 0 0 0"),   # across the body
    (60, 20, "0.3 1.0 0.1 0 0 0"),      # low and back on the right
    (50, -30, "0.5 1.45 -0.2 0 0 0"),   # out to the side, head turned away
    # A gun in the main hand (vr_weapon_grip_mode 1, its grip held, impulse 154: the shotgun) near the lamp: the off hand in the two-handed grip's hotspot.
    (50, 0, "0.05 1.3 -0.3 0 0 0", ["vr_weapon_grip_mode 1", "vr_mock_button main grip 1", "impulse 154"]),
    (50, -20, "0.12 1.2 -0.22 0 0 0", ["vr_mock_button main grip 1", "impulse 155"]),
]
REF = (-0.066, 1.38, -0.072)  # the off hand at the belt lamp (e1m1 start, head 50 0)
HAND_ROT = "-80 0 0"


def waits(n):
    return ["wait"] * n


def setup(level="e1m1"):
    return [f"map {level}"] + waits(60) + ["god", "notarget", "developer 1", "vr_fixed_frames 1", "vr_mock_fast 2",
                                       "r_norefresh 1", "vr_mock_fingers off 0 0", "vr_mock_fingers main 0 0"] + [
        c for c in os.environ.get("FG_EXTRA", "").split(";") if c]  # e.g. FG_EXTRA="vr_body_collide 0"


def config_cmds(c):
    pitch, yaw, main = c[:3]
    return [f"vr_mock_look {pitch} {yaw}", f"vr_mock_hand main {main}" if main else "vr_mock_hand main"] + (
        c[3] if len(c) > 3 else [])


def run(agent, name, cmds):
    base = f"{KIT}/bases/{agent}/" + ("qbase" + (".lane" + os.environ["QVR_LANE"] if os.environ.get("QVR_LANE") else ""))
    os.makedirs(f"{base}/id1", exist_ok=True)  # (a lane's folder not made yet: run.ps1 makes the rest)
    with open(f"{base}/id1/{name}.cfg", "w", newline="\n") as f:
        f.write("\n".join(cmds + ["toggleconsole", "quit"]) + "\n")
    subprocess.run([BASH, f"{KIT}/run.sh", agent, "-Script", f"exec {name}.cfg", "-Filter", "^$", "-Timeout", "600"],
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    with open(f"{base}/qconsole.log", encoding="latin-1") as f:
        log = f.readlines()
    with open(f"{base}/{name}.log", "w", encoding="latin-1") as f:  # (kept per run, for a look at a failure)
        f.writelines(log)
    # (a line may follow a centred notification's on the same console line)
    return [l[l.index("torchprobe "):].rstrip() for l in log if "torchprobe " in l]


def parse(lines):
    """{tag: {"mode":..., "holder":..., "off": {...}, "main": {...}, "torso": ..., "lamp": (...), ...}}"""
    out = {}
    for l in lines:
        w = l.split()
        tag, rest = w[1], w[2:]
        d = out.setdefault(tag, {})
        if rest[0] == "mode":
            d["mode"], d["holder"] = rest[1], int(rest[3])
        elif rest[0] in ("off", "main"):
            d[rest[0]] = {rest[i]: int(rest[i + 1]) for i in range(1, len(rest) - 1, 2)}
        elif rest[0] == "near":
            d["nearhead"], d["neargun"] = int(rest[2]), int(rest[4])
        elif rest[0] == "move":
            d["move"], d["turn"] = float(rest[1]), float(rest[2])
        elif rest[0] == "gunzone":  # gunzone at along up out radius R muzzle M grip G (metres, from the zone's middle)
            d["zone"], d["zoner"], d["zonemuzzle"], d["zonegrip"] = [float(x) for x in rest[2:5]], float(rest[6]), \
                float(rest[8]), float(rest[10])
        elif rest[0] == "gunmount":  # gunmount slot N at fwd up out turn pitch yaw roll
            d["gunslot"], d["gunat"], d["gunturn"] = int(rest[2]), [float(x) for x in rest[4:7]], [float(x) for x in rest[8:11]]
        elif rest[0] == "clipease":  # clipease CM cm DEG deg (still off its place, easing in)
            d["easecm"], d["easedeg"] = float(rest[1]), float(rest[3])
        elif rest[0] == "mainweapon":  # mainweapon grip V x y z muzzle x y z (the world)
            d["gripvalid"], d["grip"], d["muzzle"] = int(rest[2]), [float(x) for x in rest[3:6]], \
                [float(x) for x in rest[7:10]]
        elif rest[0] == "torso":
            v = [float(x) for x in rest[1::1] if re.match(r"^-?[0-9.]+$", x)]
            d["torso"], d["lamp"], d["offpos"], d["mainpos"] = v[0], v[1:4], v[4:7], v[7:10]
    return out


def centres(agent, settle=30):
    """Where the lamp is for each torso turn, in the mock's tracking space (the off hand's grid centre)."""
    cmds = setup()
    for i, c in enumerate(CONFIGS):
        cmds += config_cmds(c) + [f"vr_mock_hand off {REF[0]} {REF[1]} {REF[2]} {HAND_ROT}"] + waits(settle) + [
            f"vr_flashlight_probe cal{i}"]
    got = parse(run(agent, "fg_cal", cmds))
    result = []
    for i, c in enumerate(CONFIGS):
        g = got[f"cal{i}"]
        d = [g["lamp"][k] - g["offpos"][k] for k in range(3)]
        result.append((REF[0] + d[0] / UNITS_PER_METRE, REF[1] + d[2] / UNITS_PER_METRE, REF[2] - d[1] / UNITS_PER_METRE,
                       g["torso"]))
    return result


def grid(step=0.035, n=4):
    r = [k * step for k in range(-n, n + 1)]
    return [(x, y, z) for x in r for y in r for z in r]


def mounted(agent, only=None):
    cen = centres(agent)
    cmds = setup()
    samples = []
    for i, c in enumerate(CONFIGS):
        if only is not None and i not in only:
            continue
        cx, cy, cz, _ = cen[i]
        cmds += config_cmds(c)
        for j, (dx, dy, dz) in enumerate(grid()):
            tag = f"m{i}_{j}"
            samples.append((tag, i, (cx + dx, cy + dy, cz + dz)))
            cmds += [f"vr_mock_hand off {cx + dx:.4f} {cy + dy:.4f} {cz + dz:.4f} {HAND_ROT}"] + waits(24) + [
                f"vr_flashlight_probe {tag}", "vr_mock_button off grip 1"] + waits(2) + [
                f"vr_flashlight_probe {tag}p", "vr_mock_button off grip 0", "vr_flashlight_home", "vr_flashlight 0"] + waits(2) + [
                "vr_flashlight 1"] + waits(2)
    return judge(run(agent, "fg_mounted", cmds), samples, "off", 0, cen)


def returning(agent):
    """The off hand takes the lamp, holds it out and lets go; the main hand, open and still at a spot near the lamp's
    way home, grips k frames later."""
    cen = centres(agent)
    cmds = setup()
    samples = []
    for i, c in enumerate(CONFIGS[:5]):  # the head's turns (the main hand is the catcher)
        cx, cy, cz, _ = cen[i]
        cmds += config_cmds(c)
        out = (cx + 0.05, cy + 0.12, cz - 0.30)  # held out in front
        for j, f in enumerate([0.55, 0.75, 0.9]):
            for dx in (-0.04, 0.0, 0.04):
                for k in (4, 8, 12, 18, 26):
                    q = [out[a] + (b - out[a]) * f for a, b in enumerate((cx, cy, cz))]
                    q[0] += dx + 0.03  # beside the off hand's way, not in it
                    tag = f"r{i}_{j}_{dx:+.2f}_{k}"
                    samples.append((tag, i, tuple(q)))
                    cmds += [f"vr_mock_hand main {q[0]:.4f} {q[1]:.4f} {q[2]:.4f} -80 0 0",
                             f"vr_mock_hand off {cx:.4f} {cy:.4f} {cz:.4f} {HAND_ROT}"] + waits(24) + [
                        "vr_mock_button off grip 1"] + waits(3) + [
                        f"vr_mock_hand off {out[0]:.4f} {out[1]:.4f} {out[2]:.4f} {HAND_ROT}"] + waits(24) + [
                        "vr_mock_button off grip 0"] + waits(k) + [
                        f"vr_flashlight_probe {tag}", "vr_mock_button main grip 1"] + waits(2) + [
                        f"vr_flashlight_probe {tag}p", "vr_mock_button main grip 0", "vr_flashlight_home", "vr_flashlight 0"] + waits(2) + [
                        "vr_flashlight 1"] + waits(2)
                cmds += config_cmds(c)
    return judge(run(agent, "fg_returning", cmds), samples, "main", 1, cen)


FPS = 72  # the mock's fixed frames (vr_fixed_frames 1: 1/72 s each)
SCALES = {  # the time scales the timing test runs at
    "1": [],
    "timescale0.3": ["vr_timescale 0.3"],
    "bullettime": ["vr_bullettime_duration 100000", "vr_bullettime"],
}


def path(a, b, speed):
    """The hand's places, one per frame, from a to b at `speed` m/s (b the last)."""
    d = sum((b[k] - a[k]) ** 2 for k in range(3)) ** 0.5
    n = max(1, round(d / (speed / FPS)))
    return [tuple(a[k] + (b[k] - a[k]) * (i / n) for k in range(3)) for i in range(1, n + 1)]


def hand_cmd(p):
    return f"vr_mock_hand off {p[0]:.4f} {p[1]:.4f} {p[2]:.4f} {HAND_ROT}"


def trial(tag, start, frames, press, hold=50):
    """The off hand open and still at `start`, then one place a frame (`frames`); its grip pressed at frame `press`
    (counted from the first move; past the end: that many frames after it stopped) and held `hold` frames after the
    last move, then probed."""
    cmds = [hand_cmd(start), "vr_mock_button off grip 0"] + waits(30)
    total = max(len(frames), press + 1)
    for i in range(total):
        if i == press:
            cmds.append("vr_mock_button off grip 1")
        if i < len(frames):
            cmds.append(hand_cmd(frames[i]))
        cmds.append("wait")
    return cmds + waits(hold) + [f"vr_flashlight_probe {tag}", "vr_mock_button off grip 0", "vr_flashlight_home", "vr_flashlight 0"] + waits(
        2) + ["vr_flashlight 1"] + waits(2)


def timing(agent, only=None):
    """"Highlighted implies grabbing works" at any timing and speed, also in slow motion: the off hand reaches the lamp
    from 33 cm out in front at several speeds, its grip pressed at several moments round its arrival (on its way, from
    20 cm out, to after it stopped), and stays there with the grip held: it must hold the lamp. Since round 26 (a holster
    slot like the others) these take it too: a punch out and back with the grip pressed on the way out; a grip pressed at
    the lamp, the hand going on 15 cm past it; a grip pressed 33 cm out (a hand that reaches the lamp already closed).
    The control left (time scale 1): a grip closed 1.5 s before the hand gets there."""
    # Calibrate after the torso has finished turning, as it has by the repeated reaches.
    cen = centres(agent, settle=180)
    ok = True
    for scale, extra in SCALES.items():
        if only is not None and scale not in only:
            continue
        cmds = setup() + extra + waits(90) + ["vr_slowmo_probe"]
        samples = []  # (tag, should take)
        for i in (0, 3, 4):  # the head's yaw 0, 45, -45
            cx, cy, cz, _ = cen[i]
            c = (cx, cy, cz)
            cmds += config_cmds(CONFIGS[i])
            start = (cx + 0.05, cy + 0.12, cz - 0.30)
            for speed in (0.4, 0.8, 1.5, 2.2):
                frames = path(start, c, speed)
                step = speed / FPS
                for k in (-14, -6, -2, 0, 2, 6, 12, 30):
                    if -k * step > 0.2:
                        continue  # pressed more than 20 cm out (a control below)
                    press = len(frames) - 1 + k
                    tag = f"t{scale}_{i}_{speed}_{k}"
                    # Pressed outside the grab zone is a hand arriving closed: no grab.
                    samples.append((tag, -k * step <= GRAB_ZONE))
                    cmds += trial(tag, start, frames, press)
            # Round 26 ("flashgrab": the belt torch is a holster slot like the others): what were controls until then take
            # it too. A punch from the lamp out 35 cm at 3 m/s and back, the grip pressed at the lamp as it leaves.
            out = (cx + 0.02, cy + 0.08, cz - 0.35)
            punch = path(c, out, 3.0) + path(out, c, 3.0)
            tag = f"t{scale}_{i}_punch"
            samples.append((tag, True))
            cmds += trial(tag, c, punch, 0)
            # Pressed at the lamp while moving through it, then 15 cm past it (a quick grab, no dwell).
            away = (cx - 0.15, cy, cz)
            tag = f"t{scale}_{i}_away"
            samples.append((tag, True))
            cmds += trial(tag, start, frames_through(start, c, away), len(path(start, c, 1.5)) - 1)
            # Controls (his call 2026-11-26: no closed-hand grab): pressed 33 cm out, the hand comes to the lamp closed,
            # 0.8 s later: takes nothing.
            tag = f"c{scale}_{i}_closed"
            samples.append((tag, False))
            cmds += trial(tag, start, path(start, c, 0.4), 0)
            # And closed 1.5 s before it gets there.
            if scale == "1":
                tag = f"c{scale}_{i}_stale"
                samples.append((tag, False))
                cmds += trial(tag, start, [start] * 108 + path(start, c, 1.5), 0)
        lines = run(agent, "fg_timing", cmds)
        got = parse(lines)
        with open(f"{KIT}/bases/{agent}/" + ("qbase" + (".lane" + os.environ["QVR_LANE"] if os.environ.get("QVR_LANE") else "")) + "/qconsole.log", encoding="latin-1") as f:
            probe = [l.split()[2] for l in f if l.startswith("probe scale")]
        bad = []
        taken = 0
        game = []
        for tag, want in samples:
            g = got.get(tag)
            took = bool(g) and g["mode"] == "held" and g["holder"] == 0
            taken += took
            # Pressed on the way nearer a holster than the lamp (pressgame: the game's grip wins there, a draw; no late
            # grip): not the lamp's. The reach passes the left chest holster at the head's yaw -45; whether a press 18 cm
            # out is nearer it turns on a degree of the torso's turn (the trials before), so it is not a failure.
            if want and not took and g and g.get("off", {}).get("pressgame"):
                game.append(tag)
                continue
            if took != want:
                bad.append(tag + (" (no probe)" if not g else ""))
        pos = sum(1 for _, w in samples if w)
        print(f"  scale {scale} (in effect: {probe[:1]}): {len(samples)} trials ({pos} reaches, {len(samples) - pos} controls), taken {taken}, "
              f"wrong {len(bad)} {bad[:8]}; pressed at a holster (the game's) {game}")
        ok = ok and not bad
    return ok


# Thumbstick locomotion during a trial (archive/ROUND21.md, "Flashlight: grabbing on the move"): the off stick moves (walk,
# run, strafe, backwards), the main stick turns (smooth, vr_snap_turn 0). Each trial reverses the move of the one
# before (facing the other way), so that the player goes back and forth.
# Each trial starts at vrfiringrange's start (open floor some 300 units round it; setpos turns noclip on, noclip then
# off), facing so that it moves along the range's x (open both ways; the lamp's places are the play space's, measured
# on e1m1).
MOVES = {
    "stand": ("0 0", "0 0", 90),
    "walk": ("0 0.5", "0 0", 90),
    "run": ("0 1", "0 0", 90),
    "strafe": ("1 0", "0 0", 0),
    "turn": ("0 0", "1 0", 90),
    "runturn": ("0.5 1", "-0.7 0", 90),
}


def moving_trial(tag, start, frames, press, move, flip, hold=20):
    """As trial(), the stick(s) pushed from 8 frames before the first move to the probe, `hold` frames after the
    arrival and the press (the lamp must be in the hand while the player still moves); the speed probed at the press
    ({tag}v)."""
    yaw = move[2] + (180 if flip else 0)
    cmds = [f"setpos 316 -556 56 0 {yaw} 0", "noclip", hand_cmd(start), "vr_mock_button off grip 0"] + waits(10) + [
        f"vr_mock_stick off {move[0]}", f"vr_mock_stick main {move[1]}"] + waits(8)
    total = max(len(frames), press + 1) + hold
    for i in range(total):
        if i == press:
            cmds += ["vr_mock_button off grip 1", f"vr_flashlight_probe {tag}v"]
        if i < len(frames):
            cmds.append(hand_cmd(frames[i]))
        cmds.append("wait")
    return cmds + [f"vr_flashlight_probe {tag}", "vr_mock_stick off 0 0", "vr_mock_stick main 0 0", "vr_mock_button off grip 0", "vr_flashlight_home", "vr_flashlight 0"] + waits(2) + ["vr_flashlight 1"] + waits(2)


def moving(agent):
    """Grabbing on the move: the player moved by the thumbsticks (MOVES), the off hand (a) already at the lamp, still
    in the play space, the grip pressed; (b) reaching it from 33 cm out at 0.8 and 1.5 m/s, the grip pressed 6 frames
    before, at and 6 frames after the arrival. All within the grab zone at the press must take it (6 frames early at
    1.5 m/s is 12.5 cm out: a closed arrival, must not). Control: a punch out of the lamp and back, the grip pressed 5
    frames in (past the zone), must not."""
    cen = centres(agent)
    # (the stick moves relative to the head.) vr_body_motion 0: the reaches aim at the lamp's places measured standing
    # (centres()); since bodylean (ROUND26) a running body leans and its hips, the belt torch with them, go 3-4 cm
    # back and down, so that a press 6 frames early at 0.8 m/s (6.7 cm out of the standing place) was 10-11 cm from the
    # lamp as drawn: a closed arrival, rightly not taken (ROUND26 "relruns"). Here the grab on the move is what's tested.
    cmds = setup("vrfiringrange") + ["vr_snap_turn 0", "vr_movement_mode 1", "vr_body_motion 0"]
    samples = []  # (tag, move, should take)
    flip = False
    for i in (0, 3, 4):
        cx, cy, cz, _ = cen[i]
        c = (cx, cy, cz)
        start = (cx + 0.05, cy + 0.12, cz - 0.30)
        for name, move in MOVES.items():
            cmds += config_cmds(CONFIGS[i])
            tag = f"v{name}_{i}_still"
            samples.append((tag, name, True))
            cmds += moving_trial(tag, c, [c], 0, move, flip)
            flip = not flip
            for speed in (0.8, 1.5):
                frames = path(start, c, speed)
                for k in (-6, 0, 6):
                    tag = f"v{name}_{i}_{speed}_{k}"
                    # As timing(): pressed outside the grab zone (1.5 m/s, 6 frames early: 12.5 cm) is a hand arriving
                    # closed, no grab since noclosedgrab (his call 2026-11-26).
                    samples.append((tag, name, -k * speed / FPS <= GRAB_ZONE))
                    cmds += moving_trial(tag, start, frames, len(frames) - 1 + k, move, flip)
                    flip = not flip
            # Control: a punch out of the lamp and back, the grip pressed 5 frames in (21 cm out, past the grab zone):
            # the hand comes back closed, takes nothing. (Pressed 2 frames in, 8 cm out, it was in the zone: since the
            # belt torch is a holster slot that takes it, as timing()'s punch, so it was no control any more.)
            out = (cx + 0.02, cy + 0.08, cz - 0.35)
            tag = f"v{name}_{i}_punch"
            samples.append((tag, name, False))
            cmds += moving_trial(tag, c, path(c, out, 3.0) + path(out, c, 3.0), 5, move, flip)
            flip = not flip
    got = parse(run(agent, "fg_moving", cmds))
    ok = True
    for name in MOVES:
        mine = [(t, w) for t, n, w in samples if n == name]
        bad = []
        taken = 0
        speeds, turns = [], []
        for tag, want in mine:
            g, v = got.get(tag), got.get(tag + "v", {})
            if "move" in v:
                speeds.append(v["move"])
                turns.append(v["turn"])
            took = bool(g) and g.get("mode") == "held" and g.get("holder") == 0
            taken += took and want
            if took != want:
                bad.append(tag + (" (no probe)" if not g or "mode" not in g else ""))
        pos = sum(1 for _, w in mine if w)
        sp = sorted(speeds)
        print(f"  {name:8s} speed at the press {sp[0] if sp else 0:.0f}..{sp[-1] if sp else 0:.0f} u/s, turn "
              f"{max(turns) if turns else 0:.0f} deg/s: {pos} reaches taken {taken}, {len(mine) - pos} controls; wrong "
              f"{len(bad)} {bad[:6]}")
        ok = ok and not bad
    return ok


def options(agent):
    """The flashlight's leniency settings and its clipping on when let go (archive/ROUND21.md, "grabbing on the move"):
    vr_flashlight_grab_range (the off hand 6, 12 and 15 cm in front of the lamp (inwards, a hotspot of the game's is nearer), gripped: at 1 only the first is taken, at 2
    all); vr_flashlight_head_range (the held torch moved out from the left temple: the reach that lights the head's zone
    grows with it) and vr_flashlight_auto_head (let go in the zone: on the head with it, home without); the same with
    a shotgun in the main hand, vr_flashlight_gun_range and vr_flashlight_auto_gun."""
    cen = centres(agent)
    cx, cy, cz, _ = cen[0]
    zone = ["vr_flashlight_head_zone_forward 0", "vr_flashlight_head_zone_up 0.04", "vr_flashlight_head_zone_out 0",
            "vr_flashlight_head_zone_radius 0.1"]  # (fixed: the head sweep's path; the shipped zone is higher)
    solve, _ = gun_calib(agent, cen)
    cmds = setup() + zone + config_cmds(CONFIGS[0])
    samples = []
    for rng in (1, 2):
        for off in (0.06, 0.12, 0.15):
            tag = f"g{rng}_{off}"
            samples.append(("grab", tag, rng, off))
            cmds += [f"vr_flashlight_grab_range {rng}", f"vr_mock_hand off {cx:.4f} {cy:.4f} {cz - off:.4f} {HAND_ROT}"] +                 waits(24) + ["vr_mock_button off grip 1"] + waits(3) + [f"vr_flashlight_probe {tag}", "vr_mock_button off grip 0",
                                                                         "vr_flashlight_home", "vr_flashlight 0"] + waits(2) + ["vr_flashlight 1"] + waits(2)
    cmds += ["vr_flashlight_grab_range 1"]

    def take():
        return config_cmds(CONFIGS[0]) + [f"vr_mock_hand off {cx:.4f} {cy:.4f} {cz:.4f} {HAND_ROT}"] + waits(24) + [
            "vr_mock_button off grip 1"] + waits(3)

    def release(tag):
        return ["vr_mock_button off grip 0"] + waits(3) + [f"vr_flashlight_probe {tag}", "vr_flashlight_home", "vr_flashlight 0"] + waits(2) + [
            "vr_flashlight 1"] + waits(2)

    # The head: the held torch out from the left temple (looking ahead), its zone lit or not, per range.
    head = [(-0.06 - 0.02 * k, 1.74, -0.08) for k in range(14)]  # (the torch's middle 11 cm behind and 3 cm over the hand)
    gunOut = [0.02 * k for k in range(14)]  # from the shotgun's zone's middle in towards the body
    gun = [solve((0.0, 0.0, -o)) for o in gunOut]
    gunCmds = GUN_CMDS
    for what, pts, extra, cvar in (("head", head, [], "vr_flashlight_head_range"), ("gun", gun, gunCmds, "vr_flashlight_gun_range")):
        for rng in (1, 2):
            cmds += [f"{cvar} {rng}"]
            cmds += take() + extra + ["vr_mock_look 0 0"]
            for j, q in enumerate(pts):
                cmds += [f"vr_mock_hand off {q[0]:.4f} {q[1]:.4f} {q[2]:.4f} 0 0 0"] + waits(6) + [
                    f"vr_flashlight_probe s{what}{rng}_{j}"]
            cmds += release(f"s{what}{rng}_x")
        cmds += [f"{cvar} 1"]
        if extra:
            cmds += ["vr_mock_button main grip 0", "impulse 1", "vr_mock_hand main"] + waits(10)
    cmds += ["vr_mock_button main grip 0", "impulse 1", "vr_mock_hand main"]
    got = parse(run(agent, "fg_sweep", cmds))
    ok = True
    for _, tag, rng, off in samples:
        g = got.get(tag, {})
        took = g.get("mode") == "held" and g.get("holder") == 0
        want = off < 0.09 * rng
        print(f"  grab range {rng}: {off * 100:.0f} cm in front of the lamp, taken {int(took)} (want {int(want)})")
        ok = ok and took == want

    def reach(what, rng, key):
        lit = [j for j in range(14) if got.get(f"s{what}{rng}_{j}", {}).get(key)]
        return max(lit) if lit else -1

    h1, h2 = reach("head", 1, "nearhead"), reach("head", 2, "nearhead")
    g1, g2 = reach("gun", 1, "neargun"), reach("gun", 2, "neargun")
    print(f"  head zone lit out to {head[h1][0] if h1 >= 0 else 0:.2f} m (range 1), {head[h2][0] if h2 >= 0 else 0:.2f} m "
          f"(range 2); gun zone {gunOut[g1] if g1 >= 0 else 0:.2f} m in from its middle (range 1), "
          f"{gunOut[g2] if g2 >= 0 else 0:.2f} m (range 2)")
    ok = ok and 0 <= h1 < h2 and 0 <= g1 < g2
    # Let go in the zone: clipped on with the option, home without; range 1 at range 2's farthest spot: not lit, home.
    cmds = setup() + zone
    trials = []
    if h2 >= 0 and g2 >= 0:
        for auto in (0, 1):
            for rng, j in ((2, h2), (1, h2), (1, max(h1, 0))):
                tag = f"ah{auto}_{rng}_{j}"
                want = "onhead" if auto and (rng == 2 or j <= h1) else "returning"
                trials.append((tag, want))
                q = head[j]
                cmds += [f"vr_flashlight_auto_head {auto}", f"vr_flashlight_head_range {rng}"] + take() + [
                    "vr_mock_look 0 0", f"vr_mock_hand off {q[0]:.4f} {q[1]:.4f} {q[2]:.4f} 0 0 0"] + waits(12) + release(tag)
            for rng, j in ((2, g2), (1, g2), (1, max(g1, 0))):
                q = gun[j]
                tag = f"ag{auto}_{rng}_{j}"
                trials.append((tag, "ongun" if auto and (rng == 2 or j <= g1) else "returning"))
                cmds += ["vr_flashlight_head_range 1", f"vr_flashlight_gun_range {rng}", f"vr_flashlight_auto_gun {auto}"] + take() + gunCmds + [
                    "vr_mock_look 0 0", f"vr_mock_hand off {q[0]:.4f} {q[1]:.4f} {q[2]:.4f} 0 0 0"] + waits(12) + release(tag) + [
                    "vr_mock_button main grip 0", "impulse 1", "vr_mock_hand main"] + waits(10)
        cmds += ["vr_flashlight_gun_range 1"]
        got = parse(run(agent, "fg_auto", cmds))
    for tag, want in trials:
        mode = got.get(tag, {}).get("mode")
        print(f"  {tag}: let go, {mode} (want {want})")
        ok = ok and mode == want
    return ok and bool(trials)


GUN_CMDS = ["vr_weapon_grip_mode 1", "vr_mock_hand main 0.25 1.3 -0.35 0 0 0", "vr_mock_button main grip 1",
            "impulse 154"] + waits(30)  # the shotgun held ahead in the main hand
GUN_DROP = ["vr_mock_button main grip 0", "impulse 1", "vr_mock_hand main"] + waits(10)


def take_cmds(cen):
    """The off hand takes the belt torch (the first torso turn), the shotgun in the main hand, looking ahead."""
    cx, cy, cz, _ = cen[0]
    return config_cmds(CONFIGS[0]) + [f"vr_mock_hand off {cx:.4f} {cy:.4f} {cz:.4f} {HAND_ROT}"] + waits(24) + [
        "vr_mock_button off grip 1"] + waits(3) + GUN_CMDS + ["vr_mock_look 0 0"]


def solve3(m, v):
    """x with m x = v (3x3, Cramer)."""
    def det(a):
        return (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
                a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    d = det(m)
    out = []
    for c in range(3):
        mc = [[v[r] if k == c else m[r][k] for k in range(3)] for r in range(3)]
        out.append(det(mc) / d)
    return out


def gun_calib(agent, cen):
    """The off hand (turned 0 0 0) holding the torch by the shotgun: where it puts the torch's middle from the gun's
    zone's middle (along the gun, up, out), from the hand at four places (the torch is rigid in the hand: linear).
    Returns solve(target) -> the hand's place putting the middle at `target` from the zone's middle, and the probe at
    the first place (the zone's radius, the muzzle and the grip along the gun from the middle). Also the zone moved by
    the shotgun's own Torch Forward (-0.15 m): {"own": probe}."""
    p0 = (0.15, 1.25, -0.6)
    steps = [(0, 0, 0), (0.05, 0, 0), (0, 0.05, 0), (0, 0, 0.05)]
    cmds = setup() + take_cmds(cen)
    for k, d in enumerate(steps):
        cmds += [f"vr_mock_hand off {p0[0] + d[0]:.4f} {p0[1] + d[1]:.4f} {p0[2] + d[2]:.4f} 0 0 0"] + waits(6) + [
            f"vr_flashlight_probe gc{k}"]
    cmds += ["vr_wofs_torch_fwd_02 -0.15"] + waits(3) + ["vr_flashlight_probe gcown", "vr_wofs_torch_fwd_02 0"] + GUN_DROP
    got = parse(run(agent, "fg_guncal", cmds))
    z = [got.get(f"gc{k}", {}).get("zone") for k in range(4)]
    if not all(z):
        raise RuntimeError("gun_calib: no gunzone probe (the torch not held, or no gun in the main hand)")
    jac = [[(z[c + 1][r] - z[0][r]) / 0.05 for c in range(3)] for r in range(3)]  # d(zone coords) / d(hand), per axis

    def solve(target):
        dx = solve3(jac, [target[r] - z[0][r] for r in range(3)])
        return tuple(p0[c] + dx[c] for c in range(3))
    return solve, {"base": got["gc0"], "own": got.get("gcown", {})}


def gunzone(agent):
    """The gun's clip zone (NOTES.md vrfiringrange_2026-10-02_15-46-47): only round the torch's place on the gun. The
    held torch's middle swept along the shotgun's line through the zone's middle, from 30 cm behind the gun's hand (its
    butt) to 15 cm past the muzzle: lit (near gun) only within the zone's radius of its middle, nowhere by the hand or
    the butt. Then let go (Clip on Gun When Let Go, left at its default) at the middle: on the gun; at the butt and
    mid-gun (between the hand and the zone): home. And the shotgun's own Torch Forward moves the zone with the torch."""
    cen = centres(agent)
    solve, cal = gun_calib(agent, cen)
    base = cal["base"]
    r, muzzle, grip = base["zoner"], base["zonemuzzle"], base["zonegrip"]
    print(f"  zone radius {r:.3f} m; from its middle the muzzle {muzzle:+.3f} m, the gun's hand {grip:+.3f} m along the gun")
    ok = r > 0.05 and grip < -r  # (the hand outside the zone: the gun is longer than the zone)
    own = cal["own"].get("zonemuzzle")
    moved = own - muzzle if own is not None else 0.0
    good = abs(moved - 0.15) < 0.003
    print(f"  Torch Forward -0.15 m: the zone's middle moved {-moved:+.3f} m along the gun: {'ok' if good else 'WRONG'}")
    ok = ok and good
    alongs = [grip - 0.30 + 0.03 * k for k in range(int((muzzle + 0.15 - (grip - 0.30)) / 0.03) + 1)]
    cmds = setup() + take_cmds(cen)
    for j, a in enumerate(alongs):
        q = solve((a, 0.0, 0.0))
        cmds += [f"vr_mock_hand off {q[0]:.4f} {q[1]:.4f} {q[2]:.4f} 0 0 0"] + waits(6) + [f"vr_flashlight_probe gz{j}"]
    cmds += ["vr_mock_button off grip 0"] + waits(3) + GUN_DROP
    # Let go: at the middle, at the butt (20 cm behind the hand), mid-gun (half way from the hand to the zone's edge).
    trials = [("lmid", 0.0, "ongun"), ("lbutt", grip - 0.20, "returning"), ("lhalf", 0.5 * (grip - r), "returning")]
    for tag, a, _ in trials:
        q = solve((a, 0.0, 0.0))
        cmds += ["vr_flashlight_home", "vr_flashlight 0"] + waits(2) + ["vr_flashlight 1"] + waits(2) + take_cmds(cen) + [
            f"vr_mock_hand off {q[0]:.4f} {q[1]:.4f} {q[2]:.4f} 0 0 0"] + waits(12) + [
            "vr_mock_button off grip 0"] + waits(3) + [f"vr_flashlight_probe {tag}"] + GUN_DROP
    got = parse(run(agent, "fg_gunzone", cmds))
    lit, wrong, byHand = [], 0, 0
    for j, a in enumerate(alongs):
        g = got.get(f"gz{j}", {})
        if "zone" not in g:
            print(f"  gz{j}: no probe")
            ok = False
            continue
        dist = sum(x * x for x in g["zone"]) ** 0.5
        if g["neargun"]:
            lit.append(a)
        want = dist < r
        if abs(dist - r) > 0.01 and bool(g["neargun"]) != want:
            wrong += 1
            print(f"  along {a:+.3f} (middle {dist:.3f} m from the zone's): lit {g['neargun']} (want {int(want)})")
        if g["neargun"] and a < grip + 0.05:
            byHand += 1
    print(f"  swept {len(alongs)} spots along the gun ({alongs[0]:+.2f} to {alongs[-1]:+.2f} m): lit from "
          f"{min(lit) if lit else 0:+.3f} to {max(lit) if lit else 0:+.3f} m; wrong {wrong}, lit by the hand or the butt {byHand}")
    ok = ok and bool(lit) and wrong == 0 and byHand == 0
    for tag, a, want in trials:
        mode = got.get(tag, {}).get("mode")
        print(f"  let go {a:+.3f} m along the gun ({tag}): {mode} (want {want})")
        ok = ok and mode == want
    return ok


# Weapon Offsets > Flashlight (vr_wofs_torch_*): (impulse, slot, the weapon's own offsets: metres forward, up, out;
# degrees pitch, yaw, roll; and a slot it inherits from, or None).
PERGUN = [(154, 1, (0.05, 0.02, 0.03, 10, 0, 0), None),  # the shotgun
          (156, 3, (-0.04, -0.01, 0.0, 0, 8, 20), None),  # the nailgun
          (157, 4, None, 3)]  # the super nailgun, inheriting the nailgun's (its own at 0)
TORCH_KEYS = ("fwd", "up", "out", "pitch", "yaw", "roll")


def pergun(agent):
    """The flashlight clipped on two weapons with different offsets of their own (and a third inheriting one's): each
    sits at its weapon's spot and angle. vr_flashlight_clip_gun right clips it on the main hand's gun; the probe prints
    its middle from the muzzle (along the gun, up, out) and its turn (beam pitch, yaw out, roll out). Run once with
    every offset 0, once with them set: the difference is the weapon's offsets (the turn about the middle leaves it in
    place; the roll read off the switch, after the yaw: atan(tan(roll) / cos(yaw)))."""
    import math
    got = []
    for phase in ("base", "own"):
        cmds = setup() + ["vr_flashlight 1", "vr_weapon_grip_mode 1", "vr_mock_look 0 0"]
        for imp, slot, own, inherit in PERGUN:
            vals = own if phase == "own" and own else (0, 0, 0, 0, 0, 0)
            cmds += [f"vr_wofs_torch_{k}_{slot + 1:02d} {v}" for k, v in zip(TORCH_KEYS, vals)]
            if inherit is not None:
                cmds += [f"vr_wofs_inherit_{slot + 1:02d} {inherit + 1}"]
        for imp, slot, own, inherit in PERGUN:
            cmds += ["vr_mock_button main grip 0", "impulse 1", "vr_mock_hand main"] + waits(10) + [
                "vr_mock_hand main 0.25 1.3 -0.35 0 0 0", "vr_mock_button main grip 1", f"impulse {imp}"] + waits(30) + [
                "vr_flashlight_clip_gun right"] + waits(30) + [f"vr_flashlight_probe {phase}{imp}"]  # (eased in)
        cmds += ["vr_mock_button main grip 0", "impulse 1", "vr_mock_hand main"]
        cmds += [f"vr_wofs_torch_{k}_{slot + 1:02d} 0" for _, slot, _, _ in PERGUN for k in TORCH_KEYS]
        cmds += [f"vr_wofs_inherit_{slot + 1:02d} 0" for _, slot, _, inherit in PERGUN if inherit is not None]
        got.append(parse(run(agent, f"fg_pergun_{phase}", cmds)))
    base, own = got
    ok = True
    owns = {slot: o for _, slot, o, _ in PERGUN}
    for imp, slot, o, inherit in PERGUN:
        b, g = base.get(f"base{imp}", {}), own.get(f"own{imp}", {})
        want = owns[inherit] if inherit is not None else o
        if g.get("mode") != "ongun" or "gunat" not in b or "gunat" not in g:
            print(f"  impulse {imp}: not on the gun ({g.get('mode')})")
            ok = False
            continue
        d = [g["gunat"][i] - b["gunat"][i] for i in range(3)]
        t = [g["gunturn"][i] - b["gunturn"][i] for i in range(3)]
        wroll = math.degrees(math.atan2(math.sin(math.radians(want[5])),
                                        math.cos(math.radians(want[5])) * math.cos(math.radians(want[4]))))
        wt = [want[3], want[4], wroll]
        good = (g["gunslot"] == slot and all(abs(d[i] - want[i]) < 0.002 for i in range(3)) and
                all(abs(t[i] - wt[i]) < 0.5 for i in range(3)))
        print(f"  impulse {imp} (slot {g['gunslot']}{', inheriting ' + str(inherit) if inherit is not None else ''}): "
              f"moved {d[0]:+.3f} {d[1]:+.3f} {d[2]:+.3f} m, turned {t[0]:+.1f} {t[1]:+.1f} {t[2]:+.1f} deg "
              f"(want {want[0]:+.3f} {want[1]:+.3f} {want[2]:+.3f}, {wt[0]:+.1f} {wt[1]:+.1f} {wt[2]:+.1f}); base at "
              f"{b['gunat'][0]:+.3f} {b['gunat'][1]:+.3f} {b['gunat'][2]:+.3f} turn {b['gunturn'][0]:+.1f} "
              f"{b['gunturn'][1]:+.1f} {b['gunturn'][2]:+.1f}: {'ok' if good else 'WRONG'}")
        ok = ok and good
    return ok


def ease_series(got, prefix, n):
    """The clipease probes prefix0..prefix{n-1}: [(mode, cm, deg)]."""
    return [(got.get(f"{prefix}{k}", {}).get("mode"), got.get(f"{prefix}{k}", {}).get("easecm"),
             got.get(f"{prefix}{k}", {}).get("easedeg")) for k in range(n)]


def judge_ease(name, series, want_mode, eased):
    """On at once (want_mode from the first frame); eased: starting off its place, coming in without going back, on its
    place by the end. Not eased (vr_flashlight_clip_time 0): on its place at once."""
    modes_ok = all(m == want_mode for m, _, _ in series)
    cms = [c if c is not None else -1.0 for _, c, _ in series]
    degs = [d if d is not None else -1.0 for _, _, d in series]
    done = next((k for k, c in enumerate(cms) if c < 0.05 and degs[k] < 0.2), -1)
    if eased:
        mono = all(cms[k + 1] <= cms[k] + 0.01 and degs[k + 1] <= degs[k] + 0.05 for k in range(len(cms) - 1))
        good = modes_ok and (cms[0] > 1.0 or degs[0] > 5.0) and mono and done > 1
    else:
        good = modes_ok and done == 0
    print(f"  {name}: modes {'all ' + want_mode if modes_ok else [m for m, _, _ in series]}; first frame "
          f"{cms[0]:.1f} cm {degs[0]:.0f} deg off its place, then " +
          " ".join(f"{c:.1f}/{d:.0f}" for c, d in list(zip(cms, degs))[1:8]) +
          f" ...; on it from frame {done}: {'ok' if good else 'WRONG'}")
    return good


def clipon(agent):
    """Clipping on (NOTES.md vrfiringrange_2026-10-02_19-23-18, _19-24-04). The ease: the torch on the gun or the head at
    once (the mode from the first frame after), drawn easing in from where it was over vr_flashlight_clip_time (the probe's
    clipease: cm and degrees still off its place), not at all with 0. From the hand (B/Y at the zone's middle), from the
    belt onto the gun and onto the head (vr_flashlight_clip_gun / _clip_head: a big turn). And Flashlight Can Clip On
    (vr_wofs_torch_clip_NN) off on the shotgun: no zone, B/Y flips the grip, let go goes home, the command refuses; turned
    off while on it, it goes home."""
    cen = centres(agent)
    solve, _ = gun_calib(agent, cen)
    q = solve((0.0, 0.0, 0.0))
    at_zone = [f"vr_mock_hand off {q[0]:.4f} {q[1]:.4f} {q[2]:.4f} 0 0 0"] + waits(6)
    reset = ["vr_flashlight_home", "vr_flashlight 0"] + waits(2) + ["vr_flashlight 1"] + waits(2)
    n = 24

    def series(prefix):
        out = []
        for k in range(n):
            out += waits(1) + [f"vr_flashlight_probe {prefix}{k}"]
        return out
    cmds = setup() + ["vr_flashlight 1", "vr_flashlight_clip_time 0.15"]
    cmds += take_cmds(cen) + at_zone + ["vr_flashlight_probe hpre", "vr_mock_button off secondary 1"] + series("h") + [
        "vr_mock_button off secondary 0", "vr_mock_button off grip 0"] + waits(3) + GUN_DROP + reset
    cmds += GUN_CMDS + ["vr_flashlight_clip_gun right"] + series("b") + GUN_DROP + reset
    cmds += ["vr_flashlight_clip_time 0"] + GUN_CMDS + ["vr_flashlight_clip_gun right"] + series("z") + GUN_DROP + reset
    cmds += ["vr_flashlight_clip_time 0.15", "vr_flashlight_clip_head right"] + series("d") + reset
    # Flashlight Can Clip On off on the shotgun (slot 2).
    cmds += ["vr_wofs_torch_clip_02 0", "vr_flashlight_auto_gun 1"] + take_cmds(cen) + at_zone + [
        "vr_flashlight_probe nnear", "vr_mock_button off secondary 1"] + waits(3) + ["vr_mock_button off secondary 0"] + \
        waits(3) + ["vr_flashlight_probe nby", "vr_mock_button off grip 0"] + waits(3) + ["vr_flashlight_probe nlet"] + \
        waits(3) + ["vr_flashlight_clip_gun right"] + waits(3) + ["vr_flashlight_probe ncmd", "vr_wofs_torch_clip_02 1"] + \
        waits(2) + ["vr_flashlight_clip_gun right"] + waits(3) + ["vr_flashlight_probe non", "vr_wofs_torch_clip_02 0"] + \
        waits(3) + ["vr_flashlight_probe noff", "vr_wofs_torch_clip_02 1"] + GUN_DROP
    got = parse(run(agent, "fg_clipon", cmds))
    ok = got.get("hpre", {}).get("neargun") == 1
    print(f"  held at the shotgun's zone: lit {got.get('hpre', {}).get('neargun')} (want 1)")
    # (The press is read at the next frame's input, before its view: h0 is on the gun, its clipease the last view's.)
    h = ease_series(got, "h", n)
    print(f"  B/Y: on the gun at the first probe after it: {h[0][0]} (its view not drawn yet)")
    ok = h[0][0] == "ongun" and judge_ease("B/Y from the hand onto the gun", h[1:], "ongun", True) and ok
    ok = judge_ease("from the belt onto the gun", ease_series(got, "b", n), "ongun", True) and ok
    ok = judge_ease("from the belt onto the gun, Clip-On Transition 0", ease_series(got, "z", n), "ongun", False) and ok
    ok = judge_ease("from the belt onto the head", ease_series(got, "d", n), "onhead", True) and ok
    checks = [("nnear", "neargun", 0, "held at the zone, Can Clip On off: lit"),
              ("nby", "mode", "held", "B/Y there: still"),
              ("nlet", "mode", "returning", "let go there (Clip on Gun When Let Go on):"),
              ("ncmd", "mode", "returning", "vr_flashlight_clip_gun:"),
              ("non", "mode", "ongun", "Can Clip On back on, vr_flashlight_clip_gun:"),
              ("noff", "mode", "returning", "turned off while on it:")]
    for tag, key, want, what in checks:
        v = got.get(tag, {}).get(key)
        print(f"  {what} {v} (want {want})")
        ok = ok and v == want
    return ok


def frames_through(a, b, c):
    return path(a, b, 1.5) + path(b, c, 1.5)


def judge(lines, samples, hand, handIndex, cen):
    got = parse(lines)
    lit = taken = bad = litNotTaken = takenNotLit = 0
    drawnOff = [0, 0]  # [drawn at the lamp, unlit; lit, drawn away from it]
    why = {}
    perConfig = {}
    for tag, i, pos in samples:
        pre, post = got.get(tag), got.get(tag + "p")
        if not pre or not post or hand not in pre:
            bad += 1
            continue
        h = pre[hand]
        if not h["empty"]:
            bad += 1
            continue
        took = post["mode"] == "held" and post["holder"] == handIndex
        # Lit as the press saw it: the probe before the press reads the view before the one the press is judged after
        # (the mock's button is read the frame after), a frame stale for a lamp springing home (Returning: after a
        # spot's take, the next spot's too): at the reach's very edge it was lit there and dark when pressed.
        hp = post.get(hand, {})
        if "presses" in hp and hp["presses"] == h.get("presses", -1) + 1:
            h = dict(h, lit=hp["presslit"])
        lit += h["lit"]
        taken += took
        pc = perConfig.setdefault(i, [0, 0, 0])
        pc[0] += h["lit"]
        pc[1] += took
        if h["lit"] and not took:
            litNotTaken += 1
            pc[2] += 1
            reason = ("game hotspot %d" % h["hotspot"]) if h["game"] else "not at (game's hands)" if not h["at"] else \
                "moving" if not h["still"] else "other"
            why[reason] = why.get(reason, 0) + 1
            if litNotTaken <= 6:
                print(f"  FAIL {tag} hand {pos[0]:.3f} {pos[1]:.3f} {pos[2]:.3f} torso {pre.get('torso', 0):.1f}: {reason}")
        if took and not h["lit"]:
            takenNotLit += 1
        if h.get("drawn", 0) != h["lit"] and h["at"] == h["lit"]:  # (the lamp judged right, the hand drawn elsewhere)
            drawnOff[h["lit"]] += 1
    print(f"{len(samples)} spots ({bad} unusable), lit {lit}, taken {taken}; lit and not taken {litNotTaken} {why}; "
          f"taken unlit {takenNotLit}; hand drawn at the unlit lamp {drawnOff[0]}, drawn off the lit one {drawnOff[1]}")
    for i in sorted(perConfig):
        c = CONFIGS[i]
        print(f"  torso {cen[i][3]:6.1f} (head {c[0]} {c[1]}, main {c[2] or 'standing'}): lit {perConfig[i][0]}, "
              f"taken {perConfig[i][1]}, lit not taken {perConfig[i][2]}")
    return litNotTaken == 0 and lit > 0


# otherweapon's cases: (name, the main hand's mock pose, what puts its weapon in it). The dagger (13 of flags 3072, slot
# 52) without its two-handed grip (Two-Handed: Not Allowed, no hotspot: the defaults before 2026-11-15) and with it (his
# hotspot, the defaults since); the super shotgun held one-handed at the chest pointing ahead; the shotgun held low at
# the belt pointing down (its line from 30 cm behind the hand went up over the torch).
DAGGER = ["vr_test_give_wid 13", "vr_test_give_flags 3072", "impulse 149"]
OTHER_CASES = [
    ("dagger_no2h", "0.12 1.3 -0.25 70 0 0", ["vr_wofs_2h_mode_52 2", "vr_wofs_hs1_type_52 0"] + DAGGER),
    ("dagger_2h", "0.12 1.3 -0.25 70 0 0", ["vr_wofs_2h_mode_52 1", "vr_wofs_hs1_type_52 1"] + DAGGER),
    ("ssg_chest", "0.0 1.36 -0.3 70 0 0", ["impulse 155"]),
    ("shotgun_belt", "-0.03 1.17 -0.15 0 0 0", ["impulse 154"]),
]


def to_mock(world, g):
    """A world point in the mock's tracking space, from a probe with the off hand at REF."""
    d = [world[k] - g["offpos"][k] for k in range(3)]
    return (REF[0] + d[0] / UNITS_PER_METRE, REF[1] + d[2] / UNITS_PER_METRE, REF[2] - d[1] / UNITS_PER_METRE)


def otherweapon(agent):
    """The torso's torch with a weapon in the main hand (his notes start_2026-11-14_23-38-09, vrtesthall_2026-11-15_00-10-19):
    the off hand at the torch takes it, whatever the weapon's two-handed grips; the off hand at the weapon's own grip (or
    along a weapon with none) holds the weapon in both hands, the torch left on the body. One run finds each case's torch
    and grip (a probe with the off hand at REF), the next presses at them."""
    pre = ["vr_weapon_grip_mode 1", "vr_mock_button main grip 1"]
    cmds = setup()
    for name, main, give in OTHER_CASES:
        cmds += [f"vr_mock_look 50 0", f"vr_mock_hand main {main}"] + pre + give + [
            f"vr_mock_hand off {REF[0]} {REF[1]} {REF[2]} {HAND_ROT}"] + waits(30) + [f"vr_flashlight_probe cal_{name}"]
    cal = parse(run(agent, "fg_othercal", cmds))
    cmds = setup()
    trials = []  # (tag, name, want: "torch" or "weapon")
    for name, main, give in OTHER_CASES:
        g = cal.get(f"cal_{name}")
        if not g or "lamp" not in g or "muzzle" not in g:
            print(f"  FAIL {name}: no calibration probe (no weapon in the main hand?)")
            trials.append((None, name, "cal"))
            continue
        lamp = to_mock(g["lamp"], g)
        # The weapon's grip: its fitted two-handed grip (its first hotspot, as drawn), else 60% of the way from its handle
        # to the muzzle or the tip (vr_mock_hand_to: twice, the body following the hand between).
        to = "heldspot 0" if g["gripvalid"] else "held 0.6"
        cmds += [f"vr_mock_look 50 0", f"vr_mock_hand main {main}"] + pre + give
        for want in ("torch", "weapon"):
            if want == "weapon" and name == "dagger_no2h":
                continue  # (held in one hand only)
            tag = f"o_{name}_{want}"
            trials.append((tag, name, want))
            place = [f"vr_mock_hand off {lamp[0]:.4f} {lamp[1]:.4f} {lamp[2]:.4f} {HAND_ROT}"] if want == "torch" else [
                f"vr_mock_hand_to off {to}"] + waits(5) + [f"vr_mock_hand_to off {to}"]
            # (The game's grab, +grableft, as the binding sends it with the grip the torch didn't take: gun_wall_test.sh.)
            grab = ["+grableft"] if want == "weapon" else []
            cmds += ["vr_mock_button off grip 0"] + place + waits(24) + [f"vr_flashlight_probe {tag}", "vr_mock_button off grip 1"] + \
                grab + waits(3) + [f"vr_flashlight_probe {tag}p", "vr_mock_button off grip 0", "-grableft", "vr_flashlight_home",
                                   "vr_flashlight 0"] + waits(
                2) + ["vr_flashlight 1", f"vr_mock_hand off {REF[0]} {REF[1] - 0.3} {REF[2] - 0.3} {HAND_ROT}"] + waits(6)
    got = parse(run(agent, "fg_other", cmds))
    passed = failed = 0
    for tag, name, want in trials:
        post = got.get(f"{tag}p") if tag else None
        if not post or "off" not in post:
            failed += 1
            if tag:
                print(f"  FAIL {tag}: no probe")
            continue
        took = post["mode"] == "held" and post["holder"] == 0
        helping = post["off"].get("helping", 0) == 1
        ok = took if want == "torch" else (helping and post["mode"] == "mounted")
        pre_ = got.get(tag, {}).get("off", {})
        print(f"  {'ok  ' if ok else 'FAIL'} {name}: off hand at the {want}: torch {post['mode']} holder {post['holder']}, "
              f"holds the weapon {int(helping)} (before the press: lit {pre_.get('lit')} game {pre_.get('game')} "
              f"hotspot {pre_.get('hotspot')})")
        passed += ok
        failed += not ok
    print(f"otherweapon: {passed} passed, {failed} failed")
    return failed == 0 and passed > 0


def torch_cmd(o):
    """The off hand at the belt torch's slot (vr_mock_hand_to torch): `o` units along its beam, its left, its switch's
    side (out from the body) from its middle."""
    return f"vr_mock_hand_to off torch {o[0]:.2f} {o[1]:.2f} {o[2]:.2f}"


def slot_trial(tag, offsets, press, hold=8):
    """The off hand at `offsets` (torch_cmd's), one a frame, its grip pressed at frame `press` and held; probed `hold`
    frames after the last."""
    cmds = ["vr_mock_button off grip 0", torch_cmd(offsets[0])] + waits(30)
    for i, o in enumerate(offsets):
        if i == press:
            cmds.append("vr_mock_button off grip 1")
        cmds += [torch_cmd(o), "wait"]
    return cmds + waits(hold) + [f"vr_flashlight_probe {tag}", "vr_mock_button off grip 0", "vr_flashlight_home",
                                 "vr_flashlight 0"] + waits(2) + ["vr_flashlight 1"] + waits(2)


def ramp(a, b, step):
    """Out offsets (0, 0, z) from a to b by `step` units a frame (b the last)."""
    n = max(1, round(abs(b - a) / step))
    return [(0.0, 0.0, a + (b - a) * k / n) for k in range(n + 1)]


def slot(agent):
    """Round 26 ("flashgrab"): the belt torch as a holster slot. A quick grab (the hand passing through its grab zone at
    2.2 and 4.4 m/s, no dwell) takes it; a hand closed before it arrives (0.3 s or 1.5 s) takes nothing.
    Holster Setup: the torch dragged 10 units up (its settings follow; the grab follows it, its old place no
    longer takes it), turned with the hand (vr_mock_hand_turn), its grab zone enlarged with the stick (the model's length
    the same): a hand 1.3 reaches out takes it then, not before; one beyond the new reach doesn't."""
    cmds = setup() + ["vr_mock_hand_to_absolute 1", f"vr_mock_hand off {REF[0]} {REF[1]} {REF[2]} {HAND_ROT}"] + waits(30)
    want = {}

    def trial(tag, offsets, press, take):
        nonlocal cmds
        want[tag] = take
        cmds += slot_trial(tag, offsets, press)

    sweep = ramp(8, 0, 1) + ramp(0, 8, 1)[1:]
    trial("quick", sweep, 8, True)  # pressed at its middle, moving through
    fast = ramp(8, 0, 2) + ramp(0, 8, 2)[1:]
    trial("quickfast", fast, 4, True)
    trial("closed", [(0.0, 0.0, 15.0)] * 20 + ramp(15, 0, 1), 0, False)  # arrives closed: no grab (his call)
    trial("stale", [(0.0, 0.0, 15.0)] * 108 + ramp(15, 0, 1), 0, False)
    trial("narrow", ramp(10, 3.8, 1) + [(0.0, 0.0, 3.8)] * 4, 9, False)  # 1.3 reaches out (grab range 1)
    # Holster Setup: drag, turn, the grab zone.
    cmds += ["vr_holstersetup"] + waits(5) + [torch_cmd((0, 0, 0))] + waits(5) + ["vr_flashlight_probe s0",
             "vr_mock_button off grip 1"] + waits(3)
    for _ in range(10):
        cmds += ["vr_mock_hand_to off by 0 0 1"] + waits(2)
    cmds += waits(6) + ["vr_mock_button off grip 0"] + waits(3) + ["vr_flashlight_probe s1", "vr_holstersetup_report"]
    cmds += [torch_cmd((0, 0, 0))] + waits(4) + ["vr_mock_button off grip 1"] + waits(3) + [
        "vr_mock_hand_turn off 0 30 0"] + waits(8) + ["vr_mock_button off grip 0"] + waits(3) + [
        "vr_flashlight_probe s2", "vr_holstersetup_report"]
    cmds += [torch_cmd((0, 0, 0))] + waits(4) + ["vr_mock_button off grip 1"] + waits(3) + ["vr_mock_stick off 0 1"] + \
        waits(40) + ["vr_mock_stick off 0 0"] + waits(2) + ["vr_mock_button off grip 0"] + waits(3) + [
        "vr_flashlight_probe s3", "vr_holstersetup_report", "vr_holstersetup_done"] + waits(10) + [
        f"vr_mock_hand off {REF[0]} {REF[1]} {REF[2]} {HAND_ROT}"] + waits(20)
    trial("follow", ramp(8, 0, 1), 8, True)
    trial("oldplace", [(-10.0, 0.0, 6.0)] + [(-10.0, 0.0, 0.0)] * 4, 1, False)  # (the beam ~ down: 10 below its middle)
    trial("lenient", ramp(10, 3.8, 1) + [(0.0, 0.0, 3.8)] * 4, 9, True)
    trial("lenientout", ramp(12, 6.5, 1) + [(0.0, 0.0, 6.5)] * 4, 9, False)
    # The right hip (vr_flashlight_side 1: the place and turn mirrored): turned there too, its middle kept.
    cmds += ["vr_flashlight_side 1"] + waits(5) + ["vr_holstersetup"] + waits(5) + [torch_cmd((0, 0, 0))] + waits(5) + [
        "vr_flashlight_probe r0", "vr_mock_button off grip 1"] + waits(3) + ["vr_mock_hand_turn off 0 30 0"] + waits(8) + [
        "vr_mock_button off grip 0"] + waits(3) + ["vr_flashlight_probe r1", "vr_holstersetup_done"] + waits(5)
    trial("rightside", ramp(8, 0, 1), 8, True)
    cmds += ["vr_holstersetup_report"]
    run(agent, "fg_slot", cmds)
    base = f"{KIT}/bases/{agent}/" + ("qbase" + (".lane" + os.environ["QVR_LANE"] if os.environ.get("QVR_LANE") else ""))
    with open(f"{base}/fg_slot.log", encoding="latin-1") as f:
        log = [l.rstrip() for l in f]
    probes = parse([l[l.index("torchprobe "):] for l in log if "torchprobe " in l])
    slots = {}
    for l in log:
        m = re.search(r"torchprobe (\S+) slot (\S+) (\S+) (\S+) reach (\S+) beam (\S+) (\S+) (\S+) len (\S+)", l)
        if m:
            v = [float(x) for x in m.groups()[1:]]
            slots[m.group(1)] = {"mid": v[0:3], "reach": v[3], "beam": v[4:7], "len": v[7]}
    settings = [l for l in log if "setup torch settings" in l]
    passed, failed = 0, []

    def check(name, ok, detail=""):
        nonlocal passed
        if ok:
            passed += 1
        else:
            failed.append(name)
        print(f"  {'ok  ' if ok else 'FAIL'} {name} {detail}")

    for tag, take in want.items():
        g = probes.get(tag)
        took = bool(g) and g["mode"] == "held" and g["holder"] == 0
        check(tag, took == take, f"(taken {int(took)}, want {int(take)}{', no probe' if not g else ''})")
    s0, s1, s2, s3 = (slots.get(k) for k in ("s0", "s1", "s2", "s3"))
    if not (s0 and s1 and s2 and s3 and len(settings) >= 3):
        check("setup probes", False, f"(slots {sorted(slots)}, settings lines {len(settings)})")
    else:
        dz = s1["mid"][2] - s0["mid"][2]
        moved = sum((s1["mid"][k] - s0["mid"][k]) ** 2 for k in range(3)) ** 0.5
        check("drag moves it", 8.0 < dz < 12.0 and moved < 12.5, f"(up {dz:.2f} units, moved {moved:.2f})")
        up0 = float(settings[0].split()[5])
        check("drag sets vr_flashlight_up", up0 > 0.25 + 0.2, f"({settings[0]})")
        dot = sum(s1["beam"][k] * s2["beam"][k] for k in range(3))
        ang = math.degrees(math.acos(max(-1.0, min(1.0, dot))))
        turn = [float(x) for x in settings[1].split()[7:10]]
        check("turn turns it", 10.0 < ang < 31.0 and any(abs(t - d) > 3 for t, d in zip(turn, (-5, 0, 0))),
              f"(beam turned {ang:.1f} deg; {settings[1]})")
        midTurn = sum((s2["mid"][k] - s1["mid"][k]) ** 2 for k in range(3)) ** 0.5
        check("turn keeps its middle", midTurn < 1.5, f"({midTurn:.2f} units)")
        grab = float(settings[2].split()[-1])
        check("stick enlarges the grab zone", 1.4 < grab < 1.75 and s3["reach"] > s2["reach"] * 1.35,
              f"(grab range {grab:.2f}, reach {s2['reach']:.2f} -> {s3['reach']:.2f})")
        check("the model the same", abs(s3["len"] - s0["len"]) < 0.01, f"(length {s0['len']:.2f} -> {s3['len']:.2f})")
    r0, r1 = slots.get("r0"), slots.get("r1")
    if not (r0 and r1):
        check("right side probes", False)
    else:
        dot = sum(r0["beam"][k] * r1["beam"][k] for k in range(3))
        ang = math.degrees(math.acos(max(-1.0, min(1.0, dot))))
        mid = sum((r1["mid"][k] - r0["mid"][k]) ** 2 for k in range(3)) ** 0.5
        check("right side: turned, middle kept", 10.0 < ang < 31.0 and mid < 1.5, f"(beam {ang:.1f} deg, middle {mid:.2f} units)")
    print(f"flash_grab_test slot: {passed} passed, {len(failed)} failed {failed}")
    return not failed


def main():
    agent = sys.argv[1]
    # Sections, comma-separated (run_baseline.py runs the long ones as parts in parallel lanes); mounted:A-B only the
    # torso turns A..B (CONFIGS' indices), timing:SCALE[+SCALE] only those time scales (SCALES' keys).
    specs = {}
    for spec in (sys.argv[2] if len(sys.argv) > 2 else "all").split(","):
        name, _, sub = spec.partition(":")
        specs[name] = sub
    want = lambda n: n in specs or "all" in specs
    ok = True
    if want("mounted"):
        sub = specs.get("mounted", "")
        lo, _, hi = sub.partition("-")
        only = set(range(int(lo), int(hi or lo) + 1)) if sub else None
        print("== mounted (on the body)" + (f" torso turns {sub}" if sub else ""))
        ok = mounted(agent, only) and ok
    if want("returning"):
        print("== returning (let go, springing home)")
        ok = returning(agent) and ok
    if want("timing"):
        sub = specs.get("timing", "")
        print("== timing (a reach, the grip pressed round the arrival; slow motion)" + (f" {sub}" if sub else ""))
        ok = timing(agent, set(sub.split("+")) if sub else None) and ok
    if want("options"):
        print("== options (grab range, head range, clipping on when let go)")
        ok = options(agent) and ok
    if want("gunzone"):
        print("== gunzone (the gun's clip zone round the torch's place on it)")
        ok = gunzone(agent) and ok
    if want("pergun"):
        print("== pergun (each weapon's own place for the flashlight)")
        ok = pergun(agent) and ok
    if want("clipon"):
        print("== clipon (easing onto a gun or the head; Flashlight Can Clip On)")
        ok = clipon(agent) and ok
    if want("moving"):
        print("== moving (thumbstick locomotion and turning)")
        ok = moving(agent) and ok
    if want("otherweapon"):
        print("== otherweapon (the torso's torch with a weapon in the other hand)")
        ok = otherweapon(agent) and ok
    if want("slot"):
        print("== slot (the belt torch as a holster slot: quick and closed grabs, Holster Setup)")
        ok = slot(agent) and ok
    print("PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
