#!/usr/bin/env python3
"""raggrab_test.py <agent> [cases...] -- limb grabs (vr_foegrab_ragdoll; ROUND28.md "grabragdoll") with the mock
headset's hands: a humanoid taken by any limb becomes an active ragdoll held there.

Each case is one game on vrtesthall (its dry floor, setpos -300 0 24): a monster spawned 36 units ahead (vr_test_spawn), the mock hands put on it and
gripped, then a vr_mock_play motion moves them (tracking space: x right, y up, -z forward).

  arm      a grunt not notarget (it shoots at you): the main hand on its arm, pulled 0.6 m aside fast and held: it
           becomes an active ragdoll (the limb grab line), staggers and falls ("stagger: N fell").
  weak     taken by the arm and let go at once, unmoved: "it recovers", back into its animation ("recovers from its
           stagger") within 0.5 s of the let-go (its stagger's clock: the let-go's and the recovery's), no fall.
  leg1     one hand below its knee, yanked towards you and up: it goes over (fell), held by the leg; then swung aside
           and let go: its pelvis 40+ units from where it stood.
  leg2     both hands on its legs, the same: held by 2 hands.
  lift     both hands at its torso, lifted 0.45 m up and swung aside, let go: held by 2, its pelvis up 15+ units while
           held, then thrown 40+ units aside.
  knight   one hand on the belly of a grunt, then of a knight (vr_test_spawn 5; RAGGRAB_KNIGHT), the same firm pull (0.7 m in
           0.4 s): the grunt goes over, the knight (its Limb Grab Weight and Balance) catches itself and recovers.
  free     taken by the arm and held still: it breaks free (vr_foegrab_raggrab_free 1.5: "breaks free after 1.5 s held by
           a limb") and recovers.
  off      vr_foegrab_ragdoll 0: the take is the standing hold (no limb grab line, no stagger).
  save     taken by the arm, saved and loaded mid-grab: no error, it stands again (recovers) after the load.
  zombie   (foelimbs s2) a zombie (vr_test_spawn 2) taken by the belly, the knight case's firm pull: a limb grab, it goes
           over (easier than a grunt) and is not killed.
  mummy    a mummy (vr_physics_spawn monster_mummy: Dissolution of Eternity's, AD's) the same: a limb grab; SKIP if it
           can't be spawned here (its model not installed).
  miniboss a justice knight (ad_monster_justice, AD's) the same: a limb grab, it stands the pull; SKIP likewise.
  ogre     an ogre (vr_test_spawn 1) the same: a limb grab, it catches itself (heavy, hard to topple).
  hurt     (foelimbs s3: hurt enemies resist less) the knight case's pull on a knight left with a fifth of its health
           (vr_foegrab_hurt 0.2): its resistance 0.52 of its group's, it goes over where the healthy one catches itself.
  slip     (foelimbs s1: a hold that slips) a knight taken by the belly, then the moving stick held back (you walk away
           from it): the hand slips off it ("slips out of hand") within 1 s of the gap passing vr_foegrab_slip, never
           further off than vr_foegrab_slip_far; it recovers and fights on. RAGGRAB_SLIP_OLD=1: the old rule's
           distances (2.74 m for 0.5 s), to see what he saw.
  yank     the same knight, the hand yanked 0.5 m away and back within 0.2 s: no slip, still held.
  slipfar  the hand gone 1.2 m off in one frame: it slips at once.
  drag     a grunt pulled over by a leg, then dragged with the stick held back for 1.5 s: no slip, still held by the
           hand, its pelvis 100+ units on.
           (His note vrtesthall_2026-12-12_23-43-01's take, its 30 s before the note, starts with the grunt already down
           in both his hands, and a replay's stick-driven path drifts 55 units without it: it can't be re-created by
           vr_motion_play. Its numbers are this case's: a downed grunt dragged at a run by the stick, the hands 10-25
           units from it throughout.)
"""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "testbatch"))
import testbatch  # noqa: E402
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import qvrtest  # noqa: E402  (the tests' library: Misc/quakevr/qvrtest.py)

os.environ.setdefault("TB_NODRAW", "1")

