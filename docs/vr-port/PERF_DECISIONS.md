# Performance decisions (profiling run 2026-10-08)

The performance choices with a trade-off (a visual, behaviour, memory or default change) and the leads not done, each
with what was measured: a design record, for whoever optimises next, so that nothing is tried twice. Code comments cite
the item numbers. The runs behind it are in [archive/BENCHMARKS_LOG.md](archive/BENCHMARKS_LOG.md) (cited here as
BENCHMARKS.md with their headings). The game code was QuakeC when most of this was measured; it is C++ now.

> **Convention (archive/CVAR_TUNABLE_AUDIT_2026-12.md, section 3.7):** a round that settles an A/B knob either retires
> that knob in the same pass, or marks it "kept for A/B, reason: ...": a settled knob is not left behind with a legacy
> branch still compiled.

Setup: i9-13900K, RTX 4090, the author's settings of 2026-10-06 (through
`bench.sh --settings`), mock eyes 2048 square, paced at 90 Hz, exclusive; CPU = `cpu_busy_ms` (the frame's work less
the runtime's waits), GPU = `gpu_3d_ms` (both eyes and the mirror). Medians of 3 unless said.

## Decisions

### 1. Teleporter recursion default (`vr_portals_recursion`, now 2)

`teleporter_loop_r0..r3` (vrteleporters' loop gate filling the view: it shows itself and T's north gate; ms a frame):

| recursion | CPU before the fix (3 runs) | CPU after (1 run) | GPU 3D after | views an eye |
|---|---|---|---|---|
| 0 | 1.70 | 1.18 | 2.07 | 1 |
| 1 | 2.89 | 1.77 | 3.29 | 1 + 2 |
| 2 (default) | 3.46 | 2.04 | 3.74 | 1 + 2 + 1 |
| 3 | 3.46 | 2.04 | 3.74 | (the fourth gate is out of range here) |

ROUND21's figure (2.15 -> 6.56 ms at recursion 0 -> 2, a busy machine) is now 1.18 -> 2.04 ms (the "after" column; one
run each): most of a view's CPU was the driver validating the view array's framebuffer for every view (fixed: commit
"Slipgates: the view array's framebuffer checked when the array is made"). What is left per view is the scene drawn
again (R_RenderView: its entities, alias models, shadow selection) and its GPU (about 0.4-0.8 ms a view at 2048, deeper
views at half the pixels a side).

- **Win of a lower default**: recursion 1 saves about 0.27 ms CPU and 0.45 ms GPU against 2, only where a
  gate is seen through a gate (vrteleporters' loop, the hub's gate rooms); 0 saves 0.86 / 1.67 ms.
- **Drawback**: a gate seen through a gate shows its shimmer instead of the room behind it (1: one level deeper drawn).
- **Recommendation**: keep 2. With the fix the worst case fits a 90 Hz frame with room to spare on this machine
  (CPU about 2 ms, GPU about 3.7); a "Teleporter Detail" choice in a low graphics preset could set 1.

### 2. Shadow maps drawn again for each teleporter view

`VR_RenderShadowMaps` chooses its lights for the camera; a portal camera's choice differs (lights near the gate's
exit), so the shadow atlas is rendered again whenever the camera switches between a portal view and an ordinary one:
with a gate in view, up to four times a frame (left eye's views, left eye, right eye's views, right eye) instead of
once. `teleporter_loop_r2`: shadow maps CPU 0.26-0.32 ms against 0.17 at recursion 0; GPU 0.53 against 0.23.

