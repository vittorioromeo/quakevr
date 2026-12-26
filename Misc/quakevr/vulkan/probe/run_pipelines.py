#!/usr/bin/env python3
"""run_pipelines.py -- a whole set of the game's shader programs through probe_pipelines, in runs of under a minute.

  python run_pipelines.py --on windows,quest,linux --set quest3               every program once, nothing cached
  python run_pipelines.py --on quest --set quest3 --cache cold,warm           into a cache file, then again from that file
  python run_pipelines.py --on windows --set pc --threads 1,4,8 --validation  other thread counts; under the layer (no times)
  python run_pipelines.py --on windows --set pc --salt 7,7                    twice the same bytes: the driver's own cache
  python run_pipelines.py --on quest --serial 2G0Y... --set quest3 --device11 which headset; as a Vulkan 1.1 device

A run that doesn't come to the set's end is followed by another from the program where it stopped; after a crash or a
hang from the program behind the one that was being made, which is listed as crashed. Several threads: whichever of
the unfinished programs it was, they are tried again one by one. pipelines_pack.py makes the sets, build_probe.py the program.
Prints a summary a pass; everything is in scratch/probe/results/pipelines/, the summaries with every pipeline's time in
scratch/probe/results/pipelines_sets/<platform>_<set>_<pass>_<time>.json.
"""
import argparse
import datetime
import itertools
import json
import statistics
import sys
import time

import build_probe
import run_probe
from build_probe import OUT, wsl_path

LIMIT = 45  # seconds after which a run starts no more pipelines


class Quest(run_probe.Quest):
    """The headset, its CPU's state in the host lines too: compiling is the CPU's work, and its clock moves."""

    def state(self):
        _, text = run_probe.adb("shell", "cat /proc/self/cpuset; grep Cpus_allowed_list /proc/self/status; "
                                         "cat /sys/devices/system/cpu/cpufreq/policy*/scaling_cur_freq; "
                                         "cat /sys/devices/system/cpu/cpufreq/policy*/cpuinfo_max_freq")
        return {**super().state(), "cpu": " ".join(text.split())}


def run_once(platform, program, arguments, extra):
    """One run of the program: its lines, its exit code."""
    folder = OUT / "results" / "pipelines" / f"{platform.name}_{datetime.datetime.now():%Y%m%d_%H%M%S}_{arguments.counter}"
    arguments.counter += 1
    folder.mkdir(parents=True)
    before = run_probe.host_line("before", platform.state())
    code = platform.run(program, folder, extra)
    after = run_probe.host_line("after", {**platform.state(), "exit_code": code})
    results = folder / "results.jsonl"
    middle = results.read_text(encoding="utf-8", errors="replace").strip() if results.is_file() else ""
    results.write_text("\n".join(part for part in (before, middle, after) if part) + "\n", encoding="utf-8", newline="\n")
    return run_probe.read_lines(results), code


def cache_path(platform, name):
    """Where a cache file lies, as the program sees it."""
    if platform.name == "quest":
        return name  # (in its own folder on the headset, where it stays)
    folder = OUT / "results" / "pipelines_sets"
    return wsl_path(folder / name) if platform.name == "linux" else str(folder / name)


def whole_set(platform, program, arguments, which, threads, cache, salt):
    """All programs of a set, in as many runs as it takes."""
    made, crashed, said = {}, [], []
    todo, total, wall, modules, start = [(0, 0)], None, 0.0, 0.0, time.time()
    caches = f"cache_{which}_{arguments.stamp}_{arguments.counter}"
    writes = 0
    if cache == "warm":  # (the bytes that the cache was made from: a cache knows a module by its bytes)
        file, salt = arguments.cache_file[platform.name, which]
    elif salt is None:
        salt = int(start) & 0xFFFFFF
    sizes = {}
    while todo:
        first, count = todo.pop(0)
        extra = ["--only=make", f"--set={which}", f"--threads={1 if count == 1 else threads}", f"--first={first}", f"--count={count}",
                 f"--seconds={LIMIT}", f"--salt={salt}", *arguments.extra]
        if cache == "cold":
            extra += [f"--cache-in={cache_path(platform, f'{caches}_{writes - 1}.bin')}"] if writes else []
            extra += [f"--cache-out={cache_path(platform, f'{caches}_{writes}.bin')}"]
        elif cache == "warm":
            extra += [f"--cache-in={cache_path(platform, file)}"]
        lines, code = run_once(platform, program, arguments, extra)
        for line in lines:
            if line["kind"] == "pipeline":
                made[line["index"]] = line
            elif line["kind"] in ("validation", "broken line"):
                said.append(line)
            elif line["kind"] == "value" and line["name"] in ("cache read", "cache written"):
                sizes[line["name"]] = {"bytes": line["value"], "ms": line["ms"]}
        ends = [line for line in lines if line["kind"] == "end"]
        whole = next((line for line in lines if line["kind"] == "value" and line["name"] == "all of them"), None)
        said_set = next((line for line in lines if line["kind"] == "value" and line["name"] == "set"), None)
        if said_set is None:
            raise RuntimeError(f"the program didn't start: exit code {code}, {ends or lines[-3:]}")
        total = said_set["in_set"]
        if whole is not None:
            wall += whole["value"]
            modules += whole["modules_ms"]
            writes += cache == "cold"
            if count != 1 and whole["next"] < total:
                todo.insert(0, (whole["next"], 0))
            continue
        # Broken off: the programs that were begun and not finished.
        begun = [line["index"] for line in lines if line["kind"] == "making"]
        open_ = [index for index in begun if index not in made]
        why = ends[-1].get("broken_off", "?") if ends else ("hung" if code == 124 else f"exit code {code}, no end line")
        if len(open_) == 1:
            crashed.append({"index": open_[0], "name": next(line["name"] for line in lines if line["kind"] == "making" and line["index"] == open_[0]),
                            "why": why})
        elif not open_:
            raise RuntimeError(f"broke off outside of a pipeline: {why}")
        else:
            todo = [(index, 1) for index in open_] + todo
        if count != 1:
            behind = max(begun) + 1
            if behind < total:
                todo.append((behind, 0))
        # (What the broken run had put into its cache is lost: those programs aren't made again.)
    if cache == "cold":
        arguments.cache_file[platform.name, which] = f"{caches}_{writes - 1}.bin", salt
    times = sorted(made.values(), key=lambda line: -line["ms"])
    refused = [line for line in made.values() if line["result"] != "VK_SUCCESS"]
    result = {"platform": platform.name, "set": which, "threads": threads, "cache": cache, "salt": salt, "programs": total,
              "made": len(made) - len(refused), "refused": refused, "crashed": crashed, "wall_ms": wall, "modules_ms": modules,
              "sum_ms": sum(line["ms"] for line in times), "median_ms": statistics.median(line["ms"] for line in times),
              "hits": sum(line["hit"] for line in times), "files": sizes, "validation": said, "layer_errors": sum(line.get("severity") == "error" for line in said), "elapsed_s": time.time() - start,
              "pipelines": sorted(made.values(), key=lambda line: line["index"])}
    name = "_".join(str(x) for x in (platform.name, which, f"t{threads}", cache, datetime.datetime.now().strftime("%H%M%S")))
    (OUT / "results" / "pipelines_sets").mkdir(parents=True, exist_ok=True)
    (OUT / "results" / "pipelines_sets" / f"{name}.json").write_text(json.dumps(result, indent=1), encoding="utf-8")
    show(result, times)
    return not refused and not crashed and len(made) == total and not result["layer_errors"]