AGENT = sys.argv[1] if len(sys.argv) > 1 else "menuvis"
TREE = f"C:/OHWorkspace/qvr-agents/{AGENT}"
CASES = sys.argv[2:] or ["arm", "weak", "leg1", "leg2", "lift", "knight", "free", "off", "save", "slip", "yank", "slipfar",
                         "drag", "zombie", "ogre", "hurt", "mummy", "miniboss"]
MOTIONS = os.path.join(TREE, "quakevr", "motions")
SCRATCH = os.path.join(TREE, "scratch")
GRUNT, KNIGHT = 0, int(os.environ.get("RAGGRAB_KNIGHT", "5"))


def pre(mon=GRUNT, notarget=True, extra=""):
    return ("sv_random_seed 7;map vrtesthall;wait60;setpos -300 0 24 0 0 0;wait5;noclip 0;wait10;god;" + ("notarget;" if notarget else "") +
            "developer 1;vr_foegrab_debug 1;vr_knockdown_debug 1;vr_debug_ragdoll 1;vr_foegrab_leniency 8;" +
            (f"vr_test_spawn_facing 1;vr_physics_spawn {mon} 36;wait40" if isinstance(mon, str) else
             f"vr_test_spawn {mon};vr_test_spawn_dist 36;impulse 241;wait40") + (";" + extra if extra else ""))


TALLY = qvrtest.Tally("raggrab")
verdict = TALLY.check
FILTER = "foegrab|stagger|restagger|knockdown:|recovers|ragdoll \\d|ragdoll: |held by client|MARK|rror|CRASH"

NEAR = -1.15
ARM = (0.2, 0.82, -1.2)     # its left arm (on your right), at its elbow
SHIN = (0.08, 0.38, -1.2)  # below its left knee
SHIN2 = (-0.08, 0.38, -1.2)
TORSO = (0.09, 0.78, NEAR)
TORSO2 = (-0.09, 0.78, NEAR)
REST = (-0.35, 0.5, -0.3)  # a hand kept away


def run(name, script, timeout=300):
    out = testbatch.run_sh(AGENT, ["-Script", script, "-Filter", FILTER, "-Timeout", str(timeout)]).replace("\r", "")
    with open(os.path.join(SCRATCH, f"raggrab_test_{name}.txt"), "w") as f:
        f.write(out)
    return " ".join(out.split())


def motion(name, keys):
    os.makedirs(MOTIONS, exist_ok=True)
    with open(os.path.join(MOTIONS, name + ".mock"), "w") as f:
        for t, line in sorted(keys, key=lambda k: k[0]):
            f.write(f"{t:.3f} {line}\n")
    return f"quakevr/motions/{name}.mock"


def at(t, hand, p):
    return (t, "%s %.3f %.3f %.3f" % (hand, p[0], p[1], p[2]))


def add(p, d):
    return (p[0] + d[0], p[1] + d[1], p[2] + d[2])


def status(t):
    return [(t, "cmd echo MARK"), (t + 0.01, "cmd vr_ragdoll_list"), (t + 0.02, "cmd vr_foegrab_status")]


def taken(flat):
    m = re.search(r"limb grab: (\S+) \((\d+)\) taken by the \w+ hand", flat)
    return (m.group(1), m.group(2)) if m else (None, None)


def most_hands(flat):
    return max([int(n) for n in re.findall(r"held on as a ragdoll by (\d) hand", flat)] or [0])


def bad(flat):
    return "rror" in flat or "CRASH" in flat


def case_arm():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", ARM),
            at(0.95, "main", add(ARM, (0.6, 0.0, 0.1)))]
    path = motion("raggrab_arm", keys)
    flat = run("arm", pre(notarget=False) + f";vr_mock_play {path};wait400;-grabmain;wait5;toggleconsole;quit")
    cls, num = taken(flat)
    fell = num and re.search(rf"stagger: {num} fell", flat)
    verdict(cls == "monster_army" and fell and not bad(flat), f"arm pull: taken {cls}, fell {bool(fell)}")


