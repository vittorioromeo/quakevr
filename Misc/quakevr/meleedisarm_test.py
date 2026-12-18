"""meleedisarm_test.py -- meleedisarm (docs/vr-port/ROUND28.md, "meleedisarm"; MELEE_AUDIT_1211.md part 2): a sword slash
no longer reads as a stab, so it never lodges; a real thrust still lodges; a blade stuck by a blow that the
follow-through pulls past the arm's reach comes back to the hand. vr_embed_keepblade 0 gives the old behaviour.

    python Misc/quakevr/meleedisarm_test.py <agent> [--mode on|off|both] [--raw] [--log <file>...]

One game per mode (vr_embed_keepblade 1, then 0), each case on its scene loaded afresh, developer 1, vr_debug_axestick 1
and vr_debug_embed 1 (the embed hold's lines). The cases (mock hand plays; slash_sweep.py's arc):
- slash_*: on meleeaudit_slash_sword_knight (a passive knight 40 u ahead, the Knight's Sword in hand): the main hand
  slashes right to left on the 0.5 m arc, grip held, hand roll 90, 3/5/8 m/s, the tip leading 20/35/50 degrees: the
  cases that read as stabs and stuck (3 of them disarmed) in the audit's sweep;
- thrust_*: on meleedisarm_thrust_grunt (a grunt 40 u ahead: the knight's chest plate turns a thrust), the hand driven
  straight forward along the blade at 3 and 5 m/s, then held;
- gslash_*: three of those slashes (5 m/s) on meleeaudit_slash_sword_grunt: the knight's plates turn most of them, at
  some seeds all nine, so whether one lodges by the old rule is asked of a grunt too, without the armour he may roll
  (vr_agarmor_skill0..3 at 0);
- thrustback: a 4 m/s thrust; 0.4 s on the player leans back 0.4 m (head and hand), the follow-through stretching the
  arm on the stuck hilt past its reach.
Checks, on: every slash still lands (as the stab it was read as), none reads as a stab, none sticks or disarms; both
thrusts read as stabs and stick; the leaned-back thrust comes back to the hand ("comes free"), never "out of the
arm's reach". Off, the old behaviour (as origin/next measured): every slash that lands reads as a stab, at least one
sticks, the thrusts stick, the lean leaves the blade in the body by the arm-reach let-go. --raw prints each case's
lines; --only <prefix> runs some cases (exploring; checks then fail).
Prints "meleedisarm_test: PASS/FAIL <what>" lines and "meleedisarm_test: N passed, M failed".
"""

import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "meleeaudit"))
import qvrtest  # noqa: E402
import slash_sweep  # noqa: E402

T = qvrtest.Tally("meleedisarm_test")
check = T.check

SEED = os.environ.get("MD_SEED", "1")  # sv_random_seed: the knight's and the grunt's idle turns the same every run
SHOULDER = slash_sweep.SHOULDER
SLASHES = [(s, l) for s in (3.0, 5.0, 8.0) for l in (20, 35, 50)]
THRUSTS = [3.0, 5.0]
GRUNT_SLASHES = [(5.0, l) for l in (20, 35, 50)]
SLASH_SCENE = "meleeaudit_slash_sword_knight"
GRUNT_SCENE = "meleeaudit_slash_sword_grunt"
LEAN_AT = 0.4  # s after the thrust's end: past the hold's settle, and the arm runs out well inside the 1 s window
THRUST_SCENE = os.environ.get("MD_SCENE", "meleedisarm_thrust_grunt")
THRUST_Z = tuple(float(v) for v in os.environ.get("MD_Z", "-0.2 -0.6").split())


