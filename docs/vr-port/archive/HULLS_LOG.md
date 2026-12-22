# Hulls: the log

The measurements a map at a time, the random walks and the first "what to decide" lists (2026-09-29 to 2026-10-08).
Moved here unchanged on 2026-12-22 and not updated since.
The live document is [../HULLS.md](../HULLS.md).

# A smaller player hitbox on unmodified maps

Your notes `vrclimb_2026-09-29_20-06-59` and `20-07-38`: Quake's player box is 32x32x56 units, so you stop 16 units
(0.6 m at Quake VR's scale) from every wall and ledge. You asked how to make it smaller on the maps as they are (no
recompiling), with Quake's collision speed, smoothness and accuracy.

This page lists the ways to do it, with their pros and cons, what I recommend, the prototype that is in the build
(on by default since round 21's "Player hitbox defaults": 16 wide, the compiled hull; shots hit a 24-wide box), and the
numbers.

## Numbers

### Load and trace cost, and agreement with hull 1 (32 box), all 32 id1 maps

`vr_hull_bench 20000 20`, `--exclusive`. "Agree": the 32-wide brush sweep and hull 1 end within 1 unit of each other.
"Hull 1 sooner": hull 1 stops 1+ units earlier (8+ in brackets): clip brushes not recovered. "Brush sooner": the
other way; almost all of them start inside thick solid where hull 1 has empty pockets that no player can reach (the
bench starts moves wherever hull 1 is empty; at every one I checked, every point of the 32 box was inside hull 0's
solid).

| map | build ms (clips) | brushes | clip brushes | hull1 ns | brush32 ns | brush20 ns | agree % | hull1 sooner (8+) | brush sooner (startsolid) | narrow sooner |
|---|---|---|---|---|---|---|---|---|---|---|
| start | 35.0 (26.5) | 1397 | 45 | 229 | 356 | 323 | 100.00 | 0 (0) | 1 (0) | 0 |
| e1m1 | 45.0 (36.8) | 1278 | 30 | 278 | 418 | 360 | 100.00 | 1 (0) | 0 (0) | 0 |
| e1m2 | 43.3 (35.1) | 1392 | 33 | 248 | 362 | 332 | 99.58 | 4 (4) | 80 (87) | 0 |
| e1m3 | 43.0 (33.3) | 1360 | 43 | 262 | 397 | 363 | 99.99 | 0 (0) | 2 (1) | 0 |
| e1m4 | 57.3 (46.9) | 1469 | 83 | 384 | 387 | 361 | 99.94 | 2 (1) | 9 (9) | 0 |
| e1m5 | 37.4 (29.5) | 1271 | 2 | 295 | 270 | 244 | 99.72 | 2 (2) | 55 (59) | 0 |
| e1m6 | 21.2 (14.0) | 1085 | 8 | 174 | 279 | 257 | 99.98 | 0 (0) | 4 (5) | 0 |
| e1m7 | 8.9 (6.4) | 383 | 10 | 138 | 181 | 168 | 99.99 | 2 (1) | 0 (0) | 0 |
| e1m8 | 18.0 (14.4) | 648 | 59 | 144 | 241 | 213 | 100.00 | 1 (1) | 0 (0) | 0 |
| e2m1 | 68.0 (57.7) | 1588 | 7 | 260 | 381 | 357 | 99.99 | 1 (1) | 1 (0) | 0 |
| e2m2 | 74.3 (63.4) | 1741 | 47 | 308 | 443 | 410 | 99.97 | 4 (4) | 1 (0) | 0 |
| e2m3 | 68.8 (58.7) | 1657 | 70 | 205 | 358 | 334 | 99.99 | 1 (0) | 1 (0) | 0 |
| e2m4 | 69.3 (59.1) | 1672 | 58 | 276 | 352 | 322 | 99.99 | 0 (0) | 2 (0) | 0 |
| e2m5 | 44.6 (36.1) | 1320 | 47 | 195 | 285 | 254 | 99.98 | 3 (2) | 0 (0) | 0 |
| e2m6 | 39.2 (30.0) | 1518 | 34 | 208 | 285 | 260 | 100.00 | 1 (1) | 0 (0) | 0 |
| e2m7 | 51.8 (41.6) | 1577 | 54 | 276 | 365 | 341 | 99.94 | 3 (2) | 10 (10) | 0 |
| e3m1 | 62.6 (53.7) | 1293 | 23 | 213 | 334 | 321 | 99.91 | 4 (4) | 14 (17) | 0 |
| e3m2 | 23.3 (17.1) | 994 | 2 | 185 | 264 | 237 | 100.00 | 1 (1) | 0 (0) | 0 |
| e3m3 | 27.8 (21.0) | 1136 | 15 | 216 | 325 | 298 | 99.99 | 1 (1) | 1 (0) | 0 |
| e3m4 | 55.6 (45.0) | 1634 | 11 | 214 | 349 | 312 | 99.99 | 0 (0) | 2 (0) | 0 |
| e3m5 | 97.9 (85.9) | 1718 | 38 | 214 | 388 | 354 | 99.99 | 2 (2) | 0 (0) | 0 |
| e3m6 | 45.6 (35.5) | 1732 | 15 | 183 | 270 | 249 | 99.48 | 6 (4) | 97 (100) | 0 |
| e3m7 | 33.4 (25.3) | 1380 | 6 | 216 | 372 | 330 | 100.00 | 0 (0) | 0 (0) | 0 |
| e4m1 | 44.2 (34.3) | 1424 | 19 | 471 | 364 | 326 | 99.97 | 0 (0) | 5 (2) | 0 |
| e4m2 | 56.0 (48.1) | 1044 | 81 | 222 | 338 | 299 | 99.86 | 26 (19) | 1 (0) | 0 |
| e4m3 | 45.8 (37.7) | 1175 | 72 | 249 | 359 | 332 | 99.98 | 3 (3) | 1 (0) | 0 |
| e4m4 | 54.1 (45.7) | 1237 | 263 | 209 | 343 | 333 | 99.95 | 9 (7) | 0 (0) | 0 |
| e4m5 | 38.5 (30.5) | 1105 | 69 | 200 | 297 | 268 | 100.00 | 1 (1) | 0 (0) | 0 |
| e4m6 | 35.9 (29.4) | 903 | 22 | 248 | 297 | 271 | 99.98 | 1 (1) | 2 (0) | 0 |
| e4m7 | 83.9 (71.8) | 1554 | 68 | 382 | 405 | 378 | 99.70 | 4 (4) | 56 (60) | 0 |
| e4m8 | 44.7 (36.3) | 1167 | 83 | 201 | 289 | 272 | 99.97 | 3 (3) | 4 (5) | 0 |
| end | 11.4 (8.0) | 376 | 0 | 126 | 216 | 192 | 100.00 | 0 (0) | 0 (0) | 0 |

Mean over the 32 maps: build 46.4 ms, hull1 238 ns, brush32 330 ns (x1.39), brush20 302 ns (x1.27)

### Random walk (stuck and fall-through)

`vr_hull_walktest 90 11` on a fresh load of each map, `god; notarget`, at Quake's hull (32) and at 20 and 16 wide:
about 90 seconds and 20000 units of running into walls, corners, stairs, slopes and ledges on each, and 16-19 drops
somewhere random (half of them next to a door, lift, train or button). Nothing stuck in the map, nothing inside a
wall, nothing outside the map.

| map | width | frames | units walked | hops | stuck in the map | in monsters | embedded | outside |
|---|---|---|---|---|---|---|---|---|
| e1m1 | 32 | 5620 | 19164 | 17 | 0 | 0 | 0 | 0 |
| e1m2 | 32 | 5624 | 23328 | 17 | 0 | 0 | 0 | 0 |
| e1m3 | 32 | 5623 | 19882 | 17 | 0 | 0 | 0 | 0 |
| e2m2 | 32 | 5623 | 12832 | 18 | 0 | 0 | 0 | 0 |
| e3m3 | 32 | 5623 | 17288 | 18 | 0 | 0 | 0 | 0 |
| e4m3 | 32 | 5625 | 18902 | 17 | 0 | 0 | 0 | 0 |
| e4m7 | 32 | 5622 | 18839 | 18 | 0 | 0 | 0 | 0 |
| e1m1 | 20 | 5436 | 21804 | 16 | 0 | 0 | 0 | 0 |
| e1m2 | 20 | 5265 | 21243 | 17 | 0 | 0 | 0 | 0 |
| e1m3 | 20 | 5623 | 18074 | 17 | 0 | 0 | 0 | 0 |
| e2m2 | 20 | 5624 | 17912 | 18 | 0 | 0 | 0 | 0 |
| e3m3 | 20 | 5624 | 19255 | 18 | 0 | 0 | 0 | 0 |
| e4m3 | 20 | 5436 | 19854 | 18 | 0 | 0 | 0 | 0 |
| e4m7 | 20 | 5461 | 20810 | 19 | 0 | 0 | 0 | 0 |
| e1m1 | 16 | 5617 | 20002 | 18 | 0 | 0 | 0 | 0 |
| e1m2 | 16 | 5017 | 21361 | 16 | 0 | 0 | 0 | 0 |
| e1m3 | 16 | 5622 | 19454 | 16 | 0 | 0 | 0 | 0 |
| e2m2 | 16 | 5622 | 18755 | 18 | 0 | 0 | 0 | 0 |
| e3m3 | 16 | 5620 | 17648 | 18 | 0 | 0 | 0 | 0 |
| e4m3 | 16 | 5388 | 17431 | 18 | 0 | 0 | 0 | 0 |
| e4m7 | 16 | 5502 | 22446 | 19 | 0 | 0 | 0 | 0 |

An earlier run (before the fix to Quake 2's fraction above) found the sloped-wall case in e4m3 at 20 wide. It also put
the player inside a monster's box twice at 16 wide (an ogre in e1m2, a shambler in e2m2), never at 32. My guess, not
checked: the player's box against entities stays 32 wide, so at 16 wide it reaches 8 units into walls, and through a
thin wall or grate into a monster standing behind it. Round 2 narrows the box against entities too (above).

### Round 2: both methods at 16 wide, all 32 id1 maps

`vr_hull_bench 20000 16`, one `--exclusive` run. "B build": the brushes (both methods need them). "A build": compiling
the world's hull for the 16 box on top of that. "A32 vs hull1": the hull compiled for Quake's own box against qbsp's
hull 1 (within a unit along the move). "A16 vs B16": the two methods at 16 (moves more than a unit apart, and moves
whose start one calls solid and the other not).

| map | B build ms | A build ms (16) | A nodes (16) / hulls 1-2 clipnodes | A KB | hull1 ns | B16 ns | A16 ns | A32 vs hull1 % | A16 vs B16 % (apart, startsolid) |
|---|---|---|---|---|---|---|---|---|---|
| start | 35.4 | 86.9 | 8726 / 5326 | 173 | 227 | 305 | 267 | 99.99 | 100.00 (1, 0) |
| e1m1 | 45.4 | 81.6 | 8476 / 5408 | 173 | 259 | 337 | 274 | 99.99 | 99.98 (4, 0) |
| e1m2 | 43.8 | 91.2 | 9076 / 8148 | 173 | 254 | 312 | 276 | 99.56 | 99.94 (11, 0) |
| e1m3 | 44.5 | 114.5 | 11306 / 5858 | 189 | 274 | 343 | 272 | 100.00 | 99.98 (4, 0) |
| e1m4 | 60.8 | 120.1 | 12410 / 6948 | 284 | 381 | 333 | 278 | 99.94 | 100.00 (1, 0) |
| e1m5 | 37.5 | 79.7 | 7810 / 5303 | 142 | 294 | 217 | 223 | 99.72 | 99.97 (6, 0) |
| e1m6 | 19.3 | 47.2 | 4474 / 4152 | 77 | 175 | 230 | 230 | 99.98 | 100.00 (0, 0) |
| e1m7 | 9.0 | 17.5 | 1894 / 1907 | 37 | 139 | 141 | 155 | 99.99 | 100.00 (1, 0) |
| e1m8 | 18.2 | 32.6 | 3589 / 3120 | 56 | 138 | 174 | 162 | 100.00 | 99.99 (2, 0) |
| e2m1 | 66.1 | 117.0 | 11522 / 6117 | 173 | 261 | 337 | 276 | 100.00 | 100.00 (0, 0) |
| e2m2 | 76.2 | 169.5 | 15401 / 6710 | 284 | 310 | 342 | 301 | 99.98 | 100.00 (0, 0) |
| e2m3 | 71.1 | 135.5 | 13580 / 7260 | 260 | 207 | 312 | 265 | 99.99 | 100.00 (1, 0) |
| e2m4 | 66.9 | 117.4 | 11249 / 7702 | 173 | 264 | 280 | 260 | 99.98 | 99.99 (2, 0) |
| e2m5 | 43.4 | 90.0 | 9374 / 6687 | 173 | 192 | 227 | 228 | 99.98 | 99.98 (3, 0) |
| e2m6 | 41.4 | 111.9 | 11309 / 6161 | 173 | 214 | 240 | 262 | 100.00 | 100.00 (0, 0) |
| e2m7 | 54.7 | 126.5 | 12129 / 6113 | 189 | 298 | 321 | 288 | 99.94 | 99.97 (6, 0) |
| e3m1 | 60.6 | 84.2 | 8528 / 6170 | 173 | 218 | 292 | 249 | 99.90 | 99.97 (6, 0) |
| e3m2 | 23.5 | 43.6 | 4004 / 3988 | 77 | 191 | 206 | 223 | 100.00 | 100.00 (1, 0) |
| e3m3 | 27.7 | 64.7 | 6757 / 3996 | 116 | 217 | 272 | 271 | 99.99 | 99.99 (2, 0) |
| e3m4 | 54.0 | 91.0 | 9828 / 7472 | 163 | 211 | 275 | 265 | 100.00 | 100.00 (1, 0) |
| e3m5 | 100.4 | 156.4 | 14799 / 8081 | 260 | 211 | 330 | 250 | 100.00 | 100.00 (1, 0) |
| e3m6 | 47.3 | 110.1 | 10270 / 6462 | 189 | 185 | 225 | 221 | 99.50 | 99.95 (9, 0) |
| e3m7 | 34.5 | 86.3 | 8301 / 3905 | 163 | 204 | 315 | 264 | 100.00 | 100.00 (0, 0) |
| e4m1 | 48.6 | 92.4 | 9086 / 5656 | 173 | 444 | 303 | 241 | 99.97 | 100.00 (0, 0) |
| e4m2 | 40.1 | 65.6 | 7704 / 6035 | 126 | 218 | 280 | 258 | 99.88 | 100.00 (1, 0) |
| e4m3 | 45.5 | 77.0 | 7991 / 6168 | 126 | 257 | 346 | 270 | 99.99 | 99.98 (3, 0) |
| e4m4 | 56.1 | 110.9 | 11371 / 7446 | 189 | 224 | 296 | 244 | 99.95 | 100.00 (1, 0) |
| e4m5 | 38.8 | 74.1 | 8513 / 7561 | 173 | 204 | 244 | 266 | 100.00 | 99.99 (2, 0) |
| e4m6 | 37.2 | 55.7 | 6398 / 5486 | 116 | 238 | 239 | 261 | 99.99 | 99.98 (4, 0) |
| e4m7 | 87.0 | 133.1 | 13257 / 7640 | 260 | 377 | 342 | 293 | 99.69 | 100.00 (1, 0) |
| e4m8 | 43.4 | 77.0 | 8320 / 6157 | 173 | 201 | 242 | 266 | 99.96 | 100.00 (1, 0) |
| end | 11.2 | 26.8 | 2951 / 2038 | 63 | 123 | 166 | 169 | 100.00 | 100.00 (1, 0) |

Mean over 32 maps: B build 46.5 ms, A build 90.2 ms, A 165 KB, hull1 238 ns, B16 276 ns, A16 251 ns, A32 254 ns; A32 vs hull1 99.93%, A16 vs B16 99.99%; max A build 169.5 ms

### Round 2: how close the box gets (vr_hull_approach)

The gap from the player's centre to the surface it stopped at, straight on (45 degrees: the box's corner, x1.41).
Both methods gave the same numbers.

| what | Quake (32) | 16 | 20 |
|---|---|---|---|
| e1m1's walls round the start (worldspawn) | 16 | 8.00 | 10.00 |
| a door (e1m2, `*2`) | 16 | 8.00 | 10.00 |
| a grunt (the player moving; e1m1, e1m2) | 16 | 8.00 | 10.00 |
| a dog moved into the player (e1m1) | 16 | 8.00 | 10.00 |
| vrfiringrange's monster panels (`vr_spawnpanel.bsp`), their side and front | 16 | 8.00 | 10.00 |
| the "dummy attacks" panel (`vr_panel_north.bsp`) | 16 | 8.00 | 10.00 |
| a monster button (`vr_spawnbutton.bsp`) | 16 | 8.00 | 10.00 |
| an explosive box (`misc_explobox`, a solid box) | 16 | 8.00 | 10.00 |
| an item (`item_shells`: a trigger) | touched at 16 | touched at 16 | touched at 16 |

### Round 2: random walks at 16

`vr_hull_walktest 90 11` with `god; notarget`, `vr_fixed_frames 1`, both methods, the entities at 16 too: 6481 frames
and 12000-25000 units walked each, 16-20 hops (half of them next to doors, lifts, trains and buttons).

| map | A: stuck / in monsters / embedded / outside | B: the same |
|---|---|---|
| e1m1 | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |
| e1m2 | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |
| e1m3 | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |
| e2m2 | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |
| e3m3 | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |
| e4m3 | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |
| e4m7 | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |

(e1m2 and e2m2 again with the entities at 32, the first prototype's setup: 0 as well.)

### Round 2: the cost a frame

e1m1, a 30 s random walk each, `vr_profile_detail 2`, `--exclusive`: the server's traces took 0.012 ms a frame with
Quake's hull 1, 0.015 with B at 16 and 0.015 with A at 16 (29 traces and 66-73 hull traces a frame; physics 0.020 against
0.021 ms). Neither method allocates while tracing; the builds do (at load, or when the width or method changes).

## What to decide

1. **Width.** 20 is my suggestion to try first (10 units from walls instead of 16: 0.38 m instead of 0.61 m). 16 fits
   through 16-unit gaps and puts you 0.3 m from walls. 8 and 12 are there to try; below 16 the box is narrower than
   many of Quake's gaps (bars, grates, windows) were made to stop.
2. **Height.** Kept at hull 1's 56 standing; crouched, lower (2026-10-08: "Crouching" above). Before that: the same
   machinery can make it follow the headset (crouching under things), but
   QuakeC and the maps assume 56 in places (doorways, vents); a separate decision.
3. **The player's box against monsters and players** (round 2): narrowed by default, the same width both ways
   (Width Against Them, per category). Decided (round 21): shots and missiles hit a 24-wide box (Width Shots Hit);
   melee and splash go by distance; item pickups keep Quake's 32 box.
4. **Clip brushes.** Accept the heuristic's residue, or add the hull 1 fallback (a second trace).
5. **Monsters.** Round 3 ("Monsters" below): per class (Movement > Monster Hitbox, on by default since 2026-09-30).
6. **Method.** A (the compiled hull) is the default: Quake's own trace, a little faster, 90 ms more at load (170 at
   most). B stays selectable for comparing.
