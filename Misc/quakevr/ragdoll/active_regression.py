"""Fixed-frame active ragdoll regressions. Use a test base containing id1 and quakevr.

python Misc/quakevr/ragdoll/active_regression.py --base <test base> --exe <path to ironwail>
"""
import argparse
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def run(args, name, scene, flat=False):
    commands = []
    script = ("vr_backend mock;sv_autosave 0;vr_mock_fast 2;vr_mock_eye_size 256;"
              "vr_fixed_frames 1;" + scene + ";disconnect;wait5;quit")
    for step in script.split(";"):
        repeat = re.fullmatch(r"wait(\d+)", step)
        commands.extend(["wait"] * int(repeat[1]) if repeat else [step])
    log = args.out.resolve() / (name + ".log")
    with tempfile.NamedTemporaryFile("w", dir=args.base / "id1", suffix=".cfg", delete=False) as cfg:
        cfg.write("\n".join(commands) + "\n")
    try:
        env = dict(os.environ, QVR_TEST_HIDDEN="1", QVR_NO_ERROR_DIALOG="1", QVR_TEST_BACKGROUND="1", SDL_ASSERT="abort")
        argv = [str(args.exe.resolve()), "-basedir", str(args.base.resolve()), "-game", "quakevr", "-condebug",
                "-condebugfile", str(log), "-foreignconfigs", "-window", "-width", "960", "-height", "540",
                "-noconfigwrite", "-noautoexec", "-noaddons", "-nosound", "-flatscreenmode" if flat else "-vrmode",
                "+vr_backend", "mock", "+exec", Path(cfg.name).name]
        subprocess.run(argv + ["-noudp"], cwd=args.base, env=env, check=True, timeout=180)
    finally:
        Path(cfg.name).unlink()
    output = log.read_text(errors="replace")
    if re.search(r"Unknown command|Host_Error|ENGINE CRASH|Sys_Error", output):
        raise AssertionError(log)
    return output


def require(result, description):
    if not result:
        raise AssertionError(description)
    print("PASS", description, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("agent", nargs="?", help="kit worktree and current test lane, or pass --base and --exe")
    parser.add_argument("--base", type=Path)
    parser.add_argument("--exe", type=Path)
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    if args.agent:
        sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
        import qvrtest
        from qvr_paths import exe_path
        tree = Path(qvrtest.tree(args.agent))
        args.base = Path(qvrtest.game_dir(args.agent))
        args.exe = Path(exe_path(root=str(tree)))
        args.out = args.out or tree / "scratch" / f"active-regression-{qvrtest.lane()}"
    if not args.base or not args.exe:
        parser.error("provide a kit agent or both --base and --exe")
    args.out = args.out or Path("scratch/active-regression")
    args.out.mkdir(exist_ok=True, parents=True)
    firing = "map vrfiringrange;wait30;god;notarget;"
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
