# Navmesh: the log

Early measurements, diagnoses and first plans of the navmesh (2026-11-10 to 2026-11-13), by section number.
Moved here unchanged on 2026-12-22 and not updated since.
The live document is [../NAVMESH.md](../NAVMESH.md).

# Navmesh pathfinding for walking monsters (Recast/Detour)

Decision log and design of `Quake/vr/vr_nav.cpp` (brief 2026-11-10: arena enemies stuck in the tower stairs and the
centerpiece's corners; Quake's `movetogoal` only heads at the goal, tries diagonals and random directions when
blocked, and never steps off ledges).

- **Lifts (func_plat) and trains are not ridden yet.** Quake's plats only rise for players (`plat_center_touch`), so
  riding needs QC changes besides navigation. Today a plat's body blocks the floor it stands on and the mesh has no
  polygons on the plat, so no path uses a lift. How it should work: an off-mesh connection per plat from beside its
  bottom position to beside its top (`pos1`/`pos2`), with a "lift" area; a monster whose next corner is such a link
  walks on when the plat is at its end (else waits beside it), the plat's touch accepts it, it stands still while
  carried and walks off at the far end. Trains the same, only where a train stops.
- **Drops** are not in the mesh (walkers never step off ledges, `SV_movestep`): see 7.

## 7. Shortcomings and how to do better

- **Crowds:** each monster plans alone; a pack takes one line through a door and bumps (the side step and Quake's chase
  sort it out). DetourCrowd's local avoidance, or velocity obstacles along each path, would spread them.
