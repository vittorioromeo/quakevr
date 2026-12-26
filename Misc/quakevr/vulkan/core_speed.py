#!/usr/bin/env python3
"""core_speed.py [--on windows,mobile,linux,quest] [--form developer,nocheck,release] [--runs N] [--keep] [--serial S] [--show]

What each kind of the core's small calls costs the CPU, alone (`-vkselftest speed`, Quake/vk/vk_selftest_speed.c): image and buffer
writes, small and large, a texture with its levels, draws with the same state, a new block, another program, a big block. Two figures
of each, in ns a call: `calls`, the calls themselves on the calling thread; `all`, with the frame's end and every thread of the
process, the driver's too.

Fails (1) when a kind's `calls` have grown by a fifth, or its `all` by a half, against core_speed.txt beside this file, which --keep
writes anew. A figure is compared as
its share of the yardstick, plain work timed in the same run; the quickest of --runs runs counts; one that is above is measured
again, up to four times twice as often, before it is called grown: a busy PC slows a run, what the core does more it does in each.

  --form  developer: as the game is built here, with the checker; nocheck: the same with -vknocheck; release: built with QVR_RELEASE
  --runs  runs of each (5; a run is under a second on the PC, some seconds on a headset)
  --show  prints alone, compares nothing

On Windows the runs keep to the fast cores (--cores: the mask; 0: anywhere). No validation layer: under it no figure is the core's.
A headset: selftest.py's rules (--serial or ANDROID_SERIAL; its lock is taken and given back; no package is installed)."""
import argparse
import os
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import selftest  # noqa: E402

KEPT = HERE / "core_speed.txt"
FORMS = {"developer": ("vkselftest", (), ()), "nocheck": ("vkselftest", (), ("-vknocheck",)), "release": ("vkspeed", ("-DQVR_RELEASE", "-DQVK_SPEED"), ())}
GROWN = {"calls": 1.2, "all": 1.5}  # (the frame's end in `all` is the system's work: 20 us on a quiet PC, 29 on a busy one)
SLACK = {"calls": 12, "all": 25}  # ns: less than that is the clock's own
ALONE = ("empty_frame", "image_write_one_a_frame")  # one call a frame, into cold caches: a busy PC moves it further
ALONE_SLACK = {"calls": 250, "all": 5000}


def once(place, program, words, a):
    code, text = selftest.run(place, program, ["-vkselftest", "speed", *words, *(["-vkmobile"] if place == "mobile" else [])], a)
    yard = re.search(r"yardstick (\d+) us", text)
    if code != 0 or "VKSELFTEST speed: PASS" not in text or not yard:
        raise RuntimeError(f"{place}: exit {code}\n" + "\n".join(text.splitlines()[-12:]))
    out = {}
    for name, calls, _, whole, _ in re.findall(r"^SPEED (\w+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)", text, re.M):
        out[name] = {"calls": int(calls), "all": int(whole)}
    return int(yard[1]), out


def measure(place, program, words, a, runs):
    """{kind: {calls, all: (share of the yardstick, ns)}}: of each the quickest run"""
    best = {}
    for _ in range(runs):
        yard, figures = once(place, program, words, a)
        for name, two in figures.items():
            for what, ns in two.items():
                share = ns / yard
                if what not in best.setdefault(name, {}) or share < best[name][what][0]:
                    best[name][what] = (share, ns)
    return best


def read():
    kept = {}
    if KEPT.is_file():
        for line in KEPT.read_text(encoding="utf-8").splitlines():
            if line and line[0] != "#":
                place, form, name, calls, whole, *_ = line.split()
                kept[place, form, name] = {"calls": float(calls), "all": float(whole)}
    return kept


def write(kept, ns):
    old = {}
    if KEPT.is_file():
        for line in KEPT.read_text(encoding="utf-8").splitlines():
            if line and line[0] != "#":
                old[tuple(line.split()[:3])] = line
    for key, two in kept.items():
        old[key] = f"{key[0]:8} {key[1]:10} {key[2]:28} {two['calls']:9.4f} {two['all']:9.4f}   {ns[key]['calls']:7} {ns[key]['all']:7}"
    head = ("# core_speed.py's: what each kind of call cost when this was kept (--keep). Place, form, kind; the calls and all threads with the\n"
            "# frame's end, a call: as shares of the yardstick (ns to its us), then in ns.\n")
    KEPT.write_text(head + "\n".join(old.values()) + "\n", encoding="utf-8", newline="\n")


