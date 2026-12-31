# Active ragdoll review follow-up

The numbers below follow the 22 findings in the active ragdoll review. Ragdoll grip replication arrived in protocol 83. Host and guest must both use **protocol 87** for the current build. Protocol 85 introduced lossless compression that packs the integer joint deltas without changing the reconstructed pose. The two new HELDPLACE mask bits describe the player's ragdoll grips. They travel with the hand state, independently of the more expensive pose stream. Snapshot ordering supplies freshness. The old guest-side nearest-bone guess is gone.

## Correctness and ownership

| # | Change | Regression to watch |
|---|---|---|
| 1 | Slide tackles use dead-only eviction and restore the caller's policy. | At capacity a downed knight survives the player's slide into a grunt. |
| 2 | A large first pose can spend accumulated credit in the current snapshot scheduler. | At 8,000 and 80,000 B/s the guest must draw the specific actor as a ragdoll and receive pose bytes. |
| 3 | Entering water or disabling airborne deaths ends the airborne drive and clears its support. | Two observations after settling show no continuing drive. |
| 4 | Preserve claim order when reusing goal slots. Diagnostic probes yield storage to real claims. | Ties, full storage and overlapping requests have explicit checks. |
| 5 | Reserve arms for guards and climbing. Stop renewing expired aim goals and let the existing fade run. | A stagger stops issuing hand goals while guarding and later recovers. |
| 6 | Use both axes of the Box3D swing ellipse. Open and restore both shoulder limits together. | Check both principal directions and a diagonal against the ellipse. |
| 7 | Record sustained drive forces and torques for replay on later substeps. | Compare the same action across long frames and ordinary frames. Impulses must remain single events. |
| 8 | Apply gravity assistance with final drive strength and the motor cap. | A restrained or slack limb must not receive the full assist. |
| 9 | Separate swimming, nearby get-up and forced recovery. Use the original standing hull and permit an in-place check at radius zero. | Exercise dry, wet and interrupted recovery. |
| 10 | Enforce the zero cap on the shared entry path, defer destructive changes until admission and restore movement on failure. Reapply elite pace when restoring a stagger. | Include failed weapon tugs and mid-stagger saves in manual play tests. |
| 11 | Consider multiple restraints in a fixed array. Use the most loaded grip for facing and credit direct, recent swings on impact. | Check shared holds and which player receives credit when only one swings. |
| 12 | Send the body's identity, part, anchor and tug data per hand. Clear ownership each snapshot, even if a pose is held over. | Grab, let go, change targets and remove a held limb on a guest. |
| 13 | Retire absent poses on the drawing clock. Stop collision immediately and step across topology changes. | Watch the final recovery at high interpolation delay. |
| 14 | Keep head visibility per seat and emit trails once from the interpolated world pose before applying local hand motion. | Compare split views with different camera positions. |

## Frame cost, motion and maintenance

| # | Change | Regression to watch |
|---|---|---|
| 15 | Bound the first random candidate batch by the planner setting, sample reach independently, cache bend geometry and reject distant obstacles before testing weapon points. | Record reach and blockage along with time. Lower solve cost with no usable shot would be a regression. |
| 16 | Resume the living swimmer's search after 32 radial candidates. Preserve the previous target while searching. | A swimmer still reaches the bank. Actual get-up remains synchronous. |
| 17 | Store large client poses densely, retain overlap scratch, reserve up to eight bodies at warmup, index queued deaths and track live bodies. Distinguish pending admission from refusal. | A full pool processes one eviction request per pass. Check bursts and a sparse entity number after swap removal. |
| 18 | Include driven living actors in the active list. | A living armed grunt contributes drive frames. |
| 19 | Scale the visual handoff with bone endpoint error, capped at 1.5 times the configured blend. Gameplay resumes immediately. | Record both pre-blend error and drawn motion. A longer blend cannot fix a poor authored pose. |
| 20 | Interpolate joint locations and reconstruct origins for rendered poses and recovery animation. | Rotating about a fixed pivot must keep it still. |
| 21 | Require support from present feet. Gate crawling on palm contact and restraint. | Look for unsupported steps and propulsion from a held palm. |
| 22 | Remove unused fields, arguments and counters. Decode stagger requests at the VM boundary and check their argument counts. | Ordinary stagger, ledge backpedal, rising shove and elite pace share the existing VM entry. |

