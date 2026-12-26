#!/usr/bin/env python3
"""profile_check.py <tree> [passes] [keys] [vram] [lost] [old] [cost] [--lane 63] [--forms plain,mobile]: the profiler, the memory
report and the two reports of a device that won't do, of a tree's game under the validation layer but for cost (piece C6's check). Without parts:
all but cost.

  passes  a benchmark window (vr_bench) flat and with the mock headset: every pass that r_passlist names is in gpu_phase_ms and in
          gpu_pass_ms. gpu_pass_ms (the passes, and the GPU work outside passes that has a name: mips, copies) and "between passes"
          (what has none, and the gaps) add up to gpu_span_ms: the frame from its first pass's begin to its last one's end without
          gpu_wait_ms (presentation) and gpu_idle_ms (measured queue gaps). They are at least 97% of it (on a tiler, where no time can be
          taken outside passes, that is printed, not judged). No phase is over the passes' sum
  keys    the same files have every key that the scripts read and the OpenGL reference's files had (KEYS, GPU_PHASES); needs passes
  vram    vr_vram_report's CSV has every image and buffer that the core has (vr_vk_memory list), by name, with the same bytes (a window's
          or a runtime's image has none of the core's)
  lost    vr_vk_lose: the core told that VK_ERROR_DEVICE_LOST came back from a call, with a pass open; no GPU is hung. The report has
          the call, the frame, the last passes and the open one; it is in the crash report too, and the program ends by itself
  old     -vkold: the device says that it has Vulkan 1.0 alone. The message that a player gets names the device and what it lacks
  cost    vr_profile_cost: a frame's timers in pairs. Numbers for a quiet PC only: nothing is checked

Ends with "profile_check: PASS" or what failed."""
import argparse
import csv
import json
import os
import re
import subprocess
import sys
from collections import Counter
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


def play(a, form, script, more="", ends=0, timeout=170, layer=True):
    """The console's log."""
    env, words = window_check.layer(form, a.lane) if layer else (dict(os.environ, SLOTS="6", QVR_LANE=str(a.lane)), "")
    lane_links.link(a.tree, "qbase", a.lane)
    cmd = [BASH, KIT + "/run.sh", a.tree, "-Draw", "-Clean", "-Script", script, "-ExtraArgs", (words + " " + more).strip(), "-Timeout", str(timeout - 30),
           "-Filter", "exit=|TIMEOUT|ENGINE"]
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=timeout)
    text = p.stdout + p.stderr
    with open("%s/bases/%s/qbase.lane%d/qconsole.log" % (KIT, a.tree, a.lane), encoding="utf-8", errors="replace") as f:
        log = f.read()
    check(("exit=0" in text) == (ends == 0) and "TIMEOUT" not in text, "the game ended by itself%s: %s" % (", with an error" if ends else "", " ".join(text.split())[-160:]))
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
        check("gpu_idle_ms" in j and j["gpu_idle_ms"] >= 0 and j["gpu_wait_ms"] >= 0,
              "%s: display wait %.4f ms, inter-submit idle %.4f ms" % (file, j["gpu_wait_ms"], j.get("gpu_idle_ms", -1)))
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


def vram(a, form):
    for name, more in (("flat", "-flatscreenmode -noudp"), ("mock", "")):
        log, _ = play(a, form, "map e1m1;wait60;vr_vk_memory list;vr_vram_report csv all;wait5;toggleconsole;quit", more)
        window_check.validated(log, "vram %s %s" % (name, form))
        core = Counter()
        for what, size in re.findall(r"^  (.*): (\d+) bytes$", log, re.M):
            core[(what.replace(",", ";").replace('"', ";"), round(int(size) / 1024, 1))] += 1
        wrote = re.search(r"^vr_vram_report: (\d+) objects written to (.*)$", log, re.M)
        if not check(wrote is not None, "%s: the report's CSV" % name):
            continue
        path = Path(wrote.group(2).strip())
        if not path.is_absolute():
            path = Path("%s/bases/%s/qbase.lane%d" % (KIT, a.tree, a.lane)) / path
        report, kinds = Counter(), Counter()
        with open(path, encoding="utf-8", errors="replace", newline="") as f:
            for row in csv.DictReader(f):
                report[(row["label"], float(row["kb"]))] += 1
                kinds[row["kind"]] += 1
        total = re.search(r"^vr_vk_memory: (\d+) pieces, (\d+) bytes", log, re.M)
        theirs = [k for k in core if not k[1]]  # (the window's or a runtime's: none of the core's memory; the report says what such a picture takes)
        check(all(sum(n for r, n in report.items() if r[0] == k[0]) == core[k] for k in theirs), "%s: the window's images are in it: %s" % (name, theirs))
        for k in theirs:
            del core[k]
        report = Counter({r: n for r, n in report.items() if r[0] not in [k[0] for k in theirs]})
        missing, extra = core - report, report - core
        check(sum(core.values()) >= 50 and not missing, "%s: the report has all of the core's %d images and buffers%s" % (name, sum(core.values()), ": not %s" % list(missing.items())[:6] if missing else ""))
        check(not extra, "%s: and no others: %d images, %d buffers%s" % (name, kinds["image"], kinds["buffer"], ": but %s" % list(extra.items())[:6] if extra else ""))
        print("    %s; the report's sum %.1f MB" % (total.group(0) if total else "?", sum(k[1] * n for k, n in report.items()) / 1024))


def lost(a, form):
    log, text = play(a, form, "map e1m1;wait60;vr_vk_lose \"a planted pass\";wait30;quit", "-flatscreenmode -noudp", ends=1)
    window_check.validated(log, "lost " + form)
    log = log.replace("\r", "")
    said = re.search(r'The graphics device was lost \(planted by vr_vk_lose, frame \d+\)\.\nLast:( [^\n]*;){1}\nOpen: "a planted pass"', log)
    check(said is not None, "lost: the report: " + (said.group(0)[:300].replace("\n", " / ") if said else "NOT THERE"))
    where = re.search(r"([^\s\"]*[\\/]crash[\\/][^\s\"]*)", log + text)
    print("    the crash report: %s" % (where.group(1) if where else "no path in the log"))


def old(a, form):
    log, text = play(a, form, "quit", "-flatscreenmode -noudp -vkold", ends=1)
    said = re.search(r"The graphics driver of the [^\n]* lacks: Vulkan 1\.\d \(it has 1\.0\)[^\n]*\n[^\n]*", log.replace("\r", "") + text.replace("\r", ""))
    check(said is not None, "old: the message: " + (said.group(0).replace("\n", " / ") if said else "NOT THERE"))


def cost(a, form):
    log, _ = play(a, form, "map e1m1;wait60;toggleconsole;vr_profile_cost 1000;wait5;quit", "-flatscreenmode -noudp", layer=False)  # (the layer would be what is timed)
    said = re.search(r"^vr_profile_cost: .*", log, re.M)
    check(said is not None, said.group(0) if said else "cost: no numbers")


PARTS = {"passes": passes, "keys": keys, "vram": vram, "lost": lost, "old": old, "cost": cost}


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
