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

## 1. What the engine gives us, and the crux (2026-12-09)

Research before choosing an approach; the facts that decided it:

- **The brush-truth pipeline is real.** At map load `vr_hull` rebuilds the world's and the brush models' solid space
  from hull 0 as convex brushes; from those brushes the collision hulls are compiled (qbsp's way) and the Recast
  navmesh is built (`vr_nav.hpp`, cached to disk). Anything that can *remove a brush* therefore removes collision and
  navmesh geometry with it, for free, at load time.
- **Runtime brushes already exist** (`func_qvr_brush`, `vr_brushes.hpp/.cpp`): a server entity, SOLID_BSP,
  MOVETYPE_PUSH; its model `*qvrbrush/<id>` is made in memory from planes (hulls with Q2 bevels, faces with map
  textures); Ironwail draws it from a reserved slot at the end of the brush buffers; light is flat at once, baked in
  game (`vr_brushlight.cpp`) or by a full bake (`vr_brushbake.cpp`); saved games keep them. "The brush is the truth,
  everything else is made from it." Removing a brush drops its entity, and with it its collision, its reserved-slot
  draw and its baked light -- no hull recompile, no face hiding.
- **Carving the *static* BSP is the crux, and it is hard.** BSP faces are large planar polygons, and world surface
  visibility is decided per whole surface by the GPU compute shader `glprogs.cull_mark` from the leaf PVS (SSBOs,
  `bmodel_gpu_surf_t` has no per-subregion control). There is no `SURF_NODRAW` granularity to exploit: hiding a
  sphere-sized piece of a static wall means cutting its faces -- BSP surgery, which the tooling (qbsp/QME
  pipelines, the vis and lighting bakes, the disk caches) does not support at run-time.

Two paths were considered:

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

## 3. Implementation (`Quake/vr/vr_deform.cpp/.hpp`)

- **`vr_test_chunkwall [distance=160] [width=192] [height=128] [thickness=24] [chunk=32] [texture=current]`** --
  a wall of fine chunks raised ahead of the player, facing them, standing on the floor where there is one (a down
  trace, as `vr_brush_here` does). The grid is built axis-aligned in a local frame, then turned by a proper
  rotation (det +1: local X -> side, local Y -> forward, local Z -> up) and translated to the spot. Defaults:
  6x4 = 24 chunks of 32.
- **`vr_test_carve_sphere [radius=48] [length] [detail=2]` / `vr_test_carve_capsule [radius=48] [length=128]
  [detail=2]` / `vr_test_carve_cylinder [radius=48] [length=128] [detail=2]`** -- all three trace along the view
  (`worldtrace::serverLine`, so it meets chunk brush models as well as the world) to where the crosshair meets
  geometry, and carve there: a sphere centred on the hit, a capsule/cylinder lying along the view and centred on it
  (the sphere ignores `length`). With nothing hit, it carves out in front (eye + forward * 512).
- All need a local game (`sv.active && sv.worldmodel`), take the server VM current (`progs::ServerVm`), and aim from
  the player edict (`player->v.angles`, eye = origin + view_ofs).
- Every chunk the shape *might* reach (the coarse `reaches` filter on the chunks' axis-aligned bounds: the sphere is
  exact, the capsule/cylinder the spine segment against the bounds grown by the radius, conservative at the corners)
  is **cut**, not removed: it is replaced by the convex pieces of "chunk \ shape" (§4), or removed when the shape
  contains it whole. The chunks are collected first, then cut (`forEach` must not be edited under).
- **Explosions carve too** (2026-12-09): every blast routed through the game's `T_RadiusDamage` -- a grenade's, a
  rocket's, a monster's death -- cuts a sphere out of the chunks at its point of impact (`qvr::deform::carveSphereAt`,
  called from `Quake/game/combat.cpp`), the same cut as the commands (§4) at detail 2 and silent (a blast is no console
  command to report from). The radius is `vr_deform_explosion_radius` (default 36; 0 or less turns the carve off
  entirely).

## 4. The smooth cut -- CSG tessellation (`Quake/vr/vr_deform.cpp`)

The hole is the shape's own surface, not cube steps. The pieces:

- **The shape as a convex polyhedron.** Each carve shape is approximated by facet planes -- an outward unit normal and
  its distance, `dot(x, n) <= d` inside. A sphere and a capsule take an icosphere's face normals (frequency `detail`,
  20*detail^2 faces), each made the plane tangent to the shape along it (a capsule: tangent to whichever end is
  farthest along the normal, plus the radius -- the convex hull of two balls). A cylinder takes `detail*6` flat sides
  about its axis plus its two flat ends.
- **Cutting a brush by a plane** (`clipKeepInside`): the brush system's primitive is a brush's planes, so a cut keeps
  the faces that still meet the kept side (their planes are unchanged -- a cut only trims a face, never turns it) and
  adds the cut face. That is the whole CSG tool.
