#!/usr/bin/env python3
"""replay.py <file.vkr> [--on windows,mobile,linux,quest] [--times N] [--check] [what to change] | --selftest [--on ...]

Runs a recorded frame over and over without the game (replay.c, built with Quake/vk's own files). The game's command
`vr_record_frame <file>` records one: the next frame's calls, and what the images and buffers that it uses held before.

  --times N        so many runs (default 100). Prints each pass's mean and least GPU time
  --check          is it the same picture? Every image that the frame left, and every part of a buffer that its shaders wrote (there
                   the words may come in another order), is compared with the file; to the bit on the device that
                   recorded it, elsewhere with --tolerance (0.02: of 1, or of the number itself where it is larger) and
                   --share P: so many percent of an image's numbers may be over it (another device's edges and filters)
  --pictures DIR   writes those images as DIR/<number>_<name>_<level>_<layer>.ppm

What a pass is made of can be changed, with the same calls:
  --eyes apart     a pass of two views as two passes, the left eye's and the right eye's
  --foveation N    0 none, 1-3 weak to strong: the density map on a headset, the shading rate image on a PC. In the passes that had
                   one when recorded; if none had, in EYES's passes that have depth
  --steps N        only the first N steps of every chain, their draws alone
  --stores         every target is kept, nothing is dropped or lives in the tile alone
  --pack FILE      another shader pack (pack.py; for instance the other form of texture index)
What changes the calls themselves (vr_stereo_single 0 or 1) is recorded once for each.

  --selftest       records a frame (`selftest.py record`) in each place and replays it there with --check; and the PC's file in every
                   other place of the list, with a tolerance and a share; then --eyes apart and --stores, which must give the same
                   picture too, and --steps 1 and --foveation 2, which must only run

Under the validation layer only with --validation (the self-test: unless --no-validation): times are worthless with it.
quest: by adb's shell in /data/local/tmp/qvrselftest, under the headset's lock, as selftest.py; no package is installed.
Each run's whole output: scratch/selftest/replay_<file>_<on>.log. Ends with 0 when every run said REPLAY: PASS."""
import argparse
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import selftest  # noqa: E402
from selftest import OUT, PLACES, QUEST_FOLDER, build_probe, run_probe, wsl_path  # noqa: E402


def program_for(place):
    return selftest.build("windows" if place == "mobile" else place, "vkreplay", [HERE / "replay.c"], ["-DQVR_REPLAY"])


def there(place, path):
    """The file's name for the program."""
    if place == "linux":
        return wsl_path(path)
    if place != "quest":
        return str(path)
    if path.parent == OUT and path.name == "recorded_quest.vkr":
        return path.name  # (recorded there)
    code, text = run_probe.adb("push", "--sync", str(path), f"{QUEST_FOLDER}/", timeout=600)
    if code != 0:
        raise RuntimeError(f"adb push: {text}")
    return path.name


def replay(place, path, words, a, name=""):
    program = program_for(place)
    remote = None
    if a.pictures:
        folder = Path(a.pictures).resolve()
        folder.mkdir(parents=True, exist_ok=True)
        if place == "quest":
            # Use only our own folder under the existing temporary test directory.
            # Both calls to adb and the transfer below are inside run_probe.Quest.
            remote = f"{QUEST_FOLDER}/pictures_{time.time_ns()}"
            code, text = run_probe.adb("shell", f"mkdir -p {remote}")
            if code:
                raise RuntimeError(f"adb mkdir: {text}")
        words = [*words, "-pictures", remote or there(place, folder)]
    pack = ["-vkpack", there(place, Path(a.pack).resolve())] if a.pack else []
    words = ["-replay", there(place, path), *words, *pack, *([] if a.no_validation else ["-vkdebug"]), *(["-vkmobile"] if place == "mobile" else [])]
    start = time.time()
    try:
        code, text = selftest.run(place, program, words, a)
        if remote:
            # Differences are the most useful pictures. Pull them on failed checks too.
            status, details = run_probe.adb("pull", f"{remote}/.", str(folder), timeout=600)
            if status:
                raise RuntimeError(f"adb pull: {details}")
    finally:
        if remote:
            run_probe.adb("shell", f"rm -f {remote}/*.ppm && rmdir {remote}")
    log = OUT / f"replay_{path.stem}_{place}{name}.log"
    log.write_text(f"{' '.join(words)}\n{text}\n", encoding="utf-8")
    good = code == 0 and "REPLAY: PASS" in text and (a.no_validation or "vk validation: 0 errors" in text)
    print(f"== {place}: {path.name}{' ' + ' '.join(words[4:]) if name else ''}: {'PASS' if good else 'FAIL'} (exit {code}, {time.time() - start:.0f} s, {log})")
    said = [line[:400] for line in text.splitlines() if line.startswith(("replay:", "REPLAY", "vk validation", "qvk:", "ERROR"))]
    print("\n".join(said[-a.lines:] if said else text.splitlines()[-a.lines:]))
    return good


