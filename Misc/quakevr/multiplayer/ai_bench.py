"""Fixed-step combat benchmark on an idle private game installation. Requires registered data and AD for ad_tears.

Run with a development executable. Results are in quakevr/profile/bench under the private base.
Use different labels to keep comparisons separate. --profile adds separate tick and heap runs.
"""
import argparse
import json
from pathlib import Path
import re

from ai_regression import fixture, installation


def measure(exe, base, name, level, extra, profile):
    campaign = "vr_campaign_native ad;" if level.startswith("ad_") else ""
    setup = (f"{campaign}skill 2;vr_bench_seed 7;vr_particle_seed 7;vr_nav_cache 0;{extra};map {level};"
             "wait240;god 1;vr_test_monsters 4;wait30;vr_test_monsters 2;wait90;vr_nav_info;vr_nav_sharestats reset;")
    end = "vr_nav_sharestats;vr_nav_info;wait10"
    log = fixture(exe, base, name, setup + f"vr_bench_begin {name} 1152;wait1160;" + end,
                  "-vrmode", f"vr_bench: {name} 1152 frames", 0, timeout=480)
    folder = base / "quakevr/profile/bench"
    data = json.loads((folder / f"{name}.json").read_bytes())
    if (data["map"] != level or data["frames"] != 1152 or f"{name}.json" not in log
            or not re.search(rf"monsterstest: request 2 map {level} .* acted [1-9]", log)):
        raise RuntimeError(f"Unexpected benchmark scene in {name}")
    waits = re.findall(r"nav: jobs: .*?(\d+) deadlines waited for \(([\d.]+) ms in all, worst ([\d.]+)", log)
    if len(waits) < 2:
        raise RuntimeError(f"Missing navigation timing in {name}")
    before, after = waits[-2:]
    result = dict(name=name, alive=data["counts"]["monsters_alive"], frame_ms=data["frame"]["frame_ms"],
                  hitches=data["hitches"], server_ms=data["frame"].get("server_ms"),
                  heap_requests=data["frame"]["heap_allocs"], heap_kib=data["heap_requested_kib"],
                  waits=int(after[0]) - int(before[0]), wait_ms=round(float(after[1]) - float(before[1]), 3),
                  worst_wait_including_load_ms=float(after[2]))
    if result["server_ms"] is None:  # Older executables lack the server p95.
        p50, p99, worst = data["cpu_phase_pct_ms"]["server"]
        result["server_ms"] = dict(avg=data["cpu_phase_ms"]["server"], p50=p50, p99=p99, max=worst)
    if profile:
        # Both profilers affect timing. Start each at the same tick as the uninstrumented capture.
        commands = "vr_svtickprof start;wait280;vr_svtickprof stop;vr_svtickprof print 65 15;vr_svtickprof max 28 0;"
        fixture(exe, base, name + "-profile", setup + commands + end, "-vrmode", "svtickprof: 280 ticks", 0, timeout=480)
        heap = fixture(exe, base, name + "-heap", "vr_hull_audit 1;" + setup + "vr_alloc_sites 1152 60 1;wait1160;" + end,
                       "-vrmode", "vr_alloc_sites peak_host_frame:", 0, timeout=480)
        result["peak_sites"] = re.findall(r"^peak_site .+", heap, re.M)
        result["runtime_hulls"] = re.findall(r"^hull_audit: build .+", heap, re.M)
    (folder / f"{name}.summary.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(result), flush=True)
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("base", type=Path)
    parser.add_argument("--label", default="ai")
    parser.add_argument("--maps", nargs="+", choices=("e4m7", "ad_tears"), default=["e4m7", "ad_tears"])
    parser.add_argument("--profile", action="store_true")
    parser.add_argument("--settings", default="", help="additional console settings applied before map load")
    args = parser.parse_args()
    if not re.fullmatch(r"[a-zA-Z0-9_-]{1,32}", args.label):
        parser.error("Use a short alphanumeric label")
    with installation(args.base) as root:
        for scene in args.maps:
            measure(args.exe.resolve(strict=True), root, args.label + "_" + scene, scene, args.settings, args.profile)