def case_weak():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.6, "cmd -grabmain")]
    path = motion("raggrab_weak", keys)
    flat = run("weak", pre() + f";vr_mock_play {path};wait300;toggleconsole;quit")
    cls, num = taken(flat)
    rel = re.search(r"limb grab over \(let go\): \S+ \(\d+\) moving ([\d.]+) m/s at ([\d.]+) s into its stagger: it recovers", flat)
    rec = num and re.search(rf"stagger: {num} recovered at ([\d.]+) s", flat)
    gap = float(rec.group(1)) - float(rel.group(2)) if rel and rec else 99.0
    fell = num and re.search(rf"stagger: {num} fell", flat)
    afoot = "recovers from its stagger" in flat
    verdict(cls and rel and rec and gap <= 0.5 and not fell and afoot and not bad(flat),
            f"weak let-go: taken {cls}, let go at {rel.group(1) if rel else '?'} m/s, recovered {gap:.2f} s later, "
            f"back in its animation {afoot}, fell {bool(fell)}")


def pelvis_moves(flat):
    """(vr_ragdoll_list's pelvis x y z, units) in order."""
    return [tuple(float(x) for x in m) for m in
            re.findall(r"ragdoll \d+ monster_\w+: .*? pelvis ([-\d.]+) ([-\d.]+) ([-\d.]+),", flat)]


