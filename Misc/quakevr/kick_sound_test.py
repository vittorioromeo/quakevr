"""kick_sound_test.py -- every sound one front kick starts (kicksound; vr_melee_bash.cpp VR_FlatKick_Sound): on a stone, a
metal and a wooden wall, a wooden door, a brush that takes damage, a crate, and at nothing.

    python Misc/quakevr/kick_sound_test.py <agent> [--kit C:/OHWorkspace/qvr-kit] [--only flat|vr|fist|gun] [--log <file>]

A game each on the flat screen (the kick's key) and in the headset (its button), with sound (SDL's dummy device) and
vr_debug_sound_log 3: each sound the client starts is a "heardlog" line, those cut off at once included. He is put 30
units from the face (setpos), kicks once, and every sound of his own, of the blow's spot or a bullet's on a wall is
compared with what is meant:
- a wall, a door, a brush: the wall jump's dull impact (vr/wallkick*) from the contact and, on wood or metal, its lighter
  knock; no whoosh, no fist, no body's slap, no bullet's hit or ricochet; the dust still thrown up ("gunfx impact");
- the metal wall with Physics Sounds at 0 (vr_physsound): a fist's hit, not the dust's ricochet alone;
- a crate: its own hit on his channel, no wall's impact, no whoosh;
- nothing: the whoosh alone.
Then (wallsound; weapons.cpp W_FistMelee, W_GunMelee) a punch and a shotgun's bash on the same walls, on the flat screen
(vr_flat_punch, V's): the same dull impact from the contact with the knock of the wood or metal struck (a fist's light, a gun's
medium; a gun on stone its own light metal), his own whoosh and pain besides, and no body's slap, blade's clink or bullet's hit.
--log judges that run's saved output instead of playing (an older build's). Prints PASS/FAIL lines and
"kick_sound_test: N passed, M failed".
"""
import argparse
import concurrent.futures
import re
import sys

import qvrtest

HEARD = re.compile(r"heardlog: t ([\d.]+) ent (-?\d+) chan (-?\d+) (\S+) vol ([\d.]+) pitch ([\d.]+), (\d+) units off")
FX = re.compile(r"gunfx impact bullet on (\w+) \(\S*\) dust (\d+) sparks (\d+) chips (\d+)")

# The case, its map, his place and facing, the wall's material as the kick hears it.
WALLS = [
    ("stone", "e1m2", (1357, 1442, 204, 90), "stone"),
    ("metal", "e1m2", (1362, 1405, 204, 0), "metal"),
    ("wood", "e1m2", (1342, 1388, 204, 180), "wood"),
    ("door", "e1m2", (845, -1077, 441, 90), "wood"),
    # (A button that takes damage, basebutn3: no name rule knows it for metal, so the wall jump calls it stone too.)
    ("brush", "e1m1", (723, 2480, -87, 0), "stone"),
]
SETUP = ("god;notarget;vr_debug_stamina_hold 1;vr_crate_health 9999;vr_debug_sound_log 3;vr_debug_gunfx 1;"
         "vr_debug_physsound 1")
passed = failed = 0


def check(ok, what):
    global passed, failed
    passed += bool(ok)
    failed += not ok
    print("%s %s" % ("PASS" if ok else "FAIL", what))


def script(mode):
    key = "vr_flat_kick_now" if mode == "flat" else "vr_kick"
    s, was = "nomonsters 1;vr_rain 0", ""
    for name, level, (x, y, z, yaw), _ in WALLS:
        if level != was:
            s += ";map %s;wait40;%s" % (level, SETUP)
            was = level
        s += ";setpos %d %d %d 0 %d 0;noclip;wait80;vr_scenario where;echo KICKAT %s;%s;wait90;echo KICKEND" % (
            x, y, z, yaw, name, key)
    s += (";map e1m2;wait40;%s;vr_physsound 0;setpos %d %d %d 0 %d 0;noclip;wait80;echo KICKAT quiet;%s;wait90;echo KICKEND"
          ";vr_physsound 2") % ((SETUP,) + WALLS[1][2] + (key,))
    s += ";map vrtesthall;wait40;%s;echo KICKAT air;%s;wait90;echo KICKEND" % (SETUP, key)
    s += ";vr_physics_spawn vr_crate 36;wait100;echo KICKAT crate;%s;wait90;echo KICKEND" % key
    return s + ";echo KICKSOUND end;toggleconsole;quit"