- **The decomposition is sequential and disjoint** (`decomposeChunk`): walking the shape's facets, the part of what
  remains *outside* a facet is entirely outside the shape -- a piece -- and the part *inside* the facet goes on to
  the next facet; what is left inside every facet is the hole (dropped). The pieces are convex, do not overlap, and
  their union is exactly "chunk \ shape", so collision, drawing and light follow as for any brush. A chunk the shape
  contains whole yields no pieces (it is removed); one it misses whole is re-formed by its pieces.
- **The 16-plane bound.** A sequential piece carries the chunk's planes plus one per facet walked, so a very fine
  shape on a large chunk could pass `maxFaces` (16). Where one would, that chunk falls back to the naive cut
  (`decomposeNaive`: each facet's outside taken from the whole chunk, one clip each, so at most one more plane than
  the chunk had) -- the pieces overlap there, but the overlap is coplanar and carries the same texture, so it draws
  as the chunk would, and every piece stays within the bound. `vr_brush_max` (default 256) bounds how many brushes a
  map holds at once; `create` reports refusals.

### Known limitations (accepted for now)

- The hole is faceted, not perfectly smooth: its surface is the shape's polyhedron (20*detail^2 facets by default).
  More `detail` is smoother and costs brushes.
- For chunk walls, the room behind the hole may still be vis-culled if the surrounding static world separates the
  rooms. World holes use HM3's all-visible PVS fallback while any crater exists; that fixes the void case but remains
  a performance stopgap rather than the final runtime-culling design.
- Aim uses `player->v.angles`; in VR the headset view may differ -- if the carve misaligns with the crosshair,
  switch to `r_refdef.viewangles`.
- The brush-reserve slot count (`vr_brush_max`) bounds how many brushes a map holds at once -- a fine cut on a fine
  wall can spend it; `create` reports refusals.

## Path 3: the carved world -- stage A (2026-12-10, branch agent/geomodA)

His words: "Red Faction-style destruction of EXISTING map geometry ... in a proper way, backed by tests". World holes
(Path 2) are switched off (`vr_worldholes` 0: explosions record no spheres; SV_MoveHoles, the contents check and the
HM3 PVS drop are inert at 0 spheres; the code and worldholes_test.sh stay, the test forcing it on).

**How a carve works** (`Quake/vr/vr_geomod.cpp`, `vr_deform.cpp`'s `carveWorld`, `vr_hull.cpp`'s carved section):

1. **Region.** The shape's bounds plus 8, sides snapped to 8k+4 (the maps' brushes sit on 8 and 16: no sliver under a
   unit between a region side and a face).
2. **Promote.** Every world solid-leaf brush (vr_hull's hull 0 rebuild, `hull::worldSolid`) meeting the region is
   clipped to it and made a runtime brush (`func_qvr_brush`), each face with the texture and Valve alignment of the
   world surface it lies on (same plane, largest overlap; texinfo vecs -> uAxis/scale/offset). Parts already inside an
   earlier region are subtracted first (`decomposeChunk`): overlapping regions compose, nothing is promoted twice.
   Pieces over 16 faces are split. All pieces are made or none (rolled back).
3. **Cut.** Path 1's CSG cuts the shape out of the breakable pieces (`carve`, unchanged): the crater has real faces.
4. **Hide the world inside the region.**
   - Rendering: the holes SSBO (binding 11) carries the boxes after the spheres; the world shader discards the world
     model's OWN fragments inside a box (`QVR_CF_WORLD_STATIC`, set from `retro.w == 2` on `cl_entities[0]`; brush
     models and runtime brushes are never discarded). Sky surfaces are not discarded (sky brushes are not promoted).
   - Collision: a world trace whose box reaches a promoted box runs the Q2 brush sweep over the world's brushes with
     each promoted brush replaced by its remainder outside all boxes (`hull::setCarved`, `carvedTrace`): SV_Move
     (`SV_ClipMoveToEntityQVR`, the narrowed `bspbox` too), zero-length moves (SV_TestEntityPosition, SV_CheckStuck),
     worldtrace::serverLine (through SV_Move), and `SV_PointContents` (`carvedContents`, then world pieces holding the
     point are solid).
5. **The map's outside is unbreakable.** Classification at map load: seeds are sky brushes and brushes reaching the
   world box (bounds +-64) or with face samples outside it; the flood goes through neighbours that touch no open space
   (face samples 0.25 out: centroid, toward each vertex and edge middle); unbreakable = flooded plus their neighbours.
   Unbreakable brushes in a region are promoted whole (group `lockedGroup`) and never cut, so the void is never shown.
6. **Saves** keep the pieces (runtime brushes) and the boxes (`// qvrgeo` lines); the load re-derives the hull override.

Command: `vr_test_carve_world [shape=cylinder] [radius=44] [length=64] [detail=2]` (Debug > World and Physics > Carve
the World Ahead; `vr_geomod_dump` for the report). Self-test `vr_geomod_test <phase>`, `Misc/quakevr/geomod_test.sh`.