- **Flanking:** everyone takes the shortest path; goal slots round the player (a ring of points, or extra cost on
  polygons already on another monster's path) would make them surround him and come from several sides.
- **Jumping and drops:** off-mesh links for survivable drops (a max height, found by sampling the mesh's boundary
  edges and tracing down) and for leaps (fiends, dogs), followed with a velocity instead of walkmove: the one place
  that lifts Quake's never-step-off-a-ledge rule.
- **Lifts and trains:** off-mesh links and the QC in 5.
- **Dynamic obstacles:** props, gibs, ragdolls and other monsters are not in the mesh; the side step and the fallback
  handle them locally. DetourTileCache obstacles (or a tile rebuilt on the pool) would let big props reroute paths.
- **Smoothing:** corners are polygon vertices, so a path hugs the inside of a turn at the clearance; steering toward a
  point a little past the corner along the next segment would round turns and look more natural.
- **Flyers and swimmers** keep Quake's movement: a 3D grid of open space could give scrags and fish the same.
- **Doors** are walls while closed; a monster could wait at one it saw the player open.

## 9. Measurements (2026-11-10, no-LTO build, low-impact runs: indicative)

| map | input | classes | build (each class, on the pool) | cache read |
|---|---|---|---|---|
| e1m1 | 1,238 brushes (30 clip), 15,017 triangles, gathered 1.1 ms | 12 x 56 | 53 ms (135 tiles, 1,592 polygons, 275 KB) | 0.6 ms |
| e4m7 | 1,495 brushes (68 clip), 17,897 triangles, 1.3 ms | 16 x 56, 32 x 88, 12 x 56 | 320, 424, 520 ms (built together; 324 tiles each) | 0.7-0.8 ms each |
| vrarena | 535 brushes (70 clip), 6,276 triangles, 0.8 ms | none at load; 12 x 56 and 20 x 88 in play | 20 x 88: 30 ms | - |

No AD map in the test bases (ad_grendel: "Couldn't spawn server"), so the biggest-AD-map timing is still to do. Cache:
a second load read every class (hits), a changed setting (`tune vr_nav_cell 5`) missed and built again; 0 rejected.
`vr_nav_cliptest` on e1m1: 30 clip brushes, 1,592 polygons, none inside: passes.

Arena stairs (`vr_arena_test 36`: one foe at a time from 8 floor places up to the dais' top and 8 down, a 25 s cap;
"there" is the mean seconds to get within a blow of him, capped trials count 25):

| vr_nav / vr_arena_nav | grunt up / down | knight | ogre | dog | capped of 64 |
|---|---|---|---|---|---|
| 0 / 0 (Quake's chase) | 14.9 / 23.4 | 13.3 / 21.3 | 20.5 / 23.8 | 13.8 / 17.3 | 29 |
| 0 / 1 (the old default) | 6.2 / 9.4 | 4.2 / 6.3 | 9.9 / 14.7 | 2.4 / 3.2 | 2 |
| 1 / 0 (navmesh alone) | 11.7 / 7.7 | 8.4 / 5.4 | 15.1 / 13.7 | 9.8 / 4.0 | 2 |
| 1 / 1 (the new default) | 5.7 / 6.0 | 4.0 / 4.7 | 11.5 / 9.5 | 2.2 / 2.4 | 0 |

(With `vr_arena_nav 0` the stealth AI's lost-target search also runs on the arena, which slows the navmesh-alone row:
`VR_Stealth_Lose` is skipped on maps with arena nav points.)

- **Tests**: `vr_nav_reachtest <name> <distance> <seconds> [drop|ride] [classname]` ends a scene on its verdict line (the
  monster within the distance of the player after a link of that kind was taken; `nav: <t> s: ...` logs the links'
  events meanwhile; with a classname, those monsters are woken onto the player). `nav_drop` (e1m1, a knight on a ledge
  144 over you): passes (seeds 1-5, and 4 again after the merge; 6-31 s), but the scene says its knight is "placed in a
  wall" and the player does not stay at the scene's start in the headless runs (200-500 units away at the verdict): the
  spots are still to fix. Open: in two seeded runs the knight's first drop failed (the `FL_PARTIALGROUND` step did not
  go over; it slid along the ledge under Quake's chase and gave up after `vr_nav_drop_time`); the retry 5 s later
  dropped. Cause not found. `vr_nav_links [class]` lists a class's rides and links. Debug view: drops orange, rides
  magenta.
- **Lifts off by default** (`vr_nav_lifts 0`, `vr_nav_plat_monsters 0`; the `nav_lift` scene turns both on). Seen once
  end to end on e1m1's plat at -544 2656 (seed 4): the knight waited, boarded at the bottom (7.4 s), rode up as the lift
  rose (7.9 s), stepped off at the top (8.7 s), ride done (9.0 s). The scene's check (the knight within reach of the
  player at the top) never passed: the player does not stay at the top in the headless run (found below, -584 2784
  -104), and the knight then waits at the top for the lift (a lift at the bottom is only called from it) and gives up.
  Before lifts go on: a scene whose player stays put, its reach verdict, the waiting-at-the-top case.

- **Measured** (`vr_nav_crowdtest <s>`: every walker woken onto the player; a stall is a half second moved under 8
  units while over 128 from him; verdict when all came within 128) on scene `nav_crowd` (vrarena, 8 knights and 4 dogs,
  you on the dais), 40 s, no-LTO low-impact runs:

  | seed | all off (Quake-like steering on the mesh) | separation 0.8, smooth 24, slots 8 |
  |---|---|---|
  | 1 | 7 alive, 4 came, 160 stalls of 402 samples (40%) | 8 alive, 6 came, 173 of 433 (40%) |
  | 2 | 14 alive, 11 came, 190 of 480 (40%) | 10 alive, 7 came, 195 of 400 (49%) |

  Seed 2 with slots 0 gave exactly the "on" numbers, so the slots likely never took effect in the arena (its knights
  may have a missile function, or the arena's own AI drives the approach); separation 0 gave 191 of 457 (42%). The
  arena's own waves change the walker count between runs, so the test is noisy. No benefit shown, so the three stay off
  by default (the `nav_crowd` scene turns them on to look at). `vr_arena_test 36` with the defaults: 0 capped of 64.
  To do: a crowd scene without the arena's waves (a plain map), check which walkers count as melee, then tune. (Done in
  12: the 40% was two knights placed in walls.)

**Why 40%: two of the twelve knights were placed in walls** (the scene's `450 450` and `-450 450` are on a 258-high
ledge's side: "placed in a wall"). Stuck there, each was a stall every half second for the whole 40 s (464-468 of the
470-491 stalls in 3 seeds), and the test never ended early. Also: the scene never started in the earlier runs (its
`cvar` lines named tunables, which are not cvars: "no setting"), and its crowd test ran before the map had loaded, so
part 4's numbers measured the arena's own waves. Fixed: the knights at `600 450` / `-600 450`; a scene's `cvar` line
takes a tuning constant too (set live, put back after; ignored in a release build); the scene runs the test itself.

**Why the slots never acted:** they took a walker with no `th_missile` as melee, and none in the scene was: the armed
knights (on by default, `vr_agknight`) have `VR_AG_Missile`, dogs their leap. Now the QC says (`vr_nav_melee`, set
before each `navsteer`: no missile attack, a dog, or an armed humanoid holding no ranged weapon).

**Measured** (nav_crowd, seeds 1-3, no-LTO low-impact runs; "came" the mean seconds till every walker was within 128
of him; the stall rate without busy samples):

| knights | setting | came | stalls | causes |
|---|---|---|---|---|
| armed (default) | before, all off | 40.4 (2 never) | 54% | insolid 468, monster 6, nochase 6, rest 11 |
| armed | all off | 12.7 | 2% | end-other 4, end-blocked 3, slow 3, monster 1, idle 1 |
| armed | separation 0.8 only | 12.1 | 3% | |
| armed | smoothing 24 only | 14.2 | 2% | |
| armed | slots 8 only | 7.9 | 1% | |
| armed | all three (the scene) | 7.1 | 0% | nochase 1 |
| Quake's (`vr_agknight 0`) | all off | 23.1 | 10% | infight 29, monster 25, slow 13, end-blocked 12 |
| Quake's | separation only / smoothing only | 11.6 / 11.0 | 3% / 1% | |
| Quake's | slots only | 7.7 | 0% | |
| Quake's | all three | 7.8 | 2% | |

With the stuck knights gone, the real stalls are a few percent and are crowding at the foot of the dais' flights
(heatmap: two clusters where the pack files onto one flight: `monster` and `end-blocked` together) and, with Quake's
knights, infighting (one cuts another in the press and they fight: the walker count falls to 4-5 in some runs, which
also makes the samples noisy). No `offmesh`, `nopath`, `unreach` or `link` stall in any run; every walker had a whole
path to him on its class's mesh at the start (the dais is reachable for each walker's size class). The slots are the
biggest gain (the pack takes several flights), the three together the fastest. `vr_arena_test 36` (seed 7): 16
passed, 0 failed with the defaults and with all three on; `vr_nav_cliptest` and `vr_nav_toptest` on e1m1 pass.
**Defaults left off** (the author's call: they change every melee walker's approach);
recommendation: turn on `vr_nav_slots 8` at least, all three for the best numbers.

