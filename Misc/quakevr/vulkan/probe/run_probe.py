#!/usr/bin/env python3
"""run_probe.py -- builds and runs a Vulkan probe (probe_base.hpp says what they are).

  python run_probe.py hello                               Windows, under the validation layer (core and synchronisation)
  python run_probe.py hello --no-validation               Windows alone: for times
  python run_probe.py hello --on windows,quest,linux      on each in turn; the layer on Windows alone
  python run_probe.py hello --on quest,linux --validate-all   the layer there too: for right or wrong, not for times
  python run_probe.py hello --gpu-assisted                the layer's GPU-assisted checks too (slow; bindless indices)
  python run_probe.py hello --repeat 3                    three runs of the program, to see the spread between runs
  python run_probe.py hello --device11                    instance and device asked for as Vulkan 1.1 (probe_base.hpp)
  python run_probe.py hello --on quest --serial 2G0Y...   which headset, by adb's serial number
  python run_probe.py hello -- --only=times --repeats=200 what follows -- goes to the probe

Prints the checks that failed, the values, the times and the layer's messages (--json: every result line as it came).
Everything of a run is in scratch/probe/results/<probe>/<platform>_<date>_<time>/ (with --device11 <platform>11_...;
compare_runs.py compares two of them): results.jsonl (the probe's lines,
between two lines of kind "host" with the machine's state before and after), notes.txt (standard error), pictures.
Exit code: 0 when every run ended with "ok": true or was skipped because the device lacks a feature; 1 otherwise. A run
without an "end" line broke off: that is a failure whatever else it printed.

  windows  the layer comes from the SDK's folder by environment variables of the run alone; layers of other programs
           (overlays, recorders) are switched off, with or without validation
  quest    the headset that --serial names, else the environment's ANDROID_SERIAL, else the only one that is connected: of two
           none is ever taken by chance. Takes the headset's lock (qvr-kit/scratch/quest_lock.sh; --wait: how long to wait while another worker has it),
           pushes the program to /data/local/tmp/qvrprobe/<probe>, runs it there with adb shell, pulls the results, gives
           the lock back. No app is installed, started or stopped, no setting changed. The GPU's clock moves by itself and
           depends on whether the headset is awake: both are in the "host" lines, the clock during a measurement in "clock".
           --validate-all: Khronos' layer for Android (QVR_ANDROID_LAYER) is pushed beside the probes, and the program itself
           puts it before the driver (probe_base.cpp, HeadsetLayer): no property, no setting of the headset
  linux    in WSL, on lavapipe (a CPU implementation: right or wrong counts, times say nothing about a GPU);
           --validate-all: the distribution's own layer
"""
import argparse
import datetime
import json
import os
import re
import shlex
import subprocess
import sys
import time
from pathlib import Path

import build_probe
from build_probe import OUT, SDK, WSL, wsl_path

ADB = os.environ.get("QVR_ADB", "F:/QuakeVRDev/android-sdk/platform-tools/adb.exe")
QUEST_LOCK = os.environ.get("QVR_QUEST_LOCK", "C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh")
QUEST_FOLDER = "/data/local/tmp/qvrprobe"
QUEST_LAYER = Path(os.environ.get("QVR_ANDROID_LAYER", "F:/QuakeVRDev/vulkan-validation-android/1.4.370.0/"
                                  "android-binaries-1.4.370.0/arm64-v8a/libVkLayer_khronos_validation.so"))
NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)


def call(command, timeout=60, **more):
    """Runs a tool; (exit code, its output)."""
    try:
        done = subprocess.run([str(c) for c in command], capture_output=True, text=True, encoding="utf-8", errors="replace",
                              timeout=timeout, stdin=subprocess.DEVNULL, creationflags=NO_WINDOW, **more)
    except subprocess.TimeoutExpired:
        return 124, f"no answer in {timeout} s"
    return done.returncode, (done.stdout + done.stderr).strip()


