# Benchmarks: the scenario suite

How to measure Quake VR's speed: the fixed benchmark scenarios and their runner, then the profiling tools in the game. A
current guide for anyone who makes a performance claim. Past runs' tables are in
[archive/BENCHMARKS_LOG.md](archive/BENCHMARKS_LOG.md).

**When:** overnight. Timing runs need the machine to themselves and hold everyone else up. While developing, take no
timings: say in the report what could cost frame time, and the night's run measures it. Trying out a scenario
(`--validate`, `--fast --shared`) is fine at any time; its numbers mean nothing.

The suite is a repeatable benchmarking and profiling round for every part of Quake VR: idle scenes, teleporters, combat,
physics, gore (crowds dismembered at once, limbs lying about, first-cut hitches), particles and decals, dynamic lights,
liquids, texture packs, menus, map loads (by phase, cold and warm) and complex custom maps, in VR (the
mock headset, both eyes drawn) and flat. Each scenario is a fixed script; each run writes one JSON; the runner repeats
them, summarises, and compares a baseline with new results.

- Engine: `vr_bench_begin` / `vr_bench_end` / `vr_bench_seed` (`Quake/vr/vr_bench.cpp`), fed by the profiler's
  always-on phases (no `vr_profile` needed, so the numbers are the game's, not the profiler's).
- Scenarios, summaries, comparison: `Misc/quakevr/bench/qvrbench.py` (versioned with the engine:
  a scenario's commands are this tree's).
- Runner: the kit's `bench.sh` (`C:/OHWorkspace/qvr-kit/bench.sh`, with `bench_maps.ps1` and `bench_sheet.ps1`).

## Running it

```
bash kit/bench.sh <agent> --validate [--scenarios ...]          # each scenario twice, fast, hidden, 120 frames
bash kit/bench.sh <agent> [--scenarios core] [--reps 3] [--frames 900] [--hz 90] [--eye 2048] [--label baseline]
bash kit/bench.sh compare kit/benchresults/baseline kit/benchresults/new [--threshold 5]
bash kit/bench.sh list [<group>]
```

- `<agent>`: any worktree with a kit game folder (`new_agent.sh <agent>`), or `cleanup`. The build in that tree is
  measured; build it first (`build.sh`).
- `--scenarios`: `all`, a group (`core`, `idle`, `teleporters`, `combat`, `melee`, `server`, `physics`, `gore`, `vfx`,
  `lights`, `liquids`, `textures`, `features`, `loading`, `maps`, `flat`, `control`, `play`: realistic gameplay),
  scenario names, or a comma list of them; `bench.sh list` prints every scenario with its groups. Default `core` (13
  scenarios, the round's quick picture).
- Timing runs (the default) are **exclusive** (`run.sh --exclusive`: nothing else runs on the machine) and **paced**
  like a 90 Hz headset (`-RealTime`, `host_maxfps` = `--hz`). `--fast` runs the frames unpaced (throughput), `--shared`
  drops the exclusivity (then the numbers mean nothing: for trying a scenario).
- `--eye`: the mock headset's eye size (2048 square by default; a Quest 3 at 1.0 is about 2064 x 2208).
- `--settings <cfg>`: a graphics profile exec'd before the map (copied into the game folder as
  `qvrbench_settings.cfg`), e.g. the author's own settings or a `vr_graphics_preset`. Without it the agent's baseline
  config is used. Every run's JSON records the settings that change the frame's cost (`profile::settingCvars`).
