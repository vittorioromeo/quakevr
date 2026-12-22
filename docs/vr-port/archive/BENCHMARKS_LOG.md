# BENCHMARKS: the log (archived 2026-12-22)

The dated benchmark and profiling runs of 2026-10-06 to 2026-12-03, verbatim: set-ups, tables, what was fixed and what was proposed. Their numbers are of old builds.
The live document is [BENCHMARKS.md](../BENCHMARKS.md).

### Validation (2026-10-06)

`bench.sh benchprep --validate --scenarios all` (fast, hidden, shared, 512-pixel eyes, 30 frames of warm-up, 120
measured, two runs each): all 44 scenarios load, set up the same counts in both runs and write their JSON; the contact
sheet (`sheet.png`) shows each one's view as intended (the combat views are tinted red: the god-mode player is being
hit). No numbers from it are benchmarks (other agents' games ran at the same time). A paced run
(`--scenarios idle_e1m1 --frames 90 --shared --settings <cfg>`) checked the real-time path: frames at 11.11 ms
(`host_maxfps 90`), the settings profile applied before the suite's own pins.

The gore and loading scenarios (`bench.sh benchadd --validate --scenarios loading,gore`, the same way): all 18 load,
set up the same counts, marks and loads in both runs (`validate`: 0 failing; `timedemo_demo1_flat` records its demo's
map load too). Not benchmarks either, but what stood out (a shared machine; medians of 2): `gore_gib_limbs2_24`'s blow
frame 144 ms against 52 (`vr_gib_limbs 1`) and 23 (Quake's gibs); `gore_first_cuts` one 1 s cut (`cut2_hknight`, one
run of two); `load_warden`'s loads 3.0-3.6 s, 1.5-2.9 s of it waiting for the hulls' build on the pool (`work`: "hull:
the map's brushes and compiled hulls"), the warm load no faster; `load_e1m1_qrp`'s warm load (2.4 s) about as slow as
the cold (2.7 s), its BSP stage slower (1.7 s against 0.9: the world's replacement textures and their material maps
decoded again); `load_hip1m1`'s campaign switch (`command` 343 ms) and Quake's alias models loaded again after it (QuakeC
spawn 1.0-1.6 s).


### Profiling run (2026-10-08)

The overnight profiling run (agent `perf`): 24 scenarios (`core`, `teleporter_loop_r0..r3`, `ai_crowd_64` and its
Quake-AI control, three tours, `torches_32`, `explosions_storm`, `idle_e1m1_flat`), the author's settings of 2026-10-06
(`--settings his_cfg_20261006_1237.cfg`), paced at 90 Hz, exclusive, 900 frames. Before: `kit/benchresults/perf_base`
(3 repeats, medians); after: `perf_final` (one run each, the final build). The controlled measure of each fix is its
A/B (`perf_ab1_A` / `perf_ab1_B`: the two builds back to back, 3 repeats, 600 frames; in the commits). ms a frame;
"n/a": the GPU timers of a frame with gates within gates read 0 before the profiler's fix (commit "Profiler: the
always-on GPU phases read inside teleporter views").

| scenario | CPU avg before | after | CPU p99 before | after | GPU 3D before | after | frame p99 before | after |
|---|---|---|---|---|---|---|---|---|
| `combined` | 5.13 | 5.14 | 11.78 | 10.40 | 7.42 | 7.39 | 11.82 | 11.18 |
| `teleporter_loop_r2` | 3.46 | **2.04** | 4.25 | 2.68 | n/a | 3.74 | 11.15 | 11.20 |
| `teleporter_loop_r3` | 3.46 | **2.04** | 4.24 | 2.63 | n/a | 3.74 | 11.16 | 11.18 |
| `teleporter_loop_r1` | 2.89 | **1.77** | 3.63 | 2.26 | n/a | 3.29 | 11.15 | 11.17 |
| `ai_crowd_64` | 2.57 | 2.57 | 4.49 | 4.96 | 1.09 | 1.21 | 11.17 | 11.17 |
| `combat_48` | 2.52 | **2.02** | 4.66 | 3.53 | 3.54 | 3.40 | 11.17 | 11.16 |
| `load_e1m1` | 2.50 | 2.47 | 25.16 | 26.91 | 1.24 | 1.23 | 25.16 | 26.91 |
| `props_500_active` | 2.47 | 2.45 | 4.50 | 4.50 | 1.28 | 1.28 | 11.15 | 11.15 |
| `explosions_storm` | 2.05 | **1.70** | 2.44 | 2.11 | 2.12 | 2.12 | 11.17 | 11.20 |
| `gore_slash_32` | 2.01 | 2.03 | 4.75 | 4.90 | 2.49 | 2.46 | 11.15 | 11.15 |
| `tour_warden` | 1.90 | 1.91 | 3.48 | 3.42 | 1.71 | 1.71 | 11.17 | 11.20 |
| `ai_crowd_64_quakeai` | 1.76 | 1.79 | 4.57 | 3.49 | 0.92 | 0.96 | 11.16 | 11.19 |
| `teleporter_loop_r0` | 1.70 | **1.18** | 2.07 | 1.60 | 2.08 | 2.07 | 11.18 | 11.19 |
| `ragdolls_32_active` | 1.69 | 1.72 | 3.76 | 3.70 | 2.25 | 2.22 | 11.16 | 11.25 |
| `teleporter_start` | 1.68 | **1.18** | 2.06 | 1.56 | 2.31 | 2.32 | 11.18 | 11.24 |
| `tour_apsp3` | 1.62 | 1.66 | 2.40 | 2.46 | 1.10 | 1.10 | 11.19 | 11.18 |
| `tour_ad_grendel` | 1.26 | 1.25 | 1.99 | 2.01 | 1.24 | 1.24 | 11.20 | 11.22 |
| `particles_dense` | 1.15 | 1.18 | 1.62 | 1.61 | 5.72 | 5.71 | 11.19 | 11.19 |
| `lights_32` | 1.07 | 1.07 | 1.45 | 1.43 | 1.76 | 1.76 | 11.20 | 11.16 |
| `torches_32` | 0.98 | 1.01 | 1.34 | 1.50 | 1.29 | 1.29 | 11.16 | 11.18 |
| `decals_1024_stream` | 0.88 | 0.88 | 1.25 | 1.29 | 1.33 | 1.32 | 11.19 | 11.19 |
| `idle_range` | 0.83 | 0.83 | 1.18 | 1.17 | 0.97 | 0.97 | 11.16 | 11.17 |
| `idle_e1m1` | 0.66 | 0.64 | 1.12 | 1.00 | 1.22 | 1.22 | 11.24 | 11.20 |
| `idle_e1m1_flat` | 0.55 | 0.57 | 0.82 | 0.87 | 0.24 | 0.24 | 11.22 | 11.22 |

- **Every scenario holds 90 Hz** (frame p99 at the cap; the GPU's heaviest, `combined`, 7.4 ms of 11.1).
- **Fixed**: the teleporter view array's framebuffer validated for every view (`teleporter_*` CPU -30 to -41% in the
  A/B, any gate in view); `worldtrace::world`'s metadata lookup before its box test and the debris' doubled centre
  sweep (`explosions_storm` -19%, `combat_48` -16%, `ai_crowd_64` -15% in the A/B: one run of the crowd's fight
  varies more than that, see its row).
- **Heaviest CPU** (VTune, fast and window-only, `Misc/quakevr/bench/qvrprof.sh`): main thread mostly the GPU wait
  (`GL_AcquireFrameResources`, the GPU the limit when unpaced); then in `combined` the shadow maps' layered draw
  (0.6 ms), particle lighting (`lightParticles`, 0.4 ms), alias models, the props' touch links (SV_AreaEdicts 0.2 ms);
  in fights the debris' traces (before the fix), the decal grid's rebuild (`decals::buildWorld`, 0.2 ms), particles.
- **GPU** (Nsight Systems on `combined`, OpenGL trace): glDrawArrays (particles, full-screen passes) 62% of the busy
  time, the world's glMultiDrawElementsIndirect 34%.
- Trade-offs and leads: [PERF_DECISIONS.md](../PERF_DECISIONS.md) (the recursion default among them).

#### Follow-up: the leads with no trade-off (2026-10-08, later)

The same set-up (his settings of 2026-10-06, paced 90 Hz, exclusive), 3 x 600 frames each, medians: before, the
profiling run's build (2102a6da, `kit/benchresults/perf2_final_A`); after, this follow-up's commits
(`perf2_final_B`; `combined`, `explosions_storm` and `particles_dense` from `perf2_ab_light_B5`, the last commit's
build). ms a frame.

| scenario | CPU avg before | after | CPU p50 before | after | CPU p99 before | after | vr particles before | after | view entities before | after |
|---|---|---|---|---|---|---|---|---|---|---|
| `combined` | 4.70 | **4.38** | 4.85 | **4.49** | 6.76 | 7.36 | 0.79 | **0.50** | 0.15 | 0.15 |
| `explosions_storm` | 1.66 | **1.51** | 1.71 | **1.56** | 2.14 | 2.11 | 0.32 | 0.33 | 0.46 | **0.33** |
| `combat_48` | 1.94 | 1.75 | 1.77 | 1.51 | 3.84 | 4.00 | 0.23 | 0.27 | 0.36 | **0.23** |
| `ai_crowd_64` | 2.14 | 1.92 | 1.98 | 2.07 | 4.52 | 4.19 | 0.37 | 0.38 | 0.47 | **0.32** |
| `particles_dense` | 1.12 | 1.13 | 1.16 | 1.15 | 1.60 | 1.61 | 0.29 | 0.30 | 0.12 | 0.12 |
| `decals_1024_stream` | 0.89 | 0.87 | 0.94 | 0.91 | 1.33 | 1.32 | 0.04 | 0.04 | 0.12 | 0.12 |
| `teleporter_loop_r2` | 2.03 | 2.02 | 2.05 | 2.06 | 2.60 | 2.55 | 0.08 | 0.08 | 0.12 | 0.12 |
| `idle_e1m1` | 0.66 | 0.64 | 0.70 | 0.68 | 1.18 | 1.15 | 0.01 | 0.01 | 0.12 | 0.12 |

- **Particle lighting** on the game's threads (the lightmap reads still in order on the main thread; the dynamic
  lights after them in a parallelFor when the last frame's work is large): `combined` vr particles -0.29 ms. Smaller
  loads stay in one pass (`particles_dense` +0.01 ms, within noise to slight).
- **Decal grid**: each mark keeps its buckets (only new marks hashed), the counts and fill in the grid's headers.
  `decals::buildWorld` alone (300 builds): 949 small marks 0.114 -> 0.067 ms, 1024 large 0.258 -> 0.140 ms a build;
  the grid word for word the same (`decal_grid_test`: 766 exact comparisons; in game, 3090 builds
  compared). The bench's phases do not show it (it is in the eye's view set-up).
- **worldtrace::world** (debris, shells, ropes): the brush entities listed once a message instead of every entity
  looped for each line, and their submodel test by name: view entities -0.12 ms in `explosions_storm`, -0.13 to
  -0.15 in the fights (2.05 million lines traced both ways: the same).
- **Framebuffer binds**: 88 a frame in `combined`, 12 of them redundant (8: each shadowed light's atlas bind); 72
  redundant binds more a frame cost nothing measurable (shadow maps 0.900 -> 0.896 ms): no change.
- The fights (`combat_48`, `ai_crowd_64`) go differently run to run (3000-8700 particles): their CPU rows are not a
  measure; the phase rows are. `combined`'s p99 moves 1-4 ms between runs.

#### Second follow-up: shadow casters, touch links, boards, gate exits (2026-10-08, later)

The same set-up (his settings of 2026-10-06, paced 90 Hz, exclusive), 3 x 600 frames each, medians: before, b74f13a4
(`kit/benchresults/perf3_final_A`); after, this follow-up's commits (`perf3_final_B4`). ms a frame. Each commit's own
A/B is in its message (`perf3_cast_*`, `perf3_touch_*`, `perf3_text_*`, `perf3_exit_*`).

| scenario | CPU avg before | after | CPU p50 before | after | CPU p99 before | after | shadow maps before | after | SV_Physics before | after | screen before | after |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `combined` | 4.28 | **3.98** | 4.41 | **4.18** | 7.09 | 5.65 | 0.877 | **0.689** | 1.598 | **1.550** | 2.52 | **2.16** |
| `teleporter_loop_r2` | 2.03 | **1.55** | 2.04 | **1.57** | 2.68 | 2.21 | 0.266 | 0.260 | 0.182 | 0.172 | 1.67 | **1.21** |
| `teleporter_loop_r0` | 1.19 | **0.93** | 1.21 | **0.95** | 1.79 | 1.42 | 0.147 | 0.141 | 0.181 | 0.171 | 0.85 | **0.59** |
| `teleporter_start` | 1.17 | 1.14 | 1.19 | 1.16 | 1.75 | 1.64 | 0.222 | 0.222 | 0.160 | 0.151 | 0.84 | 0.82 |
| `props_500_active` | 2.46 | **2.37** | 2.49 | 2.42 | 4.53 | 4.36 | 0.053 | 0.054 | 1.123 | **1.071** | 1.06 | 1.03 |
| `combat_48` | 1.47 | 1.50 | 1.42 | 1.44 | 2.86 | 2.78 | 0.094 | 0.091 | 0.363 | 0.352 | 0.94 | 0.97 |
| `idle_e1m1` | 0.65 | 0.64 | 0.69 | 0.67 | 1.18 | 1.20 | 0.038 | 0.034 | 0.173 | 0.172 | 0.34 | 0.32 |

- **Shadow casters** set up once a pass over the lights (r_alias.c's depth draws: lerp, matrices, zero blend kept by
  entity for the pass): `combined` 3228 -> 406 set-ups a pass, shadow maps 0.88 -> 0.69 ms;
  `vr_shadow_layered_check 20 cache`: both atlases 0 texels differ.
- **Touch links**: the area nodes' edicts also in arrays, walked by `SV_AreaEdictsUnordered` (VR_TouchLinks sorts
  them into edict order as before): SV_Physics -0.05 ms in `combined` and `props_500_active`; both walks compared on
  393,216 calls: the same edicts.
- **CRT world text boards** laid out only in the views whose frustum they reach (each eye and each gate view laid out
  every board of the map): vrteleporters' loop -0.26 ms (r0) and -0.33 ms (r2, in its own A/B); screenshots equal.
- **Gate exits** (`reverseSide`) kept with the gates when they are built: 23,000 made a frame in the loop at recursion
  2; alias -0.09 ms there; 20.9 million kept exits compared with ones made in full: equal.
- `combat_48`'s +0.03 ms is the fight's run-to-run spread (its phases: shadow maps and SV_Physics down).
- Left (PERF_DECISIONS.md, "Still open"): a compact copy of the touch walk's boxes (not exact: QC writes abs boxes
  without a relink), the static dynamic lights' world casters (`collectWorld`, ~0.12 ms in `combined`).

