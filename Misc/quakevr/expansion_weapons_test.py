"""Exercise all twelve portable weapons. Use a kit tree, or --base DIR --exe EXE with an isolated installation.

Pass --game ad or --game dwellv2p2 to require the corresponding campaign and original model.
Use --fallback with an id1 + quakevr installation containing neither expansion to require local stand-ins.
"""
import argparse
import re

from fixed_scene import require, run, settings


GUNS = {20: "Rocket Soldier's Launcher", 21: "Grenade Soldier's Launcher", 22: "Plasma Soldier's Rifle",
        23: "Defender's Shotgun", 25: "Centurion's Plasma Gun", 26: "Pyro's Flamethrower",
        27: "Fumigator's Poison Sprayer"}
CASES = {140: ("adshadowaxe", 6), 149: ("adwidow", 11), 141: ("adplasma", 6), 205: ("dwmodels", 6),
         213: ("dwpickup", 9), 217: ("dwlance", 5), 218: ("dwrotary", 8), 225: ("dwpush", 9),
         226: ("dwcoexist", 20)}
START = "developer 1;vr_ad_upgrades 2;map e1m1;wait60;god;notarget;"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    source = parser.add_mutually_exclusive_group()
    source.add_argument("--game", choices=["ad", "dwellv2p2"])
    source.add_argument("--fallback", action="store_true")
    args = settings("expansion-weapons", parser)
    scene = (START + "vr_toolgun_spawn_test every 134 140;wait150;vr_toolgun_spawn_test every 126 128;"
             "wait80;vr_toolgun_spawn_test every 295 296;wait80;vr_debug_shots 1;vr_test_give_ad 0;")
    for wid in GUNS:
        scene += f"echo GIVE_{wid};vr_test_give_wid {wid};impulse 149;wait25;edict 1;+attack;wait11;-attack;wait30;"
    output = run(args, "soldiers", scene + "echo GIVE_END;wait5", flat=True, game=args.game)
    campaign = {None: "id1", "ad": "ad", "dwellv2p2": "dwell"}[args.game]
    require(f"VR active campaign: {campaign} " in output, f"{campaign} campaign loaded")
    require(re.findall(r"spawnsweep: (\d+) passed, 0 failed", output) == ["7", "3", "2"] and
            output.count("spawnsweep: 0 unavailable") == 3, "all twelve toolgun entries spawn")
    for wid, gun in GUNS.items():
        section = output.partition(f"GIVE_{wid}")[2].partition("GIVE_")[0]
        require(f"adgun: {gun} fired (hand 1)" in section and f"progs/v_gruntgun.mdl#adv{wid-20}" in section,
                f"{gun} equips and fires")
    for number, (name, count) in CASES.items():
        # A non-lethal knockdown must never preempt AD's Shadow Axe finisher.
        force = "tune vr_kdtrig_wounded 100;" if number == 140 else ""
        wait = 850 if number == 225 else 240
        output = run(args, name, "sv_random_seed 1;" + START + force + f"vr_ad_test {number};wait{wait}", game=args.game)
        require(f"{name}: {count} passed, 0 failed" in output and "FAIL" not in output, name)
    # dwcoexist equips both variants and logs the actual meshes each resolved to.
    for game, model in (("ad", "v_plasma"), ("dwellv2p2", "dw_lance")):
        if args.fallback or args.game == game:
            source = "stands in" if args.fallback else "made:"
            require(re.search(rf"AD weapon model: progs/{model}\.mdl#vr[^\n]*{source}", output),
                    f"{model} source confirmed ({source})")


if __name__ == "__main__":
    main()
