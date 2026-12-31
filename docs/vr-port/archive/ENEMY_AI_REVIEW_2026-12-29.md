# Enemy AI, navigation and combat review

29 December 2026 · Ironwail VR · branch `next` · source baseline `0afb6d36b3`

This is the original review. See the [implementation, regression results and benchmark comparison](ENEMY_AI_FOLLOWUP_2026-12-29.md) for the subsequent changes.

[Priorities](#what-i-would-fix-first) · [Performance captures](#measurements-and-optimization-order) · [Cleanup and architecture](#cleanup-and-architecture) · [Test evidence and replay](#test-reliability-and-reproduction)

## What I would fix first

1. **Make perception independent of player count.** In a controlled split-screen test, adding two distant players took detection of the same lit player from **1.40 s to 4.51 s**. In the reverse lighting phase the monster never acquired the host during the test.
2. **Publish navigation state on the server tick.** At the same seed, an early trail hunt failed on a fresh mesh, succeeded with a warm cache, and succeeded on a fresh mesh if I ran a diagnostic command first. This makes both play and debugging sensitive to when the first query happens.
3. **Keep the server in charge of combat and movement.** Some live shots take their coordinates from the host's rendered pose. Some explosive safety checks trace a different path from the projectile. A tentative step can fire a trigger before the code rejects it.
4. **Start performance work with physics churn and armed weapon updates.** On a deliberately crowded `ad_tears` run, server time alone averaged **12.59 ms**. A separate profile put Box3D and held weapon updates ahead of steering. I also traced heap allocations to two navigation vectors. See [measurements and optimization order](#measurements-and-optimization-order).

P1 means a consequential gameplay failure, a mode-dependent simulation result, or a potentially irreversible gameplay side effect. P2 means a narrower trigger, a tuning error or a coverage gap. **Observed** means a headless run demonstrated the behavior. **Source** means the finding follows from the indicated code. Suggested fixtures for source findings still need execution. Findings 8–26 are based on source inspection. The performance section distinguishes measurements from estimates.

Paths are relative to the repository. Inside the findings, bare game filenames resolve under `Quake/game/`, `vr/` under `Quake/vr/` and engine filenames such as `sv_move.c` under `Quake/`. Line numbers refer to the reviewed checkout. Only changes with identifiable history are attributed to a particular commit. This is a review of the current implementation, including inherited behavior.

## P1 · Gameplay and simulation

### 1. Extra clients slow or prevent detection — observed in flat local co-op

[`pr_cmds.c:895–934,982–1001`](../../../Quake/pr_cmds.c#L895) · [`ai.cpp:651,757–802`](../../../Quake/game/ai.cpp#L651) · [`vr_stealth.cpp:1212–1229,1494–1499`](../../../Quake/game/vr_stealth.cpp#L1212) · [`vr_stealth_test2.cpp:780–825`](../../../Quake/game/vr_stealth_test2.cpp#L780)

`checkclient` rotates one eligible candidate server-wide roughly every 100 ms. A monster can run its decay tick without getting a sample of its suspect. After 250 ms, the suspect loses its protection against weaker candidates, the meter starts decaying and the next positive sample only credits 100 ms. With four players even perfect scheduling typically exceeds that limit. The other players need not be visible to this monster.

| Same scene, same seat 1 and 2 positions | Lit seat 2 | Lit seat 1 | Checks passed |
| --- | ---: | ---: | ---: |
| 2 local players | 1.40 s | 1.31 s | 6/6 |
| 4 local players | 4.51 s | No acquisition in 6 s | 4/6 |
| 2 mock VR processes, loopback, guest controls lamp | 1.30 s | 1.31 s | 6/6 |

In the four-seat log the `monster_army` samples matching the fixture's rate of 0.95/s show meter values of 0.09, 0.14, 0.21 and 0.26 at 8.53, 9.03, 9.43 and 9.93 s. The debug output prints the class and omits the edict number. Both lamp-state assertions passed. Test 102 requires acquisition in under 4.5 s and waits up to 6 s. The two-process run is an independent sanity check. Only the two flat rows form the controlled player-count comparison.

**Fix.** Keep the inexpensive rotation for discovery. Recheck an active suspect on a bounded cadence independent of unrelated seats. Distinguish an unscheduled observation from a failed visibility test. Accumulate elapsed time for confirmed visibility, stop on a real occlusion and reset timing when the suspect changes. Avoid tracing every client for every monster. Run 1–4 seats with one lit target, then swap seats, turn the light off, block sight and disconnect the suspect.

### 2. A cache hit or a diagnostic command changes navigation — observed in mock VR

[`vr/vr_nav.cpp:2400–2450,2591–2604,2621–2647,3706–3759,3783–3795,3892–3895,6513–6519,6776–6786,7355–7360,7408–7413`](../../../Quake/vr/vr_nav.cpp#L2400) · [`vr_stealth_test4.cpp:282–296`](../../../Quake/game/vr_stealth_test4.cpp#L282) · `docs/vr-port/NAVMESH.md:500–503`

A cache hit calls `finishClass` immediately. A fresh asynchronous class stays pending until something calls `readyClass` or explicitly joins builds. The server tick refreshes movers and polls prop batches, both of which skip pending classes. The mover pass can see a cached query even before the class's deadline. A completed worker can sit unconsumed past the deadline until a steering, reach, debug or other query. The class then may miss the last mover refresh and start its first obstacle batch late.

| E1M1, seed 7, server frame 97 | Prop batches applied | Pending | Mesh hash | Trail test 125 |
| --- | ---: | ---: | --- | --- |
| Build, cache disabled | 0 | 23 | `c73249361a79f81a` | Setup failed, no hidden reachable spot |
| Warm disk cache | 1 | 1 | `4dcc102810c8b8f9` | 3/3 |
| Build, cache disabled, extra `vr_nav_info` at frame 32 | 1 | 1 | `c4af346c2a1073e5` | 3/3 |

A first run with an empty cache also failed setup. All three sampled runs reported zero late jobs and zero deadline waits. Both passes reached within 2 units in 13 steps, abandoned the trail at 15.01 s and produced path hash `564c56337be1e4bf`. Their **mesh hashes still differed**. The failing run never created an agent. This demonstrates differences in ready state and path availability during setup. It does not isolate a particular missing polygon, establish a network desync or show that an active monster failed to walk a valid path.

**Fix.** Stage cache reads and builds behind one publication step on the server. At the scheduled frame, process newly ready classes in stable order before updating mover flags and obstacle queues. Initialize newly published classes even if the global mover interval has yet to expire. Keep the existing late-job policy in live play. Give diagnostics and the listen renderer read-only snapshots. Test cold, warm, cache disabled, debug drawing and an info query against frame-by-frame readiness, blocked counts, generation, prop batches and route outcomes. Also run the trail fixture after explicit settlement to separate readiness from pursuit.

### 3. Host-rendered poses can change authoritative combat — source, multiplayer

[`vr_armedgrunt.cpp:1599–1611,2883–2898,2921–2935`](../../../Quake/game/vr_armedgrunt.cpp#L1599) · [`vr_armedgrunt_play.cpp:765–819,1188–1200`](../../../Quake/game/vr_armedgrunt_play.cpp#L765) · [`vr_armedgrunt_ragfire.cpp:265–276,329–364`](../../../Quake/game/vr_armedgrunt_ragfire.cpp#L265) · [`vr/vr_builtins_held.inc:597–627,901–914`](../../../Quake/vr/vr_builtins_held.inc#L597) · [`vr_armedgrunt_pose.cpp:430–451,466–492,2979–2980`](../../../Quake/game/vr_armedgrunt_pose.cpp#L430) · [`orig_mon_hknight.cpp:37–51`](../../../Quake/game/orig_mon_hknight.cpp#L37)

- A drawn ragdoll gun writes its actual prop origin, angles and attachment state from the host's local weapon frame. Without a fresh drawn frame, placement follows a server bone. Ragfire uses the frame's forward vector to decide whether to fire and how much to correct. The builtin checks for a connected local client. The ordinary standing muzzle already has a single-player guard.
- A casting death knight samples the rendered hand for the first shot and subsequent volley shots. An undrawn model uses a fixed body-relative approximation. The result becomes the projectile origin. Host PVS membership and pose freshness can therefore change geometry used by the server.
- Include disarm in the same audit. [`vr_armedgrunt_shot.cpp:301–320`](../../../Quake/game/vr_armedgrunt_shot.cpp#L301) and [`vr/vr_disarmhull.cpp:270–297,528–538`](../../../Quake/vr/vr_disarmhull.cpp#L270) use weapon or hand geometry with a drawn-pose path. Validate which representation each contact used before changing hit tolerances.

**Fix.** Compute gameplay attachment points once per server pose using the rig or a consistent analytic fallback. Use presentation interpolation locally. Compare projectile origin, cone decision, victim, hit body part and disarm result with the host in and out of the enemy's potentially visible set, a guest acting alone, reordered split seats and a dedicated server. Merely turning the camera may leave a cached pose valid.

### 4. A rejected step can already have teleported or hurt the monster — source

[`vr_ai_props.cpp:230–265,318–351,370`](../../../Quake/game/vr_ai_props.cpp#L230) · [`pr_cmds.c:1345`](../../../Quake/pr_cmds.c#L1345) · [`sv_move.c:201–211,227–249`](../../../Quake/sv_move.c#L201) · [`world.c:607`](../../../Quake/world.c#L607) · [`triggers.cpp:516–558`](../../../Quake/game/triggers.cpp#L516)

The uneven-ground fallback added in `691c1213cb` probes in 8-unit increments with `FL_PARTIALGROUND` and a real `walkmove`. The engine can link and touch triggers **before** the caller checks ground support. The caller restores the whole old flags word and, on lost support, the old origin. Teleport targets, telefrags, fog, damage, velocity, ground references or a callback that removed the monster survive that partial rollback. Even a successful substep can discard a legitimate flag change.

The explicit drop path also tries a full stride before its short steps. A previously retained partial-ground flag can let a long stride succeed and bypass the bounded edge crossing and drop push. A blocked short-step attempt can leave the temporary flag set.

**Fix.** Separate hull/support evaluation from committing motion. Return proposed origin, supporting entity and ground state. Commit once per accepted step, then stop if a touch relocated, killed or replaced the entity. Disabling relinking alone still allows state mutation. Handle a drop before the full-stride path and confine permission to leave support to that action. Test a crater rim against a teleport, hurt trigger and moving platform, then a 70-unit dog stride over a narrow landing. Count trigger activations and check ground identity as well as coordinates.

### 5. Lightning side traces depend on world direction and beam length — source, inherited

[`weapons.cpp:3192–3202,3238,3248`](../../../Quake/game/weapons.cpp#L3192) · [`game_rt.h:487`](../../../Quake/game/game_rt.h#L487) · [`orig_mon_shambler.cpp:223`](../../../Quake/game/orig_mon_shambler.cpp#L223) · [`vr_portal_ai.cpp:159–172`](../../../Quake/game/vr_portal_ai.cpp#L159) · [`vr_armedgrunt.cpp:3564`](../../../Quake/game/vr_armedgrunt.cpp#L3564)

`qbi::normalize(f)` returns a value which is discarded. After assigning `f.x = -f.y` the code copies that overwritten X into Y. The supposed 16-unit lateral offset becomes `(-16 × dy, -16 × dy, 0)`. A +X bolt traces the center three times. For a 600-unit +Y bolt, both lateral coordinates are displaced by 9,600 units. Enemy and player bolts using this shared routine are affected. The pattern predates the C++ port.

**Fix.** Compute the perpendicular from the original horizontal vector, normalize once, scale once and define vertical and zero-length behavior. Retain one hit per victim across the three traces. Check the related arithmetic in [`weapons.cpp:1193`](../../../Quake/game/weapons.cpp#L1193), [`rogue_mult_wpn.cpp:385–389`](../../../Quake/game/rogue_mult_wpn.cpp#L385) and [`ad/ad_weapons.cpp:782–784`](../../../Quake/game/ad/ad_weapons.cpp#L782). Rotate the same fixture through cardinal and diagonal directions and vary length with victims on the centerline, on either side and well outside the beam.

### 6. Explosive safety and the visible lightning beam use the wrong shot — source

[`vr_armedgrunt.cpp:2903–2984,3270–3274,3321–3350,3564–3575`](../../../Quake/game/vr_armedgrunt.cpp#L2903) · [`weapons.cpp:3110–3120,3142,3538–3555,3579–3587`](../../../Quake/game/weapons.cpp#L3110)

`VR_AG_SetHand` receives aim by value. It places the prop, sets the muzzle and can converge the shot toward the target, changing `handrot`. The blast check then reconstructs a muzzle and uses the caller's original direction. A close corner can pass preflight while the real rocket hits it, or block an otherwise clear shot. Convergence operates in multiplayer too. The armed lightning effect similarly retraces with the earlier direction after the damage routine has fired.

**Fix.** Return the resolved muzzle and direction from one function. Use that result for preflight, projectile launch and damage. Emit effects from the actual traced segments. At short range test cover on each side, dual wielding, deliberate inaccuracy, kick and single-player drawn alignment. Assert the predicted first obstruction matches the fired one for a straight rocket.

### 7. A second player can stall an armed enemy in shove range — source, co-op and split-screen

[`vr_enemyshove.cpp:66–92,146–151,295–310,346,387`](../../../Quake/game/vr_enemyshove.cpp#L66) · [`vr_armedgrunt.cpp:1145–1184,1195–1237,5186–5189`](../../../Quake/game/vr_armedgrunt.cpp#L1145) · [`vr/vr_cvars.inc:4675–4677`](../../../Quake/vr/vr_cvars.inc#L4675) · [`vr/vr_tunables.inc:1573`](../../../Quake/vr/vr_tunables.inc#L1573)

The selection loop picks the nearest visible player, then rejects the result if that player differs from the current enemy. The close-combat caller can consume the whole turn even after repeated rejection. With a ready grounded grunt at (0, 0), current enemy A at (36, 0), visible B at (0, 33) and reach 50, B wins and is rejected. The approach step is at most `36 − (50 − 12) = −2`. The hold branch returns success, so no approach, shot or shove need happen while everyone stays put.

**Fix.** If engaged, validate just the current enemy. Search for the nearest valid candidate only where unengaged selection is allowed. Distinguish a real windup or cooldown from no eligible target. Recheck solid obstruction at delayed contact before damage and displacement. The existing distance, height and arc tests cannot detect a door closing mid-swing. Swap A and B's seat order and close a door between windup and contact.

## P2 · State transitions, perception and patrols

### 8. A heard clue can leave the monster chasing a stale marker

[`vr_stealth.cpp:1879–1888,1953,1991–1992,2293–2330,2823–2843,2911–2913`](../../../Quake/game/vr_stealth.cpp#L1879) · [`vr_ai_props.cpp:281–289`](../../../Quake/game/vr_ai_props.cpp#L281)

The trail owns `goalentity` while the player is hidden. A nearby noise leaves the marker installed but resets `stl_trail` to zero so the next unseen tick can move it. If the player becomes visible first, reacquisition calls `TrailOff` only for a nonzero phase. The old marker survives. The navigation guard may reject it because it is neither the enemy nor an active trail. On reacquisition restore the enemy whenever the current goal is this monster's trail marker. Do not overwrite another subsystem's goal. Test sight loss → trail → noise → sight before the next think, then move the player away from the clue.

### 9. Patrols can stop or resume toward the wrong entity

[`ai.cpp:417–418,1007,1254–1275`](../../../Quake/game/ai.cpp#L417) · [`vr_stealth.cpp:278–284,620–631,968–981,2360–2368`](../../../Quake/game/vr_stealth.cpp#L278)

- On target death, a valid `movetarget` selects the walk animation without restoring `goalentity` from the dead enemy.
- On trail timeout, the code clears the path, including the Arcane Dimensions path, before the next alert can save it.
- A standing investigation writes `pausetime = 100000000`. Resuming the walk leaves that value in place. A second interruption before the next corner can classify a moving patrol as stationary and leave it waiting indefinitely.

Save the underlying patrol target, pause deadline, intent and yaw when leaving patrol. On returning, restore them together, skip invalidated corners and honor intentionally permanent stops. Test a death mid-patrol, loss by timeout and two alerts between the same two corners. Assert that the monster actually touches the next corner.

### 10. Investigation and return accept the wrong floor

[`vr_stealth.cpp:639–647,1704–1718,1798–1805,1835–1856,2216–2218`](../../../Quake/game/vr_stealth.cpp#L639)

The approach, search and return paths zero Z before testing arrival. A noise or saved post directly above a guard on another floor can be considered reached immediately even with a usable stairway. The trail path already checks vertical separation. Share an arrival predicate that compares horizontal tolerance and compatible floor height, with a specific rule for off-mesh links. Keep timeout, hazard and stuck exits distinct. Repeat at identical XY, 128 units apart vertically, with stairs and with no connection.

### 11. Per-player evidence is stored once per monster

[`vr_leanaim.cpp:108–115,123–145,153–155`](../../../Quake/game/vr_leanaim.cpp#L108) · [`vr_stealth.cpp:1195–1197,1295–1300,1512–1529`](../../../Quake/game/vr_stealth.cpp#L1195)

A's recent exposure can start B's lean reaction timer or affect spread after a target switch. The fields identify the monster and time, but omit the observed player. Two simultaneous beams also overwrite one `stl_lit_by` value, giving the last visitor the full illumination credit. Associate recent observations with a player handle that includes lifetime. If only one lean target is supported, reset on identity change. For illumination, use a small active set or a per-client bit mask with expiry. Test alternating peeks, simultaneous beams, reversed connection order and reusing a disconnected slot.

### 12. Arcane Dimensions changes sight and steering rules on waking

[`ad/ad_ai_subs.cpp:49–76,691–694`](../../../Quake/game/ad/ad_ai_subs.cpp#L49) · [`vr_ad_stealth.cpp:137–150`](../../../Quake/game/vr_ad_stealth.cpp#L137) · [`vr_stealth.cpp:1176`](../../../Quake/game/vr_stealth.cpp#L1176) · [`ai.cpp:271–311`](../../../Quake/game/ai.cpp#L271) · [`ad/ad_ai_states.cpp:91,174–181,261`](../../../Quake/game/ad/ad_ai_states.cpp#L91) · [`ad/ad_defs.cpp:41–57`](../../../Quake/game/ad/ad_defs.cpp#L41)

Alert acquisition goes through shared VR sight. Hostile tracking calls `ad_visible`, with different treatment of intervening geometry. An enemy can acquire through a fence or partial cover and then immediately start its loss timer without movement. Alert walking has a shared steering hook, while hostile walking goes directly to the AD movement builtin. The change in navigation policy can strand a chaser at the same obstacle it just investigated.

Separate a sight sample from the stricter clear-shot test. Share the former across the transition, and offer normal grounded hostile pursuit the same steering option after AD turret, tether and speed restrictions. Preserve special movement and attack states. Test a fence, a movable crate, a corner route and a tethered guard. Confirm intended AD-specific differences before changing compatibility behavior.

### 13. One enemy's run request can change another's movement

[`hip_mon_arma.cpp:419–421,1231–1240`](../../../Quake/game/hip_mon_arma.cpp#L419) · [`ai.cpp:1342–1345,1388–1399`](../../../Quake/game/ai.cpp#L1342)

Armagon sets global `RUN_STRAIGHT_` before calling `ai_run`. An attack, dodge or other early exit can leave the request set. The next eligible walker consumes it and can override its normal pursuit with a straight step. Pass a movement option to the call, or capture and clear the pending request on entry before any callbacks. Reverse the think order of Armagon starting an attack and a grunt facing a corner.

A separate fallback in [`ai.cpp:149–154`](../../../Quake/game/ai.cpp#L149) calls `FoundTarget` only when `checkclient` returned no client. Exercise the end of a follow path with no old enemy, both with and without a visible player. Only pass a validated target to acquisition.

## P2 · Navigation and movement

### 14. Large doors and lift shafts can lose polygon flags

[`vr/vr_nav.cpp:2714–2758,2772–2794`](../../../Quake/vr/vr_nav.cpp#L2714) · [`vr/external/recastnavigation/Detour/Source/DetourNavMeshQuery.cpp:937`](../../../Quake/vr/external/recastnavigation/Detour/Source/DetourNavMeshQuery.cpp#L937)

Both queries use 128 references and check only failure. Detour reports truncation as `DT_SUCCESS | DT_BUFFER_TOO_SMALL`. The mover path can then cache the incomplete result until its bounds change. Walkable polygons can remain under a closed door or retain incorrect shaft costs. Stream results through `dtPolyQuery` with the existing boarding and vertical filters, or retry on overflow using reusable storage. For a dense door spanning more than 128 candidates, compare the affected set against a full enumeration on close, unchanged refresh and reopen.

### 15. Path reuse lacks mesh identity

[`vr/vr_nav.cpp:6190–6206,6239–6243,6287,6318,6531–6556,6622–6625`](../../../Quake/vr/vr_nav.cpp#L6190) · [`vr/vr_hull.cpp:6173–6176,6511–6520`](../../../Quake/vr/vr_hull.cpp#L6173)

A changed hull class requests a repath, yet `chaseSearch` may carry `pathBest` forward on generation and filter alone. Classes can share the same generation number. Detour polygon references are local to a mesh. Matching numeric start and best references can let `keepWay` copy an old corridor into the new class. The reuse requires those collisions, so this is a conditional risk. Invalidate corridor, link, partial search and backoff state on class change. Include class identity in the reuse key. Switch a live hull between radii 12 and 16 during a partial chase and verify each adjacent pair against the new mesh.

### 16. Fallback movement is asymmetric and rolls back only position

[`sv_move.c:201–249,280–289,340–348`](../../../Quake/sv_move.c#L201)

`SV_StepDirection` tests a signed, unwrapped yaw error against the positive interval 45–315. A −90° turn passes and a +90° turn cancels translation. Cancelling restores origin alone after a trial step may have updated ground entity and flags. The southwest diagonal in the fallback chase is 215° while the other diagonals are 45° apart from the axes. These are legacy behaviors present in the imported movement code (`db613ab35d`). Check demo and mod compatibility before changing them. Test mirrored 90° turns, wraparound at 0°, a lift edge and all eight fallback headings. Use shortest-angle magnitude and the same proposed step as finding 4.

### 17. Armed turn-back steps apply speed twice

[`vr_armedgrunt.cpp:719–737,1075–1083`](../../../Quake/game/vr_armedgrunt.cpp#L719) · [`vr_armedgrunt_ai.cpp:108–113,136–141`](../../../Quake/game/vr_armedgrunt_ai.cpp#L108)

The turn-back branch introduced in `6af59579ba` passes `dist × speed` to a helper that delegates to `VR_AG_Walk`, which applies speed again. On a clear path with a heading error over about 70°, a 2× multiplier becomes 4× before directional scaling. Pass raw distance and apply attribute and directional scaling at one boundary. Test 0.5×, 1× and 2× with strafe and back modifiers at 1.

### 18. Failed navigation tile replacement discards the recovery data

[`vr/vr_nav.cpp:3321–3356,3499–3506,3514–3540,3583–3600`](../../../Quake/vr/vr_nav.cpp#L3321)

`restoreTile` removes the live tile before allocating its replacement. Allocation or insertion failure still releases the saved original and increments the restored counter. The asynchronous application path similarly discards a failed insertion. A tile with no walkable surface is a valid result, but the code needs to distinguish that from an internal failure. Return a typed result for empty, built or failed. Stage data before removal, keep the backup until success, flag failed tiles for retry and count errors separately. Inject a failed allocation and a rejected insert, then check reachability and the next retry after moving the prop away.

## P2 · Fighting and weapon handling

### 19. Launcher retreat can preempt dead-target recovery

[`vr_armedgrunt.cpp:686–704,756–759,5129–5136,5196–5242`](../../../Quake/game/vr_armedgrunt.cpp#L686) · [`ai.cpp:1254–1278`](../../../Quake/game/ai.cpp#L1254)

The armed run loop checks for a null enemy before tactics. Its explosive branch checks geometric sight and range and can return before the shared dead, freed or charmed target handling. A dead target also fails the range check used to build impatience. A cornered launcher can keep backing away from a visible corpse while a live old enemy waits. Resolve invalid targets once before tactics. Put a dead player 70–90 units away, block retreat, keep a second player as `oldenemy` and verify retargeting on the next eligible think.

### 20. Friendly-fire decisions can be ignored or rolled several times

[`vr_armedgrunt.cpp:3128–3144,3166–3179,3365,5491–5525`](../../../Quake/game/vr_armedgrunt.cpp#L3128) · [`vr/vr_tunables.inc:1280,1311`](../../../Quake/vr/vr_tunables.inc#L1280)

The eye-line branch calls `VR_AG_FriendHold` when an ally blocks sight and then always declines the shot. Care 0, a probability roll authorizing fire and a give-up timeout can all be ignored. The timeout is reset even when the shot remains blocked. Later muzzle and firing checks can make independent decisions. Carry one decision per attack and blocker through the stages. Revalidate physical cover and newly entered blockers. Test a stationary ally across the full eye and muzzle lines with exposed aiming on and off, care 0 and 1, and a short give-up delay. The moving-ally test below does not isolate this branch.

### 21. The Crystal Lance can be picked up again while unusable

[`vr_armedgrunt.cpp:3314,3972–3975,4004–4008,4177,4704–4708,4890–4896`](../../../Quake/game/vr_armedgrunt.cpp#L3314)

The six-cell shot cost (`a12faa1b8f`) is used for firing and checking depletion. Selection bypasses the rejected-weapon record for any positive clip, and pickup completion treats one cell as usable. A discarded 1–5 cell Lance can be taken again without enough ammunition for a shot. Use one ammunition predicate based on the actual variant and shot cost. Distinguish a reloadable weapon with reserve from one already rejected without reserve. Check 0, 1, 5 and 6 cells, both hands, and an external refill.

### 22. A direct beam hit can remove its own sneak bonus

[`weapons.cpp:3196`](../../../Quake/game/weapons.cpp#L3196) · [`dwell/dw_items.cpp:656–671,696`](../../../Quake/game/dwell/dw_items.cpp#L656) · [`vr_stealth.cpp:3074–3100,3132–3141`](../../../Quake/game/vr_stealth.cpp#L3074) · [`combat.cpp:2200`](../../../Quake/game/combat.cpp#L2200)

Lightning and Lance send a graze alert before damage and pass world as the victim to exclude. A direct victim can therefore become alert before the default 1.25× sneak multiplier is calculated. The Lance also submits its full 8,192-unit segment before clipping it, so enemies beyond a solid wall can hear an impossible near miss. Accumulate actual traced segments and directly hit entities. Apply damage against the pre-hit awareness state, then emit grazes for eligible bystanders. Test an unsuspecting victim, a near miss and a guard behind a wall.

### 23. Portal and water behavior diverge between shooters

[`vr_portal_ai.cpp:152–174`](../../../Quake/game/vr_portal_ai.cpp#L152) · [`weapons.cpp:3268,3313–3360,3451–3463,3547–3555`](../../../Quake/game/weapons.cpp#L3268) · [`vr_armedgrunt.cpp:2814–2817`](../../../Quake/game/vr_armedgrunt.cpp#L2814) · [`hip_mon_arma.cpp:54`](../../../Quake/game/hip_mon_arma.cpp#L54)

A monster's direct beam calls water conduction unconditionally. The portal branch returns before that call. The player's beam uses a guarded final segment. Compare water damage with `vr_lg_water` off and on for a direct beam and a portal exit. Share the final-segment conduction rule and ensure each intended contact fires once.

Separately, armed aim lag subtracts the target's untransformed velocity from a portal-transformed position. Transform both into the shooter's frame via the point and vector helpers. Compare lateral motion through a 90° gate to an equivalent unobstructed shot.

## P2 · Deathmatch bots

### 24. Evaluating a dropped gun can transfer it through a wall

[`frikbot/bot_ai.cpp:684–697,871–897,920–944`](../../../Quake/game/frikbot/bot_ai.cpp#L684) · [`frikbot/bot_nav.cpp:250–271`](../../../Quake/game/frikbot/bot_nav.cpp#L250) · [`vr_wpnholster.cpp:569–589`](../../../Quake/game/vr_wpnholster.cpp#L569)

`priority_for_thing` takes a qualifying thrown weapon within 150 units if it has no current waypoint. The hand-touch routine installs the instance and removes the prop. Scoring then returns zero, so a later visibility test cannot protect the pickup. The nav scan prechecks visibility only for players. Several candidates can be consumed in one scan. Keep evaluation free of inventory mutations and execute at most one selected, still reachable pickup. Test two distinct guns behind a thin wall, one moved into view and one already being force-grabbed, with bot navigation both ways.

### 25. A remembered foe can outlive the bot's memory limit

[`frikbot/bot_nav.cpp:227–230,277,304–323,341–350,393–402`](../../../Quake/game/frikbot/bot_nav.cpp#L227) · [`frikbot/bot_ai.cpp:220–279,324`](../../../Quake/game/frikbot/bot_ai.cpp#L220) · `docs/vr-port/NAVMESH.md:594–609`

With optional `vr_bot_navmesh 1`, looking for a goal without waypoints can select a visible opponent with reason 2. On losing sight, the reason should become remembered pursuit (1), but it is written only if the entity changes. On memory or range expiry the stack fallback can revive the same reason-2 target and continue routing to its live position. Progress extends the search. Reevaluate goal reason as well as identity, and enforce memory for hostile player goals across fallback paths. Preserve deliberate co-op following. Set memory to 0.5 s, hide a moving opponent and track the goal after expiry.

### 26. Cached bot movement misses precision changes

[`frikbot/bot_phys.cpp:34–54`](../../../Quake/game/frikbot/bot_phys.cpp#L34) · [`frikbot/bot_ai.cpp:544–548`](../../../Quake/game/frikbot/bot_ai.cpp#L544) · [`frikbot/bot_nav.cpp:371`](../../../Quake/game/frikbot/bot_nav.cpp#L371)

`movevect` depends on input keys and `AI_PRECISION`, but the cache key only contains keys. Hold forward while entering or leaving a precision waypoint. The previous 400 or 200 speed can persist until the keys change. Recompute the three components or key on both inputs. Also check freeze during dual fire. [`frikbot/bot_ai.cpp:1122–1127,1158`](../../../Quake/game/frikbot/bot_ai.cpp#L1122) clears some controls but omits `button3`, which [`frikbot/bot_fight.cpp:1202`](../../../Quake/game/frikbot/bot_fight.cpp#L1202) sets and [`weapons.cpp:6476–6503`](../../../Quake/game/weapons.cpp#L6476) consumes.

## Measurements and optimization order

### Headless stress captures

I used the existing Windows no-LTO build 26964 (`0afb6d3+dirty`), mock VR, fixed 90 Hz game time, `vr_mock_fast 2`, 256 × 256 mock eyes and no sound. Each map had **one 1,152-frame sample** after setup. These deliberately crowded fights include physics, effects and the rest of the server. They do not measure headset frame delivery. Other processes were active on this workstation. Repeat on the target hardware before setting release thresholds.

| Metric | E4M7 | AD Tears |
| --- | ---: | ---: |
| Living monsters at capture start → end | 79 → 65 | 520 → 469 |
| Awake Box3D bodies at start | 142 | 2,400 |
| Frame time mean / p95 | 1.46 / 2.63 ms | 14.60 / 28.89 ms |
| Frame time p99 / max | 3.39 / 8.20 ms | 39.16 / 73.70 ms |
| Server mean / p99 / max | 0.98 / 2.50 / 7.13 ms | 12.59 / 36.72 / 70.72 ms |
| Frames over 11 ms / over 33 ms | 0 / 0 | 916 / 30 |
| Traces per frame p99 / max | 589 / 3,800 | 3,128 / 6,130 |
| Main-thread allocation requests per frame mean / p99 / max | 4.04 / 28 / 747 | 38.34 / 286 / 2,359 |

At 90 Hz the entire frame has 11.11 ms. AD's server average alone exceeded that budget. This is a stress case with spawning, combat, debris and many moving bodies. The engine's 11 ms counter uses its own threshold. The maxima in separate rows need not coincide. [`vr/vr_bench.cpp:256–261,563–578,823–850`](../../../Quake/vr/vr_bench.cpp#L256) defines the allocation counters and phase percentiles.

### Where the time and memory went

In a **separate** run of the AD setup I captured 280 ticks with `vr_svtickprof` and then 300 frames with `vr_alloc_sites`. The profiler adds overhead. Its 28.17 ms/tick total and zero lost scopes give a useful ranking. Do not mix these timings with the uninstrumented benchmark or sum nested rows.

| Scope | Calls per tick | Own ms/tick | Inclusive ms/tick | Interpretation |
| --- | ---: | ---: | ---: | --- |
| Box3D frame | 1 | 8.71 | 13.17 | Largest contributor, including many traces and relinks |
| `VR_AG_PropThink` | 182.10 | 0.97 | 4.45 | Largest individual enemy callback in the profile |
| `SV_Move` across all callers | 1,430.69 | 4.09 | 4.11 | About 751 calls came from Box3D |
| `SV_TouchLinks` across all callers | 1,485.90 | 2.05 | 2.27 | Inspect unchanged transforms before reissuing links |
| `navsteer` | 25.06 | 1.14 | 1.29 | Worth tuning after the first two rows |
| `find` across all callers | 3,358.73 | 1.13 | 1.13 | About 935 calls came from the prop think scope |

The heap sample recorded **7,659 requests** (221 new, 7,423 malloc, 15 calloc) and 9,498 releases. The busiest sampled frame had 204 requests, all attributed to island creation. The 2,359 maximum in the longer benchmark window was captured separately. Its precise call sites are unknown.

#### 1. Reduce physics island churn and redundant links first

[`vr/external/box3d/src/body.c:110–120`](../../../Quake/vr/external/box3d/src/body.c#L110) · [`vr/external/box3d/src/island.c:34–42,69–78`](../../../Quake/vr/external/box3d/src/island.c#L34) · [`vr/external/box3d/src/core.c:214–221`](../../../Quake/vr/external/box3d/src/core.c#L214)

The stack sampler attributed **7,330 mallocs, 594,112 bytes** to `b3GrowAlloc ← b3CreateIslandForBody`. This is about 96% of requests by count. It measures the first push into a new island's body array. It does not establish that all of those islands came from monsters. Trace body creation, wake, transfer and destruction by owner type before tuning the vendor code. Investigate reuse of frequently recycled bodies and capacity for the first few island members. Avoid embedding self-referential pointers in movable arrays. Bound retained storage and compare peak memory and step time.

Box3D also accounted for about 1,223 server links/tick in the profile. Record how often origin, hull bounds, solid state and touch requirements were unchanged. Skip a link only when the engine can guarantee equivalent collision and trigger results. Protect sleeping-body wakeups, moving platforms, grabs and contact callbacks with regression tests.

#### 2. Share perception and interaction work across an armed owner's two hands

[`vr_armedgrunt.cpp:1645–1689,1761–1833`](../../../Quake/game/vr_armedgrunt.cpp#L1645) · [`vr_armedgrunt_guard.cpp:681–741`](../../../Quake/game/vr_armedgrunt_guard.cpp#L681) · [`vr_armedgrunt_play.cpp:1519–1570,1612–1657`](../../../Quake/game/vr_armedgrunt_play.cpp#L1519) · [`vr_armedgrunt_parry.cpp:1568–1577,1608–1714`](../../../Quake/game/vr_armedgrunt_parry.cpp#L1568) · [`vr_armedgrunt_pose.cpp:2903–2953`](../../../Quake/game/vr_armedgrunt_pose.cpp#L2903)

The prop callback already has distance and idle throttling. Its measured descendants still include about 115 pose calls, 139 strike checks, 161 parry checks and 131 radius queries per tick. The `find` calls beneath it alone cost 0.85 ms/tick in the instrumented run. Several helpers enumerate players and inspect near contacts separately. Reuse a compact active-player list in stable edict order and a per-owner proximity result covering both hands. Check nearby moving threats conservatively before detailed contact work. Share owner-level state without merging weapon-specific geometry. Respect fast throws, an incoming melee blow, pose changes, tugs, deaths and ragfire on the current tick. Base distance and visibility on all relevant players.

For an inexpensive first patch, guard log construction in [`vr_armedgrunt.cpp:3642–3663`](../../../Quake/game/vr_armedgrunt.cpp#L3642). `VR_AG_Log` checks the debug setting at line 74 after callers have formatted strings. The dual path even fetches the muzzle and two pose values only for the message. Move those reads inside the logging guard.

#### 3. Remove measured chase allocations and bound worst-case searches

[`vr/vr_nav.cpp:245,261,6051–6111,6140–6171,6243–6255,6326–6355,6620–6625`](../../../Quake/vr/vr_nav.cpp#L245) · [`vr/vr_entref.hpp:77–88`](../../../Quake/vr/vr_entref.hpp#L77)

- **Measured allocations.** The 300-frame sample recorded **46 allocations / 117,108 bytes** growing `ShareIsland::reach` and **29 / 2,344 bytes** copying corridors into `Agent::path`. The first vector grows by pushing a reference for each visited node, then sorting and deduplicating. Reserve the known node count in one growth when necessary and retain the high-water capacity under a cap. Use a short inline corridor or reusable capacity sized from path-length histograms. `PerEdict<Agent>` expands up to the largest entity index, so a large inline path on every empty slot would waste memory. Consider a compact active-agent array with generation-checked indices only if the measured footprint warrants it.
- **Observed search mix.** After resetting the counters in the AD benchmark, `vr_nav_sharestats` reported 1,985 full searches, 1,745 shared, 454 out-of-nodes events, 2,402 retained routes and 44 floods averaging 275 μs. The search counters reported 1,450 host frames and 0.2661 ms per host frame. The benchmark captured 1,152 frames. Keep those denominators separate. Shared searches here averaged 161.6 μs and full searches 52.3 μs. They handle different populations, so the comparison cannot determine the cost of disabling sharing.
- **Worst case.** Out-of-nodes handling can synchronously walk a directed island in O(vertices + edges), resize membership storage and scan edge midpoints for a moving target. There are already eight flood slots, 32 share slots per class and a limit of one new flood per class per simulation time. Keep that sharing. Instrument maximum work per tick and invalidations by cause. Reuse class-local tile offsets and consider nearest-tile bounds to prune exact edge scans on large islands. Retain one-way links, filter and generation keys and stable tie-breaking. Avoid allocating maximum storage for every class and slot up front.
- **Separate reach query.** [`vr_ai_props.cpp:192–224`](../../../Quake/game/vr_ai_props.cpp#L192) → [`vr/vr_nav.cpp:6776–6786,5091–5119`](../../../Quake/vr/vr_nav.cpp#L6776) runs a full Detour path for level-separated melee checks outside chase sharing. Count duplicate queries, then memoize identical results within the tick by class, generation, filter, start and goal. Preserve an unknown or truncated result when the node or output buffer limit is hit. A partial chase corridor alone cannot answer whole-path reachability.

#### 4. Bound tile application and mover refresh

[`vr/vr_nav.cpp:2414–2425,2477–2500,2621–2647,3298–3318,3514–3540,3706–3759,3783–3795,6519,7355–7360`](../../../Quake/vr/vr_nav.cpp#L2414) · [`vr/vr_diskcache.cpp:959`](../../../Quake/vr/vr_diskcache.cpp#L959)

The AD run's first four prop batches rebuilt 187 tiles. They spent **23.55 ms total applying on the main thread, 6.39 ms worst batch**, already recorded before the benchmark window. The worst 452.7 ms worker batch ran on the pool. Neither value establishes a single 23.55 ms stall. The final cumulative main-thread total over twelve batches was 27.46 ms. Zero deadline waits were logged.

`afterTilesChanged` scans the agent index and validates each matching path. Measure tile removal, link reconstruction and invalidation separately. Keep a compact list of active agents per class and check paths touching dirty tiles. Pre-stage large initial batches as part of map readiness or schedule deterministic publication groups that preserve a consistent mesh. Avoid slicing by wall time during repeatable simulation.

Mover refresh still sweeps all edicts to find new and deferred classes. It averaged 939 μs per actual refresh over 67 refreshes in the AD sample. Register changes at spawn, activation and hull change, with a fallback audit for mods. The world-tick entry is also called per steer. Retain its cadence checks until publication semantics are centralized. A new class cache hit reads, checksums and deserializes synchronously. Measure live first-spawn misses and hits separately. Cache writes already run asynchronously after main-thread preparation.

#### 5. Reduce crowd, ballistic and hearing work where it multiplies

These are source-based opportunities. Measure each in its specific workload before adding an index.

| Path | Work to eliminate | Smallest useful change |
| --- | --- | --- |
| [`vr/vr_nav.cpp:5692–5707,5726–5766,5918–5931`](../../../Quake/vr/vr_nav.cpp#L5692) | The crowd snapshot is built once, then every steering agent checks every walker. Each melee claimant also compacts all recent claims. | Reject self, height and squared distance before square root. If large crowds still dominate, use stable neighboring cells and a per-goal mask with expiration. All slots occupied currently falls through to the preferred, already taken slot. Give that case an explicit overflow policy. |
| [`weapons.cpp:2761`](../../../Quake/game/weapons.cpp#L2761), [`vr_armedgrunt_shot.cpp:345–404,439–448,521,599–605`](../../../Quake/game/vr_armedgrunt_shot.cpp#L345) | With both default settings enabled ([`vr/vr_cvars.inc:3562,3574`](../../../Quake/vr/vr_cvars.inc#L3562)), P pellets visit W indexed weapon props twice, up to 2PW candidate visits plus detailed hand and weapon tests. | Combine traversal and broad-phase culling while keeping independent closest exact blocker and padded disarm hits. Revalidate after an earlier pellet disarms or removes a prop. |
| [`vr_stealth.cpp:2478–2501,2521–2531,2573–2592,2607,3039–3045`](../../../Quake/game/vr_stealth.cpp#L2478) | World blasts pass a different ignored listener to the corner cache. Each qualifying blocked listener can repeat 16 source rays. Fifty qualifying listeners imply 800 source rays before up to 12 listener probes apiece. | Share source-side geometry for a noise event where collision masks and owner exclusions permit it. Retain listener-specific ear tests, liquid and portal rules. Count rays and compare the alerted set. |
| [`vr/vr_builtins_held.inc:597–627`](../../../Quake/vr/vr_builtins_held.inc#L597), [`vr/vr_drawnpose.cpp:270–285`](../../../Quake/vr/vr_drawnpose.cpp#L270), [`vr_armedgrunt_pose.cpp:466–493,2979–2980`](../../../Quake/game/vr_armedgrunt_pose.cpp#L466) | A successful hand or shoulder query creates a fresh vector and copies a posed mesh to average a subset of vertices. Live casting calls this test-oriented path repeatedly. | Use the server anchors from finding 3. For diagnostics, borrow a lifetime-bounded view or cache the subset average per pose. Guard measurement-only shoulder work. |
| [`vr_stealth.cpp:2427–2461`](../../../Quake/game/vr_stealth.cpp#L2427) | A local radius result is converted into a linked list through shared `stl_next` fields. Nested gathers can overwrite the outer traversal. | Iterate a local filtered list or caller-owned scratch with stable handles. Keep nested iterations independent. Pooled noise entities are distinct from C++ heap allocation. |

## Cleanup and architecture

### Small deletions with clear boundaries

| Location | Candidate | Preserve |
| --- | --- | --- |
| [`fight.cpp:927,938–941,970–991`](../../../Quake/game/fight.cpp#L927) | `OgreCheckAttack` assigns `chance` without reading it and tests the same cooldown twice. Remove the unused local, assignments and redundant check. | Current melee, range, line and cooldown behavior. Introducing a probability roll would change difficulty and random sequence. |
| [`sv_move.c:51–112`](../../../Quake/sv_move.c#L51) | Unread `c_yes` and `c_no` counters and the unused `bottom` maximum in `SV_CheckBottom`. | Center and corner support checks, particularly `mid`. Check external symbol users in other build configurations. |
| [`vr_ai_props.cpp:141`](../../../Quake/game/vr_ai_props.cpp#L141), [`game_fields.h:1475`](../../../Quake/game/game_fields.h#L1475) | `vr_detour_prop` has a write and no in-tree gameplay reader. Remove the write. | Serialized field layout and offsets until compatibility is checked. |
| [`vr/vr_nav.cpp:471–478,3258,3270–3291`](../../../Quake/vr/vr_nav.cpp#L471) | `PropTrack::turn` is assigned without a reader. | `markTurn`, which detects obstacle rotation. |
| [`vr_armedgrunt.cpp:134–146`](../../../Quake/game/vr_armedgrunt.cpp#L134) | Second `WID_NAILPISTOL` condition after an earlier unconditional return for that weapon. | The revolver and flare gun cases. |
| [`vr_ad_stealth.cpp:104–122`](../../../Quake/game/vr_ad_stealth.cpp#L104), [`vr_stealth_test.cpp:92,427`](../../../Quake/game/vr_stealth_test.cpp#L92), [`game_table.cpp:24–26,9229–9230`](../../../Quake/game/game_table.cpp#L24) | Test-only reset and use helpers are registered as ordinary functions. Move implementations behind the existing test build boundary. | Table numbering via `QVR_TEST_FN`, including null slots when tests are excluded. |

Keep classic pursuit when a mesh is unavailable, FrikBot's waypoint logic, flying and swimming movement, mod-specific restrictions and arena behavior. The bot pickup test below actually exercised the waypoint path. The most useful simplification is to share rules and decisions where implementations have drifted.

### Small type and ownership changes

1. **One goal transition per monster.** Express the current intent as patrol, investigate, trail, chase, pickup or scripted movement with a lifetime-checked target. Keep the saved patrol separately. Entry and exit own the marker and update the legacy `goalentity`, `movetarget` and mod field together. Start with findings 8–10 and 19, without changing the saved-game layout.
2. **One typed steering result.** [`vr_ai_props.cpp:281–351`](../../../Quake/game/vr_ai_props.cpp#L281) currently asks for yaw, tests a negative sentinel and then queries `navlink` for a numeric action. Return a result with an explicit status, yaw and action such as walk, controlled drop or wait. Keep mesh pending, unreachable, path truncated and policy-disabled distinct until the compatibility adapter maps them to the older API. Use a scoped link-phase enum for boarding, riding and leaving a lift.
3. **One movement contract.** Carry base stride into the movement policy and apply speed once. Let collision produce a proposed step, then commit any accepted movement and fire touches. Keep transient flags and Armagon's straight-run request local to the call.
4. **One resolved shot.** Use a small value containing shooter and weapon handles, sampled aim, final origin and unit direction, and a distinct blocker decision. Subsequent code can read the same geometry through portals and from either hand. Encapsulate writes to VM globals at the existing boundary. Retain the RNG order for behavior-preserving changes.
5. **Prefer targeted replacements.** Keep the existing engine/game binding, edict lifetime tracking, indexed searches and asynchronous tile generation. Convert the affected state transitions and hot loops as they are tested. Avoid a new behavior-tree framework or wholesale conversion of translated code for this work.

## Test reliability and reproduction

### Two observed harness problems

**Online co-op test 102.** [`Misc/quakevr/multiplayer/stealth_mp_test.sh:12–19`](../../../Misc/quakevr/multiplayer/stealth_mp_test.sh#L12) expects the server to drive the guest after setup. [`vr_stealth_test2.cpp:772,840,889–892`](../../../Quake/game/vr_stealth_test2.cpp#L772) sends lamp and shutdown commands. [`cl_parse.c:1169–1173`](../../../Quake/cl_parse.c#L1169) rejects the disallowed commands. In a two-process reproduction the guest logged that it ignored `vr_flashlight_toggle` and `quit`. The lamp stayed on, the host-light phase detected the wrong player and the guest needed the runner's time cap. With guest-local actions, 6/6 passed and the processes exited. Move toggles and shutdown into the guest script and wait for confirmation of actual lamp state before scoring. Preserve the client command restrictions. Use explicit seat-local actions in split-screen too.

**Friendly-fire test 63.** [`vr_armedgrunt_bugs_test.cpp:446–447,515–537`](../../../Quake/game/vr_armedgrunt_bugs_test.cpp#L446) queues the care change through `localcmd` ([`pr_cmds.c:1057`](../../../Quake/pr_cmds.c#L1057)). It accepts a zero-hit careless baseline as success if the player took damage. With `vr_waitprint` holding the command buffer I observed care **1 → 1**, friendly hits **0 → 0** and a PASS. With `vr_test_quiton` and `vr_waitquiton` the actual values were **0 → 1**, hits **12 → 0**, holds **0 → 16**, and the careful phase dealt 222.8 damage to the player. Both runs reported success. Wait for the requested tunable value, assert it before each phase, require a demonstrated opportunity to hit the ally and report an unexercised baseline separately. Restore the original tunable even on failure.

### Replay notes

All test instances used private configuration and logs under `scratch/ai-review-0afb6d36/`. I made no gameplay, engine or installed asset changes. Local scripts expanded `waitN` into N separate `wait` commands. Unless mentioned otherwise the runs used `sv_random_seed 7`, `vr_fixed_frames 1`, `vr_fixed_frames_rate 90`, `vr_backend mock`, `vr_mock_fast 2` and `sv_autosave 0`. The split and bot runs used `-flatscreenmode -noudp`, the single-player mock runs `-vrmode -noudp`. The two-process run used real time and loopback UDP.

| Check | Setup and sequence | Evidence in local scratch |
| --- | --- | --- |
| Split perception | Co-op, maxplayers 4, E1M1. Wait 100, `seat_fill 2` or `4`, wait 260. God mode on. Place seats 1 and 2 at `480 -250 88 0 90 0` and `420 -352 88 0 90 0`. Extra seats at `-272 2928 -40` and `-360 2928 -40`. Wait 60, clip seat 2's lamp to head right, wait 5, turn it on, wait 30. Run `vr_stealth_debug 2` and `vr_stealth_test 102`. After 18 frames toggle seat 2 off. Toggle back on after `coop_meter_host_lit`. | `coop2/controlled.log`, `coop4/controlled.log` |
| Online perception | Mock VR listen server `-listen 2 -ip 127.0.0.1` and a second client. Same map and starting pair. Set `vr_stealth_test_quitclient 0`. Guest toggles its lamp locally on `coop_client_lamp_known` and `coop_meter_host_lit`, then disconnects on the completion message. | `coop4/online.log`, `coop2/guest-driven.log`, `coop4/guest-driven.log` |
| Trail | `vr_nav_cache 0` or populated `1`, E1M1, wait 60, `god`, `vr_weapon_grip_mode 1`, `impulse 9`, wait 5, `vr_stealth_test 125`, wait 30, `vr_nav_info` and `vr_nav_hash`, wait 1,600 and `vr_nav_sharestats`. For the diagnostic variant insert `vr_nav_info` halfway through the first wait. | `coop2/navcache0.log`, `trail/navcache1.log`, `trail/navjoin.log` |
| Friendly fire | Seed 1, `vrtesthall`, wait 30, `developer 1`, `vr_test_quiton "agtest: test 63 over"`, `vr_agrunt_test 63` and `vr_waitquiton 4800`. Compare with waiting for the same text through `vr_waitprint`. | `coop2/friendly.log`, `coop2/friendly-q.log` |
| Bot smoke tests | Deathmatch E1M1, `vr_dm_test 19` then `20`. Nine individual PASS lines. Nav chase reached 93 units in 269 frames. With nav off, nearest was 320 in 1,800 frames. Rocket pickup used a waypoint in 110 frames. The runner waited for the cvar to clear. There was no suite-wide verdict. | `coop4/bots.log` |
| Stress | Skill 2, benchmark and particle seeds 7, nav cache off. E4M7 or `vr_campaign_native ad` and `ad_tears`. Wait 240, `god 1`, `vr_test_monsters 4`, wait 30, `vr_test_monsters 2`, wait 90, `vr_nav_info`, `vr_nav_sharestats reset`, `vr_bench_begin <tag> 1152`. Wait 1,160 and print both navigation reports. | `trail/stress.log`, `trail/stressad.log`, `trail/quakevr/profile/bench/ai_review_m7.json` and `ai_review_tears.json` |
| Attribution | Repeat AD setup. Replace benchmark with `vr_svtickprof start`, wait 280, stop, print 65 rows and max 28. Wait 5, `vr_alloc_sites 300 100 1` and wait 320. | `trail/profad.log` |

### What remains unverified

- I used an existing executable. Its build date changed during the review. The logs identify the same dirty revision and build number across two build dates. The source checkout also had concurrent edits, so a few line numbers may shift. No clean rebuild, full suite, automated bisect or machine-isolated performance comparison was performed.
- The mock covered simulation and local UDP. Physical VR, standalone Quest, real network latency and packet loss, dedicated-server operation, mixed VR/flat peers and all mod combinations remain unverified. A two-player loopback pass cannot establish four-player online parity.
- After fixes, replay the same fixtures in single-player flat and VR, two through four local seats, mixed listen-server clients and a dedicated server. Swap host and guest roles. Compare authoritative target identity, perception time, goal changes, position, grounded state, shot endpoints, victims and damage. Exercise save/load during alert, a moving lift, a trail and a dropped weapon. Include disconnect and edict reuse.
- For optimization changes, repeat each workload with and without the patch at fixed seed on the same hardware. Capture uninstrumented p95, p99, maximum, over-budget counts and main-thread allocations. Collect stacks separately. Compare against identical gameplay outcomes before accepting speedups. Include a normal encounter, the two crowded scenes, a moving unreachable target, a doorway blast and a close-range dual-weapon fight.

**Suggested landing order.** Repair the two misleading tests and add the player-count and cache regressions. Fix observation cadence and mesh publication. Then address pose authority, motion side effects, beam geometry, target transitions and friendly-fire policy in independent changes. Benchmark the measured bottlenecks one at a time and keep behavior-preserving deletions separate.

## Files to delete

The temporary runs used `scratch/ai-review-0afb6d36/` (about 1.84 GB of private files). The workspace deletion hook prevented cleanup. The disposable files are the three instance caches (`trail/cache`, `coop2/cache`, `coop4/cache`), the copies of `id1/pak*.pak` inside each instance and `trail/ad/pak*.pak`. The logs, scripts and benchmark JSON in the same workspace contain the evidence listed above. The `quakevr` subdirectories also contain junctions to live assets in the checkout. Keep their targets intact. Do not follow junctions during cleanup.
