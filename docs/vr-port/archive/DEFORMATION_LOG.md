# Deformation: the log

The first plan, the milestones, the removed world holes, the performance passes 1 to 5f and the world cells' inventory
(2026-12-09 to 2026-12-11).
Moved here unchanged on 2026-12-22 and not updated since.
The live document is [../DEFORMATION.md](../DEFORMATION.md).

# World deformation (Red Faction-like): decision log and plan

The brief (2026-12-09, the author): a PC-first experiment that allows complete deformation of the world geometry --
"subtract" any three-dimensional shape from the existing brush geometry at run-time, cleanly, adjusting and
recomputing the brushes' shape where the deformation happened; deform or make a hole into a wall/floor/ceiling by
subtracting a sphere-like shape; the subtraction should correctly adjust every aspect of the geometry (collisions,
baked lighting, navmesh, ...); connect two separate rooms by making a hole into the wall; shoot through and navigate
through holes/alcoves created via destruction. First test: point at a wall with the crosshair, and enter a console
command like `vr_test_carve_sphere <radius>` that deforms the geometry being looked at.

**The switch (geomodflag, 2026-12-10): `vr_geomod`, archived, default 1 (Normal)** -- Advanced Settings > World > Destructible
World (Experimental); the Destructible World rows below it are greyed while it is off. Off is 1.1's game: an explosion
carves nothing (`blastcarve::blast` returns Off first), the map's brushes are not classified at its start (no job on
the pool), no `QVR_SVC_GEOMOD` is sent (`geomodnet::serverFrame` returns while nothing was carved), the carve commands
(`vr_test_carve_*`) refuse, saying so. Everything downstream of a carve -- the world clip and contents hooks, the PVS
openings, the renderer's and the shadows' discard, Box3D's level mesh, the decor -- is driven by the boxes
(`geomod::boxCount`, `version`), so with none it takes its first early-out. A saved game's craters are restored either
way (its pieces are runtime brushes in the save: skipping the boxes would leave them buried in uncarved walls), and
turning the switch off mid-game keeps the craters already made. A remote client always asks to replay (the server's
switch decides); its own switch only starts the classification early. On: as before. `geomodflag_test.sh` proves off;
the geomod tests set `vr_geomod 1`.

- **Path 1 -- fine chunk walls (chosen).** Destructible geometry is made of fine `func_qvr_brush` chunks; "carving"
  removes the chunks a shape reaches. Collision, drawing and light all follow the brush's existence automatically,
  because the brush *is* the geometry. Holes would be chunk-granular (stair-stepped edges) if chunks were merely
  removed; the smoothing this path promised -- re-tessellating chunks at the boundary -- has landed (M5): reached
  chunks are *cut* at the shape's surface, not removed (§4).
- **Path 2 -- rendering CSG on the static BSP (later ambition).** Carve *any existing* static wall by cutting its
  faces and managing the visibility/lighting consequences by hand. This is the "true sphere CSG" of the original
  brief; it is a large, separate project and stays an ambition.

## 2. Milestones (2026-12-09)

- **M1 (done, this document): carve + collision + a visible hole.** `vr_test_chunkwall` raises a test wall out of
  fine chunks; `vr_test_carve_sphere <radius>` traces the crosshair and removes the chunks the sphere reaches. The
  hole is real -- walkable, shootable, visible.
- **M2: relight the cavity -- already covered, no new code (2026-12-09).** The removed chunks' light goes with them,
  and what remains is relit as if the hole were there, by the machinery that already exists: `brushes::remove` calls
  `rebuild`, which marks every brush within `vr_brush_bake_reach` (default 512) as `rebake`; the per-frame pass
  re-queues those, and `brushlight`'s occlusion test (`brushes::blocks`) skips the gone chunks, so the exposed faces
  bake lit through the hole. `vr_brush_bake` defaults to 1, so a carve relights its neighbours over the next second
  (`vr_brush_bake_ms`, a few ms a frame). The whole-map `vr_relight.cpp` light process is *not* involved (too heavy
  per carve). Two honest limits: the static world's own lightmap is not touched (a chunk is not part of it -- that
  is path 2's problem), and the bake's ambient fill reads the world lightmap as-is, so it does not know the cavity
  exists. Neither affects M1's free-standing chunk wall.
  - **geomodrelight (2026-12-10): the world's own lightmap round a carve.** `vr_worldrelight.cpp` now relights the
    world surfaces within `vr_brush_bake_reach` of a carved box. Each luxel gets the change in the map's lights' and
    the sun's direct light, carved world against compiled world (`brushlight::carveDelta`, the bake's sampler), added to
    its compiled samples. The surfaces are done in small pool jobs, nearest the crater first, and each fades in over
    0.4 s. The bake's fill then reads the updated lightmap. Details: ROUND28 "geomodrelight".
- **M3: navmesh -- implemented (2026-12-09).** Runtime brushes are navmesh obstacles now: every `func_qvr_brush` (a
  chunk, a carve's pieces, a toolgun brush, a ladder) has its convex footprint cut out of the navmesh tiles it reaches,
  so monsters route around it, and a carve's hole opens the mesh (the gone chunk's obstacle goes with it, the tile
  rebuilds walkable) while a chunk put back closes it. It reuses the props-as-obstacles machinery (NAVMESH.md §14): a
  brush's `Obstacle` is the convex hull of its faces' points (at most 16 corners) plus its height span, marked out of
  the tile floor before the erosion by `markObstacles`, as a blocking prop's is.
  - **Which surfaces are asked for** (2026-12-20, ROUND28 "perf1") is found by a pool job (`gather`; its inputs copied by
    `startGather`, its result taken by `takeGathered` a frame or more later). Until then the slices go on, but nothing is
    handed over and later changes wait. `sync` and a new world wait for the job; `trySync` (a carve's) does not.
  - **A second obstacle source.** Beside the props', a keyed list (`NavState.brushObs`, by brush id) fed by
    `brushes::create` / `change` / `remove` (`nav::addBrushObstacle` / `removeBrushObstacle`) -- every runtime brush, so
    the cut is general, not the deform's alone. Each add or remove flags the tiles its mark reaches; the class's next
    batch (the props' batching: on the pool, no more often than `vr_nav_prop_batch`) rebuilds them, or gives a tile back
    as it was when no obstacle reaches it. Brushes already here at a load (a saved game's, a brush file's) are seeded in
    `afterLoad` and as each class's mesh comes up; the mesh never holds a brush itself (its model is not the world's).
  - **Per-brush granularity.** The default 24-chunk wall registers 24 overlapping obstacles; a carve's pieces take the
    place of the chunks they cut. The rebuild batches per tile, so a carve is a few tile rebuilds. `vr_nav_debug` draws
    each brush's footprint (green, against the props' purple).
  Built clean; it lives in the monster-AI path and needs a game to run, so it awaits a test (the props' machinery it
  reuses is measured and tested; the integration around it is new).
