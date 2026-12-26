"""Quake VR's benchmark scenarios: scripts, summaries and comparisons (docs/vr-port/BENCHMARKS.md).

    python qvrbench.py list [--group G]                       the scenarios, their groups and what each stresses
    python qvrbench.py script <scenario> --out <cfg> [opts]  the scenario's console script (bench.sh execs it)
    python qvrbench.py summarize <results dir>              summary.csv / summary.md over the runs in it
    python qvrbench.py compare <baseline dir> <new dir>     per-scenario deltas, flagged past the noise
    python qvrbench.py validate <results dir>               each scenario ran, wrote its JSON, and set up the same
                                                            counts in every repeat (determinism)
    python qvrbench.py brief <run.json>                     one line of a run
    python qvrbench.py loads <results dir>                  the map loads by phase, the window parts (marks)

A scenario is a fixed map and view (setpos and the mock head's look), a fixed random seed (vr_bench_seed before the
map and before the set-up, vr_particle_seed), a set-up of existing test commands (vr_physics_spawn, vr_physics_bigpile,
vr_light_test, vr_particle_test, ...), a warm-up, then a measured window of a fixed number of frames recorded by the
engine's vr_bench_begin (one JSON per run in <gamedir>/profile/bench/<tag>.json). The game's clock is fixed
(vr_fixed_frames: every frame the same game time), so the simulation is the same at any speed: bench.sh runs it paced
like a headset (-RealTime, host_maxfps = --hz) for timings, or unpaced (fast mode) for validation.
"""
import argparse
import csv
import json
import math
from pathlib import Path
import random
import statistics
import sys


def waits(n):
    return ["wait"] * int(n)


# The firing range: the spawn looks down the range (-x); the old perf suite's fixtures (perf_suite.py, git history) are round it.
RANGE = "vrfiringrange"
MIXED = ("monster_army", "monster_ogre", "monster_knight", "monster_wizard")

# Tours: waypoints of the custom maps (bsp_waypoints.py: the spawn, then pickups spread over the map; x y z yaw).
TOURS = {
    "warden": [(-2128, -2208, -2000, 30), (-258, -2110, -1488, 90), (-552, -1584, -1640, 1), (-1128, -1112, -232, 1),
               (-992, -1088, 24, 1), (-1824, -1536, 48, 0)],
    "apsp3": [(672, 2912, -240, 270), (-384, -896, -936, 0), (744, -820, -872, 3), (232, 1536, -1608, 3),
              (1392, -432, -136, 356), (424, -920, -488, 350)],
    "ad_grendel": [(-576, 0, 112, 360), (0, 1024, 152, 0), (-520, 568, 1000, 0), (720, -1608, 584, 0),
                   (-2320, -80, 248, 0), (-552, -272, 1152, 0)],
    "ad_soltower1e": [(0, 416, 176, 270), (0, 480, 1328, 0), (712, 280, 600, 0), (-728, 120, 856, 0),
                      (768, 8, 920, 0), (368, 96, 600, 0)],
    "basetohell": [(-16, 0, 56, 0), (-56, 128, 24, 0), (2272, -88, 88, 0), (1728, 960, -808, 0),
                   (1888, -144, 184, 0), (1424, -176, -1224, 0)],
    "vanisch01": [(448, -328, 104, 225), (732, -640, 64, 0), (916, -436, 74, 180), (1056, -1072, 104, 0),
                  (1268, -832, 444, 90), (112, -912, 408, 0)],
}
# Dawn of the Machine (MG3, owned rerelease data, `vr_campaign_native mg3`): its three heaviest maps (BSP size, monsters
# at skill 2 with the deferred ones brought in: map1 107, map2 218, secret2 166), their tours from bsp_waypoints.py on
# the PAK's BSPs. Group `mg3` (also in `all`: without the owned data those runs fail to load the map).
MG3_TOURS = {
    "map1": [(-608, 2928, 40, 255), (-408, -904, 56, 90), (840, 1636, 88, 0), (-160, -624, -88, 90),
             (704, -1664, -120, 0), (1552, 1328, -8, 0)],
    "map2": [(144, -2432, 816, 180), (-256, -1844, 824, 0), (1720, -944, 88, 0), (500, -1676, 792, 0),
             (3092, -1324, 664, 0), (80, -3104, 504, 0)],
    "secret2": [(-1376, -912, -224, 90), (-3792, 1808, 536, 0), (-1680, 64, 856, 0), (-1600, 2272, 120, 0),
                (32, 2160, -568, 270), (-224, -3432, -1496, 0)],
}
MG3 = ["vr_campaign_native mg3", "skill 2"]  # (before the map: the campaign's folders, Hard's full population)
TOUR_SOURCES = {"warden": "author's checkout quakevr/maps (not in git)", "apsp3": "author's checkout quakevr/maps (not in git)",
                "ad_grendel": "Map Library package", "ad_soltower1e": "Map Library package",
                "basetohell": "Map Library package", "vanisch01": "Map Library package"}


class Scenario:
    """map None: no map before the window (a loading scenario's cold load is the process's first). frames: the
    window's own length, whatever --frames says (a fixed sequence of events; 0: as long as the body, vr_bench_end ending
    it). loads: the map loads its window must record (validate checks them)."""
    def __init__(self, name, groups, stresses, map, purpose, pos=None, look=(0, 0), setup=(), body=None, warm=180,
                 base="qbase", flat=False, hostile=False, header=(), motion=None, load_wait=120, frames=None, loads=0,
                 scene=None):
        self.name, self.groups, self.stresses, self.map, self.purpose = name, groups, stresses, map, purpose
        self.scene = scene  # a quakevr/scenarios/<scene>.txt (vr_scenario: its map loaded, its spawns placed) for `map`
        self.pos, self.look, self.setup, self.body, self.warm = pos, look, list(setup), body, warm
        self.base, self.flat, self.hostile, self.header, self.motion = base, flat, hostile, list(header), motion
        self.load_wait, self.frames, self.loads = load_wait, frames, loads


def blasts_every(interval, cmd):
    """A body: `cmd(i, rng)` every `interval` frames, for the whole window."""
    def body(frames):
        rng = random.Random(7)
        out = []
        for i in range(math.ceil(frames / interval)):
            out += cmd(i, rng) + waits(interval)
        return out
    return body


def tour_body(points):
    """A body: each waypoint in turn, looking four ways (setpos's yaw, +90, +180, +270), an equal share of the frames."""
    def body(frames):
        views = [(p, k) for p in points for k in range(4)]
        share = max(1, frames // len(views))
        out = []
        for (x, y, z, yaw), k in views:
            out += [f"setpos {x} {y} {z} 0 {(yaw + 90 * k) % 360} 0"] + waits(share)
        return out
    return body


def events(*evs):
    """A body: at each (frame, label, commands) a vr_bench_mark of the label, then the commands; the frames between
    waited. The JSON's "marks" then give each part's worst and mean frame (the last part runs to the window's end)."""
    def body(frames):
        out, t = [], 0
        for at, label, cmds in evs:
            out += waits(at - t) + [f"vr_bench_mark {label}"] + list(cmds)
            t = at
        return out
    return body


def loads_body(cmds, each=150):
    """A body: each (label, command) a map load then `each` frames (the second after it and more); marked
    (vr_bench_mark), the new map's monsters kept still (notarget, once the player is there). The window is the body's
    (frames=0): a load's frames (the VR runtime's loading frames among them) are not known in advance. (Two frames
    first: the load is not in vr_bench_begin's own frame, which is not recorded.)"""
    def body(frames):
        out = waits(2)
        for label, cmd in cmds:
            out += [f"vr_bench_mark {label}", cmd] + waits(10) + ["god 1", "notarget 1"] + waits(each - 10)
        return out
    return body


# The rigged monsters by the firing range's dispenser number (vr_test_spawn; tarbaby 11 has no limbs).
RIGGED = [(0, "army"), (1, "ogre"), (2, "zombie"), (3, "shambler"), (4, "wizard"), (5, "knight"), (6, "hknight"),
          (7, "dog"), (8, "enforcer"), (9, "demon"), (10, "shalrath"), (12, "gremlin"), (13, "scourge"), (14, "mummy")]


def first_cuts_body(frames):
    """Each rigged kind spawned ahead (impulse 241), then killed by a slash at a limb (vr_limb_test 4) 25 frames later;
    then all again: marks spawn<round>_<kind> and cut<round>_<kind>, so the first cut of each kind (its limb models,
    its ragdoll's first use) shows as that part's worst frame, and the second round is the same cut warm."""
    out = []
    for rnd, dist in ((1, 90), (2, 150)):
        for i, (k, name) in enumerate(RIGGED):
            out += [f"vr_mock_look 0 {(i * 25 + (rnd - 1) * 12) % 360}", f"vr_test_spawn_dist {dist}", f"vr_test_spawn {k}",
                    f"vr_bench_mark spawn{rnd}_{name}", "impulse 241"] + waits(25)
            out += [f"vr_bench_mark cut{rnd}_{name}", "vr_limb_test 4"] + waits(35)
    return out


GORE = ["vr_ragdoll 1", "vr_gore_test_crowd 1024"]  # (the crowd tests: every monster at once, one line)
GRUNTS = ("monster_army",)
CROWD_MIX = ("monster_army", "monster_knight", "monster_enforcer", "monster_ogre")


def spawn_grid(count, kinds, x0=180, dx=48, per_row=8, dy=48):
    return [f"vr_physics_spawn {kinds[i % len(kinds)]} {x0 + (i // per_row) * dx} {(i % per_row - (per_row - 1) / 2) * dy:g}"
            for i in range(count)]


def punch_motion(seconds):
    """vr_mock_play keyframes: both hands jabbing forward in turn (0.6 s a jab each, the off hand half a beat later)."""
    lines = []
    t = 0.0
    while t < seconds:
        for hand, x, dt in (("main", 0.2, 0.0), ("off", -0.2, 0.3)):
            lines += [f"{t + dt:.3f} {hand} {x} 1.25 -0.25 0 0 0", f"{t + dt + 0.12:.3f} {hand} {x} 1.35 -0.72 0 0 0",
                      f"{t + dt + 0.3:.3f} {hand} {x} 1.25 -0.25 0 0 0"]
        t += 0.6
    return "\n".join(lines) + "\n"


def climb_motion(seconds):
    """vr_mock_play keyframes: both hands on vrclimb's long ledge, four shimmy strokes left and four back (climb_plays.py
    shimmy close, 2 cm drift, 1 cm wobble), then hanging there (its final let-go dropped) for the rest of the run."""
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "climb"))
    import climb_plays
    lines, _ = climb_plays.shimmy(True, 0.02, 0.01, hy=1.52)  # (the ledge 1.52 m up: the mock body as the bench sets it)
    for cmd in (" cmd -graboff", " cmd -grabmain"):
        last = max(i for i, x in enumerate(lines) if x.endswith(cmd))
        del lines[last]
    return "\n".join(lines) + "\n"


