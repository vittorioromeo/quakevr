# World deformation (Red Faction-like): decision log and plan

The brief (2026-12-09, the author): a PC-first experiment that allows complete deformation of the world geometry --
"subtract" any three-dimensional shape from the existing brush geometry at run-time, cleanly, adjusting and
recomputing the brushes' shape where the deformation happened; deform or make a hole into a wall/floor/ceiling by
subtracting a sphere-like shape; the subtraction should correctly adjust every aspect of the geometry (collisions,
baked lighting, navmesh, ...); connect two separate rooms by making a hole into the wall; shoot through and navigate
through holes/alcoves created via destruction. First test: point at a wall with the crosshair, and enter a console
command like `vr_test_carve_sphere <radius>` that deforms the geometry being looked at.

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
  because the brush *is* the geometry. Holes are chunk-granular (stair-stepped edges), smoothed later by finer
  chunks and/or re-tessellating chunks at the boundary.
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
- **M3: navmesh -- designed, not implemented; it needs its own tested pass (2026-12-09).** Recast builds the mesh at
  the map's load from `vr_hull`'s convex brushes (the world's and the BSP brush models'), per monster size class,
  cached to disk. The chunk wall is a `func_qvr_brush` spawned *after* the load, so it is not in that mesh at all:
  monsters collide with it (the chunks are SOLID_BSP) but the mesh neither routes around it nor knows a hole in it.
  The dynamic tile-rebuild system (`vr_nav_props`) is the machinery to reuse -- an `Obstacle` is exactly a convex XY
  outline plus a height span, which a chunk fits, and `markObstacles` cuts it out of a tile's floor -- but it is
  hardwired to Box3D props: `startObstacleBatch` collects obstacles only from `navState.props` (`PropTrack`s), and
  there is no second source. So M3 is a real integration, with two decisions that want a pass of their own:
  - **Where to hook.** In `vr_brushes.cpp`'s create/remove (every runtime brush becomes an obstacle -- general and
    correct, but it touches the central brush path and changes behaviour for all brushes), or in `vr_deform.cpp`
    (only the chunk wall -- narrow, but misses chunks raised by other means). The former is the right shape; the
    latter is the smaller change.
  - **Granularity.** Per chunk (accurate: a carve removes that chunk's obstacle and the tile rebuilds open) means a
    default wall registers ~24 overlapping obstacles; the rebuild batches them per tile, so the cost is a few tile
    rebuilds per carve, which is the intended behaviour but wants measuring.
  The work is a brush-obstacle source (a keyed `Obstacle` list + add/remove that mark tiles dirty) threaded through
  `startObstacleBatch`, plus the hook above. It is contained (~a couple of hundred lines across `vr_nav` and the
  hook) but lives in the monster-AI path and cannot be checked here without a game, so it is designed rather than
  guessed at. `docs/vr-port/NAVMESH.md` §14 is the props-as-obstacles write-up it extends.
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
- **M5: shapes -- the commands are in (2026-12-09); smooth tessellation is the remaining, bigger piece.** The carve
  is now a shape abstraction (`Carve`: a spine + radius, `ShapeKind`), and three commands share it:
  `vr_test_carve_sphere [radius]`, `vr_test_carve_capsule [radius] [length]`, `vr_test_carve_cylinder [radius]
  [length]` -- the capsule/cylinder lie along the view, centred where the crosshair meets geometry. A long capsule
  *is* the beam/sweep (carving a tunnel), and repeated carves already work (each is just more removal). What is *not*
  done is the smooth-sphere tessellation: cutting the chunks at the shape's boundary so the hole is a smooth sphere
  rather than chunk-granular. That is real CSG (a chunk minus a sphere is non-convex, so it must be decomposed into
  convex pieces, and the sphere approximated by a polyhedron) -- its own project, not a tweak. Until then the hole
  stays chunk-granular; finer chunks (`vr_test_chunkwall ... <chunk>`) make it finer.

Path 2 (carving arbitrary existing static walls) remains the later ambition beyond M5.

## 3. M1 implementation (`Quake/vr/vr_deform.cpp/.hpp`)

- **`vr_test_chunkwall [distance=160] [width=192] [height=128] [thickness=24] [chunk=32] [texture=current]`** --
  a wall of fine chunks raised ahead of the player, facing them, standing on the floor where there is one (a down
  trace, as `vr_brush_here` does). The grid is built axis-aligned in a local frame, then turned by a proper
  rotation (det +1: local X -> side, local Y -> forward, local Z -> up) and translated to the spot. Defaults:
  6x4 = 24 chunks of 32.
- **`vr_test_carve_sphere [radius=48]` / `vr_test_carve_capsule [radius=48] [length=128]` / `vr_test_carve_cylinder
  [radius=48] [length=128]`** -- all three trace along the view (`worldtrace::serverLine`, so it meets chunk brush
  models as well as the world) to where the crosshair meets geometry, and carve there: a sphere centred on the hit,
  a capsule/cylinder lying along the view and centred on it. Every chunk the shape reaches is removed (collected
  first, then removed: `forEach` must not be edited under). With nothing hit, it carves out in front (eye + forward
  * 512).
- All need a local game (`sv.active && sv.worldmodel`), take the server VM current (`progs::ServerVm`), and aim from
  the player edict (`player->v.angles`, eye = origin + view_ofs).
- The chunk tests are on the chunks' axis-aligned bounds: the sphere is exact (closest point of the box to the
  centre), the capsule/cylinder test the spine segment against the bounds grown by the radius (conservative at the
  corners, fine at chunk sizes) and clip the cylinder to the segment's length so its ends are flat. A turned chunk
  goes a touch wide at its corners; the smooth-sphere tessellation that would cut the chunks at the shape is M5's
  remaining piece.

### Known M1 limitations (accepted for now)

- Chunk-granular (stair-stepped) hole edges.
- The room behind the hole may be vis-culled: seeing through the hole may show void until M4.
- Aim uses `player->v.angles`; in VR the headset view may differ -- if the carve misaligns with the crosshair,
  switch to `r_refdef.viewangles`.
- The brush-reserve slot count bounds how many chunks a map can hold at once; `create` reports refusals.