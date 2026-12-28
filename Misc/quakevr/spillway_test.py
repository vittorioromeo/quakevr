"""Write --cfg <disposable base>/id1/autoexec.cfg, run the Release mock with
test_baseline.cfg, Hipnotic and Rogue, then --check <base>/qconsole.log.
Use --shots for recording references, --retakes to reload every station.
"""
import argparse
from pathlib import Path
import re
from make_vrspillway_map import location, route


def script(shots, retakes):
    yield from ["vr_backend mock", "sv_autosave 0", "vr_mock_fast 1", "vr_fixed_frames 1",
                "vr_mock_eye_size 896" if shots else "vr_mock_eye_size 256",
                "vr_spillpad clear", "vr_scenario spillway", "wait140", "vr_worldui_dump",
                "vr_weather", "vr_spill 1 status", "vr_shootlights_lamps"]

    def shoot():
        return ["vr_eyeshot 1", "wait8"] if shots else []

    def press(panel, label):
        return [f'vr_worldui_point {panel} 0.50 row "{label}"', "wait4", "vr_mock_button main trigger 1",
                "wait6", "vr_mock_button main trigger 0", "wait6", "vr_worldui_point off"]

    # Every physical tablet must identify its own station even with only a subset in the PVS.
    for n, title, _ in route():
        x, y, s = location(n)
        yield from [f"echo DESK{n}", f"setpos {x} {y} 24 0 {90*s} 0", "wait14", "vr_spillpad near"]
        if n in (1, 4, 9, 14, 17, 18, 20, 24, 27, 32):
            yield from shoot()

    yield from ["setpos -1156 -2384 24 0 180 0", "noclip 0", "developer 1",
                "vr_mock_look 25 0", "wait16", "vr_mock_hand off -0.18 1.38 -0.48 70 0 0", "wait10",
                "vr_rigid_place model:progs/vr_spillpad.mdl off -1.4 0 -2.37 0 0 0 0 0 0",
                "+grableft", "vr_mock_button off grip 1", "wait16",
                "vr_mock_hand off -0.18 1.48 -0.54 70 0 0", "wait24", "vr_carry_check", "vr_mock_look 35 0",
                "vr_mock_hand main 0.13 1.49 -0.22 70 0 0", "wait12", "vr_spillpad",
                "vr_mock_button main trigger 1", "wait12", "vr_mock_button main trigger 0", "wait6", "vr_spillpad near"]
    yield from shoot()
    yield from ["vr_mock_hand main", "-grableft", "vr_mock_button off grip 0", "vr_mock_hand off", "vr_mock_look 0 0",
                "setpos -1156 -450 24 0 180 0", "wait24"]
    yield from press(3, "Restock both guns")
    yield from ["setpos -1156 174 24 0 180 0", "wait24"]
    yield from press(4, "Cue lightning")
    yield from ["wait30", "vr_lightning_info"]
    yield from press(4, "Retake (reload map)")
    yield from ["wait140", "vr_scenario where", "vr_spillpad near", "setpos -1056 -2384 24 0 90 0",
                "wait24", "vr_spillpad near", "developer 1"]

    # The 40-unit beam rejects a standing player. The 20-unit duct rejects a regular crouch.
    for name, pos, height, duration in [("stand", -1560, 1.7, 95), ("duck", -1560, 1.0, 110),
                                        ("low", -936, 1.0, 95), ("crawl", -936, 0.35, 680)]:
        yield from [f"echo POSTURE_{name}", f"vr_mock_hand head 0 {height} 0", "wait8",
                    f"setpos -1056 {pos} 24 0 90 0", "wait6", "noclip 0", "wait6",
                    "vr_mock_stick off 0 1", f"wait{duration}", "vr_mock_stick off 0 0", "wait8",
                    "vr_crouch_status", "vr_scenario where"]
    yield from ["vr_mock_hand head", "wait12", "setpos 352 199 24 0 90 0", "wait20",
                "vr_mock_look -29 0", "wait14",
                "vr_test_carve_world cylinder 36 42 2", "vr_mock_look 0 0", "wait230",
                "vr_geomod_water pools", "vr_geomod_water at 352 400 -50"]
    yield from shoot()
    # Cross on the right, from dry ground to the far side. No noclip, grab or teleport.
    yield from ["setpos 440 250 24 0 90 0", "wait10", "noclip 0", "wait10",
                "vr_mock_stick off 0 1", "wait60", "+jump", "wait510", "-jump",
                "vr_mock_stick off 0 0", "wait15", "echo FAR_BANK", "vr_scenario where",
                "setpos 352 848 24 0 90 0", "vr_spill 22 pair", "wait30", "vr_spill 22 status"]
    yield from shoot()
    yield from ["vr_mock_look -33 0", "wait16", "vr_test_carve_world cylinder 36 42 2", "vr_mock_look 0 0",
                "wait260", "vr_geomod_water pools", "vr_geomod_water at 352 1050 -12", "vr_spill 22 status"]
    yield from shoot()
    yield from ["setpos -1056 408 26 0 90 0", "vr_mock_look -89 0", "wait16",
                "vr_test_carve_world cylinder 34 44 2", "wait30", "vr_light_fixtures", "vr_mock_look 0 0",
                "setpos -1056 268 24 0 90 0", "wait30"]
    yield from shoot()
    yield from ["vr_spill 30 reset", "wait140", "setpos 1056 -988 62 0 270 0", "vr_mock_look 60 0",
                "wait18", "vr_test_carve_world cylinder 21 92 2", "wait120", "vr_geomod_water pools",
                "vr_geomodwater_test react", "vr_mock_look 0 0"]
    yield from shoot()
    yield from ["vr_spill 20 reset", "wait140", "setpos 403 -200 24 0 180 0", "wait14",
                "vr_test_carve_world cylinder 28 40 2", "wait160", "vr_geomod_water pools"]
    # Visit all catalogue deliveries and exercise replacements, including both slots of paired encounters.
    for n, actions in {5:"kit", 7:"grunt", 8:"kit scavenge", 9:"wall kit", 10:"zombie", 11:"quad",
                       12:"press", 13:"dog kit", 14:"kit", 15:"kit", 16:"kit lava", 17:"kit", 18:"kit",
                       19:"kit", 20:"kit props", 21:"kit guns", 22:"pair", 23:"grunt kit", 24:"kit",
                       25:"scrag", 26:"elite", 27:"kit sword hammer", 28:"axe", 29:"ogre driller",
                       30:"kit", 31:"kit"}.items():
        for action in actions.split():
            yield from [f"vr_spill {n} {action}", "wait2"]
    yield from ["wait30", "vr_spill 25 status", "vr_spill 26 status", "vr_spill 22 clear", "vr_spill 29 clear",
                "echo SPILLWAY_LOOP", "setpos 1056 -2240 24 0 270 0", "noclip 0", "wait12",
                "+forward", "wait45", "-forward", "wait20", "vr_scenario where"]
    if retakes:
        for i in range(1,33):
            yield from [f"vr_spill {i} reset", "wait140", "vr_scenario where"]
    yield from ["disconnect", "wait", "quit"]


