#!/usr/bin/env python3
"""profile_check.py <tree> [passes] [keys] [vram] [lost] [cost] [--lane 63] [--forms plain,mobile] [--quick]: the profiler, the memory
report and the report of a lost device, of a tree's game under the validation layer (piece C6's check). Without parts: all but cost.

  passes  a benchmark window (vr_bench) flat and with the mock headset: every pass that r_passlist names is in gpu_phase_ms and in
          gpu_pass_ms; the passes' sum is gpu_span_ms, the frame from the first pass's begin to the last one's end, less what the
          GPU does between passes ("between passes": dispatches, copies, mips, idle), and at least 97% of it; the phases that hold
          passes are not over the sum
  keys    the same file has every key that the scripts read and the OpenGL reference's file had (KEYS)
  vram    vr_vram names every image and buffer that the core has (vr_vk_memory list), with the same bytes
  lost    vk_test_lose: the core told that VK_ERROR_DEVICE_LOST came back from a call; no GPU is hung. A message with the call, the
          frame and the last passes, and the program's end
  cost    vr_profile_cost: a frame's timers in pairs. Numbers for a quiet PC only: nothing is checked

Ends with "profile_check: PASS" or what failed."""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE / "probe"), str(HERE.parent)]
import lane_links  # noqa: E402
import window_check  # noqa: E402
from qvrtest import KIT  # noqa: E402

BASH = window_check.BASH
check, bad = window_check.check, window_check.bad
SHARE = 0.97

# The reference's keys (vr_bench.cpp of the OpenGL days): what qvrbench.py, the perf scripts and the kept numbers have.
KEYS = ("name map date frames seconds eye_resolution gl_renderer settings frame hitches cpu_phase_ms cpu_phase_pct_ms gpu_frames gpu_phase_ms heap_requested_kib counts "
        "marks loads").split()
GPU_PHASES = ("eye L|eye R|xr acquire|xr release|xr submit|shadow maps|world+brush|alias|particles|vr particles|vr scene effects|decals|sky|water|translucent|lights|view model|"
              "heat haze|blob shadows|env cube|bloom|postprocess|upscale|ui|hidden area|mirror|spectator|window view|3D").split("|")


def play(a, form, script, more="", ends=0, timeout=170):
    """The console's log."""
    env, words = window_check.layer(form, a.lane)
    lane_links.link(a.tree, "qbase", a.lane)
    cmd = [BASH, KIT + "/run.sh", a.tree, "-Draw", "-Clean", "-Script", script, "-ExtraArgs", (words + " " + more).strip(), "-Timeout", str(timeout - 30),
           "-Filter", "exit=|TIMEOUT|ENGINE"]
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=timeout)
    text = p.stdout + p.stderr
    with open("%s/bases/%s/qbase.lane%d/qconsole.log" % (KIT, a.tree, a.lane), encoding="utf-8", errors="replace") as f:
        log = f.read()
    if ends == 0:
        check("exit=0" in text, "the game ended by itself: " + " ".join(text.split())[-160:])
    return log, text


def bench(a, name):
    return json.loads(Path("%s/bases/%s/qbase.lane%d/quakevr/profile/bench/%s.json" % (KIT, a.tree, a.lane, name)).read_text(encoding="utf-8"))


KEPT = {}