## Reproducing the checks

Use a test-enabled executable and an isolated writable base with the game's id1 data and quakevr assets. The first runner creates and removes temporary command files in id1. Multiplayer tests run over loopback.

```powershell
python Misc/quakevr/ragdoll/active_regression.py --exe $exe --base $base
python Misc/quakevr/mp/ragdoll_rate_test.py --exe $exe --base $base
```

Also run the multiplayer harness scenarios `foehold`, `foeshove`, `limbrip`, `ragsync` and dedicated `coop` with a flat guest. The standard harness expects the expansion packs. For a base-game-only fixture select quakevr alone and set `vr_setup_pending 0` for fresh VR clients so first-run calibration cannot replace the connection. In the engine, `vr_netrag_selftest` and `vr_netsnap_selftest` cover the codecs. Run `vr_raggoals_check` after measuring the same armed shove with overlap disabled and enabled. Use `vr_knockdown_debug 2` with drawing enabled for the mesh handoff measurements.

## Results on the Windows release build with tests enabled

| Coverage | Result |
|---|---|
| Fixed-frame regression script | 11 checks passed, including a full pool, zero-radius recovery, water and overlapping goals |
| Engine goal and network self-tests | 13 goal checks, 2 ragdoll checks and 19 snapshot checks passed |
| Mock VR and flat get-ups | 20 of 20 clean across five sets, including 14 that rolled over first |
| Save/load and elite pace | Both ordinary mid-stagger saves resumed with the correct outcome. The separate elite comparison passed 8 of 8 checks in `vr_agrunt_test 238`. |
| Two local seats | 60 renderer checks passed in `vr_seat_render_test 2 anim` |
| Two network clients, loopback | 14 hold, 13 shove, 31 limb-rip, 11 pose sync, 12 dedicated co-op and 7 low-rate checks passed on the final runs |

The final mixed-client sync measured a moving-part p95 error of 0.23 units and 0.22 degrees. The last two-second settled window used zero ragdoll bytes. Under concurrent test load, a previous run missed the thrown-weapon angle threshold and a separate co-op run missed the player movement latency threshold. Both passed when run separately with the same executable and original thresholds. This leaves a load sensitivity to profile.

## Interpreting the measurements

The integrated planner stops testing a candidate once the accumulated cost already rules it out. It still visits the same sequence of candidate poses and evaluates the retained pose in full. With tests enabled, `vr_raggoals_stats` reports up to the last 1,024 solve times per group. The fixed-frame runner checks the order of the percentiles, leaving machine-specific performance comparisons to paired runs.

The table gives microseconds per armed solve on the same Windows machine before and after pruning. These are base-game runs of the firing-range scene in `active_regression.py` with overlap disabled. Separate traced runs at budget 20 produced identical `ragclear` and `ragturn` logs for each seed (1,002 lines total). Reach and blockage also matched at the maximum budget.

| Seed, budget | Solves | p50 before → after | p95 before → after | p99 before → after |
|---|---:|---:|---:|---:|
| 2, 20 | 187 | 193.4 → 53.1 | 451.8 → 142.0 | 504.7 → 216.1 |
| 7, 20 | 187 | 202.0 → 61.9 | 433.6 → 149.8 | 517.7 → 220.5 |
| 5, 20 | 169 | 197.7 → 52.2 | 438.1 → 136.4 | 476.0 → 181.6 |
| 2, 160 | 187 | 923.4 → 72.4 | 1087.5 → 250.2 | 1243.2 → 345.2 |

On the seeded single-grunt firing-range shove at planner setting 20, the review measured a median of 399.6 µs across three run means. The follow-up measured 394.4, 395.1 and 398.1 µs over 187 frames each. Gun reach rose from 19% to 29% and blockage fell from 58% to 39%. The small timing difference on a shared machine does not establish a frame-rate gain. These measurements cover the instrumented solve only.