def level(a, b):
    return ((a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2) ** 0.5


def case_leg(hands):
    keys = [at(0, "main", SHIN), at(0, "off", SHIN2 if hands == 2 else REST), (0.3, "cmd +grabmain")]
    if hands == 2:
        keys.append((0.3, "cmd +graboff"))
    yank = (0.0, 0.35, 0.45)
    keys += status(0.5)
    keys += [at(0.8, "main", SHIN), at(1.0, "main", add(SHIN, yank))]
    if hands == 2:
        keys += [at(0.8, "off", SHIN2), at(1.0, "off", add(SHIN2, yank))]
    keys += status(1.6)
    swing = (-1.2, 0.3, 0.3)
    keys += [at(1.8, "main", add(SHIN, yank)), at(2.1, "main", add(add(SHIN, yank), swing)), (2.1, "cmd -grabmain")]
    if hands == 2:
        keys += [at(1.8, "off", add(SHIN2, yank)), at(2.1, "off", add(add(SHIN2, yank), swing)), (2.1, "cmd -graboff")]
    keys += status(4.0)
    name = f"leg{hands}"
    path = motion("raggrab_" + name, keys)
    flat = run(name, pre() + f";vr_mock_play {path};wait500;toggleconsole;quit")
    cls, num = taken(flat)
    held = most_hands(flat)
    fell = num and re.search(rf"stagger: {num} fell", flat)
    pm = pelvis_moves(flat)
    moved = level(pm[-1], pm[0]) if len(pm) >= 2 else 0.0
    verdict(cls and fell and held == hands and moved >= 40 and not bad(flat),
            f"leg grab {hands}H: taken {cls}, held by {held}, fell {bool(fell)}, thrown "
            f"{moved:.0f} units")


def case_lift():
    keys = [at(0, "main", TORSO), at(0, "off", TORSO2), (0.3, "cmd +grabmain"), (0.3, "cmd +graboff")]
    up = (0.0, 0.8, 0.1)  # (a lift to his chest)
    keys += status(0.5)
    keys += [at(0.8, "main", TORSO), at(0.8, "off", TORSO2), at(1.1, "main", add(TORSO, up)), at(1.1, "off", add(TORSO2, up))]
    keys += status(1.5)
    swing = (1.2, 0.2, -0.2)
    keys += [at(1.7, "main", add(TORSO, up)), at(1.7, "off", add(TORSO2, up)),
             at(1.95, "main", add(add(TORSO, up), swing)), at(1.95, "off", add(add(TORSO2, up), swing)),
             (1.95, "cmd -grabmain"), (1.95, "cmd -graboff")]
    keys += status(4.0)
    path = motion("raggrab_lift", keys)
    flat = run("lift", pre(extra=os.environ.get("RAGGRAB_LIFT_EXTRA", "")) + f";vr_mock_play {path};wait500;toggleconsole;quit")
    cls, num = taken(flat)
    held = most_hands(flat)
    pm = pelvis_moves(flat)
    up_u = pm[1][2] - pm[0][2] if len(pm) >= 3 else -99.0
    moved = level(pm[-1], pm[0]) if len(pm) >= 3 else 0.0
    verdict(cls and held == 2 and up_u >= 15 and moved >= 40 and not bad(flat),
            f"2H torso lift: taken {cls}, held by {held}, pelvis {up_u:.0f} up held, thrown "
            f"{moved:.0f} units")


def led(mon, name, more="", hold=None):
    arm = hold or TORSO  # (its belly: the same part on both, a knight's forearm is not where a grunt's is)
    keys = [at(0, "main", arm), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", arm),
            at(1.2, "main", add(arm, (0.7, 0.0, 0.0)))]  # (a firm pull: 0.7 m in 0.4 s)
    keys += status(0.75) + status(1.3)
    path = motion("raggrab_" + name, keys)
    flat = run(name, pre(mon, extra="tune vr_foegrab_raggrab_free 10" + more) + f";vr_mock_play {path};wait200;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    pm = pelvis_moves(flat)
    return cls, flat, level(pm[1], pm[0]) if len(pm) >= 2 else 0.0


def resist(flat):
    m = re.search(r"limb grab: its resistance ([\d.]+) of its group's \(health lost ([\d.]+), pain ([\d.]+)\)", flat)
    return float(m.group(1)) if m else -1.0


def case_zombie():
    cls, flat, st = led(2, "zombie")
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    killed = bool(re.search(r"\b(killed|dies|died)\b", flat))
    verdict(cls == "monster_zombie" and fell and not killed and not bad(flat),
            f"zombie, the knight case's pull: taken {cls}, fell {fell} (led {st:.1f} units), killed {killed}")


def by_class(name, spawn, cls_want, stands, hold=None):
    cls, flat, st = led(spawn, name, hold=hold)
    if cls is None and "limb grab" not in flat:
        print(f"raggrab: SKIP {name}: no {cls_want} taken (not spawned here, or out of the hand's reach): "
              f"{'spawn lines: ' + str(len(re.findall(cls_want, flat))) }")
        return
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    verdict(cls == cls_want and (not fell if stands else True) and not bad(flat),
            f"{name}, the knight case's pull: taken {cls}, fell {fell} (led {st:.1f} units)")


def case_ogre():
    cls, flat, st = led(1, "ogre")
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    up = "it recovers" in flat or bool(re.search(r"stagger: \d+ recovered", flat))
    verdict(cls == "monster_ogre" and not fell and up and not bad(flat),
            f"ogre, the same pull: taken {cls}, fell {fell}, recovered {up} (led {st:.1f} units)")


def case_hurt():
    cls, flat, st = led(KNIGHT, "hurt", more=";vr_foegrab_hurt 0.2;wait5")
    fell = bool(re.search(r"stagger: \d+ fell", flat))
    r = resist(flat)
    verdict(cls in ("monster_knight", "monster_hell_knight") and fell and 0.45 <= r <= 0.6 and not bad(flat),
            f"a knight at a fifth of its health, the pull a healthy one stands: taken {cls}, its resistance {r:.2f}, fell {fell} "
            f"(led {st:.1f} units)")


def case_knight():
    g_cls, g_flat, g_st = led(GRUNT, "knight_grunt")
    k_cls, k_flat, k_st = led(KNIGHT, "knight_knight")
    # (Its belly held, its pelvis follows the hand on both; the knight's footing (its Balance) and weight hold it up:
    # the same firm pull topples the grunt, the knight catches itself.)
    g_fell = bool(re.search(r"stagger: \d+ fell", g_flat))
    k_fell = bool(re.search(r"stagger: \d+ fell", k_flat))
    k_up = "it recovers" in k_flat or bool(re.search(r"stagger: \d+ recovered", k_flat))
    ok = g_cls == "monster_army" and k_cls in ("monster_knight", "monster_hell_knight") and \
        g_fell and not k_fell and k_up and not bad(g_flat) and not bad(k_flat)
    verdict(ok, f"same pull: the grunt fell {g_fell} (led {g_st:.1f} units), the {k_cls} fell {k_fell}, "
                f"recovered {k_up} (led {k_st:.1f})")


def case_free():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain")]
    path = motion("raggrab_free", keys)
    flat = run("free", pre(extra="tune vr_foegrab_raggrab_free 1.5") + f";vr_mock_play {path};wait300;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    broke = re.search(r"breaks free after ([\d.]+) s held by a limb", flat)
    afoot = "recovers from its stagger" in flat or "down already" in flat  # (its break-free: up again, or let go of on the floor)
    verdict(cls and broke and 1.4 <= float(broke.group(1)) <= 1.7 and afoot and not bad(flat),
            f"held still: broke free after {broke.group(1) if broke else '-'} s, back on its feet {afoot}")


def case_off():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain")]
    path = motion("raggrab_off", keys)
    flat = run("off", pre(extra="vr_foegrab_ragdoll 0") + f";vr_mock_play {path};wait100;-grabmain;wait5;toggleconsole;quit")
    hold = "hand takes hold of monster_army" in flat
    verdict(hold and "limb grab" not in flat and "stagger:" not in flat and not bad(flat),
            f"off: the standing hold {hold}, no limb grab {'limb grab' not in flat}")


def case_save():
    keys = [at(0, "main", ARM), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.7, "cmd save raggrab_test"),
            (0.9, "cmd load raggrab_test")]
    path = motion("raggrab_save", keys)
    flat = run("save", pre() + f";vr_mock_play {path};wait300;-grabmain;wait60;toggleconsole;quit")
    cls, num = taken(flat)
    after = flat[flat.find("a loaded game"):] if "a loaded game" in flat else ""
    afoot = "recovers from its stagger" in after or "recovered" in after
    verdict(cls and "a loaded game" in flat and afoot and not bad(flat),
            f"saved and loaded mid-grab: taken {cls}, stands again after the load {afoot}")


def gaps(flat):
    """(vr_ragdoll_list's holds: units from the hand) in order."""
    return [float(x) for x in re.findall(r"held by client \d's \w+ hand: part \d+ \(\w+\), ([-\d.]+) units from the hand", flat)]


UNITS_CM = 100.0 / 26.2467  # (a unit in cm at world scale 1)
SLIP_OLD = "vr_foegrab_slip 274;vr_foegrab_slip_far 274;vr_foegrab_slip_time 0.5"


def slipped(flat):
    m = re.search(r"slips out of hand \d: (\d+) cm off it(, at once)? \(slips past (\d+) cm for ([\d.]+) s, at once past (\d+)\)", flat)
    return (int(m.group(1)), bool(m.group(2)), int(m.group(3)), int(m.group(5))) if m else None


def case_slip():
    old = os.environ.get("RAGGRAB_SLIP_OLD") == "1"
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), (0.8, "cmd vr_mock_stick off 0 -1")]
    for i in range(12):
        keys += status(0.85 + 0.25 * i)
    keys += [(3.9, "cmd vr_mock_stick off 0 0")]
    path = motion("raggrab_slip", keys)
    flat = run("slip", pre(KNIGHT, extra="tune vr_foegrab_raggrab_free 10" + (";" + SLIP_OLD if old else "")) +
               f";vr_mock_play {path};wait400;-grabmain;wait5;toggleconsole;quit")
    cls, num = taken(flat)
    sl = slipped(flat)
    gp = gaps(flat)
    most = max(gp or [0.0]) * UNITS_CM
    over = re.search(r"limb grab over \(slipped\): \S+ \(\d+\) moving [\d.]+ m/s at [\d.]+ s into its stagger: (it recovers|it goes over)", flat)
    lean = re.search(r"limb grab slipped: \S+ \(\d+\) leaning (\d+) degrees \(it catches itself under (\d+)\)", flat)
    # (His answer D: it recovers and fights on, unless it leans too far to: then over.)
    up = over and lean and (("recovers from its stagger" in flat and int(lean.group(1)) <= int(lean.group(2))) if
                            over.group(1) == "it recovers" else int(lean.group(1)) > int(lean.group(2)))
    if old:
        print(f"raggrab: (old rule) taken {cls}: the hand's gap got to {most:.0f} cm; slipped {sl}")
        verdict(cls and most > 100 and not bad(flat), f"old rule: the hand still held it {most:.0f} cm off (what he saw)")
        return
    verdict(cls and sl and sl[0] <= sl[3] + 15 and most <= sl[3] + 15 and over and up and not bad(flat),
            f"slip: taken {cls}, slipped {sl[0] if sl else '-'} cm off (far {sl[3] if sl else '-'}), the gap seen at most {most:.0f} cm, "
            f"leaning {lean.group(1) if lean else '-'} deg (catches itself under {lean.group(2) if lean else '-'}): "
            f"{over.group(1) if over else '-'}, as its lean says {bool(up)}")