- **Option**: a second atlas for the portal cameras (kept for both eyes' views), or the portal cameras' lights chosen
  once a frame from the gates in view.
- **Win**: about 0.15 ms CPU and 0.3 ms GPU a frame with a gate in view (more on a map with many shadowed lights).
- **Drawback**: memory (a second atlas: vr_shadow_dlights' tiles again) or a shared choice that may differ from each
  view's own nearest lights (a light's shadow switching with the eye).
- **Recommendation**: worth it only if teleporter rooms with many shadowed lights show up in the author's maps; not
  urgent.

### 3. Explosion debris at rest still traced every frame

Each chunk sweeps seven line traces a step while it lives, also lying still on the floor (gravity, then the floor
stops it again). Before this run's trace fix the debris' traces were 15% of `ai_crowd_64`'s CPU in VTune; the fix
(commit "worldtrace::world: the brush entities' box test before their metadata lookup ...") took view entities from
0.50 to 0.35 ms a frame in `combat_48`; the traces themselves remain.

- **Done differently (2026-10-08, the author's decision):** the chunks are the server's Box3D props now
  (archive/ROUND21.md, "Explosion debris as Box3D bodies"): they sleep at rest, ride lifts and doors, later blasts throw
  them, and the client's traces are gone. explosions_storm: view entities 0.34 -> 0.15 ms, the server 0.23 -> 0.40 ms
  (Box3D's step 0.017 -> 0.14 ms with 96 chunks in the air): about even in CPU; the cost moved to the server and the
  network (about 26 B a frame a chunk in sight; `vr_explosion_debris_mp_max` 24 in multiplayer).
- **Future option:** a separate client-only Box3D world for purely visual physics (these chunks, shell casings, sparks,
  small gore), built from `cl.worldmodel` (its mesh shared read-only with the server's in single player), with kinematic
  proxies for the brush entities and the server's props near the view. No networking, no multiplayer cap, the same in
  single player and multiplayer; the price is a second broadphase and step on the client, and one-way contact with the
  real props.

### 4. The enhanced AI's frame (`vr_ai_enhanced`)

`ai_crowd_64` (64 monsters awake, entities not drawn) against `ai_crowd_64_quakeai` (the same with Quake's AI):
CPU 2.57 against 1.76 ms before this run's fixes; the server's share 0.85 against 0.56 ms, the rest is the fight
going differently (more blood particles and debris: vr particles 0.41 against 0.25 ms, view entities 0.67 against
0.42). The stealth scopes themselves are small (STEALTH.md: 0.02-0.06 ms a server frame). Not a decision: the
feature's cost, measured; nothing in it stood out in VTune (no stealth function in the top 30).

### 5. Retro particles' fill (left off 2026-10-08, on since 2026-10-17)

**Decided first** (the author: "try it; if the visual change is not very noticeable, then yes"): tried, and
`vr_particle_retro_halfres` stayed 0 (BENCHMARKS.md, "Half-resolution retro particles"). The half path now blends its
particles in by depth (`vr_particle_halfres_upsample 1`: no fire bled onto an edge in front of it; also for the
non-retro half path, on by default) and leaves retro frames composited in reverse order at full resolution (in the
densest, half size cost 25 against 8 ms of GPU). The change is visible where it would pay: `explosions_storm` 7-12% of
the pixels off by more than 8 levels (the chunks' retro blocks and the square sparks go soft) for 0.5 ms of GPU; in
`combined` and `particles_dense` 0.2-1% of the pixels and no GPU saved. On in the menu (Half-Res Retro Particles) for
whoever prefers the frames.

**Revisited 2026-10-17** (approved; archive/ROUND22.md "Half resolution in the densest frames"): half resolution is now
on for retro particles and also takes the reverse-order frames (always): with today's code a near
burst at 2784 an eye costs 1.4 against 5.0 ms, five bursts 2.2 against 8.2, `particles_dense` 3.9 against 5.4. The
reverse order (`vr_particle_saturate`) was removed on 2026-12-31: no shipped setting reached it any more.

Before:

`particles_dense`: GPU 5.7 ms, the VR particles 4.8 of it; `combined` GPU 7.4, particles 4.3. Nsight Systems on
`combined`: glDrawArrays (particles and full-screen passes) 62% of the GPU's busy time, the world's
glMultiDrawElementsIndirect 34%. A reduced-resolution path for large soft particles with the retro quantisation is
the one large GPU lever left; visual, the author's call.

### 6. Decals on the world: the grid made once a frame (decided and done 2026-10-08)

**Decided** (the author: "only one option, but both eyes should agree; if needed delay decals appearing by one frame
so that both eyes see it at the same time"): the grid is made in a frame's first view only (`VR_DecalsFrame`), and every
view of the frame draws with it; a mark made during the frame (blood landing in the left eye's particles, gore::frame
in its decals::draw) shows in both eyes together from the next frame. The other option (the marks' producers moved
before the build) is dropped; no setting. (The marks drawn as triangles, `vr_decals_world 0`, were retired 2026-11-02:
the world's marks are only its shader's.)

Before: marks placed during the left eye's scene came after that eye's `decals::buildWorld`, so the right eye made the
grid again and showed them a frame before the left (the profile's "decals on the world" under eye R: 0.03-0.07 ms a
frame in `ai_crowd_64` before this follow-up's grid fix, about half that after). Test: `vr_decal_eyes_test 90`
(Debug > Decals in Both Eyes) makes a mark between the eyes' views each frame and compares them: 0 frames different
(39 marks; 39 of 90 frames different before the first view claimed the frame; the test command is gone since). Builds in
a 620-frame window (the author's settings, unpaced): `ai_crowd_64` 498 -> 456, `gore_slash_32` 168 -> 148,
`decals_1024_stream` 150 -> 150 (its marks come between frames); at most one a frame now.

### 7. The decal grid's size from its occupied cells

The grid's buckets are twice the cells its marks list (a power of two): in fights 131072 buckets with 900-1100
occupied (`vr_decal_count`), 580-600 KB uploaded at every build, and the prefix pass walks every bucket (0.04 ms of a
0.14 ms build with 1024 large marks).

- **Option**: size it from the distinct cells (counted with the stamps), not every mark's cells.
- **Win**: most of the prefix pass and the upload (about 0.05 ms a build; less GPU upload).
- **Drawback**: fewer buckets, more cells sharing one: a bucket keeps its newest 64 marks (255 since 2026-10-11), so a
  crowded one could drop marks the larger grid shows (a visual change where marks pile up; `decals_1024_stream` already
  has 52 capped).
- **Recommendation**: worth measuring the capped buckets with it before deciding; not urgent.

## Dawn of the Machine (MG3 M3-28, 2026-10-08)

BENCHMARKS.md, "Dawn of the Machine": map1, map2 and secret2 hold 90 Hz with their whole counts awake; the fixes with
no trade-off are committed. Measured and left:

### 8. The ragdoll cap with a whole map's deaths (`vr_ragdoll_max`, shipped 8)

`mg3_map2_kill` (218 deaths in a frame) at 8 and 32: CPU avg 3.28 against 3.52 ms, the falling bodies' worst frame
14.3 against 24.5 ms (paced, medians of 3); the deaths' frame itself the same (35 against 33 ms: the deaths, not the
ragdolls). A death past the cap retires the oldest ragdoll to a corpse, so the cap bounds the falling bodies' cost.
- **Recommendation**: keep 8 (the menu's slider goes to 16, 64 extended); more only for set pieces with few monsters.

### 9. Per-monster walks of every entity in QuakeC (done, exactly: the edict index)

secret2's fight, builtin time a frame (temporary timers, 2000 frames): `findflags` 0.19 ms, mostly
`VR_Stealth_LookAbout` (each Idle or Alert monster's FindTarget walks every entity twice: the wall torches, the
bodies); `find(p, classname, "player")` after the first player (`VR_EnemyShove_Target`, each stand/walk/run think,
~11 walks a frame; `VR_Burn_MapFrame` ~5); `VR_Grapple_WorldFrame` ("hook"), `VR_Burn_NailFrame` ("spike") and
`VR_MarksmanTest_Frame` ("ogre_grenade", a test's counter) one walk each a frame when there are none.
- The option weighed here (lists gathered once a frame, players walked as clients) was not exact. **Done instead
  (2026-10-08), exact**: the edict index (`vr_edictindex`, vr_edictindex.cpp; archive/ROUND21.md, "QuakeC's scans
  through an index"). `find()` on .classname and `findflags()` on .flags' QuakeC bits, `wt_state`, `stl_notice`,
  `vr_letgo_fall`, `vr_throw_self` and `MG_registered` step through bitsets kept up to date by every store into those
  fields (game_rt.h's QCPP_ADDRESS / QCPP_STOREP) and every engine change (free, clear, parse, Box3D's classnames); classnames whose
  text can change under the same string (temp, zoned, engine strings) are compared at the search, as before. Checked
  against the walk (a switch removed since): 0 differences in 839,217 searches of secret2's fight and in the stealth,
  map flame, reload, wall torch, enemy shove and grapple tests.
- **Win** (`profile_qc`, medians of 2, exclusive): secret2 awake `find` 0.167 -> 0.005 ms, `findflags` 0.157 ->
  0.019, QuakeC 1.09 -> 0.74 ms a frame (timer on); `combined` find+findflags 0.030 -> 0.006, QuakeC 0.49 -> 0.41;
  `combat_48`, `ai_crowd_64`, `explosions_storm` find+findflags 0.015-0.023 -> 0.004-0.007. Without the timer,
  secret2's server phase 4.44 -> 3.39 ms (medians of 4; the fight differs run to run, so this one is noisy: the walks
  also evicted ~230 KB of cache each).

### 10. The kill frame's spawns (decided 2026-10-08: optimise, identical output; done)

A death costs 0.15-0.2 ms on these maps (BENCHMARKS.md); in map2's kill-all frame the small gibs' spawns 2.1 ms,
`WeaponInst_Find` 1.4 ms (a weapon instance's id: every record walked, by `find`), the caps' walks (done: one walk
each). Vittorio's decision: optimise, with the output identical (the same entities, in the same order, the same
`random()` calls). **Done:**
- **Weapon ids without the walks** (vr_weaponinst.qc): ids are written only by `WeaponInst_Make` (from
  `WeaponInst_FreeUid`), so a bound above every record's id (`qvr_weaponinst_idtop`, `nosave`: worked out by one walk
  after a load or a map, then raised as ids are given) answers "is this id taken?" without walking for any id at or
  past it, which is every new weapon's. The same ids as before: a check run beside the old search (temporary, not
  kept) agreed on all 128 weapons of `mg3_map2_kill` and in a save, load and level change with weapons carried, held
  and holstered; no `random()` or entity change. `mg3_map2_kill`'s kill frame (`profile_qc`, its 9 frames):
  `WeaponInst_Find` 0.69 ms -> gone; the frame's QuakeC 22.7 -> 20.7 ms (one run each; the rest is run-to-run spread).
- **The small gibs' and limbs' `dprint(sprintf(...))`** with `developer 0` (item 12, done there): 1.2 ms of that frame
  was formatting text nobody printed (`VR_SmallGib_MakeRoom` 0.67, `VR_SmallGib_Roll` 0.42, `VR_Limb_MakeRoom` 0.12).
- **`ED_Alloc` needs no hint:** Ironwail takes a free edict from the head of its free list (`qcvm->free_edicts`), not
  by a walk from the clients up as this item first said; nothing to do.
- **`vr_bench_statehash` cannot judge a QuakeC change:** string fields hold offsets into the progs' strings, so a
  progs with one string more hashes differently from its first frame; and the kill frame differs run to run on one
  build (QuakeC's `random()` shares `rand()` with the client). Equality checks run beside the old code are the test.
- Left: `SUB_UseTargets` > `find` 0.46 ms of that frame (MG3's monsters' targets: `find` on .targetname walks every
  edict, ~6 us each; an index of .targetname would be the edict index's classname work again).

### 11. The force grab's search every frame (decided 2026-10-08: the area grid, identical results; done)

`findportalcone` (each hand's force-grab target, every frame): 0.07 ms a call on secret2 (1800 entities, each one's
model centre worked out before the portal broad phase). A box-based pre-test would need the centre's bound from the
box (not exact for models whose centre lies outside their box). Vittorio's decision: query the engine's spatial grid
instead of walking, the results identical. **Done** (`vr_forcegrab_grid`, on; vr_builtins.cpp):
- The candidates are the edicts the area grid links (`SV_AreaEdictsUnordered`, as `VR_TouchLinks` uses it: every
  edict that can pass is linked, only SOLID_NOT isn't) within a box round the hand and round each of its images through
  the teleporters (`pullSearchOrigins`): the range, the broad phase's margin and 128 units for a drawn middle outside
  its box (the most measured: a knocked-down ogre's 47 units; weapons and backpacks 6-12). Sorted into edict order and
  tested exactly as the walk tests each edict, so the chain is the same edicts in the same order.
- Checked: `vr_forcegrab_grid_verify 1` walks as well and compares the chain (the walk's answer used on a difference,
  which is printed and counted: `vr_forcegrab_grid_stats`; Debug > Profiling and Memory). 0 differences in 14,186
  searches (secret2 awake and its tour, map2 awake, its kill-all and its tour, combined, combat_48, a 1000-prop pile
  and a blast through it, `start`'s teleporters with a pull through a gate, vrteleporters); `vr_prop_query_test` (96
  ordered-chain comparisons, ranges 0 to 4096) passes on each.
- **Win** (`profile_qc`, 525 frames, the same build both ways): `mg3_secret2_awake` 0.119 / 0.135 -> 0.005 / 0.006 ms
  a frame (two runs each; ~11 edicts tested a search instead of ~1100). `combined` (300 props packed round you)
  0.050 -> 0.057 ms: there the grid finds the pile anyway, and sorts it.

### 12. QuakeC left after the index (2026-10-08, `profile_qc` caller > builtin pairs, secret2 awake; the dprints decided and done)

One loop moved to a builtin: the stealth AI's look about tested each lit torch's and body's distance and cone in
QuakeC (0.05 ms a frame on secret2 after the index); `findflagsinview` does it in the engine in QuakeC's own float
steps (`VR_Stealth_LookAbout` with its callees 0.062 -> 0.010 ms; archive/ROUND21.md). What remains is engine work
QuakeC asks for, or behaviour-visible:
- `findportalcone` 0.13 ms (item 11: done since, by the area grid: 0.006 ms).
- `findradius` 0.03 (`VR_Grenade_CatchCheck`), 0.02 (`VR_Stealth_Gather`): it writes `.chain` on every solid
  entity in range, monsters or not; an index of solids would need the engine's `solid` writes (10 sites, some
  temporary inside SV_PushMove) and would hold nearly every edict anyway.
- `sprintf` 0.034 ms, 21 calls a frame, in `VR_Prop_Flung`'s `dprint(sprintf(...))` for gibs touching monsters
  while still harmless: formatted with `developer 0`. **Decided and done (2026-10-08): guarded** (`if(cvar("developer"))
  dprint(sprintf(...))`, the text the same with developer on). Guarded with it, the others `profile_qc` found formatting
  every frame or in a burst of deaths: `VR_Prop_Flung` (5), `VR_SmallGib_Roll` (2), `VR_SmallGib_Gibbed`,
  `VR_SmallGib_MakeRoom`, `VR_Limb_MakeRoom`, `VR_EnemyWeapons_MakeRoom`, `VR_Debris_Impact`. sprintf calls a frame
  (`profile_qc`, 525 frames): `mg3_secret2_awake` 20.9 -> 0.05, `combat_48` 0.61 -> 0.16; `mg3_map2_kill`'s kill frame
  204.9 -> 4.8 a frame of its 9 (its QuakeC 20.7 -> 19.2 ms). The other ~600 `dprint(sprintf())` run at a map's load,
  on a use or in a test: left. The temp strings' rotation changes (nothing keeps one past its frame).
- `traceline` (`point_visible`, `VR_Stealth_WalkNow`), `movetogoal` (`ai_run`, `VR_Stealth_WalkNow`): the engine's
  traces and steps.

## Gameplay pass (2026-10-10)

BENCHMARKS.md, "Gameplay profiling pass (2026-10-10)": realistic scenarios (the `play` group, `mg3_map1_awake`) at the
author's settings hold 90 Hz on this machine; the guns' first cuts (the hitches) are fixed with no trade-off (kept on
disk, `vr_gun_pieces_cache`). Measured and left:

### 13. The monsters' guns in the very first session

The pieces are on disk from a gun's first cut on; Setup's preparation run (vr_prepare.cpp: vrcalibration, vrtutorial,
vrstart) cuts only the guns those maps make at their load (vrstart's four: crowbar, shotgun, super shotgun, nailgun).
The first session after an install still cuts each monster's gun at its first drop: the grunt's 35 ms (the enforcer's
first death a 52 ms frame), the knights' swords 19 (the death knight's first death a 23 ms frame), the ogre's
chainsaw 84.
- **Option**: the preparation run also makes each monster's dropped gun once (as a death drops it: the keys are the
  dropped entity's drawn triangles, so it must be made the game's way), on its last map.
- **Win**: no 20-85 ms frame at the first death of each kind in the first session.
- **Drawback**: a change to Setup's preparation (a few seconds more, a new step) just before a release.
- **Recommendation**: later, not for this release.
- **Done (1.0.1, 2026-10-10)**: the preparation run's last step on the hub, `vr_pickup_test 4`: the 16 weapons a monster
  can drop (the grunt's and enforcer's guns, both knights' swords, the ogre's chainsaw, the random and ammo-box drops'
  eleven) dropped once with `CreateThrownWeapon`, as a death drops them; a held gun's triangles are the dropped one's,
  so holding one reads the same file. 13 cut in 1.0 s on the hub (`result guns read=0 cut=13 written=13`); a later
  session's grunt death reads its gun (0.2 ms), and the 16 dropped again read all, 0 cut.
- **Since 2026-12-31** the step has the game's weapon models cut without dropping any (a release has no
  `vr_pickup_test`), and a lying gun takes the held one's pieces (CACHES.md).

### 14. Ironwail's per-frame upload buffer starts at 1 MB (decided and done 2026-10-10: starts at 8 MB)

`GL_Upload` (gl_rmisc.c) grows the frames' shared upload buffer by half again whenever a frame's uploads pass it
(3 frames in flight, persistently mapped). In `play_e1m1_lights` the first big explosion grows it to 5 MB: that frame
spends 2.3 ms making the buffers and more writing into fresh pages (`particle verts` 3.8 ms, `decal buffers upload`
2.3): the scenario's worst frame, 16.4 ms, once a session; vrstart and the props grow it to 1.5 MB at the load.
- **Option**: start it at 8 MB.
- **Win**: that one frame (about 5-8 ms, once a session).
- **Drawback**: 21 MB more host-visible memory (24 MB for the three frames), an engine default changed.
- **Recommendation**: worth it; the author's call (a memory change).
- **Done (2026-10-10)**: `frameres_host_buffer_size` starts at 8 MB (gl_rmisc.c; the device buffer stays 1 MB). It
  still grows by half again past that, as before.

### 15. The marks on the world in a rocket fight (GPU)

`play_e1m1_lights` at the author's eyes: GPU 7.54 ms a frame, p99 12.48 (frames over the 11.1 ms budget). At 2048, the
world's pass is 2.67 ms, and 1.34 of it is the ~900 marks the gibs and explosions leave (`vr_decals 0`: 1.33 ms; the
flashlight's shadow, `vr_shadow_dlights 0` and `r_dynamic 0` change nothing measurable). Each pixel walks the marks of
its cell's bucket (up to 64, each a whole 80-byte record read before its early-out tests).
- **Tried, not kept**: the shader reading a mark's normal and middle first and the rest only past its early-out: no
  gain (world+brush 2.67-2.74 -> 2.80-2.89 ms, within the runs' spread) and not the same image (0.6-0.9% of the pixels
  off by up to 15 levels: the driver's arithmetic reordered).
- **Option**: a lower `vr_decal_max`, or fewer marks a bucket (64 now): fewer marks walked a pixel.
- **Win**: up to ~1.3 ms of GPU at 2048 (about 2.4 at the author's eyes) in fights that leave many marks.
- **Drawback**: visible (fewer marks kept where they pile up).
- **Recommendation**: the author's call; the fights hold 90 Hz on this machine at 2048, not at the author's eyes in a
  rocket fight.
- **Done (2026-10-10, worktree `decal101`), the same image**: world+brush GPU at 2782 3.02 -> 2.74 ms (the marks'
  share 1.10 -> 0.82; no marks 1.93), back to back, 2 runs each. Three changes: a mark listed only in the grid cells
  that reach its rectangle (a bucket still keeps the newest 64 of all it counted: the same marks drawn; 10.5k grid
  entries instead of 18k), the shader's early-out on a mark's full-size rectangle before its age, spread and filtering,
  and the solid world's programs without the decals' retro textures' code (made when they first have a retro set): that
  code's mere presence cost a quarter of the marks' time. The grid's build 0.06 -> 0.07 ms a frame. archive/ROUND21.md,
  "Decals on the world: a quarter cheaper, the same image".
- **Options left (visible)**: a bucket capping on the marks reaching its cells (fewer capped: old marks show again where
  they pile up) with 16-unit cells: about 0.1 ms more, a 1.2 MB grid uploaded at each build (0.3 now); one atlas read a
  mark instead of up to 4 along a grazing view: up to 0.24 ms (blurrier or shimmering marks at grazing angles); a lower
  `vr_decal_max`.
- **Fixed (2026-10-11, worktree `decalstack`, 1.0.1)**: the newest-64 cap a bucket (since the marks went into the
  world's shader, 2026-10-04: in 1.0.0 too, not decal101's) left square, cell-edged holes in older pools under a pile of
  gibs' marks. A bucket now lists up to 255 marks of those reaching its cells, and a mark is listed in all its buckets
  or none (newest first, each of them with room): no holes; past 255 on one cell the oldest go whole. World+brush at
  2782 in the rocket fight: before decal101 3.07, 1.0.1 2.77, now 2.87 ms (two thirds of decal101's saving kept; the
  rest is the marks the cap had dropped, drawn again). archive/ROUND22.md, "Pools piled up: no square holes".
- **Capped lower (2026-10-12, worktree `decalcap`)**: a pile of 255 marks on one cell (a corpse cut apart in one place)
  cost the frame rate where it was looked at: each of its pixels walks the bucket's whole list. `vr_decal_bucket_max`
  (32 then, 128 today by the author's choice, 1-255; Advanced Settings > Gore > Decals Piled in One Spot) lists that
  many a bucket, with the same all-buckets-or-none rule (the oldest of a pile go whole, no holes). World+brush with 768
  marks piled on one spot, eyes 2048, unpaced and interleaved in one process (4 windows each, 300 frames): 32 1.46-3.35
  ms, 255 3.36-6.36 ms, +1.8 to +4.8 ms in every pair. The pile is thinner at 32 (its oldest marks gone). Later: bake
  old marks into per-surface blood layers (option A). archive/ROUND22.md, "Piled-up blood: a mark limit a spot".

## Leads (2026-10-08 follow-up)

Done in the follow-up (archive/BENCHMARKS_LOG.md, "Follow-up: the leads with no trade-off"): particle lighting on the
pool's threads (`combined` vr particles 0.79 -> 0.50 ms), the decal grid's buckets kept with each mark (a
build 0.26 -> 0.14 ms with 1024 large marks), worldtrace::world's brush entities listed once a message
(`explosions_storm` view entities 0.46 -> 0.33 ms). Measured and left as they are:

- **Framebuffer binds**: 88 a frame in `combined`, 12 redundant (8 of them each shadowed light's atlas bind,
  vr_lighting.cpp renderLight); 72 redundant binds more a frame changed nothing measurable (shadow maps 0.900 ->
  0.896 ms): the driver drops them. A bind cache is not worth its risk (state set behind its back).
- **weapons::modelTransform** (its map lookup shows under the shadow maps' alias draws in VTune): a last-model memo
  measured nothing (`combined` shadow maps 0.890 -> 0.893 ms, CPU p50 4.44 -> 4.44): not done.

Done in the second follow-up (BENCHMARKS.md, "Second follow-up"): the shadow casters set up once a pass over the
lights, the touch links' walk from arrays, the CRT boards culled by view, the gates' exits kept.

Still open (no trade-off unless said):

- **The props' touch links, further**: the walk now reads each node's edicts from an array (`SV_AreaEdictsUnordered`),
  but still reads each one's live `absmin`/`absmax` (`SV_AreaEdictsUnorderedR` ~2% of `combined`'s samples). A
  compact copy of the boxes made at link time would cut that, but is not exact: QC writes `absmin`/`absmax` without a
  relink (hipnotic's `hip_expl.qc`, `hip_subs.qc`; the engine's shot shift in `VR_BeforePlayerPostThink`), and such an
  edict would be found by its old box. A trade-off (touches by a stale box for one frame): not done.
- **The dynamic lights' world casters**: each shadowed dlight walks the BSP for the world's triangles near it every
  frame (`collectWorld`/`addSurface`, ~0.12 ms in `combined`, whose test lights stand still). Kept per light while its
  place, radius and the world are the same it would be the same list; most lights in play move (the flashlight,
  rockets, muzzle flashes), so the win is mostly the benchmark's. Not done.
- **The throw estimate in every move** (vr_client.cpp, `throwing::estimate` for both hands, 2026-10-10): 0.1 ms a
  frame (`localFit`: a binary search of the samples for each Gauss point). Each piece of the fit lies between two known
  samples, so the search could be skipped, exactly the same only while the track's times are in order (the spin's
  times, `spinTime`, carry a lag per sample): not done, the gain small.
- **NVML's start**: the first VRAM read (`gpustats::requestVram`) initialises NVML on a worker (0.12 s, once); fine
  as it is, noted because it shows in every window's VTune profile.

## Video memory (2026-10-09)

The author's session memstats (`memstats_2026-10-09_17-50` .. `18-42`: 19-20 GB of the 4090's 24.5 GB "used", 1 GB
free under SteamVR earlier) were the whole GPU's (NVML): every program's. `vr_vram_report` (Debug > Profiling and
Memory > Video Memory Report) now sizes every GL object of the game and reads Windows' per-process counters. The
author's logs show the jump: 10-12 GB used on 2026-10-08/09 night, 19-22 GB from 10:42 on 2026-10-09 with the game's own
textures unchanged (texture_mb 420-640 throughout). On this machine now: Resolve.exe 14.1 GB, a system process 2.6 GB,
OBS 1.3 GB, Chrome 0.4 GB, the game ~1.0-1.3 GB. The log columns `vram_quake_mb` and `vram_programs` say whose it is.

The game at the author's settings (mock eyes 2782 square ~ the author's 2688x2880, vid_fsaa 0, vr_shadow_atlas 8192,
vrfiringrange): **1277 MB** for the process (Windows), 1138 MB of it in GL objects:

| category | MB |
|---|---|
| shadow atlases (8192 dynamic 256, 6144x4096 static 96) | 352 |
| eye scene targets (scene + composite colour RGBA16F, depth, oit accum/revealage, distances; one eye's size, shared) | 286 |
| model skins (mdl, HD replacements, limbs) | 162 |
| authored normal maps (`*_norm_vrnorm`: vrbody, hands, crates at 1024) | 142 |
| text screens, panel canvas (3868x2176 with mips, 43), world text boards, gadgets | 60 |
| swapchain images (mock: 2; a real runtime's 3 an eye + the panel's: ~210) | 59 |
| wounds (256x256x129 RGBA8), decals/particle atlases, effects, post, world, lightmaps, buffers | ~77 |
| driver's own, not in GL objects | 139 |

Leaks: none found. Three rounds of vrstart -> vrfiringrange -> e1m1 -> menu -> render scale 0.7/1 ->
vrteleporters -> vrstart: the second and third reports identical (1151 MB in GL objects, 936 textures, 392 buffers).
The first round's +93 MB are targets made once and kept (the stereo layered scene 32 MB, the menu banner, the
upscaled eye, a tip screen). Churn fixed: the ammo screens' images (keyed by their text now; ROUND21, "Video
memory"): 450 targets made in a 54-step walk along vrfiringrange's racks -> 0.

Decided (the author, 2026-10-09): **`vr_shadow_atlas` stays 8192, the default** (compiled in now; vr_defaults.cfg
already shipped it; a config at the old compiled 4096 takes 8192, config version 117; the High and Ultra presets set
it, Off to Medium 4096). 8192 keeps full-size (1024) shadow tiles for up to 8 lights; 4096 would save 192 MB (shadow
atlases 352 -> 160 MB) but holds only 8 lights' 512 faces (2 x 4 of the packer's 3x2-face blocks), so more lights, or
bigger faces, halve every tile (visible on the retro one-tap shadows).

Options (trade-offs, not done):

- **MSAA** (`vid_fsaa 4`, off in the author's cfg): eye scene targets 286 -> 859 MB (+573 MB at the author's eyes): a
  cost to know before turning it on.
- **Composite and scene targets both full size**: Ironwail keeps a scene framebuffer (effects) and a composite one
  (post-process) at the eye's size, ~96 MB of each other's at the author's eyes (RGBA16F + D32F_S8). Making one lazy is
  an engine change to the frame's framebuffer flow: not done.
- **Eye size** (`vr_xr_eye_scale`, the runtime's supersampling): the eye targets scale with the pixels (0.8 a side:
  -36%).

## Removed attempts (2026-10-17)

Tried in round 22, measured, and removed rather than kept as switches (the author's call: no code for attempts that did
not pay off; archive/ROUND22.md, "Removed perf attempts"):

- **Conservative depth for the parallax depth write** (`vr_parallax_conservative_depth`, option A): declaring
  `depth_less`/`depth_greater` where no relief is raised did not bring early-Z back on the author's NVIDIA driver: the
  same fragments shaded either way (`vr_world_fragments`, kept), GPU `world+brush` within the noise. The lead left is a
  separate bound pass with depth writes off (archive/ROUND22.md, "Conservative depth for the parallax depth write").
- **Work under xrEndFrame's GPU wait** (`vr_xr_overlap`): it moved pose-free work before the end call while the GPU
  finished; the real tasks (particles' step, music) cost about 0 ms, so only its synthetic test gained. Worth again only
  if a pose-free task of a millisecond or more appears.
- **Model light probes ahead** (`vr_model_ambient_prefetch`): the probes' traces on the pool before a batch: about
  even on the mock (0.041 against 0.031 + 0.006 ms); the pool's wake-up eats the gain below 8 likely traces a batch.
- **Water faces once a frame** (`vr_water_pick_once`): the pick was 0.004-0.005 ms a frame.
- **The server tick on a worker** (`vr_server_thread_check`, the audit): shelved with the threading itself;
  archive/SERVER_THREAD.md keeps the design and the audit's findings.

## Open items moved from BACKLOG.md (2026-11-12)

BACKLOG.md keeps a one-line pointer to each; remove an item here when it ships.

### Performance leads

- **Optimise decals** (item 15): in a rocket fight (`play_e1m1_lights`) ~900 marks are 1.34 ms of the
  world pass's 2.67 at 2048 per eye, about half (~2.4 ms at the author's 2782 eyes); each pixel walks its cell's bucket
  (up to 64 marks, a whole 80-byte record each before its early-out). Reading a mark's normal and middle first was tried
  and reverted (no gain, 0.6-0.9% of the pixels changed). `vr_decal_max` is 512 today.
  Left: the options with a visible change (item 15), for the author.
- Parallax option B (about a day; recovers about 15% wasted world shading, roughly 0.05-0.15 ms per eye net; extra
  depth copy pass and buffer; correctness risk for depth readers). Only if world shading stays the top GPU cost.
- Parallax depth write (off in High, on in Ultra since 2026-10-23; ~1.3 ms over off in an AD fight even with the near
  split): a tiled-depth early-out was tried and didn't pay (archive/ROUND22.md "Parallax depth write: the tiles'
  early-out"; local branch `agent/pdepthhiz`). Revisit only with a cheaper depth source (no MSAA decompress) or a driver
  that keeps early depth with conservative depth.
- Physics world built once per map (about 33 ms per load; props would keep their spawn-frame bodies). Cleanup only.
- Body triangles reordered arms-first (most of the pre-pass gain without the pass).
- View-entity leftovers (easeWrist 27-30 us, lying guns' buttons 19 us, tap verts 8 us, rig hand 10-13 us).
- Mid-game limb loads still on the main thread for unpredictable spawns (4-9 ms vs 1.2 ms at load).
- The "2D" pass in VR (0.18-0.2 ms) and the gadget screen's p95 spikes; empty OIT clears and sky draw.

- **Performance leads left open by the 2026-10-03/05 reports** (the reports were removed 2026-10-06; git history has
  them: `PHYSICS_PERFORMANCE_RESULTS_2026-10-03.md`, "Not done", and `PERFORMANCE_BENCHMARK_20261005.md`, items 4-5):
  - *Hit-box traces:* skip `touchNearby` for props too slow to hurt, after checking the monsters' QC touch functions
    (a leaping dog's or fiend's touch acts on what it meets).
  - *Floating props' equilibrium sleep:* a design decision (they would stop bobbing).
  - *Touch queries:* `FL_EASYHANDTOUCH` grows every prop's box for the hands; prop-to-prop queries could use the
    ungrown box.
  - *Shadows in crowded, brightly lit scenes* (32 overlapping lights: 1.59 ms GPU against 1.15 ms without shadows):
    bone reuse, caching for stable lights and objects (the dlights' world casters: "Leads" above),
    per-light update budgets, resolution by projected importance (`vr_lighting.cpp`; the casters are set up once a
    pass over the lights since BENCHMARKS.md's "Second follow-up").
  - *Teleporter views* (about 0.8 ms GPU and CPU for one doorway): the destination's resolution chosen by the
    aperture's projected size, tighter destination draw lists, per-frame entity preparation shared across views, the
    shadow atlas drawn once for the portal views (item 2).

### Loading leads

- **Model loading in parallel (check: partly covered by "Map-load work off the main thread", archive/ROUND24.md: skins'
  normal maps now go to jobs; its "Not done" keeps authored normal maps' PNG decode and the limb models' wait)** (the
  calibration room's alias models, now 270 of the 430 ms: texture uploads, skins' decoding and copies, md5
  replacements): the loaders share the hunk, cache and GL; would need each loader split into a decode into its own
  buffers (on the pool) and a commit in order on the main thread. Two exact pieces done instead.
- **Drop the remaining kept copies** (archive/ROUND21.md, "The hull build's memory"): the last level's kept copies, 550
  MB at once without the budget (about 240 with it), could go as the levels' between did.
