#!/usr/bin/env python3
"""selftest.py <test> [--on windows,mobile,linux,quest] [--serial S] [--no-validation] [--own-textures] [--warm] [--seed N] [--timeout S] [--build-only]

Builds Quake/vk's files with selftest_main.c as a program of its own, without the game, and runs one of the core's self-tests
(`-vkselftest <test>`, Quake/vk/vk_selftest.c): "objects" (memory, images, buffers, the frame), later pieces add theirs.

  windows  this PC's graphics card, Vulkan 1.3
  mobile   the same with -vkmobile: the 1.1 device that a Quest is asked for
  linux    lavapipe in the WSL distribution archlinux
  quest    the Quest 3, by adb's shell in /data/local/tmp/qvrselftest: no package is installed, nobody's game touched. Takes and gives
           back the headset's lock; ends with 1 when somebody else has it (--wait M: tries for M minutes). Which headset: --serial

--own-textures: with a pack whose textures are samplers of their own (pack.py --textures own), given by -vkpack: four descriptor sets.
--warm: `draws` also makes the pipelines of Quake/shaders/pipelines.txt, the game's own programs (a minute when nothing is cached).
Under the validation layer with synchronisation checks, unless --no-validation. Each run's whole output: scratch/selftest/<test>_<on>.log
of this tree. Prints its last lines; ends with 0 when every run said PASS and `vk validation: 0 errors`.
Nothing is downloaded. Other places: the environment variables of build_probe.py and run_probe.py (this tool uses theirs)."""
import argparse
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
TREE = HERE.parents[2]
OUT = TREE / "scratch" / "selftest"
sys.path.insert(0, str(HERE / "probe"))
import build_probe  # noqa: E402
import run_probe  # noqa: E402
from build_probe import NDK, SDK, WSL, wsl_path  # noqa: E402

QUEST_FOLDER = "/data/local/tmp/qvrselftest"
QUEST_LAYER = Path(run_probe.QUEST_LAYER)
PACK = "shaders.qvkpack"  # what pack.py calls it
PLACES = ("windows", "mobile", "linux", "quest")
QUAKE = TREE / "Quake"
WARM = QUAKE / "shaders" / "pipelines.txt"
SDL = Path(os.environ.get("QVR_SDL2_DIR", "F:/QuakeVRDev/SDL2-2.30.9"))


def make_pack(platform, own=False):
    """The shader pack that vk_pack.c embeds; own: another one, for -vkpack. Quick when nothing changed."""
    folder = OUT / "build" / (("pack_quest" if platform == "quest" else "pack_pc") + ("_own" if own else ""))
    folder.mkdir(parents=True, exist_ok=True)
    build_probe.run([sys.executable, HERE / "pack.py", "--platform", "quest" if platform == "quest" else "pc", "--out", folder,
                     "--stamp", folder / "pack.stamp", *(["--textures", "own"] if own else [])], "pack.py")
    if platform != "linux" or own:
        return folder
    # (the header names the pack's file by its whole path, which WSL spells another way)
    linux = OUT / "build" / "pack_linux"
    linux.mkdir(parents=True, exist_ok=True)
    for name in ("qvk_pack_data.h", "qvk_programs.h"):
        text = (folder / name).read_text(encoding="utf-8").replace(folder.resolve().as_posix(), wsl_path(folder))
        if not (linux / name).is_file() or (linux / name).read_text(encoding="utf-8") != text:
            (linux / name).write_text(text, encoding="utf-8", newline="\n")
    return linux


def build(platform, name="vkselftest", more=(), defines=()):
    """more, defines: another program of the same files (replay/replay.py)"""
    folder = OUT / "build" / platform
    folder.mkdir(parents=True, exist_ok=True)
    program = folder / (f"{name}.exe" if platform == "windows" else name)
    pack = make_pack(platform)
    sources = [*sorted((QUAKE / "vk").glob("*.c")), HERE / "selftest_main.c", *more]
    headers = [*(QUAKE / "vk").glob("*.h"), *(QUAKE / "vk").glob("*.inc"), pack / "qvk_pack_data.h", pack / "qvk_programs.h", Path(__file__)]
    if build_probe.is_new(program, [*sources, *headers], False):
        return program
    # What the game's build tells the stub (vr.cmake): which files of the core are there.
    defines = [*(f"-DQVK_HAVE_{s.stem.upper()}" for s in (QUAKE / "vk").glob("*.c")), *defines]
    includes = [QUAKE, QUAKE / "vk", QUAKE / "vr" / "external", pack]
    sdl = TREE / "Windows" / "SDL2" / "include" if platform == "windows" else SDL / "include"  # (its headers alone: nothing of it is called)
    flags = ["-O2", "-g1", "-Wall", "-Wextra", "-Wno-missing-field-initializers", "-Wno-sign-compare", "-Wno-unused-parameter", "-Wno-pragma-pack",
             "-ferror-limit=30", "-DVK_NO_PROTOTYPES", *defines]
    if platform == "windows":
        clang = Path(build_probe.qvr_paths.find_llvm()) / "clang.exe"
        command = [clang, "-std=c17", *flags, "-D_CRT_SECURE_NO_WARNINGS", "-D_CRT_NONSTDC_NO_DEPRECATE", *(f"-I{i}" for i in [*includes, sdl]), *sources, "-luser32", "-o", program]
    elif platform == "quest":
        clang = NDK / "toolchains" / "llvm" / "prebuilt" / "windows-x86_64" / "bin" / "clang.exe"
        command = [clang, "--target=aarch64-linux-android29", "-std=gnu17", *flags, *(f"-I{i}" for i in [*includes, sdl]), "-fPIE", "-pie", *sources,
                   "-ldl", "-lm", "-o", program]
    else:
        command = ["wsl", "-d", WSL, "--", "clang", "-std=gnu17", *flags, *(f"-I{wsl_path(i)}" for i in includes), "-I/usr/include/SDL2", *(wsl_path(s) for s in sources),
                   "-ldl", "-lm", "-lpthread", "-o", wsl_path(program)]
    said = build_probe.run(command, f"{name} for {platform}")
    if said:
        print("\n".join(said.splitlines()[:60]))
    return program


