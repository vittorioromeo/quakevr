# Backlog items closed in the clean-up of 2026-12-22

What left [BACKLOG.md](../BACKLOG.md) that day, one line each: the item, then what closed it. Section numbers are the
old file's. ROUND26, 27 and 28 are the round notes ([26](ROUND26.md), [27](ROUND27.md), [28](ROUND28.md)), quoted by
section name.

## 1. Open bugs and failing tests

- Embedded blades: saves, level change and multiplayer unproven. Saves (`embedsave_test.sh` 2/0) and multiplayer
  (`mp_test.py attach` 26/0) proven; over a level change a stuck blade stays with its level, by design. ROUND26
  "roughedges".
- `embed_blood` failed 9 of 16. A game fault (stabs that land stay in) and the test's own, fixed: 16/0. ROUND28
  "testfails3".
- Spears: a thrown one sticks 1 in 3. 10 of 10 straight throws since "spearfix" (d6eee17e78, 11-24); ROUND26
  "roughedges".
- Spears: armed grunts' spear pose is the sword's. They hold it in two hands and thrust since d6eee17e78.
- Spear and Lance numbers differ between the trees quest and mp. The cause (the relit junction) was fixed 11-26 and both
  trees have moved on; `spear_test.sh` 4/0 on next, 12-06 (ROUND26 "roughedges").
- The Lance against a wall: off hand 10 u off the pole. 2.6 units now ("polewall", c6590234c0; ROUND26 "roughedges").
- Rope slide: an elbow snap ~10 frames in. Gone (every step under 0.25 units until the landing): ROUND26 "roughedges".
- Flat: no low swing, so no leg sweeps. The leg sweep is in (crouched, the kick key): FLATPLAY.md "The leg sweep".
- Splitscreen (agent/split) not merged. It is in next: SPLITSCREEN.md, vr_split*.cpp.
- `vr_menu_pad_test` hangs on agent/split. Fixed by be50f59df5 (11-28); `flatpad_test.sh` 4/0 since.
- `scenario_check` fails without Quoth's or Dwell's data. A test base's matter, no work: it passes with them (467 files,
  ROUND27 "bl1207").
- `vr_systems_test 18` prints its verdict only with `developer 1`. Verdicts show without it: ROUND28 "testspeed2".
- `flat_ammo_key` 2 failures: 19/0 (ROUND26 "bugsweep3"). `flatvisuals` 2: the test's, 8/0 (same). `flatwall` "the
  others: the ironsight waits": the test counted weapons without sights (same).
- `flatslide` 4 (lean, keys): 31/0 on 12-03 (ROUND26 "bugsweep3"), the lean part 33/0 (ROUND26 "flatbob"). Its
  `flatmantle` failure is newer and stays in the backlog.
- `flatthrow` 1 ("the client sent the cancel"): the check knows two key names since 3c9ae85857; 54/0 on 12-03. Its
  "rock" and "move" lines are newer and stay.
- `attach_test` (`vr_embed_test` 79, 84): the test's in fa3107cda0; then a real fault (the blade's size) fixed in
  ROUND28 "testfails": all parts pass.
- agrunt 65 (an axe at its chest): bef82eed5e. agrunt 91 (raggrab): b66265e36d, and 1/0 in ROUND28 "testfails".
- agrunt 67 and 209 (the grab table): the test's hand, 143 of 149 and 147 of 147 now: ROUND28 "fr_grab".
- `ragdoll_ragtest` 4/5: the test's: ROUND28 "ragtwo" (43/0).
- `ragdoll_stagger` (the backpedal falls, the 8th grunt, the lip): 80/0 on ROUND28 "gunfriction"'s final build. The off
  hand's rare miss stays in the backlog.
- The tutorial's play-through, 34 of 52: the crate and the room 7 rifle in a6ce350f0a (12-12); 52 of 53, all but the
  rope gate, a limit of the mock hand: ROUND28 "yardmaps", s1.