def thrust(speed, back):
    """The hand straight ahead of the shoulder driven 0.45 m forward along the blade (yaw 0: the blade points ahead)."""
    x, y = SHOULDER[0] - 0.05, float(os.environ.get("MD_Y", "1.1"))
    z0, z1 = THRUST_Z
    dur = (z0 - z1) / speed
    lines = ["0 main %.4f %.4f %.4f 0 0 0" % (x, y, z0), "0 grip main 1"]
    steps = 12
    for i in range(steps + 1):
        lines.append("%.4f main %.4f %.4f %.4f 0 0 0" % (0.3 + dur * i / steps, x, y, z0 + (z1 - z0) * i / steps))
    end = 0.3 + dur
    if back:
        # the follow-through: LEAN_AT s after the blade went in (past the hold's settle, about 0.35 s, before which the arm's
        # gap is not yet measured; at 0.6 s the arm ran out 1.02 s after the stick at some seeds, just past
        # vr_embed_followthrough_time, 1 s) the player throws his weight back, head and hand together,
        # LEAN m over 0.15 s (the hand pinned on the stuck hilt: the drawn arm is stretched past its reach)
        lean = float(os.environ.get("MD_LEAN", "0.4"))
        at = end + LEAN_AT
        lines += ["0 head 0 1.7 0", "%.4f head 0 1.7 0" % at, "%.4f head 0 1.7 %.4f" % (at + 0.15, lean),
                  "%.4f main %.4f %.4f %.4f 0 0 0" % (at, x, y, z1),
                  "%.4f main %.4f %.4f %.4f 0 0 0" % (at + 0.15, x, y, z1 + lean),
                  "%.4f head 0 1.7 %.4f" % (end + 1.5, lean)]
        end += 1.5
    return "\n".join(lines) + "\n", end


def cases(out):
    """(id, scene, play path, frames to wait)"""
    os.makedirs(out, exist_ok=True)
    res = []

    def put(cid, scene, text, length):
        path = os.path.join(out, cid + ".txt").replace("\\", "/")
        with open(path, "w", newline="\n") as f:
            f.write(text)
        res.append((cid, scene, path, int(length * 72)))

    for speed, lead in SLASHES:
        text, length = slash_sweep.play(speed, lead, 90, 1)
        put("slash_s%g_l%d" % (speed, lead), SLASH_SCENE, text, length + 1.5)
    for speed in THRUSTS:
        text, length = thrust(speed, False)
        put("thrust_s%g" % speed, THRUST_SCENE, text, length + 2.0)
    text, length = thrust(4.0, True)
    put("thrustback", THRUST_SCENE, text, length + 1.5)
    for speed, lead in GRUNT_SLASHES:  # (last: they alone are played without armour)
        text, length = slash_sweep.play(speed, lead, 90, 1)
        put("gslash_s%g_l%d" % (speed, lead), GRUNT_SCENE, text, length + 1.5)
    return res


def script(mode, cs):
    cmds = ["sv_random_seed " + SEED, "developer 1", "vr_debug_axestick 1", "vr_debug_embed 1", "vr_embed_keepblade %d" % (1 if mode == "on" else 0)]
    for cid, sc, path, frames in cs:
        if cid.startswith("gslash_"):
            cmds += ["vr_agarmor_skill%d 0" % k for k in range(4)]
        # (each case on its scene loaded afresh: after `vr_scenario reset` the lean of thrustback never stretched the arm)
        cmds += ["vr_scenario " + sc, "wait90", "echo MACASE " + cid, "vr_mock_play " + path, "wait%d" % frames]
    cmds += ["echo MACASE end", "echo meleedisarm_end", "toggleconsole", "quit"]
    return ";".join(cmds)


def parse(text):
    out, cur = {}, None
    for line in text.splitlines():
        line = line.rstrip()
        m = re.search(r"MACASE (\S+)", line)
        if m:
            cur = m.group(1)
            if cur != "end":
                out[cur] = []
            continue
        if cur is None or cur == "end":
            continue
        for name, rx in slash_sweep.PATS:
            if rx.search(line):
                out[cur].append((name, rx.search(line).groups(), line))
                break
        else:
            if re.match(r"(embedsay|meleedisarm|axestick):", line):
                out[cur].append(("say", (), line))
    return out


def summary(ev):
    blows = [g for n, g, _ in ev if n == "blow"]
    stabs = [b for b in blows if b[2] == "1"]
    held = any(n == "held" for n, _, _ in ev)
    reach = any(n == "off" and "arm's reach" in g[2] for n, g, _ in ev)
    off = any(n == "off" for n, _, _ in ev)
    free = any(n == "free" for n, _, _ in ev)
    return dict(blows=len(blows), stabs=len(stabs), held=held, reach=reach, disarmed=held and off and not free, free=free)