class Headset:
    """The one that this run is for, by its serial number; none until choose()."""
    serial = None

    @classmethod
    def choose(cls, named=None):
        code, text = call([ADB, "devices"])
        there = re.findall(r"^(\S+)\t(\S+)$", text, re.M)
        wanted = named or os.environ.get("ANDROID_SERIAL")
        if not wanted and len(there) == 1:
            wanted = there[0][0]
        if not wanted:
            raise RuntimeError(f"{len(there)} devices on adb ({', '.join(serial for serial, _ in there) or 'none'}): name one with --serial")
        if (wanted, "device") not in there:
            raise RuntimeError(f"{wanted} isn't on adb: {', '.join(f'{serial} is {state}' for serial, state in there) or 'nothing is'}")
        cls.serial = wanted
        return wanted


def adb(*arguments, timeout=60):
    if Headset.serial is None:
        raise RuntimeError("no headset chosen: Headset.choose() comes first")
    return call([ADB, "-s", Headset.serial, *arguments], timeout)


def host_line(when, facts):
    return json.dumps({"kind": "host", "when": when, "time": datetime.datetime.now().isoformat(timespec="seconds"), **facts})


class Windows:
    name = "windows"

    def __init__(self, arguments):
        self.arguments = arguments

    def __enter__(self):
        return self

    def __exit__(self, *_):
        pass

    def state(self):
        facts = {"validation_asked": self.arguments.validation}
        code, text = call(["nvidia-smi", "--query-gpu=clocks.gr,utilization.gpu,temperature.gpu,pstate", "--format=csv,noheader,nounits"], 15)
        if code == 0 and text:
            facts["gpu_mhz_busy_celsius_pstate"] = text.splitlines()[0]
        return facts

    def layer(self):
        """The layer's switches, on every platform."""
        switches = {"VK_INSTANCE_LAYERS": "VK_LAYER_KHRONOS_validation",
                    "VK_LAYER_VALIDATE_SYNC": "1",
                    # Off by default in the layer: without it a missing barrier between two shaders is never reported (probe_hello).
                    "VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC": "0" if self.arguments.no_shader_accesses else "1",
                    "VK_LAYER_REPORT_FLAGS": "error,warn",
                    "QVR_PROBE_VALIDATED": "1"}  # (the probe refuses to run when the layer isn't there after all)
        if self.arguments.gpu_assisted:
            switches["VK_LAYER_GPUAV_ENABLE"] = "1"
        return switches

    def environment(self):
        clean = {k: v for k, v in os.environ.items() if not k.startswith(("VK_", "QVR_PROBE_"))}
        clean["VK_LOADER_LAYERS_DISABLE"] = "~implicit~"
        if self.arguments.validation:
            clean.update(self.layer(), VK_ADD_LAYER_PATH=str((SDK / "Bin").resolve()))
        return clean

    def run(self, program, folder, extra):
        command = [str(program), f"--json={folder / 'results.jsonl'}", f"--out={folder}", *extra]
        with open(folder / "notes.txt", "w", encoding="utf-8") as notes:
            try:
                return subprocess.run(command, stdout=subprocess.DEVNULL, stderr=notes, env=self.environment(), cwd=folder,
                                      timeout=self.arguments.timeout, stdin=subprocess.DEVNULL, creationflags=NO_WINDOW).returncode
            except subprocess.TimeoutExpired:  # (run() has ended the program)
                return 124


class Linux(Windows):
    name = "linux"

    def state(self):
        return {"driver": "lavapipe", "threads": 8, "validation_asked": self.arguments.validate_all}

    def run(self, program, folder, extra):
        switches = [f"{name}={text}" for name, text in self.layer().items()] if self.arguments.validate_all else []
        # A submission for each variant of a measure(): with several of probe_passes' in one, lavapipe 26.2.5 crashes.
        extra = [*extra, *(["--alone"] if "--alone" not in extra else [])]
        command = ["wsl", "-d", WSL, "--cd", wsl_path(folder), "--", "env", "VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json",
                   "LP_NUM_THREADS=8", *switches, "timeout", str(self.arguments.timeout), wsl_path(program), "--json=results.jsonl",
                   "--out=.", *extra]
        code, text = call(command, self.arguments.timeout + 30)
        (folder / "notes.txt").write_text(text, encoding="utf-8")
        return code