## Get-up motion on the integrated branch

The knight now finishes painb9 through painb11. The middle frame already has the pelvis raised, while the sword still points down. Pull-in time covers the extra transition without delaying the return of gameplay control. The pose blend advances from the last published rotation, so a moving goal that crosses a half turn cannot flip the sword to the opposite arc in one tick. A light shove uses the actual playback clock for its early fall or late balance step.

With tests enabled, `vr_knockdown_debug 4` writes the active bone poses, release, target and server blend. `Misc/quakevr/ragdoll/rise_motion.py` runs the four fall directions with seeds 1, 2 and 3. The full release suite includes it through `active_regression.py`. For the same standalone base-game fixture the worst values across the twelve rises were as follows.

| Measurement | Before | Integrated |
|---|---:|---:|
| Pre-blend mesh gap in units | 39.4 | 24.8 |
| Hand displacement in units | 38.95 | 23.76 |
| Wrist rotation in degrees | 149.15 | 101.21 |
| Head displacement in units | 28.54 | 23.34 |
| Low-toe travel in units | 11.46 | 8.64 |
| Crossed ankles in seconds | 0.21 | 0.00 |
| Sword-tip speed relative to pelvis in units/s | 2584 | 1112 |
| RMS change in joint angular speed in degrees/s | 1302 | 158 |

Toe travel and crossing cover the last 120 ms before release and the first 100 ms before a stride. The blade tip's minimum distance to a leg axis was 11.3 units after the change, down from 12.3 units. This is a joint-based proxy, without mesh thickness. Review clearance in a headset. The motion figures cover the server's published recovery poses and do not measure display latency.

The expanded `ALL=1` run of `Misc/quakevr/ragdoll/rise_test.sh` checked 144 get-ups, including the armed variants and the Hell Knight. All passed the same height, speed, supported-feet and flip limits. The Hell Knight uses its grounded death in reverse for active recovery. A passive get-up can still fit either clip.

## Armed crowds and allocation pressure

Run `python Misc/quakevr/ragdoll/active_bench.py --base <private-base> --exe <path-to-ironwail> --out <new-directory> --allocations` with the test commands built in. Each firing-range process drives every soldier for the entire 1.5-second sample. The benchmark checks the actor-frame count and reports frame-time distributions separately from allocation tracing. The private base needs id1 and quakevr.

Windows, Core i9-13900K, RTX 4090, mock VR with 1024² eyes and 4x MSAA. Each cell gives p95 / p99 / worst in milliseconds. The rates select simulation steps. The processes run uncapped without a headset compositor, so these numbers cannot establish refresh deadlines, thermal behavior or motion-to-photon latency.

| Hz | Driven | Frame | CPU busy | Server | GPU eyes |
|---:|---:|---|---|---|---|
| 90 | 1 | 2.44 / 2.60 / 2.90 | 2.39 / 2.54 / 2.85 | 0.63 / 0.71 / 1.14 | 0.54 / 0.54 / 0.55 |
| 90 | 4 | 3.72 / 3.83 / 4.52 | 3.66 / 3.77 / 4.47 | 1.42 / 1.66 / 2.01 | 0.67 / 0.70 / 0.70 |
| 90 | 8 | 4.71 / 5.04 / 5.59 | 4.66 / 4.98 / 5.54 | 2.20 / 2.57 / 2.98 | 0.67 / 0.68 / 0.69 |
| 90 | 16 | 6.71 / 7.07 / 7.42 | 6.66 / 7.01 / 7.36 | 3.40 / 3.65 / 3.96 | 0.76 / 0.77 / 0.78 |
| 120 | 1 | 2.45 / 2.53 / 2.73 | 2.40 / 2.48 / 2.69 | 0.58 / 0.68 / 0.95 | 0.53 / 0.54 / 0.54 |
| 120 | 4 | 3.62 / 4.11 / 4.24 | 3.57 / 4.06 / 4.19 | 1.41 / 1.60 / 1.97 | 0.69 / 0.73 / 0.73 |
| 120 | 8 | 4.83 / 5.01 / 5.86 | 4.77 / 4.95 / 5.79 | 2.29 / 2.45 / 3.24 | 0.68 / 0.69 / 0.69 |
| 120 | 16 | 6.41 / 7.13 / 7.61 | 6.36 / 7.05 / 7.56 | 3.25 / 3.64 / 3.75 | 0.73 / 0.74 / 0.75 |