Measured (`vr_arena_test 41`, seed 7, no-LTO low-impact runs; "there" the mean seconds, capped ones counted 40):

| case | before | band 0.5 + level 64 (default) | band only | band 1.0 |
|---|---|---|---|---|
| armed grunt up / down / across | 10.0 / 34.6 (3 capped) / 19.9 | 8.1 / 13.5 (1) / 16.2 | 5.7 / 4.2 / 12.1 | 5.6 / 5.0 / 13.1 |
| enforcer | 8.7 / 28.0 (2) / 23.1 (1) | 5.8 / 5.3 / 10.9 | 5.7 / 5.1 / 10.8 | 13.5 / 6.6 / 17.7 |
| knight | 26.7 (2) / 31.4 (3) / 21.5 (1) | 4.7 / 4.2 / 16.7 (1) | 5.6 / 4.3 / 8.9 | 18.3 (1) / 9.6 / 16.5 (1) |
| ogre | 40 (4) / 40 (4) / 39.4 (3) | 13.7 / 5.4 / 19.7 | 9.5 / 22.8 (2) / 34.1 (3) | 21.2 (1) / 5.4 / 29.5 (1) |
| dog | 15.1 (1) / 31.5 (3) / 13.9 | 25.5 (2) / 16.9 (1) / 15.5 (1) | 25.8 (2) / 6.5 / 22.1 (2) | 23.0 (2) / 15.4 (1) / 22.1 (2) |
| capped of 60 | 27 | 6 | 9 (old drop links) | 9 |