class Quest(Windows):
    name = "quest"

    def lock(self, *words):
        # (the script's adb takes the headset from the environment)
        return call(["C:/Program Files/Git/bin/bash.exe", QUEST_LOCK, *words], 90, env={**os.environ, "ANDROID_SERIAL": Headset.serial})

    def __enter__(self):
        Headset.choose(self.arguments.serial)
        until = time.time() + self.arguments.wait * 60
        while True:
            code, text = self.lock("acquire", self.arguments.holder, "10")
            if code == 0:
                return self
            if code != 1 or time.time() > until:  # (2: somebody wears it, or it isn't connected: no use waiting)
                raise RuntimeError(text)
            time.sleep(20)

    def __exit__(self, *_):
        code, text = self.lock("release", self.arguments.holder)
        if code != 0:
            print(f"!! the headset's lock was not given back: {text}")

    def state(self):
        code, text = adb("shell", "dumpsys power 2>/dev/null | grep -m1 mWakefulness=; "
                                  "for f in clock_mhz gpu_busy_percentage temp; do cat /sys/class/kgsl/kgsl-3d0/$f; done; "
                                  "dumpsys battery 2>/dev/null | grep -m1 level; "
                                  "dumpsys thermalservice 2>/dev/null | grep -m1 'Thermal Status'; "
                                  "dumpsys activity activities 2>/dev/null | grep -m1 -i resumedactivity")
        lines = [line.strip() for line in text.splitlines()]
        if code != 0 or len(lines) < 6:
            return {"state": text}
        front = re.search(r"u\d+ ([^/ ]+)/", lines[-1])
        return {"serial": Headset.serial, "power": lines[0].split("=")[-1], "gpu_mhz": lines[1], "gpu_busy": lines[2], "gpu_temp": lines[3],
                "battery": lines[4], "thermal": lines[5], "front": front.group(1) if front else lines[-1]}

    def well(self):
        """RuntimeError: its system doesn't answer. A GPU that hangs leaves adb alive and dumpsys dumb, and a probe started then
        can't even be killed (the Quest Pro, 2026-12-26: only a restart helps)."""
        state = self.state()
        if "power" not in state:
            raise RuntimeError(f"the headset is on adb, but its system doesn't answer: not started ({state['state'][:200]!r})")

    def run(self, program, folder, extra):
        self.well()
        there = f"{QUEST_FOLDER}/{program.name.removeprefix('probe_')}"
        for step in (("shell", f"mkdir -p {there}"), ("push", "--sync", str(program), f"{there}/{program.name}"),
                     ("push", "--sync", str(program.parent / "shaders"), there), ("shell", f"chmod 755 {there}/{program.name}")):
            code, text = adb(*step, timeout=120)
            if code != 0:
                raise RuntimeError(f"adb {' '.join(step)}: {text}")
        words = " ".join(shlex.quote(word) for word in [f"./{program.name}", "--json=results.jsonl", "--out=.", *extra])
        if self.arguments.validate_all:
            for step in (("shell", f"mkdir -p {QUEST_FOLDER}/layer"), ("push", "--sync", str(QUEST_LAYER), f"{QUEST_FOLDER}/layer/")):
                code, text = adb(*step, timeout=120)
                if code != 0:
                    raise RuntimeError(f"adb {' '.join(step)}: {text}")
            switches = {**self.layer(), "QVR_PROBE_LAYER": f"{QUEST_FOLDER}/layer/{QUEST_LAYER.name}"}
            words = " ".join(["env", *(f"{name}={shlex.quote(text)}" for name, text in switches.items()), words])
        # (`timeout` on the device: a run that hangs ends there too)
        result, text = adb("shell", f"cd {there} && echo > results.jsonl && timeout {self.arguments.timeout} {words}",
                           timeout=self.arguments.timeout + 30)
        (folder / "notes.txt").write_text(text, encoding="utf-8")
        code, text = adb("pull", f"{there}/results.jsonl", str(folder / "results.jsonl"))
        if code != 0:
            raise RuntimeError(f"adb pull: {text}")
        for line in read_lines(folder / "results.jsonl"):
            if line["kind"] == "picture":
                adb("pull", f"{there}/{line['file']}", str(folder / line["file"]))
        return result


