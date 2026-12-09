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

Path 2 (carving arbitrary existing static walls) remains the later ambition beyond M5.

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
- The room behind the hole may be vis-culled: seeing through the hole may show void until M4.
- Aim uses `player->v.angles`; in VR the headset view may differ -- if the carve misaligns with the crosshair,
  switch to `r_refdef.viewangles`.
- The brush-reserve slot count (`vr_brush_max`) bounds how many brushes a map holds at once -- a fine cut on a fine
  wall can spend it; `create` reports refusals.