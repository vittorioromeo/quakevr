"""Client lightning and Rogue plasma, from the wire events through local emission."""
import argparse
import math
import re

from fixed_scene import run, settings
from qvrtest import Tally


def positions(log, kind):
    return [tuple(map(float, s.split())) for s in re.findall(r"^impfx " + kind + r" \(([^)]+)\)", log, re.M)]


def main():
    args = settings("particle_events", argparse.ArgumentParser(description=__doc__))
    test = Tally("particle_events")
    setup = ("sv_random_seed 37;map vrtesthall;wait30;god;notarget;setpos 0 -340 24 0 90 0;"
             "noclip 0;wait5;developer 1;vr_debug_impacts 1;")
    hammer = run(args, "hammer", setup + "impulse 153;wait30;give c 100;wait10;impulse 215;wait95",
                 flat=True, game="hipnotic")
    start = positions(hammer, "bolt source 1")
    test.check(len(start) == len(positions(hammer, "bolt strike 1")) >= 4, "Mjolnir emits both ends of each arc")
    test.check("impfx p2 " not in hammer, "the arc message carries both endpoints without a particle packet")

    shot = ("vr_test_spawn 5;vr_test_spawn_dist 330;impulse 241;wait8;vr_test_give_wid 11;vr_test_give_flags 1;"
            "impulse 149;wait30;impulse 9;wait10;+attack;wait45;-attack;wait100")
    for mode in (1, 0):
        log = run(args, f"plasma{mode}", setup + f"vr_particles {mode};" + shot, flat=True, game="rogue")
        wire = positions(log, "p2 32 1")
        trail = positions(log, "bolt plasma 1")
        # A shot into the wall at point blank might never make it into a snapshot.
        test.check(len(wire) == 1 and trail[:1] == wire, "one launch burst even before the first trail segment")
        test.check(len(trail) >= 10 and all(16 < math.dist(a, b) < 19 for a, b in zip(trail[1:], trail[2:])),
                   f"continuous client trail at 1250 units/s, {len(trail)} samples")
        source, hit = positions(log, "bolt source 3"), positions(log, "bolt strike 3")
        test.check(len(source) == len(hit) == 1 and hit == positions(log, "p2 31 3") and hit != source,
                   "reversed plasma arc and side trace each supply their own triple burst")
        test.check(not re.search(r"^impfx p2 (?:[1-5]|30) ", log, re.M), "no repeated flight or impact components")

    dual = ("impulse 161;wait18;impulse 48;wait16;impulse 161;wait20;give c 100;+attack;+offhandattack;wait15;"
            "+forward;wait37;+right;wait27;-right;-forward;+moveleft;wait40;-moveleft;-attack;-offhandattack;wait20")
    log = run(args, "dual", setup + dual, flat=True)
    hits = positions(log, "p2 31 1")
    strikes = positions(log, "bolt strike 1")
    # The server logs before packing, the client after unpacking. Both print a single decimal place.
    test.check(len(hits) == len(strikes) >= 10 and all(math.dist(a, b) < 0.2 for a, b in zip(hits, strikes)),
               "one event at each damaging Thunderbolt contact to wire precision")
    test.check(bool(positions(log, "p2 3 0")), "the directional decal trace is still sent independently")

    for flat in (False, True):
        grip = "" if flat else "+grabmain;vr_mock_button main grip 1;wait6;"
        trigger = "" if flat else "vr_mock_button main trigger 1;"
        release = "" if flat else "vr_mock_button main trigger 0;"
        water = ("sv_random_seed 37;map e1m4;wait60;god;notarget;developer 1;vr_debug_impacts 1;"
                 f"{grip}impulse 161;wait22;give c 100;setpos 296 1228 650 0 0 0;noclip 0;wait5;"
                 f"{trigger}+attack;wait16;-attack;{release}wait20")
        log = run(args, "dive_flat" if flat else "dive_vr", water, flat=flat)
        test.check(log.count("lgwater: shock") == 1 and "lgwater: you take 40" in log,
                   "server still discharges the held Thunderbolt underwater")
        test.check(len(positions(log, "bolt water 1")) == 1 and "impfx p2 5 24 " not in log and
                   "impfx p2 3 60 " not in log, "one client burst from the water shock")
    return test.verdict()


if __name__ == "__main__":
    raise SystemExit(main())