def record(place, a):
    """selftest.py's record test; the file that it leaves."""
    program = selftest.build("windows" if place == "mobile" else place)
    code, text = selftest.run(place, program, ["-vkselftest", "record", *([] if a.no_validation else ["-vkdebug"]), *(["-vkmobile"] if place == "mobile" else [])], a)
    (OUT / f"record_{place}.log").write_text(text + "\n", encoding="utf-8")
    good = code == 0 and "VKSELFTEST record: PASS" in text
    print(f"== {place}: recorded: {'PASS' if good else 'FAIL'} (exit {code}, {OUT / f'record_{place}.log'})")
    print("\n".join(line[:400] for line in text.splitlines() if line.startswith(("VKSELFTEST", "record:", "vk validation", "vr_record_frame", "qvk:", "ERROR"))))
    return good, OUT / f"recorded_{place}.vkr"


def self_test(place, a, times):
    good, path = record(place, a)
    if not good:
        return False
    good = replay(place, path, ["-times", times, "-check"], a)
    first = OUT / "recorded_windows.vkr"
    if place != "windows" and first.is_file():
        good &= replay(place, first, ["-times", times, "-check", "-tolerance", str(a.tolerance or 0.02), "-share", str(a.share or 2)], a)
    for words in (["-eyes", "apart", "-check"], ["-stores", "-check"], ["-steps", "1"], ["-foveation", "2"]):
        good &= replay(place, path, ["-times", times, *words], a, name="_" + words[0][1:])
    return good


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("file", nargs="?")
    p.add_argument("--selftest", action="store_true")
    p.add_argument("--on", default="windows")
    p.add_argument("--times", type=int)
    p.add_argument("--check", action="store_true")
    p.add_argument("--tolerance", type=float)
    p.add_argument("--share", type=float)
    p.add_argument("--pictures")
    p.add_argument("--eyes", choices=["apart"])
    p.add_argument("--foveation", type=int, choices=range(4))
    p.add_argument("--steps", type=int)
    p.add_argument("--stores", action="store_true")
    p.add_argument("--pack")
    p.add_argument("--validation", action="store_true")
    p.add_argument("--no-validation", action="store_true")
    p.add_argument("--timeout", type=int, default=300)
    p.add_argument("--wait", type=float, default=0)
    p.add_argument("--holder", default="vkreplay")
    p.add_argument("--serial")
    p.add_argument("--lines", type=int, default=40)
    p.set_defaults(own_textures=False, warm=False)  # (selftest.run's; here --pack, and no list)
    a = p.parse_args()
    if a.selftest == bool(a.file):
        p.error("a file, or --selftest")
    if not a.selftest and not a.validation:
        a.no_validation = True
    places = a.on.split(",")
    for place in places:
        if place not in PLACES:
            p.error(f"--on {place}: one of {', '.join(PLACES)}")
    if a.pictures:
        a.check = True
    OUT.mkdir(parents=True, exist_ok=True)
    words = ["-times", str(a.times or 100), *(["-check"] if a.check else []), *(["-stores"] if a.stores else [])]
    for name in ("tolerance", "share", "eyes", "foveation", "steps"):
        if getattr(a, name) is not None:
            words += [f"-{name}", str(getattr(a, name))]
    bad = 0
    for place in places:
        def one(place=place):
            return self_test(place, a, str(a.times or 5)) if a.selftest else replay(place, Path(a.file).resolve(), words, a)
        try:
            if place == "quest":
                with run_probe.Quest(argparse.Namespace(holder=a.holder, wait=a.wait, serial=a.serial)):
                    bad += not one()
            else:
                bad += not one()
        except (build_probe.BuildError, RuntimeError) as e:
            print(f"{place}: {e}")
            bad += 1
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