def grown(best, kept, place, form):
    """[(kind, what, now, then)] of those a fifth above"""
    out = []
    for name, two in best.items():
        was = kept.get((place, form, name))
        for what, (share, ns) in two.items():
            if place == "linux" and what == "all":
                continue  # (lavapipe draws on the CPU: its threads' time is the pictures', not the calls')
            if was and share > was[what] * GROWN[what] and ns * (1 - was[what] / share) > (ALONE_SLACK if name in ALONE else SLACK)[what]:
                out.append((name, what, share, was[what]))
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--on", default="windows")
    p.add_argument("--form", default="developer")
    p.add_argument("--runs", type=int, default=5)
    p.add_argument("--keep", action="store_true")
    p.add_argument("--show", action="store_true")
    p.add_argument("--cores", type=lambda t: int(t, 0), default=0xFFFF)
    p.add_argument("--serial")
    p.add_argument("--holder", default="vkselftest")
    p.add_argument("--wait", type=float, default=0)
    p.add_argument("--timeout", type=int, default=120)
    a = p.parse_args()
    a.no_validation, a.own_textures, a.warm = True, False, False
    if os.name == "nt" and a.cores:
        import ctypes
        k = ctypes.WinDLL("kernel32")
        k.GetCurrentProcess.restype = ctypes.c_void_p
        k.SetProcessAffinityMask(ctypes.c_void_p(k.GetCurrentProcess()), ctypes.c_size_t(a.cores))  # (the runs inherit it)
    kept, bad = read(), 0
    selftest.OUT.mkdir(parents=True, exist_ok=True)
    for place in a.on.split(","):
        for form in a.form.split(","):
            name, defines, words = FORMS[form]
            program = selftest.build("windows" if place == "mobile" else place, name, (), defines)

            def work():
                best = measure(place, program, words, a, a.runs)
                worse = [] if a.keep or a.show else grown(best, kept, place, form)
                for _ in range(4):  # (a busy PC does that too)
                    if not worse:
                        break
                    again = measure(place, program, words, a, a.runs * 2)
                    for kind, two in again.items():
                        for what, now in two.items():
                            best[kind][what] = min(best[kind][what], now)
                    worse = grown(best, kept, place, form)
                return best, worse
            if place == "quest":
                with selftest.run_probe.Quest(argparse.Namespace(holder=a.holder, wait=a.wait, serial=a.serial)):
                    best, worse = work()
            else:
                best, worse = work()
            print(f"== {place}, {form}: ns a call (the calls on their thread; all threads with the frame's end)")
            for kind, two in best.items():
                was = kept.get((place, form, kind))
                marks = "".join(f"   {what} {now / then:.2f} times what is kept: GROWN" for k, what, now, then in worse if k == kind)
                against = f"   {two['calls'][0] / max(was['calls'], 1e-9):5.2f} {two['all'][0] / was['all']:5.2f}" if was and not a.show else ""
                print(f"{kind:28} {two['calls'][1]:8} {two['all'][1]:8}{against}{marks}")
            missing = not a.keep and not a.show and not any(k[:2] == (place, form) for k in kept)
            if missing:
                print(f"nothing is kept for {place}, {form}: --keep")
            bad += len(worse) + missing
            if a.keep:
                write({(place, form, k): {w: v[0] for w, v in two.items()} for k, two in best.items()},
                      {(place, form, k): {w: v[1] for w, v in two.items()} for k, two in best.items()})
    print("CORE_SPEED " + ("FAIL" if bad else "KEPT" if a.keep else "PASS"))
    return 1 if bad else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (RuntimeError, selftest.build_probe.BuildError) as error:
        print(error)
        print("CORE_SPEED FAIL")
        sys.exit(1)