def show(result, times):
    print(f"{result['platform']} {result['set']}, {result['threads']} threads, cache {result['cache']}, salt {result['salt']}: "
          f"{result['made']} of {result['programs']} made, {len(result['refused'])} refused, {len(result['crashed'])} crashed; "
          f"wall {result['wall_ms'] / 1000:.2f} s, sum {result['sum_ms'] / 1000:.2f} s, median {result['median_ms']:.3f} ms, "
          f"{result['hits']} from the cache, modules {result['modules_ms']:.0f} ms, files {result['files']}, {result['layer_errors']} errors of the layer")
    drawn = [line for line in times if line["drawn"]]
    print(f"  the {len(drawn)} that the game drew with: sum {sum(line['ms'] for line in drawn) / 1000:.2f} s")
    for line in times[:10]:
        print(f"  {line['ms']:10.2f} ms  {line['index']:3} {'x2 ' if line['views'] == 2 else ''}{line['name'][:150]}")
    for line in result["refused"]:
        print(f"  REFUSED {line['index']} {line['name'][:150]}: {line['result']}")
    for line in result["crashed"]:
        print(f"  CRASHED {line['index']} {line['name'][:150]}: {line['why']}")
    for line in {line.get("name", line["kind"]): line for line in result["validation"]}.values():
        print(f"  LAYER {line.get('severity')}: {line.get('name')}: {line.get('text', '')[:400]}")
    sys.stdout.flush()


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--on", default="windows")
    parser.add_argument("--set", default="quest3", help="quest3, pc, quest3_opt, pc_opt; pipelines_pack.py --packs: quest_pack, pc_pack: comma separated")
    parser.add_argument("--threads", default="1")
    parser.add_argument("--cache", default="none", help="none, cold (writes a cache file), warm (reads what cold wrote): comma separated, in this order")
    parser.add_argument("--salt", default="", help="comma separated: a pass each (default: one, with bytes that no driver has seen)")
    parser.add_argument("--validation", action="store_true", help="Windows under the layer")
    parser.add_argument("--validate-all", action="store_true", help="the layer on the headset and on Linux too")
    parser.add_argument("--device11", action="store_true", help="instance and device asked for as Vulkan 1.1")
    parser.add_argument("--serial", help="which headset (adb devices); default: ANDROID_SERIAL, else the only one connected")
    parser.add_argument("--holder", default="vkprobe-pipelines", help="the name on the headset's lock")
    parser.add_argument("--wait", type=int, default=20)
    parser.add_argument("extra", nargs="*", help="after --: the probe's own")
    arguments = parser.parse_args()
    arguments.timeout, arguments.gpu_assisted, arguments.no_shader_accesses = 110, False, False
    arguments.extra += ["--device11"] if arguments.device11 else []
    arguments.counter, arguments.cache_file, arguments.stamp = 0, {}, datetime.datetime.now().strftime("%H%M%S")
    (OUT / "results" / "pipelines_sets").mkdir(parents=True, exist_ok=True)
    kinds = {kind.name: kind for kind in (run_probe.Windows, Quest, run_probe.Linux)}
    good = True
    for name in arguments.on.split(","):
        program = build_probe.program_of(name, "pipelines")
        passes = itertools.product(arguments.set.split(","), [int(s) for s in arguments.salt.split(",") if s] or [None],
                                   [int(t) for t in arguments.threads.split(",")], arguments.cache.split(","))
        try:
            for which, salt, threads, cache in passes:
                with kinds[name](arguments) as platform:  # (the headset is given back after each pass)
                    good = whole_set(platform, program, arguments, which, threads, cache, salt) and good
        except RuntimeError as error:
            print(f"{name}: {error}")
            good = False
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main())
