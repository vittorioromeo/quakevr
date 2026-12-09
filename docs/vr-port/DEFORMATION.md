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
- **M2: relight the cavity.** The removed chunks' light goes with them; what remains should be lit as if the hole
  were there. In-game patch bake for the affected brushes (`vr_brushlight.cpp` formulas); not the whole-map
  `vr_relight.cpp` light process, which is too heavy per carve.
- **M3: navmesh rebuild.** Recast builds from `vr_hull`'s convex brushes; after a carve, the affected region's
  navmesh should be rebuilt (or the chunk brushes fed to Recast directly) so monsters path through the hole.
- **M4: vis / room connection.** A hole through a wall should connect the two rooms: visibility (PVS marking) and
  the room/portal machinery have to see through it, so you can shoot *and navigate* into the next room.
- **M5: arbitrary shapes, repeated carves, continuous carving.** Cylinders, capsules, sweeps; many carves; carving
  as a beam rather than a discrete command. The smooth-sphere tessellation refinement of chunk holes lives here
  (finer chunks, and/or re-tessellating the remaining chunks' faces along the sphere boundary).

Path 2 (carving arbitrary existing static walls) remains the later ambition beyond M5.

## 3. M1 implementation (`Quake/vr/vr_deform.cpp/.hpp`)

- **`vr_test_chunkwall [distance=160] [width=192] [height=128] [thickness=24] [chunk=32] [texture=current]`** --
  a wall of fine chunks raised ahead of the player, facing them, standing on the floor where there is one (a down
  trace, as `vr_brush_here` does). The grid is built axis-aligned in a local frame, then turned by a proper
  rotation (det +1: local X -> side, local Y -> forward, local Z -> up) and translated to the spot. Defaults:
  6x4 = 24 chunks of 32.
- **`vr_test_carve_sphere [radius=48]`** -- traces along the view (`worldtrace::serverLine`, so it meets chunk brush
  models as well as the world) to where the crosshair meets geometry, and carves the sphere there. Every chunk whose
  bounds the sphere reaches is removed (collected first, then removed: `forEach` must not be edited under). With
  nothing hit, it carves out in front (eye + forward * 512).
- Both commands need a local game (`sv.active && sv.worldmodel`), take the server VM current (`progs::ServerVm`),
  and aim from the player edict (`player->v.angles`, eye = origin + view_ofs).
- The chunk test is on the chunks' axis-aligned bounds (closest point of the box to the sphere centre), so a turned
  chunk goes a touch wide at its corners -- fine at M1's chunk sizes; the exact sphere test is M5's.

### Known M1 limitations (accepted for now)

- Chunk-granular (stair-stepped) hole edges.
- The room behind the hole may be vis-culled: seeing through the hole may show void until M4.
- Aim uses `player->v.angles`; in VR the headset view may differ -- if the carve misaligns with the crosshair,
  switch to `r_refdef.viewangles`.
- The brush-reserve slot count bounds how many chunks a map can hold at once; `create` reports refusals.