- Results: `kit/benchresults/<label>/` (`<agent>_<date>_<time>` by default): `manifest.txt` (tree, commit, exe
  hash, options), `<scenario>/r<k>.json` (one per run), `r<k>.log` (the run's bench lines and errors),
  `script.cfg` (exactly what ran), `summary.md` and `summary.csv` (medians over the repeats; `summary.md` ends with
  the window parts' worst frames and the map loads by phase: `qvrbench.py loads <dir>` prints those alone). `--validate`
  also writes a screenshot per scenario and `sheet.png`, a contact sheet of them all.
- Repeats alternate the order (1..n, then n..1) against thermal and driver drift.
- `compare` prints, for each scenario in both, the frame's median and 99th percentile, the CPU's work (mean, p99), the
  eyes' GPU time (mean, p99), the whole 3D refresh's GPU time and the heap events a frame, each window part's worst
  frame (`mark.<label>.max_ms`) and each map load's total, first frame and worst frame after (`load<k>.*`), with the
  change; a change of at least `--threshold` percent and 0.05 ms (0.5 for counts) is marked `**`.
- Time (overnight): a timing run is ~20-40 s (start-up, map load, set-up, 180 frames of warm-up, 900 measured at 90 Hz); `core` x 3
  is ~20 minutes, `all` x 3 about an hour and a half.

## What a run records

`vr_bench_begin <name> [frames | <seconds>s]` records every frame from the next one on, until `vr_bench_end`, the
frame count or the seconds; then writes `<gamedir>/profile/bench/<name>.json` and prints one `vr_bench:` line (and
one per map load in the window). `vr_bench_mark <label>` splits the window into parts (fixed storage, at most 128).
Debug > Profiling and Memory > **Benchmark Capture (10 s)** does the same in the headset (`manual.json`).

| field | what |
|---|---|
| `frame.frame_ms` | each frame's period (its start to the next's): n, avg, p50, p95, p99, max |
| `frame.host_ms` | `_Host_Frame`'s time (the rest is the frame cap's sleep) |
| `frame.cpu_busy_ms` | Host frame time excluding XR waits, window swap and NVIDIA Reflex sleep. The CPU phases report these waits separately. |
| `frame.gpu_eyes_ms` | both eyes' GPU time (timer queries every frame, read back a few frames later; the first 6 dropped) |
| `frame.gpu_3d_ms` | the whole 3D refresh's GPU time (`3D`: both eyes and the mirror in VR, the one view flat) |
| `frame.render_scale` | dynamic resolution's scale as each frame's GPU times were read back (1 with `vr_dynres 0` at `vr_render_scale 1`) |
| `frame.traces`, `draw_calls`, `alias_drawn` | a frame's collision traces, draw calls and alias model instances |
| `frame.heap_allocs` | the main thread's heap events a frame (new, malloc, calloc, realloc); `heap_requested_kib` the total |
| `frame.main_mcycles` | the main thread's CPU cycles a frame, millions (`QueryThreadCycleTime`: a wait that spins counts, a sleep does not) |
| `frame.pose_to_submit_ms` | the latency's proxy: from the frame's pose (the runtime's frame begun, the tracking sampled) to its submit (`xrEndFrame` returned); frames that submitted |
| `hitches` | frames over 11.1 ms (a 90 Hz refresh), 13.9 (72 Hz), 33.3, 100, 250 ms, and over twice the median |
| `cpu_phase_ms` | each always-on phase's CPU time a frame (server, SV_Physics, client read, view entities, screen, eyes, sound, rigid bodies, shadow maps, world+brush, alias, particles, vr particles, decals, 3D) |
| `gpu_phase_ms` | each GPU phase a frame: the eyes, the runtime's calls, shadow maps, world+brush, alias, particles, vr particles, vr scene effects (the sun volume, shafts, beams, tracers drawn with the particles; in vr particles before particlegpu), decals, and (since the GPU benchmark) sky, water, translucent, lights (the clustering), view model, heat haze, blob shadows, env cube, bloom, postprocess, upscale, ui, hidden area, mirror, spectator, window view; 3D. Summed over the views (the spectator's world is in world+brush too); nested ones inside others (translucent holds the translucent water, alias and particles) |
| `counts` | at the start, every 16th frame (avg, max) and the end: edicts, monsters alive, Box3D bodies / awake / contacts, Ironwail's and Quake VR's particles, decals, dynamic lights, shadowed lights |
| `marks` | the window's parts (`vr_bench_mark <label>`: from the next recorded frame to the next mark or the end): each one's frames, first, worst and mean frame, worst CPU work, frames over 33 ms |
| `loads` | each map load that ended (its first frame drawn) inside the window: what (`map e1m1: e1m1`, `changelevel e1m2: e1m2`, `restart e1m1: e1m1`), the map, `total_ms` from the command to the first frame drawn, `frames_to_signon`, its `first_frame` and the worst of the second `after` it (90 frames, as `marks`), its `stages` in order (`vr_startup_times`' marks: `[name, ms]`) and its `work` across them (`[name, ms, count]`: textures, image files, alias models, normal maps, external material maps, ragdoll rigs, hulls...) |
| `settings`, `eye_resolution`, `gl_renderer`, `map`, `date` | the context |

Percentiles are nearest-rank over all the window's frames (hitches included). The recorder stores a few numbers a
frame into vectors reserved at `vr_bench_begin` (no allocation while recording, so the heap counts are the game's).

**Per-scope detail**: the suite measures whole frames and the phases above. For a call tree of a scenario, run it with
`vr_profile 1` added (or the CSV capture, `vr_profile_csv 1`, a row a second per system): `qvrbench.py script <name>
--out x.cfg`, add the line before `vr_bench_begin`, and run it with `run.sh --exclusive`. The profiler's own cost then
shows in the numbers (its timer queries every `vr_profile_gpu` frames).

## Determinism

The game's clock is fixed (`vr_fixed_frames 1`, `vr_fixed_frames_rate` = `--hz`): every frame advances the same game
time, so a scenario's simulation is the same however fast the frames come (paced, unpaced, a slower machine).
`vr_bench_seed 7` restarts the server's random numbers (the game code's `random()`: their own stream, `sv_random_seed`) and the
C library's (the client's effects) before the map and again before the set-up; `vr_particle_seed 7` the particles'. The
set-ups use the test commands' fixed positions (relative to the player's spawn or a `setpos`), and the effects' random
positions come from Python's `random.Random(7)`/`(11)` when the script is written. `qvrbench.py validate` checks that
every repeat started its window with the same edicts, monsters alive and Box3D bodies, and decals within 5% (a fight's
blood and bullet marks during the set-up land a few more or fewer: `combined` 51/53, `tour_warden` 353-363, its monsters
shooting each other on load). Things that still vary: the threads' timing (Box3D's step is deterministic; the pool's
work order is not, nor is anything that reads the wall clock), so combat scenarios drift apart over their windows. Their
means are the measure, with three repeats or more.

## The scenarios

The table explains most of them; `python Misc/quakevr/bench/qvrbench.py list` prints all of them with their groups
(also `timedemo`, `armed`, `rig2`, `profile`, `perf1114`, `pcprof`, `geomod`, `fly`, `flyflat`);
`script <name> --out x.cfg` the exact commands. The firing range's (`vrfiringrange`) fixtures stand at its spawn
(316 -556); `vr_physics_spawn` puts monsters and torches ahead of the player.

