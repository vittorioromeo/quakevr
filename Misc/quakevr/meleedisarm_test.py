"""meleedisarm_test.py -- meleedisarm (docs/vr-port/archive/ROUND28.md, "meleedisarm"; archive/MELEE_AUDIT_1211.md part 2): a sword slash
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
  arm on the stuck hilt past its reach;
- edgein, edgeout (on only): the same with the lean later, so the arm runs out about 1.15 s and 1.4 s after the stick:
  the two sides of vr_embed_followthrough_time (1.25 s). The grunt is frozen (vr_freeze_monsters 1) once the
  blade is in, and as the lean starts the hand's pull on him goes off (NO_PULL: at some seeds he came along with the
  lean, and the arm never ran out; off any sooner, he sinks off the blade and runs it out himself).
Checks, on: every slash still lands (as the stab it was read as), none reads as a stab, none sticks or disarms; both
thrusts read as stabs and stick; the leaned-back thrust comes back to the hand ("comes free"), never "out of the
arm's reach"; so does edgein's, and edgeout's blade stays in the body (each run-out's time is checked too). Off, the old
behaviour (as origin/next measured): every slash that lands reads as a stab, at least one sticks, the thrusts stick, the
lean leaves the blade in the body by the arm-reach let-go. --raw prints each case's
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
LEAN_AT = 0.4  # s after the thrust's end: past the hold's settle, and the arm runs out well inside the window
WINDOW = 1.25  # vr_embed_followthrough_time's default
EDGE_LEAN = 0.8  # m: far and quick, so the arm runs out at a known time
EDGE_NEAR = 0.15  # m
# (id: the lean's s after the thrust's end, the arm's run-out wanted between these s after the stick, the blade comes back)
EDGES = {"edgein": (1.0, 1.05, WINDOW, True), "edgeout": (1.25, WINDOW, 1.6, False)}
THRUST_SCENE = os.environ.get("MD_SCENE", "meleedisarm_thrust_grunt")
THRUST_Z = tuple(float(v) for v in os.environ.get("MD_Z", "-0.2 -0.6").split())


NO_PULL = ("vr_embed_move_sword_force", "vr_embed_move_sword_force_deep", "vr_embed_move_sword_lift",
           "vr_embed_move_sword_lift_deep")  # the hold's spring on the body: its force and its lift


def thrust(speed, back, lean_at=LEAN_AT, lean=0.4, near=0.0):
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
        # the follow-through: lean_at s after the blade went in (past the hold's settle, about 0.35 s, before which the arm's
        # gap is not yet measured; the arm runs out some 0.2-0.5 s after the lean starts, and vr_embed_followthrough_time
        # is 1.25 s) the player throws his weight back, head and hand together,
        # LEAN m over 0.15 s (the hand pinned on the stuck hilt: the drawn arm is stretched past its reach)
        lean = float(os.environ.get("MD_LEAN", lean))
        at = end + lean_at
        # (near: he first leans in that far, as the blade goes in: else the stabbed grunt's sway runs the arm out at one seed in
        # six, 0.6 s after the stick)
        lines += ["0 head 0 1.7 0", "%.4f head 0 1.7 0" % end, "%.4f head 0 1.7 %.4f" % (end + 0.2, -near),
                  "%.4f head 0 1.7 %.4f" % (at, -near), "%.4f head 0 1.7 %.4f" % (at + 0.15, lean),
                  "%.4f main %.4f %.4f %.4f 0 0 0" % (at, x, y, z1),
                  "%.4f main %.4f %.4f %.4f 0 0 0" % (at + 0.15, x, y, z1 + lean),
                  "%.4f head 0 1.7 %.4f" % (at + 1.1, lean),
                  # (and home: left leaning, the next case's thrust started with the body still coming back, and the arm
                  # ran out on its own 0.64 s after the stick)
                  "%.4f main %.4f %.4f %.4f 0 0 0" % (at + 1.1, x, y, z1 + lean),
                  "%.4f head 0 1.7 0" % (at + 1.3), "%.4f main %.4f %.4f %.4f 0 0 0" % (at + 1.3, x, y, z0)]
        end = at + 1.3
    return "\n".join(lines) + "\n", end


def cases(out, mode):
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
    if mode == "on":
        for cid, (lean_at, _, _, _) in EDGES.items():
            text, length = thrust(4.0, True, lean_at, EDGE_LEAN, EDGE_NEAR)
            put(cid, THRUST_SCENE, text, length + 1.5)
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
        cmds += ["vr_scenario " + sc, "wait90", "echo MACASE " + cid, "vr_mock_play " + path]
        if cid in EDGES:  # (the blade goes in some 28 frames into the play, the thrust ends at 0.4 s)
            lean = round((0.4 + EDGES[cid][0]) * 72)
            cmds += ["wait40", "vr_freeze_monsters 1", "wait%d" % (lean - 40)] + [t + " 0" for t in NO_PULL]
            cmds += ["wait%d" % (frames - lean), "vr_freeze_monsters 0"] + ["tune_reset " + t for t in NO_PULL]
        else:
            cmds += ["wait%d" % frames]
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
            ranout = re.match(r"embedhold: the arm ran out ([\d.]+) s after", line)
            if ranout:
                out[cur].append(("ranout", ranout.groups(), line))
            elif re.match(r"(embedsay|meleedisarm|axestick):", line):
                out[cur].append(("say", (), line))
    return out


def summary(ev):
    blows = [g for n, g, _ in ev if n == "blow"]
    stabs = [b for b in blows if b[2] == "1"]
    held = any(n == "held" for n, _, _ in ev)
    reach = any(n == "off" and "arm's reach" in g[2] for n, g, _ in ev)
    off = any(n == "off" for n, _, _ in ev)
    free = any(n == "free" for n, _, _ in ev)
    ranout = next((float(g[0]) for n, g, _ in ev if n == "ranout"), None)
    return dict(blows=len(blows), stabs=len(stabs), held=held, reach=reach, disarmed=held and off and not free, free=free,
                ranout=ranout)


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
        for c, (_, lo, hi, back) in EDGES.items():
            e = s.get(c, summary([]))
            at = e["ranout"]
            check(e["held"] and at is not None and lo < at < hi and e["free"] == back and e["reach"] == (not back),
                  "on: %s: let go %s s after the stick (%.2f-%.2f), the blade %s (held %s, free %s, arm-reach let-go %s)"
                  % (c, at, lo, hi, "comes back to the hand" if back else "stays in the body", e["held"], e["free"], e["reach"]))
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
    for i, mode in enumerate(modes):
        cs = [c for c in cases(out, mode) if not a.only or c[0].startswith(a.only)]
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