def grade(mode, ev):
    s = {c: summary(e) for c, e in ev.items()}
    slashes = [c for c in s if c.startswith("slash_")]
    grunt = [c for c in s if c.startswith("gslash_")]
    thrusts = [c for c in s if c.startswith("thrust_")]
    check(len(slashes) == len(SLASHES) and len(grunt) == len(GRUNT_SLASHES) and len(thrusts) == len(THRUSTS) and "thrustback" in s,
          "%s: every case ran (%d slashes at the knight, %d at the grunt, %d thrusts, back %s)"
          % (mode, len(slashes), len(grunt), len(thrusts), "thrustback" in s))
    both = slashes + grunt
    nblow = sum(1 for c in both if s[c]["blows"])
    nstab = sum(1 for c in both if s[c]["stabs"])
    nheld = sum(1 for c in both if s[c]["held"])
    ndis = sum(1 for c in both if s[c]["disarmed"])
    check(nblow >= len(both) - 1, "%s: the slashes land as before, the slow ones too (%d of %d with a blow)" % (mode, nblow, len(both)))
    tb = s.get("thrustback", summary([]))
    if mode == "on":
        check(nstab == 0, "on: no slash reads as a stab (%d did)" % nstab)
        check(nheld == 0, "on: no slash lodges its blade (%d did)" % nheld)
        check(ndis == 0, "on: no slash leaves the sword in the body (%d did)" % ndis)
        for c in thrusts:
            check(s[c]["stabs"] > 0 and s[c]["held"], "on: %s reads as a stab and lodges (stabs %d, held %s)"
                  % (c, s[c]["stabs"], s[c]["held"]))
        check(tb["held"] and tb["free"] and not tb["reach"],
              "on: the thrust walked back from lodges, then comes back to the hand (held %s, free %s, arm-reach let-go %s)"
              % (tb["held"], tb["free"], tb["reach"]))
    else:
        kblow = sum(1 for c in slashes if s[c]["blows"])
        kstab = sum(1 for c in slashes if s[c]["stabs"])
        check(kstab == kblow, "off: every slash that lands on the knight reads as a stab, as on origin/next (%d of %d; along >= 0.4)"
              % (kstab, kblow))
        check(nheld >= 1, "off: a slash lodges as before (%d)" % nheld)
        for c in thrusts:
            check(s[c]["stabs"] > 0 and s[c]["held"], "off: %s reads as a stab and lodges (stabs %d, held %s)"
                  % (c, s[c]["stabs"], s[c]["held"]))
        check(tb["held"] and tb["reach"] and not tb["free"],
              "off: the thrust walked back from is left in the body by the arm-reach let-go (held %s, let-go %s, free %s)"
              % (tb["held"], tb["reach"], tb["free"]))
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("--mode", default="both", choices=("on", "off", "both"))
    ap.add_argument("--raw", action="store_true")
    ap.add_argument("--only", default="", help="only the cases whose id starts with this (exploring; the checks then fail)")
    ap.add_argument("--log", nargs="*", help="grade these console logs (one per mode, in on/off order) instead of running")
    a = ap.parse_args()
    modes = ["on", "off"] if a.mode == "both" else [a.mode]
    out = os.path.join(qvrtest.tree(a.agent), "scratch", "meleedisarm_plays")
    cs = [c for c in cases(out) if not a.only or c[0].startswith(a.only)]
    for i, mode in enumerate(modes):
        if a.log:
            with open(a.log[i], encoding="utf-8", errors="replace") as f:
                text = f.read()
        else:
            text = qvrtest.run_sh(a.agent, ["-Script", script(mode, cs), "-Filter",
                                            "^(MACASE|embedhold|axestick|embedsay|meleedisarm)|rror", "-QuitOn",
                                            "meleedisarm_end", "-Timeout", "300"], timeout=420)
            if a.raw:
                print("\n".join(l for l in text.splitlines() if "rror" in l)[:2000])
        ev = parse(text)
        s = grade(mode, ev)
        if a.raw:
            for c, e in ev.items():
                print("  [%s] %-16s %s" % (mode, c, s[c]))
                for _, _, line in e:
                    print("        " + line[:170])
    return T.verdict()


if __name__ == "__main__":
    sys.exit(main())