LAYER = {"VK_INSTANCE_LAYERS": "VK_LAYER_KHRONOS_validation", "VK_LAYER_VALIDATE_SYNC": "1", "VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC": "1"}


def run(place, program, words, a):
    """(exit code, output)"""
    layer = {} if a.no_validation else LAYER
    own = make_pack(place, True) / PACK if a.own_textures else None
    if own:
        words = [*words, "-vkpack", f"{QUEST_FOLDER}/{PACK}" if place == "quest" else wsl_path(own) if place == "linux" else str(own)]
    if a.warm:
        words = [*words, "-vkwarmlist", f"{QUEST_FOLDER}/{WARM.name}" if place == "quest" else wsl_path(WARM) if place == "linux" else str(WARM)]
    if place in ("windows", "mobile"):
        clean = {k: v for k, v in os.environ.items() if not k.startswith("VK_")}
        clean["VK_LOADER_LAYERS_DISABLE"] = "~implicit~"
        if layer:
            clean.update(layer, VK_ADD_LAYER_PATH=str((SDK / "Bin").resolve()))
        return run_probe.call([program, *words], a.timeout, env=clean, cwd=OUT)
    if place == "linux":
        return run_probe.call(["wsl", "-d", WSL, "--cd", wsl_path(OUT), "--", "env", "VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json", "LP_NUM_THREADS=8",
                               *(f"{k}={v}" for k, v in layer.items()), "timeout", str(a.timeout), wsl_path(program), *words], a.timeout + 30)
    there = f"{QUEST_FOLDER}/{program.name}"
    steps = [("shell", f"mkdir -p {QUEST_FOLDER}"), ("push", "--sync", str(program), there), ("shell", f"chmod 755 {there}")]
    if own:
        steps.append(("push", "--sync", str(own), f"{QUEST_FOLDER}/{PACK}"))
    if a.warm:
        steps.append(("push", "--sync", str(WARM), f"{QUEST_FOLDER}/{WARM.name}"))
    if layer:
        steps.append(("push", "--sync", str(QUEST_LAYER), f"{QUEST_FOLDER}/"))
    for step in steps:
        code, text = run_probe.adb(*step, timeout=120)
        if code != 0:
            return code, f"adb {' '.join(step)}: {text}"
    switches = {**layer, "QVR_VK_LAYER": f"{QUEST_FOLDER}/{QUEST_LAYER.name}"} if layer else {}
    return run_probe.adb("shell", f"cd {QUEST_FOLDER} && timeout {a.timeout} env {' '.join(f'{k}={v}' for k, v in switches.items())} ./{program.name} {' '.join(words)}",
                         timeout=a.timeout + 30)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("test")
    p.add_argument("--on", default="windows")
    p.add_argument("--no-validation", action="store_true")
    p.add_argument("--own-textures", action="store_true")
    p.add_argument("--warm", action="store_true")
    p.add_argument("--build-only", action="store_true")
    p.add_argument("--seed", type=int)
    p.add_argument("--timeout", type=int, default=300)
    p.add_argument("--wait", type=float, default=0)
    p.add_argument("--holder", default="vkselftest")
    p.add_argument("--serial", help="which headset (adb devices); default: ANDROID_SERIAL, else the only one connected")
    p.add_argument("--lines", type=int, default=12)
    a = p.parse_args()
    places = a.on.split(",")
    for place in places:
        if place not in PLACES:
            p.error(f"--on {place}: one of {', '.join(PLACES)}")
    OUT.mkdir(parents=True, exist_ok=True)
    bad = 0
    for place in places:
        try:
            program = build("windows" if place == "mobile" else place)
        except build_probe.BuildError as e:
            print(f"{place}: {e}")
            bad += 1
            continue
        if a.build_only:
            print(f"{place}: {program}")
            continue
        words = ["-vkselftest", a.test, *([] if a.no_validation else ["-vkdebug"]), *(["-vkmobile"] if place == "mobile" else []),
                 *(["-vkseed", str(a.seed)] if a.seed is not None else [])]
        start = time.time()
        if place == "quest":
            try:
                with run_probe.Quest(argparse.Namespace(holder=a.holder, wait=a.wait, serial=a.serial)):
                    code, text = run(place, program, words, a)
            except RuntimeError as e:
                code, text = 1, str(e)
        else:
            code, text = run(place, program, words, a)
        log = OUT / f"{a.test}_{place}{'_own' if a.own_textures else ''}.log"
        log.write_text(text + "\n", encoding="utf-8")
        good = code == 0 and f"VKSELFTEST {a.test}: PASS" in text and (a.no_validation or "vk validation: 0 errors" in text)
        bad += not good
        print(f"== {place}: {'PASS' if good else 'FAIL'} (exit {code}, {time.time() - start:.0f} s, {log})")
        print("\n".join(line[:600] for line in text.splitlines()[-a.lines:]))
    return 1 if bad else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except subprocess.SubprocessError as error:
        print(error)
        sys.exit(1)