def judge(mode, text):
    # (A long console line is wrapped: joined again.)
    text = re.sub(r"\n(?!heardlog|sndlog|gunfx|physsound|KICK|SCN|impsnd)", " ", text)
    cases, cur = {}, None
    for line in text.splitlines():
        m = re.search(r"KICKAT (\w+)", line)
        if m:
            cur = cases.setdefault(m.group(1), {"heard": [], "fx": []})
            continue
        if "KICKEND" in line:
            cur = None
        if cur is None:
            continue
        m = HEARD.search(line)
        if m:
            ent, chan, name, off = int(m.group(2)), int(m.group(3)), m.group(4), int(m.group(7))
            # (His own; the world's at the blow; a bullet's on a wall, Quake's or ours.)
            if (ent == 1 or (ent == 0 and off < 80 and name.startswith(("vr/wallkick", "vr/phys/"))) or
                    (ent == -1 and name.startswith(("vr/derived/impact", "weapons/")))):
                cur["heard"].append((ent, chan, name, float(m.group(1))))
        m = FX.search(line)
        if m:
            cur["fx"].append((m.group(1), sum(int(v) for v in m.groups()[1:])))
    check("KICKSOUND end" in text, "%s: the run reached its end" % mode)
    for name, _, _, material in WALLS:
        c = cases.get(name, {"heard": [], "fx": []})
        heard = [h[2] for h in c["heard"]]
        want = [r"vr/wallkick\d\.wav"] + ([] if material == "stone" else [r"vr/phys/%s_m\d\.wav" % material])
        ok = (len(heard) == len(want) and all(re.fullmatch(w, h) for w, h in zip(want, heard)) and
              all(h[0] == 0 for h in c["heard"]) and len({h[3] for h in c["heard"]}) == 1)
        check(ok, "%s: a kick on %s (%s) is the wall jump's impact alone, from the contact: %s" % (
            mode, name, material, ", ".join(heard) or "nothing"))
        if name in ("stone", "metal", "wood"):
            check(len(c["fx"]) == 1 and c["fx"][0][0] == material and c["fx"][0][1] > 0,
                  "%s: its dust as before (%s)" % (mode, c["fx"]))
    heard = [h[2] for h in cases.get("quiet", {"heard": []})["heard"] if h[0] == 1]
    check(heard == ["fisthit.wav"], "%s: with Physics Sounds at 0 a kick on a wall is still a blow, a fist's: %s" % (
        mode, ", ".join(heard) or "nothing"))
    heard = [h[2] for h in cases.get("air", {"heard": []})["heard"]]
    check(len(heard) == 1 and heard[0].startswith("knight/sword"), "%s: a kick at nothing is its whoosh: %s" % (
        mode, ", ".join(heard) or "nothing"))
    heard = [h[2] for h in cases.get("crate", {"heard": []})["heard"]]
    check(len(heard) == 2 and re.fullmatch(r"vr/phys/wood_m\d\.wav", heard[-1]) and "wallkick" not in "".join(heard),
          "%s: a kick on a crate keeps the crate's hit: %s" % (mode, ", ".join(heard) or "nothing"))


def blow_script(mode):
    s, was = "nomonsters 1;vr_rain 0", ""
    for name, level, (x, y, z, yaw), _ in WALLS:
        if level != was:
            s += ";map %s;wait40;%s;vr_test_give_wid %d;impulse 149;wait20" % (level, SETUP, 0 if mode == "fist" else 4)
            was = level
        # (To the wall, noclip off (setpos turns it on): a step forward until it stops him.)
        s += (";setpos %d %d %d 0 %d 0;noclip;wait40;+forward;wait20;-forward;wait30;vr_scenario where;echo KICKAT %s;"
              "vr_flat_punch main v;wait90;echo KICKEND") % (x, y, z, yaw, name)
    return s + ";echo KICKSOUND end;toggleconsole;quit"


OLD = re.compile(r"fisthit|vr/phys/soft|vr/slap|axhit2|weapons/(ric|tink)|vr/derived/impact")


def judge_blow(mode, text):
    text = re.sub(r"\n(?!heardlog|sndlog|gunfx|physsound|KICK|SCN|impsnd)", " ", text)
    check("KICKSOUND end" in text, "%s: the run reached its end" % mode)
    for name, _, _, material in WALLS:
        m = re.search(r"KICKAT %s\b(.*?)KICKEND" % name, text, re.S)
        heard = [(int(h.group(2)), h.group(4), h.group(1)) for h in HEARD.finditer(m.group(1) if m else "")]
        if name == "brush": # (the gun's muzzle meets the steel door beside the button)
            said = re.search(r"physsound: .* (?:punches|bashes) a wall of \S+ \(\w+\): (\w+)", m.group(1) if m else "")
            material = said.group(1) if said else material
        blow = [h for h in heard if h[1].startswith(("vr/wallkick", "vr/phys/"))]
        knock = {"stone": "metal_l" if mode == "gun" else "", "wood": "wood_m" if mode == "gun" else "wood_l",
                 "metal": "metal_m" if mode == "gun" else "metal_l"}[material]
        want = [r"vr/wallkick\d\.wav"] + ([r"vr/phys/%s\d\.wav" % knock] if knock else [])
        ok = (len(blow) == len(want) and all(re.fullmatch(w, h[1]) for w, h in zip(want, blow)) and
              all(h[0] == 0 for h in blow) and len({h[2] for h in blow}) == 1)
        old = [h[1] for h in heard if OLD.search(h[1])]
        check(ok and not old, "%s: a blow on %s (%s) sounds of it alone, from the contact: %s" % (
            mode, name, material, ", ".join(h[1] for h in heard) or "nothing"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("agent")
    ap.add_argument("--kit", default=qvrtest.KIT)
    ap.add_argument("--only", default="", choices=["", "flat", "vr", "fist", "gun"])
    ap.add_argument("--log", default="")
    a = ap.parse_args()
    qvrtest.KIT = a.kit
    modes = [m for m in ("flat", "vr", "fist", "gun") if a.only in ("", m)]

    def run(mode):
        if a.log:
            return open(a.log, encoding="utf-8", errors="replace").read().replace("\r", "")
        return qvrtest.run_sh(a.agent, [
            "-Sound", "-Draw", "-ExtraArgs", "" if mode == "vr" else "-flatscreenmode",
            "-Script", blow_script(mode) if mode in ("fist", "gun") else script(mode),
            "-Filter", "heardlog|gunfx impact|physsound: .* (kicks|punches|bashes)|KICK|SCNWHERE.(start|ahead)|^ *(the ear|ear)|dust",
            "-QuitOn", "KICKSOUND end", "-Timeout", "170"])

    # (A game each, side by side; judged in their order.)
    with concurrent.futures.ThreadPoolExecutor(len(modes)) as pool:
        for mode, text in zip(modes, pool.map(run, modes)):
            (judge_blow if mode in ("fist", "gun") else judge)(mode, text)
            print("\n".join(l for l in text.splitlines() if "physsound" in l or "SCNWHERE" in l))
    print("kick_sound_test: %d passed, %d failed" % (passed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
