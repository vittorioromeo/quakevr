"""Fixed-frame active ragdoll regressions. Use a test base containing id1 and quakevr.

python Misc/quakevr/ragdoll/active_regression.py --base <test base> --exe <path to ironwail>
"""
import argparse
import math
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from fixed_scene import require, run, settings


def downed_headshot(args):
    # The first shot breaks the helmet. The second kills him while he still has body armour.
    # One death sequence walks back 29 units in five steps, the other stays in place.
    scene = ("skill 1;map vrtesthall;wait60;god;notarget;developer 1;vr_debug_ragdoll 1;vr_debug_shots 1;"
             "vr_corpse_nogib 2;vr_test_spawn_facing 1;setpos -300 0 24 0 0 0;wait5;noclip 0;wait12;"
             "vr_knockdown_time_min 7;vr_knockdown_time_max 7;vr_agarmor_skill1 1;vr_agarmor_skill1_pieces 10;"
             "vr_physics_spawn monster_army 44;wait40;vr_flat_legsweep_now;wait84;vr_test_kill 7;wait3;"
             "vr_ragdoll_list;vr_test_kill 7;wait4;vr_ragdoll_list;wait20")
    frames = set()
    for seed in (7, 2):
        log = run(args, f"downed-headshot-{seed}", f"sv_random_seed {seed};" + scene)
        require("legsweep: monster_army knocked down" in log and "piece 1 broke" in log and
                "dropped its gun at once: a headshot" in log, f"armoured grunt swept and shot, seed {seed}")
        samples = re.findall(r"^ragdoll (\d+) monster_army: .*pelvis ([\d. -]+), .*frame (\d+)", log, re.M)
        require(len(samples) == 2 and samples[0][0] == samples[1][0], "same ragdoll through death")
        frames.add(int(samples[1][2]))
        before, after = ([float(x) for x in pos.split()] for _, pos, _ in samples)
        moved = math.dist(before, after)
        require(moved < 2 and "death frames moved 0 units, added 0 units/s" in log,
                f"no scripted step or launch on death, pelvis moved {moved:.2f} units in four frames")
    require(frames == {17, 28}, "both grunt death sequences exercised")


