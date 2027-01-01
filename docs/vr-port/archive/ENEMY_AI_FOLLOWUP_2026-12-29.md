# Enemy AI follow-up, 29 December 2026

This tracks the [26 review findings](ENEMY_AI_REVIEW_2026-12-29.md) in the shared Windows checkout. The development Release executable with tests is in `build/win-ai`. It was built with the release preset and no compiler cache. Other changes were in progress on the same checkout.

## Implementation and coverage

| Finding | What changed | Evidence |
| --- | --- | --- |
| 1 | Keep discovery staggered. Recheck a live suspect separately, guard client lifetime and avoid crediting the same observation twice. | Co-op scene 102, two through four local seats and two network clients |
| 2 | Publish cached and worker-built meshes at the server boundary. Use the same final insertion order and refresh mover flags on publication. Cache version 9 also regenerates meshes with exact Detour tree sizes. Diagnostics no longer join builds. | Scene 125 compares mesh hash, path hash and blocked count |
| 3 | Suppress listen-client pose reads in multiplayer weapon, arm and disarm queries. Keep single-player pose support and borrow the drawn mesh for the duration of a vertex query. | Source review and single-player shot tests. Camera and seat permutations remain untested |
| 4 | Probe a short navigation step without linking. Restore rejected state before any trigger touch. Stop a committed stride on a drop, death or relocation. | Scene 141 uses real damage and teleport touches on rejected and committed steps |
| 5 | Share a normalized perpendicular beam offset across the four lightning implementations, including vertical and degenerate rays. | Shot test 50 checks direction and length |
| 6 | Evaluate blast safety and draw lightning using the muzzle and direction resolved by the firing hand. | Test 296 compares predicted and final rocket impact against cover, then fires once when clear |
| 7 | Restrict a shove to the current enemy when engaged. Recheck physical obstruction at impact. | Source review |
| 8 | Release the owned marker when sight returns, even if a sound reset the trail phase. | Trail case 125 exercises pursuit and expiry. The exact sound race remains untested |
| 9 | Preserve the patrol corner and pause deadline through alerts, restore the walking goal after enemy death and avoid erasing the path on timeout. | Scenes 138–140 resume an alert and combat across saves, then verify the restored path and pause |
| 10 | Require vertical proximity for investigation and return. Keep horizontal steering separate. | Scene 140 checks a target and a post 128 units directly overhead |
| 11 | Key lean timing and concurrent lamp evidence by entity lifetime and player. | Scenes 135–137 check simultaneous lamps, refresh and expiry, then reconnect a guest in the same slot |
| 12 | Use the stealth sight path for eligible Arcane Dimensions player targets. Allow mesh steering after the mod's movement restrictions. | AD stress workload |
| 13 | Consume Armagon's straight-run request on entry, including early exits. | Source review |
| 14 | Stream mover polygon matches through Detour's query callback. | A synthetic map-sized sweep checks every polygon against the tile inventory. Scene 131 rides both E1M1 lifts |
| 15 | Discard corridors, link state and search history when the hull class changes. | Source review |
| 16 | Normalize yaw differences, repair the southwest diagonal and restore flags and support on a rejected turn. | Base and AD movement workloads |
| 17 | Apply armed backstep speed once. | Source review |
| 18 | Distinguish built, empty and failed tiles. Retain the saved original, allocate before removal, count retries and requeue failures. Detour validates replacement tiles before releasing the current one. | Obstacle batches plus an isolated allocation failure, rejected replacement and successful retry in vr_nav_tileretry_test |
| 19 | Resolve dead, freed and invalid charmer targets before launcher retreat. | Source review |
| 20 | Respect friendly-fire decisions at the eye and muzzle, preserve physical cover and reuse a release for the same blocker for 0.4 seconds. | Scene 63 sets and verifies each phase synchronously and requires real careless hits |
| 21 | Compare the Lance's clip with the weapon's shot cost on recovery and selection. | Source review |
| 22 | Resolve beam damage before graze alerts and exclude the direct victims. | Shot suite exercises lightning. Sneak damage and penetrating Lance cases remain untested |
| 23 | Transform lead velocity through gates and honor the water toggle on the terminal beam segment. | Source review |
| 24 | Score dropped weapons without taking them. Revalidate the chosen weapon and trace to it before the hand transfer. | Scene 20 follows the magazine before and after removing a wall |
| 25 | Record confirmed player sightings at acquisition, distinguish goal reasons and reject unseen player fallback from the route stack. | Scene 19 tests the doorway chase |
| 26 | Recompute movement from held keys and current precision each tick. Clear both triggers on freeze. | Scene 20 checks a held forward key across a precision change |

