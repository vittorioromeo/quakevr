"""Replay AI fixtures in an isolated Quake test install with id1 and quakevr.

python ai_regression.py path/to/ironwail path/to/private/basedir
Requires the development build, registered Quake data and vrtesthall.
The basedir must be idle. Its id1/autoexec.cfg is restored on exit.
"""

import argparse
from contextlib import contextmanager
import os
from pathlib import Path
import re
import subprocess


@contextmanager
def installation(base):
    """The game executes id1/autoexec.cfg on startup. Preserve the private test install's original."""
    base = base.resolve(strict=True)
    cfg = base / "id1/autoexec.cfg"
    original = cfg.read_bytes() if cfg.exists() else None
    try:
        yield base
    finally:
        if original is None:
            cfg.unlink(missing_ok=True)
        else:
            cfg.write_bytes(original)


def fixture(exe, base, name, scene, mode, marker, passes, timeout=160):
    log = base / f"ai-{name}.log"
    log.write_bytes(b"")
    setup = ("vr_backend mock;sv_autosave 0;vr_mock_fast 2;vr_mock_eye_size 256;"
             "vr_fixed_frames 1;vr_fixed_frames_rate 90;sv_random_seed 7;")
    commands = []
    for step in (setup + scene + ";disconnect;wait5;quit").split(";"):
        wait = re.fullmatch(r"wait(\d+)", step)
        commands.extend(["wait"] * int(wait[1]) if wait else [step])
    # vr_waitprint includes a CR in the search text if these lines are CRLF.
    (base / "id1/autoexec.cfg").write_bytes(("\n".join(commands) + "\n").encode("ascii"))
    args = [exe, "-basedir", base, "-game", "quakevr", "-condebug", "-condebugfile", log,
            "-foreignconfigs", "-window", "-width", "960", "-height", "540",
            "-noconfigwrite", "-noaddons", "-nosound", mode, "-noudp"]
    env = dict(os.environ, QVR_TEST_HIDDEN="1", QVR_NO_ERROR_DIALOG="1",
               QVR_TEST_BACKGROUND="1", SDL_ASSERT="abort")
    proc = subprocess.run(args, cwd=base, env=env, timeout=timeout)
    result = log.read_text(errors="replace")
    verdicts = re.findall(r"^(?:agtest|dmtest|stealthtest|lifttest): .*", result, re.M)
    if (proc.returncode or marker not in result or any("FAIL" in v for v in verdicts)
            or sum("PASS" in v for v in verdicts) < passes):
        raise RuntimeError(f"{name} failed, see {log}\n" + "\n".join(verdicts))
    print(name, "PASS", flush=True)
    return result


def check_bots(exe, base, mode):
    # A previous chase leaves dynamic waypoints in the map. The launcher
    # must still be reached by its waypoint chain, including on a fresh map.
    for cases in ((19, 20), (20,)):
        scene = "deathmatch 1;coop 0;maxplayers 4;map e1m1;wait100;god;developer 1;"
        scene += "wait20;".join(f"vr_dm_test {case};wait50;vr_waituntil vr_dm_test == 0 3000;"
                                for case in cases)
        name = "bots" + "-".join(map(str, cases)) + mode
        result = fixture(exe, base, name, scene + "wait5", mode,
                         "the bot takes the rocket launcher by its waypoints", 13 if 19 in cases else 7)
        if "timed out" in result or "target1 a waypoint 1, navmesh used 0" not in result:
            raise RuntimeError(f"Waypoint pickup failed in {name}")


def check_steps(exe, base, mode):
    scene = "map e1m1;wait60;god;notarget;vr_stealth_test 141;wait10"
    fixture(exe, base, "steps" + mode, scene, mode, "stealthtest: steps done, 0 failed", 4)


def save_state(base, name):
    """Read the fields exercised by these fixtures from a text save of the private install."""
    data = (base / "quakevr" / f"qvr_{name}.sav").read_text(encoding="latin-1")
    fields = re.compile(r'^"(\w+)" "([^"\n]*)"$', re.M)
    blocks = re.findall(r"^\{ // #(\d+)\n(.*?)^\}", data, re.M | re.S)
    entities = {int(i): dict(fields.findall(b)) for i, b in blocks}
    if not entities or entities[0].get("classname") != "worldspawn":
        raise RuntimeError(f"No world in {name}")
    return dict(fields.findall(data.partition("{ // #0")[0])), entities