**Measured (e1m1, geomod_test.sh):** a 48-radius cylinder through a 176-unit wall: 15 world brushes promoted into 15
pieces in 9 ms, 9 cut into 52 in 2 ms; the overlapping second carve: 12 met, 8 new pieces, 26 cut into 61 (2 ms); an
outside wall: 2 promoted unbreakable, 0 cut. A 16-unit wall: 7 promoted (5 ms), 3 cut into 20 (0.6 ms).

**geomodB (2026-12-10, branch agent/geomodB): aim, bedrock, gaps, the uncut look.** His feedback: the carve did not
go where the crosshair was; walls round e1m1's spawn changed texture but would not open; carving between geometry
showed the rest of the map through gaps; the void should be bedrock.
- **Aim.** `vr_test_carve_world` (and the other `vr_test_carve_*`) centre on `crosshair::target` (vr_crosshair.cpp): a
  headset's main hand's crosshair ray (else the off hand's, else the head's gaze) to the world it meets; flat screen,
  `flatplay::crosshairRay` / `flatsight::crosshairHit` (the middle of the screen). A cylinder lies along that ray (pitch
  included) from 8 before the point. The drawn crosshair uses the same ray (`handRay`).
- **Bedrock replaces "outer walls unbreakable".** Seeds touch no open space; bedrock = the flooded brushes (the void's
  leaves) only, not their neighbours: every wall a room faces is breakable. Inside a box bedrock is promoted
  (`bedrockGroup`) and drawn but never cut; its faces take the nearest wall's texture and are baked darker
  (`vr_brush_bedrock_shade` 0.4, chosen over a wad rock texture: every map has its walls' textures, not every map a
  rock). A carve into an outer wall ends on that surface. Sky brushes are still never promoted. A wall's inside that
  the void reaches is bedrock too (a thick wall split into leaves can stop a tunnel half way).
- **The gaps' cause:** the world pieces are runtime brush entities, and SV_WriteEntitiesToClient sends an entity only
  when a leaf it touches is in the player's PVS. A piece behind the wall (its leaves the next room's) or wholly inside
  the compiled world's solid (no leaf at all) was never sent, so the crater's back was missing while the world's faces
  there were discarded: the far rooms showed through (e1m1 survey wall 7: 70 of 157 pieces on the client). Now
  `VR_GeomodSendPastPVS` sends every world piece (the model name gives the brush: `brushes::ofModel`, no search).
  Also: `carve` is all-or-none on `vr_brush_max` (a chunk was removed before its pieces were made: none made, a hole).