## Hot paths and cleanup

- Reuse small body and contact arrays per physics island slot. Retention is bounded at eight body indices and sixteen contact links per unused slot. World teardown visits all slots.
- Share the server's per-frame player list across armed interactions. Scan pellet candidates once for two independent results, exact blocks and padded disarm hits. Keep nested hearing searches local and share the source rays of world noises.
- Inline short paths, reuse search buffers and memoize repeated whole-path checks within a tick. Validate corridors after tile changes using per-class owner lists. Scoped enums describe traversal phases and step actions.
- Remove redundant ogre and pistol conditions, dead bottom-check counters, unused obstacle rotation state, the unused detour write, the listener-chain builder and the obsolete guest shutdown command. Keep reserved field and function positions. Gate test-only helpers with the existing test build switch.
- Three small build fixes were needed in files under concurrent development. The Vulkan pacer uses a direct minimum expression, the lighting scratch member list includes its byte buffer and the shadow test command wraps its lambda in parentheses so initializer commas survive macro expansion.

## Benchmark results

Each row covers 1,152 frames with fixed 90 Hz simulation, mock VR at 256 × 256 per eye, seed 7, no sound and no navigation cache. For each map the pre-existing `win-release` executable ran immediately before the updated `win-ai` build. Both were no-LTO development builds in a shared, changing checkout. The captures use the suffixes `_control` and `_paired` in `trail/quakevr/profile/bench`. Frame times and server times are in milliseconds. Heap counts are main-thread requests per frame.

| Scene | Alive | Mean | p95 | p99 | Max | Frames >33 ms | Server mean | Heap mean | Heap p99 |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| E4M7 control | 79 → 65 | 2.061 | 3.590 | 4.398 | 6.694 | 0 | 1.326 | 4.026 | 28 |
| E4M7 updated | 79 → 65 | 2.073 | 3.484 | 3.925 | 8.273 | 0 | 1.333 | 3.377 | 15 |
| ad_tears control | 519 → 468 | 14.277 | 37.056 | 49.541 | 71.566 | 76 | 12.284 | 38.792 | 274 |
| ad_tears updated | 518 → 462 | 15.272 | 39.370 | 51.211 | 67.874 | 93 | 13.179 | 18.535 | 244 |

Mean allocation counts dropped 16% and 52%. E4M7 p99 improved by 11% with a higher worst frame. The crowded AD run got slower on average and at p99. Its server alone exceeded the entire 11.11 ms budget for 90 Hz. There is no general frame-rate win established here.

The AD counters are cumulative. The worst navigation application (6.24 ms control, 10.97 ms updated) and a 395 ms worker wait in the updated run were already recorded by frame 364, before timing began. These remain startup hitch risks. Across the next 1,160 frames, obstacle application took 2.81 vs 7.91 ms **in total** across 8 vs 16 batches, with 9.77 vs 33.05 ms of deadline waits. Physics contacts and held weapon updates remain higher priorities for sustained frame time. Changing the publication frame according to worker readiness would risk reintroducing finding 2.

I repeated AD with the updated executable first (`_reverse_win-ai` then `_reverse_win-release`). Comparing control to updated, allocations fell from 38.78 to 18.36 per frame, mean frame time rose from 19.78 to 20.17 ms and p99 rose from 53.29 to 63.14 ms. Frames over 33 ms fell from 254 to 103. Both paired comparisons showed worse AD p99, even though the direction of the hitch count changed.

Combat outcomes differed in AD and other builds and games were running on this machine. Two additional updated AD captures (`_final`, `_repeat`) had p99 values of 33.67 and 41.24 ms with 12 and 32 frames over 33 ms. The original review measured 39.16 ms and 30 frames. An earlier intermediate build under contention reached 66.42 ms. The spread makes it unsafe to attribute individual timing differences to a single change.