def case_yank():
    out = add(TORSO, (0.5, 0.0, 0.0))
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", TORSO), at(0.9, "main", out),
            at(1.0, "main", TORSO)]
    keys += status(0.95) + status(1.6)
    path = motion("raggrab_yank", keys)
    flat = run("yank", pre(KNIGHT, extra="tune vr_foegrab_raggrab_free 10") + f";vr_mock_play {path};wait200;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    gp = gaps(flat)
    verdict(cls and len(gp) == 2 and not slipped(flat) and "slips out" not in flat and not bad(flat),
            f"sharp yank out and back: taken {cls}, no slip {'slips out' not in flat}, the gap {gp[0] * UNITS_CM if gp else -1:.0f} cm "
            f"mid-yank, {gp[-1] * UNITS_CM if gp else -1:.0f} cm after, still held {len(gp) == 2}")


def case_slipfar():
    keys = [at(0, "main", TORSO), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", TORSO),
            at(0.81, "main", add(TORSO, (1.2, 0.0, 0.0)))]
    keys += status(1.2)
    path = motion("raggrab_slipfar", keys)
    flat = run("slipfar", pre(KNIGHT, extra="tune vr_foegrab_raggrab_free 10") + f";vr_mock_play {path};wait200;-grabmain;wait5;"
               "toggleconsole;quit")
    cls, num = taken(flat)
    sl = slipped(flat)
    verdict(cls and sl and sl[1] and not gaps(flat) and not bad(flat),
            f"the hand 1.2 m off in a frame: taken {cls}, slipped at once {bool(sl and sl[1])} ({sl[0] if sl else '-'} cm)")


def case_drag():
    yank = (0.0, 0.35, 0.45)
    keys = [at(0, "main", SHIN), at(0, "off", REST), (0.3, "cmd +grabmain"), at(0.8, "main", SHIN), at(1.0, "main", add(SHIN, yank))]
    keys += status(1.9) + [(2.0, "cmd vr_mock_stick off 0 -1")]
    for i in range(6):
        keys += status(2.2 + 0.25 * i)
    keys += [(3.5, "cmd vr_mock_stick off 0 0")] + status(3.6)
    path = motion("raggrab_drag", keys)
    flat = run("drag", pre(extra="tune vr_foegrab_raggrab_free 10") + f";vr_mock_play {path};wait400;-grabmain;wait5;toggleconsole;quit")
    cls, num = taken(flat)
    fell = num and re.search(rf"stagger: {num} fell", flat)
    pm = pelvis_moves(flat)
    moved = level(pm[-1], pm[0]) if len(pm) >= 2 else 0.0
    gp = gaps(flat)
    verdict(cls and fell and len(gp) == 8 and "slips out" not in flat and moved >= 100 and not bad(flat),
            f"dragged by a leg with the stick: taken {cls}, fell {bool(fell)}, no slip {'slips out' not in flat}, held at "
            f"{len(gp)} of 8 looks (the gap at most {max(gp or [0]) * UNITS_CM:.0f} cm), dragged {moved:.0f} units")


for c in CASES:
    {"mummy": lambda: by_class("mummy", "monster_mummy", "monster_mummy", False),
     "miniboss": lambda: by_class("miniboss", "ad_monster_justice", "monster_justice", True, hold=(0.09, 1.1, NEAR)), "zombie": case_zombie, "ogre": case_ogre, "hurt": case_hurt, "slip": case_slip, "yank": case_yank, "slipfar": case_slipfar, "drag": case_drag, "arm": case_arm, "weak": case_weak, "leg1": lambda: case_leg(1), "leg2": lambda: case_leg(2), "lift": case_lift,
     "knight": case_knight, "free": case_free, "off": case_off, "save": case_save}[c]()
TALLY.verdict()