The table below compares main-thread heap traffic before and after reusing exact bone hulls and sizing decal bucket lists in one pass. It measures cumulative requests over 180 frames at 90 Hz, including temporary storage and rendering work. Allocation counts and requested bytes can peak on different frames. The retained memory of the process must be measured separately.

| Scene | Requested MB before → after | Peak requests per frame before → after |
|---|---:|---:|
| 16 active soldiers | 15.26 → 7.34 | 182 → 182 |
| 16 deaths, all retained | 20.93 → 13.69 | 380 → 231 |
| 16 deaths, two retained | 14.40 → 6.59 | 256 → 219 |
| 128 detached limbs, 64 retained | 30.81 → 15.04 | 1,732 → 800 |
| Eight regrips, other hand holding | 1.98 → 1.98 | 259 → 278 |

The limb burst's frame with the most requests fell from 20.43 to 7.52 MB. During recycling, the frame with the most requests grew from 0.15 to 0.75 MB. A separate 360-frame sample covering a knight's complete recovery requested 71,928 bytes, with up to five requests in one frame. Two runs each of the 32-ragdoll physics benchmark before and after the change produced the same hash across 608 parts.

## Grip, animation and recovery checks on 29 December

The release test `ragdoll_grip` covers two-handed lifting, grabbing a moving enemy, saving in mid-grab and killing the held enemy. The expansion cases require the models to be installed. `mp_restraints` and `mp_restraints_timed` cover handovers between players and the original holder disconnecting. They each keep the new holder in control, including when both hands are still on the same enemy.

A torso lift takes the weight off the pelvis pin and both feet. During that lift the springs of the two torso grips stiffen without raising their force limit. One-handed grips use their original rate. The mock lift measured the following changes in pelvis height in game units.

| Hz | 45 | 60 | 72 | 90 | 120 | 144 |
|---|---:|---:|---:|---:|---:|---:|
| Original | 9.6 | 12.2 | 11.7 | 13.3 | 21.7 | 21.8 |
| With both grips supporting the torso | 19.7 | 26.2 | 26.4 | 26.8 | 27.0 | 26.7 |

For derived alias rigs, a partially played animation continues into the first 50–100 ms of the drawn ragdoll. The joint transforms stay rigid. A temporary mesh correction preserves the linear interpolation of vertices around each joint as the animation fades. This works entirely in the client. On the justice knight's sword swing from pose 0 to 79, grabbing at 14% of the swing reduced the first-frame mismatch from 14.61 to 0.10 units RMS and the worst vertex from 82.33 to 0.43. Thirteen timings from just before the swing through frame 81 stayed below 0.83 units RMS.

The fixed-frame `active_ragdoll` checks now include the following.

- `vr_ragdrive_test` compares a single impulse and sustained force and torque against the expected change in velocity at 10, 20, 30, 45, 72, 90 and 120 Hz. It also checks that a later frame cannot repeat a stale force.
- A swimmer with no reachable bank keeps trying when the timeout is zero. A finite timeout starts at the failed get-up. A beaten elite and an ordinary enemy both finish falling after a save during their stagger.
- `vr_knockdown_test 31` places or removes a 36-unit ceiling over a fallen enemy. The standing hull must fit even during forced recovery.
- `vr_knockdown_test 32` drops a monster without a shove. On the first e1m1 lift, a get-up beginning before or during descent follows the brush using an entity reference with lifetime checking. The standing monster inherits the floor under its new hull. Both runs ended within 0.3 units of the expected height at the bottom. The test uses a translating platform and does not measure turntables.

These measurements use the Windows mock backend. Visual comfort and motion on a physical headset still need review.
