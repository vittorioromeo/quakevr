# Deformation research — destructible environments in Doom and Quake III

Research into two open-source implementations of *fully destructible environments that
affect existing geometry*, and what they mean for our deformation work
([DEFORMATION.md](../DEFORMATION.md)). Requested 2026-12-09.

Sources cloned (shallow) to `scratch/research/` — outside the repo, not committed:
- `tuin-doom/` — https://github.com/tuin-boop/Tuin-Doom-Enhanced
- `q3-wrecked/` — https://github.com/breakvanilla/quake-iii-arena-wrecked

## TL;DR

The two projects use fundamentally different techniques, and they sit at opposite ends of
the cost/fidelity spectrum:

- **Tuin-Doom-Enhanced (Doom): a voxel density field.** The map is converted to a signed
  density grid; a blast writes into the field; *marching tetrahedra* rebuilds a triangle
  mesh from it; collision is exact capsule-vs-triangle against that mesh. This is **true
  geometry destruction** — passable, any shape, with debris and support/collapse. But it
  replaces the whole world representation, its collision/rays are brute-force (no
  acceleration structure), and in this repo it ships as a **standalone experimental
  harness** (`SolidVolumeLab`), not wired into the shipped engine.
- **quake-iii-arena-wrecked (Quake III): a collision depth-field overlay.** The BSP brushes
  are **never modified**. Each crater is a plane-aligned depth grid recorded beside the map;
  collision traces / point-content tests consult that grid for the brushes the crater
  touches (treating the crater as empty); the renderer **discards** wall fragments inside
  the crater and draws a crater-bowl mesh from the same grid. Cheap, bounded, good-looking
  — but **walls are never blown through** (surface only), it works on **planar surfaces**,
  and it **disables PVS and areaportals the moment any hole exists**.

**What this means for us:**

1. **Neither replaces Path 1.** Our CSG chunk walls are the *best* of the three for
   passable destruction: real geometry keeps collision and rendering automatically
   consistent, and Q3-Wrecked cannot make a passable hole at all. No reason to reconsider
   Path 1's core.
2. **Q3's depth-field overlay is a compelling cheap *complement*** — surface deformation
   (craters, chips, scorch) on *arbitrary existing walls* with no chunk authoring. A
   candidate "Path 2-surface". Planar holes actually fit Quake 1 well (its world is planar
   BSP brushes).
3. **Both projects hit the visibility wall.** Destroying existing geometry breaks
   precomputed visibility. Q3's blunt fallback (disable PVS when holes exist) confirms
   **M4 (runtime visibility) is a prerequisite, not a nicety** — for any destruction beyond
   the chunk walls we already author.