- `vr_physsound.cpp` keeps its own copy of a box test: it is gone (`physsound::surfaceOnSegment` is the shared walk).
- `vr_agarmor_test 5` 23/1: a game fault (a dead grunt's leg), fixed: ROUND28 "fr_rest", "corpseleg".
- `vr_wornpack_test` 11: 25/0 on 12-10 (the backlog's own note).
- `nav_lift_down` (loses "on the lift"): 1/0 since ROUND26 "Lifts: monsters step off at the bottom" (35bef466b6). The
  knight's step off and on at the top stays.
- agshot's output and the outer runner's 0/0: 10/0 (ROUND28 "drill (part 5b)"), and every test has a verdict line
  ("testspeed2").

## 2 and 3. Release prep, flat screen

- `vr_flat_chest_down`: 0.3 or the author's 0. The default is 0 since 803c3406fc (11-06).
- The window's graphics (float scene, tone mapping, grades, bloom): in (vr_flatlook.cpp; ROUND28 "flathdr", and "perf4,
  item 12" on the scene and its look).

## 4 to 8. Navmesh, humanoids, feel, art

- Brushes beyond the world: the cause fixed at its source (ROUND26 "clipstray"); one small check of `vr_nav_toptest`
  stays.
- Flies on corpses and gibs: `vr_amb_flies`, on by default (vr_amb_flies.cpp).
- One model per gun, not one per ammo type: built (archive/ROUND25.md "onemodel"; vr_gunvariants.inc,
  Misc/quakevr/make_gun_variants.py).

## 9. Refactors

- Item 1, clang-format: 0dab545c3a (12-01) and b72dcdfda3, both in `.git-blame-ignore-revs`; the build checks it
  (Misc/quakevr/clang_scope.txt).
- Item 4, the grapple's two reels: one rule, `pmove::grappleReel` (used by `grapplereel` in Quake/game/vr_grapple.cpp).
- The seat and network migration is complete (the backlog's own note). Of its list of tests, these are settled:
  - the held torch over boxes, 2.51 cm: the test's (the torch burnt its holder): ROUND28 "fr_props";
  - the dead ogre's pickup: the test's, `flatgrabthrow` 67/0: ROUND28 "testfails", "testfails2";
  - agrunt 78: out of date: ROUND28 "fr_shots". `mapflameburn` detach: 16/0: "testfails2";
  - Quoth's pose pin: "Yes, keep this hold", pinned anew: ROUND28 "pickkey";
  - `mp_armed`'s combat: 19/0 and 20/0 (ROUND28 "swings2", "modknown"). Its traffic stays in the backlog;
  - the walk through a door's rubble: ROUND28 "doorway" (`geomoddoors` 48/0);
  - the flat sweep's 18 extra failures, matched by batch 23: later full runs sorted the failures anew ("testfails" to
    "testfails3", "seedfails", the kit's NEXT_FAILS.md).

## 10. Big features

- Carved world, stages B and C. PVS: ROUND28 "geomodC". Navmesh: "geomodnav". Remote clients: "geomodD". Client traces:
  "geomodcltrace". Explosions and rubble: "geomodX". Light: "geomodrelight", "carvelight". DEFORMATION.md has it all.
- Discord: the application and its id: shipped, on by default (DISCORD.md).
- Seated holster and pouch zones: built (`vr_*_holster_seated_*`; SEATED.md).
- Standalone Quest: shipped. The native Linux build: made and packaged (LINUX.md); a real headset on it stays open.
- TAA and DLSS on the flat screen, a foveation check on the Quest: TEMPORAL.md 9a, ROUND26 "fovcheck". In the headset:
  open.
- HDR output for flat play: `vr_flat_hdr` (ROUND28 "flathdr" to "flathdr3").
- Multiplayer co-op, joins, voice chat, NAT punch: MULTIPLAYER.md.

## 11. Performance and parked

- Timing runs while other workers build: games and builds wait for an exclusive claim (the kit's slots.sh, timing.sh,
  `run.sh --exclusive`, 12-18).

## 12 to 16 and the architecture follow-up

- 12, the review through 7a8bd41912: all 15 points have a verdict in [the review](REVIEW_NEXT_1212.md) (fixed, or
  measured and left).
- 13: spawn placement and the drill's timings have tests at compile time; what is left moved to section 1.
- 14.1, the doorway walk: ROUND28 "doorway"; the reach of the hand: "seedfails". The mock's rare miss stays.
- 15, the knight slips before its shove at seed 7: its sword slid over its legs; `raggrab` 106/0: ROUND28 "gunfriction".

## Closed the same evening, after the review's fixes

Each checked in the code or in a kept test log.

- **Embedded blades**, `vr_embed_test` 7 and 24: 82/0 and 23/0; the tests' own numbers were at fault (239901c27f,
  9c5186a1ce). **`flatplay`'s hands** 0.84 off, **`flatswim`'s old eye**, **`flat_bodyview`**, **`flatmantle` case 0**,
  `flatthrow`'s "rock": 31/0, 48/0, 10/0, 43/0 and every rock line (ROUND28 "review1222 tests2").
- **Finite water's 0.5 ms** on the main thread: the lookups run in the job (5e1467de82): 0.68 -> 0.26 ms with 37,000 cells.
- **Quest, LRZ lost after the leg holsters**: the setting every trace needed is gone and blending stays on through the opaque
  pass, so LRZ would be lost at the first draw. A new item if it is wanted: opaque draws without GL_BLEND, then a capture.
  The props' think is native (`vr_armedgrunt.cpp`), the sound mix has its own thread ("mixstall").
- **`arena_11`**: 92b735f40b; 60 passes in a row since 12-07. **agrunt 66**: 41 in a row since 12-05.
- **vrtrailer's swing**: 2720577225; 9/0 in 25 runs in a row. **`vr_grass_cut_test`**: 24/0 (12-16) and 29/0 (12-21).
- **Seat 2's rope climb**: a frame's step 0.24 off at most, 0.3 allowed.
- **An enemy takes your dropped gun**: `VR_AG_FindWeapon` looks at every thrown weapon in reach (`vr_agrunt_rearm`, on).
- **Wounded monsters bleed a trail**: `vr_gore_wound_drips`, on (60e88d535a).
- **Formatting; the grapple's reel**: done long before (above, 9).
- **Hexenwail's MAX_ENT_LEAFS and V_RenderView**: an entity over 32 leaves is always sent, so it can't pop;
  `V_RenderView` returns while there is no world.
- GL errors, the brush self test and `drill_test` were in the kit's NEXT_FAILS.md, not here; gone from it too.