### Dawn of the Machine (MG3 M3-28, 2026-10-08)

MG3.md M3-28: the three heaviest Dawn of the Machine maps (BSP 12.8, 14.8 and 35.1 MB) with their full monster
counts (skill 2, the deferred monsters brought in: map1 93 + 14 = 107, map2 120 + 98 = 218, secret2 102 + 64 = 166;
1070-1800 entities) and the ragdoll cap, group `mg3` (scenarios above; test aid `vr_test_monsters`, Debug > Tests >
Whole-Map Monsters). The author's settings of 2026-10-06, paced 90 Hz, mock eyes 2048, exclusive, 3 x 900 frames,
medians (`kit/benchresults/m328_base`, before this pass's fixes). ms a frame.

| scenario | frame p50 | frame p99 | frame max | CPU avg | CPU p99 | GPU 3D | edicts | awake bodies |
|---|---|---|---|---|---|---|---|---|
| `tour_mg3_map1` | 11.11 | 11.24 | 15.40 | 1.18 | 1.90 | 1.28 | 535 | |
| `tour_mg3_map2` | 11.11 | 11.25 | 11.76 | 1.58 | 2.42 | 1.15 | 1071 | 74 |
| `tour_mg3_secret2` | 11.11 | 11.21 | 16.63 | 2.08 | 3.01 | 1.59 | 1497 | 96 |
| `mg3_map1_awake` | 11.11 | 11.20 | 12.05 | 1.34 | 2.67 | 1.55 | 535 | |
| `mg3_map2_awake` | 11.11 | 11.22 | 11.77 | 1.99 | 3.97 | 1.16 | 1142 | 280 |
| `mg3_secret2_awake` | 11.11 | 11.27 | 64.16 | 4.14 | 9.80 | 1.36 | 1828 | 434 |
| `mg3_map1_kill` | 11.11 | 11.21 | 13.39 | 1.80 | 4.58 | 1.59 | | |
| `mg3_map2_kill` | 11.11 | 11.21 | 35.46 | 3.28 | 9.99 | 1.37 | | |
| `mg3_map2_kill_r32` | 11.11 | 11.50 | 33.23 | 3.52 | 10.65 | 1.21 | | |
| `mg3_secret2_kill` | 11.11 | 12.34 | 36.21 | 4.95 | 12.22 | 1.59 | | |

- **Every MG3 scenario holds 90 Hz at the median**; the worst steady load is secret2's whole count awake (CPU 4.1 ms
  of 11.1, p99 9.8: its 166 monsters, 430-540 awake Box3D bodies, many of them floating). One of its three runs had 4
  frames over 33 ms (the fight goes differently each run: QuakeC's `random()` shares the CRT's `rand()` with the
  client, so no two fights are the same, see `vr_bench_statehash`).
