"""Benchmark simultaneous armed ragdolls on a private game installation.

Each scene starts its own process. Frame rate sets the mock headset's simulation
step. Wall time is uncapped and has no compositor. --allocations runs separate
instrumented scenes after timing, with call sites when debug symbols are present.
"""
import argparse
import json
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from fixed_scene import require, run, settings


def start(hz, cap=24):
    return (f"vr_mock_fast 1;vr_fixed_frames_rate {hz};vr_mock_eye_size 1024;vr_mock_refresh {hz};"
            f"sv_random_seed 7;vr_ragdoll_active_seed 7;vr_ragdoll_max {cap};tune vr_ragdoll_per_frame 16;"
            "vr_knockdown_time_min 45;vr_knockdown_time_max 45;vr_knockdown_chance 100;vr_knockdown_surprise 0;"
            "map vrfiringrange;wait45;god;notarget;vr_test_spawn_facing 1;setpos 316 -556 56 0 180 0;wait5;"
            "vr_knockdown_test 20;wait20;tune vr_ragdoll_active_stagger_settle_time 30;")


def soldiers(count):
    # The explicit yaw uses identical spawn positions in the headset and on the desktop.
    return "".join(f"vr_physics_spawn monster_army {90 + 84 * (i // 4)} {(-1, 1, -3, 3)[i % 4] * 34} 0 180 yaw;"
                   "wait2;" for i in range(count)) + "wait80;"


def shove(count):
    # Use the actual two-handed shove. An ordinary knockdown mostly produces passive bodies.
    return "vr_knockdown_test 22;wait2;" * count + "wait6;"


def measure(args, hz, count):
    name = f"armed_{count}_{hz}"
    # 1.5 s covers the initial stagger and fall. A longer window admits natural recoveries.
    frames = hz * 3 // 2
    script = (start(hz) + soldiers(count) + shove(count) +
              f"vr_raggoals_stats reset;vr_ragdoll_active_list;vr_bench_begin {name} {frames};"
              f"wait{frames};vr_ragdoll_active_list;vr_raggoals_stats;wait6")
    data, drive = benchmark(args, name, script, frames)
    require(int(drive[0][0]) == int(drive[1][0]) == count
            and int(drive[1][2]) == frames and int(drive[1][3]) == frames * count,
            f"{name} drove all actors for the whole window, got {drive}")
    print(f"{name} frame p99 {data['frame']['frame_ms']['p99']:.3f} ms, "
          f"drive average {data['drive_ms']:.3f} ms, planner p99 {data['solve_us']['p99']} us", flush=True)


def pileup(args, hz, pitch, push):
    """Only shove the front line. Their bodies should activate soldiers further back."""
    name = f"pileup_{pitch}_{hz}"
    frames = hz * 3 // 2
    shoves = 3
    group = "".join(f"vr_physics_spawn monster_army {68 + pitch * row} {side} 0 180 yaw;wait2;"
                    for row in range(6) for side in (-38, 0, 38))
    script = (start(hz) + group + f"wait60;vr_knockdown_push {push};"
              "vr_raggoals_stats reset;vr_ragdoll_active_list;"
              f"vr_bench_begin {name} {frames};" + "vr_knockdown_test 22;wait1;" * shoves +
              f"wait{frames - shoves};vr_ragdoll_active_list;vr_raggoals_stats;wait6")
    data, drive = benchmark(args, name, script, frames)
    # A stagger can settle before the final sample. Count the whole interval. Even
    # if all three stayed down throughout, they could contribute only 3 * frames.
    active = int(drive[1][3])
    require(int(drive[0][0]) == 0 and int(drive[1][2]) == frames and active > shoves * frames,
            f"{name} activated more soldiers than were shoved, got {drive}")
    print(f"{name} {shoves} shoves, {active / frames:.1f} active on average, {active} ragdoll-frames, "
          f"server p99 {data['frame']['server_ms']['p99']:.3f} ms, "
          f"frame p99 {data['frame']['frame_ms']['p99']:.3f} ms", flush=True)


def benchmark(args, name, script, frames):
    log = run(args, name, script)
    drive = re.findall(r"vr_ragdoll_active_list: (\d+) driven now .*?the drive: ([\d.]+) ms a frame over "
                       r"(\d+) frames \((\d+) ragdoll-frames", log, re.S)
    require(len(drive) == 2, f"{name} has drive statistics before and after the benchmark")
    timing = re.search(r"last (\d+) solves in us, p50 ([\d.]+) p95 ([\d.]+) p99 ([\d.]+) max ([\d.]+)", log)
    require(timing and int(timing[1]) > 0, f"{name} armed planner ran")
    data = json.loads((args.base / "quakevr/profile/bench" / (name + ".json")).read_bytes())
    require(f"vr_bench: {name} {frames} frames" in log and data["frames"] == frames
            and data["map"] == "vrfiringrange" and data["eye_resolution"] == [1024, 1024],
            f"{name} frame count, map and eye size")
    data["drive_ms"] = float(drive[1][1])
    data["solve_us"] = dict(zip(("n", "p50", "p95", "p99", "max"), map(float, timing.groups())))
    (args.out / (name + ".json")).write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    return data, drive