def main():
    args = settings("active-regression", argparse.ArgumentParser(description=__doc__))
    downed_headshot(args)
    firing = "map vrfiringrange;wait30;god;notarget;"
    drive = run(args, "drive", firing + "vr_ragdrive_test")
    rates = re.findall(r"^drivecheck: (\d+) Hz, (\d+) pieces, errors .* PASS$", drive, re.M)
    require([(int(hz), int(n)) for hz, n in rates] ==
            [(10, 3), (20, 3), (30, 2), (45, 1), (72, 1), (90, 1), (120, 1)],
            "single impulse and sustained force and torque agree across frame rates")
    knockdown = firing + "vr_knockdown_surprise 0;vr_knockdown_chance 100;"
    shove = "sv_random_seed 1;" + knockdown
    cap = run(args, "capacity", shove +
              "developer 1;vr_knockdown_debug 1;vr_kdtrig_debug 2;vr_test_spawn_facing 1;vr_ragdoll_max 1;"
              "vr_kdtrig_tackle_shove 1;vr_knockdown_time_min 15;vr_knockdown_time_max 15;cl_alwaysrun 1;"
              "vr_flat_slide_stamina 0;vr_stamina_speed 0;setpos 316 -556 56 0 180 0;wait5;"
              "vr_physics_spawn monster_knight 70 -75;wait40;vr_knockdown_test 0;wait40;"
              "setpos 316 -556 56 0 180 0;vr_physics_spawn monster_army 180;noclip;wait45;"
              "+forward;wait24;+flatcrouch;wait35;-forward;-flatcrouch;wait10", flat=True)
    require("monster_knight down as a ragdoll" in cap and "tackle on monster_army: no ragdoll (no room)" in cap
            and "monster_knight is killed" not in cap, "slide at capacity preserves a living victim")

    zero = run(args, "zero-radius", shove + "developer 1;vr_knockdown_debug 1;tune vr_knockdown_search 0;"
               "vr_physics_spawn monster_army 70;wait40;vr_knockdown_test 22;wait750;vr_ragdoll_active_list")
    require("0 units from where it lay" in zero and "risen from its" in zero and "0 driven now" in zero,
            "zero search radius still permits a rise in place")

    floor = ("sv_random_seed 1;map vrtesthall;wait45;god;notarget;setpos -300 0 24 0 0 0;wait5;"
             "developer 1;vr_knockdown_debug 1;vr_knockdown_surprise 0;vr_knockdown_chance 100;")
    roof = run(args, "low-ceiling", floor + "vr_knockdown_time_min 2;vr_knockdown_time_max 2;"
               "vr_physics_spawn monster_army 172;wait40;vr_knockdown_test 22;wait96;"
               "vr_knockdown_test 31;wait430;vr_knockdown_test 31;wait510;vr_ragdoll_active_list")
    trapped, removed, clear = roof.partition("knockdown test: roof removed")
    require(removed and "at 36 units" in trapped and "48 units (anywhere): stays down" in trapped
            and "rises through frames" not in trapped and "forced up" not in trapped
            and "risen from its" in clear and "0 driven now" in clear,
            "a low ceiling blocks even forced recovery until there is headroom")

    # On e1m1's first lift, drop the rider without throwing it off the deck.
    # Start getting up either before descent or partway down the shaft.
    for delay in (1, 2.4):
        ride = run(args, f"platform-{delay}", "sv_random_seed 1;map e1m1;wait60;god;notarget;developer 1;"
                   "vr_knockdown_debug 1;vr_knockdown_surprise 0;vr_knockdown_chance 100;vr_agrunt_repl 0;"
                   "vr_stealth_noise 0;vr_stealth_corpses 0;"
                   f"vr_knockdown_time_min {delay};vr_knockdown_time_max {delay};"
                   "setpos -566 2656 -96 0 0 0;wait2;vr_physics_spawn monster_army 44;wait10;"
                   "vr_knockdown_test 32;wait84;setpos -455 2656 -104 0 0 0;wait438;vr_knockdown_test 5")
        heights = re.findall(r"rises through frames .*?\(at -\d+ \d+ (-?\d+)\)", ride)
        standing = re.findall(r"monster_army: state 0, health [\d.]+, ragdoll 0, at '?(.*?)'?\s*$", ride, re.M)
        require(len(heights) == 1 and int(heights[0]) > -24 and "risen from its" in ride
                and "its spot taken" not in ride and "lost its get-up" not in ride
                and any(-592 < x < -496 and 2624 < y < 2688 and abs(z + 96) < 2
                        for x, y, z in (map(float, xyz.split()) for xyz in standing)),
                f"get-up after {delay}s follows the lift down to the bottom")

    spawns = "".join(f"vr_test_spawn_dist {distance};impulse 241;wait2;" for distance in range(80, 361, 40))
    # The server polls and clears vr_test_kill once per tick. Give each
    # request a tick so the burst does not depend on incidental deaths.
    burst = run(args, "burst", "sv_random_seed 7;" + firing +
                "developer 1;vr_debug_ragdoll 1;vr_knockdown_debug 1;vr_ragdoll_max 2;"
                "tune vr_ragdoll_per_frame 2;vr_test_spawn 0;" + spawns + "wait40;" + "vr_test_kill 1;wait2;" * 8 +
                "wait90;vr_ragdoll_active_list;vr_ragdoll_list;wait300;vr_ragdoll_list")
    counts = [int(n) for n in re.findall(r"litres, (\d+) ragdolls", burst)]
    require("ragdolls at 2: a dead" in burst and len(counts) > 2 and max(counts) == 2,
            "burst creation recycles dead bodies and stays at the cap")

    flight = "developer 1;vr_debug_ragdoll 1;vr_ragdoll_active_seed 7;vr_ragdoll_active_death_air 1;"
    end = "vr_ragdoll_active_list;wait90;vr_ragdoll_active_list"
    cases = {
        "water": "sv_random_seed 7;map vrtesthall;wait30;god;notarget;" + flight +
                 "vr_ragdoll_active_liquids 1;noclip;setpos 180 -256 200 0 0 0;wait5;vr_test_spawn 0;"
                 "vr_test_spawn_dist 150;impulse 241;wait2;vr_test_kill 1;wait800;",
        "air-toggle": "sv_random_seed 7;" + firing + flight + "vr_physics_spawn monster_army 100;wait35;"
                      "vr_ragdoll_act death_fall;wait44;vr_ragdoll_active_list;vr_ragdoll_active_death_air 0;wait1400;",
    }
    for case, scene in cases.items():
        log = run(args, case, scene + end)
        require("airborne dying" in log and ("paddles" in log if case == "water" else "1 driven now" in log)
                and "0 driven now" in log and "(0 ragdoll-frames" in log, case + " stops driving")

    pool = ("sv_random_seed 7;map vrtesthall;wait30;god;notarget;developer 1;vr_debug_ragdoll 1;"
            "vr_ragdoll_active_seed 0;vr_ragdoll_active_trace 3;vr_ragdoll_active_liquids 1;noclip;"
            "setpos 180 -256 200 0 0 0;wait5;vr_test_spawn 0;vr_test_spawn_dist 150;impulse 241;"
            "vr_knockdown_debug 1;wait150;vr_knockdown_test 0;")
    swimming = run(args, "shore", pool + "wait900")
    require("down alive in water" in swimming and "ragswim " in swimming and "gets up after" in swimming,
            "living swimmer finds shore and gets up")
    # Keep both the swimming and get-up searches in place, below the lip of the test hall pool.
    blocked = ("tune vr_knockdown_water_search 0;tune vr_knockdown_search 0;"
               "tune vr_knockdown_water_climb 0;")
    rescue = run(args, "wait-for-shore", blocked + "tune vr_knockdown_water_giveup 0;" + pool +
                 "wait520;vr_ragdoll_active_list;echo SHORE_AVAILABLE;tune vr_knockdown_water_search 256;"
                 "tune vr_knockdown_search 96;tune vr_knockdown_water_climb 48;wait720;vr_ragdoll_list")
    before, _, after = rescue.partition("SHORE_AVAILABLE")
    require("1 driven now" in before and "no room to get up" in before and "gets up after" not in before and
            "up where it floats" not in rescue and "gets up after" in after and "vr_ragdoll_list: 0" in after,
            "zero timeout keeps swimming until a bank is reachable")
    timeout = run(args, "water-timeout", blocked + "tune vr_knockdown_water_giveup 1.5;" + pool +
                  "wait520;vr_ragdoll_active_list")
    due = re.search(r"get-up due after ([\d.]+) s", timeout)
    up = re.search(r"gets up after ([\d.]+) s", timeout)
    require(due and up and 1.45 <= float(up[1]) - float(due[1]) < 2.2 and
            "up where it floats" in timeout and "0 driven now" in timeout,
            "the water timeout starts at the failed get-up")
    dying = run(args, "swim-death", pool + "wait100;vr_knockdown_test 3;wait700")
    effort = re.findall(r"^ragswim .*? v ([0-9.]+)", dying, re.M)
    require(effort and float(effort[0]) > 0.9 and float(effort[-1]) < 0.2,
            "death during a swim ends full-strength strokes")

    log = run(args, "guard", "sv_random_seed 7;vr_agrunt_repl 0;" + firing +
              "developer 1;vr_knockdown_debug 1;vr_ragdoll_active_guard 1;vr_knockdown_chance 0.01;"
              "vr_knockdown_surprise 0;vr_test_spawn 0;vr_test_spawn_dist 100;impulse 241;wait60;"
              "vr_debug_ragdoll 2;vr_knockdown_test 21;wait10;vr_test_guard 1;wait200")
    before, _, after = log.partition("guards its head (staggering)")
    require("raggoal: hand" in before and "recovers from its stagger" in after and
            after.count("stagger:") >= 10 and "raggoal: hand" not in "".join(after.split("stagger:")[:10]),
            "guard owns the arms during stagger and releases them")

    # A roll below the knockdown chance commits the stagger to a fall. The reloaded
    # stagger starts without travel, so it can already be motionless on its first step.
    for elite in (0, 1):
        for chance, balance, expected in (("0.01", "1.00", "recovers from its stagger"),
                                          ("100", "0.00", "staggered and fell")):
            begin = (f"sv_random_seed 7;skill 2;vr_elite_spawn 1;tune vr_elite_spawn_chance {elite};" +
                     firing + "developer 1;vr_knockdown_debug 1;vr_knockdown_surprise 0;vr_agrunt_repl 1;"
                     f"vr_knockdown_chance {chance};vr_physics_spawn monster_army 60;wait40;"
                     "vr_knockdown_test 21;wait15;")
            for saved in (0, 1):
                reload = "save qvr_elite;wait5;load qvr_elite;" if saved else ""
                label = f"stagger-{elite}-{chance}-{saved}"
                log = run(args, label, begin + reload + "wait230")
                phases = log.split("Loading game from qvr_elite.sav")
                pace = "paced: its staggers 1.75x, its rise 1.75x"
                require(len(phases) == 1 + saved and expected in phases[-1] and
                        all((pace in phase) == bool(elite) and f"balance {balance}" in phase for phase in phases) and
                        (not saved or "stagger begun again (a loaded game)" in phases[1]),
                        f"{label} keeps pace, balance and outcome")

    # Apply the same one-handed shove just before and after the late-rise threshold. The roll
    # and initial pull-in have finished by both samples and are outside the playback clock.
    knight = ("sv_random_seed 2;" + firing + "developer 1;vr_knockdown_debug 1;vr_knockdown_surprise 0;"
              "vr_knockdown_chance 100;vr_knockdown_time_min 2;vr_knockdown_time_max 2;"
              "setpos 316 -556 56 0 180 0;vr_test_spawn_facing 1;"
              "vr_physics_spawn monster_knight 70;wait40;vr_knockdown_test 22;")
    for wait, outcome in ((280, "back down"), (294, "a balance step")):
        log = run(args, f"shove-{wait}", knight + f"wait{wait};vr_knockdown_test 29;wait80")
        require(re.search(rf"shoved rising .*?: {outcome}", log), f"shove during recovery, {outcome}")
    from rise_motion import check
    check(args, [1, 2, 3], run)

    # Separate processes give identical frame numbers and map startup for both samples.
    samples = []
    for overlap in (0, 1):
        # Seed 2 exercises both reaches with and without the mission packs mounted.
        scene = ("sv_random_seed 2;" + knockdown +
                 f"tune vr_raggoals_overlap {overlap};tune vr_raggoals_gun_plan 20;"
                 "vr_physics_spawn monster_army 70;wait40;vr_raggoals_stats reset;vr_knockdown_test 22;"
                 "wait26;vr_ragdoll_active_list;wait75;vr_ragdoll_active_list;wait100;vr_ragdoll_active_list;"
                 "vr_raggoals_stats")
        log = run(args, f"goals-{overlap}", scene)
        metrics = re.findall(r"(?:head|gun) goal \d+ frames, reached (\d+)%, blocked (\d+)%", log)
        timing = re.search(r"last (\d+) solves in us, p50 ([\d.]+) p95 ([\d.]+) p99 ([\d.]+) max ([\d.]+)", log)
        require(timing and int(timing[1]) > 0 and 0 <= float(timing[2]) <= float(timing[3])
                <= float(timing[4]) <= float(timing[5]), f"armed solve percentiles, overlap {overlap}")
        print(timing[0])
        require(len(metrics) == 2 and all(int(reach) > 0 for reach, _ in metrics)
                and "overlap drove 0" in log and "1 driven now" in log,
                f"goal ownership and active accounting, overlap {overlap}")
        samples.append(metrics)
    require(samples[0] == samples[1], "losing requests leave reach and obstruction unchanged")


if __name__ == "__main__":
    main()