- **Kill-all frames** (`blow`): 31-36 ms for 160-218 deaths in one frame, about **0.15-0.2 ms a death** (its corpse or
  ragdoll, limbs and gibs, the gun dropped, the caps' walks of every entity); the frames after (`after`) 11-25 ms
  while the bodies fall. A real fight's worst (a rocket into a group: 5-10 deaths) is 1-2 ms.
- **Ragdoll cap**: 32 instead of the shipped 8 (`mg3_map2_kill_r32`): CPU +0.24 ms avg, the `after` part's worst 24.5
  against 14.3 ms. The shipped 8 stays (PERF_DECISIONS.md, 8).
- **Where the time goes** (VTune, secret2's fight, fast and window-only, `qvrprof.sh`): the server 2.5 ms a frame of
  3.7: Box3D's frame end 1.0 (the water test 0.26, the step 0.29, the props' relink 0.25), QuakeC 0.86 (builtins:
  `findflags` 0.19 ms: the stealth AI's look about for bodies and torches, two walks of every entity per monster; the
  force grab's `findportalcone` 0.14; `MG_WorldFrame`'s walk), the movers' `SV_PushMove` 0.21, monster movement 0.5.
  The kill frame (temporary builtin timers): `VR_Limb_MakeRoom` 2.7 ms, small gibs 2.1, `WeaponInst_Find` 1.4,
  `VR_EnemyWeapons_MakeRoom` 0.5.

Fixed (identical output; each commit's message has its check): the MG campaigns' frame ticks skip the unregistered
entities in the engine (`MG_WorldFrame`, findflags); a body's water tests walk the hull from its column's node (2.7
million columns compared with the old walk: equal); `SV_PushMove` tests an entity's box before its VR checks (26.8
million decisions compared: equal); the limb and dropped-gun caps count and find the oldest in one walk. The A/B
(`m328ab_A` / `m328ab_B`: the two builds' binaries alternated run by run, 3 x 600 frames each, medians; **taken while
other workers built and ran on the machine**, so the paired medians, not the absolute values, are the measure):

| scenario | CPU avg A | B | CPU p99 A | B | SV_Physics A | B | kill `after` max A | B |
|---|---|---|---|---|---|---|---|---|
| `mg3_secret2_awake` | 3.82 | **3.60** | 7.97 | 7.54 | 2.53 | **2.34** | | |
| `tour_mg3_secret2` | 1.90 | 1.86 | 3.28 | 2.89 | 0.95 | **0.87** | | |
| `mg3_map2_awake` | 1.84 | **1.70** | 3.42 | 3.22 | 0.97 | **0.89** | | |
| `mg3_map2_kill` | 3.35 | 3.21 | 9.47 | 9.59 | 1.98 | **1.85** | 15.8 | 11.5 |

Left (PERF_DECISIONS.md, "Dawn of the Machine"): the per-monster entity walks of the stealth AI and the enemy shove,
the force grab's search, the kill frame's spawns. Not covered: map loads (secret2's 35 MB BSP: `load_*` has no MG3
scenario), skills 0, 1 and 3, co-op.

### Half-resolution retro particles (PERF_DECISIONS.md item 5, 2026-10-08)

The author's call: retro particles at half resolution if the change is not very noticeable. Done: the half-size
particles are blended in by depth (`vr_particle_halfres_upsample 1`, new, on: a bilateral blend, each pixel the
half-size texels at its own distance, the scene's full-size depth read), retro frames composited in reverse order
(`vr_particle_saturate`, the densest) keep full resolution, and `vr_particle_halfres_force` (tests, Debug > Particles'
Fill) draws every frame at half size for same-frame comparisons. **`vr_particle_retro_halfres` stays 0**: the change
is visible and the GPU win small.

Images (his settings of 2026-10-06, frozen frame, `vr_eyeshot 1` left eye 1536 square; `vr_particle_freeze 1` and
`pause`, the half path forced; mean and max abs difference against full resolution in 0-255, share of pixels off by
more than 8 and 32 levels; noise: the same frame shot twice at full resolution):

| scenario | noise mean | half mean | max | > 8 | > 32 | before (filtered blend) > 8 | > 32 |
|---|---|---|---|---|---|---|---|
| `combined` | 0.07 | 0.85 | 147 | 0.48% | 0.03% | 0.50% | 0.03% |
| `particles_dense` | 0.01 | 0.70 | 149 | 0.24% | 0.01% | 0.24% | 0.01% |
| `explosions_storm` | 0.02 | 2.31 | 184 | **7.0%** | 0.63% | 7.0% | 0.61% |

The same without foveation, bloom and dither (the half path's own change): `combined` 1.20 mean, 1.05% over 8;
`particles_dense` 1.06, 0.59%; `explosions_storm` 3.79, **12.1%** over 8, 1.16% over 32. In the fire and debris of
`explosions_storm` the retro blocks of the chunks and the square sparks go soft (scratch images `cmp_*.png` of agent
`perf`: full, half, difference x4). The depth-aware blend against the filtered one: the same away from edges; at
depth edges (2-4% of the pixels) no fire bled onto a crate's edge in front of it (`cmp_halo.png`), though against the
full-resolution image the edge pixels' error is about the same (full resolution has its own dark rim there). A
16-pixel split (small particles at full size over the large) is worse: 0.48% of `combined` off by more than 32 (drawn
out of order).

GPU (paced, exclusive, `--settings` his cfg + the variant, 600 frames; **the machine shared with the author's game in
the headset and other workers**: rounds 2-3 doubled to tripled, so the quiet first round is the measure; ms a frame,
"vr particles" GPU / GPU 3D; B-D measured before the reverse-order frames were kept at full resolution, which only
changes those frames):

| scenario | full (A) | half, depth-aware (B) | half, filtered (C) | half, 16 px split (D) |
|---|---|---|---|---|
| `combined` | 4.13 / 7.20 | 4.12 / 7.13 | 4.42 / 7.48 | 5.22 / 8.89 |
| `particles_dense` | 4.50 / 5.46 | 4.38 / 5.33 | 4.37 / 5.31 | 4.92 / 5.91 |
| `explosions_storm` | 1.08 / 2.10 | **0.58 / 1.59** | 0.57 / 1.57 | |

`vr_profile` over the last 5 s of `particles_dense` (the densest, unpaced): particles 8.2 ms GPU at full resolution
(reverse order, the hidden ones skipped) against **25.5 ms at half size** (all of them drawn: the half pass cannot
skip): hence retro frames composited in reverse order stay at full resolution (after: 10.1-10.5 against 9.3-10.2 ms,
two interleaved pairs on the busy machine). The half programs compile at their first use (a 56 ms frame, as before).

### The decal grid once a frame (PERF_DECISIONS.md item 6, 2026-10-08)

The world's decal grid is made in a frame's first view only; marks made during the frame show in both eyes from the
next. Grid builds in the 620 frames after the warm-up (`vr_profile` probes, his settings, unpaced, exclusive; the
fights are not identical run to run): `ai_crowd_64` 498 -> 456 (-8%), `gore_slash_32` 168 -> 148 (-12%),
`decals_1024_stream` 150 -> 150 (a shot between frames). A build is 0.03-0.14 ms (1024 large marks: 0.14), so the
saving is at most a few hundredths of a millisecond a frame in fights; the point is the eyes agreeing
(`vr_decal_eyes_test 90`: 0 of 90 frames different). `decal_grid_test`: 766 exact comparisons, pass.

### Gameplay profiling pass (2026-10-10)

The author's request: profile the gameplay itself (no loading), in realistic scenarios, and optimize with few
drawbacks. The `play` group (above) and `mg3_map1_awake` (a big expansion fight: MG3's map1, its whole count awake),
his settings of 2026-10-10 (his `quakevr/ironwail.cfg`: shadow atlas 8192, `vr_shadow_dlights 8`,
`vr_shadow_maplights 4`, `vid_fsaa 0`), paced at 90 Hz, exclusive, eyes 2048, 900 frames, medians of 3. ms; CPU =
`cpu_busy_ms`, GPU = `gpu_3d_ms`. Before: `kit/benchresults/playprof_base` (`play_e1m1_lights`: the final build with
`vr_gun_pieces_cache 0`, `playprof_lights_nocache`: the scenario's monsters were changed after the first baseline);
after: `playprof_gun` (the guns' pieces read from the disk, as from a player's second session on).

| scenario | CPU p50 before | after | CPU p99 before | after | worst frame before | after | GPU 3D avg before | after | GPU 3D p99 before | after |
|---|---|---|---|---|---|---|---|---|---|---|
| `play_e1m1_fight` | 1.82 | 1.83 | 3.21 | 2.79 | 38.5 | **11.9** | 2.76 | 2.70 | 3.69 | 3.53 |
| `play_e1m1_lights` | 2.33 | 2.35 | 5.07 | 5.20 | 51.2 | **16.4** | 4.40 | 4.32 | 7.82 | 7.75 |
| `play_vrstart_walk` | 1.96 | 1.95 | 2.50 | 2.41 | 11.4 | 11.5 | 2.27 | 2.25 | 2.87 | 2.89 |
| `play_teleporters_turn` | 2.09 | 2.14 | 3.08 | 2.98 | 11.5 | 11.3 | 3.09 | 2.97 | 4.92 | 4.76 |
| `play_props_fire` | 2.22 | 2.22 | 2.85 | 2.86 | 11.4 | 11.4 | 2.90 | 2.89 | 3.57 | 3.28 |
| `mg3_map1_awake` | 1.61 | 1.63 | 2.82 | 2.85 | 11.3 | 11.4 | 2.17 | 2.09 | 2.46 | 2.46 |

- **Every scenario holds 90 Hz** on this machine at 2048; the steady CPU frame is 1.6-2.6 ms, spread thin (VTune on
  `play_e1m1_lights`, the window alone: no game function over 0.1 ms a frame; the main thread mostly waits for the
  GPU when unpaced).
- **The hitches were the guns' convex pieces** (vr_convex.cpp, cut on the main thread the first time a gun is made as
  a body in a session): the first grunt's gun dropped 35 ms, a shotgun 24, the nailguns 30-42, the knight's sword 19,
  the ogre's chainsaw 84 (`box3d sync` in the hitch log). Fixed: kept on disk (`vr_gun_pieces_cache`, cache/gunpieces;
  archive/ROUND21.md "Gun shapes on disk"). `gore_first_cuts` (first limb cut of each kind; most drop a gun): enforcer 51.9 ->
  11.3 ms, death knight 22.6 -> 11.2, the rest at or under 12.9 from the second session. The first session after an
  install still cuts the monsters' guns (the preparation run cuts only those its three maps make: PERF_DECISIONS.md
  item 13).
- `play_e1m1_lights`' remaining worst frame (16.4 ms, once): the first big explosion grows Ironwail's per-frame upload
  buffer (1 MB to 5 MB: `particle verts` 3.8 ms, `decal buffers upload` 2.3 ms on fresh pages; PERF_DECISIONS.md item 14).
- **GPU at his eyes** (`--eye 2782`, about his 2688 x 2880, one run): `play_e1m1_fight` 4.26 ms (p99 5.83),
  `play_teleporters_turn` 4.68 (7.31), `play_e1m1_lights` 7.54 (p99 12.48: frames over the 11.1 ms budget in the
  rocket fight). Its world pass is 4.75 ms of it; at 2048, 1.34 of its 2.67 ms are the ~900 marks on the world
  (`vr_decals 0`: 1.33 ms), the flashlight's shadow and the dynamic lights' about nothing (PERF_DECISIONS.md item 15).
- Measured and left (each under 0.1 ms a frame): the throw estimate sent with every move (`throwing::localFit`, a
  binary search per Gauss point: 0.1 ms a frame for both hands), the wounds' and bodies' water tests
  (`Mod_PointInLeaf`, `SV_HullPointContents`: 0.07), the shadowed torches' world casters in the hub (0.2 ms in
  `play_vrstart_walk`: the declined dlight caster cache).

### Overnight profiling round (2026-10-25)

Worktree `fastship`, branch `agent/perfround` (archive/ROUND22.md, "Overnight profiling and optimization round"). New group
`r25` (the table above: armed humanoids, AD's monsters in a crowd, fuel tanks' fields, hostile tours of AD, mission
pack and id maps, AD's biggest loads, a save and two loads); the vrtesthall ones are vr_scenario scenes
(`quakevr/scenarios/bench_*.txt`, a scenario's `scene=`).

Rerun: `bash kit/bench.sh <agent> --scenarios r25,<others> --reps 3 --settings <his ironwail.cfg> --label <name>`,
then `bench.sh compare`. Tracy captures of the measured window alone: the kit's `tracy-capture` started when the
scenario's console prints a marker put before `vr_bench_begin` (the client is on demand); `tracy-csvexport` (and `-e`
for self times, `-g` for GPU zones). The round's scripts: `qvr-kit/scratch/perfround/` (copied from the worktree's
scratch: `pf_tracy.sh`, `pf_zones.py`, `pf_var.sh`, `pf_ab.sh`, `pf_hitch.sh`, `pf_hitches.py`).

Group `armed` (2026-11-02, [archive/PERF_1102.md](PERF_1102.md)): armed humanoid crowds with mixed loadouts at 16 and 32
(`armed_mix16`, `armed_mix32`: the cost of each extra one), the same 32 places armed or plain (`crowd32_armed`,
`crowd32_plain`: the premium over a plain monster), `armed_mix16_corpses` (8 bodies lying about) and `arena_wave6`
(the Survival Arena mid-wave, `vr_arena_goto 6`).

**Baseline** (`kit/benchresults/pf_base`: build fad928b7d, his settings of 2026-10-25, paced 90 Hz, eyes 2048,
exclusive, 3 x 900 frames, medians; ms; CPU = `cpu_busy_ms`, GPU = `gpu_3d_ms`). Every gameplay scenario holds 90 Hz
at the median; the worst steady CPU is `combined` (6.1 ms) and AD's 813-monster ad_tears (3.7).

| scenario | frame p99 | frame max | CPU avg | CPU p99 | GPU 3D avg | frames > 2x median |
|---|---|---|---|---|---|---|
| ai_crowd_64 | 11.17 | 24.4 | 2.96 | 5.18 | 1.07 | 0 |
| armed_16 | 11.27 | 76.4 | 2.94 | 5.77 | 3.31 | 2 |
| armed_16_melee | 11.19 | 12.5 | 2.15 | 3.15 | 2.24 | 0 |
| combat_48 | 18.23 | 173.8 | 3.47 | 10.50 | 4.04 | 7 |
| combined | 11.15 | 17.9 | 6.13 | 7.93 | 5.79 | 0 |
| crowd_ad_40 | 11.22 | 174.6 | 3.35 | 6.35 | 3.53 | 6 |
| explosions_storm | 11.20 | 19.1 | 1.86 | 2.51 | 1.37 | 0 |
| fight_ad_crucial | 11.20 | 22.0 | 2.05 | 3.56 | 2.05 | 0 |
| fight_ad_sepulcher | 11.26 | 39.9 | 2.69 | 3.99 | 1.80 | 0 |
| fight_ad_tears | 12.08 | 187.5 | 3.71 | 6.13 | 1.93 | 2 |
| fight_e4m7 | 11.21 | 26.2 | 1.85 | 4.46 | 1.48 | 0 |
| fight_hip2m5 | 11.13 | 13.3 | 1.39 | 2.95 | 1.35 | 0 |
| fight_r2m7 | 11.20 | 17.8 | 1.38 | 2.30 | 1.69 | 0 |
| gore_blast_crowd_32 | 11.20 | 20.0 | 3.05 | 6.34 | 2.63 | 0 |
| gore_dismember_16 | 11.25 | 84.5 | 2.62 | 5.41 | 2.66 | 1 |
| idle_e1m1 | 11.49 | 95.7 | 0.99 | 1.88 | 1.29 | 0 |
| lights_32 | 11.14 | 12.5 | 1.35 | 1.94 | 1.84 | 0 |
| load_ad_sepulcher | 47.14 | 1766.8 | 10.85 | 47.04 | 2.30 | 10 |
| load_ad_tears | 70.24 | 2347.1 | 13.08 | 69.63 | 2.69 | 5 |
| load_ad_tfuma | 46.94 | 1305.8 | 8.47 | 46.85 | 2.18 | 9 |
| load_e1m1 | 19.70 | 736.3 | 2.62 | 19.46 | 1.38 | 19 |
| particles_dense | 11.20 | 13.3 | 2.63 | 3.40 | 3.08 | 0 |
| play_ad_tfuma_fight | 11.22 | 12.1 | 3.60 | 6.71 | 2.11 | 0 |
| play_e1m1_lights | 11.17 | 16.8 | 2.15 | 5.08 | 3.06 | 0 |
| play_gore_fight | 11.20 | 11.9 | 2.28 | 3.75 | 3.00 | 0 |
| play_props_fire | 11.18 | 15.8 | 1.77 | 2.70 | 2.00 | 0 |
| props_500_active | 11.18 | 11.6 | 3.52 | 6.48 | 1.94 | 0 |
| ragdolls_32_active | 11.15 | 18.8 | 2.94 | 5.62 | 3.01 | 0 |
| saveload_e1m1 | 13.83 | 220.8 | 1.83 | 13.80 | 1.75 | 6 |
| tanks_fields | 11.22 | 90.9 | 2.52 | 4.72 | 2.14 | 0 |

Map loads (ms, total from the command to the first frame; cold / warm): ad_sepulcher 1952 / 904, ad_tears 2481,
ad_tfuma 1411 / 470, e1m1 827 / 165; the save's frame 9 ms, a saved game's load 119-128 ms.

**Where the time goes** (Tracy, Release-Tracy, the window alone, QC function zones on; ms a frame of self time):
the steady frame has no single hot spot. Heavy scenes: `combined` alias submission 1.26 (1600 model set-ups and 4700
shadow-caster draws a frame), shadow alias layered draw 0.72, alias flush 0.55, Box3D's before-step 0.49 and publish
0.40, particle verts 0.43; AD's big maps: Box3D's entity sync 0.19-0.34 (3600-4100 edicts), Toss's rigid bodies
0.18-0.29 (390-430 items a frame), the edicts' loop 0.17-0.27, the calibration room's button screens' walk of every
edict 0.18 (fixed), the hand grenade catch's findradius 0.10 (fixed), the devstats edict count 0.15 (fixed), the
weapons' records sweep 0.06; armed humanoids (16): their arms' solve in `relink` 0.22, the grunts' QC poses 0.04; GPU
(ad_tears, `vr_tracy_gpu_detail 1`): the world 1.0 ms of 2.0 a frame, the spectator 0.36.

**Hitches** (hitch log, `vr_profile_hitch 2`, frames over two refreshes):
- A session's first map's first frames: `lights` (R_PushDlights: the light clustering's first use) 75-97 ms, the env
  cubes 10-33, the skin masks 13-23, alias 13-16, then the frame setup's QC 31-51: once a session, behind the load.
- ad_tears' swap stalls (20-225 ms, `screen/swap`, the GPU 3 ms): **a harness artifact**, the hidden window with the
  spectator view (`vr_window_view 2`): none with the window visible (`run.sh -Visible`: p99 11.2-11.4 in 2 runs) or
  `vr_window_view 0`; intermittent hidden (1 run of 2 clean). Compare ad_tears by CPU, not frame times.
- AD's loads: the server's first frames (`physics_init` 145-345 ms, warm too): the crates' plan (150 ms in
  ad_sepulcher) and the rocks' (115-140 ms), QC's StartFrame. The crates' part fixed (below); the rest a proposal.
- Single long frames of the fights (combat_48, crowd_ad_40 174 ms, armed_16 76) were not seen again in the hitch-log
  runs: other workers' builds shared the machine (the exclusive lock covers games, not builds).

**Fixed** (each with a Debug > Profiling and Memory toggle where it changes more than a count):
- The calibration room's and hub's button screens (`vr_setup.cpp`) found by a walk of every edict's targetname every
  frame: now a list of the `vr_...` named edicts made every half second (`vr_setup_screens_cache`). Tracy ad_tears
  0.183 -> 0.005 ms a frame; A/B, 3 runs each, CPU busy avg: ad_sepulcher 2.369 -> 2.329, ad_tears 2.540 -> 2.492,
  ad_tfuma 3.368 -> 3.325, e1m1 0.796 -> 0.772. The same screens (shots identical).
- The hand grenade catch (QC `VR_Grenade_CatchCheck`, both hands every frame) skips its findradius (every edict) when
  no grenade's fuse burns (`vr_gren_fuse_last`, raised wherever a fuse is set): ad_tears 0.112 -> 0.000 ms a frame.
- Quake's devstats edict count (a walk of every edict a server frame) only with `devstats` or `developer` on:
  "server" self 0.30 -> 0.00 ms in ad_tears (its frame end now zoned apart: 0.15).
- The crates' placing tests the entities' boxes before its traces (`vr_place_entities_first`; rocks too): the same
  layout hashes on ten maps; the crates' plan ad_sepulcher 150 -> 117 ms, ad_crucial 55 -> 33, ad_tears 84 -> 77.

**After** (`kit/benchresults/pf_after`: this branch after merging next of 2026-10-25, which brought the build-speed
round's header and menu changes and the nail pistol; the same set-up; 3 x 900 frames, medians; ms). **Read the A/B rows
above for the fixes' own share**: these two sets were an hour apart on a machine other workers built on, and the idle
E1M1, which none of the fixes touches, moved as much (CPU 0.99 -> 0.75).

| scenario | CPU avg before | after | CPU p99 before | after | frame p99 before | after |
|---|---|---|---|---|---|---|
| fight_ad_tears | 3.71 | 2.48 | 6.13 | 4.10 | 12.08 | 11.25 |
| fight_ad_sepulcher | 2.69 | 2.30 | 3.99 | 3.60 | 11.26 | 11.27 |
| fight_ad_crucial | 2.05 | 1.72 | 3.56 | 3.00 | 11.20 | 11.23 |
| play_ad_tfuma_fight | 3.60 | 3.29 | 6.71 | 6.19 | 11.22 | 11.24 |
| armed_16 | 2.94 | 2.65 | 5.77 | 5.30 | 11.27 | 11.23 |
| combat_48 | 3.47 | 2.57 | 10.50 | 4.22 | 18.23 | 11.23 |
| idle_e1m1 | 0.99 | 0.75 | 1.88 | 1.42 | 11.49 | 11.28 |

Loads (total ms, before / after): ad_sepulcher cold 1952 / 1802, warm 904 / 841; ad_tears 2481 / 2455; ad_tfuma
cold 1411 / 1420, warm 469 / 467.

**Proposals** (not built): (1) the crates' and rocks' plans kept for the session by map, settings and the entities'
boxes (a restart after death in AD: about 250 ms of its load); (2) the light clustering program and the env cubes
made at the load (the first frame's 75-130 ms); (3) armed humanoids' arm solve skipped for those in no view and casting
no shadow in view (0.2 ms for 16; needs the glitch finder's frames-in-view rule); (4) `findradius` through the area
grid, checked against the walk like `vr_edictindex` (every QC radius search walks every edict: 4000 in AD's maps);
(5) the weapons' records sweep every few frames (0.06 ms in AD's maps; changes when edict slots are reused);
(6) alias submission (1.3 ms in `combined`): more models a draw.

### GPU benchmark: a Quest 3 at Virtual Desktop's Ultra, 120 Hz (2026-10-25)

Worktree `tghost`, branch `agent/gpubench` (archive/ROUND22.md, "GPU benchmark"). How much of the 8.33 ms frame (120 Hz) the
GPU takes as he plays: a Quest 3 through Virtual Desktop (VDXR) at "Ultra", his settings (`vr_dynres 1`, target 0.85,
min 0.6, `vr_render_scale 1`, the spectator camera in the window at scale 1.5 and 60 Hz), on this machine (RTX 4090).

**Rerun:**

```
python Misc/quakevr/bench/gpu_settings.py <his quakevr/ironwail.cfg> <dir>     # -> gpu_fixed.cfg, gpu_dynres.cfg
bash kit/bench.sh <agent> --scenarios gpu --reps 3 --hz 120 --eye 2688x2784 --settings <dir>/gpu_fixed.cfg --label <name>
python Misc/quakevr/bench/qvrbench.py gpu kit/benchresults/<name>                # gpu.md: the tables below
```

(`--settings <dir>/gpu_dynres.cfg` as he plays; `--eye 2048` the square eyes of the earlier rounds.) Build with
`build.sh <agent> --lto`; the runs are paced at 120 Hz in real time and exclusive (bench.sh's default): a GPU timing
needs the real pace, not fast mode.

**The emulation** (the mock backend through the normal VR path: both eyes rendered and "submitted" every frame, the
same passes as with a headset):
- Eye images 2688 x 2784 (`vr_mock_eye_size 2688`, new `vr_mock_eye_height 2784`; `--eye WxH`): Virtual Desktop's
  Ultra per eye as a VD settings guide lists it (Low 1728x1824 ... Ultra 2688x2784, Godlike 3072x3216). Not confirmed
  for the Quest 3 by VD's own documentation (the Quest 3's panel is 2064x2208 an eye): check the VD overlay's
  resolution in the headset. `vr_render_scale 1`: rendered at that size, no resample.
- Refresh 120 Hz: `host_maxfps 120` and the mock's display period (new `vr_mock_refresh 120`, dynamic resolution's
  budget: 0.85 x 8.33 = 7.08 ms of the eyes' GPU; before, the mock gave none and dynres assumed 90 Hz).
- His whole `ironwail.cfg` of 2026-10-25, then `vr_mock_hidden_area 1` (VDXR gives a visibility mask; the mock's is a
  circle, about 17% of the image), his window's 1920x1080 (`vid_unlock; vid_width ...; vid_restart`: the spectator
  camera renders at 1.5 times it, 2880x1620), `vr_dynres 0` (fixed full size, the worst case) or 1.
- The GPU timers (timestamp queries, read back a few frames later, every frame): `gpu_3d_ms` is the whole 3D refresh
  (both eyes, their post-processing and UI, the spectator camera); `gpu_phase_ms` each pass, now with sky, water,
  translucent, lights, heat haze, bloom, postprocess, upscale, spectator, window view... (summed over the views).

**What it does not emulate**: the runtime's own GPU work (VDXR's composition, the colour conversion and the video
encode for the stream, VD's frame pacing and its SSW: on the PC's GPU too, a share of what is left); the Quest 3's
field of view (the mock's is 0.8 rad each way, about 92 x 92 degrees; the Quest 3's eye is wider, asymmetric: more
of the scene in view at the same pixel count); its real visibility mask; `xrWaitFrame`'s pacing (the frame cap
instead). The timestamps are wall time between two GPU points: where the CPU is slow to submit (`combined`'s models)
they include the GPU waiting for it. `cpu_busy_ms` includes the CPU waiting for the GPU's frame resources: at Ultra
`combined`'s CPU busy is 9.0 ms against 7.2 at 2048.

**Baseline** (`kit/benchresults/gb_base_ultra_fixed`, `gb_base_ultra_dynres`, `gb_base_2048_fixed`: build b1e7a7126,
3 x 900 frames each, medians; ms; GPU = `gpu_3d_ms`; scale = dynres's average):

| scenario | GPU p50 | p95 | p99 | max | eyes avg | CPU avg | 2048: GPU p50 | p99 | dynres on: GPU p50 | p99 | scale |
|---|---|---|---|---|---|---|---|---|---|---|---|
| armed_16 | 3.73 | 5.62 | 6.48 | 7.16 | 3.13 | 2.40 | 2.68 | 4.98 | 3.78 | 6.44 | 1.00 |
| combined | 7.73 | 10.78 | 11.90 | 13.07 | 6.73 | 9.00 | 5.87 | 9.76 | 7.68 | 12.03 | 1.00 |
| crowd_ad_40 | 4.85 | 6.88 | 8.18 | 8.95 | 3.94 | 3.17 | 3.69 | 6.37 | 4.86 | 7.86 | 1.00 |
| explosions_storm | 2.07 | 2.39 | 2.85 | 3.16 | 1.60 | 1.59 | 1.55 | 2.11 | 2.13 | 2.84 | 1.00 |
| fight_ad_sepulcher | 2.69 | 3.73 | 3.90 | 4.77 | 2.09 | 2.25 | 2.07 | 3.18 | 2.69 | 4.10 | 1.00 |
| fight_ad_tears | 2.79 | 4.04 | 4.32 | 4.82 | 2.16 | 2.37 | 2.13 | 3.59 | 2.81 | 4.29 | 1.00 |
| flashlight_e1m1 | 2.26 | 2.56 | 3.05 | 3.63 | 1.65 | 0.85 | 1.59 | 2.42 | 2.25 | 3.01 | 1.00 |
| gore_blast_crowd_32 | 3.96 | 6.00 | 7.51 | 8.70 | 3.05 | 3.06 | 3.04 | 6.42 | 3.88 | 7.40 | 1.00 |
| gpu_fields_inside | 3.80 | 4.58 | 4.93 | 5.53 | 2.85 | 1.83 | 2.94 | 4.06 | 3.77 | 4.92 | 1.00 |
| gpu_shore_spray | 2.58 | 2.71 | 3.17 | 3.40 | 1.77 | 0.65 | 1.95 | 2.54 | 2.63 | 3.18 | 1.00 |
| idle_e1m1 | 2.21 | 2.55 | 3.03 | 3.13 | 1.64 | 0.66 | 1.59 | 2.44 | 2.21 | 3.05 | 1.00 |
| lava_e1m7 | 2.39 | 2.75 | 3.25 | 3.51 | 1.83 | 0.73 | 1.75 | 2.62 | 2.53 | 3.25 | 1.00 |
| lights_32 | 3.11 | 3.56 | 3.95 | 4.32 | 2.20 | 1.22 | 2.35 | 3.22 | 3.17 | 3.93 | 1.00 |
| particles_dense | 4.25 | 5.85 | 6.10 | 7.26 | 3.74 | 2.88 | 2.92 | 4.74 | 4.27 | 6.09 | 1.00 |
| play_ad_tfuma_fight | 3.53 | 3.91 | 4.31 | 5.69 | 2.43 | 3.23 | 2.86 | 3.55 | 3.54 | 4.29 | 1.00 |
| tanks_fields | 3.40 | 4.14 | 4.86 | 6.04 | 2.57 | 2.25 | 2.70 | 4.12 | 3.39 | 5.28 | 1.00 |
| water_range_surface | 1.12 | 1.18 | 1.37 | 1.84 | 0.80 | 0.82 | 0.87 | 1.09 | 1.12 | 1.36 | 1.00 |

Per pass at Ultra (ms a frame, all three views: the spectator's world is in world+brush too):

| scenario | world+brush | alias | shadow maps | vr particles | heat haze | water | translucent | bloom | postprocess | spectator |
|---|---|---|---|---|---|---|---|---|---|---|
| armed_16 | 2.17 | 0.84 | 0.09 | 0.11 | 0.00 | 0.10 | 0.21 | 0.13 | 0.10 | 0.78 |
| combined | 2.66 | 2.27 | 0.31 | 1.39 | 0.53 | 0.09 | 0.18 | 0.13 | 0.10 | 1.26 |
| crowd_ad_40 | 2.38 | 0.69 | 0.10 | 0.36 | 0.34 | 0.14 | 0.25 | 0.13 | 0.10 | 0.85 |
| explosions_storm | 0.82 | 0.12 | 0.03 | 0.36 | 0.00 | 0.09 | 0.19 | 0.13 | 0.11 | 0.36 |
| fight_ad_sepulcher | 1.79 | 0.09 | 0.06 | 0.04 | 0.06 | 0.11 | 0.22 | 0.13 | 0.10 | 0.54 |
| fight_ad_tears | 1.71 | 0.09 | 0.06 | 0.10 | 0.05 | 0.11 | 0.31 | 0.13 | 0.10 | 0.56 |
| gore_blast_crowd_32 | 1.48 | 1.26 | 0.04 | 0.20 | 0.04 | 0.09 | 0.21 | 0.13 | 0.10 | 0.78 |
| gpu_fields_inside | 1.79 | 0.24 | 0.12 | 0.42 | 0.33 | 0.06 | 0.21 | 0.13 | 0.10 | 0.69 |
| gpu_shore_spray | 1.10 | 0.04 | 0.05 | 0.00 | 0.00 | 0.54 | 0.65 | 0.14 | 0.10 | 0.45 |
| idle_e1m1 | 1.41 | 0.01 | 0.05 | 0.00 | 0.00 | 0.14 | 0.17 | 0.13 | 0.10 | 0.44 |
| lava_e1m7 | 1.04 | 0.03 | 0.05 | 0.09 | 0.38 | 0.20 | 0.17 | 0.13 | 0.11 | 0.45 |
| lights_32 | 1.98 | 0.08 | 0.10 | 0.01 | 0.00 | 0.09 | 0.19 | 0.13 | 0.10 | 0.59 |
| particles_dense | 1.70 | 0.11 | 0.11 | 1.32 | 0.65 | 0.09 | 0.17 | 0.13 | 0.10 | 0.75 |
| play_ad_tfuma_fight | 2.16 | 0.03 | 0.06 | 0.16 | 0.00 | 0.09 | 0.24 | 0.13 | 0.10 | 0.64 |
| tanks_fields | 1.71 | 0.27 | 0.10 | 0.36 | 0.13 | 0.08 | 0.21 | 0.13 | 0.11 | 0.60 |

The light clustering (`lights`) is 0.02-0.04, sky 0-0.06, the window's image 0.03, upscale 0 (no resample at
`vr_render_scale 1`). `vr_profile`'s tree of `combined` an eye: world+brush 1.08, alias 0.97, vr particles 0.64 (all
in the half-size pass), heat haze 0.22 (0.13 of it the scene's copy), translucent 0.08, bloom 0.05, postprocess 0.05;
the first eye also the shadow maps (0.37).

**What it says:**
- **The GPU holds 120 Hz at Ultra on this card** in every scenario but `combined` (300 props, 24 grunts, 16 shadowed
  lights, dense particles: GPU p50 7.7, p99 11.9). `crowd_ad_40`'s p99 is at the edge (8.2). The rest: p50 1.1-4.9,
  p99 under 7.6. CPU, not GPU, is the limit in most fights (the overnight round's table).
- **Dynamic resolution never lowered the scale** (1.00 in every scenario): the eyes alone stay under its 7.08 ms
  budget even in `combined` (6.7 average). Its numbers equal the fixed ones.
- **Ultra against 2048 square** (1.78 times the pixels): the GPU frame 1.2-1.45 times as long.
- **The world is the largest pass** (0.5-1.1 ms an eye): the depth pre-pass already saves most of it (off: +15% GPU
  frame in idle E1M1, +26% in ad_tears, +24% in `combined`, +56% in `lights_32`; `vr_world_fragments`: shaded
  fragments 0.64-0.66 of those kept, the foveation's coarse shading, none wasted on hidden pixels).
- **The spectator camera is the second** (his `vr_spectator_scale 1.5` at 1920x1080 = 2880x1620, 60 Hz): 0.45-1.3 ms
  a frame on average, twice that on the frames it draws: most of the gap between p50 and p95.
- **Fill-rate hogs are under control**: inside the fire fields the half-size particles take 0.11 ms an eye; the shore
  spray is under 0.03; the densest smoke (`particles_dense`) 0.65 an eye. Heat haze 0.15-0.3 an eye where it shows,
  half of it the copy of the scene under it.
- **The first eye carries the frame's shared work** (shadow maps, the env cube): 0.05-0.6 ms more than the second.

**Fixed: the models' depth pre-pass** (`vr_alias_prepass`, default 1, Debug > Profiling and Memory > Model Depth
Pre-pass): the world's opaque models (monsters, props, gibs, items; not your own, whose held guns' morphs discard
pixels) drawn into the depth first, each batch, then shaded once a pixel, as the world and your body already were.
A/B (`gbab_aliaspre2`, his settings at Ultra, 3 x 600 frames, the toggle alone; models' pass / GPU frame avg / p99):

| scenario | models off | on | GPU avg off | on | GPU p99 off | on |
|---|---|---|---|---|---|---|
| gore_blast_crowd_32 | 1.20 | 0.93 | 3.96 | 3.68 | 7.49 | 6.69 |
| crowd_ad_40 | 0.68 | 0.52 | 4.79 | 4.66 | 7.69 | 7.66 |
| armed_16 | 0.74 | 0.63 | 3.62 | 3.53 | 5.72 | 5.67 |
| combined | 2.41 | 2.31 | 7.97 | 7.96 | 11.92 | 11.13 |
| play_ad_tfuma_fight | 0.03 | 0.08 | 3.11 | 3.16 | 4.20 | 4.35 |

It costs 0.04-0.13 ms where many items stand apart with no overlap (the firing range's racks in `lights_32`,
`explosions_storm`, `particles_dense`: `gbab_aliaspre4`; ad_tfuma's distant monsters): the heavy scenes, the ones near
the budget, gain. Tried and reverted: only the models near the eye (split the batches: worse than off in crowds), only
the batches with a model looking big (no better in the light scenes, the gains in crowds gone). The same image (eye
mirror shots of 500 props, A against B: 3 pixels off by 10 of 255, the same as A against A).
After (`gb_after_ultra_fixed`, the whole set again an hour later; GPU frame p99 before -> after): `combined` 11.90 ->
10.73, `crowd_ad_40` 8.18 -> 7.46, `gore_blast_crowd_32` 7.51 -> 6.87, `armed_16` 6.48 -> 6.17; the rest within
+-0.4 (idle E1M1, untouched, moved +0.2 at p50 between the sets).

**Proposals** (not built; estimates from the tables):
1. The spectator camera at 2880x1620 is the largest optional cost (0.45-1.3 ms a frame, its frames twice that):
   skip it while the window is minimized (all of it then; done: `vr_spectator_skip_hidden`, below); his scale 1.0 would save about half of it; or draw it on
   a frame the eyes leave room in.
2. The heat haze's copy of the scene (0.1-0.13 ms an eye in fights with fire, half the haze's cost): the union of the
   hot spots' boxes is copied at full size; copying each box apart where they are few and far apart, and one copy
   shared with bullet time's trails (`vr_bttrails.cpp` copies again), would cut it.
3. OIT clears its two full-size targets in every view even with nothing translucent (about 0.05 ms a view, 0.15 a
   frame): clear on the first translucent draw.
4. For headroom in `combined`-like scenes: the half-size particles (0.65 ms an eye with 17,000) and the models' vertex
   work (1,600 model set-ups a frame) are the next; the world's shading is already once a pixel.
5. A runtime-side check in the headset: VD's overlay (its "GPU" and "game" latency) at Ultra with this build, and
   `vr_profile 2`'s wrist panel during a fight, to see the share VDXR and the encoder take on top of these numbers.

### Spectator camera: skipped while minimized, and its scale (2026-10-25)

Worktree `tghost`, branch `agent/specsave` (archive/ROUND22.md, "Spectator camera: skipped while the window is minimized").
The GPU benchmark's set-up (his `ironwail.cfg` of 2026-10-25 through `gpu_settings.py`'s `gpu_fixed.cfg`: eyes
2688x2784, 120 Hz paced in real time, exclusive, window 1920x1080, `vr_spectator_rate 60`), ThinLTO build 37aacb6ee,
3 x 900 frames each, medians; ms; GPU = `gpu_3d_ms` (the eyes, the spectator camera and the window pass); spectator =
its `gpu_phase_ms` average a frame. Variants appended to the settings: minimized = `vr_debug_window minimize` (the
real window, SDL_MinimizeWindow); hidden = `vr_debug_window_hidden 1` (the emulation: the same skip, the test window
left as it is); scales with the window visible. Results `kit/benchresults/specsave_<vis15|min15|hid15|vis10|vis075>`;
scripts `scratch/specbench/` (`run_all.sh`, `table.py`).

| scenario | window, scale | GPU p50 | p95 | p99 | max | spectator avg |
|---|---|---|---|---|---|---|
| combined | visible, 1.5 | 8.10 | 10.02 | 10.98 | 12.06 | 1.27 |
| combined | minimized, 1.5 | 6.56 | 7.76 | 8.83 | 10.34 | 0.00 |
| combined | hidden (emulated), 1.5 | 7.03 | 8.85 | 9.94 | 11.37 | 0.00 |
| combined | visible, 1.0 | 7.82 | 9.57 | 10.77 | 11.93 | 0.76 |
| combined | visible, 0.75 | 7.50 | 9.92 | 11.04 | 11.51 | 0.55 |
| fight_ad_tears | visible, 1.5 | 2.78 | 4.06 | 4.31 | 4.84 | 0.56 |
| fight_ad_tears | minimized, 1.5 | 2.26 | 3.03 | 3.45 | 3.83 | 0.00 |
| fight_ad_tears | hidden (emulated), 1.5 | 2.38 | 3.51 | 3.91 | 4.92 | 0.00 |
| fight_ad_tears | visible, 1.0 | 2.67 | 3.72 | 4.63 | 5.11 | 0.37 |
| fight_ad_tears | visible, 0.75 | 2.64 | 3.98 | 4.86 | 5.74 | 0.30 |
| idle_e1m1 | visible, 1.5 | 2.48 | 2.55 | 3.03 | 3.57 | 0.44 |
| idle_e1m1 | minimized, 1.5 | 1.63 | 2.13 | 2.42 | 2.77 | 0.00 |
| idle_e1m1 | hidden (emulated), 1.5 | 1.62 | 2.08 | 2.46 | 2.72 | 0.00 |
| idle_e1m1 | visible, 1.0 | 2.11 | 2.18 | 2.63 | 3.24 | 0.25 |
| idle_e1m1 | visible, 0.75 | 1.98 | 2.33 | 2.71 | 3.45 | 0.19 |

**What it says:**
- **Minimized or hidden, the camera costs nothing** (spectator 0.00): GPU p50 0.4-1.5 ms lower, p95 0.4-2.3, p99
  0.4-2.1. The real minimize gained more than the emulation in the fights (`combined` p50 6.56 against 7.03): the
  window's present of a minimized window is cheaper too; `combined`'s run-to-run spread is about 0.4 ms.
- **Scale**: the camera's cost goes with its pixels: 1.5 -> 1.0 (2.25 -> 1 times the window's pixels) cuts it 40%
  (1.27 -> 0.76 in `combined`), 0.75 another 30% (0.55). Its p95/p99 move less than the averages (60 Hz camera frames
  land on different frames each run).

### Frame spikes (2026-10-25)

Worktree `fastship`, branch `agent/spikes` (archive/ROUND22.md, "Frame spikes"). His 120 Hz is an 8.33 ms budget: the hunt
was for every frame over it, or over twice the median, in 22 scenarios, 5 runs each (paced 90 Hz, real time,
exclusive, his settings of 2026-10-25, eyes 2048). Tools (`qvr-kit/scratch/spikes/`, copied from the worktree's
scratch): `sp_run.sh <label> <reps> <scenarios...>` (the hitch log on for the measured window only, threshold 0.75
budgets: frames over 8.33 ms of host time, with their systems and costliest scopes), `sp_sum.py` (each run's tails,
the spikes by system and scope), `sp_table.py <before> <after>` (the table below), `sp_tracy.sh` / `sp_tracy_set.sh`
(Release-Tracy captures from the session's start; with `vr_tracy_render_detail 1 vr_tracy_qc_detail 1` the per-model
render steps and QC functions) and `sp_tspikes.py` (each frame over 8.33 ms in a capture, `tracy-csvexport -u`, with
its costliest zones by self time and their paths). A spike is real when it comes back at the same place and size in
every run; the rest (combat_48's 102 ms `water`, combined's run of 600 slow frames, particles_dense's 106 ms) came in
one run of five, the machine shared with other workers' builds and the GPU benchmark.

**What the spikes were** (sizes: the hitch log's, which includes the profiler's own cost; Tracy's a little less):

| cause | where | size, frequency |
|---|---|---|
| a model's smooth-animation rig data (`rigData`, r_lerpmodels 3) made at its first draw | AD's maps, e4m7, hip2m5, any map: a monster kind's first appearance, in view or in a shadow map | 6-27 ms, once per model per session (ad_tears 27 + 20 + 6 + 4, ad_sepulcher 18.5 in a map light's shadow) |
| a gun lying near you: its screen's and button's anchors bound (the model file read and searched) | any map with weapons lying about | ~10 ms, once per gun model per session |
| the first frame after a load: your skin masks, the glove paint read again (every map), the reflections' world buffers | every load (saves too) | 4-13 ms, every load |
| QC's late precaches (AD monsters in a non-AD map: their backpack 35 ms, gibs 4-21 ms) | the test hall's AD crowd, the toolgun | 25-38 ms, the first death/gib of each |
| 400 wounds painted in one frame | gore_dismember_16's scripted cuts (ai_crowd_64: one) | 10 ms, once |
| a burst: an explosion's gibs, ragdolls, decals and particles in one frame, no single part over 3 ms | play_e1m1_lights, gore_blast_crowd_32, ragdolls_32_active | 11-25 ms, once per burst |
| a map's first frames: the held guns' QC list (`VR_GunPrep_Collect`, a walk of every edict with substrings: 13-25 ms, twice), Box3D's first sync of the props (39 ms), the AO bakes' vertex buffers (`lights` 10-13 ms) | AD's big maps | 70-90 ms, the first frames after a load |
| sustained load, not spikes: `combined` (busy p50 6.4 ms, shadow casters), ai_crowd_64's Box3D steps | | |

**Fixed: first-use work made in the map's load** (`vr_load_prewarm` 1, Debug > Profiling and Memory > Load
Prewarm; 0 as before): the rig data of every precached Quake model (`animsmooth::prepare`), the guns' anchors
(`view::prepareWorldWeapons`), the reflections' world buffers (`envmap::prepare`), your skin masks and glove paint
(`VR_PrecacheSkinMasks`; from the second map of a session: the first map's hands don't exist yet). Medians of 5
runs (before: next of 2026-10-25, build fad928b7d, scratch `sp/base`; after: this branch, `sp/after1`; ms):

| scenario | frame p99 | CPU busy p50 | CPU busy p99 | CPU busy max (median; range) | frames > 2x median | frames > 8.33 ms CPU |
|---|---|---|---|---|---|---|
| fight_ad_tears | 11.26 -> 11.22 | 2.80 -> 2.79 | 4.83 -> 4.20 | 31.4 (30.0-31.8) -> 11.8 (11.2-12.4) | 2 -> 0 | 5 -> 1 |
| fight_ad_sepulcher | 11.27 -> 11.22 | 2.67 -> 2.64 | 4.11 -> 3.78 | 21.5 (21.3-22.0) -> 6.3 (5.8-6.8) | 0 -> 0 | 2 -> 0 |
| fight_ad_crucial | 11.22 -> 11.24 | 2.05 -> 1.97 | 3.46 -> 3.24 | 8.4 (7.7-9.1) -> 5.1 (4.4-5.3) | 0 -> 0 | 1 -> 0 |
| fight_e4m7 | 11.23 -> 11.20 | 1.38 -> 1.40 | 4.57 -> 4.39 | 14.1 (13.0-14.8) -> 11.7 (11.3-11.8) | 0 -> 0 | 5 -> 2 |
| fight_hip2m5 | 11.20 -> 11.22 | 1.22 -> 1.24 | 3.02 -> 2.89 | 10.4 (9.5-10.5) -> 4.6 (4.4-5.2) | 0 -> 0 | 1 -> 0 |
| saveload_e1m1 | 13.04 -> 7.65 | 0.88 -> 0.85 | 12.99 -> 7.54 | 116.1 (114.7-125.4) -> 128.2 (124.0-129.2) | 6 -> 4 | 7 -> 5 |
| combat_48 (control) | 11.19 -> 11.20 | 3.01 -> 2.96 | 4.85 -> 4.58 | 10.1 (10.0-16.1) -> 9.9 (9.5-10.6) | 0 -> 0 | 1 -> 1 |
| crowd_ad_40 (control) | 11.22 -> 11.25 | 3.15 -> 3.12 | 5.50 -> 5.42 | 37.8 (35.2-38.3) -> 35.8 (34.8-37.2) | 2 -> 2 | 2 -> 2 |
| idle_e1m1 (control) | 11.20 -> 11.26 | 0.77 -> 0.75 | 1.42 -> 1.49 | 3.8 (2.8-15.7) -> 2.7 (1.9-3.8) | 0 -> 0 | 0 -> 0 |

saveload_e1m1's max is a load's own frame (now with the skin masks and the cubes' buffers in it); its p99 is the
frame after the load. What is left in fight_ad_tears (12 ms: the server's hit model poses and QC) and fight_e4m7
(12 ms: QC in a fight) is the fights' own. The cost moves to the load, once a session for the rig data: ad_sepulcher
cold 1847 -> 2001 ms (`vr_load_prewarm 0` against 1, one run each), warm 871 -> 872, e1m1 852 -> 841 (noise); Tracy:
`smooth rigs` 197 ms in ad_tears' first load, 172 in ad_sepulcher's. The same rig data either way
(`vr_anim_smooth_info` after 300 frames, prewarm on and off: 26 models drawn in e4m7 and hip2m5, every rig and rebuild
line the same), the glitch finder's summary (`vr_agrunt_test 46`) the same, eval.sh's verdicts unchanged.

Baseline medians of the other scenarios (5 runs; CPU busy max median, range; frames over 8.33 ms CPU): ai_crowd_64
16.1 (14.9-142), 2; armed_16 12.4 (11.4-22.8), 2; armed_16_melee 5.2, 0; combined 10.6 (8.5-95), 7 (sustained);
explosions_storm 4.0 (3.3-13.9), 0; fight_r2m7 4.0, 0; gore_blast_crowd_32 20.7 (20.0-21.1), 4; gore_dismember_16
26.6 (25.9-27.0), 1; particles_dense 5.5 (3.8-32), 0; play_e1m1_lights 17.2 (16.5-18.5), 2; props_500_active 8.5, 1;
ragdolls_32_active 11.4 (11.2-11.8), 3; tanks_fields 8.9 (8.5-70), 1.

Rerun: build `--lto`, then `bash sp_run.sh <label> 5 <scenarios...>` and `python sp_table.py base <label>` (the
scripts name the worktree at their top); a Tracy look: `Misc/quakevr/build_tracy.ps1`, then `SP_SETTINGS=<his cfg +
vr_tracy_render_detail 1> bash sp_tracy_set.sh <suffix> <scenarios...>` and `bash sp_tsum.sh <suffix> <after
seconds> <scenarios...>`.

**Left** (proposals): (1) AD monsters in non-AD maps: their backpack and gib models precached with the monster (QC;
the toolgun's and the test hall's AD crowds: 25-38 ms at the first death); (2) `VR_GunPrep_Collect` without
`substring` (13-25 ms twice in AD's first frames: a walk of 3600 edicts); (3) the wounds' events over a frame's
budget kept for the next frame (400 at once: 10 ms; needs the events kept in the model's space, a body moves);
(4) the AO bakes' finished vertex buffers waited for in the load (the first frames' `lights` 10-13 ms); (5) the rig
data made on the job pool at the load (its 170-200 ms in AD's first map; the hit reactions' and arms' lookups it
calls would need checking for thread safety).

### Performance batch 3: restarts, AD monsters' deaths, wound bursts, OIT (2026-10-25)

Worktree `fastship`, branch `agent/perf3` (archive/ROUND22.md, "Performance batch 3"). Each change has its toggle (Debug >
Profiling and Memory); A/B runs alternate the toggle run by run, his settings of 2026-10-25, eyes 2048, paced 90 Hz,
exclusive, 3 runs each, medians, ThinLTO build (`scratch/pf_ab.sh`; the tables: `p3_tab.py`, loads `p3_loads.py`).

| change (toggle) | scenario | measure | off | on |
|---|---|---|---|---|
| crates' and rocks' layouts kept (`vr_place_keep`) | load_ad_restarts (new) | ad_sepulcher restart, ms to the first frame | 878, 860 | 637, 611 |
| | | ad_tfuma restart | 473, 467 | 369, 367 |
| | | cold loads (sepulcher, tfuma) | 2023, 1320 | 2016, 1316 |
| AD monsters' death assets at their spawn (`vr_ad_death_precache`) | crowd_ad_40 | CPU busy max / frame max | 35.5 / 35.6 | 7.9 / 13.1 |
| wound painting budget (`vr_wounds_budget 1`) | gore_dismember_16 | CPU busy max / frame max | 26.3 / 26.3 | 20.1 / 20.2 |
| | gore_blast_crowd_32 | CPU busy max | 20.1 | 20.3 (its worst frame is not the wounds') |
| OIT clear at the first translucent draw (`vr_oit_lazy_clear`) | idle_e1m1, fight_ad_tears, crowd_ad_40 | translucent GPU phase | 0.114, 0.223, 0.214 | 0.112, 0.220, 0.188 |

Averages and p99s unchanged in every row (within +-0.05 ms CPU, +-0.3 GPU between runs).

- **Layouts kept**: the key (vr_debris.hpp `PlanKey`) hashes the map's files and geometry, every vr_crate*, vr_debris*,
  vr_place_* setting and the entities' boxes as the plan finds them; a kept plan costs 1-25 ms (the key's hash of the
  world's light) instead of 50-450. AD's rising bubbles (misc_bubble: noclip triggers) were obstacles whose places
  differed each load: no longer obstacles (the layouts unchanged), the key then matches. Kept == fresh layout hashes on
  ad_sepulcher, ad_tfuma, ad_tears, ad_crucial, e1m1, e1m7, e2m1, e4m7, hip2m5 (`scratch/p3_crates.sh`).
- **AD death assets**: crowd_ad_40's late precaches at deaths were proj_diam2 (160 ms in a fast-mode run), w_backpack
  (41), gib_5 (20), the explosions' sprites; and AD's footsteps, shell casings' and grenade loads' sounds were never
  precached outside AD's maps (hundreds of "not precached" a run). id maps' fights have none.
- **Wound budget**: in a still scene (1152 events on 48 grunts and items in one frame) every mask identical with the
  budget off and on; on, at most 540 events a frame, all within 0.04 s.
- **OIT**: small because a view's first translucent draw is almost always a liquid (`vr_oit_stats`: every view in E1M1;
  his water 0.3, slime 0.6, lava 0.9): only views with no liquid in their set skip it.
- **Heat haze copy** (not kept): the copy split into each hot volume's own part of the view (joined where one copy
  costs no more) gave the same images and the same heat haze GPU time (lava_e1m7 0.210 -> 0.209, gpu_fields_inside
  0.252 -> 0.251, crowd_ad_40 0.212 -> 0.219, combined 0.334 -> 0.327): where it costs, a volume reaches behind the eye
  (standing in fire or over lava) and the whole view is copied either way. Reverted. A half-size copy (a softer
  image inside the haze) shipped since: `vr_heat_haze_half` 1 (agent/defaults2; Quest 3 Ultra eyes, his settings: heat
  haze lava_e1m7 0.331 -> 0.081 ms, gpu_fields_inside 0.139 -> 0.073; archive/ROUND22.md, "Defaults of 2026-10-25").
- **Left**: the dismembering's second cut of a limb (`#limb3m8`, 5 ms, a partial limb model not prebuilt).

Rerun: `bash scratch/pf_ab.sh <label> 3 "<toggle> 0" "<toggle> 1" <scenarios>`, then `python scratch/p3_tab.py <label> -
<scenarios>` (`p3_loads.py <label> load_ad_restarts` for the loads); the scripts are in `qvr-kit/scratch/perf3/`.

### Flat profile 2026-12-03

His ask (night of 2026-12-02): benchmark and profile the flat-screen version, optimize what stands out. Branch
agent/flatprof. The real flat game (`-flatscreenmode`, `vr_enabled 0`) in his 3440x1440 window (`vid_unlock; vid_width
3440; vid_height 1440; vid_restart` before the map: run.sh's `-width 960` wins otherwise), release-lto, the test baseline's
settings (not his config), RTX 4090, paced at 90 Hz, 600 frames, exclusive, machine load 1-20%, best of 3. Two seats:
`coop 1; maxplayers 4` before the map (after a `disconnect`: `vr_campaign_native ad` starts a server, and maxplayers
can't change under one), `seat_join 1` once in, `seat 2 god 1`. The driver: `scratch/flatprof_bench.py` in the round25 tree
(bench scripts from qvrbench.py, patched; `--profile` adds a `vr_profile` call tree, `--shot` a pixdiff screenshot).

CPU busy / GPU 3D, ms a frame, before -> after:

| scenario | 1 seat CPU | 1 seat GPU | 2 seats CPU | 2 seats GPU |
|---|---|---|---|---|
| `play_e1m1_fight` | 2.28 -> 2.31 | 1.84 -> 1.84 | 3.21 -> 3.18 | **2.39 -> 2.06** |
| `play_e1m1_lights` | 2.84 -> 2.80 | 2.16 -> 2.16 | | |
| `play_ad_tfuma_fight` | 6.56 -> 6.68 | 2.13 -> 2.12 | 9.90 -> 9.98 | **3.51 -> 3.22** |
| `play_props_fire` | 2.17 -> 2.14 | 1.81 -> 1.80 | | |
| `gore_blast_crowd_32` | 4.58 -> 4.55 | 2.35 -> 2.33 | | |
| `armed_16` | 4.10 -> 4.14 | 2.77 -> 2.78 | 5.50 -> 5.97 (*) | 3.25 -> 3.15 |
| `water_range_surface` | 0.98 -> 1.04 | 1.22 -> 1.22 | | |

(*) armed_16 with two seats is not the same fight from run to run (seat 2 in the crowd: its vr particles 0.21 to 0.37 ms
between runs of one build); the 1-seat CPU numbers moved within 1-3% (machine drift: no change touches them).

Where the time goes (1 seat, `vr_profile` call trees): the GPU is not the limit at 3440x1440 on a 4090 (1.2-2.8 ms);
the CPU is: QuakeC (`SV_Physics/quakec`: 1.35 ms in ad_tfuma), alias models (1.0 ms for 440 drawn, ~2.5 us each spread
over cull, transform, lighting, instance: nothing dominant), the armed humanoids' arms (`relink: armed arms` 0.6 ms in
ad_tfuma, 55 of them: legs, lean and pose 0.34 on the main thread, the IK solves 0.19 waited for), AO occluders (0.46 ms:
0.31 of it the armour pieces, gathered on the main thread; their skin matrices are made there once a frame and
reused by the drawing, so not a saving to skip), the hands (`view entities` 0.3-0.6 ms).

Fixed: **the visor's panels per seat** (vr_gadget_visor.inc: one set shared by the seats, so the seats' different
panels missed each other's "same as last time" signature and all seven were drawn again for each seat every frame):
splitscreen GPU -0.3 ms (e1m1 -14%), nothing in one seat. Tried and taken back: a several-model memo of the AO body
joints (`bodyJointIndices`, missed by every armour piece): no measurable gain (0.46 -> 0.44 ms, within noise).

Left (leads, not done): splitscreen relinks the armed arms once per seat (`relink: armed arms` 1.16 ms for two seats in
ad_tfuma, the same server state solved twice); AO's occluders are chosen once a frame round seat 1's view, so seat 2
gets seat 1's (a look issue as much as a cost); `client read` doubles with two seats (each seat parses its own
messages: by design).