def read_lines(path):
    lines = []
    if path.is_file():
        for text in path.read_text(encoding="utf-8", errors="replace").splitlines():
            if text.strip():
                try:
                    lines.append(json.loads(text))
                except ValueError:
                    lines.append({"kind": "broken line", "text": text})
    return lines


def number(value):
    return f"{value:.4g}" if isinstance(value, float) else str(value)


def show(lines):
    """The result lines for people."""
    faults = 0
    checks = 0
    for line in lines:
        kind = line["kind"]
        if kind == "device" and "driver" in line:
            driver = " ".join(line["driver"].split())[:70]  # (Adreno's is a paragraph)
            print(f"  {line['device']}, Vulkan {line['api']}{', asked for as 1.1' if line.get('device11') else ''}, {driver}, validation {'on' if line['validated'] else 'off'}")
            if line.get("plain_functions"):
                print(f"  newer functions that are there only without a suffix: {', '.join(line['plain_functions'])}")
        elif kind == "check":
            checks += 1
            if not line["ok"]:
                print(f"  FAILED {line['name']}: {line['detail']}")
        elif kind == "fault":
            faults += 1
            if not line["reported"]:
                print(f"  NOT NOTICED {line['name']}: {line['detail']}")
        elif kind == "value":
            rest = ", ".join(f"{k} {number(v)}" for k, v in line.items() if k not in ("kind", "probe", "name", "value", "unit"))
            print(f"  {line['name']}: {number(line['value'])} {line.get('unit', '')}" + (f" ({rest})" if rest else ""))
        elif kind == "time":
            key = "gpu_us" if "gpu_us" in line else "cpu_us"
            print(f"  {line['what']}, {line['variant']}: {number(line[key])} us ({number(line[key + '_p10'])} to {number(line[key + '_p90'])}),"
                  f" x{line['ratio']:.3f} ({line['ratio_p10']:.3f} to {line['ratio_p90']:.3f}) of {line['against']}, {line['rounds']} rounds"
                  + (", UNDER VALIDATION" if line["validated"] else ""))
        elif kind == "clock":
            mhz = f", {number(line['mhz'])} MHz ({number(line['mhz_min'])} to {number(line['mhz_max'])})" if "mhz" in line else ""
            print(f"  {line['what']}, the GPU's speed: canary {number(line['canary_us'])} us"
                  f" ({number(line['canary_p10'])} to {number(line['canary_p90'])}){mhz}")
        elif kind == "validation":
            print(f"  LAYER {line['severity']}: {line['name']}: {line['text'][:400]}")
        elif kind == "skip":
            print(f"  skipped: {line['device']} lacks {', '.join(line['lacks'])}")
        elif kind == "host":
            print(f"  {line['when']}: " + ", ".join(f"{k} {v}" for k, v in line.items() if k not in ("kind", "when", "time")))
        elif kind == "broken line":
            print(f"  not JSON: {line['text'][:200]}")
    print(f"  {checks} checks, {faults} deliberate faults")