def scenarios():
    s = []
    add = lambda *a, **k: s.append(Scenario(*a, **k))
    # ---- idle: nothing going on
    add("idle_e1m1", ["idle", "core"], "baseline: an id map, monsters asleep, no effects", "e1m1",
        "The floor every other scenario adds to: E1M1's start, nothing moving (notarget), both eyes drawn.")
    add("idle_e1m1_flat", ["idle", "flat"], "baseline, flat (no headset): one 960x540 view", "e1m1",
        "The same view in flat mode (vr_enabled 0): what the desktop game costs, and the VR overhead by difference.",
        flat=True)
    add("idle_e1m1_qrp", ["idle", "textures"], "baseline with the QRP texture pack (high-res textures)", "e1m1",
        "idle_e1m1 on the QRP base: texture memory and sampling cost of the replacement pack.", base="qrp")
    add("idle_range", ["idle", "core"], "Quake VR's own populated map: props, boards, signs", RANGE,
        "The firing range at its spawn: Quake VR's content (props, text boards, decals) without action.")
    add("idle_start_flat", ["idle", "flat"], "the hub in flat mode", "start",
        "The start map's hall in flat mode (its teleporters in view), for the flat build's own baseline.", flat=True)
    # ---- teleporters
    add("teleporter_start", ["teleporters", "core"], "a teleporter's portal view: destination drawn per eye", "start",
        "Looking through the episode teleporter from its doorway: the destination scene, lights and entities per eye.",
        pos="544 1320 24 0 90 0")
    add("teleporter_start_off", ["teleporters", "control"], "control: the same view, teleporters off", "start",
        "teleporter_start with vr_teleporters 0: the portal's whole cost by difference.",
        pos="544 1320 24 0 90 0", setup=["vr_teleporters 0"])
    add("teleporter_start_flat", ["teleporters", "flat"], "a teleporter's portal view in flat mode", "start",
        "teleporter_start in flat mode.", pos="544 1320 24 0 90 0", flat=True)
    add("teleporter_ai_24", ["teleporters", "combat"], "24 grunts seeing and shooting through a teleporter (portal AI)",
        "start", "Monsters' one-hop portal perception and fire across the gate (the perf suite's portal_enemies).",
        pos="544 1320 24 0 90 0", hostile=True,
        setup=waits(3) + [f"vr_physics_spawn monster_army {320 + (i // 4) * 40} {(i % 4 - 1.5) * 24:g}" for i in range(24)]
        + waits(30) + ["vr_portals_ai_test 1"] + waits(2) + ["vr_portals_ai_test 12"], warm=90)
    # Gates within gates (vr_portals_recursion): vrteleporters' loop, T's west gate 40 units out filling the view (its
    # view sees the far loop gate and T's north gate: archive/ROUND21.md "Gates within gates", the cost per level).
    for r in range(4):
        add(f"teleporter_loop_r{r}", ["teleporters", "recursion"] + (["core"] if r == 2 else []),
            f"gates within gates, vr_portals_recursion {r}", "vrteleporters",
            f"vrteleporters' loop gate filling the view (it shows itself and T's north gate) at vr_portals_recursion {r}: "
            "each level's views by difference.", pos="-1560 560 24 0 180 0", setup=[f"vr_portals_recursion {r}"])
    # ---- combat
    add("combat_48", ["combat", "core"], "48 mixed monsters fighting you and each other", RANGE,
        "Grunts, ogres, knights and scrags against a god-mode player: AI, traces, missiles, gore, decals, sounds.",
        hostile=True, setup=spawn_grid(48, MIXED), warm=90)
    add("ai_crowd_64", ["combat", "server"], "64 monsters' AI and movement, models not drawn", RANGE,
        "The server's side alone: 64 awake monsters chasing and shooting (r_drawentities 0, looking up): AI, "
        "movetogoal, traces, QuakeC; the rendering left out.", hostile=True, look=(-60, 0),
        setup=spawn_grid(64, MIXED) + ["r_drawentities 0"], warm=90)
    add("ai_crowd_64_quakeai", ["combat", "control"], "control: ai_crowd_64 with Quake's own AI (stealth off)", RANGE,
        "ai_crowd_64 with vr_ai_enhanced 0 (no stealth senses, noise, investigation): the enhanced AI's server cost "
        "by difference.", hostile=True, look=(-60, 0),
        setup=["vr_ai_enhanced 0"] + spawn_grid(64, MIXED) + ["r_drawentities 0"], warm=90)
    add("combat_48_spectator", ["combat", "features"], "combat_48 with the spectator camera (a third view)", RANGE,
        "combat_48 with vr_window_view 2 (the recording camera drawn every frame): the spectator view's cost.",
        hostile=True, setup=spawn_grid(48, MIXED) + ["vr_window_view 2", "vr_spectator_rate 1"], warm=90)
    add("combat_48_bullettime", ["combat", "features"], "combat_48 in bullet time (slowed world, its effects)", RANGE,
        "combat_48 with bullet time running all through: the time scale, the slowed sounds and the colour pass.",
        hostile=True, setup=spawn_grid(48, MIXED) + ["vr_bullettime_duration 600", "vr_bullettime_recharge 0.1",
                                                     "vr_bullettime"], warm=90)
    add("bullettime_trails_64", ["vfx", "features"], "bullet time's distortion trails, 64 at once across the view", RANGE,
        "vr_bullettime_trails_test 8 shots across the view every 10 frames in bullet time: the trails' pool (64) full, "
        "their ribbons, the scene's copy and the bend (vr_bttrails.cpp).",
        setup=["vr_bullettime_duration 600", "vr_bullettime_recharge 0.1", "vr_bullettime"], warm=60,
        body=blasts_every(10, lambda i, r: ["vr_bullettime_trails_test 8 20 96"]))
    add("melee_punch_8", ["combat", "melee"], "8 grunts at arm's length, both hands jabbing (melee)", RANGE,
        "Scripted jabs (vr_mock_play, no recorded takes needed) into a ring of grunts: the melee and hit systems, "
        "knockdowns, wounds.", hostile=True, setup=[f"vr_physics_spawn monster_army 40 {(i - 3.5) * 14:g}" for i in range(8)],
        motion=punch_motion, warm=30)
    # ---- climbing
    add("climb_shimmy", ["climb"], "both hands hanging from a ledge, shimmying along it", "vrclimb",
        "vrclimb's long ledge: both hands take it, shimmy four strokes each way, then hang (climb_motion): the climb's "
        "grips and hang every frame (VR_ClimbPreThink, VR_ClientClimb).", pos="78 176 24 0 0 0",
        setup=["noclip"], motion=climb_motion, warm=30)
    # ---- physics
    add("props_500_active", ["physics", "core"], "500 mixed props blasted every second (Box3D awake)", RANGE,
        "vr_physics_bigpile mixed 500 with a blast every 90 frames: Box3D step, write-back, prop rendering.",
        setup=["vr_physics_bigpile mixed 500"], warm=10,
        body=blasts_every(90, lambda i, r: ["vr_physics_blast 130 -556 40 80"]))
    add("props_500_settled", ["physics"], "500 mixed props asleep", RANGE,
        "The same pile left to settle (900 frames): what sleeping bodies still cost.",
        setup=["vr_physics_bigpile mixed 500"], warm=900)
    add("ragdolls_32_active", ["physics", "core"], "32 ragdolls tossed by blasts", RANGE,
        "32 grunts killed by blasts (vr_ragdoll_max 32), then blasted every 90 frames: ragdoll joints, gore.",
        setup=["vr_ragdoll_max 32"] + spawn_grid(32, ("monster_army",), x0=100, dy=40) + waits(30)
        + [f"vr_physics_blast {216 - row * 48} {-556 - side} 40 60" for row in range(4) for side in (-120, -40, 40, 120)],
        warm=10, body=blasts_every(90, lambda i, r: ["vr_physics_blast 130 -556 40 20"]))
    add("ragdolls_32_settled", ["physics"], "32 ragdolls at rest", RANGE,
        "The same ragdolls left to settle.", setup=["vr_ragdoll_max 32"] + spawn_grid(32, ("monster_army",), x0=100, dy=40)
        + waits(30) + [f"vr_physics_blast {216 - row * 48} {-556 - side} 40 60" for row in range(4) for side in (-120, -40, 40, 120)],
        warm=900)
    # ---- effects
    add("particles_dense", ["vfx", "core"], "dense smoke/blood/big smoke 64 units ahead (overdraw)", RANGE,
        "80 particles of smoke, blood or big smoke every 4 frames plus small blasts: particle fill rate, the "
        "retro particle path.", body=blasts_every(4, lambda i, r: [
            f"vr_physics_blast {316 - r.uniform(90, 300):.0f} {-556 + r.uniform(-150, 150):.0f} 40 1",
            f"vr_particle_test {(4, 1, 11)[i % 3]} 80"]))
    add("explosions_3s", ["vfx"], "3 explosions a second with incandescent debris", RANGE,
        "vr_explosion_debris_test every 24 frames: explosion sprites, debris chunks and their lights.",
        body=blasts_every(24, lambda i, r: ["vr_explosion_debris_test normal"]))
    add("explosions_storm", ["vfx", "physics"], "18 explosions a second (debris, lights, shake)", RANGE,
        "vr_explosion_debris_test every 4 frames: the debris pool full, many short lights.",
        body=blasts_every(4, lambda i, r: ["vr_explosion_debris_test normal"]))
    add("explosions_storm_bullettime", ["vfx", "features"], "explosions_storm in bullet time", RANGE,
        "explosions_storm with bullet time running all through (its look, the slowed debris; the distortion trails' "
        "cost when there are no projectiles).",
        setup=["vr_bullettime_duration 600", "vr_bullettime_recharge 0.1", "vr_bullettime"],
        body=blasts_every(4, lambda i, r: ["vr_explosion_debris_test normal"]))
    rng = random.Random(11)
    shots = [f"vr_physics_fire 10 {316 - rng.uniform(60, 320):.0f} {-556 + rng.uniform(-200, 200):.0f} -40" for _ in range(1400)]
    add("decals_1024_stream", ["vfx", "core"], "1024 bullet marks kept, new shots streaming in", RANGE,
        "1400 pellets fill the 1024-mark pool, then a shot every 4 frames: decal insertion, the world decal grid.",
        setup=["vr_decal_max 1024", "vr_explosion_debris 0"] + [x for sh in shots for x in (sh, "wait")] + ["vr_decal_count"],
        warm=30, body=blasts_every(4, lambda i, r: [shots[i % len(shots)]]))
    add("decals_blood_4096", ["vfx"], "4096 large blood marks", RANGE,
        "vr_decal_stress fills a 4096-mark pool with large blood marks, then adds one every 4 frames.",
        setup=["vr_decal_max 4096", "vr_particles 0", "vr_decal_life 1200"] + [x for _ in range(96) for x in ("vr_decal_stress 64 128", "wait")]
        + ["vr_decal_count"], warm=30, body=blasts_every(4, lambda i, r: ["vr_decal_stress 1 128"]))
    # A corpse cut apart in one place: 768 blood marks piled on one spot of the floor (64 units across, 96 ahead), looked
    # at. Each pixel there walks its grid bucket's list: vr_decal_bucket_max long at most (32 shipped, 255 before).
    pile = ["vr_decal_max 768", "vr_particles 0", "vr_decal_life 1200"] + [
        x for _ in range(12) for x in ["vr_decal_stress 64 32 cluster"] + waits(12)] + ["vr_decal_count"]
    for cap in (32, 255):
        add("decals_pile" + ("" if cap == 32 else f"_{cap}"), ["vfx"], f"768 blood marks on one spot, {cap} a bucket",
            RANGE, f"768 blood marks piled on one spot of the floor, looked at; vr_decal_bucket_max {cap}.",
            look=(35, 0), setup=[f"vr_decal_bucket_max {cap}"] + pile)
    add("torches_32", ["vfx", "lights"], "32 wall torches: fire particles and flickering lights", RANGE,
        "32 more wall torches (35 emitters): fire particles, their lights.",
        setup=["vr_walltorch 1", "vr_fire_particles 1"] + [f"vr_physics_spawn light_torch_small_walltorch {96 + (i // 8) * 48} {(i % 8 - 3.5) * 40:g}" for i in range(32)])
    # ---- gore: crowds dismembered at once (the limb and head tests on every monster: vr_gore_test_crowd), the limbs
    # lying about, the first cut of each kind. Marks: before, the blow's frames, after (the parts falling).
    blow = lambda *cmds: events((0, "before", []), (10, "blow", cmds), (16, "after", []))
    add("gore_slash_32", ["gore", "core"], "32 grunts each killed by a slash at a limb in one frame", RANGE,
        "vr_limb_test 4 on 32 grunts at once (vr_gore_test_crowd): 32 limbs cut off, 32 ragdolls made, blood; then "
        "the bodies and limbs falling.", setup=GORE + ["vr_ragdoll_max 32", "vr_limbs_max 64"]
        + spawn_grid(32, GRUNTS, x0=100, dy=40), warm=60, body=blow("vr_limb_test 4"))
    add("gore_dismember_16", ["gore"], "16 grunt corpses cut apart at once (every limb and the head)", RANGE,
        "16 grunts killed by a slash at a limb in the set-up and left to settle; then vr_limb_test 3 on all of them in "
        "one frame (whole limbs, then the head: ~80 parts thrown).", setup=GORE + ["vr_ragdoll_max 32", "vr_limbs_max 128"]
        + spawn_grid(16, GRUNTS, x0=100, dy=48) + waits(30) + ["vr_limb_test 4"], warm=300, body=blow("vr_limb_test 3"))
    add("gore_blast_crowd_32", ["gore", "physics"], "4 rockets' blasts in a crowd of 32 (limbs popped)", RANGE,
        "32 grunts, knights, enforcers and ogres; four 120-damage explosions among them in one frame "
        "(vr_physics_blast): kills, limbs popped near each blast, gibs, ragdolls.",
        setup=GORE + ["vr_ragdoll_max 32", "vr_limbs_max 64"] + spawn_grid(32, CROWD_MIX, x0=100, dy=40),
        warm=60, body=blow(*[f"vr_physics_blast {x} {y} 40 120" for x in (192, 96) for y in (-636, -476)]))
    for g, what in ((1, "their limbs besides Quake's gibs"), (2, "their limbs instead of the meat gibs"),
                    (0, "Quake's gibs only (control)")):
        add(f"gore_gib_limbs{g}_24", ["gore"] + (["control"] if g == 0 else []), f"24 grunts gibbed at once: {what}",
            RANGE, f"vr_limb_test 10 on 24 grunts in one frame with vr_gib_limbs {g}: {what}.",
            setup=GORE + [f"vr_gib_limbs {g}", "vr_limbs_max 128"] + spawn_grid(24, GRUNTS, x0=100, dy=40), warm=60,
            body=blow("vr_limb_test 10"))
    add("gore_headpop_24", ["gore"], "24 heads popped at once (super shotgun headshots)", RANGE,
        "vr_decap_test 14 on 24 grunts in one frame (a super shotgun blast at each head at health 1; vr_decap_pop_roll 0: "
        "every head pops): head gibs, brains, blood.", setup=GORE + ["vr_decap_pop_roll 0"]
        + spawn_grid(24, GRUNTS, x0=100, dy=40), warm=60, body=blow("vr_decap_test 14"))
    limbs64 = ["vr_ragdoll 1", "vr_limbs_max 64", "vr_physics_spawn monster_army 90 0"] + waits(20) + ["vr_limb_test 11"]
    add("gore_limbs_64", ["gore", "physics"], "64 cut-off limbs lying about (Most Limbs 64)", RANGE,
        "vr_limb_test 11 with vr_limbs_max 64: 128 limbs thrown, the 64 newest kept; left to land and settle: what "
        "many limbs lying about cost.", setup=limbs64, warm=400)
    add("gore_limbs_cap", ["gore", "physics"], "128 limbs thrown every half second over a cap of 64", RANGE,
        "gore_limbs_64, then vr_limb_test 11 every 45 frames: 128 more thrown each time, the oldest removed past "
        "Most Limbs (the cap's churn).", setup=limbs64, warm=120,
        body=blasts_every(45, lambda i, r: ["vr_limb_test 11"]))
    add("gore_first_cuts", ["gore"], "the first limb cut of each of 14 monster kinds, then each again (hitches)", RANGE,
        "Each rigged kind spawned ahead and slashed at a limb 25 frames later, twice round (marks spawn1_<kind>, "
        "cut1_<kind>, ... cut2_<kind>): the first cut's worst frame against the second's (limb models made, ragdoll "
        "first used: whatever the build does at the first cut).", setup=GORE[:1] + ["vr_gore_test_crowd 400",
        "vr_ragdoll_max 32", "vr_limbs_max 64"], warm=30, frames=0, body=first_cuts_body)
    # ---- lights
    add("lights_32", ["lights", "core"], "32 overlapping shadow-casting dynamic lights", RANGE,
        "vr_light_test x32 ahead: dynamic lights, their shadow maps (vr_shadow_dlights' slots), lit models.",
        setup=[f"vr_light_test 400 120 {48 + i * 12}" for i in range(32)])
    add("lights_32_noshadows", ["lights", "control"], "control: the same lights, shadows off", RANGE,
        "lights_32 with vr_shadow_dlights 0 and vr_shadow_maplights 0: the shadows' share.",
        setup=[f"vr_light_test 400 120 {48 + i * 12}" for i in range(32)] + ["vr_shadow_dlights 0", "vr_shadow_maplights 0"])
    add("flashlight_e1m1", ["lights", "features"], "the flashlight on, casting shadows, over monsters", "e1m1",
        "E1M1's start with the flashlight in the off hand, on and pointed ahead (its spot light's shadow tile: shadow_dlights 1).",
        setup=["vr_flashlight 1", "vr_flashlight_shadows 1", "vr_flashlight_give left", "wait", "vr_flashlight_toggle", "vr_mock_hand off -0.2 1.3 -0.35 0 0 0"])
    # (vr_shadow_maplights' cost: run these with --settings files setting it to 0, 2, 3, 4)
    add("maplights_vrstart", ["lights", "maplights"], "vrstart's campaign terrace: braziers, torches, the teleporter", "vrstart",
        "By the terrace's west brazier facing the Quake lectern (setpos -1360 -330 136): flames' shadowed lights, map lights.",
        pos="-1360 -330 136 0 78 0")
    add("maplights_e2m1", ["lights", "maplights"], "E2M1's start: a dense id map's lights", "e2m1",
        "E2M1's start, nothing moving (notarget): the map lights near (vr_shadow_maplights) shadowing the player's body.")
    # ---- liquids and surfaces
    add("water_range_surface", ["liquids"], "a large water surface from above (refraction, warp)", RANGE,
        "Standing at the firing range's pool, looking down at the water.", pos="612 474 2 30 0 0")
    add("water_range_under", ["liquids"], "underwater (r_waterwarp, the underwater pass)", RANGE,
        "Under the firing range's pool (setpos 600 450 -150).", pos="600 450 -150 0 0 0")
    add("slime_e1m1", ["liquids"], "beside E1M1's slime pool", "e1m1",
        "At round 21's slime test spot (setpos 200 2820 -60: the pool and two grunts in view; not under the surface).",
        pos="200 2820 -60 0 0 0")
    add("lava_e1m7", ["liquids"], "E1M7's lava, light from below", "e1m7", "Facing E1M7's lava (setpos -50 48 20).",
        pos="-50 48 20 0 0 0")
    add("parallax_e1m1_qrp", ["textures"], "parallax occlusion on QRP's walls at grazing angles", "e1m1",
        "QRP base, parallax steps 32, looking along a wall: the parallax shader's worst case.",
        base="qrp", look=(0, 60), setup=["vr_parallax 1", "vr_parallax_steps 32", "vr_normalmaps 1"])
    add("parallax_e1m1_qrp_off", ["textures", "control"], "control: the same view, parallax off", "e1m1",
        "parallax_e1m1_qrp with vr_parallax 0.", base="qrp", look=(0, 60), setup=["vr_parallax 0"])
    # ---- menus and loading
    add("menu_open_e1m1", ["features"], "the VR menu open over E1M1 (text panels)", "e1m1",
        "idle_e1m1 with the VR settings menu open: the 3D text and panels' cost.", setup=["menu_vr"], warm=60)
    # Map loads (the JSON's "loads": each one's total from its command to its first frame drawn, its stages and its
    # kinds of work, the worst frame of the second after it). No map before the window: the first load is the process's
    # first of that map (cold: the engine's caches empty; the OS's file cache as it is); the second the same map again
    # (warm: the models and their skins kept); restart the server's own reload. Frames unpaced (host_maxfps 0) so the
    # load's frames hold no frame cap's waits.
    LOADS = ["host_maxfps 0"]
    add("load_e1m1", ["loading", "core"], "E1M1 loaded cold, again warm, then restarted (map load times)", None,
        "`map e1m1` with nothing loaded before (cold), `map e1m1` again (warm), `restart`: each load's stages "
        "(BSP, lightmaps, textures, models, QuakeC spawn, VR prepare, first frame) and the second after it.",
        setup=LOADS, warm=30, body=loads_body([("cold", "map e1m1"), ("warm", "map e1m1"), ("restart", "restart")]), loads=3, frames=0)
    add("load_e1m1_qrp", ["loading", "textures"], "E1M1 loaded cold and warm on QRP (external textures, normal maps)",
        None, "load_e1m1's cold and warm loads on the QRP base: the replacement textures' and their material maps' share.",
        base="qrp", setup=LOADS, warm=30, body=loads_body([("cold", "map e1m1"), ("warm", "map e1m1")]), loads=2, frames=0)
    for suffix, flat in (("", False), ("_flat", True)):
        add(f"load_session_qrp{suffix}", ["loading", "textures"] + (["flat"] if flat else []),
            "a session's first maps on QRP: the hub cold, then E1M1 and E1M2 by changelevel"
            + (", flat" if flat else ""), None,
            "`map start` (cold), `changelevel e1m1`, `changelevel e1m2`, `changelevel e1m1` (back: its images "
            "decoded before, vr_image_cache): a play session's loads (each map new but the last) on the QRP base, and "
            "the frames after each (the hub's portals in its first view)." + (" Flat mode (vr_enabled 0)." if flat else ""),
            base="qrp", flat=flat, setup=LOADS, warm=30,
            body=loads_body([("start", "map start"), ("e1m1", "changelevel e1m1"), ("e1m2", "changelevel e1m2"),
                ("back", "changelevel e1m1")]), loads=4, frames=0)
    add("load_e4m7", ["loading"], "E4M7, id's biggest BSP, loaded cold and warm", None,
        "`map e4m7` cold, then again: the largest of id's maps (1.5 MB BSP).", setup=LOADS, warm=30,
        body=loads_body([("cold", "map e4m7"), ("warm", "map e4m7")]), loads=2, frames=0)
    add("load_hip1m1", ["loading"], "a campaign switch: Scourge of Armagon's first map, again, then back to E1M1", None,
        "`map hip1m1` from Quake's campaign (its game folders rebuilt: the campaign stage), again (no switch), then "
        "`map e1m1` (the switch back).", setup=LOADS, warm=30,
        body=loads_body([("switch", "map hip1m1"), ("warm", "map hip1m1"), ("back", "map e1m1")]), loads=3, frames=0)
    add("load_changelevel", ["loading"], "in-game level changes: E1M1 to E1M2 and back (changelevel)", "e1m1",
        "`changelevel e1m2` from E1M1 (the in-game path: spawn parms kept), then `changelevel e1m1` (its models "
        "warm); each load and the second after it (first-use hitches).", setup=LOADS, warm=60,
        body=loads_body([("e1m2", "changelevel e1m2"), ("e1m1", "changelevel e1m1")]), loads=2, frames=0)
    add("load_vrstart", ["loading", "maps"], "vrstart, the island hub (an 18 MB BSP2), loaded cold, warm, restarted",
        None, "`map vrstart` with nothing loaded before (cold: the world's hulls compiled, its liquids' wave mesh "
        "made), `map vrstart` again (warm: the hulls kept, vr_hull_keep), `restart`: the biggest map we ship. (It was "
        "load_vrstart, the island's name until 2026-10-07.)",
        setup=LOADS, warm=30, body=loads_body([("cold", "map vrstart"), ("warm", "map vrstart"),
            ("restart", "restart")]), loads=3, frames=0)
    for m in ("warden", "ad_grendel"):
        add(f"load_{m}", ["loading", "maps"], f"the custom map {m} loaded cold and warm ({TOUR_SOURCES[m]})", None,
            f"`map {m}` cold (its map package mounted), then again: heavy geometry, many entities and lights.",
            setup=LOADS, warm=30, body=loads_body([("cold", f"map {m}"), ("warm", f"map {m}")]), loads=2, frames=0)
    add("load_reloads", ["loading", "maps"], "the same maps loaded again: restart, a map again, a changelevel back", None,
        "warden cold, `restart`, `map warden` again; ad_grendel cold, `restart`; e1m1 cold, `restart`, `changelevel "
        "e1m2` and back: the loads that get the last load's hulls back (vr_hull_keep) against those that build them.",
        setup=LOADS, warm=30, body=loads_body([("warden_cold", "map warden"), ("warden_restart", "restart"),
            ("warden_again", "map warden"), ("grendel_cold", "map ad_grendel"), ("grendel_restart", "restart"),
            ("e1m1_cold", "map e1m1"), ("e1m1_restart", "restart"), ("e1m2", "changelevel e1m2"),
            ("e1m1_back", "changelevel e1m1")]), loads=9, frames=0)
    add("timedemo_demo1_flat", ["loading", "flat"], "id's demo1 played as fast as it goes (timedemo), flat", "start",
        "The classic `timedemo demo1` in flat mode inside the window: a replayed game's frames (its own fps line too).",
        flat=True, body=lambda frames: ["timedemo demo1"] + waits(frames), warm=30, loads=1)  # (the demo's map)
    # (deeppc: the three demos in VR and flat, 2400 frames: each demo's whole run, its map's load in the window)
    for d in (1, 2, 3):
        for flat in (False, True):
            if d == 1 and flat:
                continue
            add(f"timedemo_demo{d}" + ("_flat" if flat else ""), ["timedemo"],
                f"id's demo{d} played as fast as it goes (timedemo)" + (", flat" if flat else ""), "start",
                f"`timedemo demo{d}` inside the window: a replayed game's frames (its own fps line too).", flat=flat,
                body=lambda frames, d=d: [f"timedemo demo{d}"] + waits(frames), warm=30, loads=1, frames=2400)
    # ---- complex custom maps
    for m, pts in TOURS.items():
        add(f"tour_{m}", ["maps"], f"complex custom map: 6 places x 4 directions ({TOUR_SOURCES[m]})", m,
            f"{m}: the spawn and five pickups' places, each looked at four ways: heavy geometry, many lights and "
            "entities. Monsters asleep (notarget).", body=tour_body(pts), warm=60, load_wait=180)
    add("tour_warden_flat", ["maps", "flat"], "warden's tour in flat mode", "warden", "tour_warden, flat.",
        body=tour_body(TOURS["warden"]), warm=60, flat=True, load_wait=180)
    # ---- Dawn of the Machine (MG3.md M3-28): the whole map's monsters (vr_test_monsters: 4 the deferred ones
    # brought in, 2 all of them woken, 3 all killed at once), at the spawn; the ragdoll cap as shipped (8) and raised.
    for m, pts in MG3_TOURS.items():
        add(f"tour_mg3_{m}", ["mg3", "maps"], f"Dawn of the Machine's {m}: 6 places x 4 directions, monsters asleep", m,
            f"MG3 {m} (skill 2): the spawn and five pickups' places, each looked at four ways (notarget).",
            header=MG3, body=tour_body(pts), warm=60, load_wait=240)
        add(f"mg3_{m}_awake", ["mg3", "combat"], f"Dawn of the Machine's {m}: every monster of the map awake", m,
            f"MG3 {m} (skill 2): the deferred monsters brought in, then every monster hunting the god-mode player at "
            "the spawn: the full count's AI, movement, missiles, infighting.", header=MG3, hostile=True,
            setup=["vr_test_monsters 4"] + waits(30) + ["vr_test_monsters 2"], warm=90, load_wait=240)
        for cap in ((8, 32) if m == "map2" else (8,)):
            add(f"mg3_{m}_kill" + ("" if cap == 8 else f"_r{cap}"), ["mg3", "gore"],
                f"Dawn of the Machine's {m}: every monster killed at once, ragdoll cap {cap}", m,
                f"MG3 {m} (skill 2): the full count woken (as mg3_{m}_awake), then all killed in one frame "
                f"(vr_test_monsters 3, vr_ragdoll_max {cap}): the deaths' frame, the bodies falling.",
                header=MG3, hostile=True, setup=[f"vr_ragdoll_max {cap}", "vr_test_monsters 4"] + waits(30)
                + ["vr_test_monsters 2"], warm=90, load_wait=240, body=blow("vr_test_monsters 3"))
    # ---- play: realistic gameplay (BENCHMARKS.md, "Gameplay profiling pass (2026-10-10)"): what a player meets in a
    # session, not a stress test. The player shoots as one would (the main hand aimed at the nearest monster, a shot
    # every so often), walks (the mock autopilot) and looks about (the head turned a little each few frames).
    E1M1_ROOM = "1312 1150 -240 0 270 0"  # E1M1's computer room: 4 grunts of the map ahead (y 928-1008)
    gun = lambda wid: ["vr_weapon_grip_mode 1", "impulse 9", "wait", f"impulse {150 + wid}", "wait",
                       "vr_mock_hand main 0.2 1.0 -0.3 0 0 0", "vr_mock_hand_aim main monster"]
    shoot_every = lambda n: blasts_every(n, lambda i, r: ["+attack", "wait", "wait", "wait", "-attack"])
    add("play_e1m1_fight", ["play", "combat"], "E1M1's computer room: grunts and dogs, the player's shotgun", "e1m1",
        "Skill 2, E1M1's 4 grunts there and 3 dogs and 2 grunts more spawned, hostile; the player's shotgun aimed at the "
        "nearest live monster, a shot every 50 frames: a normal fight's AI, hitscan, gore, decals, ragdolls.",
        header=["skill 2"], pos=E1M1_ROOM, hostile=True,
        setup=[f"vr_physics_spawn monster_dog 110 {l}" for l in (-60, 0, 60)]
        + [f"vr_physics_spawn monster_army 200 {l}" for l in (-90, 90)] + gun(4), warm=30, body=shoot_every(50))
    add("play_e1m1_lights", ["play", "lights"], "E1M1's computer room: rockets, grunts' fire, the flashlight", "e1m1",
        "play_e1m1_fight's room with 3 grunts and a dog more (E1M1's own kinds: their ragdoll rigs made at the "
        "map's start), the flashlight on (its shadow), the rocket launcher fired every 70 frames: the dynamic lights of "
        "a fight (rockets, explosions, muzzle flashes) and their shadows.", header=["skill 2"], pos=E1M1_ROOM, hostile=True,
        setup=["vr_flashlight 1", "vr_flashlight_shadows 1", "vr_flashlight_give left", "wait", "vr_flashlight_toggle",
               "vr_mock_hand off -0.2 1.3 -0.35 0 0 0"]
        + [f"vr_physics_spawn monster_army 190 {l}" for l in (-100, 0, 100)] + ["vr_physics_spawn monster_dog 120 0"]
        + gun(10), warm=30, body=shoot_every(70))

    def hub_walk(frames):
        """vrstart: from the spawn along the pier and up the stairs to the gate's terrace (the mock autopilot), then the
        head turned round once, looking over the island."""
        out = ["vr_mock_walk_to -1200 -900 24"] + waits(250) + ["vr_mock_walk_to -1160 -520 24"] + waits(200)
        out += ["vr_mock_walk_to off"]
        rest = max(0, frames - 450)
        for k in range(rest // 3):
            out += [f"vr_mock_look 0 {(k * 3 * 360 // max(1, rest)) % 360}"] + waits(3)
        return out
    add("play_vrstart_walk", ["play", "maps"], "vrstart: the walk from the spawn up to the terrace, looking round", "vrstart",
        "The hub as a player first sees it: walking the pier and the stairs (braziers, torches, boards, the "
        "campaign gate), then turning round on the terrace over the whole island.", body=hub_walk, warm=60)

    def gate_turn(frames):
        """vrteleporters' T room: the head turned from the east gate past the north one to the west (loop) gate and back."""
        out = []
        for k in range(frames // 3):
            out += [f"vr_mock_look 0 {90 * math.sin(k * 3 * 2 * math.pi / 450):.1f}"] + waits(3)
        return out
    add("play_teleporters_turn", ["play", "teleporters"], "vrteleporters' T room: three gates, the head turning", "vrteleporters",
        "The T room's middle (its east, north and west gates: the west one the loop, gates within gates), the head "
        "turned 90 degrees either way twice: one to three portal views a frame as in a hub of teleporters.",
        pos="-1280 600 24 0 90 0", body=gate_turn, warm=30)
    add("play_props_fire", ["play", "physics"], "40 props, burning crates and corpses, wall torches, nudged now and then",
        RANGE, "A room's worth of props (vr_physics_bigpile mixed 40), 3 crates and 2 grunt corpses set on fire, 4 wall "
        "torches, a small blast in the pile every 180 frames: Box3D waking and settling, flames on bodies, crate "
        "pieces, fire particles and lights.",
        setup=["vr_walltorch 1", "vr_fire_particles 1", "vr_physics_bigpile 40 260 mixed"]
        + [f"vr_physics_spawn light_torch_small_walltorch {120 + (i // 2) * 60} {(i % 2 - 0.5) * 160:g}" for i in range(4)]
        + [x for d, k in ((200, 109), (160, 109), (130, 107)) for x in (f"vr_test_spawn_dist {d}", f"vr_test_spawn {k}",
           "impulse 241", "wait", "wait", "wait", "wait", "wait", "vr_burn_test 1", "wait", "wait")]
        + [x for l in (40, -40) for x in ("vr_test_spawn 0", "vr_test_spawn_dead 1", "vr_test_spawn_dist 90",
           f"vr_mock_look 0 {l}", "impulse 241", "wait", "wait", "wait", "wait", "wait", "vr_test_spawn_dead 0",
           "vr_burn_test 1", "wait", "wait")] + ["vr_mock_look 0 0"], warm=60,
        body=blasts_every(180, lambda i, r: ["vr_physics_blast 60 -556 40 15"]))
    add("combined", ["combat", "physics", "vfx", "lights", "core"], "300 props + 24 grunts + 16 lights + dense particles",
        RANGE, "Everything at once (the perf suite's combined): the frame's worst realistic mix.", hostile=True,
        setup=["vr_physics_bigpile mixed 300"] + [f"vr_physics_spawn monster_army {160 + (i // 6) * 48} {(i % 6 - 2.5) * 40:g}" for i in range(24)]
        + [f"vr_light_test 400 120 {64 + i * 16}" for i in range(16)], warm=90,
        body=blasts_every(4, lambda i, r: [
            f"vr_physics_blast {316 - r.uniform(90, 300):.0f} {-556 + r.uniform(-150, 150):.0f} 40 1",
            f"vr_particle_test {(4, 1, 11)[i % 3]} 80"]))
    # ---- the profiling run's extra fights (2026-10-16, group `profile`; Tracy captures of each, PROFILE_20261016)
    def gore_fight(frames):
        """The super nailgun held on the nearest grunt (30 frames on, 10 off), 4 more grunts every 180 frames."""
        out, rng, t = [], random.Random(5), 0
        while t < frames:
            out += ["+attack"] + waits(30) + ["-attack"] + waits(10)
            t += 40
            if t % 160 == 0:
                out += [f"vr_physics_spawn monster_army {rng.randint(150, 260)} {rng.randint(-120, 120)}" for _ in range(4)]
        return out
    add("play_gore_fight", ["profile"], "16 grunts and more under the super nailgun: blood, dents, gibs",
        RANGE, "16 grunts and enforcers hostile, the super nailgun held on the nearest one (30 frames of 40), 4 grunts "
        "more every 160 frames: nails' wounds, blood streams, flesh dents, decals, gibs, ragdolls and corpses piling up.",
        hostile=True, setup=GORE[:1] + spawn_grid(16, ("monster_army", "monster_army", "monster_enforcer"), x0=160, dy=40)
        + gun(7), warm=30, body=gore_fight)
    # (perf_1109, local only: the flat-screen fights of the author's 2026-11-09 trace)
    add("play_e1m1_fight_flat", ["perf1109"], "play_e1m1_fight in flat mode", "e1m1",
        "play_e1m1_fight on the flat screen: the view's shotgun at whatever is ahead.", header=["skill 2"], pos=E1M1_ROOM,
        hostile=True, flat=True, setup=[f"vr_physics_spawn monster_dog 110 {l}" for l in (-60, 0, 60)]
        + [f"vr_physics_spawn monster_army 200 {l}" for l in (-90, 90)] + ["impulse 9", "wait", "impulse 4", "wait"],
        warm=30, body=shoot_every(50))
    add("play_gore_fight_flat", ["perf1109"], "play_gore_fight in flat mode", RANGE,
        "play_gore_fight on the flat screen: the super nailgun at whatever is ahead.", hostile=True, flat=True,
        setup=GORE[:1] + spawn_grid(16, ("monster_army", "monster_army", "monster_enforcer"), x0=160, dy=40)
        + ["impulse 9", "wait", "impulse 5", "wait"], warm=30, body=gore_fight)
    add("play_calibration_turn", ["profile"], "the calibration room: boards, walls, the head turning", "vrcalibration",
        "vrcalibration at its spawn, the head turned 90 degrees either way twice: its boards' text, wall buttons and props.",
        body=gate_turn, warm=60)
    AD = ["vr_campaign_native ad", "skill 2"]
    add("play_ad_tfuma_fight", ["profile"], "AD's ad_tfuma: every monster of the map awake, the shotgun firing",
        "ad_tfuma", "Arcane Dimensions (native, skill 2), ad_tfuma at its spawn: the map's monsters brought in and woken "
        "(vr_test_monsters 4, 2), the player's shotgun on the nearest every 50 frames: AD's QC, AI, effects, big BSP.",
        header=AD, hostile=True, setup=["vr_test_monsters 4"] + waits(30) + ["vr_test_monsters 2"] + gun(4), warm=90,
        load_wait=240, body=shoot_every(50))
    add("load_ad_tfuma", ["profile"], "AD's ad_tfuma (17 MB BSP) loaded cold and warm, native AD", None,
        "`map ad_tfuma` with `vr_campaign_native ad` (its pak's textures and models), cold then again.", header=AD,
        setup=LOADS, warm=30, body=loads_body([("cold", "map ad_tfuma"), ("warm", "map ad_tfuma")]), loads=2, frames=0)
    # ---- the overnight profiling round of 2026-10-25 (group `r25`; archive/ROUND22.md "Profiling and optimization round"): the
    # suite's gaps: armed humanoids in numbers, AD's monsters in a crowd, fuel tanks' fields, hostile tours of the
    # heaviest maps (AD, the mission packs, id), AD's biggest loads, a saved game's save and load. The vrtesthall
    # scenes are quakevr/scenarios/bench_*.txt (vr_scenario places them; vrtesthall's start faces +y).
    add("armed_16", ["r25", "combat"], "16 armed humanoids (guns, dual guns, melee) hunting you, your shotgun",
        "vrtesthall", "bench_armed16: 8 grunts and 8 enforcers armed (shotguns, dual shotguns, nailguns, swords, axes, "
        "chainsaw, rocket launcher, laser rifle, thunderbolt, Mjolnir), hostile; the player's shotgun on the nearest "
        "every 50 frames: arm IK, skinning, upper body and legs, their shots and strikes, the player's parries.",
        scene="bench_armed16", hostile=True, setup=gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("armed_16_melee", ["r25", "combat", "melee"], "16 armed humanoids up close, both your hands jabbing",
        "vrtesthall", "bench_armed16 with the player's fists jabbing (vr_mock_play) as they close in: melee against "
        "armed humanoids, their strikes, parries and blocks, knockdowns.",
        scene="bench_armed16", hostile=True, motion=punch_motion, warm=60, load_wait=240)
    # (the enforcer's rig, stage 2b; archive/ROUND22.md, "Enforcer rig, stage 2")
    add("armed_16_enf", ["rig2"], "16 armed enforcers (guns, dual guns, melee) hunting you, your shotgun",
        "vrtesthall", "bench_armed16_enf: armed_16's weapons, all on enforcers.",
        scene="bench_armed16_enf", hostile=True, setup=gun(4), warm=60, load_wait=240, body=shoot_every(50))
    # ---- armed humanoid crowds (2026-11-02, group `armed`; archive/PERF_1102.md): mixed loadouts at 16 and 32 (the cost of each
    # extra one), the same 32 places with Quake's own monsters replaced or not (the armed ones' premium over plain
    # monsters), and the 16 with 8 corpses lying about. The player's shotgun on the nearest every 50 frames.
    add("armed_mix16", ["armed", "combat"], "16 armed humanoids, mixed loadouts, knights, death knights, two disarmed",
        "vrtesthall", "bench_armed_mix16: grunts and enforcers with shotguns, dual nail pistols, burst rifles, nailguns, "
        "axe, sword, crowbar, dual shotguns, two disarmed going for the guns lying ahead, an armed knight and two casting "
        "death knights; hostile, the player's shotgun on the nearest every 50 frames (knockdowns, deaths, ragdolls).",
        scene="bench_armed_mix16", hostile=True, setup=gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("armed_mix32", ["armed", "combat"], "32 armed humanoids, mixed loadouts (armed_mix16's and 16 more)",
        "vrtesthall", "bench_armed_mix32: armed_mix16's loadouts and 16 more behind them (burst rifles, super nailgun, "
        "revolver, laser rifle, double shotgun, dual axes, sword, a knight with a shotgun, more death knights); against armed_mix16: the cost of each extra one.",
        scene="bench_armed_mix32", hostile=True, setup=gun(4), warm=60, load_wait=240, body=shoot_every(50))
    # (the armour on its heaviest wearer: archive/ROUND24.md, "The armour's joints"; old against new builds)
    add("armour_dknights16", ["armed"], "16 armed death knights in full armour standing in view",
        "vrtesthall", "bench_dknights_armour: 16 armed death knights, vr_agarmor 2 (every piece, the joints' sleeves), "
        "not hunting you: the armour shells' skinning and drawing on the wearer with the most triangles.",
        scene="bench_dknights_armour", warm=60, load_wait=240)
    REPL = lambda on: [f"vr_agrunt_repl {on}", f"vr_agknight {on}", f"vr_agdknight {on}"]
    add("crowd32_armed", ["armed", "combat"], "32 of Quake's grunts, enforcers, knights, death knights, all replaced armed",
        "vrtesthall", "bench_crowd_plain32 with vr_agrunt_repl, vr_agknight and vr_agdknight 1: each its armed version, "
        "its loadout rolled (as on a map); against crowd32_plain: the armed humanoids' premium over plain monsters.",
        scene="bench_crowd_plain32", header=REPL(1), hostile=True, setup=gun(4), warm=60, load_wait=240,
        body=shoot_every(50))
    add("crowd32_plain", ["armed", "combat", "control"], "control: crowd32_armed's 32 as Quake's plain monsters",
        "vrtesthall", "bench_crowd_plain32 with vr_agrunt_repl, vr_agknight and vr_agdknight 0: the plain monsters.",
        scene="bench_crowd_plain32", header=REPL(0), hostile=True, setup=gun(4), warm=60, load_wait=240,
        body=shoot_every(50))
    corpses = [x for i, l in enumerate((-50, -36, -22, -8, 8, 22, 36, 50)) for x in
               ["vr_test_spawn 0", "vr_test_spawn_dead 1", f"vr_test_spawn_dist {100 + (i % 2) * 50}", f"vr_mock_look 0 {l}",
                "impulse 241"] + waits(5)] + ["vr_test_spawn_dead 0", "vr_mock_look 0 0"] + waits(30)
    add("armed_mix16_corpses", ["armed", "combat", "gore"], "armed_mix16 with 8 grunt corpses lying about",
        "vrtesthall", "armed_mix16 with 8 grunts spawned dead ahead first (their ragdolls, settling and lying there).",
        scene="bench_armed_mix16", hostile=True, setup=corpses + gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("arena_wave6", ["armed", "combat", "maps"], "the Survival Arena mid-wave: wave 6 (armed foes) coming at you",
        "vrarena", "vrarena (seed 7), jumped to wave 6 (vr_arena_goto: the field cleared, the wave planned at once), "
        "a few seconds in; god, the player's shotgun on the nearest every 50 frames.",
        header=["vr_arena_seed 7"], hostile=True, setup=["vr_arena_goto 6"] + waits(240) + gun(4), warm=60,
        load_wait=240, body=shoot_every(50))
    add("ragdolls_32_enf", ["rig2"], "32 enforcer ragdolls tossed by blasts", RANGE,
        "ragdolls_32_active with enforcers.",
        setup=["vr_ragdoll_max 32"] + spawn_grid(32, ("monster_enforcer",), x0=100, dy=40) + waits(30)
        + [f"vr_physics_blast {216 - row * 48} {-556 - side} 40 60" for row in range(4) for side in (-120, -40, 40, 120)],
        warm=10, body=blasts_every(90, lambda i, r: ["vr_physics_blast 130 -556 40 20"]))
    add("crowd_ad_40", ["r25", "combat"], "40 monsters, Quake's and AD's, hunting you, your shotgun", "vrtesthall",
        "bench_crowd_ad: 40 of 20 kinds (grunts, ogres, knights, enforcers, scrags, fiends, death knights and AD's "
        "death knights, crossbow knights, hunter ogres, rocket and plasma soldiers, gaunts, skull wizards, spiders, "
        "droles...), hostile; the player's shotgun on the nearest every 50 frames.",
        scene="bench_crowd_ad", hostile=True, setup=gun(4), warm=60, load_wait=240, body=shoot_every(50))
    # (vrtesthall: forward f and left l from the start are world x = -l, y = -288 + f)
    tank_blasts = lambda y, xs, dmg=120: [f"vr_physics_blast {x} {y} 16 {dmg}" for x in xs]
    add("tanks_fields", ["r25", "physics", "vfx"], "fuel tanks burst: fire fields, poison clouds, crates and boxes broken",
        "vrtesthall", "bench_tanks: 4 flamethrowers and 4 poison sprayers lying among 5 grunts, 8 crates and 4 explosive "
        "boxes; blasts burst the flamethrowers' tanks (marks burst_fire), the sprayers' (burst_poison), then the "
        "crates and boxes (break): fire fields, poison clouds, ragdolls, crate pieces, explosions.",
        scene="bench_tanks", warm=30, load_wait=240,
        body=events((5, "burst_fire", tank_blasts(-48, (100, -100))), (300, "burst_poison", tank_blasts(132, (100, -100))),
                    (600, "break", tank_blasts(-128, (120, -120), 80) + tank_blasts(232, (120, -120), 80))))
    # Hostile tours: three places of the map (the spawn and two pickups' places of bsp_waypoints.py), 300 frames each,
    # the head turning round; god, notarget off: what is near comes for the player.
    FIGHT_TOURS = {
        "ad_sepulcher": (AD, [(-2560, 2464, 16, 270), (-40, 632, 88, 0), (-1216, -352, 24, 0)]),
        "ad_tears": (AD, [(672, -256, -488, 180), (-1252, 396, -132, 330), (368, 320, -1036, 0)]),
        "ad_crucial": (AD, [(368, 2128, -264, 270), (248, -800, 192, 0), (-96, -744, 184, 0)]),
        "hip2m5": (["skill 2"], [(-208, 272, 48, 0), (896, -64, -192, 0), (1692, 728, 180, 0)]),
        "r2m7": (["skill 2"], [(-2456, 376, 76, 270), (1472, 112, 24, 0), (-1712, 664, 216, 0)]),
        "e4m7": (["skill 2"], [(608, -1008, 176, 90), (592, 80, -168, 0), (-2032, -144, -56, 0)]),
    }

    def fight_tour(points):
        def body(frames):
            out, share = [], max(3, frames // len(points))
            for x, y, z, yaw in points:
                out += [f"setpos {x} {y} {z} 0 {yaw} 0", "noclip"]
                for k in range(share // 3):
                    out += [f"vr_mock_look 0 {(k * 3 * 360 // share) % 360}"] + waits(3)
            return out
        return body
    for m, (hdr, pts) in FIGHT_TOURS.items():
        add(f"fight_{m}", ["r25", "maps"], f"{m}: three places, the head turning, the monsters near coming for you", m,
            f"{m} at skill 2: its spawn and two pickups' places (bsp_waypoints.py), 300 frames each, the head turned "
            "round; god, notarget off: heavy geometry, the map's lights and entities, the monsters near awake.",
            header=hdr, hostile=True, warm=30, load_wait=300, body=fight_tour(pts))
    add("load_ad_sepulcher", ["r25", "loading"], "AD's ad_sepulcher (42 MB BSP) loaded cold and warm, native AD", None,
        "`map ad_sepulcher` with `vr_campaign_native ad`, cold then again.", header=AD,
        setup=LOADS, warm=30, body=loads_body([("cold", "map ad_sepulcher"), ("warm", "map ad_sepulcher")]), loads=2, frames=0)
    add("load_ad_tears", ["r25", "loading"], "AD's ad_tears (85 MB BSP, the biggest on hand) loaded cold, native AD", None,
        "`map ad_tears` with `vr_campaign_native ad`, cold.", header=AD,
        setup=LOADS, warm=30, body=loads_body([("cold", "map ad_tears")], each=200), loads=1, frames=0)
    add("load_ad_azad", ["loading"], "AD's ad_azad loaded cold and warm, native AD", None,
        "`map ad_azad` with `vr_campaign_native ad`, cold then again.", header=AD,
        setup=LOADS, warm=30, body=loads_body([("cold", "map ad_azad"), ("warm", "map ad_azad")]), loads=2, frames=0)
    add("load_ad_restarts", ["loading"], "AD's maps restarted (a death): ad_sepulcher and ad_tfuma, each cold then twice",
        None, "`map ad_sepulcher`, `restart` twice, `map ad_tfuma`, `restart` twice, native AD: the restarts keep the "
        "crates' and rocks' layouts, the hulls (vr_hull_keep).", header=AD, setup=LOADS, warm=30,
        body=loads_body([("sep_cold", "map ad_sepulcher"), ("sep_restart1", "restart"), ("sep_restart2", "restart"),
                         ("tfuma_cold", "map ad_tfuma"), ("tfuma_restart1", "restart"), ("tfuma_restart2", "restart")]),
        loads=6, frames=0)
    add("saveload_e1m1", ["r25", "loading"], "a saved game: E1M1 with a fight going, saved, loaded twice", "e1m1",
        "E1M1's computer room (skill 2) with 3 grunts and 2 dogs spawned, hostile; `save qvrbench` (the save's frame), "
        "then `load qvrbench` twice: each load by stage (the saved game's entities), the frames after.",
        header=["skill 2"], pos=E1M1_ROOM, hostile=True,
        setup=[f"vr_physics_spawn monster_dog 110 {l}" for l in (-60, 60)]
        + [f"vr_physics_spawn monster_army 200 {l}" for l in (-90, 0, 90)] + waits(60) + LOADS, warm=30,
        body=loads_body([("save", "save qvrbench"), ("load1", "load qvrbench"), ("load2", "load qvrbench")]),
        loads=2, frames=0)
    # ---- gpu: the GPU benchmark (BENCHMARKS.md, "GPU benchmark": a Quest 3 at Virtual Desktop's Ultra, 120 Hz; run with
    # --eye 2688x2784 --hz 120 and his settings): what fills the eyes. Its own scenes, then the others it takes.
    add("gpu_fields_inside", ["gpu", "vfx"], "standing inside a fuel tank's fire field, poison clouds ahead",
        "vrtesthall", "bench_tanks with the flamethrowers' and sprayers' tanks burst in the set-up, the player then "
        "standing among the fire fields (setpos 50 -48 24) looking at the poison clouds: big soft particles seen from "
        "inside, the fill rate's worst case.",
        scene="bench_tanks", warm=30, load_wait=240,
        setup=tank_blasts(-48, (100, -100)) + tank_blasts(132, (100, -100)) + waits(20) + ["setpos 50 -48 24 0 90 0"])
    add("gpu_shore_spray", ["gpu", "liquids"], "vrtesthall's pool from its edge: shore foam and spray along its walls",
        "vrtesthall", "At the pool's west edge looking across it at the far wall (the shore's foam particles and spray "
        "along the wall line, the water's refraction and swells).", pos="180 -256 24 20 0 0")
    # ---- the 1.1 performance campaign (2026-11-14, group `perf1114`; archive/PERF_1_1.md): the run setup's mutators on a real
    # map (every monster woken onto the god-mode player, the shotgun firing), the navmesh's walkers hunting with lifts,
    # the Map Library and a settings page over the running game.
    ARMED3X = ["skill 2", "vr_agrunt_repl 1", "vr_agknight 1", "vr_agdknight 1", "vr_ai_enhanced 1", "vr_run_enemycount 2",
               "vr_run_seed 7"]
    wake_all = ["vr_test_monsters 4"] + waits(30) + ["vr_test_monsters 2"] + waits(60)
    add("mut_armed3x_e1m2", ["perf1114", "armed", "combat"], "E1M2 at 3x enemies, armed, wild weaponry, armoured, ranged knights",
        "e1m2", "E1M2 (skill 2) with Enemy Count 3x, Armed Humanoids, Wild Weaponry, Armored Foes, Ranged Knights and the "
        "Smarter AI (vr_run_* set by hand before the map): every monster woken onto the god-mode player at the spawn, "
        "the shotgun on the nearest every 50 frames: the armed crowd's AI, navmesh paths, armour, weapons, ragdolls.",
        header=ARMED3X + ["vr_run_rangedknights 1", "vr_run_wildweapons 1", "vr_run_armoredfoes 1"], hostile=True,
        setup=wake_all + gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("mut_random3x_e1m2", ["perf1114", "combat"], "E1M2 at 3x enemies, randomized enemies and pickups",
        "e1m2", "mut_armed3x_e1m2 with Randomized Enemies and Randomized Pickups (Balanced) instead of the armed "
        "mutators: the swapped kinds' first spawns, the mixed crowd.",
        header=ARMED3X + ["vr_run_enemyrandom 1", "vr_run_pickups 1"], hostile=True,
        setup=wake_all + gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("nav_hunt_e1m1_3x", ["perf1114", "combat"], "E1M1 at 3x enemies hunting you across the map on the navmesh",
        "e1m1", "E1M1 (skill 2), Enemy Count 3x, the Smarter AI, lift links on (vr_nav_lifts, vr_nav_plat_monsters), "
        "approach slots 8; every monster woken onto the player in the computer room: the walkers' paths across the map "
        "(Detour queries, the lift), the stealth AI's hearing of the shots (the shotgun every 50 frames).",
        header=ARMED3X + ["vr_nav 1", "vr_nav_lifts 1", "vr_nav_plat_monsters 1", "vr_nav_teleports 1", "vr_nav_slots 8"],
        pos=E1M1_ROOM,
        hostile=True, setup=wake_all + gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("menu_maplib_e1m1", ["perf1114", "features"], "the Map Library page open over E1M1", "e1m1",
        "idle_e1m1 with the Map Library (maps_page): its rows, thumbnails and panels.", setup=["maps_page"], warm=90)
    add("menu_preview_e1m1", ["perf1114", "features"], "the VR settings open over E1M1 with Live Preview (the game runs)",
        "e1m1", "menu_open_e1m1 with ui_live_preview 1: the game keeps running under the menu (monsters asleep).",
        setup=["ui_live_preview 1", "menu_vr"], warm=60)
    # ---- the PC profiling round of 2026-11-28 (group `pcperf`; archive/ROUND26.md "pcperf"): the features of 11-27/28 in
    # numbers: armoured beasts (pieces on the drawn body, the ogre's skeleton rebuild, shots on the drawn shape), the
    # flashlight's dazzle on an armed crowd, guns lying about with their bayonet mounts, the weapon wheel and the flat
    # holster menu open (their thumbnails). Each with its control (the feature off) for its cost by difference.
    flat_gun = ["impulse 9", "wait", "impulse 2", "wait"]
    lamp = ["vr_flashlight 1", "vr_flashlight_give left", "wait", "vr_flashlight_toggle",
            "vr_mock_hand off -0.2 1.3 -0.35 0 0 0"]
    add("armour_beasts16", ["pcperf", "armed", "combat"], "16 beasts in full armour (10 ogres) hunting you, your shotgun",
        "vrtesthall", "bench_beasts_armour: 10 ogres, 2 rottweilers, 2 scrags, 2 fiends in full armour, hostile; the "
        "player's shotgun on the nearest every 50 frames: pieces on the drawn body, the rebuild, shots, breaks, debris.",
        scene="bench_beasts_armour", hostile=True, setup=gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("armour_beasts16_bare", ["pcperf", "control"], "control: armour_beasts16's beasts bare",
        "vrtesthall", "bench_beasts_bare: the same 16 beasts without armour (vr_agarmor_beasts 0).",
        scene="bench_beasts_bare", hostile=True, setup=gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("armour_beasts16_flat", ["pcperf", "flat"], "armour_beasts16 in flat mode", "vrtesthall",
        "armour_beasts16 on the flat screen: the view's shotgun at whatever is ahead.", scene="bench_beasts_armour",
        hostile=True, flat=True, setup=flat_gun, warm=60, load_wait=240, body=shoot_every(50))
    add("dazzle_armed16", ["pcperf", "armed", "lights"], "armed_mix16 with your flashlight in their faces",
        "vrtesthall", "bench_armed_mix16, hostile, the flashlight on in the off hand pointed ahead (their dazzle: the "
        "beam's checks and lines, the shield pose), the player's shotgun on the nearest every 50 frames.",
        scene="bench_armed_mix16", hostile=True, setup=lamp + gun(4), warm=60, load_wait=240, body=shoot_every(50))
    add("dazzle_armed16_off", ["pcperf", "control"], "control: dazzle_armed16 with vr_agrunt_dazzle 0", "vrtesthall",
        "dazzle_armed16 with the dazzle off (the lamp still on): the dazzle's cost by difference.",
        scene="bench_armed_mix16", hostile=True, setup=["vr_agrunt_dazzle 0"] + lamp + gun(4), warm=60, load_wait=240,
        body=shoot_every(50))
    add("dazzle_armed16_flat", ["pcperf", "flat"], "dazzle_armed16 in flat mode", "vrtesthall",
        "dazzle_armed16 on the flat screen: the flashlight on, the view's shotgun at whatever is ahead.",
        scene="bench_armed_mix16", hostile=True, flat=True, setup=["vr_flashlight 1", "vr_flashlight_toggle"] + flat_gun,
        warm=60, load_wait=240, body=shoot_every(50))
    kill_all = waits(60) + ["vr_test_monsters 3"] + waits(240)
    add("rails_dropped32", ["pcperf", "armed"], "armed_mix32 all killed: 32 guns lying ahead with their mounts",
        "vrtesthall", "bench_armed_mix32, every one killed at once in the set-up (vr_test_monsters 3) and settled: the "
        "guns lying ahead (their bayonet mounts, setupWorldRails; attachments), the corpses.",
        scene="bench_armed_mix32", setup=kill_all, warm=60, load_wait=240)
    add("rails_dropped32_off", ["pcperf", "control"], "control: rails_dropped32 with vr_attach_mount_dist 0",
        "vrtesthall", "rails_dropped32 with no lying gun's mount drawn: the mounts' cost by difference.",
        scene="bench_armed_mix32", setup=["vr_attach_mount_dist 0"] + kill_all, warm=60, load_wait=240)
    add("wheel_open_e1m1", ["pcperf", "features"], "the weapon wheel held open over E1M1, every weapon", "e1m1",
        "idle_e1m1 with every weapon (impulse 9) and the weapon wheel held open in the main hand (vr_weaponwheel 1): "
        "its slots, thumbnails, labels and the bindings panel.",
        setup=["impulse 9", "wait", "vr_weaponwheel 1", "vr_mock_button main secondary 1"], warm=60)
    add("holster_menu_open_flat", ["pcperf", "flat", "features"], "the flat holster menu held open over E1M1", "e1m1",
        "idle_e1m1_flat with every weapon and the holster menu (the wheel's button, +flatholsters) held open: its "
        "thumbnails, the body preview, the bindings panel.", flat=True,
        setup=["impulse 9", "wait", "+flatholsters"], warm=60)
    # ---- the PC profiling round of 2026-12-06 (group `pcprof`; archive/ROUND26.md "pcprof"): the maps the new ambient
    # features (shafts, motes, webs, moss, flies, embers, drips, grass) and rope shadows show on, the head turning
    # round (a full turn in 8 steps over the window), a deathmatch with 8 bots and a pile of 20 ragdolls.
    def turn_round(frames):
        share = max(1, frames // 8)
        return [x for k in range(8) for x in [f"vr_mock_look 0 {k * 45}"] + waits(share)]
    add("turn_start", ["pcprof"], "the start hub, the head turning round", "start",
        "The start map's spawn (its hall, the episode gates in view), looking round 8 ways.", body=turn_round)
    add("turn_ropesdemo", ["pcprof"], "vrropesdemo, the head turning round", "vrropesdemo",
        "The ropes demo map's spawn: ropes and chains with their shadows, looking round 8 ways.", body=turn_round)
    add("turn_tutorial", ["pcprof"], "vrtutorial, the head turning round", "vrtutorial",
        "The tutorial map's spawn, looking round 8 ways.", body=turn_round)
    add("turn_e1m1", ["pcprof"], "E1M1's start, the head turning round", "e1m1",
        "idle_e1m1 looking round 8 ways (the ambient features about the start).", body=turn_round)
    add("mp_bots8", ["pcprof", "combat"], "deathmatch on dm3 with 8 FrikBot bots", "dm3",
        "A listen server (deathmatch 1, maxplayers 9) on dm3 with 8 bots added (impulse 100) running, fighting each "
        "other and the god-mode player, the head turning round.", header=["deathmatch 1", "maxplayers 9", "skill 2"],
        hostile=True, setup=[x for _ in range(8) for x in ["impulse 100"] + waits(10)], warm=600, body=turn_round)
    add("ragdolls_pile20", ["pcprof", "physics"], "20 grunts killed at once into a pile (ragdolls)", RANGE,
        "20 grunts packed close (vr_ragdoll_max 20) all killed in one frame (vr_test_monsters 3): the pile falling "
        "and settling over the window.", setup=["vr_ragdoll_max 20"] + spawn_grid(20, GRUNTS, x0=120, dx=28, per_row=5,
        dy=28) + waits(30), warm=0, body=lambda frames: ["vr_test_monsters 3"])
    # (perfnight_pc 2026-12-11: destruction's light use -- the heavy runs are geomodsoak_test.sh's)
    add("geomod_e1m1_10", ["perfnight", "geomod"], "e1m1 with destruction on: 10 rockets at its walls, a second apart",
        "e1m1", "vr_geomod 1 and geomodperf4's soak (vr_geomodx_test soak 10 1: real rockets, each at the next wall, its "
        "own crater): the carves, their pieces, relights and uploads inside the window, then the carved room drawn.",
        header=["vr_geomod 1"], setup=["impulse 9"], warm=30,
        body=lambda frames: ["vr_geomodx_test soak 10 1", "vr_geomodx_test soakcheck e1m1 30 600"])
    # ---- fly-throughs (group `fly`, flat `flyflat`; deep profiling 2026-12-07, archive/ROUND26.md "deeppc"): noclip along a
    # fixed route through the map's open air (fly_routes.json, made by fly_routes.py), FLY_SPEED units a frame, the view
    # turned towards a point FLY_AHEAD units further on; the monsters asleep (notarget), god. A mark every FLY_MARK
    # frames (the JSON's marks: each part's worst frame, so a hitch's place along the route).
    routes_path = Path(__file__).with_name("fly_routes.json")
    fly_routes = json.loads(routes_path.read_text()) if routes_path.is_file() else {}
    FLY_SPEED, FLY_AHEAD, FLY_TURN, FLY_MARK, FLY_MAX_FRAMES = 7.0, 96.0, 3.0, 240, 2400

    def fly_body(points):
        def body(frames):
            # the route resampled at FLY_SPEED units, then each frame's place and the look ahead
            path = [points[0][:3]]
            for a, b in zip(points, points[1:]):
                if len(b) > 3:  # a jump: teleported there
                    path.append(b[:3])
                    continue
                d = math.dist(a[:3], b)
                k = max(1, int(d / FLY_SPEED))
                path += [[a[c] + (b[c] - a[c]) * t / k for c in range(3)] for t in range(1, k + 1)]
            path = path[:FLY_MAX_FRAMES]
            ahead = max(1, int(FLY_AHEAD / FLY_SPEED))
            out, yaw = [], None
            for i, p in enumerate(path):
                q = path[min(len(path) - 1, i + ahead)]
                dx, dy = q[0] - p[0], q[1] - p[1]
                want = math.degrees(math.atan2(dy, dx)) if abs(dx) + abs(dy) > 1 else (yaw or 0)
                if yaw is None:
                    yaw = want
                else:  # at most FLY_TURN degrees a frame
                    yaw += max(-FLY_TURN, min(FLY_TURN, (want - yaw + 180) % 360 - 180))
                if i % FLY_MARK == 0:
                    out.append(f"vr_bench_mark f{i}")
                out += [f"setpos {p[0]:.1f} {p[1]:.1f} {p[2]:.1f} 0 {yaw % 360:.1f} 0", "wait"]
            return out
        return body
    fly_games = {"ad_sepulcher": AD, "ad_tears": AD}
    for m, pts in fly_routes.items():
        if len(pts) < 2:
            continue
        for flat in (False, True):
            add(f"fly_{m}" + ("_flat" if flat else ""), ["flyflat" if flat else "fly"],
                f"{m}: a noclip flight along a fixed route" + (", flat" if flat else ""), m,
                f"{m}'s fly-through (fly_routes.json, {len(pts)} waypoints from its spawn): every frame a setpos "
                "along the route, the monsters asleep: the map's drawing and streaming as a player moves through it.",
                header=fly_games.get(m, []), flat=flat, warm=60, load_wait=180, frames=0, body=fly_body(pts))
    for n in ("idle_e1m1", "fight_ad_tears", "fight_ad_sepulcher", "play_ad_tfuma_fight", "armed_16", "crowd_ad_40",
              "combined", "particles_dense", "explosions_storm", "gore_blast_crowd_32", "lights_32", "flashlight_e1m1",
              "tanks_fields", "water_range_surface", "lava_e1m7"):
        next(x for x in s if x.name == n).groups.append("gpu")
    return {x.name: x for x in s}


def renamed(name):
    """A scenario, group or setting under its current name: the teleporters were "slipgates" until 2026-10-08
    (teleporter_start was slipgate_start, the group teleporters slipgates, vr_teleporters vr_slipgates): old command
    lines, result folders and baselines still work."""
    return name.replace("slipgate", "teleporter")


def select(spec):
    """'all', a group, scenario names, or a comma list of either."""
    table = scenarios()
    out = []
    for item in map(renamed, spec.split(",")):
        if item == "all":
            out += list(table)
        elif item in table:
            out.append(item)
        else:
            group = [n for n, x in table.items() if item in x.groups]
            if not group:
                raise SystemExit(f"qvrbench: no scenario or group {item!r} (list: python qvrbench.py list)")
            out += group
    return list(dict.fromkeys(out))


def script(sc, tag, frames, hz, eye, realtime, settings, motion_path, shot=False):
    # A graphics profile first (a whole ironwail.cfg will do), then what the suite pins whatever it says.
    lines = [f'exec "{settings}"'] if settings else []
    # The eyes: a size (square) or WxH (a headset's taller images); the mock reports the refresh (dynres's budget).
    eye_w, _, eye_h = str(eye).lower().partition("x")
    lines += ["vr_enabled 0" if sc.flat else "vr_enabled 1", "vr_fixed_frames 1", f"vr_fixed_frames_rate {hz}",
              f"vr_mock_eye_size {eye_w}", f"vr_mock_eye_height {eye_h or 0}", f"vr_mock_refresh {hz}", "vid_vsync 0", f"host_maxfps {hz if realtime else 0}", "con_notifytime 0",
              "vr_tips 0", "developer 0", "sv_autosave 0", "vr_profile 0", "vr_particle_seed 7", "vr_mock_look 0 0"]
    lines += sc.header + waits(10)
    if sc.map:
        # A scene (vr_scenario) loads its map and places its spawns 1.5 s of game time later (108 frames at 72 Hz).
        load = ["vr_scenario_hint_time 0", f"vr_scenario {sc.scene}"] if sc.scene else [f"map {sc.map}"]
        lines += ["vr_bench_seed 7"] + load + waits(sc.load_wait)
        lines += ["god 1", "notarget 0" if sc.hostile else "notarget 1"]
        if sc.pos:
            lines += [f"setpos {sc.pos}"]
    lines += [f"vr_mock_look {sc.look[0]} {sc.look[1]}", "vr_bench_seed 7"] + sc.setup
    if sc.motion:
        lines += [f'vr_mock_play "{motion_path}"']
    if sc.frames == 0:
        # The window lasts the body (vr_bench_end ends it): a sequence whose frames are not known in advance (a load's
        # frames: the VR runtime's loading frames among them).
        lines += waits(sc.warm) + ["echo BENCH_SETUP_DONE", f"vr_bench_begin {tag}"] + sc.body(frames) + waits(20)
    else:
        # The load's background work done before the warm-up (the models' occlusion bakes: seconds of 4 threads after
        # a map's load or a spawn of new models), so that none of it runs inside the window: gameplay alone.
        lines += ["vr_ao_finish"] + waits(sc.warm) + ["echo BENCH_SETUP_DONE", f"vr_bench_begin {tag} {frames}"]
        body = sc.body(frames) if sc.body else []
        lines += body + waits(max(0, frames - sum(1 for x in body if x == "wait")) + 20)
    # (the window has ended by itself by now: a screenshot here costs it nothing)
    lines += ["vr_bench_end"] + (["screenshot", "wait"] if shot else []) + ["echo BENCH_DONE", "disconnect"]
    lines += waits(5) + ["quit"]
    return "\n".join(lines) + "\n"


# ---- results

KEYS = [("frame_ms", "p50"), ("frame_ms", "p99"), ("cpu_busy_ms", "avg"), ("cpu_busy_ms", "p99"),
        ("gpu_eyes_ms", "avg"), ("gpu_eyes_ms", "p99"), ("gpu_3d_ms", "avg"), ("heap_allocs", "avg")]


def load_runs(root):
    runs = {}
    for path in sorted(Path(root).glob("*/r*.json")):
        try:
            run = json.loads(path.read_text())
            if isinstance(run.get("settings"), dict):
                run["settings"] = {renamed(k): v for k, v in run["settings"].items()}
            runs.setdefault(renamed(path.parent.name), []).append(run)
        except json.JSONDecodeError as e:
            print(f"qvrbench: bad JSON {path}: {e}", file=sys.stderr)
    return runs


def aggregate(rs):
    """Median over the repeats of each statistic (the worst frame: the worst over them)."""
    out = {"runs": len(rs), "map": rs[0]["map"], "frames": rs[0]["frames"]}
    for series in ("frame_ms", "host_ms", "cpu_busy_ms", "gpu_eyes_ms", "gpu_3d_ms", "heap_allocs", "draw_calls",
                   "traces"):
        if series not in rs[0]["frame"]:
            continue
        for stat in ("avg", "p50", "p95", "p99"):
            out[f"{series}.{stat}"] = statistics.median(r["frame"][series][stat] for r in rs)
        out[f"{series}.max"] = max(r["frame"][series]["max"] for r in rs)
    for h in rs[0]["hitches"]:
        out[f"hitches.{h}"] = statistics.median(r["hitches"][h] for r in rs)
    for phase in dict.fromkeys(p for r in rs for p in r["gpu_phase_ms"]):  # (a pass that one run had and another didn't: 0)
        out[f"gpu.{phase}"] = statistics.median(r["gpu_phase_ms"].get(phase, 0.0) for r in rs)
    for phase in rs[0]["cpu_phase_ms"]:
        out[f"cpu.{phase}"] = statistics.median(r["cpu_phase_ms"][phase] for r in rs)
    for c in rs[0]["counts"]:
        out[f"count.{c}"] = statistics.median(r["counts"][c]["avg"] for r in rs)
    # The window's parts (vr_bench_mark): each one's worst frame (median over the repeats) and its mean.
    for i, m in enumerate(rs[0].get("marks", [])):
        same = [r["marks"][i] for r in rs if len(r.get("marks", [])) > i and r["marks"][i]["label"] == m["label"]]
        out[f"mark.{m['label']}.max_ms"] = statistics.median(x["max_ms"] for x in same)
        out[f"mark.{m['label']}.avg_ms"] = statistics.median(x["avg_ms"] for x in same)
    # The map loads: each one's total, its first frame, the worst frame of the second after it, and its stages.
    for i, ld in enumerate(rs[0].get("loads", [])):
        same = [r["loads"][i] for r in rs if len(r.get("loads", [])) > i]
        k = f"load{i + 1}"
        out[f"{k}.what"] = ld["what"]
        out[f"{k}.total_ms"] = statistics.median(x["total_ms"] for x in same)
        out[f"{k}.first_frame_ms"] = statistics.median(x["first_frame"]["max_ms"] for x in same)
        out[f"{k}.after_max_ms"] = statistics.median(x["after"]["max_ms"] for x in same)
        for cat, ms in load_categories(ld).items():
            out[f"{k}.{cat}_ms"] = statistics.median(load_categories(x).get(cat, 0.0) for x in same)
    return out


# A load's stages (vr_startup_times' marks) gathered into the phases a reader looks for; the rest stays "other".
LOAD_PHASES = [("command", ("map:", "command:", "load:")), ("bsp", ("server: world model",)),
               ("qc_spawn", ("server: entities spawned",)), ("physics_init", ("server: 2 frames",)),
               ("server_other", ("server:",)), ("models", ("client: models",)), ("sounds", ("client: sounds",)),
               ("lightmaps", ("R_NewMap: lightmaps",)), ("renderer", ("R_NewMap", "client: R_NewMap")),
               ("vr_prepare", ("VR_NewMap",)), ("signon", ("frames to the signon",)), ("first_frame", ("first frame drawn",))]
# Kinds of work across the stages (VR_TimeAdd sums), by the start of their names.
LOAD_WORK = [("textures", "textures processed and uploaded"), ("images", "image files found"),
             ("alias_models", "alias models (.mdl) loaded"), ("normal_maps", "normal maps made"),
             ("extmaps", "external material maps"), ("ragdoll_rigs", "ragdoll: the map's rigs"),
             ("hulls", "hull: the map's brushes"), ("box3d_mesh", "box3d: the world's mesh")]


def load_categories(ld):
    out = {}
    for name, ms in ld["stages"]:
        cat = next((c for c, prefixes in LOAD_PHASES if name.startswith(prefixes)), "other")
        out[cat] = out.get(cat, 0.0) + ms
    for name, ms, _ in ld["work"]:
        for cat, prefix in LOAD_WORK:
            if name.startswith(prefix):
                out[f"work_{cat}"] = out.get(f"work_{cat}", 0.0) + ms
    return out


def loads_report(root):
    """Each loading scenario's loads: the phases (median over the repeats, ms) and the second after."""
    runs = load_runs(root)
    phases = [c for c, _ in LOAD_PHASES] + ["other"] + [f"work_{c}" for c, _ in LOAD_WORK]
    lines = []
    for name, rs in sorted(runs.items()):
        if not rs[0].get("loads"):
            continue
        agg = aggregate(rs)
        lines.append(f"### {name}\n")
        lines.append("| load | total | " + " | ".join(phases) + " | worst after |")
        lines.append("|" + "---|" * (len(phases) + 3))
        for i in range(len(rs[0]["loads"])):
            k = f"load{i + 1}"
            cells = [f"{agg.get(f'{k}.{c}_ms', 0.0):.1f}" for c in phases]
            lines.append(f"| {agg[f'{k}.what']} | {agg[f'{k}.total_ms']:.1f} | " + " | ".join(cells)
                         + f" | {agg[f'{k}.after_max_ms']:.1f} |")
        lines.append("")
    return "\n".join(lines)


def marks_report(root):
    """Each scenario's window parts (vr_bench_mark): the worst and mean frame (median over the repeats)."""
    lines = []
    for name, rs in sorted(load_runs(root).items()):
        marks = rs[0].get("marks", [])
        if not marks:
            continue
        agg = aggregate(rs)
        parts = ", ".join(f"{m['label']} {agg['mark.' + m['label'] + '.max_ms']:.2f}" for m in marks)
        lines.append(f"- {name} (worst frame, ms): {parts}")
    return "\n".join(lines)


def summarize(root):
    runs = load_runs(root)
    if not runs:
        raise SystemExit(f"qvrbench: no runs in {root}")
    rows = {name: aggregate(rs) for name, rs in runs.items()}
    fields = list(dict.fromkeys(k for r in rows.values() for k in r))
    with open(Path(root) / "summary.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["scenario"] + fields)
        for name, r in rows.items():
            w.writerow([name] + [r.get(k, "") for k in fields])
    head = ("scenario", "n", "frame p50", "frame p99", "frame max", "cpu avg", "cpu p99", "gpu eyes avg",
            "gpu eyes p99", "gpu 3D avg", ">2x med", "heap/fr")
    md = ["| " + " | ".join(head) + " |", "|" + "---|" * len(head)]
    for name, r in rows.items():
        md.append(f"| {name} | {r['runs']} | {r['frame_ms.p50']:.3f} | {r['frame_ms.p99']:.3f} | {r['frame_ms.max']:.2f} | "
                  f"{r['cpu_busy_ms.avg']:.3f} | {r['cpu_busy_ms.p99']:.3f} | {r['gpu_eyes_ms.avg']:.3f} | "
                  f"{r['gpu_eyes_ms.p99']:.3f} | {r.get('gpu_3d_ms.avg', 0):.3f} | {r['hitches.over_2x_median']:.0f} | "
                  f"{r['heap_allocs.avg']:.1f} |")
    m = manifest(root)
    md = [f"{k}: {m[k]}  " for k in ("label", "tree", "mode", "reps", "settings") if k in m] + [""] + md
    marks, loads = marks_report(root), loads_report(root)
    if marks:
        md += ["", "## Window parts (vr_bench_mark)", "", marks]
    if loads:
        md += ["", "## Map loads (ms; stages gathered into phases, work summed across them)", "", loads]
    (Path(root) / "summary.md").write_text("\n".join(md) + "\n")
    print("\n".join(md))


GPU_PASSES = ["shadow maps", "world+brush", "alias", "particles", "vr particles", "vr scene effects", "decals", "sky", "water", "translucent",
              "lights", "view model", "heat haze", "blob shadows", "env cube", "bloom", "postprocess", "upscale", "ui",
              "hidden area", "mirror", "spectator", "window view", "eye L", "eye R"]


def gpu_report(root):
    """The GPU benchmark's tables (BENCHMARKS.md, "GPU benchmark"): per scenario, the medians over its runs of the GPU
    frame (the 3D refresh: both eyes, the spectator camera) at p50/p95/p99/max, the eyes' average, the render scale
    (dynamic resolution), the CPU's work; then each GPU pass a frame (all views: nested ones are inside others)."""
    med = statistics.median
    rows = []
    for name, rs in sorted(load_runs(root).items()):
        g = lambda k, s: med(r["frame"].get(k, {}).get(s, 0) for r in rs)
        rows.append((name, len(rs), [g("gpu_3d_ms", s) for s in ("p50", "p95", "p99", "max")] +
                     [g("gpu_eyes_ms", "avg"), g("render_scale", "avg"), g("cpu_busy_ms", "avg"), g("frame_ms", "p99")],
                     {p: med(r.get("gpu_phase_ms", {}).get(p, 0) for r in rs) for p in GPU_PASSES}))
    md = ["| scenario | n | GPU p50 | p95 | p99 | max | eyes avg | scale | CPU avg | frame p99 |", "|---|" * 1 + "---|" * 9]
    md += [f"| {n} | {k} | " + " | ".join(f"{v:.2f}" for v in vals) + " |" for n, k, vals, _ in rows]
    cols = [p for p in GPU_PASSES if any(ph[p] >= 0.02 for _, _, _, ph in rows)]
    md += ["", "| scenario | " + " | ".join(cols) + " |", "|---|" + "---|" * len(cols)]
    md += [f"| {n} | " + " | ".join(f"{ph[p]:.2f}" for p in cols) + " |" for n, _, _, ph in rows]
    (Path(root) / "gpu.md").write_text("\n".join(md) + "\n")
    print("\n".join(md))


def manifest(root):
    path = Path(root) / "manifest.txt"
    return dict(l.split(" ", 1) for l in path.read_text().splitlines() if " " in l) if path.exists() else {}


def compare(base, new, threshold):
    a, b = load_runs(base), load_runs(new)
    ma, mb = manifest(base), manifest(new)
    for key in ("reps", "mode", "settings", "exe_sha256", "progs_sha256", "tree"):
        if ma.get(key) != mb.get(key):
            print(f"note: {key}: baseline {ma.get(key)!r}, new {mb.get(key)!r}")
    for name in sorted(set(a) & set(b)):  # the settings each run recorded (another eye size, a cvar changed...)
        sa, sb = a[name][0]["settings"], b[name][0]["settings"]
        diff = [f"{k} {sa.get(k)}->{sb.get(k)}" for k in sorted(set(sa) | set(sb)) if sa.get(k) != sb.get(k)]
        if a[name][0]["eye_resolution"] != b[name][0]["eye_resolution"]:
            diff.append(f"eyes {a[name][0]['eye_resolution']}->{b[name][0]['eye_resolution']}")
        if diff:
            print(f"note: {name}: settings differ: {', '.join(diff)}")
    print(f"| scenario | metric | baseline | new | change |\n|---|---|---|---|---|")
    flagged = 0
    for name in sorted(set(a) & set(b)):
        ra, rb = aggregate(a[name]), aggregate(b[name])
        extra = [tuple(k.rsplit(".", 1)) for k in ra if (k.startswith("mark.") and k.endswith(".max_ms"))
                 or (k.startswith("load") and k.endswith((".total_ms", ".first_frame_ms", ".after_max_ms")))]
        for series, stat in KEYS + extra:
            k = f"{series}.{stat}"
            if k not in ra or k not in rb:
                continue
            x, y = ra[k], rb[k]
            pct = (y - x) / x * 100 if x else 0.0
            # Past the noise: the relative change and an absolute floor (sub-0.05 ms moves are timer noise).
            flag = abs(pct) >= threshold and abs(y - x) >= (0.05 if series.endswith("_ms") or stat.endswith("_ms") else 0.5)
            flagged += flag
            print(f"| {name} | {k} | {x:.3f} | {y:.3f} | {pct:+.1f}%{' **' if flag else ''} |")
    for name in sorted(set(a) ^ set(b)):
        print(f"| {name} | (only in {'baseline' if name in a else 'new'}) | | | |")
    print(f"\n{flagged} changes past {threshold}% (marked **)")


def validate(root):
    """Each scenario's repeats started their windows with the same edicts, monsters alive and Box3D bodies (exact),
    and decals within 5% (blood and bullet marks of a fight in the set-up land a few more or fewer: they follow the
    threads' timing, not only the seeded random numbers); the same marks; and the map loads the scenario makes."""
    runs = load_runs(root)
    table = scenarios()
    bad = 0
    for name, rs in sorted(runs.items()):
        exact = [tuple(r["counts"][c]["start"] for c in ("edicts", "monsters_alive", "box3d_bodies")) for r in rs]
        decals = [r["counts"]["decals"]["start"] for r in rs]
        same = all(e == exact[0] for e in exact)
        close = max(decals) - min(decals) <= max(2, 0.05 * max(decals))
        frames = [r["frame"]["frame_ms"]["n"] for r in rs]
        marks = [len(r.get("marks", [])) for r in rs]
        loads = [len(r.get("loads", [])) for r in rs]
        want = table[name].loads if name in table else 0
        fixed = not (name in table and table[name].frames == 0)
        ok = (same and close and (not fixed or all(f == rs[0]["frames"] for f in frames)) and all(m == marks[0] for m in marks)
              and all(n == want for n in loads))
        bad += not ok
        print(f"{name:28} runs={len(rs)} frames={frames} edicts/monsters/bodies={exact[0]} decals={decals} "
              f"marks={marks} loads={loads}/{want} {'same' if same and close else 'DIFFERENT'}{'' if ok else '  <- FAIL'}")
    print(f"validate: {len(runs)} scenarios, {bad} failing")
    return bad


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    l = sub.add_parser("list")
    l.add_argument("--group", default="all")
    l.add_argument("--names", action="store_true", help="names only, one a line")
    sp = sub.add_parser("script")
    sp.add_argument("scenario")
    sp.add_argument("--out", required=True)
    sp.add_argument("--tag")
    sp.add_argument("--frames", type=int, default=900)
    sp.add_argument("--hz", type=int, default=90)
    sp.add_argument("--eye", default="2048", help="the mock's eye images: a size (square) or WxH (VD Ultra on a Quest 3: 2688x2784)")
    sp.add_argument("--realtime", action="store_true")
    sp.add_argument("--settings", default="", help="a cfg exec'd before the map (a graphics profile)")
    sp.add_argument("--warm", type=int, help="override the scenario's warm-up frames")
    sp.add_argument("--info", action="store_true", help="print the scenario's base and map (for bench.sh)")
    sp.add_argument("--shot", action="store_true", help="a screenshot after the window (validation)")
    sm = sub.add_parser("summarize")
    sm.add_argument("root")
    c = sub.add_parser("compare")
    c.add_argument("base")
    c.add_argument("new")
    c.add_argument("--threshold", type=float, default=5.0)
    v = sub.add_parser("validate")
    v.add_argument("root")
    br = sub.add_parser("brief")
    br.add_argument("json")
    gp = sub.add_parser("gpu", help="the GPU benchmark's tables: the GPU frame's percentiles and each pass (gpu.md)")
    gp.add_argument("root")
    lr = sub.add_parser("loads", help="the loading scenarios' loads by phase, and every scenario's marks")
    lr.add_argument("root")
    a = p.parse_args()
    if a.cmd == "list":
        table = scenarios()
        for n in select(a.group):
            x = table[n]
            print(n if a.names else f"{n:28} {x.base:5} {x.map or "(none)":14} {'/'.join(x.groups):24} {x.stresses}")
    elif a.cmd == "script":
        sc = scenarios().get(renamed(a.scenario))
        if not sc:
            raise SystemExit(f"qvrbench: no scenario {a.scenario}")
        if a.warm is not None:
            sc.warm = a.warm
        if sc.frames is not None:
            a.frames = sc.frames  # (a fixed sequence of events: its own length; 0 the body's)
        out = Path(a.out)
        motion = out.with_suffix(".motion.txt")
        if sc.motion:
            motion.write_text(sc.motion(a.frames / a.hz + sc.warm / a.hz + 5))
        out.write_text(script(sc, a.tag or sc.name, a.frames, a.hz, a.eye, a.realtime, a.settings,
                              motion.as_posix(), a.shot))
        if a.info:
            print(f"{sc.base} {sc.map or '-'}")
    elif a.cmd == "summarize":
        summarize(a.root)
    elif a.cmd == "compare":
        compare(a.base, a.new, a.threshold)
    elif a.cmd == "brief":
        r = json.loads(Path(a.json).read_text())
        f, c, g = r["frame"]["frame_ms"], r["frame"]["cpu_busy_ms"], r["frame"]["gpu_3d_ms"]
        n = {k: v["start"] for k, v in r["counts"].items() if k in ("edicts", "monsters_alive", "box3d_bodies")}
        extra = ""
        if r.get("loads"):
            extra += "; loads " + ", ".join(f"{x['what']} {x['total_ms']:.0f} ms" for x in r["loads"])
        if r.get("marks"):
            worst = max(r["marks"], key=lambda x: x["max_ms"])
            extra += f"; {len(r['marks'])} marks, worst {worst['label']} {worst['max_ms']:.2f} ms"
        print(f"{r['frames']} frames on {r['map'] or '-'}: frame p50 {f['p50']:.3f} p99 {f['p99']:.3f} max {f['max']:.2f}, "
              f"cpu {c['avg']:.3f}, gpu 3D {g['avg']:.3f} ms; start {n}{extra}")
    elif a.cmd == "gpu":
        gpu_report(a.root)
    elif a.cmd == "loads":
        print(marks_report(a.root))
        print(loads_report(a.root))
    elif a.cmd == "validate":
        sys.exit(1 if validate(a.root) else 0)


if __name__ == "__main__":
    main()