(The "band only" and "band 1.0" columns were run before the drop links' fix: the ogre's failures there were drops off
the band's edge beside a bridge.) `vr_arena_test 36` with the defaults: 16 passed, 0 failed; `nav_crowd` (seed 1):
12 of 12 within 6.9 s, 0 stalls.

**Open:** the 6 left are one place: a dog or knight on a south-east or north-west stair's step 12 against the tower's
wall (x +-428, y -+296, z 232), standing 30+ s (the crowd test calls it a `wall` stall); the same dog and a knight placed by a scene at the same
floor place came up in 5 s, so it depends on the approach; not found within this round. One armed grunt down the south-east tower stalled at its
stair's foot (242 -320 56). Scene `nav_tower` (you on the north-east top, walkers on the floor and on the tower
across).

- **Results** (headless, no-LTO low-impact runs): `nav_tele_gate` passes (through in 0.7 s, by you at 0.9 s);
  `nav_lift` passes (boards at 3.4 s, by you at 5.0 s; the player now stays put); `nav_tele_oneway` passes (two drop
  links the long way, no teleporter begun in 20 s). Open: `nav_tele` fails: the grunt by e1m1's teleporter never
  steers once you are through (no path asked for: Quake's chase or the AI holds it; `vr_ai_enhanced 0` too).
  `nav_lift_down` fails: its knight stands 40 from the shaft at the top for 60 s without starting the link (no wait,
  no call). Seen meanwhile on the same map: one of e1m1's own grunts at the top waited, called the lift up, boarded
  it (before the plat fix it then gave up as the plat stayed up under it).

- **`nav_tele` (still open), diagnosed:** the grunt never sees you (you are moved past the destination before it is
  woken), so the stealth AI hunts you by its trail (vr_stealth.qc `VR_Stealth_Trail`): its goal is the trail marker
  (`stl_marker`), not you, and `VR_NAV_Step` only steers to the enemy; with you over 1500 away it gives you up after a
  quarter of `vr_stealth_lose_time` (3.5 s: Alert, searching). Letting `VR_NAV_Step` steer to the marker too was tried:
  `nav_tele` still failed (given up before it got there) and `nav_lift` took 53.9 s (3 links given up) instead of 5, so
  it was taken out. The fix belongs to the stealth AI (a foe seen going into a teleporter: its trail through it).

- **Results** (headless no-LTO, low-impact): before (approach, stuck and gate chase all 0) / after (defaults):
  `nav_tele_metric` 20/20 both (mean 0.83 / 0.87 s, worst 1.69 / 1.60 s, nothing stuck: e1m1's alcove was never the
  trouble from 192 out); `nav_tele_metric_gates` 33 / 37 of 40 passed, 5 / 0 timed out, stuck time 9.1 / 2.0 s in
  all (after: three trials at 0.50-0.53 s, all through), 0 back-offs needed. The before's failures were all grunts
  standing at a gate's edge facing you through it (and one dog off the other way).
- **Its true range (2026-11-13, e1m1tele):** that 20/20 was luck. Without `past` (the scene then), the walker woken
  onto you unseen hunts the stealth AI's trail marker where it "lost" you by Quake's own random chase (no navmesh: not
  its enemy, no trail gate) and bumps into the teleporter or not: 11-16 of 20 per run, the same on the navtele2 ship as
  now (low-impact runs, pinned to 8 CPUs, shift the async jobs and gave the 20). The scene now uses `past` (you put past
  the destination, the stealth AI told: his trail through the teleporter, its link) and `vr_bench_seed 1`: 17-19 of 20,
  every trial through, the grunt the only one standing 0.5 s or more lining up at the link.

- **Lifts (17's worry):** nav_lift's knight shares e1m1's lift with the map's own hunters, who now walk the navmesh to
  his last spot by the lift; its time is noisy either way (A/B: trail 1: 22, 22, 10, 27 s; trail 0: 5, 5, 6, 23 s;
  origin/next 13 s), all pass. Searchers kept off the lift (a raised plat stepped on went down under a rider).
