#!/usr/bin/env python3
"""qc_convert.py <agent> <stage> [options] -- tonight's QuakeC -> C++ conversion, stage by stage, from a frozen tree
(docs/vr-port/QC_TO_CPP.md sections 6 and 7, "Tonight's runbook"). <agent>: the kit worktree's name (run.sh's).

Stages (each one call, each under ~13 min except build and suite chunks, which the runbook runs in the background):
  gen [--passes flow,nocount]  regenerate build/qccpp with FTEQCC -cppout (the vcxproj's own command), then the
                               readable passes (qc_passes.py) over it; a copy of the raw output in build/qccpp_raw
  build                        QVR_QC_CPP=1 kit build.sh (Release; the C++ already generated is not regenerated
                               unless the QuakeC is newer than it)
  compare [scene...] [--no-profile]  qc_cpp_compare.py (default all 6 scenes)
  smoke [--mode 0|1|both]      the ~40-case smoke subset (run_baseline: agrunt 1-32, arena 1-6, arena_perks 1-3) in
                               both modes, compared case by case
  suite <chunk> [--mode 0|1]   one run_baseline chunk under QVR_QC_CPP_RUN=<mode>: suite | agrunt1 (1-99) |
                               agrunt2 (100+) | consc (console+scripts); each under 40 min at 2 lanes
  verdict                      compares every chunk run in both modes, writes the verdict file
  fast [--passes ...]          gen + build + compare e1m1 hip1m1 arena_wave6 + smoke (after each readable sub-step)
Results under <tree>/scratch/qc_convert/ (results/<chunk>_<mode>/results.tsv, compare_*.log, smoke_*.log), the
verdict in <tree>/scratch/qc_convert/verdict.txt. Ends with "qc_convert <stage>: PASS" or "...: FAIL (<why>)".
"""
import os
import re
import shutil
import subprocess
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import qvrtest  # noqa: E402

KIT = qvrtest.KIT
AGENTS = "C:/OHWorkspace/qvr-agents"
BASH = r"C:\Program Files\Git\bin\bash.exe"
BASELINE = KIT + "/scratch/refactor/run_baseline.py"
HERE = os.path.dirname(os.path.abspath(__file__))
FTEQCC_FLAGS = ["-O3", "-Fautoproto", "-Olo", "-Fiffloat", "-Fifvector", "-Fvectorlogic", "-Flo", "-Fsubscope",
                "-Wall", "-Wextra", "-Wno-F209", "-Wno-F208"]  # (ironwail.vcxproj QvrQcCppGenerate's, kept in step)
SMOKE = r"^(agrunt_([1-9]|[12][0-9]|3[0-2])|arena_[1-6]|arena_perks_[1-3])$"
CHUNKS = {
    "suite": ["--groups", "suite"],
    "agrunt1": ["--groups", "agrunt", "--only", r"^agrunt_([1-9]|[1-9][0-9])$"],
    "agrunt2": ["--groups", "agrunt", "--only", r"^agrunt_[1-9][0-9][0-9]+$"],
    "consc": ["--groups", "console,scripts"],
}


def say(msg):
    print(msg, flush=True)


def call(argv, log, timeout, env=None, cwd=None):
    t0 = time.time()
    with open(log, "w", encoding="utf-8", errors="replace") as fh:
        try:
            code = subprocess.run(argv, stdout=fh, stderr=subprocess.STDOUT, timeout=timeout, env=env, cwd=cwd).returncode
        except subprocess.TimeoutExpired:
            code = -9
    return code, time.time() - t0


def tail_match(log, pattern):
    with open(log, encoding="utf-8", errors="replace") as fh:
        lines = [l.strip() for l in fh if re.search(pattern, l)]
    return lines[-1] if lines else ""