- **M4: vis / room connection -- the hardest, and it depends on the map (2026-12-09).** A hole through a wall should
  connect the two rooms: you should see (and shoot and navigate) into the next one. What decides that is the
  visibility machinery, and it splits on how the rooms are separated:
  - **The chunk wall is the only separator** (it fills a gap or doorway the world leaves open). The world's PVS --
    computed at compile time from the world's own geometry -- already sees the two rooms as connected, because the
    world has no wall between them; the chunk wall is just an obstacle standing in the gap. Carve it and the next
    room is revealed, because its surfaces are already in the player's PVS. Little or no engine work; it is a map
    authoring the gap.
  - **The world has its own wall** and the chunk wall stands in front of it. Then the next room is *not* in the
    front room's PVS (the world's wall separates them), so its surfaces are culled and the hole shows void. Seeing
    through would need the visibility to change at run-time -- a portal through the hole, or a run-time PVS
    extension that marks the next room's leaves visible once a hole connects them. That is the deep end: the world
    surfaces are marked whole by the GPU compute cull (`glprogs.cull_mark`) from the leaf PVS, with no per-subregion
    control, so a run-time change means new marking, not just a flag.
  So M4 is less one feature than a question the map answers: author the chunk wall as the separator (and it mostly
  works), or take on run-time visibility (a project). It also wants a test map with two chunk-walled rooms, which
  the free-standing `vr_test_chunkwall` in open space is not. Shooting and walking through a hole already work (M1);
  it is *seeing* into the next room that M4 is about.
- **M5: shapes and the smooth cut -- done (2026-12-09).** The carve is a shape abstraction (`Carve`: a spine +
  radius, `ShapeKind`) and three commands share it: `vr_test_carve_sphere [radius] [length] [detail]`,
  `vr_test_carve_capsule [radius] [length] [detail]`, `vr_test_carve_cylinder [radius] [length] [detail]` -- the
  capsule/cylinder lie along the view, centred where the crosshair meets geometry (the sphere ignores `length`). A
  long capsule *is* the beam/sweep (carving a tunnel), and repeated carves work. The hole is no longer
  chunk-granular: each chunk the shape reaches is **cut at the shape's faceted surface** and replaced by the convex
  brushes of "chunk \ shape" (CSG tessellation, §4), so the hole is the shape's own surface -- a faceted
  sphere/capsule/cylinder -- not a cluster of removed cubes. `detail` is the icosphere frequency (default 2, 80
  facets): more is smoother and costs brushes (`vr_brush_max`), and where a piece would not fit a brush's 16 planes
  the cut falls back to the naive per-facet one for that chunk.

Path 2 (carving arbitrary existing static walls) is now implemented as **world holes**: a server-side sphere registry
drives render discard, collision pass-through, and a visibility fallback, while the static BSP remains unchanged.

## World holes (Path 2) -- milestones and proof (2026-12-10)