- **The uncut look.** A promoted piece's face that lies on a world surface takes the compiled lightmap there
  (vr_brushlight.cpp `worldLuxel`, bilinear on the world's 16-unit grid, per style) instead of the bake; a piece face
  over world surfaces of different looks (a leaf spanning two map brushes' textures) is split along their edge
  (`splitByLooks`) and each part textured again. e1m1 spawn pillar, promoted only: mean pixel difference 2.5/255 (it
  was a visibly different colour); a band at a texture seam still differs a little.
- **Tests** (geomod_test.sh): `overlap` and `outside` cast 128 rays from each crater's open spine points; each must stop
  on a piece, a brush model or a world face outside every box (`backing`: no face = the inside of the solid, the far
  rooms); `outside` carves an outer wall into its bedrock; `light` checks the bedrock lit and darker; `shown` checks
  every world piece on the client; `aim` checks the carve centre within a unit of the crosshair's target with the body
  turned away. `vr_geomod_test survey <first> <count>` carves 57 e1m1 walls (and an overlapping second carve each) with
  the same ray check; `view <i>` / `promote <i>` for screenshots.

**geomodC (2026-12-10, branch agent/geomodC): the bedrock's rock, stage B's visibility (done).** His feedback: "force
the 'bedrock' to use a specific rocky darkened texture"; "If I stand inside carved geometry, some objects get culled
(e.g. doors, lifts, ladders) even though I can see them."
- **Bedrock texture** (vr_geomod_rock.cpp): every face of a bedrock piece takes one texture, laid with Quake's default
  axes (a texel a unit: no stretch on a cut). Built-in `qvrbedrock`: 128x128 made at load (no id asset) -- craggy
  blocks (Worley cells warped by noise, each its own tone, lighter in the middle), dark cracks between them, thin
  ridged-noise fractures, fBm grain; a dark grey-brown put in the palette's greys and browns (rows 0, 1, 7, 10: no hue
  speckle, no fullbright), mipmapped, with the world's height-made normal map. `vr_geomod_bedrock_texture` (tunable,
  empty) names a map texture to use instead when the map has it. `vr_brush_bedrock_shade` still darkens its bake: 0.6
  now (was 0.4; the texture is dark itself, and at 0.4 a tunnel's end baked black).
- **The cause of the culling:** SV_AddToFatPVS skips solid leaves, and a crater lies in the compiled world's solid: an
  eye there got an empty fat PVS, so no entity was sent (doors, lifts, monsters, items, ladders) except the world pieces
  (sent past the PVS). The client drew the world all-visible (the solid view leaf's fallback, and HM3 while any box).
- **Visibility through the carve** (vr_geomod_vis.cpp): the boxes that meet make an opening; its open leaves are the
  non-solid leaves its boxes touch (grown by 2), each leaf's PVS and their union kept (made again when the boxes change,
  at the next view: e1m1 2 openings, 17 leaves, 0.015 ms). A view inside an opening's box (within 8) takes the union; a
  view whose PVS has one of an opening's leaves adds the leaves it lacks and their PVS (room A sees room B through a
  hole, and what B sees). Hooks: `SV_FatPVS` (the entities sent, r_showbboxes), `PF_newcheckclient` (monsters see the
  player through a hole), `R_ChooseVis` (the world's faces, static entities; the solid view leaf's all-visible fallback
  kept only outside every box), `VR_GeomodSendPastPVS` (an entity with no leaf in a crater the view sees is sent).
  HM3's no-PVS stopgap now holds only for the legacy blast spheres (`VR_WorldHolesNoVis`); a carve keeps the map's PVS
  (e1m1: room A's leaf sees 281 of 1148 leaves with the hole, 151 before; without the PVS it was all). Cost a view:
  ~0.1 us added to SV_FatPVS or R_ChooseVis (a row of 144 bytes copied and or'ed per touched opening).
- **Tests** (geomod_test.sh): `outside` checks every bedrock face the rock, world-aligned, and the texture uploaded;
  `vis` checks from the crater's middle (compiled leaf solid) both rooms and not the whole map, room A sees room B's
  leaf (B was not in A's PVS) on the server and in the client's view, far leaves stay culled, the nearest map door room
  A sees is sent from the crater, a leafless entity in the crater is sent to A; `placecrater` + `visclient`: the
  player's eye in the crater, the door on the client and in the rendered view's PVS.

**Known gaps (stage A/B):**
- The PVS through the carve is one level deep: an opening seen only through another opening is not added. A big web of
  meeting boxes makes one opening whose union approaches the PVS of all its rooms.
- The bake leaves a deep tunnel's end very dark (e1m1's outer wall: the bedrock's mean 14 of 255): the rock shows in
  light (a flashlight, a muzzle flash) or with a lower shade.
- The navmesh: opened through a crater since geomodnav (NAVMESH.md 26): the tiles a carve reaches are rebuilt from the
  carved world on the pool.
- Explosions do not carve yet; no debris. Stage C.
- The sweep near a box ignores vr_hull_holes' hole blockers; client prediction, `playerBoxFits` and lowceil still read
  the compiled trees (a crater's edge can feel different for a frame on a remote client).
- Remote multiplayer clients do not get the discard boxes (the world shows through the pieces there); every world
  piece is sent to them each frame (1400-byte datagrams fill: far entities dropped first by sv_netsort).
- Lighting: the pieces are baked as runtime brushes (vr_brushlight.cpp). The bake's occlusion and contents read the
  carved world (else every crater luxel sat in the compiled world's solid: black), and each luxel of a face inside a
  crater gets its fill from the world's light at the openings it sees (`craterFill`: 26 ways, the lit surface where
  the map's solid ends within 256 units, by each way's cosine to the face, plus half the openings' mean light thrown
  back by the crater's own faces; made at every other luxel each way; taken where the lights' own light is less,
  never added to it). A luxel under a
  neighbouring piece takes its lit neighbours' light (`spreadFace`). ROUND28.md "carvelight".
  A face on the map's own surface copies that surface's luxels and light directions, each at its own place, also past the
  piece's edges; the map lights' cached world depth holds the pieces (ROUND28.md "darksquare").
- `vr_brush_max` (256) bounds the pieces a map holds; big or detailed carves spend it fast.
- A round hole flush with a floor cannot hold a standing box: the walk-through test's hole dips 16 under the floor.


## Path 3 stage C: explosions carve the world (2026-12-10, branch agent/geomodX)

Every explosion that goes through T_RadiusDamage (rockets, grenades, exploding boxes, monsters' blasts) carves a
crater in the map's own walls, floors and ceilings and in Path 1's chunk walls (`vr_blastcarve.cpp`, hooked in
`combat.cpp`).

- **Where:** the nearest surface within 0.8 r of the blast (along the projectile's flight, then the six axes). It must be the
  world or a runtime brush. Doors, plats and other brush models (also the entity the rocket hit) are never carved, and
  neither is anything within 8 units of a sky brush (`geomod::skyIn`).
- **Size:** r = damage / 3 x `vr_geomod_explosion_scale`. Under the `vr_geomod_blast_radius_min` tunable (16) it carves
  nothing; it is clamped to `_max` (72). A rocket (120) gives 40, a grenade 40, `big` at scale 2 gives 72 (walkable).
  geomodkinds (vr_blastkinds.hpp): times the blast's kind's strength (`vr_blastkind_<kind>`, from the inflictor's
  classname and owner; AD's `ad_T_RadiusDamage` carves too) and the wall's material's multiplier (`vr_blastmat_<m>`,
  from the hit face's texture name: `geomod::textureAt`, `materialPatterns`). The surface search uses the kind's
  radius; the material then sizes the crater (metal 0.5x can drop a small blast under the minimum: nothing).
- **Rough edge:** the shape is a convex polytope, not a sphere. Its facets are a Fibonacci sphere (12 + r/4, max 24;
  a rocket's has 16), turned by a seeded rotation. It is squashed 0.8 along the surface normal, with each facet's
  distance jittered (-0.22..+0.12 r, and one in five pushed in by 0.2 r more), all scaled by `vr_geomod_roughness`.
  The seed is the hit point (quarter units), the normal and the radius, so the same blast always makes the same crater
  (`geomodx det`: the same brush hash on two fresh maps).
- **Spread over frames:** blasts queue in order up to the remaining map box budget. Only the active job holds working buffers. One step runs per server frame: promote, merge, cut (then
  rubble), merge the cut. The carve keeps Path 3's all-or-none rule: a cut that does not fit changes nothing.
- **Brush budget:** the cap stays at 1024 (QVR_BRUSH_MAX_SLOTS). Raising it costs about 8 MB of lightmap per 1024
  slots, so that is his call. A blast is refused ("full", nothing done) when fewer than `vr_geomod_blast_reserve` (160)
  slots are free, when 64 boxes are already used, or when the queue is full. `mergeAround` merges the world pieces near
  the crater, before and after the cut. Two pieces merge when their union is convex (each one's kept planes hold the
  other's corners and the volumes add up) and every plane they share has the same texture and alignment. A rocket crater
  was 39 brushes and is now 23. After 30 blasts on e1m1, 28 carved, 0 refused, and the brushes went from 179 to 831 of
  1024 (the rest had no surface or hit a brush model).
- **Promote cost:** `surfaceOn` (the world surface a piece's face lies on) used to walk every surface of the map for each
  face, about 1 ms per world brush met. A promote now first lists the usable surfaces within 16 units of its box
  (`NearScope`). The mean promote fell from 10 ms to 5 ms; the cut is about 2.5 ms and the merge under 1 ms. The worst
  single step is about 20 ms, a promote meeting many world brushes. Those numbers are from a headless run of the kit's default build,
  while his game was running. On the Quest, estimate 3-4x: about 15-20 ms for a usual promote,
  so it costs one dropped frame per explosion.
- **Rubble** (`vr_rubble.cpp`, client side): chunks textured with the carved wall's own texture. The model is built in
  memory, `progs/vr_rubble.mdl#<texture>`: six frames of jittered boxes, skin from the texture's 8-bit pixels, no id
  asset written. The count is r/3.3 x `vr_geomod_rubble_amount`, at most 32 per blast. The chunks are thrown out of the
  crater, bounce (0.3) and slide on point traces, settle, live `vr_geomod_rubble_life` (5 s, ±20%) and fade for 1 s.
  At most `vr_geomod_rubble_max` (96) live at once, oldest first out. Dust comes from WallDust particles. Each chunk is
  one alias entity with no collision, so it is cheap on the Quest.
- **Settings:** VR Settings > World > Destructible Walls: Explosions Carve Walls (`vr_geomod_explosions`), Crater Size
  (`vr_geomod_explosion_scale`), Crater Roughness, Crater Rubble, Rubble Amount. All are saved cvars.
- **Visibility:** geomodC's openings are rebuilt from `geomod::version()`, which every promote bumps, so explosion
  craters open the PVS like the test's.
- **Test:** `Misc/quakevr/geomodx_test.sh` (11 phases: find, det, plan, real rockets and grenades, walkable big
  crater, off-switch, budget after 30 plus overlapping blasts with a 64-ray gap check, rubble cap, rubble gone).
- **Open:** rubble is spawned on the local client only, so remote multiplayer clients see craters but no rubble. AD's
  own T_RadiusDamage does not carve. Blasts in open air with no surface within 0.8 r carve nothing.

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

## Path 3 stage D: the carved world in multiplayer (2026-12-10, branch agent/geomodD)

`Quake/vr/vr_geomod_net.cpp`. Before: remote clients got every world piece as an entity each frame, no discard boxes
(the world showed through), no carved collision for their prediction, and no rubble.

- **Records.** `geomodnet::Recorder` wraps the three edits: `geomod::promote` (its box), `deform::carve` (the shape
  and its facets) and `blastcarve::mergeIn` (its region). The brushes' journal (`brushes::setJournal`) lists the
  brushes made and removed. A record keeps the world pieces among them (the server's ids and the pieces) and an FNV-1a
  checksum over each made piece's id, group and faces (the doubles' bits, texture, alignment) and the removed ids. Only
  on a server with room for others (`svs.maxclients > 1`). A saved game's load records its boxes and all its pieces as
  they are (`noteLoaded`). Rubble (texture, place, normal, radius, seed) goes with the crater's cut record.
- **Sending.** A remote client sends `vr_geomod_replica` after its "spawn"; the server then writes its records into
  that client's reliable message in order, up to 8 KB a frame while the message holds under 16 KB. A record is one
  `QVR_SVC_GEOMOD` Op message (about 60 bytes for a promote, 800 for a 24-facet cut). Pieces as they are go in Begin,
  Boxes and Pieces (about 1.2 KB each) and End messages. World pieces are not sent to it as entities (`VR_GeomodHiddenFrom` in
  SV_WriteEntitiesToClient).
- **Replay.** With no server here the carved world is the client's own map (`hull::carvedWorldModel`: geomod's
  promote, vr_hull's carved sweep and contents, the PVS openings, the brush light). While replaying, `brushes::create`
  makes models without entities (`setReplica`), and the made pieces take the server's ids in order (the journal's
  `ids`). Ids match, so the server's other runtime brushes, still sent as entities, never name a replica piece. The
  pieces are drawn as client entities (`addToScene`) and baked on the client.
- **Fallback.** A checksum that is not the server's: the replay is undone (its pieces removed, the removed made again,
  the boxes as before) and said on the console. The client sends `vr_geomod_resend <n>` and holds later records until
  the pieces come (removed ids, the pieces' doubles, the boxes). The PC's and the Quest's carve math is the same to
  the bit ("Cross-platform math" below); a dedicated server's carves still take it (its textures have no GL texture,
  so its pieces' looks are chosen otherwise). It works, with more bandwidth.
  An answer is never sent inside another record's messages; the server keeps one answer at a time for a client, and
  only for a record it was sent. A record that never came (a number skipped) is asked for the same way.
- **Room.** A client says how many brushes it can hold (`vr_geomod_room <n>`: its `vr_brush_budget_mb`, a Quest's 96 MB
  against a PC's 256). The server's carves stay within the least of them (`geomodnet::carveRoom`; never under a Quest's
  default). A record that still does not fit (a late joiner on a much carved map) is put back whole, said on the
  console, and that client (`vr_geomod_room 0`) follows no later carve: no hole into the void, but walls the server has
  carved stay whole for it until the next map.
- **Prediction.** `ClientBody::trace` and `line` (vr_predict.cpp) take `geomodnet::clientTrace` where it reaches a
  box: the map's brushes less the promoted ones (`VR_GeomodClipWorld`), then each piece's own planes (`brushes::clipBox`).
  `contents` takes `VR_GeomodPointContents`.
- **Test:** `mp_test.py geomod`, see ROUND28 "geomodD".
- **Open:** a remote splitscreen client's second seat is not a replica (it gets the pieces as entities). The client
  trace in vr_trace.cpp (teleport aim, crosshair on a remote client) still meets the compiled world. A late joiner
  throws no rubble for the craters cut before he joined (Msg Live ends his history). Path 1's chunk walls and the toolgun's brushes are still not replicated (BRUSH_TOOL.md).

## Cross-platform math: the carved world the same to the bit on the PC and the Quest (2026-12-10, branch agent/xplatmath)

His words: "all math to be consistent across platforms, within reason". Measured with
`Misc/quakevr/xplat_hash_check.py` (the same carve script on two machines; ROUND28 "xplatmath").

- **What already held:** no FMA contraction on either build (`-ffp-contract=off` for every Android target; the PC's
  x64 code has no FMA without `-mfma`), no fast-math, no `long double`, glm without SIMD: `+ - * / sqrt` give the same
  bits on both. The CSG (clipKeepInside, the decomposition, the promote, the merges, the protected cores' split), the
  floods and the static entities' carve were bit-equal PC vs Quest given the same inputs.
- **What differed:** the C library's `sin`/`cos` (UCRT vs bionic: 190 / 182 of 1,594 values an ulp off the portable
  ones, the two libraries' hashes different). Used by deform's cylinder facets, blastcarve's random turn and
  golden-angle facets, geomodprotect's zone direction (each machine finds the zones from the entity lump) and the
  test's wall finder. Now `geom::portableSinCos` (vr_geom.hpp: fdlibm's kernels after a pi/2 reduction, only `+ - *`
  and floor): the same on both. A replay never needed it (a record carries its facets); the zones and a same-script
  run on two machines do.
- **A save's round trip:** the pieces were written as three decimal points a face (`%.12g`) and the boxes as `%.3f`;
  a load changed their last bits (some planes by 0.01: a thin face's points span a small triangle). Now each face line
  is followed by `// qvrexact <its line's hash> <15 numbers' bits>`, and a `// qvrgeo` line carries its six numbers'
  bits after the decimals; the reader takes the bits when the face line's hash matches (a hand-edited .brushes file
  keeps its points). Older saves load as before. A loaded game hashes equal to the live one.
- **Tools:** `vr_geomod_net xplat [label]` (the hashes: world pieces, every brush, boxes, floods, relit light, the
  doors' last body, libm vs portable trig; it waits for the relight and floods to settle), `vr_geomod_net dump <file>`
  (every brush's numbers as bits); a replay that is not the server's says where it first parts (piece, face, field,
  both values) once the server's pieces come.
- **Audit (MP, gameplay-relevant; the game is server-authoritative, so only what a client works out itself can part):**
  - carve replay (pieces, boxes, cores, static entities' pieces): bit-equal; checksum and fallback kept as the net.
  - floods (each client works its own out): bit-equal (hash) PC vs Quest.
  - a client's own prediction (vr_predict.cpp, float player physics) may part by an ulp: the server corrects it every
    frame (far under a unit). Cost to make exact: high (the engine's float movement code); not worth it.
  - Box3D bodies (props, ragdolls, doors' leaves): server only, sent as entities (Box3D is built without FMA). A
    door body's rest place differs between runs with the frame timing anyway (real time vs fixed frames).
  - monsters' AI, QC's random numbers, damage, the navmesh rebuilt after a carve: server only.
  - a dedicated server (not math): its textures have no GL texture, so its pieces' looks are chosen otherwise and
    every replay of its carves takes the fallback (`brushes::usableTexture` needs `gltexture`). Cost: small (the BSP's
    textures without GL); not done here.
  - cosmetic, skipped: rubble (each client throws its own), the relit light (lightmap bytes), grass, particles.

## Protected progression: a reinforced core round doors and lifts (2026-12-10, branch agent/geomodprotect)

His words: "geometry within distance of those elements ... has a destructible surface layer, but an indestructible
unique-looking reinforced concrete or steel texture underneath ... strip a bit of geometry without making a hole";
lifts and plats stay unbreakable, "reinforce the shaft". `vr_geomod.hpp` "Protected progression".

- **Zones** (`vr_geomod_protect.cpp`, from the world model's entity lump, so a server and a remote client find the
  same): `func_door` with a key (spawnflags 8/16, AD's `customkey`) and its slide; `func_door_secret` grown by its
  size; `func_plat` and its way down (its shaft); `func_train` at every path corner (its whole way); `func_button`;
  `func_episodegate`, `func_bossgate`. Each box grown by `vr_geomod_protect_radius` (80). Plain doors and triggers
  are not on the list (no gate to get round). Movers are brush models: never carved (only world pieces and runtime
  brushes are cut: `deform::cutGather`).
- **The split** (`vr_geomod.cpp` piecesOf -> splitCores): a breakable world brush meeting a zone has its faces toward
  open space found (sampled just outside, as the classification samples); its core is the brush inside the zone and
  deeper than `vr_geomod_protect_depth` (12) under those faces. Its promoted parts are cut into the core
  (`coreGroup`, never cut: `isUncarvable`) and the rest (`decomposeChunk`). A brush with no open face is all core; one
  along a thick wall's surface (its core empty, solid behind it) has none (the brush behind is core); a thin wall (open
  space again within twice the depth straight in) keeps a core at a halved depth, down to all core.
- **The look** (`vr_geomod_rock.cpp`, made at load like the bedrock's rock, with its normal map; `coreName`; his
  ask "a reinforced concrete-like texture with visible rebar", chosen over riveted steel plates): `qvrconcretecore`, grey poured concrete (mottle, aggregate, pores, form-tie holes with rust stains) over a mesh of
  rusty ribbed rebar every 16 units, each bar round-shaded (lit edge, dark far side, its shadow in its groove), tie wire
  at the crossings, rust run under the bars, one bar broken with its stub bent and one broken; material stone
  (`*concrete*`). A core face that is the map's own surface (most of it open just outside) keeps the world's look.
  Lit as every piece (no bedrock shade). The texture is the only cost (128x128, 8-bit).
- **Saved, sent**: the core pieces are runtime brushes with their group and texture: a save keeps them; a remote
  client replays the promote with the same zones (the three settings are server rules: the host's values).
- **Settings** (World > Destructible World): Protect Progression (`vr_geomod_protect` 1), Protection Radius,
  Surface Layer Depth. A change applies to walls not promoted yet.
- **Test**: `Misc/quakevr/geomodprotect_test.sh` (vr_geomodprotect_test on/off/look on e1m1, e1m2).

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

## Path 3 floods: a crater that breaks into a liquid fills (2026-12-10, branch agent/geomodwater)

- **What:** when a carve opens the world next to a liquid (water, slime, lava: the map's liquid leaves), the carved
  space connected to it below that liquid's surface fills with it. Swimming, waterlevel, slime and lava damage, the
  underwater tint, fog and warp all follow; its surface is drawn at the liquid's height with the liquid's own texture
  and alignment. A new flood rises from its lowest cell to the surface over 0.8 s, the server splashing at the breach
  (a big splash, then small ones with the water's sloshes, vr_water_sounds) while it rises. `vr_geomod_water.cpp/.hpp`.
- **How:** worked out from the carved world alone, so the server, a remote client's replica and a loaded game all
  have the same flood with nothing sent or saved. On an 8-unit grid: the carved cells (solid as compiled, open in the
  hull's carve, in no world piece) of a box a liquid leaf meets (its BSP walked over the box) that touch the liquid
  below its surface are the breach; a flood fill goes on through carved cells whose middle is under the surface. The
  surface height is the liquid's compiled contents probed up from the breach. A point is liquid where its cell is
  flooded (or, solid as compiled, a flooded cell's neighbour: the crater's rim) and it is under the (rising) surface:
  `VR_GeomodPointContents` (the server's and the replica's contents and prediction) and `VR_LiquidContents` (a view in
  a crater: its leaf solid as compiled). The surface: at each flooded height, the promoted world brushes' sections
  less the world pieces' (the crater's exact outline), kept over flooded cells, both ways up, as brush models with
  SURF_DRAWTURB faces in runtime brush slots (`brushes::takeRenderSlot`), drawn by the brush models' liquid pass
  (refraction, waves, fresnel as the map's). The rise moves the model down and up (its entity origin).
- **Rules:** never drains: a later carve only adds (the space it opens connected under the surface floods too, a
  dry crater later joined to a flooded one included). A lip: a flood's carved space meeting the map's own air (not
  liquid) under the surface (a wall blasted through into a lower room) holds the flood at the lowest such opening's
  bottom (an 8-unit cell's floor; its top for air above): it spills there (falling splashes every 0.2 s and a slosh
  every 0.4 s for ~3.8 s) and nothing past it fills; the cells under the lip joined to a breach under it fill (a
  single clamp, not a full priority flood). Two liquids at different heights
  reaching one crater: the first breach found (scan order) claims a cell. A flood is capped at 40000 cells. Worked out
  once a crater's steps are all done (`blastcarve::pending`), not while a promote is staged; nothing near a liquid:
  only the box's BSP walk.
- **Cost (PC, one flood):** worked out on the job pool (`jobs::async`) from lists the main thread takes (the boxes,
  the promoted brushes' planes, the world pieces' planes: pointers into caches kept unchanged while a job runs) and
  applied a frame or more later (a loaded game's at once); the same lists give the same floods on the host and every
  replica. Main thread 0.04-0.08 ms (gather + apply; was 8-9 ms); the pool 7-25 ms (e1m1 pool wall 2611 cells ~7 ms,
  the lip case ~18-25 ms); a carve with no liquid in its box: the boxes' BSP walk only. Contents tests: a
  bounds check without a flood near.
- **Test:** `geomodwater_test.sh` (11/0, the lip case included) and `mp_test.py geomodwater` (10/0), see ROUND28 "geomodwater".
- **Many craters (geoflood, 2026-12-13):** every working out is from scratch (the map's liquids are the seeds, the
  flood goes through all carved cells), so the order of the carves does not matter -- given true lists. Two faults
  made it matter: a world piece's cached faces were taken by brush id and revision alone, and ids are reused (a later
  carve's pieces took a removed piece's id: tested with the gone piece's faces, the earlier flood dried and the new
  crater stayed rock); and a point on a box's face counted as in the box (a one-cell shell of "open" cells round every
  box whose faces fall on cell middles, i.e. on the map's grid). The cache now compares the faces; a box's face is
  outside it. A cell along the map's liquid with its middle in rock but a quarter of it carved (a sliver) floods as
  that liquid without passing the flood on. A true lip still holds the whole joined space at the lip's height, also
  one opened later (what was wet above it dries: the one case that drains). Tools: `vr_geomod_water slice <z> <x0>
  <y0> <x1> <y1>` (a layer of cells, a letter each: flooded, open and dry, in a piece, in no box, rock...), `vr_geomod_water
  at <x> <y> <z>` (each test's answer for a point), `vr_geomodwater_test carve|bore|wet` (a blast or the drill's hole
  at a point; `wet`: an independent 4-unit flood fill of the carved space from the map's liquid, every joined point
  under the surface must be liquid). ROUND28 "geoflood".
- **Open:** the world's geometric-wave mesh does not reach the flood's surface (flat, the shader's waves only); a flood's
  surface takes runtime brush slots (one per ~40 polygons), from the same room as the toolgun's brushes.
### Phase 2 (done, 2026-12-10)

The service is built as designed. Items 1-3 are in, plus geomod's per-carve scans (`pickTexture`, `mergeGather`,
`cutGather`, `textureAt`), the brush bake's `beginFace` (a static index of the world's surfaces) and an incremental
`hull::makeCarved` (the parts kept; only the new boxes subtracted when the box list grows).

The per-blast worst frame was none of these. It was the carve openings (`vr_geomod_vis.cpp` `makeOpenings`, made
again at each new carve by the server's entity send), which decompressed and copied every open leaf's PVS each time.
Now each leaf's row is decompressed once a world and each box's union is kept.

Numbers, the Box3D chunk finding, the tests: ROUND28 "worldcells".