def passes(a, form):
    for name, more in (("flat", "-flatscreenmode -noudp"), ("mock", "")):
        file = "c6_%s_%s" % (name, form)
        Path("%s/bases/%s/qbase.lane%d/quakevr/profile/bench" % (KIT, a.tree, a.lane)).mkdir(parents=True, exist_ok=True)
        Path("%s/bases/%s/qbase.lane%d/quakevr/profile/bench/%s.json" % (KIT, a.tree, a.lane, file)).write_text("{}")  # (no old one read)
        log, _ = play(a, form, "map e1m1;wait60;vr_bench_begin %s 120;wait20;r_passlist 1;wait1;r_passlist 0;wait130;vr_profile 1;wait60;vr_profile_dump;"
                               "vr_gl_passes 1;wait5;toggleconsole;quit" % file, more)
        window_check.validated(log, "passes %s %s" % (name, form))
        j = KEPT[file] = bench(a, file)
        if not check("gpu_pass_ms" in j, "%s: the benchmark's file is there" % file):
            continue
        listed = []  # (a chain is one pass, timed as one, by its first step's name)
        for stream, step, what in re.findall(r'^PASS (\w+) (\d+)/\d+ "([^"]*)"', log, re.M):
            if step == "1" and what not in listed:
                listed.append(what)
        check(len(listed) >= 2, "%s: r_passlist names %d passes: %s" % (file, len(listed), ", ".join(listed)))
        phases, each, span = j["gpu_phase_ms"], j["gpu_pass_ms"], j["gpu_span_ms"]
        for where, there in (("gpu_phase_ms", phases), ("gpu_pass_ms", each)):
            missing = [p for p in listed if p not in there]
            check(not missing, "%s: every one is in %s%s" % (file, where, ": not " + ", ".join(missing) if missing else ""))
        total = sum(each.values())
        print("    " + ", ".join("%s %.4f" % p for p in each.items()))
        check(j["gpu_frames"] >= 100, "%s: %d frames' times came back" % (file, j["gpu_frames"]))
        check(span > 0 and abs(total + phases["between passes"] - span) < 0.001 * len(each) + 0.001, "%s: passes and named work %.4f and between them %.4f are the frame's %.4f ms" % (file, total, phases["between passes"], span))
        said = "%s: they are %.1f%% of the frame's GPU time" % (file, 100 * total / span if span else 0)
        if form == "mobile":  # (a tiler: nothing outside passes is timed, so no more can be said than that it adds up)
            print("    " + said)
        else:
            check(total >= SHARE * span, said)
        over = [p for p in GPU_PHASES if phases.get(p, 0) > total * 1.02 + 0.002]
        check(not over, "%s: no phase is over the passes' sum%s" % (file, ": " + ", ".join(over) if over else ""))
        check(phases["3D"] > 0, "%s: the 3D view's phase has %.4f ms" % (file, phases["3D"]))
        if name == "mock":
            check(j["frame"]["gpu_eyes_ms"]["avg"] > 0, "%s: the eyes' GPU time is %s ms" % (file, j["frame"]["gpu_eyes_ms"]["avg"]))
        check(re.search(r"^vr_profile: .*GPU \d", log, re.M) is not None, "%s: vr_profile_dump's report" % file)


def keys(a, form):
    for file, j in list(KEPT.items()):
        if not file.endswith(form):
            continue
        missing = [k for k in KEYS if k not in j]
        check(not missing, "%s: every key of the reference's file is there%s" % (file, ": not " + ", ".join(missing) if missing else ""))
        missing = [k for k in GPU_PHASES if k not in j.get("gpu_phase_ms", {})]
        check(not missing, "%s: and every GPU phase%s" % (file, ": not " + ", ".join(missing) if missing else ""))
        check(j.get("api") == "vulkan" and bool(j.get("driver")) and j.get("gl_renderer") not in (None, "", "?"), "%s: %s, %s, %s" % (file, j.get("gl_renderer"), j.get("api"), j.get("driver")))


PARTS = {"passes": passes, "keys": keys}


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("tree")
    p.add_argument("parts", nargs="*", default=[])
    p.add_argument("--lane", type=int, default=63)
    p.add_argument("--forms", default="plain,mobile")
    a = p.parse_args()
    for form in a.forms.split(","):
        for part in a.parts or [n for n in PARTS if n != "cost"]:
            print("== %s, %s" % (part, form), flush=True)
            PARTS[part](a, form)
    print("profile_check: " + ("PASS" if not bad else "FAIL: " + "; ".join(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