**Removed (geomodflag, 2026-12-10; his words: "please remove all related code, but save it under a branch for the
future").** The code below lives on the branch **`parked/worldholes`** (origin/next at e9d51f1cb8, just before the
removal): `vr_worldholes.cpp/.hpp`, `SV_MoveHoles` and the `SV_PointContents` hook (world.c), HM3's no-PVS stopgap
(r_world.c), the spheres' loop in the shaders' discard, `worldholes_test.sh`, and `vr_deform.cpp`'s `carveSphereAt`
(the blasts' record, which no longer carved the chunks). Its cvars are retired (`vr_worldholes`, `_max`, `_debug`,
`vr_deform_explosion_radius`: an old config's lines dropped quietly). The binding-11 buffer stays for Path 3's carved
boxes (`vr_geomod_draw.cpp`: the boxes' count, then the boxes). The section is kept as the history.

The runtime-hole work adds a second deformation system alongside the chunk-wall path. It is deliberately **spherical
and passable**: a recorded hole makes its wall surface transparent to rendering and to physical traces, without
modelling a crater interior or rim. That choice removes the static-BSP surgery problem, at the cost of a visual edge
that is still a circle projected onto the original wall.

- **HM0 -- registry and debug draw: done.** `vr/vr_worldholes.cpp` owns the runtime spheres, the server API,
  `vr_worldholes`, `vr_worldholes_max`, and the debug visualization. The registry is the source of truth for the
  renderer and collision.
- **HM2 -- renderer discard: done.** The world depth and solid fragment paths discard fragments inside a recorded
  sphere. This makes the wall opening visible and lets geometry beyond it draw, while leaving the original BSP faces
  in place. Water and alpha-tested fence surfaces are explicitly later work; the current discard is solid-world only.
- **HM1 -- collision pass-through: done.** `SV_MoveHoles` is applied to world traces. Spheres are selected from the
  moving box footprint, not merely the box origin, and the walk is restricted to world hits. The engine's stuck
  contract is the solid flags rather than the trace fraction: an embedded box can retain the default fraction `1`
  while `startsolid`/`allsolid` remain set. The release path clears that stuck state only when the box footprint is
  actually intersected by a hole.
- **HM3 -- runtime visibility stopgap: done.** While any hole is recorded, `R_ChooseVis` uses the cached all-visible
  PVS instead of the map's precomputed leaf PVS. This is the Q3-style fallback: a crater can expose ground the map's
  baked visibility never anticipated. It is intentionally blunt and therefore has a sustained Quest performance cost
  after the first blast; principled hole-aware or leaf-aware culling remains the later M4 improvement.
- **HM4 -- visual and system polish: not started.** Candidate work includes a crater rim/interior or soot treatment,
  irregular edges, water/fence discard, rubble/debris, tunables, and reconciling carved visuals with entities or doors
  that were not carved. A solid-looking crater bowl would conflict with the chosen passable-hole behaviour unless its
  geometry is deliberately made non-solid around the opening.

Proof is in two layers:

- `vr_worldholes_test` runs an in-engine collision/registry self-test. It uses a live local game and player edict,
  finds a wall around the player, exercises the footprint-selected sphere behavior, determinism, lateral movement,
  small-dish blocking, buried-box release, and bullet traces. Current result: **24 passed, 0 failed**.
- `Misc/quakevr/worldholes_test.sh` drives the headless harness through registry limits and the in-engine test.
  Current result: shell **6 passed, 0 failed**.

`tests_for.py` correctly associates `worldholes_test.sh` with `Quake/vr/vr_worldholes.cpp`; no manual mapping is
needed. The HM1 proof and the HM3 stopgap are committed on `agent/cleanup4` (`444d0697b5`, `4a25f77dce`).

### Perf notes: the explosion hitch (geomodperf, 2026-12-10)

- **Measuring:** `vr_carveperf.hpp` times every carve step into the frame it ran in: promote, merge, cut, create
  (brushes made, changed or removed), upload (slots written), bake (the light's slice), rubble, blast, classify. Each is
  also a profiler scope in the "carved world" system, so it shows in the hitch log. `vr_geomod_perf [frames]` (Debug >
  World and Physics > Carved World: Cost a Frame) prints recent frames with each step's ms and the frame's own CPU.
  `vr_geomodx_test perf rocket|grenade|triple` fires real missiles at fixed walls; `perfcheck <label> <budget>` waits a
  frame at a time until the work is done, then prints the worst frame and the pieces' hash. Script:
  `Misc/quakevr/geomodperf_test.sh` (vrstart and e1m1).
- **Causes found (vrstart):** (1) `splitByLooks` walked every surface of the map for each face of each piece, and
  tested each surface's texture name each time: 240 ms of a rocket's 250 ms promote, 930 ms in a big one. (2) The
  map's brush classification (bedrock, sky) ran on the first blast, inside its `skyIn` check: 770 ms, once a map. That
  was the first blast's hitch on every map. vrstart is worse than e1m1 because it has more surfaces and more brushes.
- **Fixes:** the world's usable surfaces are packed once a map (plane, bounds). Every lookup (`surfaceOn`,
  `nearestSurface`, `splitByLooks`) walks either the promote box's near list or the packed table, in the same order, so
  the pieces are identical. The classification starts on the job pool on the map's first server frames
  (`geomod::prepare` from `blastcarve::serverFrame`), split between the workers in fixed chunks so the neighbour order
  does not depend on threads. Its result is adopted on the main thread when first needed (a wait only if the map's
  first blast comes before it is done) and the job is joined at the world's reset.
- **Result** (headless Release, interleaved A/B, medians, worst frame's carve ms):
  vrstart rocket 247 -> 9.6, grenade 108 -> 15.6, three rockets 508 (+770 classify) -> 15.3; e1m1 rocket 8.4 -> 6.1,
  grenade 13.3 -> 8.3, three rockets 12.8 -> 8.9. Rocket and triple hashes are identical before and after. Grenade
  hashes vary run to run on both builds because the grenade's own flight varies.
- **Left over 2 ms a frame:** the bake's slice (`vr_brush_bake_ms` 3 ms a frame for about 60 frames after a crater).
  Running it in parallel needs `worldLight` made thread-safe first, because it writes `d_lightstylevalue` and
  `lightcolor`; `brushes::blocks` also walks every brush per trace. Then rubble spawn takes 4-9 ms in the cut's frame
  (not profiled further), slot uploads 2-5 ms (`layLight` for every dirty piece), a big promote on vrstart 4-12 ms, the
  cut 1-4 ms and the merge 1-3 ms. With these, a crater's frames on PC are 6-16 ms of carve work: no long freeze, but
  over the 2 ms goal. On the Quest, estimate about 3x.

### Perf notes, pass 2: the work off the main thread (geomodperf2, 2026-12-10)

- **The bake on the job pool.** `brushlight::run` (from `brushes::frame`, frame setup) hands over the bakes finished
  since the last frame, then starts the first `vr_brush_bake_workers` (2) queued bakes on the pool, each for up to
  `vr_brush_bake_ms` (3) ms, beside the server frame and the drawing. `brushlight::sync` stops them (an atomic flag
  checked every 8 luxels) and waits; it runs before anything they read changes: `brushes::create`, `rebuild` (change,
  remove), `reset`, `hull::setCarved`, `brushlight::queue`, `cancel`, `clear`, the ServerWorld and ClientState resets
  (phase World) and `joinWorldReaders`. The world's light under a point is `R_LightPointStyles` (gl_rlight.c:
  `R_LightPointColor` with the styles' levels given, their averages taken on the main thread) instead of swapping
  `d_lightstylevalue` and reading `lightcolor`. The carved world's sweep bumps `Brushes::stamp` only when it tests clip
  brushes (the only reader), so the bake's traces write nothing shared. Without a pool it is the old slice, here.
  A crater's bake now ends about twice as fast (two brushes at once); until then its pieces show the flat light.
- **The light laid out on the pool.** `brushes::frame`'s upload lays out the light of every brush made or changed
  (`layOut`: litFaces, layout, the flat light per face) in a `parallelFor` ("brush light laid out"), then takes them in
  the registry's order (`applyLight`: the bakes queued as before). vrstart's three rockets: 87 pieces, 4.4 ms before.
- **The promote's pieces on the pool.** `geomod::promote` makes each met world brush's pieces (`piecesOf`) in a
  `parallelFor` ("geomod promote"), each its own list, joined in the brushes' order: the same pieces (hashes match).
- **Rubble.** A texture's first rubble model spent 3 ms looking for files that cannot exist (external skins, `_glow`,
  `_luma`, `_norm`, `_bump`): `rubble::isModel` names skip them (vr_modelload.cpp). The rubble is thrown a frame after
  the cut (blastcarve step 4), not in the cut's frame.
- **A remote client** starts its map's classification on the pool at its signon (`geomodnet::ask`).
- **Result** (headless Release, A/B interleaved A,B,A,B, worst frame's carve ms, A/B): vrstart rocket 8.2-8.8 /
  3.1-4.1, grenade 9.1-9.5 / 2.3-3.2, three rockets 16.1-16.2 / 12.7-17.4; e1m1 rocket 5.9-6.3 / 1.0-1.6, grenade
  8.2-9.9 / 1.2-1.8, three rockets 8.4-9.4 / 2.3-2.8. Carve work in all (every frame of a case): vrstart three rockets
  296 -> 56-59 ms, e1m1 three rockets 76 -> 16 ms. Rocket and triple hashes unchanged.
- **Left over 2 ms:** vrstart's three rockets: the third promote (86 world brushes, 87 pieces) 5-17 ms: its pieces'
  parallel part varies with what else the pool runs, and the 87 brushes' creation (2-4 ms) and `setCarved` (1 ms) stay
  on the main thread. Then the cut (deform::carveWorld's CSG, 1-4 ms), the merges (1-3 ms). Both are pure data like the
  promote: the next step is the same split (per-brush CSG and the merge's pair tests on the pool), or a crater's steps
  computed on the pool a frame ahead and applied on the main thread; and the brushes' creation spread over frames.

### Perf notes, pass 3: a crater over frames, its brushes shown at once (geomodperf3, 2026-12-10)

- **The steps** (`vr_blastcarve.cpp` `Step`; one crater at a time, one step a frame, each blast queued behind the
  last): Stage (`geomod::stage`: the met world brushes listed, the near surfaces scoped, the pieces posted to the pool
  as one `jobs::async` that runs the pass-2 `parallelFor`, and the collision's next carve posted too:
  `hull::postCarved`), Promote (`geomod::advance`: nothing while the pool works; then the pieces made as brushes,
  hidden, until `vr_geomod_blast_ms` (1) ms a frame; in the frame the last is made all are shown, the box is pushed
  (the renderer's discard, the PVS openings), `setCarved` takes the posted pieces (0 ms instead of 1) and the record
  is written; then the merge gathered and posted), Merge (applied; the cut gathered and posted), Cut (applied: the
  hole), Rubble (thrown; the cut's merge posted), Settle (applied). `flush` waits for the pool instead of polling.
- **Hidden** (`brushes::create`'s `hidden`, `brushes::show`): the piece's model is built and precached, its entity
  made with no model and not linked: not sent (SV_WriteEntitiesToClient skips an entity without a model), not drawn,
  not collided; a save leaves it out (its box is not saved either). Without it the pieces z-fought the world's faces
  for the frames before the box came. A replica (no server) makes its pieces shown: its replay is one call. Not solid
  either (SOLID_NOT until `show`, geomodsave): a force_retouch (QC's spawn_tdeath at a player's spawn, a teleport)
  links every entity, and a clip then met a SOLID_BSP with no model: a Host_Error (the Quest's first perf run: rockets
  fired while a map loaded behind the "Loading..." notice, the player spawned during the crater's promote).
- **Saves** (geomodsave): a save (`save`, quicksave, the autosaves: Host_SavegameRun) first carves every crater under
  way or queued, whole (`VR_GeomodBeforeSave`: `blastcarve::flush`, the same steps in the same order: the same pieces
  and ids), so no save holds hidden pieces, a promote without its cut, or loses a queued blast. A changelevel drops
  them with the old map. Test: `geomodsave_test.sh` (a blast saved 0..6 frames in, three queued: the pieces' hash
  after the save is the frames' own, after the load the frames' own saved and loaded).
- **The cut and merges in parts:** `deform::cutGather` / `cutSolve` / `cutApply` and `mergeGather` / `mergeSolve` /
  `mergeApply`: the reached brushes copied on the main thread, the CSG and the merge tests on the pool, the removes and
  creates in one frame in the old order (the same ids). A gather is stamped with `brushes::editSerial()`; a brush
  made, changed or removed since then has the apply gather and solve again on the main thread (`Stats::redone`; 0 in
  the tests). `carve`, `mergeIn` and `promote` are the parts at once: the replica's replay and the commands.
- **Deterministic:** the same pieces in the same order with the same ids (the hidden ones take the next free ids as
  before: nothing else makes brushes meanwhile in the tests); the rocket and three-rocket hashes match pass 2's;
  `mp_test.py geomod` 24/0, host = B. The grenade case's hash varies from run to run on the old build too (where the
  grenade settles).
- **Result** (headless, fixed frames, 3 runs each, median of the worst frame's carve ms, pass 2 -> pass 3, run one
  after the other, not interleaved): vrstart rocket 5.50 -> 1.14, grenade 1.91 -> 1.38, three rockets 13.44 (11.9-17.2)
  -> 2.16 (2.09-2.21); e1m1 rocket 1.04 -> 0.65, grenade 1.92 -> 1.01, three rockets 2.28 -> 1.21. The main thread's
  carve work in all, vrstart three rockets: 55-70 -> 18-19 ms. The worst frame is now the cut's apply (its brushes
  made and removed, 1.5-1.7 ms) or the light laid out for them the frame after (1.3-1.8 ms).
- **Latency:** a blast's hole comes 4 server frames after it (3 before: one more for the pool); the third of three
  rockets' 13-16 (13 before), each crater now 6 frames (5).
- **Left:** the cut's creates are not budgeted (a hidden swap would change the ids: the removed chunks' ids are the
  ones the old order reuses), and the light layout of a frame's new brushes runs in the next.
- **On the Quest 3** (geomodsave, release APK, unworn, real time, 3 launches a map, medians; the frame's CPU before the
  blast 5-7 ms): worst frame's carve ms / that run's worst frame CPU ms: vrstart rocket 26.9 / 38.5, grenade 16.4 /
  33.1, three rockets 19.2 / 38.3; e1m1 rocket 11.2 / 19.1, grenade 9.1 / 19.1, three rockets 13.0 / 28.5. Every case
  spends over the 72 Hz budget (13.9 ms) in a frame or two. The worst frame is `upload` (vr_brushes.cpp: the new
  brushes' light laid out on the pool and waited for, applied, then each uploaded: 7-28 ms), then the cut's apply
  (1.6-5 ms); the promote stays at 0.6-3.1 ms (its budget works). A hole 4-8 server frames after a blast; three
  rockets' last 26-34. Not tunable: `vr_geomod_blast_ms` budgets the promote only, the bake (`vr_brush_bake_workers`)
  is 0.2-2.8 ms. The fix proposed: the light layout posted and applied a frame later (as the cut's CSG), the uploads
  a budget a frame (the pieces already wait hidden), the cut's creates hidden and budgeted (above).

### Perf notes, pass 4: the Quest's uploads (geomodquest, 2026-12-10)

- **Slots apart from ids** (`vr_brushes.cpp` Entry::slot, takeSlot/freeSlot): a brush's place in the brush buffers is
  any free slot (a freed one taken again 4 host frames later: its writes are unsynchronized). Its model's draw commands
  point at it once written (`bindSlot`; `uploaded` = the revision its slot holds; `brushes::ready`).
- **Writes** (`r_brush_runtime.c` R_RuntimeBrushWrite): on Android a slot's vertices, indices and commands are written
  through an unsynchronized `glMapBufferRange` (a `glBufferSubData` into the world's buffers in use was a whole copy on
  Adreno: 15-25 ms a brush on the Quest 3); the PC keeps `glBufferSubData`.
- **Light** (`writeSlots`): a shown brush's light is laid out at once (the pool, waited for) and its slot written in
  the frame it changes, never drawn from nothing; a hidden or staged one's on the pool (`postLayouts`/`takeLayouts`:
  its faces copied, the styles' levels and vr_brush_shade taken at the post, results dropped for a brush gone or
  changed), its slot within `vr_brush_upload_ms` a frame. The job is waited for before a world goes (mem::Reset).
- **Swaps** (`brushes::Swap`: swapBegin, swapPrepare, swapCommit, swapDrop): the cut (`deform::cutSwap`/`cutCommit`)
  and both merges (`mergeSwap`/`mergeCommit`) prepare their new brushes as staged entries (registry.staged: model
  built, light, slot written; no model, no entity, their own revision count so editSerial is unchanged), then remove
  and make in one frame (`install`: the entry moved in, its entity placed, its bake queued). Ids: remove-all-then-
  create-each's, checked against the lowest free id at the commit; otherwise the plain create.
- **Box3D** (`vr_box3d_carve.cpp`): the carved mesh is taken once the pool made it, never waited for (vrstart: 70 ms).
- **Quest 3:** worst carve frame 3-10 ms (was 9-27); what is left over budget is the rubble's first model of a texture
  (gl_mesh.c's pool upload, the same whole copy: 3-360 ms). ROUND28 "geomodquest" has the table.

### Perf notes, pass 5: a run of blasts, played as he plays (geomodperf4, 2026-12-10)

- **Measuring:** `vr_geomodx_test soak <n> <seconds>` fires n real rockets at the walls in turn; `soakcheck <label>
  <budget> <steady%>` keeps every frame (CPU, the GPU where timed, carve work) until all are carved, then prints the
  clean frames' median, the worst and 99th-percentile frame over it, the frames 1 and 2 ms over, and the steady frame
  after against the clean one. `Misc/quakevr/geomodsoak_test.sh` (REALTIME=1 FLAT=1 for his way). Per-frame causes:
  `vr_frame_log N` (each frame's top three scopes, profile/framelog_*), `vr_perf_record 1` (CSV), `vr_svtickprof`,
  `vr_debug_box3d 1` (slow Box3D steps with bodies, awake, contacts), `vr_profile 1` + `vr_profile_dump` (the tree).
- **What his drops are** (e1m1, flat, real time, ThinLTO, 100-200 rockets 0.1 s apart: ~50 craters, ~1000 pieces; the
  box cap refuses the rest): the carve's own work stays small (the worst carve frame 0.02-2.9 ms). The drops are the
  pieces as entities, each frame: the clean frame's 1.2 ms grows to 5.8-6.3 ms with ~1000 pieces (draw +0.7 CPU, +0.2
  GPU; shadow select +0.27; AO occluders +0.28; view entities +0.6; QC +0.3, Box3D +0.3; sending +0.23; the client's
  relink +0.3), and the spikes: QuakeC (`find` walks every edict: 153-160 calls a tick, max 13-16 ms; the top scope in
  2651 of 17698 frames over +2 ms), Box3D's solver (bursts of 6-32 ms a step with ~300 awake of 600-1250 bodies, ~950
  contacts; none with `vr_geomod 0` and the same rockets), the pieces' draw (427 frames, +9 ms), the world's relight
  (53 frames, +12.8), the client's parse (+17.6), gore decals (+17). Frames of 130-600 ms are waits for the GPU
  ("frame fence wait", "swap"), as on origin/next: the shared machine's GPU.
- **Done:** a world piece is no ambient-occlusion box (vr_ao.cpp addBrush: it is the world where it was, as a map's own
  submodel where it was built); 0.31 -> 0.26 ms a frame with 1000 pieces (the walk of the entities stays).
- **Tried, no gain measured:** world pieces as static Box3D bodies instead of kinematic movers (box3d 0.58-0.59 ->
  0.61-0.72 ms a tick, within the noise); not kept.
- **Next:** one entity per crater (geomodcap) divides every per-entity cost above by ~20; then Box3D's contacts with
  the pieces' hulls, QC's `find` (an index by classname), and the pieces' trace cost (SV_Move 7.7-10.7 us a trace).
- **Pass 5b (the same day):**
  - *Box3D's bursts:* `vr_debug_box3d 2` adds, at each slow step, the awake bodies by kind with their contacts, and
    the constraint graph (colored, overflow, manifolds a contact). A 17 ms step: 288 awake of 720 bodies, 710
    contacts: gibs 131 (144 contacts), other props 15 (71), pieces and brush movers 69 (14), monsters 15, corpses 3
    (27), ~49 ragdoll bones. The gibs of the monsters the rockets killed, lying in the level's chunk, were woken by
    every carve: a remade chunk's shape destroyed wakes every body touching it, and a chunk is a cube of
    `vr_box3d_level_chunk` units, far bigger than a crater. Now (vr_box3d_carve.cpp take) a carve that only adds boxes
    swaps the chunk's shape quietly (b3DestroyStaticShapeQuiet, a local Box3D change, README.md), the new shape pairs
    with the bodies on it at once (`invokeContactCreation`), and only the bodies asleep within 32 units of a new box
    are woken (10-19 of the ~100 asleep at each carve, ~7000 over a 100-rocket run). Interleaved A/B (e1m1, 100
    rockets, ThinLTO, flat, real time, busy machine): the step's median 0.58 / 0.58 ms (origin/next) against 0.30 /
    0.61, steps over 4 ms 0 / 0 against 2 / 0, 470-510 bodies awake at the most in both: no measured gain. Most awake
    bodies are gibs and props the rockets themselves throw (box3d::blast, within damage + 40 units), not the carve's
    wake. The rare 6-32 ms "constraints" steps (on both builds, with 300-500 bodies awake) look like the pool's
    workers preempted on the shared machine (the solver's stages wait on each other), not the bodies' count.
  - *Chunk size:* 512 (was 1024). Per carve, the pool's remake (all parts, the slowest part): e1m1 1024 2.5-2.7 /
    1.8 ms, 512 1.7-2.0 / 0.8-1.1, 256 1.35-1.4 / 0.4; ad_crucial 1024 6.0 / 3.0 (8.2 max), 512 3.0 / 1.3, 256 1.5 /
    0.4. The main thread's part (the shapes put in) 0.13-0.2 ms at every size. Parts: e1m1 19 / 60 / 234, ad_crucial
    57 / 286 / 1341. 512 halves the remake for 5x the static shapes; 256 halves it again for another 5x (no cost
    measured, but the seams and memory grow): left at 512. `vr_geomod 0`: one shape, as before.
  - *QC `find`:* a piece's classname is now a constant engine string (PR_SetConstEngineString: the edict index buckets
    it by its text), so `find` no longer compares every piece's text: 1.9-2.0 -> 0.13-0.36 us a call (156-179 calls a
    tick; max 1.6-5.7 -> 0.6-1.2 ms). `findradius` is already through the area grid (vr_findradius.cpp): 0.003-0.02
    ms a tick, nothing to gain. brushes::ofEntity (every ED_Free) is an index by edict, not a walk of the brushes.
  - *Left:* the worst carve frames of a busy machine spend 39-57 ms in `create` (the soak prints the worst carve's
    steps); brushes::create first waits for the light bake and the world's relight on the pool (brushlight::sync ->
    worldrelight::sync), the likely cause (not yet proven by a profile; geomodrelight's);
    the pieces as entities (geomodcap2: one per crater).
- **Pass 5c (2026-12-11, after geomodcap2's groups):** the waits timed. A carveperf step `wait` (vr_carveperf.hpp)
  times the main thread waiting for the pool's light work to stop (the bake's slices, the world relight's, the
  surfaces' index); the soak prints each step's worst frame besides the worst carve frame. With the groups the worst
  carve frame is 7.7 ms on e1m1 (promote/create: the brushes' own work, wait 0.09) and 21-25 ms on vrstart
  (cut/create), and the 39-123 ms `create` frames are gone. The waits left (vrstart, 100 rockets, fixed frames): the
  relight's 121 over 1 ms (304 ms in all, max 12.7, 8 over 5) and the bake's 158 (201 ms, max 2.2). Why: the frame's
  stop let the relight's first slice do its minimum 8 luxels (run on the main thread when no worker had started it),
  any stop waited for a whole luxel's traces, and the bake looked at its stop every 8 luxels. Now a stop other than
  the frame's own (worldrelight.cpp stopSlices: stopNow) skips the minimum and leaves a luxel between its lights
  (carveDelta's `abort`: the luxel's sums kept aside and added at its end, so a luxel left is done again whole), and
  the bake looks at its stop at every luxel: relight waits 42 over 1 ms (102 ms in all, max 8.7), the bake's 3 (5.8
  ms). The rest is a worker on its luxel's traces or not yet scheduled on the busy machine; a carve that never waits
  needs the bake and the relight to read a copy of the carved world (they trace the runtime brushes), not done.
- **Pass 5d (2026-12-11):** the world relight's queue and the rubble's models. The soak counts each carve frame over
  8 ms under its biggest step: on vrstart 188-208 of them, mostly the bake step's world relight, whose gather
  stable-sorted the whole queue at each carve. Stale requests (a surface asked for again) stayed in it until taken, so
  it grew past a million entries (17-19 ms a sort). Now the gather drops the stale ones and merges the new, sorted,
  into the sorted rest (the live order unchanged): 21-25 frames over 8 ms, relight worst 3.8-5.5 ms. The rubble's
  model of a texture (Mod_ForName of `progs/vr_rubble.mdl#<texture>`) was made at the texture's first crater, usually
  in 0.3-1 ms but in some runs 50-620 ms in one frame. With carving on, rubble::prepare now makes every world
  texture's model at the load (e1m1: 79 in 17.5 ms). What is left over 8 ms is the cut and create (up to 20 ms on
  vrstart) and the bake's own work (~11 ms in a few frames).
- **Pass 5e (2026-12-11, geomodcutpool):** with geomoddraw-s1's groups, a swap's commit is 3-5 ms and the cut's worst
  frame on his destroyed e1m1 is 2.7 ms; the frames over 8 ms there were the bake step. A carve near thousands of
  pieces queued ~3500 bakes again in one frame, each queue walking the whole queue to cancel the old job and filling a
  new job's 64x32 arrays (8-19 ms). The queue now finds a brush's job by id (`bakes.byId`) and begins it afresh in its
  place, and a worker makes its arrays when it begins it: 3.7 ms at worst. The bedrock and core textures are made at
  the load (geomod::prepareRock), not by the first piece that takes one (7-15 ms). writeSlots writes the pieces not
  shown yet before the shown ones' new light, and a swap or promote that waited too long (72 frames and a second) has
  only its own pieces written (writeNow), not every dirty slot. Left: the reserve's grow writes every slot in one frame
  (~12 ms at ~3000 pieces, once per doubling).
- **Pass 5f (2026-12-11, perfnight_pc):** the grow was larger than that: on vrstart (300 rockets) each of its 5
  growths is one frame of 56-148 ms (developer 1 prints each step: lightmap 35-72 ms, vertices 9-21, marks 10-22, the
  slots 2-38). A growth now keeps the lightmap's and lux's rows it had (the same row of blocks: they are the new
  texture's first rows) instead of filling every lit surface again: the 5 growths 403 -> 281 ms (ABBA medians).
  Batching the slots' writes into one write a buffer measured no faster (dropped). Left: the lightmap's whole upload,
  GL_PackLitSurfaces, the vertex and mark buffers made again (a GPU-side copy needs the world's lightmap coordinates
  independent of the texture's height). `vr_brush_list` prints the last growth's rebuild and slot times.

## World cells: one spatial index for the map (worldcells, phase 1 design, 2026-12-10)

His words: "all of the work including physics hull, lighting, ledges, grass/moss/cobwebs, etc could benefit from a
spatial hashing or chunk-based solution that splits the entire map ... other parts of the codebase that currently
perform map-wide searches." Phase 1 is this inventory and design only; no code yet.

### Inventory (fpbase at origin/next 0ca45ba713)

**Own grids today** (each built by its module, over its own items):

| module | grid | indexes | built |
|---|---|---|---|
| vr_grass | 256-unit xy chunks (hash) | grass faces per chunk; live chunks | load (`indexFaces`), chunks streamed |
| vr_amb_moss | 256 xy chunks | moss lips | load (`indexWorld`), streamed |
| vr_amb_fx | 256 xy buckets (dense) | drip/steam sources | load (`scan`) |
| vr_ledges | 64-unit 3D cells | ledge edges, per model | load (world), on demand (brushes) |
| vr_mapstyle | 512 3D cells | surface style weights | first `mapstyle` builtin |
| vr_ambient | 16-256 3D (`vr_model_light_grid_cell`) | light probes (a sampling grid, not an index) | load, on the pool |
| vr_hull_holes | 64 xy | solids, near-side search | load |
| vr_box3d_carve | 1024 3D level parts | the physics world mesh | load, pool |
| vr_nav | navmesh tiles (xy) | Recast tiles | load, pool |
| vr_grasp, vr_ao, vr_convex, vr_box3d_mesh | per model / per pose / voxel / weld grids | one model's triangles | not map-wide: stay as they are |

Plus Quake's own: the BSP (point -> leaf, box -> leaves/surfaces by node walk, used by decals, dlights, shadows,
permdecals) and the areanodes (entities by box).

**Map-wide scans** (full passes over every world surface, brush, runtime brush or box):

- *Per frame, with craters present:* `VR_GeomodPointContents` (every SV_PointContents, client predict and trace inside
  a box) walks **every runtime brush**; `carvedecor::boxesMeet` / `supportGone` walk every box (and then the point
  contents above) for each grass blade, moss strand and web anchor checked; `brushes::blocks` walks every brush per
  trace (the bake's occlusion).
- *Per carve / blast:* `geomod::brushesIn`, `skyIn`, `textureAt`, `nearScope`, `nearestSurface`, `surfaceOn` (outside a
  staged promote): linear over all world brushes or usable surfaces; `brushlight::beginFace`: every world surface per
  baked piece face, no bounds test (on the pool); `brushes::rebakeNear`: every brush; `blastcarve::pickTexture`,
  `mergeGather`: every runtime brush; `hull::makeCarved`: every carved brush against every box, recomputed whole at each
  carve (grows with the craters); Box3D carve: every level part x every box; `nav::refreshCarve`: the box list diffed
  O(n^2), then tiles flagged (already local); `nav::takeCarveSnap`: every runtime brush.
- *Per carve, consumers that recheck everything near ANY box (not just the new one):* grass `carveRefresh` (every kept
  chunk any box meets: its blades' supportGone again), moss and webs the same; lighting's map-light shadow slots (every
  light with `holesNear` any hole redrawn).
- *Once a map (load or first use), linear:* grass/moss/webs/amb_fx/amb_shafts/sunvol/water/envmap/debris/crates/
  permdecals layout/litgrid/audiosim/hull brushes/nav solids/Box3D mesh/ledges `findPieces`/geomod `usableSurfaces` and
  `classifyWorld`; `vr_portals::build` is trigger_teleports x all surfaces.
- *Not reacting to a carve at all:* the world's ledges (a crater's lip is not grabbable; a carved-away lip still is).

**Costs measured** (headless Release, fixed frames, his game running: indicative):

- Load, `vr_startup_times` (vrstart / ad_tears, ms): grass 32 / 359, cobwebs 77 / 348, light shafts 80 / 192, model
  light grid 45 / 153, ledges 26 / 303, liquids 70 / 111, hull brushes rebuilt 33 / 140, ambient fx 3 / 28; the map
  loads take about 2.6 s / 5.2 s. Most of each module's time is its own work (placement traces, meshes); the face walk
  and binning a shared index would replace is a small part (phase 2 measures it per module).
- Per carve, vrstart with 4 then 7 craters (`vr_geomodx_test perf`, `vr_profile_dump`'s max column): `grass carved`
  2.7 ms in one frame (every chunk under any crater rechecked), `ao occluders` 2.7 ms, map-light shadow slots redrawn
  (the shadow maps' GPU max 4.3 ms, 1.1 without carves), carve cut 2.5 / merge 1.7 / promote 1.1 ms; the frame's CPU
  worst 16.7 ms (3.8 before). With `vr_geomod 0` none of the per-carve work runs (no boxes, no runtime world pieces).

### Design: `qvr::cells` (`Quake/vr/vr_worldcells.cpp/.hpp`, area P)

- **Grid.** Fixed 128-unit cubes over the world model's bounds (+64), dense: `cell = x + nx*(y + ny*z)`. 128 divides
  the existing sizes (grass/moss/fx 256, mapstyle 512, Box3D parts 1024), so a module's own chunk is a whole block of
  cells. Second level: 1024-unit regions (8^3 cells, the Box3D part size), a bit per non-empty cell, for big box
  queries and dirty summaries. A map over 2^18 cells (ad_tears-sized) takes 256-unit cells (one size a map, printed by
  `vr_cells_info`).
- **Static index** (built once a map on the job pool from the server's spawn / VR_NewMap, joined before first use;
  read-only after, any thread): world surfaces (by their bounds; geomod's packed `usableSurfaces` table becomes its item
  list), world solid brushes (`hull::worldSolid`, with geomod's class once classified: bedrock/sky/breakable), BSP leaves
  (bounds). CSR per kind (`first[cell]`, `items[]`); `forEachIn(kind, lo, hi, fn)` visits each item once (in the first
  of its cells the query covers, as vr_grasp does: no per-query state, thread-safe). Its cost must be <= the
  per-module walks it replaces (A/B in phase 2).
- **Dynamic layer** (main thread writes): runtime brushes (world pieces, chunk walls, toolgun brushes) by id, and the
  carve boxes, each in the cells of its bounds; kept by `brushes::create/rebuild/remove` and geomod's box changes. Pool
  readers take a stamped snapshot (the bake already syncs before brush changes: `brushlight::sync`).
- **Change events.** Every change to the carved world (a box added or removed; a world piece shown, changed or
  removed; any runtime brush made, changed or removed) is one `cells::Change{lo, hi, kind, serial}` naming exactly the
  cells its old and new bounds touch. `cells::serial()` replaces the scattered `geomod::version()` / `editSerial()` /
  box-count watches for the subscribers.
- **Subscribers.** `cells::subscribe(name, margin)` gives a handle with its own dirty bitset (the change's cells grown
  by the subscriber's margin: lighting by its light radius, the bake by `vr_brush_bake_reach`, decor by 8). Each calls
  `take(handle)` at its own time (its frame, its thread) for the dirty cells, which clears them. Subscribers: Box3D
  level parts, nav tiles, ledges (the world's ledges in a dirty cell dropped and made again from the carved world),
  grass/moss/webs, map-light shadow slots, the brush bake, hull's carved pieces, AO occluders. `vr_cells_dump` (Debug >
  World and Physics) prints each subscriber's dirty and rebuilt counts for the last change.
- **With `vr_geomod 0`:** the static build only (replacing the walks it serves); no dynamic layer, no events, no
  subscriber work. Entities stay on the areanodes (already a spatial index); not part of this.

### Migrations ranked by gain

1. **Carve locality for collision and decor** (per frame with craters, and per carve): point contents, `boxesMeet`,
   `supportGone`, `brushes::blocks` and `rebakeNear` ask the cells' runtime brushes and boxes instead of all of them;
   grass/moss/webs recheck only the dirty cells' chunks. Removes the 2.7 ms `grass carved` frame and the growth with
   the crater count.
2. **Geomod's own scans** (per blast): `brushesIn`, `skyIn`, `textureAt`, `nearScope`, `nearestSurface`, `pickTexture`,
   `mergeGather`, `brushlight::beginFace` (all surfaces per face), `hull::makeCarved` (only the brushes in the new box's
   cells recomputed, the rest kept): a cheaper promote and bake set-up, and a per-carve cost that stops rising with
   every crater.
3. **Lighting re-cache** (per carve, GPU): only the map lights whose sphere meets a dirty cell redrawn, not every light
   near any old crater.
4. Ledges react to carves (correctness more than speed); Box3D parts and nav tiles from the events (small: already
   local); AO occluders (to profile first).
5. Load-time walks (grass/moss/webs/amb_fx/mapstyle, portals' triggers x surfaces) on the shared static index: small,
   tens of ms on ad_tears at most; done only where the A/B shows the shared build cheaper.

Phase 2 (after his OK): the service, then 1-3, measured A/B (load, per carve, per frame); a `cells` test (a carve marks
exactly the touched cells; each subscriber rebuilds only those). ARCHITECTURE.md lists the service among its canonical
helpers then. Round notes: ROUND28 "worldcells".

### Phase 2 (done, 2026-12-10)

The service is built as designed. Items 1-3 are in, plus geomod's per-carve scans (`pickTexture`, `mergeGather`,
`cutGather`, `textureAt`), the brush bake's `beginFace` (a static index of the world's surfaces) and an incremental
`hull::makeCarved` (the parts kept; only the new boxes subtracted when the box list grows).

The per-blast worst frame was none of these. It was the carve openings (`vr_geomod_vis.cpp` `makeOpenings`, made
again at each new carve by the server's entity send), which decompressed and copied every open leaf's PVS each time.
Now each leaf's row is decompressed once a world and each box's union is kept.

Numbers, the Box3D chunk finding, the tests: ROUND28 "worldcells".