4. **Tuin's support/collapse + debris mechanics are transferable enhancements** for Path 1
   (blast a wall's footing → the wall above crumbles).
5. **Do not voxelise.** A far bigger change with brute-force performance limits; our CSG
   chunks already give passable, flexible destruction. Tuin's own code is labelled a *lab*.

---

## System A — Tuin-Doom-Enhanced: voxel density field

### What it is

A Windows build of **Duct-Tape DOOM** (a Vulkan Doom renderer) plus bundled mods. Its
destruction story has two parts: shipped "surface-coloured destruction" (impact shading,
fracture bloom, cooling crust), and — the part relevant here — a **standalone voxel
destruction harness** in the repo root under `namespace lab` (CMake project `SolidVolumeLab`,
with its own `viewer`, `tests`, and `map_source_tests`/`map_world_tests`/`volume-tests`
contract suites). The harness is the reference implementation of the technique; the repo
does not make its wiring into the shipped engine fully explicit.

Files: `volume.{h,cpp}` (the voxel volume), `map_source.{h,cpp}` (reads the original map),
`map_world.{h,cpp}` (tiles + cuts + collapse), `scene.cpp`, `viewer.cpp`.

### How the destruction works

**Density field (`Volume`).** A 3D grid (`nx,ny,nz`, default `spacing = 4` units) of two
float fields: `base` (the original solid, all `1`) and `density` (current state). Sign
carries the geometry: `density < 0` is air/carved, `>= 0` is solid. `field(p)` trilinear-
interpolates (a tetrahedral sample) for smooth surfaces.

**Blast (`Volume::blast(center, radius)`).** For every voxel within reach, it writes
`density = min(density, length(p - center) - fractured)`, where `fractured` is the radius
with a sinusoidal wobble (`radius * (1 + 0.055·sin(...)·cos(...))`) so craters come out
lumpy, not perfectly spherical. This is a **signed-distance write** — the blast carves by
lowering the field below zero inside the sphere. Changed voxels mark their chunks dirty and
`rebuild()` runs.

**Rebuild (`Volume::rebuild`) — marching tetrahedra.** Each voxel cell is split into 6
tets by one consistent tetrahedralisation; each tet is classified air/solid at its 4
corners and a surface is emitted where the field crosses zero (edge intersections
interpolated: `p[a] + (p[b]-p[a])·(v[a]/(v[a]-v[b]))`). The result is a triangle mesh per
`Chunk` (16³ voxels), flagged `damage` where `density < base - ε`. This is the "voxel mesh
resident on the GPU".

**Collision (`Volume::fits`).** Exact **capsule-vs-triangle** distance against the *same
mesh used for drawing* (`capsuleDistance`), plus a density sample to catch a capsule wholly
inside solid material. `move()` steps and slides axis-by-axis. So collision is consistent
with rendering by construction (both read the rebuilt mesh).

**Rays (`Volume::ray`).** Brute-force Möller–Trumbore against every chunk triangle —
**no acceleration structure**. Fine for a small lab map; O(triangles) per trace.

**Tiling, cuts, collapse (`MapWorld`, `MapSource`).** The world is a 3D map of `WorldTile`s
(`TileKey = array<int,3>`), each holding a `Volume`, generated lazily ("no full-map 3D
allocation"). `MapSource` reads the original **Doom sector topology** (`MapRegion { sector,
floor, ceiling, breakFloor, breakCeiling, movingFloor, movingCeiling, edges }`) and samples
it into density — Doom's world is sectors/linedefs, not BSP brushes, so this is the
map→field conversion. A `MapCut { center, radius, sector, plane, anchor, capOrigin,
capNormal, capDepth, maxDepth, stretch }` carries **caps** so a blast that crosses a sector
boundary is closed off correctly. `crumble()` produces falling debris; `supportStamp()`
tracks whether geometry above has lost its support; `removeSmallFragments()` flood-fills and
deletes floating solid islands (≤ N voxels, not touching the boundary).

### Pros

- **True geometry destruction**: passable holes, arbitrary shapes, not just planar walls.
- **Collision/rendering consistency by construction** (both read the rebuilt mesh).
- **Rich mechanics for free**: debris (`crumble`), support/collapse (`supportStamp`),
  floating-fragment cleanup, lumpy craters, per-sector damage rules (`damageAllowed`).
- **Lazy tiling** avoids a whole-map allocation; moving sectors (lifts) handled.

### Cons / limitations

- **Full world replacement.** You voxelise the map; the original representation is gone.
  Big architectural change, and Doom's sector world ≠ Quake's brush world (the conversion
  is Doom-specific).
- **Brute-force performance.** Rays and collision are O(triangles) with no BVH; mesh
  rebuild on every blast. The harness is a *lab* — not proven at full-game scale.
- **Memory + rebuild cost.** `density` is `nx·ny·nz` floats (capped 512³ / 16M samples,
  `spacing` 0.25–32); every blast re-tesses the dirty chunks.
- **Resolution bound.** Detail is limited by voxel `spacing` (4 units default).
- **It's an experiment.** Shipped as `SolidVolumeLab` with its own tests/viewer; the repo
  is not explicit that the shipped engine uses it.

---

## System B — quake-iii-arena-wrecked: collision depth-field overlay

### What it is

A mod for **ioquake3** (Quake III Arena's engine — same BSP lineage as Quake 1). Rockets
blast craters into walls; bullets/shotgun chip; plasma melts pits; the railgun bores. Rubble
in the wall's own material piles on the floor. Shipped as `patches/` against ioquake3, one
patch per engine part: `01-collision-holes` (the core), `02-server`, `03-game` (weapons),
`04-cgame` (effects/rubble), `05-client-crater-meshes`, `06-renderer`.

### How the destruction works

**The key idea** (from `cm_holes.c`'s header): *"Each hole is a grid of points on one wall
plane, each carved to its own depth behind it, with the depth interpolated in between. Only
brushes recorded for the hole are carved, and for them traces, position tests and point
contents treat the crater as empty."* **The BSP is never touched.**

**A hole record (`worldHole_t`).** A plane-aligned frame (`origin`, `normal`, `axis`, `up`)
plus a `64×64` grid (`WORLD_HOLE_GRID`, `WORLD_HOLE_CELL = 8` units) of `byte depth[]`
(biased by `WORLD_HOLE_BIAS = 64`) and `byte flags[]`, a `material` (shader of the struck
surface), `maxDepth`, and a `serial` that bumps on every carve. Walls are carved "level"
(horizontal axis, up = world Z); floors/ceilings/slopes "straight down or up" (normal
`(0,0,±1)`). The grid is lined up with a **world lattice** so holes in the same wall match
up and can merge (`CM_FindHole`).

**Carving (`CM_CarveHole`).** Writes a lumpy bowl into the depth grid: a wobbling outline,
depth falling off outside the rim (`HOLE_EDGE_SLOPE`), `want = bottom·sqrt(1 - dist²/edge²)`
inside. Crucially the depth is **capped**: `limit = MIN(maxDepth, CM_HoleThinnest -
HOLE_WALL_LEFT)`, where `CM_HoleThinnest` measures the thinnest wall behind the point and
`HOLE_WALL_LEFT = 4`. **So a wall always keeps ≥ 4 units — it is never blown through.**
`maxDepth = radius · kind` (`HOLE_CRATER_DEPTH 0.75` blast, `HOLE_PIT_DEPTH 0.6` melt,
`HOLE_CHIP_DEPTH 3` bullet, `HOLE_BORE_DEPTH 4` rail). Hits in an existing crater grow it
wider/deeper (`HOLE_CRATER_GROWTH 0.6`); bullets chip a little at a time and add up.

**Which brushes are affected (`CM_CollectHoleBrushes`).** `CM_BoxLeafnums` finds the BSP
leaves the crater's bounds touch; for each leaf brush, `CM_BrushTouchesHole` samples points
in the carved cells and tests `CM_PointInBrush`. Those brushes get a bit in
`cbrush_t::holeBits[]` (`MAX_WORLD_HOLES = 128` → 4 ints per brush; `MAX_HOLE_BRUSHES = 128`
per hole). Fixed arrays, no dynamic allocation.

**Collision hooks.** Only brushes with `holeBits` pay for holes:
- `CM_PointContents` — a point inside a carved region of a holed brush doesn't take the
  brush's contents (it's empty there).
- `CM_TraceThroughBrush` → `CM_TraceThroughBrushHoles` — walks the trace through the crater
  in `HOLE_TRACE_STEP = 2`-unit steps, then 10 bisection iterations to the exact exit
  fraction; `CM_HoleExitNormal` picks the exit normal by moving one grid axis at a time.
- `CM_TestBoxInBrush` — a box starting inside a carved region ignores the brush.

**Rendering (two pieces, sharing the one depth field):**
- `06-renderer`: a shader `CutWorldHoles()` **discards** wall fragments inside the crater —
  it reads the same depth mask (`u_HoleMask`, packed 64×64 tiles), interpolates over the
  same two-triangles-per-cell, and `if (depth > 2 && h > -depth) discard`. Collision and
  pixels agree because they read the *same* grid.
- `05-client-crater-meshes`: `CL_BuildHoleMesh` draws the **crater bowl** — one poly per
  half-cell the crater reaches into, vertices placed at the carved depth, normals "tilted by
  how fast it gets deeper", with a `carveTime`-driven **glow that cools** (`HOLE_GLOW_TIME`,
  hot rock → dark crust).

**Debris / rubble (`04-cgame`).** `CG_LaunchRock` / `CG_LaunchDebris` spawn rock particles
that tumble and **lie on the floor as rubble**, biggest lasting longest, sinking away after
`cg_rubbleTime` (default 25 s). A rocket blast is "a rolling ball of fire … a shock ring …
rubble lying nearby thrown about … dark smoke".

**Weapons (`03-game`).** `G_WorldHole(trace, radius, kind)` fires on a world hit: rocket →
`g_destruction` (default 40) `HOLE_KIND_BLAST`; plasma → r16 `MELT`; bullet → r5 `CHIP`;
shotgun pellet → r9 `CHIP`; railgun → r6 `DRILL`. Sent to the server as an `addhole`
console command (hundredths, to survive the QVM). Server: `addhole` / `clearholes` /
`holetrace` (`02-server`). Holes live in the shared `qcommon` clip model, so server and
client agree; `g_destruction 0` turns holes off, `cg_destruction 0` turns effects off.

**Visibility fallback (`02-server`, `cm_test.c`).** A cratered space "is solid to the
precomputed vis and has no cluster", so: `CM_ClusterPVS` returns an all-ones `allVisible`
vector **once any hole exists**; `CM_AreasConnected` returns true (areaportals know nothing
about holes); entity visibility (`SV_AddEntitiesVisibleFromPoint`) sends entities with no
cluster (e.g. a rocket at the bottom of a crater) whenever there are holes. **In short: the
first hole disables PVS and areaportal culling for the whole map.**

### Pros

- **No CSG, no re-tessellation, no geometry change.** The BSP stays intact; destruction is
  an overlay. Cheap and bounded: fixed `64×64` byte grid per hole, fixed `128` holes,
  fixed `128` brushes/hole, a 4-int bitmask per brush.
- **Collision and rendering share one depth field** → always consistent (the shader and the
  traces read the same grid).
- **Beautiful, low-cost presentation**: crater bowl mesh, cooling glow, rubble, per-weapon
  carving profiles, natural damage accumulation (chips add up, craters grow).
- **Planar holes fit Quake 1 well** — a Quake 1 world is planar BSP brushes, so the
  "one wall plane per hole" model maps cleanly (a sloped/angled wall is its own plane).
- **Weapon variety for free** (blast/chip/melt/drill), server-authoritative, net-cheap
  (one `addhole` command).

### Cons / limitations

- **Walls are never blown through** (≥ 4 units always left). Surface deformation only —
  *not* passable holes. Complementary to Path 1, not a replacement.
- **Planar surfaces.** One fixed normal per hole; curved/complex geometry needs many planar
  holes. (Mild for Quake 1's planar BSP; a real limit for curved meshes.)
- **Destroys visibility.** PVS + areaportals are disabled the instant any hole exists — a
  blunt, whole-map performance/quality hit. (Directly relevant to our M4.)
- **Coarse detail.** 8-unit grid cells, interpolated; fine detail is lost.
- **Fixed caps.** 128 holes / map, 128 brushes / hole; slot recycling fills the oldest
  too-narrow hole (`CM_HoleSlot`).
- **No structural simulation.** No support/collapse; rubble is cosmetic and sinks.

---

## Side by side

| | Tuin-Doom (voxel) | Q3-Wrecked (depth-field overlay) | **Our Path 1 (CSG chunks)** |
|---|---|---|---|
| World representation | **Replaced** by density grid | **Unchanged** BSP + overlay | New chunk brushes + CSG |
| Passable holes | **Yes** | **No** (≥4 units left) | **Yes** |
| Shapes | Any | Planar walls/floors only | Any (CSG) |
| Collision/render consistency | By construction (shared mesh) | By construction (shared depth field) | **Automatic** (real geometry) |
| Destruction cost | Re-tessellate dirty chunks; brute-force rays/collision | Tiny (write a grid, set bits) | CSG per carve; bounded by brush cap |
| Performance risk | High (O(triangles), no BVH, lab-scale) | Low (fixed arrays) | Medium (brush cap 512/1024) |
| Visibility | Must re-cull changed meshes | **Disabled when holes exist** | Chunks aren't in base PVS → needs M4 |
| Debris / collapse | Yes (`crumble`, `supportStamp`) | Rubble particles (cosmetic) | Explosion debris (partial) |
| Authoring burden | Voxelise the map | None (works on existing walls) | **High** (author fine chunk walls) |
| Maturity (here) | Standalone experiment (`SolidVolumeLab`) | Shipped mod, polished | Ours, M1–M5 + M3 done |

---

## Mapping to Quake VR (Ironwail / Quake 1)

**From Q3-Wrecked (most transferable):** the depth-field-overlay concept maps onto Quake 1's
BSP + clip-trace + PVS architecture. Concretely, a "Path 2-surface" layer would be:
- a hole record (plane-aligned depth grid) per blast, attached to the world model;
- mark the world brushes/leaves it touches (a bitmask, as `holeBits`);
- consult the grid in our collision path — the Quake 1 analogues of Q3's `CM_*` hooks are
  `SV_ClipBox` / `SV_ClipTranslation` / `Mod_PointContents` (exact hook points to verify
  against our `vr_hull.cpp` / collision code, which differ from Q3's `cm_*`);
- renderer: discard wall fragments inside the crater and draw a crater bowl from the same
  grid (Ironwail GL work, analogous to Q3's `CutWorldHoles` + `CL_BuildHoleMesh`).

Quake 1's **planar** BSP is a good fit for the planar-hole model. The **visibility** problem
is the same one M4 already addresses; Q3's "disable PVS when destroyed" is a usable
*stopgap* until M4 lands.

**From Tuin-Doom (selective):** the **support/collapse** (`supportStamp`, `crumble`) and
**floating-fragment cleanup** (`removeSmallFragments`) ideas transfer to Path 1 — when a
chunk is destroyed, check whether geometry above lost support and crumble it, and sweep
stray fragments. Q3's **rubble** particles are a cheap cosmetic upgrade to our explosion
debris. The **voxel world itself does not transfer**: it would replace Ironwail's brush
world, its collision/rays are brute-force (no BVH), and Quake 1's BSP→voxel conversion is a
big, unproven change. Tuin's own code is labelled a *lab*.

---

## Should we reconsider our approach?

**No — not Path 1's core.** The comparison validates it: CSG chunk walls give *passable*
destruction with collision/render consistency automatic, which neither research project
achieves as cleanly (Q3 can't make passable holes; Tuin can but only by replacing the whole
world). The research suggests **additions and a priority shift**, not a replacement:

- **A. Keep Path 1 as-is.** Validated; do nothing new.
- **B. Add a Q3-style surface-deformation layer** ("Path 2-surface"): craters/chips on
  *arbitrary existing walls*, non-passable, no authoring. Bounded effort (collision hooks +
  renderer discard/bowl + a visibility stopgap). Complements chunk walls.
- **C. Elevate M4 (runtime visibility) to a prerequisite.** Both projects confirm that
  destroying existing geometry breaks precomputed PVS; Q3's "disable PVS when holes exist"
  is the blunt fallback. M4 is load-bearing for B and for any destruction beyond authored
  chunk walls. (Adopt Q3's stopgap first if M4 is still further out.)
- **D. Borrow support/collapse + debris** (Tuin-style cascades, Q3-style rubble) as Path 1
  enhancements — blast a footing, the wall above crumbles.
- **E. Do not voxelise.** Bigger change, brute-force performance, unproven at scale.

A sensible endgame is a **hybrid**: Path 1 chunk walls (passable, authored) + B's
depth-field surface scarring on all existing walls + C's M4 runtime visibility (principled
culling) + D's support/debris (convincing cascades). None of B/C/D starts without your go.

---

*Research only — no engine code changed. Sources are third-party GPL/mod code read for
technique; nothing copied into the engine. Clones live in `scratch/research/` (parked, not
committed).*