| scenario | groups | map | purpose and set-up |
|---|---|---|---|
| `idle_e1m1` | idle/core | e1m1 | The floor every other scenario adds to: E1M1's start, nothing moving (notarget), both eyes drawn. |
| `idle_e1m1_flat` | idle/flat | e1m1, flat | The same view in flat mode (vr_enabled 0): what the desktop game costs, and the VR overhead by difference. |
| `idle_e1m1_qrp` | idle/textures | e1m1 (QRP) | idle_e1m1 on the QRP base: texture memory and sampling cost of the replacement pack. |
| `idle_range` | idle/core | vrfiringrange | The firing range at its spawn: Quake VR's content (props, text boards, decals) without action. |
| `idle_start_flat` | idle/flat | start, flat | The start map's hall in flat mode (its teleporters in view), for the flat build's own baseline. |
| `teleporter_start` | teleporters/core | start | Looking through the episode teleporter from its doorway: the destination scene, lights and entities per eye. |
| `teleporter_start_off` | teleporters/control | start | teleporter_start with vr_teleporters 0: the portal's whole cost by difference. |
| `teleporter_start_flat` | teleporters/flat | start, flat | teleporter_start in flat mode. |
| `teleporter_ai_24` | teleporters/combat | start | Monsters' one-hop portal perception and fire across the gate (the perf suite's portal_enemies). |
| `teleporter_loop_r0`..`r3` | teleporters/recursion (r2: core) | vrteleporters | Gates within gates: the loop's west gate 40 units out filling the view (it shows itself and T's north gate) at `vr_portals_recursion` 0-3: each level's views by difference. |
| `combat_48` | combat/core | vrfiringrange | Grunts, ogres, knights and scrags against a god-mode player: AI, traces, missiles, gore, decals, sounds. |
| `ai_crowd_64` | combat/server | vrfiringrange | The server's side alone: 64 awake monsters chasing and shooting (r_drawentities 0, looking up): AI, movetogoal, traces, game code; the rendering left out. |
| `ai_crowd_64_quakeai` | combat/control | vrfiringrange | ai_crowd_64 with `vr_ai_enhanced 0` (Quake's AI: no stealth senses, noise, investigation): the enhanced AI's cost by difference. |
| `combat_48_spectator` | combat/features | vrfiringrange | combat_48 with vr_window_view 2 (the recording camera drawn every frame): the spectator view's cost. |
| `combat_48_bullettime` | combat/features | vrfiringrange | combat_48 with bullet time running all through: the time scale, the slowed sounds and the colour pass. |
| `melee_punch_8` | combat/melee | vrfiringrange | Scripted jabs (vr_mock_play, no recorded takes needed) into a ring of grunts: the melee and hit systems, knockdowns, wounds. |
| `props_500_active` | physics/core | vrfiringrange | vr_physics_bigpile mixed 500 with a blast every 90 frames: Box3D step, write-back, prop rendering. |
| `props_500_settled` | physics | vrfiringrange | The same pile left to settle (900 frames): what sleeping bodies still cost. |
| `ragdolls_32_active` | physics/core | vrfiringrange | 32 grunts killed by blasts (vr_ragdoll_max 32), then blasted every 90 frames: ragdoll joints, gore. |
| `ragdolls_32_settled` | physics | vrfiringrange | The same ragdolls left to settle. |
| `particles_dense` | vfx/core | vrfiringrange | 80 particles of smoke, blood or big smoke every 4 frames plus small blasts: particle fill rate, the retro particle path. |
| `explosions_3s` | vfx | vrfiringrange | vr_explosion_debris_test every 24 frames: explosion sprites, debris chunks and their lights. |
| `explosions_storm` | vfx/physics | vrfiringrange | vr_explosion_debris_test every 4 frames: the debris pool full, many short lights. |
| `explosions_storm_bullettime` | vfx/features | vrfiringrange | explosions_storm with bullet time running all through: its look, the slowed debris (and the distortion trails with no projectiles). |
| `bullettime_trails_64` | vfx/features | vrfiringrange | vr_bullettime_trails_test 8 shots across the view every 10 frames in bullet time: the distortion trails' pool (64) full, the scene's copy and the bend (vr_bttrails.cpp). |
| `decals_1024_stream` | vfx/core | vrfiringrange | 1400 pellets fill the 1024-mark pool, then a shot every 4 frames: decal insertion, the world decal grid. |
| `decals_blood_4096` | vfx | vrfiringrange | vr_decal_stress fills a 4096-mark pool with large blood marks, then adds one every 4 frames. |
| `decals_pile` | vfx | vrfiringrange | 768 blood marks piled on one spot of the floor (`vr_decal_stress 64 32 cluster` x 12), looked at; `vr_decal_bucket_max 32` (shipped). Compare `world+brush` in `gpu_phase_ms`. |
| `decals_pile_255` | vfx | vrfiringrange | The same pile with `vr_decal_bucket_max 255` (the limit before 2026-10-12). |
| `torches_32` | vfx/lights | vrfiringrange | 32 more wall torches (35 emitters): fire particles, their lights. |
| `lights_32` | lights/core | vrfiringrange | vr_light_test x32 ahead: dynamic lights, their shadow maps (vr_shadow_dlights' slots), lit models. |
| `lights_32_noshadows` | lights/control | vrfiringrange | lights_32 with vr_shadow_dlights 0 and vr_shadow_maplights 0: the shadows' share. |
| `flashlight_e1m1` | lights/features | e1m1 | E1M1's start with the flashlight in the off hand, on and pointed ahead (its spot light's shadow tile: shadow_dlights 1). |
| `maplights_vrstart` | lights/maplights | vrstart | By the terrace's west brazier facing the Quake lectern: the flames' shadowed lights, map lights. With `--settings` files setting `vr_shadow_maplights` (0, 2, 3, 4): their cost. |
| `maplights_e2m1` | lights/maplights | e2m1 | E2M1's start, nothing moving: a dense id map's map lights shadowing the player's body. |
| `water_range_surface` | liquids | vrfiringrange | Standing at the firing range's pool, looking down at the water. |
| `water_range_under` | liquids | vrfiringrange | Under the firing range's pool (setpos 600 450 -150). |
| `slime_e1m1` | liquids | e1m1 | At round 21's slime test spot (setpos 200 2820 -60: the pool and two grunts in view; not under the surface). |
| `lava_e1m7` | liquids | e1m7 | Facing E1M7's lava (setpos -50 48 20). |
| `parallax_e1m1_qrp` | textures | e1m1 (QRP) | QRP base, parallax steps 32, looking along a wall: the parallax shader's worst case. |
| `parallax_e1m1_qrp_off` | textures/control | e1m1 (QRP) | parallax_e1m1_qrp with vr_parallax 0. |
| `menu_open_e1m1` | features | e1m1 | idle_e1m1 with the VR settings menu open: the 3D text and panels' cost. |
| `gore_slash_32` | gore/core | vrfiringrange | `vr_limb_test 4` on 32 grunts at once (`vr_gore_test_crowd`): 32 limbs cut, 32 ragdolls made in one frame; then the falling. Marks `before`, `blow` (6 frames), `after`. |
| `gore_dismember_16` | gore | vrfiringrange | 16 corpses (slashed in the set-up, settled) cut apart in one frame (`vr_limb_test 3`: whole limbs, then the head). |
| `gore_blast_crowd_32` | gore/physics | vrfiringrange | Four 120-damage blasts (`vr_physics_blast`) among 32 grunts, knights, enforcers and ogres: kills, limbs popped (`vr_limbs_blast_chance`), gibs, ragdolls. |
| `gore_gib_limbs1_24` | gore | vrfiringrange | 24 grunts gibbed at once (`vr_limb_test 10`) with `vr_gib_limbs 1`: their limbs besides Quake's gibs. |
| `gore_gib_limbs2_24` | gore | vrfiringrange | The same with `vr_gib_limbs 2`: the limbs instead of the meat gibs. |
| `gore_gib_limbs0_24` | gore/control | vrfiringrange | The same with `vr_gib_limbs 0`: Quake's gibs only (the limbs' share by difference). |
| `gore_headpop_24` | gore | vrfiringrange | `vr_decap_test 14` on 24 grunts at once (a super shotgun headshot each, `vr_decap_pop_roll 0`: every head pops). |
| `gore_limbs_64` | gore/physics | vrfiringrange | `vr_limb_test 11` with `vr_limbs_max 64`: 128 limbs thrown, 64 kept, settled: what many limbs lying about cost. |
| `gore_limbs_cap` | gore/physics | vrfiringrange | gore_limbs_64, then 128 more thrown every 45 frames: the cap removing the oldest (churn). |
| `gore_first_cuts` | gore | vrfiringrange | Each of 14 rigged kinds spawned (`impulse 241`) and slashed at a limb, twice round: marks `spawn<r>_<kind>`, `cut<r>_<kind>`: the first cut's hitch against the second's. |
| `load_e1m1` | loading/core | (none) | `map e1m1` cold (nothing loaded before), again warm, then `restart`: each load by phase (see "Map loads"). |
| `load_e1m1_qrp` | loading/textures | (none, QRP) | load_e1m1's cold and warm loads on the QRP base: replacement textures, their material maps. |
| `load_session_qrp`, `load_session_qrp_flat` | loading/textures (+flat) | (none, QRP) | A play session's loads on QRP: `map start` (cold), `changelevel e1m1`, `changelevel e1m2` (each map new to the session: the warm loads of play), `changelevel e1m1` (back: its images in vr_image_cache), and the frames after each; `_flat` in flat mode. archive/ROUND24.md "Faster map loads". |
| `load_e4m7` | loading | (none) | `map e4m7` (id's biggest BSP, 1.5 MB) cold and warm. |
| `load_hip1m1` | loading | (none) | `map hip1m1` from Quake's campaign (the campaign switch rebuilds the game folders), again, then `map e1m1` (the switch back). |
| `load_changelevel` | loading | e1m1 | `changelevel e1m2` from E1M1 (the in-game path), then `changelevel e1m1`. Replaces `mapload_e1m2`. |
| `load_reloads` | loading, maps | (none) | warden cold, `restart`, `map warden` again; ad_grendel cold, `restart`; e1m1 cold, `restart`, `changelevel e1m2` and back (one run: nine loads). The loads that get the last load's hulls back (`vr_hull_keep`) against the cold ones. |
| `load_warden` | loading/maps | (none) | `map warden` (15.4 MB BSP) cold and warm. |
| `load_ad_grendel` | loading/maps | (none) | `map ad_grendel` cold (its map package mounted) and warm. |
| `timedemo_demo1_flat` | loading/flat | start, flat | The classic `timedemo demo1` in flat mode inside the window: a replayed game's frames (its own fps line too). |
| `tour_warden` | maps | warden | warden: the spawn and five pickups' places, each looked at four ways: heavy geometry, many lights and entities. Monsters asleep (notarget). |
| `tour_apsp3` | maps | apsp3 | apsp3: the spawn and five pickups' places, each looked at four ways: heavy geometry, many lights and entities. Monsters asleep (notarget). |
| `tour_ad_grendel` | maps | ad_grendel | ad_grendel: the spawn and five pickups' places, each looked at four ways: heavy geometry, many lights and entities. Monsters asleep (notarget). |
| `tour_ad_soltower1e` | maps | ad_soltower1e | ad_soltower1e: the spawn and five pickups' places, each looked at four ways: heavy geometry, many lights and entities. Monsters asleep (notarget). |
| `tour_basetohell` | maps | basetohell | basetohell: the spawn and five pickups' places, each looked at four ways: heavy geometry, many lights and entities. Monsters asleep (notarget). |
| `tour_vanisch01` | maps | vanisch01 | vanisch01: the spawn and five pickups' places, each looked at four ways: heavy geometry, many lights and entities. Monsters asleep (notarget). |
| `tour_warden_flat` | maps/flat | warden, flat | tour_warden, flat. |
| `tour_mg3_<map>` | mg3/maps | map1, map2, secret2 (MG3) | Dawn of the Machine's map at skill 2: the spawn and five pickups' places, four ways each, monsters asleep. Needs the owned rerelease MG3 data (`vr_campaign_native mg3` in the script). |
| `mg3_<map>_awake` | mg3/combat | map1, map2, secret2 (MG3) | The map's whole count (`vr_test_monsters 4`: the deferred ones brought in) woken at once (`vr_test_monsters 2`), hunting the god-mode player at the spawn. |
| `mg3_<map>_kill`, `mg3_map2_kill_r32` | mg3/gore | map1, map2, secret2 (MG3) | As `_awake`, then every monster killed in one frame (`vr_test_monsters 3`), `vr_ragdoll_max` 8 (shipped) or 32: the deaths' frame (`blow`) and the bodies falling (`after`). |
| `play_e1m1_fight` | play/combat | e1m1 (skill 2) | Realistic play: E1M1's computer room (`setpos 1312 1150 -240`, its 4 grunts ahead), 3 dogs and 2 grunts more, hostile; the shotgun in the main hand aimed at the nearest live monster (`vr_mock_hand_aim main monster`), a shot every 50 frames. |
| `play_e1m1_lights` | play/lights | e1m1 (skill 2) | The same room with 3 grunts and a dog more (E1M1's own kinds: their ragdoll rigs made at the map's start), the flashlight on, the rocket launcher fired every 70 frames: a fight's dynamic lights, explosions, gibs, blood. |
| `play_vrstart_walk` | play/maps | vrstart | The hub as first seen: the mock autopilot walks the pier and the stairs to the gate's terrace (`vr_mock_walk_to`), then the head turns round once over the island. |
| `play_teleporters_turn` | play/teleporters | vrteleporters | The T room's middle (`setpos -1280 600 24`): its east, north and west (loop) gates, the head turned 90 degrees either way twice: one to three portal views a frame. |
| `play_props_fire` | play/physics | vrfiringrange | 40 props (`vr_physics_bigpile 40 260 mixed`), 3 crates and 2 grunt corpses set on fire (`vr_burn_test 1`), 4 wall torches, a small blast in the pile every 180 frames. |
| `combined` | combat/physics/vfx/lights/core | vrfiringrange | Everything at once (the perf suite's combined): the frame's worst realistic mix. |
| `armed_16` | r25/combat | vrtesthall | Scene `bench_armed16`: 8 grunts and 8 enforcers armed (shotguns, dual shotguns and nailguns, swords, axes, chainsaw, rocket launcher, laser rifle, thunderbolt, Mjolnir), hostile; the player's shotgun on the nearest every 50 frames: arm IK, skinning, upper body and legs, their shots and strikes. |
| `armed_16_melee` | r25/combat/melee | vrtesthall | The same scene, the player's fists jabbing (`vr_mock_play`) as they close in: their strikes, parries, knockdowns. |
| `crowd_ad_40` | r25/combat | vrtesthall | Scene `bench_crowd_ad`: 40 monsters of 20 kinds, Quake's and Arcane Dimensions' (the toolgun's AD entries), hostile; the player's shotgun every 50 frames. |
| `tanks_fields` | r25/physics/vfx | vrtesthall | Scene `bench_tanks`: 4 flamethrowers and 4 poison sprayers lying among grunts, crates and explosive boxes; blasts burst the tanks (marks `burst_fire`, `burst_poison`), then break the crates and boxes (`break`): fire fields, poison clouds, ragdolls, pieces. |
| `fight_<map>` | r25/maps | ad_sepulcher, ad_tears, ad_crucial (native AD), hip2m5, r2m7, e4m7 | The map at skill 2: its spawn and two pickups' places, 300 frames each, the head turning round, god and notarget off (what is near comes for you). |
| `load_ad_sepulcher`, `load_ad_tears` | r25/loading | (none) | AD's 42 MB and 85 MB BSPs loaded cold (and sepulcher warm). |
| `saveload_e1m1` | r25/loading | e1m1 | A fight in E1M1's computer room saved (`save qvrbench`, into the agent's own game folder) and loaded twice: the save's frame (mark `save`), each load by stage. |
| `gpu_fields_inside` | gpu/vfx | vrtesthall | Scene `bench_tanks` with the flamethrowers' and sprayers' tanks burst in the set-up, the player standing among the fire fields (`setpos 50 -48 24`) facing the poison clouds: big soft particles seen from inside. |
| `gpu_shore_spray` | gpu/liquids | vrtesthall | vrtesthall's pool from its west edge (`setpos 180 -256 24`, looking down 20 degrees): the shore's foam and spray along its walls, the water. |

Group `gpu` (the GPU benchmark, "GPU benchmark" below) also takes `idle_e1m1`, `fight_ad_tears`, `fight_ad_sepulcher`,
`play_ad_tfuma_fight`, `armed_16`, `crowd_ad_40`, `combined`, `particles_dense`, `explosions_storm`,
`gore_blast_crowd_32`, `lights_32`, `flashlight_e1m1`, `tanks_fields`, `water_range_surface`, `lava_e1m7`.

Group `pcperf` (the PC profiling round of 2026-11-28, archive/ROUND26.md "pcperf"): each feature of 11-27/28 with its
control. `armour_beasts16` (scene `bench_beasts_armour`: 10 ogres, 2 rottweilers, 2 scrags, 2 fiends in full armour,
hostile, the shotgun every 50 frames), `_bare` (scene `bench_beasts_bare`: the same, no armour), `_flat`;
`dazzle_armed16` (`bench_armed_mix16` with the flashlight in their faces), `_off` (`vr_agrunt_dazzle 0`), `_flat`;
`rails_dropped32` (`bench_armed_mix32` all killed in the set-up: the guns lying with their bayonet mounts), `_off`
(`vr_attach_mount_dist 0`); `wheel_open_e1m1` (the weapon wheel held open, every weapon), `holster_menu_open_flat` (the
flat holster menu held open: its body preview).

**Flat scenarios and flat play:** the `flat` scenarios set `vr_enabled 0`; flat-screen play itself (`flatplay::active`:
the holster menu, the flat body, the flat hands' systems) needs the `-flatscreenmode` start argument, which `bench.sh`
does not pass (`holster_menu_open_flat` then shows no menu). `Misc/quakevr/bench/ab_trees.py` passes it.

**A/B of two trees**, overnight (`Misc/quakevr/bench/ab_trees.py --label L --scenarios ... --trees old,new`): the same scenarios on
two kit trees (an older commit: `new_agent.sh <name> <commit>`, then `build.sh <name> --lto`), interleaved by scenario
and repeat, each run exclusive and paced, after waiting for the machine to be idle (other workers' builds made `core`
read 15-25% slower with 100-500 ms hitches on 2026-11-28: `--exclusive` keeps other games out, not compiles). Then
`bench.sh compare L/old L/new`.

### Tours of complex custom maps

`tour_<map>`: the spawn and five pickups spread over the map (`bsp_waypoints.py`: every n-th item or weapon in the
BSP's entity order, raised to a standing player's origin), each looked at in four directions for an equal share of the
window; monsters asleep (`notarget`). The waypoints are pasted into `qvrbench.py` (`TOURS`), so a tour never changes
unless the map does. The maps are only those already on this machine; `bench_maps.ps1` (run by `bench.sh`) makes them
playable in the agent's game folders with links, no copies:

| map | from | BSP | edicts at the start |
|---|---|---|---|
| `warden` | the author's checkout, `quakevr/maps` (not in git) | 15.4 MB | 706 (74 monsters) |
| `apsp3` | the author's checkout, `quakevr/maps` (not in git) | 6.8 MB | 818 (132 monsters) |
| `ad_grendel` | Map Library package (Steam Quake's `qvr_addons`) | 11.8 MB | 1164 (91 monsters) |
| `ad_soltower1e` | Map Library package | 2.9 MB | 576 (43 monsters) |
| `basetohell` | Map Library package | 1.4 MB | 306 (77 monsters) |
| `vanisch01` | Map Library package | 6.3 MB | 304 (42 monsters) |

`vrwip` (the author's work in progress) is linked too but has no tour (23 edicts). Candidates worth installing
through the Map Library for heavier geometry (not downloaded; sizes from the Quaddicted index): **Ter Shibboleth**
(Orl, 69 MB, id1 maps: famously dense brushwork), **Honey** (czg, 20 MB), **The Forgotten Sepulcher** (Giftmacher and
sock, 29 MB, needs Arcane Dimensions), **Arcane Dimensions 1.81** (306 MB, played by Quake VR's own game code), **Alkaline 1.2**
(383 MB), **Coppertone Summer Jam 2** (195 MB). Once installed, `bsp_waypoints.py <bsp>` gives the tour's waypoints.

### Gore

`gore_*`: limb gore and head pops at a crowd's scale, on the firing range. `vr_gore_test_crowd <units>` (Debug > Gore
Tests > Crowd Gore Tests) makes `vr_limb_test` and `vr_decap_test` act on every monster that near you at once, in one
server frame, each as if it were the nearest (shots fired from just before it, not through the others), quietly: one
`goretest: crowd` line (cuts, pops, heads, limbs lying). The blow scenarios mark the window `before` (10 frames),
`blow` (the blow's frame and the 5 after) and `after` (the parts falling): compare `mark.blow.max_ms` (the blow's
hitch) and the `after` part's mean. `gore_first_cuts` spawns each rigged kind in turn (the firing range's dispenser
numbers, `vr_test_spawn`: grunt, ogre, zombie, shambler, scrag, knight, death knight, dog, enforcer, fiend, vore,
gremlin, scourge, mummy) and slashes it at a limb 25 frames later, twice round: `cut1_<kind>`'s worst frame is the
first cut of that kind (its limb models, its ragdoll's first use: whatever the build does then; limb models
precached at the map's start would move it into the load), `cut2_<kind>` the same cut warm, `spawn<r>_<kind>` the
spawn's own frames.

### Map loads

`load_*`: the window spans one or more loads (`loads_body`: a mark, the command, 150 frames), as long as its body
(`vr_bench_begin` without a count, `vr_bench_end` after it: a load's frames are not known in advance; the VR runtime's
loading frames count among them). Each load that ends inside the window is in the JSON's `loads`: the engine's load
timing (`vr_startup_times`, Debug > Profiling and Memory > Load Times) from the command (`map`, `changelevel`,
`restart`, `load`: `VR_TimeLoadCommand`) to the first frame drawn, stage by stage, and the kinds of work summed across
the stages. `qvrbench.py loads <dir>` (and `summary.md`) gathers the stages into phases (medians over the repeats):

| phase | stages |
|---|---|
| `command` | `map:` the map package's folders mounted, the campaign's game folders (a switch rebuilds them), the old server shut down; the rest to the spawn |
| `bsp` | `server: world model (BSP)`: the BSP read, its world textures loaded and uploaded (with their external maps) |
| `qc_spawn` | `server: entities spawned`: the game code's spawn functions, the models and sounds they precache (alias models loaded, their skins and normal maps) |
| `physics_init` | `server: 2 frames`: the first two server frames (Box3D's world, the ledges, the ragdoll rigs) |
| `server_other` | clear memory, progs, submodels, baseline and serverinfo, the VR after-load work |
| `models`, `sounds` | the client's precache (mostly already loaded by the server) |
| `lightmaps`, `renderer` | `R_NewMap`: lightmaps, brush model buffers, sky and fog |
| `vr_prepare` | `VR_NewMap`: the decal and particle atlases, detail textures, liquids, the view's models, the torch, casings, debris, muzzle flash, wall torches, the GL object count |
| `signon` | the load's frames before the signon, the rest of them |
| `first_frame` | the first frame drawn (its shaders' and textures' first use) |
| `work_*` | across the stages: textures processed and uploaded, image files decoded, alias models, normal maps made, external material maps, ragdoll rigs, hulls, Box3D's mesh |

Cold and warm: a scenario with no map before its window makes the process's first load of its map cold for the
engine (its caches empty: models, skins, normal maps; the shaders' first use); the OS's file cache is whatever earlier
runs left (a true cold disk is not reproducible here). The second load of the same map is warm: alias models and
their skins stay loaded between maps, the world's textures do not. `restart` reloads the server only (the client
reconnects). Loads run unpaced (`host_maxfps 0`) so the load's frames hold no frame cap's waits; the second after
each (`after`) is the worst frame of the first 90 frames drawn (first-use hitches). A saved game's load
(`load`) is timed by the engine too (the stage `load: the saved game's entities`) but has no scenario: it would write a
save into the kit's game folder.

### Gaps

- **The headset's runtime.** The mock has no compositor: `xr wait` and `xr submit` are near zero, there is no
  reprojection, no transport (Virtual Desktop, Link). Real-headset pacing needs a run in the headset
  (Benchmark Capture in the Debug menu writes the same JSON there).
- **Sound** is off (`-nosound`, as every kit run): the spatial audio has its own benchmark (`vr_snd_bench`,
  "Profiling in the game" below).
- **Recorded melee takes**: `melee_punch_8` uses a scripted jab (`vr_mock_play`), not the author's takes, which are not
  in `quakevr/motions/` now (eval.sh fails the same way). Replaying takes (`vr_motion_play`) inside a bench window is
  the natural next scenario once they are back.
- **GPU per pass** comes from the always-on phases (`gpu_phase_ms`: since the GPU benchmark also sky, water,
  translucent, bloom, postprocess, upscale, spectator...). Finer GPU scopes (each eye's apart, the haze's copy, the
  half-size particles, portals) exist only in `vr_profile`'s call tree, not in the JSON.

**Gameplay apart from loading:** a gameplay scenario's
set-up ends with `vr_ao_finish` (waits for the models' occlusion bakes the load and the set-up's spawns started: 9 s
of 4 threads after the firing range loads), so no load work runs inside its window; the `load_*` scenarios keep their
loads (that is what they measure). For VTune, `vr_bench_profiler 1` resumes its collection for each window alone, `2`
for each map load alone (the command to the first frame drawn), with VTune started paused:
`Misc/quakevr/bench/qvrprof.sh` runs a scenario that way (or under Nsight Systems).
- **Flat mode** frames are paced by the window's swap (`swap` ~2.4 ms of the frame in fast mode): compare flat
  scenarios by `cpu_busy_ms` and `gpu_3d_ms`, not `frame_ms`.

## Past runs

The tables of every dated run are in [archive/BENCHMARKS_LOG.md](archive/BENCHMARKS_LOG.md), under the same headings.
Their numbers are of old builds: compare two builds with a new A/B, not with those tables. What they settled:

| Run | What it settled |
|---|---|
| Profiling run (2026-10-08), with its "Follow-up" and "Second follow-up" | Every scenario held 90 Hz. Teleporter views cost 30-41% less CPU; particle lighting, the decal grid, debris traces and shadow casters made cheaper |
| Dawn of the Machine (2026-10-08) | Its three heaviest maps hold 90 Hz with every monster awake |
| Half-resolution retro particles (2026-10-08) | Not worth it: a visible change for a small GPU gain, so `vr_particle_retro_halfres` stays 0 |
| The decal grid once a frame (2026-10-08) | A small saving; the point is that both eyes show the same marks |
| Gameplay profiling pass (2026-10-10) | The hitches were guns' convex pieces cut at first use: now kept on disk (`vr_gun_pieces_cache`) |
| Overnight profiling round (2026-10-25) | No single hot spot in a steady frame. Slow frames in ad_tears' swap were the hidden test window with the spectator view, not the game |
| GPU benchmark (2026-10-25) | Below |
| Spectator camera (2026-10-25) | It costs nothing while the window is minimized; its cost follows its pixels |
| Frame spikes (2026-10-25) | Most were first-use work, now done in the map's load |
| Performance batch 3 (2026-10-25) | Restarts keep the crates' and rocks' layouts; AD monsters' death assets load at their spawn |
| Flat profile (2026-12-03) | Flat play is limited by the CPU, not the GPU, at 3440x1440 on an RTX 4090 |

### GPU benchmark

How much of a 120 Hz frame (8.33 ms) the GPU takes for a Quest 3 through Virtual Desktop at "Ultra" (2688x2784 an eye):

```
python Misc/quakevr/bench/gpu_settings.py <the player's quakevr/ironwail.cfg> <dir>     # -> gpu_fixed.cfg, gpu_dynres.cfg
bash kit/bench.sh <agent> --scenarios gpu --reps 3 --hz 120 --eye 2688x2784 --settings <dir>/gpu_fixed.cfg --label <name>
python Misc/quakevr/bench/qvrbench.py gpu kit/benchresults/<name>                # gpu.md: the tables
```

Build with `build.sh <agent> --lto` first. `gpu_dynres.cfg` is the same with dynamic resolution on. In October an RTX
4090 held 120 Hz in every scenario but `combined`; the world was the largest pass and the spectator camera the second.

**What the mock headset does not emulate:** the runtime's own GPU work (composition and the video encode, on the same
card); the Quest 3's wider, asymmetric field of view and its real visibility mask; `xrWaitFrame`'s pacing. Timestamps
are wall time between two points on the GPU, so where the CPU submits slowly they include the GPU's waiting.

### Fly-throughs

Groups `fly` (in the mock headset) and `flyflat`: a noclip flight along a fixed route through a map's open air, monsters
asleep, with a mark every 240 frames, over id's maps, Quake VR's own and two of Arcane Dimensions'. The routes are in
`Misc/quakevr/bench/fly_routes.json`, written once by `fly_routes.py`, so a run never depends on parsing the maps.

### Windows hybrid CPUs

The main client, Vulkan recording and presentation threads ask Windows for the fastest CPU class.
This uses [thread CPU Sets](https://learn.microsoft.com/en-us/windows/win32/procthread/cpu-sets)
and the [efficiency class reported by Windows](https://learn.microsoft.com/en-us/windows/win32/api/winnt/ns-winnt-system_cpu_set_information).
The game leaves existing process or thread assignments and restricted affinity masks alone.
The preference needs one processor group, more than one CPU class and at least three physical
cores in the fastest available class. The job pool and dedicated server keep their usual scheduling.
The same three threads, and the sound mix's own, also run one step above normal priority: a blast puts work
on every pool worker, and at the same priority Windows left the mix's thread asleep for over 2 ms (the main
thread then mixed the sound itself, 0.6 to 0.95 ms) and now and then took the main thread's core away.
Launch with `-nocpupreference` to compare against the system default (the mix's thread keeps its step).

On an i9-13900K and RTX 4090, a hidden 3440×1440 `vrstart` run at FOV 95, DLAA, 2× frame
generation, HDR and Reflex Boost showed long CPU stalls when Windows moved rendering to slower cores.
Two runs per condition in opposite orders sampled 725 real frames each at spawn and while turning.
The table averages the four samples per condition, including the per-run percentiles.

| Threads preferring fast cores | Presents/s | 3D CPU p95 (ms) | Present gap p99 (ms) |
| --- | ---: | ---: | ---: |
| System default | 258.1 | 5.81 | 9.14 |
| Recording and presentation | 300.3 | 3.37 | 6.34 |
| Main | 314.2 | 2.36 | 6.84 |
| All three | 345.2 | 1.86 | 4.80 |

These are application presentation calls. The display can show fewer frames. In earlier runs
where Windows already kept the threads on performance cores, the same preference made little
difference. Measure both frame times and presentation gaps in the target environment.

## Profiling in the game

**Where the time goes, while you play** : Advanced Settings > Debug > Profiling and
Memory.

- **Profiler Panel**: *In Front* floats a table a metre ahead (it turns after you when you look 30 degrees away);
  *Over the Wrist* puts it above the wrist gadget's hand. Each line is one of the game's systems (Box3D, QuakeC, the
  world's drawing, the shadow maps, waiting for the headset...): its milliseconds a frame over the last second, its
  worst frame, and a bar against the frame's budget (the whole bar: one refresh, 11.1 ms at 90 Hz). Blue: the CPU's
  work; grey: waiting (not work); gold: the GPU's; red: one system over the whole budget by itself. The top lines:
  the frame rate, the CPU's work ("busy": without the waits), the GPU's, and each group's total.
- **CSV Capture**: turn it on, play what feels slow, turn it off. Each second is a row of
  `quakevr/profile/systems_<date>_<time>.csv` (a column per system, its average and worst frame, the GPU's, the
  counts), for a spreadsheet.
- **Hitch Log** (Over 1.5 Frames by default): while the panel or a capture is on, every frame that takes longer goes
  to the console and `quakevr/profile/hitches_<date>_<time>.csv`, with what took the time: the systems, and the
  three costliest scopes by name (e.g. `screen/3D/eye L/scene/vr opaque (text3d)/decals 423.3` for the first decal).
- **Print Report**: the last 5 seconds' table in the console (`vr_profile_report [seconds]`; with `-condebug` it is
  in `qconsole.log` too).
- **Detail**: *Every Trace and Builtin* also times each collision trace and each builtin call of the game code apart
  (dearer).

The game code's time by function is Tracy's ([TRACY.md](TRACY.md)): `vr_qcprofile`, `profile_qc` and Quake's `profile`
went with the QuakeC interpreter (2026-12-01).

**The edict index** (`vr_edictindex.cpp`): the game's searches by classname, by flags and by a few more fields step
through an index instead of every edict. `vr_edictindex_stats` prints its searches, rebuilds and edicts read again since
the last call.

In the console: `vr_profile_overlay 1` / `2`, `vr_profile_csv 1` / `0` (or `vr_profile_csv_toggle`, to bind to a key),
`vr_profile_hitch 1.5`, `vr_profile_detail 2`, `vr_profile_gpu 4` (the GPU's times on one frame in 4: each timer query
stalls the GPU a little; 1 every frame, 0 none). All are off again after a restart.

**The call tree:** `vr_profile 1` (in the console) times each part of every frame, on the CPU and on the GPU (timestamps,
read a few frames later, on one frame in `vr_profile_gpu`), per eye. Every
`vr_profile_interval` seconds (5; 0: only on demand) and on `vr_profile_dump` it writes the averages and the
worst frame of each part to `quakevr/profile/profile_<map>_<date>_<time>.csv` (one file per map, one block of rows
per interval; the header lines give the map, the eye resolution, the graphics preset and the graphics settings)
and prints a one-line summary with the costliest parts. `vr_profile_dump` also prints the whole tree.
`vr_profile 2` also shows the profiler's panel over the wrist gadget. `vr_profile 0` (the default) stops it.

To send a profile: play a while with `vr_profile 1` in the same spot and settings (the start of E1M1, a big
fight, ...), then `vr_profile_dump`, and send the `.csv` (and `qconsole.log` with `-condebug`). Comparing the
presets (`vr_graphics_preset 1` .. `4`, a profile each) shows what each effect costs.

Reading it: `frame` is the engine's frame on the CPU (`xr wait`, the headset's pacing, and `swap` are waiting, not
work: "CPU busy" leaves them out). Its GPU time spans the frame on the GPU's clock, including time the GPU sits idle
while the CPU waits in the runtime (`xr submit`: xrEndFrame paces the frame), so the eyes' own GPU time (the
summary's "eyes") is the real load; `frame period` is the time
between frames. Under `screen/3D`, `eye L` and `eye R` hold each eye's `scene` (`world+brush`, `alias` models,
`particles`, `sky`, `water`, `translucent`, Quake VR's `decals`, `blob shadows` and `vr particles`), `bloom`,
`postprocess`, the `hud panel` and the `mirror` to the window; the shadow maps (`dlight shadows`, `map light
shadows`) are drawn once, in the left eye's `setup view`. `self` columns leave out the parts inside a part.

**Shadow maps, layered or a face at a time** (LIGHTING.md, "Layered shadow casters"): `vr_shadow_layered_check 20`
(Debug > Profiling and Memory > Check Layered Shadows) draws the frame's shadow maps both ways 20 times (draw calls,
faces, model draws, CPU and GPU ms each), then reads both atlases back and compares them texel by texel: `0 texels
differ` in both is the pass. `vr_shadow_layered 0` draws a face at a time (the old way). `vr_shadow_layered_check 20
cache` (Debug > Profiling and Memory > Check Shadow Caster Set-up) compares the casters set up again for each light with
the set-up kept for the pass (r_alias.c, R_AliasDepthCacheBegin): the set-ups made and reused, and `0 texels differ`.

**Benchmark scenarios** (above): the kit's `bench.sh` runs a set of fixed scenarios (idle,
teleporters, combat, physics, effects, lights, liquids, custom maps, flat) and compares a baseline with new results;
each run's numbers come from `vr_bench_begin <name> [frames | <seconds>s]` (frame, CPU and GPU percentiles, each GPU
pass, heap events, what there is) into `quakevr/profile/bench/<name>.json`. In the headset: Debug > Profiling and
Memory > *Benchmark Capture (10 s)* (`manual.json`).

**Spatial audio:** Debug > Automation & Self-Tests > *Spatial Audio Benchmark*
(`vr_snd_bench <seconds> [label] [sounds a second] [orbit units/s]`) plays monsters', weapons' and explosions' sounds
round you while the listener circles, then prints each stage of the mix (the voices, the reverb's convolution and
decode, Quake's channels, the limiter, the game-time render...) a frame: median, 95th and 99th percentiles, worst, ms
per second of sound; the simulations' runs; the sounds' memory. Rows also go to `quakevr/sound_tests/bench.csv`.
`vr_snd_test golden` checks a change leaves the mix's sound as it was (archive/ROUND21.md, "Spatial audio: optimised").

**If it gets slower the longer you play:** `vr_memstats` (in the console) prints the GPU's memory (NVIDIA: used by
all programs, and how often the driver had to move things out of it: "evictions"), the game's RAM, its textures and
every live graphics object, and the average frame time since the last `vr_memstats`. Type it at the start, again after
each map load, and send the lines (with `-condebug`, they are in `qconsole.log`): if the game's counts stay the same
while the frame rate drops, the game is not leaking, and the slowdown is in SteamVR / Virtual Desktop (the profile's
`xr submit` and `xr acquire` growing while the eyes do not says the same). To tell for sure once it has slowed
down: quit and restart only Quake VR (same map): if the frame rate is back, it is the game; if it is not until
SteamVR (or Virtual Desktop) is restarted too, it is them. The Memory Log (`vr_memstats_log`, the seconds between
rows, off by default; 60 gives a row a minute) writes `quakevr/profile/memstats_<date>.csv`) also times each frame
whatever `vr_profile` is: our CPU work (`busy_ms`) and the eyes' GPU time (`gpu_eyes_ms`) next to the runtime's waits
(`xr_waitframe_ms`, `xr_submit_ms`, `gpu_submit_ms`) and missed refreshes (`slow_frames`), with counts of what there is
to draw (corpses, thrown weapons, decals, lights, particles). Note the time when it feels slower and send that file. Its
GPU columns (clocks, slowdowns, each program's use of the GPU: `gpu_*`, `gpu3d_*`, `gpu_programs`) come from a sampling
thread that runs only while profiling (`vr_profile`, the Profiler Panel or its CSV Capture) or with
`vr_memstats_log_gpu 1` (Debug > Profiling and Memory > Memory Log: GPU); otherwise they are empty. With `developer 1`
the console says when that thread starts and stops (`gpustats: sampling thread started`).


## Optional Tracy captures

Use `run.sh --exclusive <agent> -Tracy ...` after `Misc/quakevr/build_tracy.ps1`; keep `vr_profile 0` and collect
the existing benchmark JSON alongside `.tracy`. Normal Release and Release-Tracy have separate binaries and
intermediates. Compare normal, profiling with no viewer, coarse capture, and requested QC/memory/GPU detail;
warm up after connection before recording. Optional callstacks/system tracing add separate overhead and are off
in the default measurements. Do not interpret explicit wait-zone time as OS scheduler/context-switch data.
See [TRACY.md](TRACY.md) for supported events, allocation baseline/reconnect semantics, precise resource estimates
and the retained optimized overhead measurements. The shared benchmark setting catalogue also records PBR controls.

The `profile` group (2026-10-16 profiling run, archive/ROUND22.md "Tracy profiling run"): `play_gore_fight` (the super
nailgun held on 16+ grunts: wounds, blood, dents, gibs, corpses), `play_calibration_turn` (vrcalibration),
`play_ad_tfuma_fight` (native AD, the whole map awake) and `load_ad_tfuma` (AD cold and warm loads). Not in `core` or
`play`: old baselines compare as before.