7. **On by default?** Decided (round 21, NOTES.md e1m1_2026-09-30_02-19-27, e1m3_2026-09-30_02-34-01): 16 wide with
   the compiled hull is the default (config 51 moves a config's old 0 to 16). The load-time build (B's brushes and A's
   hull: 137 ms on average, 257 at most on id's maps) could move to a worker thread before it is on by default.

`MOVE_HITMODEL_MELEE`, so a hand passing a live monster's box without touching its model finds the corpse behind).

### Numbers

`vr_mhull_walktest` (Monster Hitbox page: Monster Walk, Monster Patrol) on 24 id maps (e1m1-e1m6, e2m1-e2m6, e3m1-e3m5,
e4m1-e4m7), fresh loads, `god; notarget`, three settings: **off** (Quake's hulls), **box** (on, Its Box: the default
widths), **narrow** (on, every hull 1 class 16 and every hull 2 class 32, bodies and ledges at those widths too: the
risky end). Random walk: each monster's AI stopped and `movetogoal` (16 units a tenth of a second) sent to a floor spot
96-384 units away in a random direction, a new one on arrival or after 8 s, 60 s a map. Patrol: their own AI, 45 s a
map. Stuck: 2-second spells moving under 16 units; drops: 20 units lower in a tenth of a second; in solid: tenths of a
second their box (as they move with it) is in something; goals: spots reached of those given.

Random walk (off / box / narrow; the widths against walls in the second column):

| Class (monsters) | Walls | Stuck | Drops | In solid | Goals reached |
|---|---|---|---|---|---|
| Ogre (192) | 64 / 40 / 32 | 430 / 363 / 309 | 37 / 49 / 43 | 54 / 2 / 5 | 51% / 62% / 63% |
| Zombie (192) | 32 / 32 / 16 | 898 / 828 / 759 | 0 / 0 / 3 | 6608 / 6609 / 6609 | 54% / 56% / 56% |
| Fiend (108) | 32 / 32 / 16 | 189 / 167 / 136 | 372 / 373 / 145 | 604 / 598 / 598 | 71% / 73% / 72% |
| Grunt (102) | 32 / 24 / 16 | 110 / 89 / 93 | 16 / 16 / 16 | 3 / 0 / 0 | 72% / 75% / 75% |
| Knight (96) | 32 / 24 / 16 | 90 / 104 / 52 | 0 / 11 / 7 | 3 / 2 / 1 | 73% / 75% / 76% |
| Scrag (94) | 32 / 24 / 16 | 249 / 190 / 180 | 0 / 0 / 0 | 1236 / 778 / 11 | 65% / 66% / 66% |
| Death Knight (90) | 32 / 24 / 16 | 124 / 96 / 86 | 37 / 22 / 22 | 0 / 0 / 2 | 71% / 73% / 74% |
| Spawn (54) | 32 / 24 / 16 | 131 / 118 / 93 | 60 / 54 / 62 | 0 / 15 / 0 | 74% / 73% / 75% |
| Enforcer (48) | 32 / 28 / 16 | 153 / 136 / 82 | 0 / 0 / 0 | 1 / 1 / 8 | 62% / 61% / 60% |
| Rotfish (32) | 32 / 32 / 16 | 18 / 23 / 11 | 0 / 0 / 0 | 11 / 11 / 5 | 85% / 82% / 88% |
| Vore (25) | 64 / 64 / 32 | 116 / 99 / 37 | 121 / 76 / 26 | 338 / 352 / 1 | 51% / 56% / 70% |
| Rottweiler (21) | 32 / 24 / 16 | 19 / 23 / 16 | 0 / 0 / 0 | 8 / 1 / 0 | 74% / 73% / 73% |
| Shambler (15) | 64 / 64 / 32 | 20 / 25 / 40 | 13 / 11 / 11 | 0 / 0 / 0 | 61% / 58% / 72% |
| All (1069) | | 2547 / 2261 / 1894 | 656 / 612 / 335 | 8866 / 8369 / 7240 | 65% / 68% / 69% |

Zombies, fiends and rotfish keep Quake's width at "box" (their boxes are 32; some zombies' are 24); the differences
there are the other monsters around them. Most zombie "in solid" are the crucified ones, in their walls on purpose; the
fiends' are the same in all three. Off, ogres are "in solid" because hull 2 puts their feet 2 units into the floor
(they move anyway, as traces starting in solid do); scrags fly into walls with hull 1 (their origins embedded in the
world: 1140 / 751 / 6). Walkers' origins were never in a wall, and nothing ended outside the map, in any of the three.