def check_resume(exe, base, mode):
    scene = ("map e1m1;wait60;god;vr_weapon_grip_mode 1;impulse 9;wait5;vr_stealth_test 125;"
             "wait135;save qvr_trail;wait60;load qvr_trail;vr_waitprint 2100 stealthtest: trailnav done;wait10")
    result = fixture(exe, base, "pursuit" + mode, scene, mode, "stealthtest: trailnav done, 0 failed", 3)
    state, _ = save_state(base, "trail")
    if ("Loading game from qvr_trail.sav" not in result or float(state["stt2_stage"]) != 2
            or "stt2_at" not in state or float(state["stt4_near"]) <= 64):
        raise RuntimeError("The pursuit save must precede reaching the last sighting")

    scene = ("sv_random_seed 1;map vrtesthall;wait45;god;developer 1;vr_agrunt_debug 1;vr_agrunt_test 13;"
             "vr_waitprint 900 going for Shotgun;vr_agrunt_test 0;wait2;save qvr_seek;wait180;"
             "load qvr_seek;wait450;save qvr_armed;wait10")
    result = fixture(exe, base, "rearm" + mode, scene, mode, "Saving game to qvr_armed.sav", 0)
    _, seeking = save_state(base, "seek")
    _, armed = save_state(base, "armed")
    guard, = [i for i, e in seeking.items() if e.get("vr_ag_seek")]
    drop = seeking[int(seeking[guard]["vr_ag_seek"])]
    gun = armed[int(armed[guard]["vr_ag_prop"])]
    magazine = int(drop["weaponinst"])
    if ("picked up Shotgun" not in result.partition("Loading game from qvr_seek.sav")[2]
            or float(armed[guard]["vr_ag_pickups"]) != 1 or drop["classname"] != "thrown_weapon"
            or gun["classname"] != "vr_ag_weapon" or int(gun["weaponinst"]) != magazine
            or not float(armed[magazine]["wi_clip"]) == float(seeking[magazine]["wi_clip"]) == 8):
        raise RuntimeError("Dropped shotgun or magazine lost or duplicated across save/load")


def check_lift(exe, base, mode):
    # The observer measures rendered feet and eyes. The no-draw mock cannot exercise it.
    scene = (f"sv_random_seed 1;vr_enabled {int(mode == '-vrmode')};vr_mock_fast 1;"
             "map e1m1;wait60;god;notarget;vr_stealth_test 131;wait38;save qvr_lift;wait10;"
             "load qvr_lift;vr_waitprint 2400 lifttest: 12 passed;wait8")
    result = fixture(exe, base, "lift" + mode, scene, mode, "lifttest: 12 passed, 0 failed", 12, timeout=220)
    state, entities = save_state(base, "lift")
    rider, lift = int(state["stt6_m"]), int(state["stt6_plat"])
    if ("Loading game from qvr_lift.sav" not in result or float(entities[lift]["velocity"].split()[2]) <= 0
            or any(int(entities[i]["groundentity"]) != lift for i in [1, rider])):
        raise RuntimeError("The save must catch both riders ascending on the same lift")


def check_save(exe, base, mode):
    scene = ("map e1m1;wait60;god;notarget;vr_stealth_test 138;vr_waitprint 160 patrol 138 done;"
             "save qvr_patrol;wait60;load qvr_patrol;wait60;vr_stealth_test 139;vr_waitprint 160 patrol 139 done;"
             "save qvr_hunt;wait60;load qvr_hunt;wait60;vr_stealth_test 140;vr_waitprint 160 patrol 140 done;wait10")
    fixture(exe, base, "patrol" + mode, scene, mode, "stealthtest: patrol 140 done, 0 failed", 7)
    scene = ("sv_random_seed 1;map e1m1;wait60;god;vr_weapon_grip_mode 1;impulse 9;wait5;"
             "vr_stealth_test 104;wait300;save qvr_stealth_mid;wait90;load qvr_stealth_mid;wait30;"
             "vr_stealth_test 105;vr_waitprint 4600 stealthtest: saveload PASS;wait20")
    fixture(exe, base, "investigate" + mode, scene, mode, "stealthtest: saveload PASS", 1)


