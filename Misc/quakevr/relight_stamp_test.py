#!/usr/bin/env python3
# relight_stamp_test.py -- maps relight_maps.py relit before 2026-12-18 stay up to date: their stamps (<map>.relit) were
# made while `light` was given -lightgrid, by ericw-tools 2.0.0-alpha11-qvr1 or stock. stamp_options must give the same
# text now that the grid is not asked for, and for 2.0.0-alpha11-qvr2 (the same bytes as qvr1). And the game's side:
# light isn't given the grid, and a relit map's hash still has it. No game, no light: python Misc/quakevr/relight_stamp_test.py

import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import relight_maps as rm

QVR1, QVR2 = "ericw-tools 2.0.0-alpha11-qvr1", "ericw-tools 2.0.0-alpha11-qvr2"
STOCK, OLD = "ericw-tools 2.0.0-alpha11", "TyrUtils-ericw v0.18.1-32-g6660c5f"
passed = failed = 0


def check(ok, what):
    global passed, failed
    passed, failed = passed + bool(ok), failed + (not ok)
    print("%s: %s" % ("ok" if ok else "FAIL", what))


def stamp_before(look, version, bounceextra):
    """The options and version of a stamp as the script wrote them until 2026-12-18."""
    args = look.split() + [a for a in "-lux -lightgrid".split() if a not in look.split()]
    if bounceextra and "-bounce" in args:
        args += ["-bounceextra", str(bounceextra)]
    if not version.startswith("ericw-tools 2"):
        args = [a for a in args if a != "-lightgrid"]
    return " ".join(args) + version


def options_now(look, bounceextra):
    args = look.split() + [a for a in rm.OUTPUT_ARGS.split() if a not in look.split()]
    return args + (["-bounceextra", str(bounceextra)] if bounceextra and "-bounce" in args else [])


check("-lightgrid" not in rm.OUTPUT_ARGS.split() and "-lux" in rm.OUTPUT_ARGS.split(), "light is asked for -lux, not for the grid")
for name, look in (("the default look", rm.DEFAULT_LIGHT_ARGS), ("--bright", rm.BRIGHT_LIGHT_ARGS),
                   ("-lightgrid asked for by hand", "-extra4 -bounce -lightgrid -lit")):
    for before, now in ((QVR1, QVR1), (QVR1, QVR2), (STOCK, STOCK), (OLD, OLD)):
        extra = 2 if "qvr" in now else 0
        options = [a for a in options_now(look, extra) if a != "-lightgrid" or now != OLD]
        check(rm.stamp_options(options, now) == stamp_before(look, before, extra), "%s: a map relit by %s is up to date with %s" % (name, before, now))
check(rm.stamp_options(options_now(rm.DEFAULT_LIGHT_ARGS, 0), STOCK) != rm.stamp_options(options_now(rm.DEFAULT_LIGHT_ARGS, 0), QVR2), "another light still relights")
check(rm.stamp_options(options_now(rm.DEFAULT_LIGHT_ARGS, 0), QVR2) != rm.stamp_options(options_now(rm.BRIGHT_LIGHT_ARGS, 0), QVR2), "another look still relights")

with open(os.path.join(HERE, "..", "..", "Quake", "vr", "vr_relight_internal.hpp"), encoding="utf-8") as f:
    header = f.read()
text = dict(re.findall(r'constexpr const char\* (lightOptions|hashedOptions) = "([^"]*)"', header))
check(text.get("lightOptions", "").split() == ["-lit"] + rm.OUTPUT_ARGS.split(), "the game gives light the script's outputs")
check(text.get("lightOptions", "") + text.get("hashedOptions", "") == "-lit -lux -lightgrid", "the game's hash has the options of the maps relit before")

# The script's look is the game's at its defaults (2026-12-22).
with open(os.path.join(HERE, "..", "..", "Quake", "vr", "vr_cvars.inc"), encoding="utf-8") as f:
    game = {k: float(v) for k, v in re.findall(r'QVR_CVAR\(vr_relight_(ao|bounce|liquids|maplights|sunlight), "([^"]*)"', f.read())}
look = rm.DEFAULT_LIGHT_ARGS.split()
script = {"ao": float(look[look.index("-dirtscale") + 1]), "bounce": float(look[look.index("-bouncescale") + 1]),
          "liquids": rm.DEFAULT_LAVA_SCALE, "maplights": rm.DEFAULT_MAP_LIGHTS, "sunlight": rm.DEFAULT_SUNLIGHT}
check(game == script, "the script's look is the game's: %s, %s" % (script, game))
ents = '{\n"classname" "worldspawn"\n"_sunlight" "200"\n}\n{\n"classname" "light"\n"light" "200"\n}\n{\n"classname" "light_torch"\n"delay" "2"\n}\n'
check(rm.scaled_lights(ents, 0.6, 0) == '{\n"classname" "worldspawn"\n"_sunlight" "0"\n}\n{\n"classname" "light"\n"light" "120"\n"wait" "0.6"\n}\n'
      '{\n"classname" "light_torch"\n"delay" "2"\n"light" "180"\n}\n', "the map's lights and sun are scaled as the game scales them")
check(rm.scaled_lights(ents, 1, 1) == ents, "at 1 the entities stay as they are")

print("relight_stamp_test: %d passed, %d failed" % (passed, failed))
sys.exit(1 if failed else 0)