def allocations(args):
    # Allow the server to consume each queued kill before sending the next one.
    soldiers16 = start(90) + soldiers(16)
    kills = "vr_test_kill 1;wait2;" * 16
    grips = ("sv_random_seed 7;vr_fixed_frames_rate 90;vr_mock_refresh 90;vr_mock_eye_size 1024;"
             "map vrtesthall;wait60;setpos -300 0 24 0 0 0;wait5;noclip 0;wait10;god;notarget;"
             "vr_foegrab_debug 1;vr_debug_ragdoll 1;vr_foegrab_leniency 8;tune vr_foegrab_raggrab_free 30;"
             "vr_agrunt_repl 0;vr_foegrab_rip 0;vr_test_spawn 0;vr_test_spawn_dist 36;impulse 241;wait50;"
             "vr_mock_hand off -0.09 0.78 -1.15 0 0 0;wait22;")
    regrip = ("vr_mock_hand_to main ragdoll upperarm_l 0;wait4;+grabmain;wait8;vr_ragdoll_list;"
              "-grabmain;wait6;")
    rise = ("sv_random_seed 2;vr_fixed_frames_rate 90;vr_mock_refresh 90;vr_mock_eye_size 1024;"
            "map vrfiringrange;wait30;god;notarget;developer 1;vr_knockdown_debug 1;vr_knockdown_surprise 0;"
            "vr_knockdown_chance 100;vr_knockdown_time_min 2;vr_knockdown_time_max 2;"
            "setpos 316 -556 56 0 180 0;vr_test_spawn_facing 1;"
            "vr_physics_spawn monster_knight 70;wait40;vr_knockdown_test 22;wait120;")
    cases = {
        "driven": (soldiers16, shove(16)),
        "deaths": (soldiers16, kills),
        "recycle": (start(90, 2) + soldiers(16), kills),
        "limbs": (start(90) + soldiers(1) + "vr_limbs_max 64;", "vr_limb_test 11;"),
        "grips": (grips, "+graboff;wait15;" + regrip * 8 + "-graboff;wait6;"),
        "recovery": (rise, ""),
    }
    for label, (before, action) in cases.items():
        frames = 360 if label == "recovery" else 180
        scene = (before + f"developer 1;vr_alloc_sites {frames} 25 1;" + action +
                 f"wait{frames + 10};vr_ragdoll_active_list;vr_ragdoll_list;wait5")
        log = run(args, "alloc_" + label, scene)
        summary = re.search(r"vr_alloc_sites requests: (\d+) bytes; peak (\d+) requests, (\d+) bytes", log)
        require(summary and f"heap events in {frames} frames" in log, f"allocation report for {label}")
        print(f"{label} {summary[0]}", flush=True)
        if label == "limbs":
            require("limbtest: 11 threw 128 limbs, Most Limbs 64: 64 lie about" in log, "limb pool filled twice")
        elif label == "grips":
            require(log.count("held by client 1's main hand:") == log.count("held by client 1's off hand:") == 8
                    and "limb grab over (let go)" in log, "eight joins and releases during one continuous restraint")
        elif label == "driven":
            require("vr_ragdoll_active_list: 16 driven now" in log, "all actors still driven")
        elif label == "recovery":
            traced = log.partition("vr_alloc_sites: tracing")[2].partition("heap events in")[0]
            require("rises through frames" in traced and "risen from its" in traced and
                    "vr_ragdoll_active_list: 0 driven now" in log, "knight got back to its feet")
        else:
            expected = 2 if label == "recycle" else 16
            require(log.count("test kill: monster_army") == 16 and
                    f"vr_ragdoll_list: {expected} ragdolls" in log, f"{label} kept {expected} bodies")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--hz", nargs="+", type=int, choices=[90, 120], default=[90, 120])
    parser.add_argument("--actors", nargs="+", type=int, choices=[1, 4, 8, 16], default=[1, 4, 8, 16])
    parser.add_argument("--allocations", action="store_true")
    parser.add_argument("--pileup", action="store_true", help="also measure knockdown chains in two formations")
    args = settings("active-bench", parser)
    for hz in args.hz:
        for count in args.actors:
            measure(args, hz, count)
        if args.pileup:
            pileup(args, hz, 40, 1.3)
            pileup(args, hz, 36, 3)
    if args.allocations:
        allocations(args)


if __name__ == "__main__":
    main()