Separate instrumented AD runs recorded 7,659 allocation requests in 300 frames before the changes and 1,298 and 1,114 after, with requested bytes falling from 3.80 MB to 1.27 and 1.25 MB. Most remaining requests came from growth of physics contact storage. The path search made fewer requests (46 to 23) but reserved more bytes (117,108 to 246,296). Inclusive `VR_AG_PropThink` cost in the separate tick profiles fell from 4.45 to 2.79 ms per tick. New high-water marks and first use can still allocate.

## Regression results

The local suite exercised 17 scenarios. Tests ran across development builds during the changes. The two-player network and shot suites ran separately.

| Scene | Result |
| --- | --- |
| Flat split-screen co-op, E1M1, test 102 | All six checks passed for each seat count. Guest and host detection took 1.01 / 1.21 s for both two and three seats and 1.11 / 1.11 s for four. In the original four-seat run one detection took 4.51 s and the other timed out. |
| Listen server and one remote client, loopback | Six checks passed per pairing. Guest / host times were 1.11 / 1.11 s with two mock headsets, 1.11 / 1.20 s with a flat guest and 1.11 / 1.11 s with a flat host. |
| Dedicated server, two mock clients, loopback | Six checks passed. Guest / host roles took 1.00 / 1.11 s. |
| Single-player E1M1, test 125 | Cache off, cache enabled, warm read and early diagnostic in both modes matched mesh `4dcc102810c8b8f9`, path `564c56337be1e4bf` and 222 blocked polygons. The pursuer came within 6 units in 16 steps and gave up after 15.01 s. |
| Armed enemies, vrtesthall | Shot suite 50 passed 14/14. Friendly fire 63 passed 3/3 in each mode. Careless vs careful hits were 19 vs 0 in mock VR and 24 vs 0 flat. Careful shooters still dealt 190.1 and 164.8 damage to the intended target. |
| Deathmatch E1M1, tests 19 and 20 | The combined replay caught a fixture issue. The launcher dropped down a ramp so a dynamic waypoint from the previous chase could be closer than the test waypoint. Positioning the last waypoint at standing height fixed this. In both modes the bot reached the doorway target in 268 frames, halved speed on a held key and picked up the launcher in 111 frames using waypoints with no mesh fallback. |

## Integrated save and navigation checks

Use a private base for the runner. It writes and replaces `qvr_*.sav` test saves. In both
flatscreen and mock VR, a pursuit saved 115 units before its last sighting resumed within
3 units of it. The original save writer dropped global vectors marked for saving. The
converted code stores them as single vectors without individual X, Y and Z entries.
The writer now uses the existing vector representation, including explicit zeroes.
Existing saves load as before. They cannot recover values omitted when they were written.

The other saves cover an investigation through its return to idle, the transition from
patrol to combat, a moving lift with both riders and a guard approaching a dropped shotgun.
The guard recovers the original magazine with eight rounds. The lift test draws the scene,
checks an actual mid-ascent save and measures both lifts in both directions. The server
keeps the deck visible while boarding even where the eye's visibility set misses it.
The feet and flatscreen camera now follow deck motion separately from stair smoothing.

The mover test compares a deliberately capped query with `visitMoverPolys` on the same
map. In the seeded E1M1 pursuit, the 128-entry query truncated. The streamed query first
returned 3,108 references for 2,973 ground polygons. Each of the 135 tiles included an
extra zero-filled tree node that repeated its first polygon. Storing exactly `2N - 1`
nodes for N leaves restores a one-to-one match. A failed tree allocation aborts the new
tile and retains the old one for retry.

## Reproduction

Run [ai_regression.py](../../../Misc/quakevr/multiplayer/ai_regression.py) with `python Misc/quakevr/multiplayer/ai_regression.py build/win-ai/ironwail.exe <private-basedir>` and an idle test install containing registered id1 data and quakevr assets including vrtesthall. It writes named logs, restores autoexec and fails on missing verdicts. Start with an empty navigation cache to exercise first population. The [multiplayer shell fixture](../../../Misc/quakevr/multiplayer/stealth_mp_test.sh) drives the guest lamp and exit from the guest. The initial review has the stress commands.