def check(exe, base):
    for seats in range(2, 5):
        extras = "".join(f"seat {i} god;seat {i} setpos {x} 2928 -40 0 0 0;"
                         for i, x in enumerate((-272, -360), 3) if i <= seats)
        scene = (f"coop 1;deathmatch 0;maxplayers 4;map e1m1;wait100;seat_fill {seats};"
                 "wait260;seat 1 god;seat 2 god;seat 1 setpos 480 -250 88 0 90 0;"
                 f"seat 2 setpos 420 -352 88 0 90 0;{extras}wait60;"
                 "seat 2 vr_flashlight_clip_head right;wait5;seat 2 vr_flashlight_toggle;"
                 "seat 1 vr_flashlight_clip_head right;wait5;seat 1 vr_flashlight_toggle;"
                 "seat 1 setpos 454 -250 88 0 90 0;seat 2 setpos 506 -250 88 0 90 0;"
                 "wait30;vr_stealth_test 135;vr_waitprint 180 evidence 135 done;seat 1 vr_flashlight_toggle;"
                 "seat 1 setpos 480 -250 88 0 90 0;seat 2 setpos 420 -352 88 0 90 0;"
                 "wait30;vr_stealth_test 102;wait18;seat 2 vr_flashlight_toggle;"
                 "vr_waitprint 1650 coop_meter_host_lit;seat 2 vr_flashlight_toggle;"
                 "vr_waitprint 800 stealthtest: done;wait10")
        result = fixture(exe, base, f"split{seats}", scene, "-flatscreenmode",
                         "stealthtest: done, 0 failed", 9)
        times = re.findall(r"coop_meter_\w+ PASS .*?after ([\d.]+) s", result)
        if len(times) != 2 or max(map(float, times)) > 2:
            raise RuntimeError(f"{seats} seats, detection times {times}")
        print("Guest and host detection in seconds", times, flush=True)

    reference = None
    for mode in ("-vrmode", "-flatscreenmode"):
        for variant in ("off", "populate", "warm", "info"):
            wait = "wait30;vr_nav_info;wait30" if variant == "info" else "wait60"
            scene = (f"vr_nav_cache {int(variant in ('populate', 'warm'))};map e1m1;{wait};"
                     "god;vr_weapon_grip_mode 1;impulse 9;wait5;vr_stealth_test 125;"
                     "wait30;vr_nav_info;vr_nav_hash;wait1600;vr_nav_sharestats;vr_nav_tileretry_test;vr_nav_movertest;wait5")
            result = fixture(exe, base, variant + mode, scene, mode,
                             "stealthtest: trailnav done, 0 failed", 3)
            if variant == "warm" and "read in " not in result:
                raise RuntimeError("Warm navigation fixture did not load a cached mesh")
            if "nav tileretry: 3 passed, 0 failed" not in result:
                raise RuntimeError(f"Navigation tile recovery failed in {variant}{mode}")
            if "nav mover: 2 passed, 0 failed" not in result:
                raise RuntimeError(f"Truncated mover sweep in {variant}{mode}")
            mesh = re.search(r"^vr_nav_hash: .*mesh (\w+); .*paths (\w+)", result, re.M)
            blocked = re.findall(r"^nav: class 0: radius .*? (\d+) blocked", result, re.M)
            if not mesh or not blocked:
                raise RuntimeError(f"No mesh or mover report in {variant}{mode}")
            state = (*mesh.groups(), blocked[-1])
            if reference is None:
                reference = state
            elif state != reference:
                raise RuntimeError(f"{variant}{mode} changed the mesh, path or blocked count: {reference} vs {state}")
        fixture(exe, base, "blast" + mode, "sv_random_seed 1;map vrtesthall;wait45;god;vr_agrunt_test 296;"
                "vr_waitprint 600 agtest: test 296 over;wait5", mode, "agtest: test 296 over: 5 passed, 0 failed", 5)
        fixture(exe, base, "friendly" + mode, "sv_random_seed 1;map vrtesthall;wait30;"
                "developer 1;vr_agrunt_test 63;vr_waitprint 4800 agtest: test 63 over;wait5",
                mode, "agtest: test 63 over: 3 passed, 0 failed", 3)
        check_bots(exe, base, mode)
        check_steps(exe, base, mode)
        check_save(exe, base, mode)
        check_resume(exe, base, mode)
        check_lift(exe, base, mode)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("base", type=Path)
    options = parser.parse_args()
    with installation(options.base) as base:
        check(options.exe.resolve(strict=True), base)
