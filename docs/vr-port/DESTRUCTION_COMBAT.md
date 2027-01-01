# Combat damage to the world

See [world deformation](DEFORMATION.md) for promotion, the cut, the budget and network replay. This change uses that same geometry for weapon hits. One server decides where holes are, what can pass through them and which pieces can injure someone. Each client owns the grit and dust in its shared world. Both eyes and all local seats see that world.

## Review and risks

### Ironwail / Quake VR

| Area | What to keep and what to watch |
| --- | --- |
| Weapons, melee, AD and combat | Hook actual damage contacts in the game. Pellets, melee wall marks, spike touches, the central lightning ray and radius damage have different call sites. Ignore the two offset lightning rays, a held weapon at rest, missed traces, fleshy targets and reflected cosmetic events. Nail touches can have stale QC trace globals. Preserve owner, Quad, damage credit and existing impact feedback. |
| Impacts, lamps, decals, drill and axe stick | First-hit feedback already has materials, marks, sparks and sounds. It may be disabled locally. Never infer damage from drawing a mark. Keep the drill's separate work and break effects, and leave lamp health and sticking behavior intact. |
| Geomod, texture marks, static brush entities and doors | Use the real face and its axes. Prefer authored material, resistance, size and debris settings. Preserve independent mover physics, sky, bedrock, protected cores and unrestricted mode. A point behind a wall being empty is insufficient evidence of an open path. |
| Blast planning, deform, merge, islands, support and Box3D | Submit bounded convex cuts through the existing queue. One expensive edit per pellet would exhaust the brush pool. Forecast and impact must use identical planes, bounds must enclose every vertex, and over-capacity edits must fail safely. Changes have consequences for ropes, ledges, bodies, navigation and floors. |
| Lighting, baking, draw, water, visibility and audio | Keep the current publication barrier and dirty-region notifications. A parallel visual hole could diverge from shadows, liquid, PVS, line traces and sound. No remeshing for cosmetic flakes. |
| Save, replay, diagnostics and timing | Save flushes the queue. Live clients replay the actual planes, checksum and request replacement pieces on mismatch. Joining players receive history first. Avoid duplicate effects during repair, loading or a second local seat. Measure time to an open hole separately from background lighting. |
| Rubble, debris and the client view | The texture-skinned chunks have a bounded pool, support invalidation, material sounds and a once-per-world simulation step. Incandescent explosion bodies are lightweight and intentionally ignore hands. Ordinary rocks and bricks already support pickup, throwing, Box3D, saves and networking. Limit the number of these real props. |

### Half-Life Wrecked

