# modelslots_test.py <agent> [--quick] -- modknown: many maps in one session never fill the engine's model table.
# Every map brings models of its own (its file, brush models, a rubble model a wall texture, limb and armour models), and
# seven Arcane Dimensions maps in a row ended the game ("mod_numknown == MAX_MOD_KNOWN"). A map change past half the
# table now lets go of those no recent map asked for (Quake/vr/iw/gl_model_slots.c).
# - long: Arcane Dimensions' maps one after another, then five big ones twice round, with a save loaded and a restart on
#   the way: no error, the slots and textures in use bounded, and no more in the second round than in the first.
# - forced (the only one with --quick): id1 maps with "vr_model_slots keep 1", so that every change lets every model go it
#   can (the players', hands', weapons' and gore's as well): revisits, a changelevel, save and load, a game switch
#   (vr_model_slot_test: each drawn entity's model and its textures' chains).
# - full: a map with more models than fit ("vr_model_slots limit", while the server spawns it and later, in the
#   client's load) ends in a message that says so, the game still running, and loads with the limit off.
# Ends on "modelslots_test: N passed, M failed".
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvrtest

AD = ("ad_crucial ad_grendel ad_magna ad_swampy ad_azad ad_tfuma ad_sepulcher ad_tears ad_e1m1 ad_dm1 ad_ac ad_mountain "
      "ad_akalakha ad_s1m1 ad_necrokeep ad_lavatomb ad_e2m7 ad_e2m2 ad_zendar ad_scastle ad_obd ad_end ad_dm5").split()
ROUND = "ad_crucial ad_sepulcher ad_grendel ad_tears ad_magna".split()  # big ones, played again: twice round
MAX_SLOTS, MAX_TEXTURES = 4096, 16384
SLOTS = re.compile(r"^model slots: (\d+) in use, peak (\d+) of \d+; (\d+) emptied by (\d+) map changes", re.M)
TEXTURES = re.compile(r"^textures\s+(\d+) /", re.M)
BAD = re.compile(r"ENGINE|Sys_Error|Host_Error|Host_EndGame|CRASH|TIMEOUT|timed out|Cache_Free:|TexMgr_FreeTexture:|"
                 r"not found in|FAIL")
FILTER = r"^MS |Host_Error|^model slots|^textures  |vr_model_slot_test|Error|ENGINE|CRASH|exit=|TIMEOUT|timed out|Cache_Free|TexMgr_Free|FAIL"


def play(agent, script, timeout):
    return qvrtest.run_sh(agent, ["-Script", ";".join(script), "-Filter", FILTER, "-Timeout", str(timeout)])


def steps(commands):
    """Each (label, command), 30 frames of it, then its counts."""
    out = []
    for label, command in commands:
        out += [command, "wait30", "echo MS at " + label, "vr_model_slots", "vr_limits"]
    return out


def common(t, name, text, wanted):
    bad = BAD.findall(re.sub(r"(?m)^.*full:.*$", "", text))  # (not vr_limits' own words: "full: Sys_Error")
    t.check("exit=0" in text and not bad, "%s: no error, exit 0 (%s)" % (name, ", ".join(sorted(set(bad))) or "none"))
    seen = re.findall(r"^MS at (\S+)", text, re.M)
    t.check(seen == wanted, "%s: all %d steps played (%d)" % (name, len(wanted), len(seen)))
    return [tuple(map(int, m)) for m in SLOTS.findall(text)]


def main():
    agent = sys.argv[1]
    t = qvrtest.Tally("modelslots_test")

    forced = [("e1m1", "map e1m1"), ("e1m2", "changelevel e1m2"), ("saved", "save modelslots_test"), ("e2m1", "map e2m1"),
              ("loaded", "load modelslots_test"), ("restart", "restart"), ("e1m1-again", "map e1m1"), ("e3m1", "map e3m1"),
              ("e1m2-again", "map e1m2")]
    text = play(agent, ["vr_model_slots keep 1"] + steps(forced) + ["vr_model_slot_test",
                "vr_waitprint 30000 vr_model_slot_test: scene 3", "wait5", "toggleconsole", "quit"], 600)
    rows = common(t, "forced", text, [label for label, _ in forced])
    t.check(rows and rows[-1][3] >= 7, "forced: each map change let models go (%s changes)" % (rows[-1][3] if rows else "no"))
    used = [r[0] for r in rows]
    t.check(used and max(used) < MAX_SLOTS // 2, "forced: the slots in use stay one map's (%s)" % used)
    t.check(re.search(r"vr_model_slot_test: \d+ passed, 0 failed", text), "forced: a game switch and back draws no emptied slot")

    # (e1m1: some 540 models, the first 300 the server's)
    for where, limit in (("server's", 60), ("client's", 530)):
        text = play(agent, ["vr_model_slots limit %d" % limit, "map e1m1", "wait30", "echo MS at stopped",
                            "vr_model_slots limit 0", "map e1m1", "wait30", "echo MS at loaded", "vr_model_slots",
                            "toggleconsole", "quit"], 300)
        said = re.search(r"Host_Error: This map needs more models than the game can hold: all %d slots are in use, none is "
                         r"left for" % limit, text)  # (then the model's name, on a line of its own when it is long)
        t.check(said, "full, the %s part: the error says why" % where)
        counts = [int(m[0]) for m in SLOTS.findall(text[text.find("MS at loaded"):])]
        t.check("exit=0" in text and "Sys_Error" not in text and "recursively" not in text and counts and counts[-1] > limit,
                "full, the %s part: the game goes on and the map loads with the limit off (%s slots)" % (where, counts))

    if "--quick" not in sys.argv:
        maps = [(m, "map " + m) for m in AD + ROUND] + [(m + "-again", "map " + m) for m in ROUND]
        maps[10:10] = [("saved", "save modelslots_ad"), ("ad_tears-2", "map ad_tears"), ("loaded", "load modelslots_ad"),
                       ("restart", "restart")]
        text = play(agent, ["vr_campaign_native ad", "wait30"] + steps(maps) + ["toggleconsole", "quit"], 1800)
        rows = common(t, "long", text, [label for label, _ in maps])
        used, textures = [r[0] for r in rows], [int(n) for n in TEXTURES.findall(text)]
        print("modelslots_test: slots after each map: %s" % used)
        print("modelslots_test: textures after each map: %s" % textures)
        t.check(rows and rows[-1][1] < MAX_SLOTS, "long: the peak stays below the table (%s of %d)" % (
            rows[-1][1] if rows else "none", MAX_SLOTS))
        t.check(rows and rows[-1][2] > 2 * MAX_SLOTS, "long: the maps really loaded, the table's worth of slots reused "
                "more than twice (%s)" % (rows[-1][2] if rows else "none"))
        # (two rounds: the models later maps may ask for fill their half of the table over the first dozen maps)
        n = len(ROUND)
        for what, counts in (("slots", used), ("textures", textures)):
            first, second = counts[-2 * n:-n], counts[-n:]
            t.check(len(counts) == len(maps) and all(b <= a * 1.02 for a, b in zip(first, second)),
                    "long: five big maps played again hold no more %s (%s, then %s)" % (what, first, second))
        t.check(textures and max(textures) < MAX_TEXTURES * 3 // 4, "long: textures at most %s of %d" % (
            max(textures) if textures else "none", MAX_TEXTURES))
    return t.verdict()


sys.exit(main())
