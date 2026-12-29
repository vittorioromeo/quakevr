"""Client lightning, gun smoke and Rogue plasma, from the wire events through local emission."""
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

    smoke = re.findall(r"^impfx smoke 1 who ([01]) wid 11 seed (\w+)", log, re.M)
    test.check({hand for hand, _ in smoke} == {"0", "1"} and len(smoke) == len(hits) == len(set(smoke))
               and "impfx p2 6 " not in log, "one local puff per hand and shot with no extra particle packet")

    for wid, count, flat in ((5, 1, False), (6, 1, True), (8, 2, False), (10, 3, True)):
        grip = "" if flat else "+grabmain;vr_mock_button main grip 1;wait6;vr_particles 0;"
        trigger = "" if flat else "vr_mock_button main trigger 1;"
        fire = (f"vr_gunfx 0;{grip}vr_test_give_wid {wid};vr_test_give_flags 0;impulse 149;wait27;"
                f"impulse 9;wait10;{trigger}+attack;wait20;-attack;vr_mock_button main trigger 0;wait36")
        log = run(args, f"muzzle{wid}", setup + fire, flat=flat)
        pattern = rf"smoke {count} who 1 wid {wid} seed \w+"
        at = positions(log, pattern)
        seeds = re.findall(rf"^impfx smoke {count} who 1 wid {wid} seed (\w+)", log, re.M)
        test.check(len(set(seeds)) == len(at) > 0 and "impfx p2 6 " not in log,
                   f"weapon {wid} retains its {count}-puff preset with extra gun effects disabled")
        if wid == 5:
            test.check(len(at) == 2 and 1 < math.dist(*at) < 3, "one puff at each open bore")
        elif wid == 6:
            test.check(len(at) >= 3 and all(math.dist(a, b) > 3 for a, b in zip(at, at[1:])),
                       "automatic fire alternates between the two drawn bores")
        else:
            test.check(len(at) == 1, "one launcher burst per shot")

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