def one_run(platform, program, arguments):
    kind = platform.name + ("11" if "--device11" in arguments.extra else "")
    folder = OUT / "results" / arguments.probe / f"{kind}_{datetime.datetime.now():%Y%m%d_%H%M%S}"
    number_ = 1
    while folder.exists():
        number_ += 1
        folder = folder.with_name(f"{folder.name.split('#')[0]}#{number_}")
    folder.mkdir(parents=True)
    before = host_line("before", platform.state())
    code = platform.run(program, folder, arguments.extra)
    after = host_line("after", {**platform.state(), "exit_code": code})

    results = folder / "results.jsonl"
    middle = results.read_text(encoding="utf-8", errors="replace").strip() if results.is_file() else ""
    results.write_text("\n".join(part for part in (before, middle, after) if part) + "\n", encoding="utf-8", newline="\n")

    lines = read_lines(results)
    print(f"{arguments.probe} on {platform.name}: {folder}")
    if arguments.json:
        print(results.read_text(encoding="utf-8"), end="")
    else:
        show(lines)
    ends = [line for line in lines if line["kind"] == "end"]
    good = bool(ends) and ends[-1]["ok"] and code in (0, 3)
    if good:
        print(f"  ok, {ends[-1]['seconds']:.1f} s")
    else:
        why = ends[-1].get("broken_off", f"{ends[-1]['failed']} failed, {ends[-1]['validation_errors']} validation errors") if ends else "broke off"
        print(f"  NOT OK: {why}, exit code {code}")
        notes = (folder / "notes.txt").read_text(encoding="utf-8", errors="replace").splitlines()
        print("\n".join(f"  | {line[:300]}" for line in [n for n in notes if not n.startswith("{")][-15:]))
    return good


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("probe", help="its name without probe_")
    parser.add_argument("--on", default="windows", help="windows, quest, linux: comma separated (default: windows)")
    parser.add_argument("--no-validation", dest="validation", action="store_false", help="Windows without the layer")
    parser.add_argument("--validate-all", action="store_true", help="the layer on the headset and on Linux too")
    parser.add_argument("--gpu-assisted", action="store_true", help="the layer's GPU-assisted checks too")
    parser.add_argument("--no-shader-accesses", action="store_true",
                        help="synchronisation validation as the layer has it by default, blind to what shaders read and write")
    parser.add_argument("--device11", action="store_true", help="instance and device asked for as Vulkan 1.1: the Quest Pro's path")
    parser.add_argument("--serial", help="which headset (adb devices); default: ANDROID_SERIAL, else the only one connected")
    parser.add_argument("--repeat", type=int, default=1, help="runs of the program on each platform")
    parser.add_argument("--timeout", type=int, default=120, help="seconds a run may take (default: 120)")
    parser.add_argument("--wait", type=int, default=20, help="minutes to wait for the headset (default: 20)")
    parser.add_argument("--holder", help="the name on the headset's lock (default: vkprobe-<probe>)")
    parser.add_argument("--no-build", action="store_true", help="run what is there")
    parser.add_argument("--json", action="store_true", help="print the result lines as they are")
    parser.add_argument("extra", nargs="*", help="after --: the probe's own arguments")
    arguments = parser.parse_args()
    arguments.holder = arguments.holder or f"vkprobe-{arguments.probe}"
    arguments.extra += ["--device11"] if arguments.device11 and "--device11" not in arguments.extra else []
    kinds = {kind.name: kind for kind in (Windows, Quest, Linux)}
    good = True

    for name in arguments.on.split(","):
        if name not in kinds:
            parser.error(f"no platform {name}: {', '.join(kinds)}")
        try:
            program = build_probe.program_of(name, arguments.probe) if arguments.no_build else build_probe.build(arguments.probe, name)
            with kinds[name](arguments) as platform:
                for _ in range(arguments.repeat):
                    good = one_run(platform, program, arguments) and good
        except (build_probe.BuildError, RuntimeError) as error:
            print(f"{arguments.probe} on {name}: {error}")
            good = False
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main())