def gen(tree, out, passes):
    qcc = os.path.join(tree, "Tools", "fteqcc", "fteqcc64.exe")
    dst = os.path.join(tree, "build", "qccpp")
    os.makedirs(dst, exist_ok=True)
    code, secs = call([qcc] + FTEQCC_FLAGS + ["-cppout", dst + "/."], os.path.join(out, "gen.log"), 600,
                       cwd=os.path.join(tree, "QC"))
    if code != 0:
        return f"FTEQCC failed ({code}; {out}/gen.log)"
    raw = os.path.join(tree, "build", "qccpp_raw")
    os.makedirs(raw, exist_ok=True)
    for f in os.listdir(dst):  # (overwritten each time: the passes' input, for diffs)
        shutil.copy2(os.path.join(dst, f), os.path.join(raw, f))
    say(f"gen: FTEQCC -cppout {secs:.0f} s")
    if passes:
        t0 = time.time()
        r = subprocess.run([sys.executable, os.path.join(HERE, "qc_passes.py"), dst, "--passes", ",".join(passes)],
                           capture_output=True, text=True)
        say(r.stdout.strip() + f" ({time.time() - t0:.0f} s)")
        if r.returncode != 0:
            return "qc_passes failed: " + r.stderr.strip()[-300:]
    # (FTEQCC ran in QC/, so progs.src's ../quakevr/progs.dat is this compile's too, and so the built-in image)
    r = subprocess.run([sys.executable, os.path.join(HERE, "test_registry.py"), tree], capture_output=True, text=True)
    say(r.stdout.strip().splitlines()[-1] if r.stdout.strip() else "test_registry: no output")
    if r.returncode != 0:
        return "test_registry: a test the C++ lacks (" + r.stdout.strip()[-300:] + ")"
    return ""


def build(tree, out):
    env = dict(os.environ, QVR_QC_CPP="1")
    code, secs = call([BASH, KIT + "/build.sh", os.path.basename(tree)], os.path.join(out, "build.log"), 1500, env)
    last = tail_match(os.path.join(out, "build.log"), r"built|BUILD FAILED")
    say(f"build: {last or 'no verdict'} ({secs:.0f} s)")
    return "" if code == 0 and last == "built" else f"build failed ({out}/build.log)"


def compare(agent, out, scenes, no_profile):
    log = os.path.join(out, "compare_%s.log" % time.strftime("%H%M%S"))
    argv = [sys.executable, os.path.join(HERE, "..", "qc_cpp_compare.py"), agent] + scenes
    if no_profile:
        argv.append("--no-profile")
    code, secs = call(argv, log, 780 * 3)
    v = tail_match(log, r"^qc_cpp_compare:")
    say(f"compare: {v or 'no verdict'} ({secs:.0f} s; {log})")
    return "" if code == 0 and " 0 failed" in v else f"compare: {v or 'no verdict'}"


def baseline(agent, out, name, args, mode, timeout=2400):
    res = os.path.join(out, "results", f"{name}_{mode}")
    os.makedirs(res, exist_ok=True)
    env = dict(os.environ, QVR_QC_CPP_RUN=str(mode))
    if str(mode) == "0":  # (the interpreter needs progs.dat's statements: the built-in image has none since qcconv3)
        env["QVR_QC_BUILTIN_PROGS"] = "0"
    code, secs = call([sys.executable, BASELINE, agent, "--out", res, "--jobs", "2"] + args,
                      os.path.join(res, "run.log"), timeout, env)
    say(f"{name} mode {mode}: exit {code} ({secs / 60:.1f} min; {res}/results.tsv)")
    return os.path.join(res, "results.tsv")


def read_tsv(path):
    rows = {}
    if not os.path.exists(path):
        return rows
    with open(path, encoding="utf-8", errors="replace") as fh:
        head = fh.readline().rstrip("\n").split("\t")
        for line in fh:
            cells = dict(zip(head, line.rstrip("\n").split("\t")))
            name = cells.get("name") or cells.get(head[0])
            rows[name] = (cells.get("verdict", ""), cells.get("passed", ""), cells.get("failed", ""))
    return rows