def check(log, retakes):
    expected = [r"WORLDUI panels 32", r"SCNPLACED\|spillway.*hands: main 0, off 0",
                # Each CRT also has three automatically identified luminous regions.
                r"Spillway 1: starting holsters 0 0", r"qsp_scope +64x64: 4 lamps", r"qsp_meter +64x64: 6 lamps",
                r"vr_lightning_info: 1 strikes", r"Spillway 4: Super Nailgun", r"off hand holds .*vr_spillpad",
                r"page 1 checked 1 screens \d+ pointed [1-9]\d* target 0",
                r"SCNWHERE\|start -1056 112 24 90[\s\S]*Local tablet 5 Cloudburst checked 0[\s\S]*Local tablet 1 Wall run checked 1",
                r"geomodwater: pool kind -3 level -[0-9]+\.", r"geomodwater_at: \(352\.0 400\.0 -50\.0\).*now=-3",
                r"geomodwater_at: \(352\.0 1050\.0 -12\.0\).*now=-5", r"sky hole \d+: light at -1056 ",
                r"Spillway 8: Armed Grunt: Fists", r"Spillway: three rounds loaded", r"Spillway 9: Crucified Zombie",
                r"Spillway 12: press cycled", r"Spillway 13: dog infection", r"Spillway 14: Dagger", r"Spillway 14: Bayonet",
                r"Spillway 16: DoE Lava Nails", r"Spillway 25: plate mask [1-9]", r"Spillway 27: Armed Grunt: Hunter Ogre",
                r"Spillway 26: monster_army health 45", r"Spillway 26: monster_army health 30",
                r"Spillway 22: monster_army health -", r"Spillway 22: cleared", r"Spillway 29: cleared", r"obsidian=[1-9]\d* reactions=[1-9]",
                r"vr_geomodwater_test: 6 passed, 0 failed", r"SPILLWAY_LOOP[\s\S]*SCNWHERE\|start -1056 -23\d+ 24 "]
    for n, title, _ in route():
        expected.append(fr"Local tablet {n} {re.escape(title)} checked 0")
        expected.append(fr'WORLDUI {n-1} page "{n}  {re.escape(title)}"')
        if retakes:
            x,y,s = location(n)
            expected.append(fr"SCNWHERE\|start {x} {y} 24 ")
    errors = [f"missing {s}" for s in expected if not re.search(s, log)]
    far = re.search(r"FAR_BANK\s+SCNWHERE\|start \d+ (\d+) ([-\d]+)", log)
    if not far or int(far[1]) < 554 or int(far[2]) < 24:
        errors.append("did not get out of the flood lock on the far bank")
    for case, limit, passed in [("stand",-1524,False), ("duck",-1464,True), ("low",-900,False), ("crawl",-752,True)]:
        match = re.search(fr"POSTURE_{case}[\s\S]*?SCNWHERE\|start -1056 (-?\d+)", log)
        if not match or (int(match[1]) > limit) != passed:
            errors.append(f"{case} failed at {match[1] if match else 'unknown'}")
    errors += re.findall(r"^.*(?:Spillway: could not|Unknown command|Host_Error|not started:).*$", log, re.M)
    if errors:
        raise SystemExit("\n".join(errors))
    print(f"Spillway: {len(expected)+5} checks passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--cfg", type=Path)
    mode.add_argument("--check", type=Path)
    parser.add_argument("--shots", action="store_true")
    parser.add_argument("--retakes", action="store_true")
    args = parser.parse_args()
    if args.cfg:
        with args.cfg.open("w", encoding="ascii") as f:
            for cmd in script(args.shots, args.retakes):
                f.write("wait\n"*int(cmd[4:]) if cmd.startswith("wait") and cmd[4:] else cmd+"\n")
    else:
        check(args.check.read_text(errors="replace"), args.retakes)