Reviewed the [game, engine, renderer and menu patches at 16bf5ff](https://github.com/breakvanilla/half-life-wrecked/tree/16bf5ffa66b72cbd3da7c32f644dd6372bc785db/patches). These are design references. The implementation uses Quake's own code and assets.

* The game patch routes gunfire, the crowbar, Gauss and explosions to common surface classification. Damage spots group nearby hits on a plane, move toward the weighted centre and advance in stages. A density limit prevents a wall from filling with pits. The far side of thin material sheds chips. The charged beam rejects grazing hits. The useful ideas are local accumulation, distinct weapon profiles and an actual check for a way out. Replacing a prior hole record in place would break our ordered replay.
* The game also checks target chains, trigger coverage, keep-out regions and movers. The engine clips collision against spherical or capsule voids, checks connections, discovers mouths and extends visibility. We already classify protected cores and build real convex solids. A second collision representation would complicate both prediction and saves. Changes to moving doors and progression rules are outside these five features.
* The client groups nearby rubble, rolls pieces off piles, wakes them on blasts, rechecks moving supports and reconstructs heaps on reload. The renderer batches stationary meshes, samples texture tint and light, clips decals, layers dust by age and fades hot edges. Its independent cut mesh, baked rubble pages and replacement heaps add substantial state. Here the existing chunk pool, generated skins, particles, lights and authoritative props can do the work.
* The menu separates weapon destruction, debris, persistence and scale. Preserve that separation between host rules and local appearance. Avoid sending chips over the network, per-fragment game timers, global random numbers in gameplay, or assuming a single viewpoint.

## Implementation and verification plan

1. **Establish controls.** Build release at `46f6459`. Record repeated single, triple and ten-rocket runs, twelve complex wall probes, brush and lighting hashes, saves and frame costs. Keep a way to compare the original fracture plan on the same maps.
2. **Build the cutting tools.** Test deterministic seeded shapes at oblique angles, texture orientation, distinct profiles, sane bounds, facet counts and compatibility with zero roughness and material overrides. Use the same planner in prediction, queued impacts and test shots.
3. **Accumulate hits.** Exercise isolated and clustered pellets, opposite faces, soft and hard targets, nails, a real axe, monster shots, mixed weapons, caps, resets and toggles. Check that the first marks cost no brush edits and a breach changes live traces. Check save and load during work.
4. **Penetrate along the shot.** Test thin, thick, angled, protected and multiple walls. Measure the entry and exit, verify reduced energy and attribution against an enemy, and ensure a refused or blocked carve cannot damage anything behind it.
5. **Make the aftermath physical.** Verify dust and chips at openings, cooling and delayed material sounds, expiry, capped persistence, support loss, rethrow, rolling and walking through debris. Exercise pickup and damage with real props. Check that toggles suppress effects without changing geometry.
6. **Test in context.** Capture flat and mock stereo views, multiple seats, a live remote, repair and late join. Run the existing destruction, support, drill, doors, protection, water, save, trace and rendering checks. Repeat benchmarks on the same build configuration. Distinguish machine noise and cold loads from recurring costs, and mock coverage from a physical headset.

## Using the new rules

In **Advanced Settings → World → Destructible World**, leave destruction on **Normal** for campaign play. The existing protection still limits damage around progression-critical areas. All six switches below default to on. The first four are host rules. The last two apply to the shared scene on each machine.

| Setting | Console variable | Effect |
| --- | --- | --- |
| Weapon Damage to Walls | `vr_geomod_impacts` | Pellets, nails, the central lightning pulse and melee impacts work on a small patch of wall. Monsters can chip cover. A scripted trap firing forever cannot excavate the map. |
| Piercing Shots | `vr_geomod_penetration` | Super nails, ordinary nails fired with Quad, and lightning can make an immediate, directional hole and carry reduced damage through it. Disabling this still allows repeated hits to dig. |
| Material Fractures | `vr_geomod_fractures` | Gives a break the shape of the material. **Materials Matter** controls strength and **Crater Roughness** controls irregularity. Zero roughness selects the smooth tools. |
| Throwable Rubble | `vr_geomod_loose` | A large enough break in a clear spot can free a plank, brick or rock. Treat it like any other prop. |
| Keep Rubble | `vr_geomod_rubble_keep` | Larger visual pieces can stay in piles, roll off one another, lose their support or scatter again. Turning this off lets them expire. |
| Crumbling Edges | `vr_geomod_aftermath` | Adds material-coloured dust, cracks, sparks, scorch marks, cooling edges, delayed flakes, foot puffs and settling sounds. |

**Crater Rubble** (`vr_geomod_rubble`) is the local master for chips and dust. A local switch cannot change collision, hide a throwable from another player, or decide whether a shot reaches them. The explosion and drill settings remain independent. For a control using the original explosion shapes and no combat cuts, switch off all six options above. The renderer and brush queue improvements are always active.

### What decides the result

- A weak hit uses the game's existing contact effects. The server stores up to 128 recent patches. The first new hit finds the material and texture axes. Subsequent nearby hits on that side add work, including those on the sloping rim and back of a pit. At 38, 86 and 158 work, the current volley can deepen the cut. For example, four 24-damage axe blows on plain timber cross all three thresholds. The first, second and fourth blows make cuts. Pellets spread the work over a wider patch, nails concentrate it into a deeper shaft. Monster work is scaled to 65%. The host coalesces a volley and attempts one pending patch per frame in rotation, with at most three outstanding jobs before it yields to blasts and the drill.
- Wood splits along the face's grain, brick breaks in tapered courses, metal tears, rock loses large facets, ordinary masonry chips angularly, dirt rounds off and glass leaves sharp tips. A floor keeps a climbable blast slope. The planner uses the same planes for forecasting, actual collision and network replay. A shot cannot pass simply because a probe found an empty point behind the wall.
- A piercing shot must be within 60 degrees of head-on. Only a clear trace through the completed cut releases the residual on the firing line. Material thickness reduces its base damage to 25–70% of the original. A spent nail travels at 72% speed and cannot repeat the piercing bonus. A lightning pulse has at most 384 units of reach after an exit, within the original 600-unit range. The normal damage, owner and friendly-fire rules still apply. Physical doors keep their separate behaviour.
- Large pieces use the existing prop, carry and throw code. The budget is six spawned props in solo play and four in multiplayer, also subject to `vr_debris_mp_max` and the free edict reserve. The pool reuses eligible resting props. A carry, active force grab or throw keeps its piece. Damage requires a subsequent throw.
- The cosmetic pool holds 96 pieces by default (`vr_geomod_rubble_max`, hard limit 512). It runs once per world step. Only a slow landing looks for neighbours. At most 24 openings have scheduled effects, with two events per step. The first half second gives way to crumbling through roughly three seconds and occasional settling sounds for a few more seconds. Only the server's real edits and props need replication. Late join and repair recover the world without replaying old bursts.
- Saving drains the edit queue, stores each patch with the original face's texture alignment and remembers which props belong to the budget. The local visual save records settled pieces bottom first, 39 bytes each. A hit on an exposed inside uses one of the prepared interior models. In-flight grit and active dust are transient.

## Checking the results

Start with the three Test buttons, or enter `vr_scenario breach_wood`, `vr_scenario breach_steel` or `vr_scenario breach_brick`. Each puts you in the yard with the right weapons and protection on. `vr_scenario stop` restores the temporary settings.

- **Timber.** Chop one board at chest height two or three times. Look through the splintered gap into the store. A loose plank can land behind you or on the other side. Grab the big piece and throw it.
- **Steel.** Use Quad before it expires. Tap the Thunderbolt just below the horizontal join on the left of the sheet, about a fifth of the way in. A single hit can detonate both boxes. Try the right edge of an intact sheet to see a hot puncture and compare the wider exit. With **Piercing Shots** off, a short pulse cannot do the same.
- **Brick.** Aim at the same patch left of the torch for four shotgun blasts. Fire the off-hand rocket just above the pit. Look for staggered courses, falling chips and an intact brick among the debris. Let the pile settle, then fire at the ground beside it and walk through it.

The [test kit](TESTING.md) can repeat the combat tests without a headset. Run these from the root with a release build, replacing `<name>` with the worktree name.

```sh
bash Misc/quakevr/breach_test.sh <name>
python Misc/quakevr/mp/mp_test.py breach
python Misc/quakevr/mp/mp_test.py breach --listen --lag 30 --jitter 5 --loss 0.01
bash Misc/quakevr/geomodperf_test.sh <name>
bash Misc/quakevr/geomodsoak_test.sh <name>
```

* `breach_test.sh` uses the shipped maps. It checks generated planes against the actual cut, including oblique bores and a pillar at the brush face limit. It fires real weapons, replays a tracked swing and tests monster fire against cover. It also checks saved partial damage, protection, the seam between wall and trim, penetration through portals, a second barrier, a chain reaction during a save, pile support, a thrown brick and two seats using different triggers. The two-seat scenes run with two flat views and with a mock headset plus flat view.
* The multiplayer case compares the server and clients, including a forced repair and a late join. It checks the teammate's health on both friendly fire settings. A listen host can also inspect the shared scene. Use `--server-exe` with the dedicated binary to run the same server logic with no renderer.
* At the console, `vr_breach_test check` reports contacts, queued cuts, completed cuts, verified exits, continuations and refusals. `vr_rubble_test check` reports the pile and delayed effects. `vr_geomod_net hash` checks the actual world. Compare it only once the queue has drained. The cosmetic particles on two clients need not be at the same instant.

## Cost and safeguards

* Repeated contacts reuse the patch's material lookup until the texture rules change. A completed cut triggers one burst per opening in the shared scene. Resting pieces cache their model transform and watch for changed supports. A pile references its support by slot and generation so an evicted chip cannot hold one up.
* Long, thin cuts use the bounds of their corners to gather world geometry. A rocket can precompute even a small promotion in flight. Publishing still waits for the real collision and draw data. The renderer copies used lightmap rows on growth, preserves the static reflection data and skips work when the upload and light queues are empty.
* Marks query the world cell index for grouped brushes and the visible entity list for moving brushes. A bit set restores the previous draw order. A small winding stays on the stack. On a field of 2,445 brushes from 48 rockets, 573 identical marks over 24 frames took 1.51 ms per frame in command processing before the index and 0.48 ms after it. Four alternating pairs produced identical saved brush and decal data. This comparison used the same damaged scene on both builds with the masked texture replaced in the fixture, since the old text reader treated its leading brace as a delimiter. A separate round trip with the actual texture now preserves all pieces.
* Gunfire often hits the same opening several times. A cut completely inside an already promoted box can reuse it. Keep intact solids when the proposed tool misses, and spread larger merge passes across workers. In a twelve-wall `vrstart` replay with 888 contacts this reduced 82 boxes to 56 and 2,271 solids to 1,970. Both versions of the new feature made 82 cuts, 27 exits and 17 continuations. The subdivisions differ. Comparing the solid intervals along 1,158,144 lines at quarter-unit spacing found 215 differences at clipped edges, totalling about 1.1 cubic units. This comparison is against the earlier combat prototype. Ordinary rockets keep their original clipping path.
* Cutting a face reuses the distance at the end of one edge for the start of the next. Two alternating buffers avoid moving every point after every plane. When a cut needs both halves, one pass over the polygons gives both lists of surviving faces. Two paired runs over three heavily damaged walls with a single worker lowered total cut time from 44.6 to 26.3 ms and merge time from 161.8 to 136.6 ms. A separate diagnostic ran the old and new algorithms on the same inputs across fifteen maps and a stress room. All 9,288,730 output vertices matched in order and bit for bit. All 18,047 inside results and 12,591 requested outside results also matched, including face alignment and texture names.
* The first lighting pass checks the compiled BSP for nearby lit faces. A single float per surface bounds the extra space that the edge tolerance can admit, including at acute corners. Degenerate faces use the full test. On a single worker, summed layout time for twelve walls fell from 484 to 339 ms with 99 identical light hashes. An instrumented build ran the exact polygon test on every skipped candidate across 15 maps, including `ad_tears` and `ad_sepulcher`. None of the 4,227,175 rejected candidates matched.
* Steam Audio rebuilds the edited cells. It only needs to rebuild a base region when a cell leaves that region for the first time, including triangles straddling a region boundary. In a repeated hit on `vrstart`, the worker rebuilt 1,536 of 125,303 triangles in 1.2 ms, down from a full rebuild in 146 ms. Both scenes still contained 125,303 triangles. On one- and two-worker configurations, a separate worker builds the sound scene and traces room reflections so a long rebuild cannot starve the next cut. Reverb keeps its configured update interval and duty limit.

## Release measurements

Compared against a clean build of `abe1023552` after updating `next`. Both versions used the same Windows release options, hardware, local map data and fixed simulation steps. The machine had 32 logical processors and a GeForce RTX 4090. Hidden clients still rendered the scene at 960×540 with 256-pixel mock eyes for stereo. The fuller resolution and standalone headset runs are described separately. None of the timers measure motion-to-photon latency or comfort.

Each pair used the same map, seed (`sv_random_seed 4`), warm-up and commands. The first build to run alternated across pairs. The lighting control used `vr_brush_rebake check` after settling. For a single and a triple rocket on `vrstart` and a single and ten rockets on `e1m1`, switching off all six new options gave identical geometry, brush light, world light and contents hashes. This also held with 64 initial brush slots and very small upload and baking budgets.

A separate twelve-wall mixed-weapon run left 60 fixed steps between volleys. After removing one rolling barrel the results on 1, 2 and 31 game workers were identical. All twelve world hashes matched, with 889 contacts, 82 cuts, 27 exits and 17 continuations. With the barrel present, a spent nail either took 9 health off the barrel or struck dirt behind it, depending on the barrel's position. When shots were compressed to 22 uncapped frames, one worker could still be cutting when the next volley arrived. That volley hit the previous solid on some walls. The server uses the collision currently in play. It never lets a shot through an unconfirmed opening.

A burst of rockets can also touch dozens of navigation tiles at once. Large worker pools group the tiles in a carved batch into at most eight jobs. The order of application and the scheduling rules are unchanged. A comparison build rebuilt each tile twice from the same world snapshot. Across 3,117 tiles on standard maps, `vrstart` and two Arcane Dimensions levels, all tile bytes and statuses matched. Loading the same 2,445-piece save under either schedule gave the same navigation, geometry and lighting hashes.

The long run exposed a freeze near rocket 70 on `vrstart` with `sv_random_seed 1001699261`. Two vertices on a clipped triangle, about 0.00000042 m apart, rounded to the same point in a flying fragment's local frame. The old sphere test could then divide by zero. The solver gave the fragment an invalid velocity and a subsequent blast trace could loop forever. The narrow phase now ignores a triangle without a plane and rejects non-finite separation. The hull trace also breaks out of a failed backup if its fraction is invalid. The new `vr_geomodphys_test floor` cases exercise both that contact and its intact neighbour. Three rendered 200-rocket replays completed with the failure seed. Comparing the sphere routine against the baseline gave identical results on three million ordinary trials, including 462,510 contacts. In 300,000 deliberately collapsed trials, invalid contacts fell from 90,978 to zero.

### Work before and after the impact

The worker that prepares a brush now also looks up its exterior faces in the immutable BSP. Upload still checks the current decal page layout and retries if the first surface cannot hold decals. Publication reuses the prepared lighting faces. A static entity getting its model name no longer dirties the vertices it just uploaded. On twelve hub shots and thirteen other map loads, the comparison covered 2,484 staged uploads with 15,201 faces. All surface choices, centres, lighting polygons and axes matched recomputing them at upload. Six faces needed the fallback.

On the mobile renderer the crater groups use per-pixel dynamic lights when the world uses lightmaps, so they receive torch and blast light. Reloading the same map also invalidates the old GPU light tiles. A four-reload test previously found 98, 23,770 and 21,067 stale texels after the first shot. All four checks now match. The mobile light list already arrives in light order. Stable byte passes on surface number replace comparison sorting on large lists. An instrumented run compared both orderings on 9,014,522 pairs in 2,423 lists. No pair changed position, and all 4,194,304 texels matched on each of nine GPU readbacks. Across three passes per list the sort took 19.0 ms instead of 127.0 ms.

On a cache miss the background monster hull builds limit how many workers they can occupy, and abandon unfinished branches on map change. A fresh Quest 3 install previously left the first `vrstart` shot waiting 751 frames (10.4 s) for collision work. Keeping a lane free for gameplay cut that to 2 frames (30.4 ms) on the same hole (`f8389c84`). With five workers and disk hull caching disabled, switching from the hub to `vrdestruct` mid-build took 2.37 s instead of 24.72 s. All eight tree hashes matched after returning to the hub. Completing all deferred monster trees can take longer. The player's trees are still ready at map start.

### Correctness checks

- The Windows release, standalone dedicated server and release build with developer commands stripped compiled. The normal and stripped clients produced identical saved brushes and map edits after actual axe, Thunderbolt and rocket inputs and after loading. AddressSanitizer found no errors in repeated save and load, changing maps during work or a burst of 144 simultaneous impacts. In the burst test the server applied 128 cuts, retained six props and the client capped rubble at 96 pieces.
- Over the release test passes, all 543 checks in 29 gameplay and rendering scripts passed. This includes real trigger and melee input, climbing, flooding, protection, ropes, support loss, moving doors, save files, relighting, brush growth and the new combat script. Each call to `vr_breach_test fractures` runs 236 checks on the tools. Separate shots at six protected surfaces across `e1m1` and `e1m2` exposed their cores without cutting into them.
- The 23-case multiplayer run passed all 401 checks on loopback. A separate dedicated run with 42 ms delay each way, 6 ms jitter and 2% packet loss passed all 42 combat checks. On a listen server with 1% loss, 30 ms delay and 5 ms jitter, all 47 checks passed. A late joiner got the same geometry, picked up a plank and lifted it 16 units on both clients. A beam through steel dealt 0 damage to a teammate with friendly fire off and 13 with it on. An older client recovered the new geometry by repair. A new client also passed the ordinary explosion tests on an older server. Use matching builds to see every new effect.
- Sixteen additional multiplayer scenarios passed all 362 assertions, including movement across seams, carrying, teammates, lagged fire, drills and a map with a damaged teleporter.
- Static checks covered the engine and game boundaries, dedicated symbols, shared state and formatting. The comparison with the same files at the baseline found no additional clang-tidy findings.

The movement, save, door, liquid, lighting and rendering follow-ups passed 131 checks across 12 scripts. All six teleporter scenarios passed, including entry through the blasted back of a gate, reloading it and sending a monster through. The fifth blast now aims eight units higher so it still strikes a solid edge with either set of fracture shapes. The floating-crate test returns each grunt to its mark for the throw. A previous axe hit sometimes alerted the next target, which then dodged the crate even in the unmodified game. The door budget test counts three full batches of 500 models directly. Its old check for a particular prefix of the precache count failed on the unmodified game too.

On the PC's mobile Vulkan profile at 1,024 pixels per eye, 30 blasts on `e1m1` left 188 array calls in 18 draws, with no individual or bound-texture calls. Enabling the arrays changed the left-eye capture by a mean 0.002 colour levels. In the separate decal comparison on the crater, one pixel per eye differed by more than three levels between the unmarked-face shader and the full shader. Repeating the same path was pixel-identical. These tests exercise the mobile render path on desktop hardware.

### Complex wall impacts

On `vrstart`, `vr_geomodx_test find 13` supplies twelve hits and one no-surface control. Start from a fresh map for each, wait 295 fixed frames after selection, then run `vr_geomodx_test perf rocket` for the first or `vr_geomodx_test blastat <index>` for the others. Record `vr_geomod_perf` and use `vr_geomodx_test perfcheck wall 150` for each hit. All 48 openings on each build took one or two server frames across four alternating pairs. Timing starts at enqueue and ends at publication. It excludes projectile flight, display scanout and subsequent light bakes.

| Measure on the 48 shots | Before | With combat destruction |
| --- | ---: | ---: |
| One frame / two frames | 4 / 44 | 0 / 48 |
| Time to hole, median / slowest | 3.45 / 5.9 ms | 3.55 / 12.3 ms |
| Maximum CPU time on an active cut frame | 5.59 ms | 13.27 ms |
| Maximum carve work on an active cut frame | 1.07 ms | 1.70 ms |
| Total solids on twelve separate walls | 783 | 616 |

An active frame includes a blast, promotion, cut, merge or brush creation. One shot at the seventh wall overlapped the network test run and took 12.3 ms. The two later pairs with the network tests finished peaked at 5.4 ms before and 4.5 ms after. These measurements do not show a consistent change in the median delay. Material shapes intentionally change the holes. Across repeats with the new defaults all 9,668 brush and geometry save lines matched. Compared with the earlier build of the new shapes, the smaller promotion boxes and faster clipping preserved all solid intervals along 1,842,176 quarter-unit grid lines on the original eleven hits.

### Continuous fire and the brush limit

For the stress test, render 1,850 warm-up frames after spawning on `vrstart`, then use `vr_perf_record` and `vr_geomodx_test soak 48 0.1` at 72 fixed steps per simulated second. The firing window is the same 350 frames on each build. These are medians across six alternating pairs. Each build cut 46 times. The other three blasts found no surface. Nothing overflowed.

| 48 rockets | Before | With combat destruction |
| --- | ---: | ---: |
| CPU busy, median / 99th percentile | 7.18 / 13.83 ms | 7.13 / 12.56 ms |
| Median of each run's worst CPU frame | 32.93 ms | 15.18 ms |
| All firing frames over 13.89 ms across 2,100 | 22 | 8 |
| GPU span, median | 0.90 ms | 0.89 ms |
| Solids left on the map | 2,654 | 2,445 |
| CPU busy after settling, median | 3.12 ms | 3.05 ms |

Growing the brush reserve used to rebuild the reflection geometry even when the map vertices stayed the same. In four more pairs with a single crater and 1,024 initial slots, issue `vr_brush_grow` three times, 80 frames apart. The largest resize, from 4,096 to the map limit of 6,543, took 4.5 ms instead of 17.75 ms and the full frame took 7.07 ms instead of 29.69 ms. Medians use the worst of twelve frames around each command.

At the limit, use `vr_geomodx_test soak 200 0.1` and compare the first 1,440 frames across four alternating pairs. The new build paid 0.25 ms more per frame at the median (7.90 to 8.15 ms) and completed 162–164 cuts instead of 148. It hit the brush cap 29–31 times instead of 43. Once nearly full, the number accepted depends on the order in which work finishes. The 99th percentile fell from 15.64 to 13.88 ms, the median worst frame from 38.88 to 19.22 ms and the count over 13.89 ms from 88 to 58 of 5,760. Median GPU time changed from 1.12 to 1.11 ms. This is intentionally much faster fire than one player can sustain.

### Full resolution with frame pacing

Run `vr_geomodx_test soak 12 0.8` with 90 fixed simulation steps per second after 575 warm-up frames. Time the first 920 frames, including a short tail after the last shot. Each of three alternating pairs produced thirteen cuts, including the chain reaction. The window was 1,920×1,080, capped at 144 fps on flatscreen. The stereo mock requested 2,688×2,784 per eye, paced at 90 Hz with the mirror on. These are medians across the runs.

| CPU busy, median / 99th percentile / worst | Before | With combat destruction |
| --- | ---: | ---: |
| Flatscreen | 3.18 / 6.11 / 20.82 ms | 3.13 / 6.15 / 9.17 ms |
| Stereo mock | 3.53 / 7.31 / 21.48 ms | 3.53 / 6.68 / 9.90 ms |

The 11.11 ms CPU budget was exceeded once per run before and never after. The largest new CPU sample was 11.01 ms. Median GPU span stayed at 1.25 ms on flatscreen and went from 3.67 to 3.63 ms in stereo. Frame intervals include runtime waits. The longest stereo interval fell from 27.72 to 18.84 ms. A fast CPU sample by itself does not imply a presented frame every 11.11 ms.

At the same resolutions, repeat the twelve individual hub walls twice per display mode, reversing build order. The old build opened 47 of 48 within two server frames, including eight in one. The new build opened all 48 on the second frame. All four new sets of 9,668 saved brush and geometry lines matched exactly.

| From hit to published hole, median / slowest | Before | With combat destruction |
| --- | ---: | ---: |
| Flatscreen | 7.5 / 15.6 ms | 7.5 / 14.3 ms |
| Stereo mock | 11.8 / 22.9 ms | 11.7 / 23.3 ms |

Peak CPU time on the active cuts fell from 6.45 to 5.10 ms, with at most 0.68 ms spent on carving itself, down from 1.28 ms. Across the next 120 frames per shot, stereo CPU time at the 99th percentile fell from 5.26 to 4.70 ms and flatscreen stayed near 4.24 ms. One flatscreen frame took 17.52 ms after the opening, including 8.24 ms drawing shadow maps and 0.66 ms relighting. The other new flatscreen run peaked at 7.71 ms. These results do not rule out isolated stalls.

### Cost of the new weapon hits

In a four-bay test room, aim at a different wall for each trigger hold. Fire the Super Shotgun, Nailgun, Super Nailgun and Thunderbolt for 190, 135, 124 and 53 fixed frames, with 20 after each burst and 30 to select the next weapon. Take 652 frames starting at the first shot. In four alternating pairs each run made 16 cuts without a refusal. The old build only placed cosmetic impacts here.

| CPU busy, median / 99th percentile | Before | With combat destruction |
| --- | ---: | ---: |
| Flatscreen | 1.07 / 1.91 ms | 1.17 / 2.09 ms |
| Stereo mock | 0.91 / 1.55 ms | 0.95 / 1.69 ms |

For a separate contact-only measurement, use seven batches of 32,768 sub-threshold pellet hits at the same spot. Median server time per contact was 0.003 µs with the rule off, 0.015 µs with one patch, 0.153 µs with 65 and 0.339 µs with the table full. These exclude rendering, firing the weapon and cutting solids.

The three [yard scenarios](#checking-the-results) also worked with actual weapon inputs in flatscreen and mock VR. The axe freed a plank, the shot through steel triggered both boxes and the brickwork shed a throwable brick. The rocket scattered settled rubble.

### Standalone headset

On a Quest 3 at 72 Hz using 80% render scale, fixed steps and synthetic poses, alternate the old and new builds and reverse the order for the second pair. Reset the hub between the twelve hit positions. With the collision cache populated, the number of openings within two frames rose from 11/24 to 21/24. Across the first 110 frames for each shot, CPU frames over 13.89 ms fell from 57 to 38 of 2,640. The first nine frames alone had 22 over budget before and 28 after. The GPU went over budget on four and one respectively. The runtime recorded 22 and 19 missed periods. The new rules change the geometry, so these compare the complete experience. Two new shots took three ticks and one took nine (110.9 ms, with the main thread under 10 ms throughout that shot). The slowest old shot took 97.9 ms. There is no hard two-frame guarantee.

The first impact on a fresh install stayed at two frames (29.3 ms) even on a run where the game started five workers and had access to only three cores. This excludes the initial load of the level. With no monster hull cache on Windows, the same opening took one frame with 2, 3, 5, 16 and 31 game workers. All eight hull hashes agreed. Completing the deferred trees took 17.2, 17.2, 8.8, 4.5 and 4.2 seconds respectively.

The Android release build with developer commands stripped also fired the lightning gun, blasted the store, saved and restored all 23 solids. The launcher used a separate test installation and did not need any player input. Tracking comfort and real hand effort need human judgement.

The first shot to expose branches on wall 7 stalled for 305.1 ms, including 274.5 ms waiting for `world_boughs` on a Quest 3. Check this with `-vkpipelinewaits`, `vr_geomodx_test view 7` and `vr_geomodx_test blastat 7` early in the run. The Quest warm-up list now puts the hands, scenery and impact passes near the front. That opening (`ebed965c`) took 34.4 ms on a fresh run and 21.9 ms on the repeat launch, both two frames with no wait for the tree shader. In the final twelve-wall run, eleven opened in one or two frames and one in three. The median was 18.75 ms and the slowest 26.7 ms. The steel and brick shots in a separate run also had no pipeline waits over 10 ms after the firing setup.

Results still depend on launch state. Repeating walls 7 and 8 in isolation produced a five-frame outlier at 59.5 ms on wall 8. First map load can still wait on shaders. In one capture session an Android pause and resume caused 4.48 seconds of rendering stalls on the single-view fallback after a hit. It compiled a different set of pipelines. Timings above use the stereo game with no screen capture. For headset testing, check the first shot after launch and after resuming as well as steady play.