def diff_modes(a_path, b_path):
    a, b = read_tsv(a_path), read_tsv(b_path)
    names = sorted(set(a) | set(b))
    diffs = [f"{n}: vm {a.get(n)} cpp {b.get(n)}" for n in names if a.get(n) != b.get(n)]
    return len(names), diffs


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    agent, stage, rest = sys.argv[1], sys.argv[2], sys.argv[3:]
    tree = os.path.join(AGENTS, agent)
    out = os.path.join(tree, "scratch", "qc_convert")
    os.makedirs(out, exist_ok=True)
    passes = rest[rest.index("--passes") + 1].split(",") if "--passes" in rest else []
    no_profile = "--no-profile" in rest or "nocount" in passes
    mode = rest[rest.index("--mode") + 1] if "--mode" in rest else "both"
    why = ""
    t0 = time.time()
    if stage == "gen":
        why = gen(tree, out, passes)
    elif stage == "build":
        why = build(tree, out)
    elif stage == "compare":
        scenes = [a for a in rest if not a.startswith("--")]
        why = compare(agent, out, scenes, no_profile)
    elif stage in ("smoke", "suite"):
        name = "smoke" if stage == "smoke" else rest[0]
        args = ["--groups", "agrunt,console", "--only", SMOKE] if stage == "smoke" else CHUNKS[name]
        modes = ["0", "1"] if mode == "both" else [mode]
        paths = [baseline(agent, out, name, args, m, 780 if stage == "smoke" else 2400) for m in modes]
        if len(paths) == 2:
            n, diffs = diff_modes(*paths)
            say(f"{name}: {n} cases, {len(diffs)} differ between the modes")
            for d in diffs[:20]:
                say("  " + d)
            why = f"{len(diffs)} cases differ" if diffs or n == 0 else ""
    elif stage == "verdict":
        lines, bad = [], 0
        for name in list(CHUNKS) + ["smoke"]:
            a = os.path.join(out, "results", f"{name}_0", "results.tsv")
            b = os.path.join(out, "results", f"{name}_1", "results.tsv")
            if not (os.path.exists(a) and os.path.exists(b)):
                lines.append(f"{name}: not run in both modes")
                bad += name != "smoke"
                continue
            n, diffs = diff_modes(a, b)
            lines.append(f"{name}: {n} cases, {len(diffs)} differ" + "".join("\n  " + d for d in diffs))
            bad += bool(diffs)
        comps = sorted(f for f in os.listdir(out) if f.startswith("compare_"))
        last = tail_match(os.path.join(out, comps[-1]), r"^qc_cpp_compare:") if comps else ""
        lines.append(f"compare (last run, {comps[-1] if comps else 'none'}): {last or 'not run'}")
        bad += " 0 failed" not in last
        with open(os.path.join(out, "verdict.txt"), "w", encoding="utf-8") as fh:
            fh.write(time.strftime("%Y-%m-%d %H:%M") + "\n" + "\n".join(lines) + "\n")
        say("\n".join(lines))
        why = f"{bad} parts differ or missing (flaky cases: rerun them in both modes; QC_TO_CPP.md 4)" if bad else ""
    elif stage == "fast":
        why = (gen(tree, out, passes) or build(tree, out)
               or compare(agent, out, ["e1m1", "hip1m1", "arena_wave6"], no_profile))
        if not why:
            paths = [baseline(agent, out, "smoke", ["--groups", "agrunt,console", "--only", SMOKE], m, 780)
                     for m in ("0", "1")]
            n, diffs = diff_modes(*paths)
            say(f"smoke: {n} cases, {len(diffs)} differ between the modes")
            for d in diffs[:20]:
                say("  " + d)
            why = f"smoke: {len(diffs)} cases differ" if diffs or n == 0 else ""
    else:
        print(__doc__)
        return 2
    say(f"qc_convert {stage}: " + ("PASS" if not why else f"FAIL ({why})") + f" [{(time.time() - t0) / 60:.1f} min]")
    return 0 if not why else 1


if __name__ == "__main__":
    sys.exit(main())