Local evidence lives under `scratch/ai-review-0afb6d36`. See `verified.log` for the local suite and `verify-bots.log` for the rerun after adding the combined case and correcting the waypoint. See `coop2/fullshot.log`, `coop2/after-online.log`, `coop2/mixed-guest.log`, `coop2/mixed-host.log` and `trail/dedic3.log` for the other scenarios. The local script does not launch network peers.

The tests use software headset input and local UDP. Physical VR, standalone Quest, real WAN conditions and exhaustive campaign combinations remain unverified. A scenario pass only establishes the behavior it asserts.

## Integrated stress replay

Run [ai_bench.py](../../../Misc/quakevr/multiplayer/ai_bench.py) against a private game install with
registered data and Arcane Dimensions. Each map runs for 1,152 frames with seed 7, a 90 Hz
simulation, mock VR and no navigation disk cache. Both profilers run independently of the timed
capture. The tick sample covers the first 280 ticks. Allocation tracing covers the full window.

```powershell
python Misc/quakevr/multiplayer/ai_bench.py build/win-release/ironwail.exe <private-basedir> --label integrated --profile
```

Use `--maps e4m7` for the base game alone. The console logs stay under the private base and
`quakevr/profile/bench/*.summary.json` contains frame and server percentiles, heap demand, slow
frames and navigation waits. The worst navigation wait counter includes map loading. The count and
sum subtract the sample taken before the timed window. Keep runs on the same machine and reverse
the executable order in the second pair.

The Windows comparison below ran the integrated baseline and the changes through `5e2d15c6ee`
in the order A, B, B, A. Each row is a separate run. E4M7 went from 79 to 65 live monsters in all
four runs and ad_tears from 518 to 462. Times are milliseconds. Requests are on the main thread.

| Scene | Build | Mean | p95 | p99 | Worst | Server mean | Requests/frame | Peak requests | Navigation waits, total ms |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| E4M7 | A | 1.318 | 2.372 | 2.855 | 6.170 | 0.905 | 5.19 | 610 | 3.54 |
| E4M7 | B | 1.295 | 2.292 | 3.311 | 14.868 | 0.895 | 4.40 | 592 | 7.95 |
| E4M7 | B | 1.340 | 2.474 | 3.038 | 4.934 | 0.915 | 4.40 | 592 | 3.93 |
| E4M7 | A | 1.293 | 2.320 | 3.156 | 10.621 | 0.893 | 5.24 | 610 | 0.29 |
| ad_tears | A | 11.700 | 23.030 | 31.318 | 48.391 | 9.943 | 18.39 | 2,217 | 25.43 |
| ad_tears | B | 11.366 | 22.642 | 28.033 | 53.725 | 9.622 | 12.54 | 556 | 20.42 |
| ad_tears | B | 11.320 | 22.112 | 28.726 | 44.815 | 9.575 | 12.28 | 552 | 21.28 |
| ad_tears | A | 11.663 | 22.814 | 28.923 | 63.386 | 9.911 | 18.19 | 2,218 | 20.16 |

The AD mean and p99 improved in both pairs. E4M7 frame times were mixed. The AD stress case
still exceeds 11.11 ms even on average. These are CPU measurements with mock inputs.
A separate replay produced different start and end counts (520 to 463), so verify the counts
before interpreting small differences.

- The largest allocation burst came from building hulls for dormant trains. Preparing small trains
  at load removed both builds during the measured fight. Preparing two trains with over 1,000 brushes
  each added more than a second to loading. The 64-brush limit kept that stage at 113 ms vs 112 ms
  before the change.
- Triangle storage is reserved on a held mesh cache miss. Box3D recycles up to 128 empty triangle
  buffers per world. Trigger queries use contiguous linked boxes and skip hand tests for props.
  The trigger check itself took 1.08 vs 1.50 ms per profiled tick. Box3D still accounted for about
  8 ms per tick including its nested calls in the initial burst.
- Mixed piles, rocks, debris and the water scene gave matching final hashes across builds.
  Serial runs matched for 32 ragdolls with 608 parts. Repeated explosions varied even between runs
  of the baseline. Both network lockstep fixtures passed with matching game, physics and path hashes.