Patrol (their own AI; corners reached, off / box / narrow): every class reached the same corners within 1-5 (Ogre, 35
patrolling: 171 / 174 / 174; Fiend 31: 273 / 272 / 273; Grunt 42: 151 / 151 / 151; Knight 30: 175 / 176 / 176; Death
Knight 33: 181 / 181 / 181; Scrag 23: 118 / 119 / 120; the rest 0-78 each, equal), no drops in any, stuck the same or
fewer (ogres 87 / 50 / 57; shamblers 5 / 5 / 21 at narrow), in solid fewer (ogres 11705 / 900 / 900: hull 2's floor
overlap again).

Cost: the monsters' hulls at Its Box take 186 ms to compile on average when a map loads (361 ms at most, maps with all
three sizes), 312 KB (568 KB at most); narrow (one size besides the player's) 84 ms and 138 KB. A trace costs what the
player's does (Quake's own `SV_RecursiveHullCheck`). With the setting off: nothing compiled, one test a move.

### What to decide

1. **On by default?** The numbers say Its Box is as safe as Quake's hulls: goals reached 65% to 68%, stuck 11% fewer,
   drops about even (656 to 612; knights 0 to 11, death knights 37 to 22, vores 121 to 76), patrols the same. The cost
   is the load, 186 ms more on average. My suggestion: on, at Its Box, once you've watched ogres and grunts along walls
   and in corridors in VR (the visual risk: arms and weapons sticking out of the box now go into walls a little, as
   they already do at corners). The enforcer's 28 could round down to 24 to share the grunts' hull (a third of the load).
2. **Narrower than their boxes** (a class below Its Box): there to try; at 16/32 the walks were fine too (fewer stuck,
   fewer drops), but a dog or a fiend at 16 puts half its body into walls, and bodies meet the narrower box.
3. **Height.** Kept at Quake's (56, 88): a dog's box is 40 tall but it still can't go under 56. Following the box's
   height is one more setting away, but maps were made for 56 and 88.
