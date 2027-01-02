# World deformation: the destructible world

How explosions, weapons, drills and the test commands carve the map's own walls while the game runs, and why
it is built like this. For anyone who works on the carved world. "Path 3" below is the current system; Path 1 (walls of
fine chunks) still works and lends it its CSG; Path 2 was removed. The dated history, with every measurement, is in
[archive/DEFORMATION_LOG.md](archive/DEFORMATION_LOG.md) and, by work item ("geomodcap2", "carvefast6"...), in
[ROUND28.md](archive/ROUND28.md).

For weapon damage, material fractures, piercing shots, persistent piles and delayed effects, see
[Combat damage to the world](DESTRUCTION_COMBAT.md). It covers the host rules, local settings, implementation and tests.

The request (2026-12-09): "subtract" any three-dimensional shape from the existing brush geometry at run time, cleanly,
adjusting every aspect of the geometry (collisions, baked lighting, navmesh...); connect two rooms by making a hole in
the wall; shoot and walk through it.

**The switch: `vr_geomod`**, saved, default 1 (Normal): Advanced Settings > World > Destructible World (Experimental).
The rows below it are greyed while it is off.

- **0 is 1.1's game.** An explosion carves nothing (`blastcarve::blast` returns Off first), the map's brushes are not
  classified at its start, no `QVR_SVC_GEOMOD` is sent, and the carve commands (`vr_test_carve_*`) refuse and say so.
  Everything downstream of a carve is driven by the boxes (`geomod::boxCount`, `version`), so with none it takes its
  first early-out.
- **2 is Unrestricted**: no reinforced cores, and doors that need a key and secret doors can be blown off too.
- A saved game's craters are restored either way: its pieces are runtime brushes in the save, and skipping the boxes
  would leave them buried in uncarved walls. Turning the switch off mid-game keeps the craters already made.
- In multiplayer the server's value decides. A client's own only starts the classification early.

`geomodflag_test.sh` proves off; the geomod tests set `vr_geomod 1`.

## 1. What the engine gives us, and the crux (2026-12-09)

The facts that decided the approach:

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

Two paths were considered: Two paths were considered first:

- **Path 1: walls of fine chunks.** Destructible geometry is made of fine `func_qvr_brush` chunks, and a carve cuts the
  chunks a shape reaches. Collision, drawing and light follow the brush's existence, because the brush *is* the
  geometry.
- **Path 2: holes in the static BSP.** See "World holes" below.

**Path 3** joined them: the map's own brushes round a carve are made into runtime brushes first and then cut as chunks.

## 2. Milestones (2026-12-09)

All done; the log has the notes. What each became:

| | Now |
|---|---|
| M1 carve, collision, a visible hole; M5 shapes and the smooth cut | Sections 3 and 4 |
| M2 light | The brushes within `vr_brush_bake_reach` of a change are baked again. The world's own lightmap round a carve is relit in small pool jobs, nearest the crater first (`vr_worldrelight.cpp`; ROUND28 "geomodrelight", "geomodrelight2") |
| M3 navmesh | Every runtime brush is a navmesh obstacle (`nav::addBrushObstacle`, `NavState.brushObs`), with the props' machinery (NAVMESH.md 14). A carve of the map itself rebuilds the tiles it reaches (NAVMESH.md 26) |
| M4 seeing into the next room | The PVS opened through the carve (`vr_geomod_vis.cpp`, Path 3 below) |

## World holes (Path 2)

**Removed on 2026-12-10** (the author: "please remove all related code, but save it under a branch for the future"). The
code is on the branch **`parked/worldholes`**. A recorded sphere made the wall inside it transparent to drawing and to
physical traces, with no crater interior or rim, and the whole map was drawn while any hole existed. Its cvars
(`vr_worldholes*`, `vr_deform_explosion_radius`) are retired: an old config's lines are dropped quietly.

## 3. Implementation (`Quake/vr/vr_deform.cpp/.hpp`)

- **`vr_test_chunkwall [distance=160] [width=192] [height=128] [thickness=24] [chunk=32] [texture=current]`** --
  a wall of fine chunks raised ahead of the player, facing them, standing on the floor where there is one (a down
  trace, as `vr_brush_here` does). The grid is built axis-aligned in a local frame, then turned by a proper
  rotation (det +1: local X -> side, local Y -> forward, local Z -> up) and translated to the spot. Defaults:
  6x4 = 24 chunks of 32.
- **`vr_test_carve_sphere [radius=48] [length] [detail=2]` / `vr_test_carve_capsule [radius=48] [length=128] [detail=2]`
  / `vr_test_carve_cylinder [radius=48] [length=128] [detail=2]`** -- all three trace along the view
  (`worldtrace::serverLine`, so it meets chunk brush models as well as the world) to where the crosshair
  (`crosshair::target`) meets geometry, and carve there: a sphere centred on the hit, a capsule/cylinder lying along the
  view and centred on it (the sphere ignores `length`). With nothing hit, it carves out in front (eye + forward * 512).
- All need a local game (`sv.active && sv.worldmodel`), and take the server VM current
  (`progs::ServerVm`).
- Every chunk the shape *might* reach (the coarse `reaches` filter on the chunks' axis-aligned bounds: the sphere is
  exact, the capsule/cylinder the spine segment against the bounds grown by the radius, conservative at the corners)
  is **cut**, not removed: it is replaced by the convex pieces of "chunk \ shape" (§4), or removed when the shape
  contains it whole. The chunks are collected first, then cut (`forEach` must not be edited under).
- Explosions cut the chunks as they cut the world ("Path 3 stage C").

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
- **The decomposition is sequential and disjoint** (`decomposeChunk`): walking the shape's facets, the one that what
  remains reaches furthest past first (`nextCut`), the part of it *outside* the facet is entirely outside the shape -- a
  piece -- and the part *inside* goes on to the next facet; what is left inside every facet is the hole (dropped). A facet
  that what remains lies within cuts nothing. In the facets' own order there were twice the pieces. The pieces are convex, do not overlap, and
  their union is exactly "chunk \ shape", so collision, drawing and light follow as for any brush. A chunk the shape
  contains whole yields no pieces (it is removed); one it misses whole is re-formed by its pieces.
- **The 16-plane bound.** A chip can add a seventeenth plane to a many-sided pillar. `fitFaces` bisects only
  the overflowing piece, favouring an axis that reduces the face count. Both halves must have volume and stay inside
  the source. If the bounded split fails, an existing chunk stays intact and a world promotion is refused as a unit.
  The brush budget (`vr_brush_budget_mb`) still limits the number of pieces in the map.

### Known limitations of the chunk walls

- The hole is faceted, not perfectly smooth: its surface is the shape's polyhedron (20*detail^2 facets by default).
  More `detail` is smoother and costs brushes.
- The room behind the hole may be vis-culled if the surrounding static world separates the rooms.

## Path 3: the carved world

The author: "Red Faction-style destruction of EXISTING map geometry ... in a proper way, backed by tests".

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
   - Rendering: the boxes' buffer (binding 11) with a hashed grid of 256-unit cells; the world shader discards the world
     model's OWN fragments inside a box (`QVR_CF_WORLD_STATIC`, set from `retro.w == 2` on `cl_entities[0]`; brush
     models and runtime brushes are never discarded). Sky surfaces are not discarded (sky brushes are not promoted).
   - Collision: a world trace whose box reaches a promoted box runs the Q2 brush sweep over the world's brushes with
     each promoted brush replaced by its remainder outside all boxes (`hull::setCarved`, `carvedTrace`): SV_Move
     (`SV_ClipMoveToEntityQVR`, the narrowed `bspbox` too), zero-length moves (SV_TestEntityPosition, SV_CheckStuck),
     worldtrace::serverLine (through SV_Move), and `SV_PointContents` (`carvedContents`, then world pieces holding the
     point are solid).
5. **The map's outside is bedrock** (below): promoted and drawn, never cut, so the void is never shown.
6. **Saves** keep the pieces (runtime brushes) and the boxes (`// qvrgeo` lines); the load re-derives the hull override.

Command: `vr_test_carve_world [shape=cylinder] [radius=44] [length=64] [detail=2]` (Debug > World and Physics > Carve
the World Ahead; `vr_geomod_dump` for the report). Self-test `vr_geomod_test <phase>`, `Misc/quakevr/geomod_test.sh`.

**Measured (e1m1, geomod_test.sh):** a 48-radius cylinder through a 176-unit wall: 15 world brushes promoted into 15
pieces in 9 ms, 9 cut into 52 in 2 ms; the overlapping second carve: 12 met, 8 new pieces, 26 cut into 61 (2 ms); an
outside wall: 2 promoted unbreakable, 0 cut. A 16-unit wall: 7 promoted (5 ms), 3 cut into 20 (0.6 ms).

**Aim, bedrock, gaps, the uncut look** (geomodB, from the author's first play):

- **Aim.** `vr_test_carve_world` (and the other `vr_test_carve_*`) centre on `crosshair::target` (vr_crosshair.cpp): a
  headset's main hand's crosshair ray (else the off hand's, else the head's gaze) to the world it meets; flat screen,
  `flatplay::crosshairRay` / `flatsight::crosshairHit` (the middle of the screen). A cylinder lies along that ray (pitch
  included) from 8 before the point. The drawn crosshair uses the same ray (`handRay`).
- **Bedrock.** The map's brushes are classified at its load, on the pool: those reaching the map's bounds that touch no
  open space, and what a flood reaches from them, are bedrock (the void's leaves). Every wall a room faces is breakable
  (its faces' open area is found down the world's tree: ROUND28 "geomodsquares"). Past the map's box a region is all
  bedrock slabs, so digging never comes out in the void (ROUND28 "geomodvoid"). Inside a box bedrock is promoted
  (`bedrockGroup`) and drawn but never cut; its faces take a rock texture (below) and are baked darker. A carve into an
  outer wall ends on that surface. Sky brushes are still never promoted. A wall's inside that the void reaches is
  bedrock too (a thick wall split into leaves can stop a tunnel half way).
- **The gaps' cause:** the world pieces are runtime brush entities, and SV_WriteEntitiesToClient sends an entity only
  when a leaf it touches is in the player's PVS. A piece behind the wall (its leaves the next room's) or wholly inside
  the compiled world's solid (no leaf at all) was never sent, so the crater's back was missing while the world's faces
  there were discarded: the far rooms showed through (e1m1 survey wall 7: 70 of 157 pieces on the client). Now
  `VR_GeomodSendPastPVS` sends every world piece (the model name gives the brush: `brushes::ofModel`, no search).
  `carve` is all-or-none on the brush budget.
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

**The bedrock's rock; seeing through a carve** (geomodC; the author: "force the 'bedrock' to use a specific rocky
darkened texture"; "If I stand inside carved geometry, some objects get culled (e.g. doors, lifts, ladders) even though
I can see them."):

- **Bedrock texture** (vr_geomod_rock.cpp): every face of a bedrock piece takes one texture, laid with Quake's default
  axes (a texel a unit: no stretch on a cut). Built-in `qvrbedrock`: 128x128 made at load (no id asset) -- craggy
  blocks (Worley cells warped by noise, each its own tone, lighter in the middle), dark cracks between them, thin
  ridged-noise fractures, fBm grain; a dark grey-brown put in the palette's greys and browns (rows 0, 1, 7, 10: no hue
  speckle, no fullbright), mipmapped, with the world's height-made normal map. `vr_geomod_bedrock_texture` (tunable,
  empty) names a map texture to use instead when the map has it. `vr_brush_bedrock_shade` still darkens its bake: 0.6
  now (was 0.4; the texture is dark itself, and at 0.4 a tunnel's end baked black).
- **The cause of the culling:** SV_AddToFatPVS skips solid leaves, and a crater lies in the compiled world's solid: an
  eye there got an empty fat PVS, so no entity was sent (doors, lifts, monsters, items, ladders) except the world pieces
  (sent past the PVS).
- **Visibility through the carve** (vr_geomod_vis.cpp): the boxes that meet make an opening; its open leaves are the
  non-solid leaves its boxes touch (grown by 2), each leaf's PVS and their union kept (made again when the boxes change,
  at the next view: e1m1 2 openings, 17 leaves, 0.015 ms). A view inside an opening's box (within 8) takes the union; a
  view whose PVS has one of an opening's leaves adds the leaves it lacks and their PVS (room A sees room B through a
  hole, and what B sees). Hooks: `SV_FatPVS` (the entities sent, r_showbboxes), `PF_newcheckclient` (monsters see the
  player through a hole), `R_ChooseVis` (the world's faces, static entities; the solid view leaf's all-visible fallback
  kept only outside every box), `VR_GeomodSendPastPVS` (an entity with no leaf in a crater the view sees is sent). A
  carve keeps the map's PVS (e1m1: room A's leaf sees 281 of 1148 leaves with the hole, 151 before; without the PVS it
  was all). Cost a view: ~0.1 us added to SV_FatPVS or R_ChooseVis (a row of 144 bytes copied and or'ed per touched
  opening).
- **Tests** (geomod_test.sh): `outside` checks every bedrock face the rock, world-aligned, and the texture uploaded;
  `vis` checks from the crater's middle (compiled leaf solid) both rooms and not the whole map, room A sees room B's
  leaf (B was not in A's PVS) on the server and in the client's view, far leaves stay culled, the nearest map door room
  A sees is sent from the crater, a leafless entity in the crater is sent to A; `placecrater` + `visclient`: the
  player's eye in the crater, the door on the client and in the rendered view's PVS.

**Known gaps:**
- The PVS through the carve is one level deep: an opening seen only through another opening is not added. A big web of
  meeting boxes makes one opening whose union approaches the PVS of all its rooms.
- The bake leaves a deep tunnel's end very dark (e1m1's outer wall: the bedrock's mean 14 of 255): the rock shows in
  light (a flashlight, a muzzle flash) or with a lower shade.
- The sweep near a box ignores vr_hull_holes' hole blockers.
- Lighting: the pieces are baked as runtime brushes (vr_brushlight.cpp). The bake's occlusion and contents read the
  carved world (else every crater luxel sat in the compiled world's solid: black), and each luxel of a face inside a
  crater gets its fill from the world's light at the openings it sees (`craterFill`: 26 ways, the lit surface where
  the map's solid ends within 256 units, by each way's cosine to the face, plus half the openings' mean light thrown
  back by the crater's own faces; made at every other luxel each way; taken where the lights' own light is less,
  never added to it). A luxel under a
  neighbouring piece takes its lit neighbours' light (`spreadFace`). archive/ROUND28.md "carvelight".
  A face on the map's own surface copies that surface's luxels and light directions, each at its own place, also past the
  piece's edges; the map lights' cached world depth holds the pieces (archive/ROUND28.md "darksquare").
- A round hole flush with a floor cannot hold a standing box: the walk-through test's hole dips 16 under the floor.

## Path 3 stage C: explosions carve the world

Every explosion that goes through T_RadiusDamage (rockets, grenades, exploding boxes, monsters' blasts) carves a
crater in the map's own walls, floors and ceilings and in Path 1's chunk walls (`vr_blastcarve.cpp`, hooked in
`combat.cpp`).

- **Where:** the nearest surface within 0.8 r of the blast (along the projectile's flight, then the six axes). It must
  be the world or a runtime brush. Lifts, trains and other moving brush models are never carved (unlocked doors come off
  or break instead: `vr_geomod_doors`, `vr_geomoddoors.cpp`), and neither is anything within 8 units of a sky brush
  (`geomod::skyIn`).
- **Size:** r = damage / 3 x `vr_geomod_explosion_scale`. Under the `vr_geomod_blast_radius_min` tunable (16) it carves
  nothing; it is clamped to `_max` (72). A rocket (120) gives 40, a grenade 40, `big` at scale 2 gives 72 (walkable).
  Then (vr_blastkinds.hpp) times the blast's kind's strength (`vr_blastkind_<kind>`, from the inflictor's
  classname and owner; AD's `ad_T_RadiusDamage` carves too) and the wall's material's multiplier (`vr_blastmat_<m>`,
  from the hit face's texture name: `geomod::textureAt`, `materialPatterns`). The surface search uses the kind's
  radius; the material then sizes the crater (metal 0.5x can drop a small blast under the minimum: nothing).
- **Rough edge:** the shape is a convex polytope, not a sphere. Its facets are a Fibonacci sphere (12 + r/4, max 24;
  a rocket's has 16), turned by a seeded rotation. It is squashed 0.8 along the surface normal, with each facet's
  distance jittered (-0.22..+0.12 r, and one in five pushed in by 0.2 r more), all scaled by `vr_geomod_roughness`.
  The seed is the hit point (quarter units), the normal and the radius, so the same blast always makes the same crater
  (`geomodx det`: the same brush hash on two fresh maps).
- **Spread over frames:** blasts queue in order up to the remaining map box budget, and each crater takes several server
  frames ("Perf notes" below). The carve keeps Path 3's all-or-none rule: a cut that does not fit changes nothing.
- **Brush budget:** a blast is refused ("full", nothing done) when fewer than `vr_geomod_blast_reserve` (160) slots are
  free, when the map's boxes (`geomod::maxBoxes`, 4096) are used, or when the queue is full. The world pieces near the
  crater are merged before and after the cut. Two pieces merge when their union is convex (each one's kept planes hold
  the other's corners and the volumes add up) and every plane they share has the same texture and alignment. A rocket
  crater was 39 brushes and is now 23.
- **The wall's inside** (`vr_geomod_insides`): a crater's own faces show the inside by the wall's material: torn steel,
  splintered timber, broken stone or brick, concrete (`quakevr/data/geomod_insides.txt`; ROUND28 "geomodinsides").
- **Rubble** (`vr_rubble.cpp`, client side) uses `progs/vr_rubble.mdl#<texture>`, built in memory with six shapes
  for the material and a skin sampled from the surface. Each opening emits at most 32 pieces based on radius,
  `vr_geomod_rubble_amount` and the texture's debris multiplier. Chips bounce (0.3) and slide on point traces.
  Small chips live for `vr_geomod_rubble_life` (5 s, ±20%) and fade for 1 s. Larger ones can stay until the pool
  (`vr_geomod_rubble_max`, 96 by default) needs their slots. The server separately tracks the handful of pieces
  that can be picked up and thrown. See [Combat damage to the world](DESTRUCTION_COMBAT.md).
- **Settings:** Advanced Settings > World: Explosions Carve Walls (`vr_geomod_explosions`), Crater Size
  (`vr_geomod_explosion_scale`), Crater Roughness, Crater Rubble, Rubble Amount, Show Wall Insides, Doors Can Be Blown
  Off, and the page Explosion Strength (a row for each kind of blast). All are saved cvars.
- **Visibility:** geomodC's openings are rebuilt from `geomod::version()`, which every promote bumps, so explosion
  craters open the PVS like the test's.
- **Test:** `Misc/quakevr/geomodx_test.sh` (11 phases: find, det, plan, real rockets and grenades, walkable big
  crater, off-switch, budget after 30 plus overlapping blasts with a 64-ray gap check, rubble cap, rubble gone).
- Blasts in open air with no surface within 0.8 r carve nothing.

### Cutting wood with the chainsaw

With `vr_geomod` enabled, hold the running chain against a wooden world surface. The saw shares the drill's
hold time for wood (0.4 seconds by default), bore radius (18 units), depth and rate limits. In flatscreen the
running saw lines up with the crosshair. Only the blade can enter the wall, once the server confirms wood.
The server checks the first surface from the grip and then filters each brush in the cut by its main texture.
This keeps a neighboring brick wall intact even when the sphere overlaps it. Multiplayer sends the resulting
pieces because replaying an unrestricted bore would also cut the brick. See `Misc/quakevr/breach_test.sh`
for the wood/brick seam and the steel wall comparison with the drill.

### Measuring the cost of breach decals

Use `vr_profile 1` and `vr_profile_gpu 1` to separate three costs. The CPU finds exposed edges in
`breach rim outline` and rasterizes them in `breach rim bake` within the world decal update. The GPU shades
them during `world+brush`. After the cut settles, toggle `vr_decal_carve` from the same camera to measure
the rendering cost without changing the geometry. Run `vr_decal_count verify_rims` after a frame with visible
rims to compare the live tile data and indices against a full rebuild. Leave this check out of timed runs.

The rim field uses stable strip slots. New strips compete against the previous winning distances. Removing
an edge invalidates the hash chains it touched. Replaying all remaining contributors to those chains in
decal order preserves ties and restores previously hidden edges. Scores occupy 1 KiB per 16×16 tile in
32-tile pages. Free tiles are reused. The GPU grid reserves separate regions for ordinary marks and tiles
under one descriptor. The reverse slot table ends immediately before the tile hash. Only changed tile
blocks are written unless growth, another view reading the old version, or fragmentation requires a full
write. The verifier checks decoded winners against a fresh bake and reads back the GPU data reachable
from the grid. It forces a GPU synchronization, so leave it off during profiling.

### What a hole's rim costs (2027-01-02)

- **Outlines wait in a queue** (`rimFrame`), oldest first, with a fixed share a frame (`rimWork`, `rimStrips`): counted, not timed, so the
  same on every machine. A common hole's outline is laid in the frame it opens. A large one's, or a burst's, goes on in the next frames, and
  the strips that were there stay until the new ones come.
- **Less work**: edges are compared with those facing them only (`RimWays`), strips whose edge did not change are kept, solid tests read a
  small copy of the map's BSP (`SolidNear`), and most parts are rejected before their trace.
- **The bake** skips whole tiles and rows out of a strip's reach, and does four texels at once.
- **The reach**: a new vertex buffer of the same map no longer makes every mark look for its faces again.

Worst frame in ms, before and after: optimized build, `vr_profile`, one run each, other programs running on the machine.

| Part | Shambler's hole, e1m3 | One rocket, vrstart | 24 rockets, vrstart |
|---|---|---|---|
| `breach rim outline` | 1.52, 0.21 | 0.33, 0.19 | 1.36, 0.51 |
| `breach rim bake` | 0.45, 0.18 | 0.10, 0.04 | 0.93, 0.43 |
| `decal reach faces` | 0.04, 0.02 | 0.19, under 0.02 | 3.04, 0.09 |
| `decal reach` | - | - | 0.80, 0.08 |

The shambler's hole is not the same one in every run, so its column is a rough guide.

`permanent decals bake` (0.4 to 0.7 ms) is mostly the Vulkan developer checker (`vk_check.c`), which release builds leave out. With
`-vknocheck` it is 0.04 to 0.08 ms: pass that in timed runs.

### Destruction benchmarks

Windows x64 development release without LTO, fixed frames, 960×540 flatscreen. The baseline already
included chainsaw cutting and incremental append-only rim baking. Use seed 4 on `vrdestruct` with
protection, rubble and aftermath off, a 512 decal limit and radius-24 bores. For each pose below use
`setpos`, wait 9 frames, `vr_decal_carve_test pit 0.9`, wait 4, `vr_drill_test pit hole`, wait 35,
`vr_drill_test pit end`, wait 15, then `vr_profile_dump`. Each row lists x, y, z, pitch and yaw. Roll is zero.

```
-68 -515 24 0 270
0 -515 24 0 270
68 -515 24 0 270
-148 392 24 0 90
-80 392 24 0 90
673 262 24 0 180
300 406 24 0 0
300 330 24 0 0
257 -496 24 0 0
-200 70 24 90 0
-100 -200 24 90 0
70 -321 24 90 0
180 -20 24 90 0
-180 -40 24 90 0
580 130 24 90 0
```

All runs ended with 283 pieces, 15 boxes, 264 strips, 815 live tiles and geometry hash `bdaf6143`.
The median of three run maxima for `decals on the world` fell from 1.077 to 0.440 ms. The nested rim
bake fell from 0.974 to 0.280 ms by the same measure. The table gives local measurements at each change.
The last upload tuning also avoids a temporary copy during growth.

| Change and scope | Before | After |
| --- | ---: | ---: |
| 1. Dirty rim tiles, peak world decal CPU time in two runs | 1.043–1.077 ms | 0.437–0.587 ms |
| 2. Collision setup, median of 18 vrstart reconstructions | 136.7 µs | 6.85 µs |
| 2. Piece tree construction, same sample | 31.55 µs | 0.30 µs |
| 3. Grid bytes staged across 47 updates | 17,604,444 | 5,939,960 initially, 5,871,516 after tuning |
| 4. Ordered solid selection on vrstart, median of 21 queries | 17.83 µs | 1.64 µs |
| 5. Usable surface record on x64 | 96 B | 64 B |
| 5. Corner walk per brush, median of three run medians | 17.19 ns | 14.06 ns |
| 6. Box buffer allocations over 15 cuts | 15 | 1 |
| 6. Box packing and submission, median | 21.4 µs | 15.9 µs |

For collision and solid selection, use three rounds of the rocket, grenade and triple cases in
`vr_geomodx_test perf` on vrstart and e1m1. Selection times are warm, 16 repetitions per query.
The grid is built during background classification for maps with at least 4096 solids. It took about
1.5 ms to build and held about 2 MiB on vrstart in the prototype. Broad queries over 64 cells and
unavailable indexes retain the scan. Collision builds dense lists on the worker, then publishes direct
per-ID lookups after readers finish. The worker borrows unchanged polygons until publication. Its elapsed
times do not directly measure the main thread stall.

The corner test walked each of 353 brush uploads 128 times, checking the same ordered vertex sums.
Single brushes cache one byte per corner where possible. Group models use the original edge path.
All 15 box payload checksums agreed. These local measurements do not predict total frame rate.

For an end-to-end comparison, the baseline and final builds ran two 18-case explosion suites each,
in baseline/final/final/baseline order, with other tests stopped. The six map and weapon combinations
produced the same geometry hashes across all 72 cases. The median of each case's worst carve frame
was 0.805 ms before and 0.750 ms after. The e1m1 rocket median rose from 0.175 to 0.185 ms. Timings
varied between runs. An earlier final-build run recorded 4.99 ms in lighting bake on vrstart. This did
not repeat in the isolated runs, whose highest carve frames were 4.39 ms before and 1.63 ms after.

After the cuts, a separate 1920×1080 sample at `setpos 15 -399 24 0 270 0` averaged 0.36 ms of GPU time for
`world+brush` with carve decals on and 0.34 ms with them off. These measurements cover one desktop view.
Stereo rendering, frequent eviction and sustained firefights can have different costs.

### Perf notes: how a crater is kept off the frame

The first version cost up to 250 ms in one frame. The passes that followed (geomodperf to geomodperf4, geomodquest,
geomodcap2, carvefast to carvefast6) are in the log and in ROUND28; `archive/CARVE_PERF_REVIEW.md` reviews the pipeline
stage by stage. What they left:

- **A crater's steps** (`vr_blastcarve.cpp`, `Step`; one crater at a time, the next blasts queued): Stage (the met world
  brushes listed, their pieces and the collision's next carve started on the job pool), Promote (the pieces made as
  hidden brushes within `vr_geomod_blast_ms` a frame, then all shown together with the box), Merge, Cut (solved on the
  pool together with the merge of its pieces, then swapped in as one commit), Rubble.
- **Hidden pieces** are not sent, drawn, collided or saved until they are shown; otherwise they would fight the world's
  faces for the frames before the box comes.
- **Gather, solve, apply**: the brushes are copied on the main thread, the CSG runs on the pool, and the result is
  applied in one frame. A brush changed since the gather (`brushes::editSerial()`) has the work done again on the main
  thread (`Stats::redone`).
- **The same pieces every time**: the order and the ids do not depend on threads, so a replay and a test can compare
  hashes.
- **Groups**: the pieces in one 512-unit cell are one model and one entity (`*qvrgroup/<n>`). As single entities they
  were the steady cost of a destroyed map.
- **Slots**: the brush reserve grows on demand (`vr_brush_slots_start`, `vr_brush_slots_start_carving`) up to
  `vr_brush_budget_mb` (0: 256 MB on a PC, 96 on the Quest).
- **Light** is baked and laid out on the pool (`vr_brush_bake_workers`, `vr_brush_bake_ms`, `vr_brush_upload_ms`).
- **Box3D**: the level's mesh is in chunks of 512 units (`levelChunk` in `vr_box3d_internal.hpp`), and a carve remakes
  only those it meets.
- **Android**: a slot is written through an unsynchronized `glMapBufferRange` or its successor (ROUND28 "geomodquest",
  "geomodquest3"): a `glBufferSubData` into buffers in use copied the whole buffer on Adreno.
- **Saves**: a save first finishes every crater under way or queued (`VR_GeomodBeforeSave`), so no save holds half of
  one. Test: `geomodsave_test.sh`.

**Measuring.** `vr_carveperf.hpp` times each step in the frame it ran in. `vr_geomod_perf [frames]` (Debug > World and
Physics > Carved World: Cost a Frame) prints recent frames; `vr_geomodx_test perf rocket|grenade|triple` with
`geomodperf_test.sh` fires at fixed walls on vrstart (the worst map: many surfaces and brushes) and e1m1;
`vr_geomodx_test soak <n> <seconds>` with `geomodsoak_test.sh` (REALTIME=1 FLAT=1: as the author plays) measures a run
of blasts. `vr_debug_box3d 2` explains slow Box3D steps.

### Repeated cuts and settled rubble (2026-12-30)

- `brushes::findWithBounds` reads the installed brush's double-precision winding extrema before translation or
  rounding. The cell index keeps its padded floats. Temporary pieces still compute their own bounds.
  `vr_geomodx_test perfcheck` compares the installed bounds with freshly clipped faces after timing.
- Visibility keeps the connected components of unchanged boxes. Each appended box looks for neighbours in
  `cells::boxIndex()` after the first 64, then applies the same one-unit test in the original operand order.
  A changed prefix or shorter list rebuilds the components. `vr_cells_test hull` checks joining and splitting.
- A settled chunk's first successful support probe on the static BSP lets it skip further traces until its
  support segment meets a changed cell. The half-second clock still advances. Moving brushes, ambiguous hits
  and remote traces without an entity keep polling.

Windows Release, drawn mock, 256-pixel eyes, fixed frames, four runs per build in ABBA order twice against
`420c9a3` with the same local edits. Median main-thread carve time over the full window, in milliseconds.

| Case | Total before / after | Per-frame p99 before / after | Brushes | Brush hash on both |
|---|---:|---:|---:|---|
| e1m1, 40 drill spheres | 157.81 / 111.91 | 1.430 / 1.170 | 573 | `1e4a0387665664d7` |
| e1m1, ten rockets | 37.60 / 38.11 | 0.903 / 0.963 | 153 | `5dc7e7acf28c31e4` |
| vrstart, three rockets | 67.20 / 65.40 | 1.577 / 1.445 | 162 | `f06fffcf3fee4fc6` |

Use the test baseline with `vr_mock_fast 1` and `vr_fixed_frames 1`. Load each map fresh, wait 30 frames on e1m1
or 45 on vrstart, enable god and notarget, and give impulse 9. Run `vr_geomod_perf reset`, then
`vr_geomodx_test perf sweep 40` and `vr_geomodx_test sweep 0 40 6` (or just `vr_geomodx_test perf ten` or
`vr_geomodx_test perf triple`). Finish with `vr_geomodx_test perfcheck case 100` and `vr_geomod_perf sum case`.
Use the latter for timing because the sweep exceeds the 256-frame history.

The sweep's merge time fell from 42.75 to 11.27 ms and cut time from 39.76 to 24.76 ms. The rocket cases spent
most of their time baking and showed no consistent total improvement. Separate in-engine comparisons with the old
code measured a warm visibility rebuild on 702 boxes at 0.942 / 0.188 ms (0.119 ms for one append), with identical
groups, leaves and visibility rows. A batch of 81 due rubble probes cost 55 / 22 microseconds with 60 cached.
This isolates the probes and excludes change notification overhead. No headset timing was measured.

Separate save runs matched every `// qvrb` and `// qvrgeo` line byte for byte on all three workloads. In the
rubble comparison, carving a sphere under a settled piece invalidated three cached supports. Two pieces woke on
the same ticks as with the old polling loop. A longer 80-sphere sweep produced 1,124 brushes on both builds
with hash `c1adc9ef3195a58d`.

### Rocket lighting and baking (2026-12-31)

The main-thread bake timer includes world relighting and ambient probe scheduling. During a burst, a new
surface change often interrupts a probe round before its first job. Keep the whole set marked across such
interruptions and sort only when the first job can run. Capture the view when expansion finishes and compute
each float distance once, retaining the cell ID tie-break. Clear the marks when the round finishes or resets.

On the workers, stop clipping a luxel after a pass that moved no point. Reuse an open sample only when the
placement loop actually tested that position. A closed face centre or a final untested move still needs the
caller's solid test. Light rays stop searching the brush index at the first blocker. A single-cell query can
skip the multi-cell duplicate check.

Windows Release without LTO, fixed frames and drawn mock as above. Run the ten rockets on e1m1 followed by
the triple on a fresh vrstart in each process. Six runs per build, alternating in three ABBA blocks, against
the lighting code at `49ca1129d3`. Medians in milliseconds from `vr_geomod_perf sum` over the full window.
The bake column is part of the main-thread total. Worker columns sum concurrent job times separately.

| Case | Main bake before / after | Main total before / after | Carve p99 per frame | Worker bake | Worker relight |
|---|---:|---:|---:|---:|---:|
| e1m1, ten rockets | 32.03 / 13.38 | 37.51 / 18.99 | 0.958 / 0.425 | 54.43 / 52.68 | 132.16 / 99.65 |
| vrstart, three rockets | 52.26 / 13.48 | 64.35 / 26.06 | 1.435 / 1.079 | 154.06 / 130.69 | 383.85 / 307.87 |

The median time to the last hole was 326 / 308 ms on e1m1 and 157 / 160 ms on vrstart. The improvement
is in CPU time. The smaller e1m1 worker bake difference overlaps run-to-run variation.

For a separate output check, wait another 200 frames after each window, confirm the probes are idle with
`vr_brush_bake_world_info`, then use `vr_model_light_grid_info` and `vr_brush_rebake check`. The brush
counts and geometry hashes matched the table above. A full rebake changed zero pieces on either build.

| Case | Brush light and directions | Relit world samples | Model light grid |
|---|---|---|---|
| e1m1 | `10d02664` | `1f662ca803c71f60` | `eb1f081c1a05c9d6` |
| vrstart | `c88b7a00` | `1402db9377dcba4b` | `84d8ba2ff95e1d6d` |

The e1m1 `blastat 0` view after 480 frames and another 30 at `view 0` matched byte for byte in one
before/after pair, both normally and with `r_lightmap 1`. Repeating the baseline alone varied up to three
channel values in a small area, so use the settled hashes for repeatable comparisons. The existing
`vr_brush_light check` comparison against the surrounding world still reports 80 visibly different points
on vrstart and zero on e1m1, the same on both builds.

### Rocket impact to the first frame with the cut (2026-12-31)

The local server creates hidden pieces after the frame's regular brush upload. Post their light layouts
as soon as the batch is made, so the next upload can use them. If a job is still running, the normal
upload path picks up the remaining work. Both the upload and brush creation budgets stay in effect.

Gather the cut and its neighbours at the same brush revision, then run the cut and merge in sequence
on the pool. The commit still checks for intervening edits. After the cut, publish group draw commands
in the same frame if every affected slot is current. Pending uploads still use the regular path. Once
rubble has been thrown, start the next queued promotion in that tick. Saves still flush in order.

The step before the cut publishes its group draw commands too (2027-01-02, `finishPromotion`): the world's faces in a new
box are discarded from that frame on, and the pieces that replace them were drawn by their group's old commands, or by none in
a new group, so a square of the wall was see-through for a frame at every blast. To find such frames: film with the camera
still, every drawn frame saved, and look for parts of the picture that change and are back within four frames.

Compared with the destruction code at `65931841ff`, Windows Release without LTO, drawn mock, 256-pixel
eyes, fixed frames, six runs per build in three ABBA blocks. Use the rocket lighting procedure above with
`perf rocket` on a fresh e1m1 first, then `ten` and `triple`. Each shot starts at the blast's enqueue time.
The standard `perfcheck` timer ends at cut commit. For this comparison a temporary timer on both builds
continued to `VR_HostFrameEnd` after the cut and after the dirty brush groups had their commands written.
That took one extra frame for all 84 baseline cuts and zero for all 84 optimized cuts. This measures the
local render submission path. Headset presentation, network latency and rocket flight time are excluded.

Medians in milliseconds. The burst mean includes queueing for each wall. Frame counts include the impact
tick and the extra draw frame when needed. The last column measures CPU work within individual carve frames.

| Workload | First hole before / after | Mean per impact | Last hole | Frames to last hole | Carve p99 |
|---|---:|---:|---:|---:|---:|
| e1m1, one rocket | 29.39 / 16.34 | 29.39 / 16.34 | 29.39 / 16.34 | 12 / 7 | 0.400 / 0.370 |
| e1m1, ten rockets | 44.49 / 25.74 | 209.08 / 131.14 | 365.51 / 240.08 | 106 / 63 | 0.548 / 0.472 |
| vrstart, three rockets | 54.17 / 32.76 | 115.49 / 74.09 | 181.68 / 121.21 | 38 / 24 | 1.058 / 0.998 |

All timed runs produced the same geometry per case. The single rocket made ten brushes with hash
`5c0cb4b8c208fbb1`. Both bursts matched the earlier counts and hashes. Separate saves matched every
`// qvrb` and `// qvrgeo` line byte for byte for all three cases and the 40-sphere drill sweep.
The three rocket cases also matched on brush lighting and directions, world samples and model light grids.
Rebaking all 325 brushes changed zero lights.

Separate frame captures of `vr_geomodx_test blastat 0` from `view 0` on e1m1 showed the crater five
frames earlier. The first 480-frame screenshot pair differed near the impact. With the server, particle
and map seeds fixed at 7, TAA off and 900 frames to settle, both the normal and lightmap views matched
byte for byte in two runs per build.

### Two-frame path for small impacts (2026-12-31)

The server can now promote and merge small blasts on the impact tick. The cut and settle worker then
runs while the frame renders. On the following tick the server can take a completed layout, upload
the hidden slots and publish the cut. The ordinary readiness checks still gate each commit. Rubble
follows on the next tick. A busy pool, large job or exhausted budget can still add frames.

The extra work shares a deadline of 1 ms or the smaller of `vr_geomod_blast_ms` and
`vr_brush_upload_ms`, less carve time already recorded this host frame. Below 0.3 ms of headroom,
on a dedicated server, during a save flush and for drill bores the ordinary staging rules apply.
We only poll small batches (up to 16 items) and yield for at most the smaller of 0.3 ms,
`vr_brush_sync_ms` and the remaining time per job. The cut solver always gets the rest of the tick.
This is a soft scheduling budget. An upload or atomic commit already started may finish past it.

Same Release mock and submission timer as above, six runs per build in three ABBA blocks against
`4fedbfb2d7`. Medians in milliseconds, counting the impact tick as frame one.

| Workload | First hole before / after | Mean per impact | Last hole | Frames to last hole | Carve p99 |
|---|---:|---:|---:|---:|---:|
| e1m1, one rocket | 15.06 / 5.18 | 15.06 / 5.18 | 15.06 / 5.18 | 7 / 2 | 0.367 / 0.896 |
| e1m1, ten rockets | 23.94 / 14.14 | 123.24 / 76.21 | 229.92 / 155.15 | 63.5 / 36 | 0.453 / 0.989 |
| vrstart, three rockets | 31.06 / 29.92 | 71.71 / 70.54 | 117.46 / 115.96 | 24 / 23 | 1.031 / 1.085 |

Four of six single impacts took two frames, one took three and one took four. The extra polling
raised median total single-hit carve time from 1.03 to 1.61 ms and median worst whole-frame CPU
from 2.57 to 3.16 ms. Burst outliers varied. The highest whole-frame CPU reading across the six
ten-rocket runs rose from 17.22 to 25.77 ms. Carve work peaked at 1.00 ms in those optimized runs.

Two additional ABBA blocks recorded individual frames with `vr_geomod_perf 400` after each case.
Each build ran 12 fresh single hits and eight of each burst. Nine optimized singles took two frames
and three took three. Whole-frame CPU p99 across all carve frames was 6.07 / 6.11 ms. Six of 2,805
baseline and three of 2,535 optimized frames exceeded 11.1 ms. The latter three recorded only
0.04–0.06 ms of carve work in lighting. The slowest optimized frame with a promotion, merge or cut
took 7.07 ms. These measurements cover the local PC mock and exclude headset presentation.

The two-frame result depends on the wall. In three additional runs per build using the
`geomodperf_test.sh` cases without the submission timer, a single e1m1 rocket went from seven
server ticks to two every time. A single vrstart rocket still took seven ticks on both builds.

All timed rocket geometry hashes matched. Saved brush and carve records matched byte for byte in all
three cases and the 40-sphere drill sweep. The model grid, world light and brush light hashes
matched and a full rebake changed zero of 325 brushes. A separate lightmap capture of
`blastat 0` showed the crater at screenshot 7 instead of 11. Faster promotion initially caused
the scorch to disappear when a temporary piece was replaced. Explosion marks overlapping the
original wall now stay on it through the swap. With seeds fixed as above, normal and lightmap
screenshots matched byte for byte, including the lightmap view after a reload. The mid-save test
checks the saved scorch, keeps the first three saves at full speed and uses a 0.2 ms preparation
budget for frames 3–6 to keep a carve pending.

### Preparing complex rocket impacts on the worker pool (2026-12-31)

The first wall on vrstart touches 43 world brushes. Previously the server took the promotion,
merge, cut and lighting results on separate ticks. Now the promotion job can also build the
models and seed lighting in parallel with the existing merge, cut, settle and island solvers.
The server still gathers and commits each stage in order. It only uses the prepared solution
when the ordered inputs match, including face geometry and materials, brush IDs, bounds,
cut candidates and the island snapshot. Each swap keeps its edit-serial check. A changed
light configuration or an invalidated map drops the prepared work. The server still owns
collision, visibility, network records, saves and rubble. There is no temporary visual hole.

This applies with the previous path's budget and local renderer, for 5–64 source brushes,
up to 1,024 nearby surfaces and at most 64 promoted pieces. Existing brushes nearby can
prevent the speculative solve. Larger jobs use the staged path. The promotion job is polled
without a spin wait when preparing a preview. Ready uploads and commits share the same soft
deadline. The pool timer counts the continuation within promotion, so zero separate merge,
cut or layout jobs need not mean zero work.

Release mock against `32699131e8`, ten paired runs in five ABBA blocks, plus twelve fresh
vrstart singles per build in a separate ABBA block. Default budgets, fixed frames, 256-pixel
mock eyes, `vr_mock_fast 1`. The timer starts at enqueue and ends at the first host frame end
with the hole committed and no pending group commands. The impact tick counts as one.
This excludes rocket flight, networking and headset presentation. Values are medians, in ms
except for ticks. The last column is the median of each run's worst carve time.

| Workload | First hole before / after | Last hole | Ticks to last hole | Peak carve |
|---|---:|---:|---:|---:|
| vrstart, one rocket (22 pairs) | 33.25 / 10.41 | 33.25 / 10.41 | 7 / 2 | 1.00 / 0.85 |
| vrstart, three rockets | 29.56 / 9.46 | 118.30 / 94.05 | 22.5 / 18 | 1.20 / 1.34 |
| e1m1, one rocket | 4.61 / 5.05 | 4.61 / 5.05 | 2 / 2 | 0.85 / 0.83 |
| e1m1, ten rockets | 11.14 / 10.04 | 154.55 / 146.84 | 35 / 35 | 1.00 / 0.98 |

The standard vrstart rocket took two ticks 20 times, three once and five once. Previously
21 took seven and one took nine. Whole-frame CPU p99 across its carve frames was 6.66 / 6.78 ms,
peak 14.65 / 9.03 ms. Two of 1,722 baseline frames and none of 1,588 optimized frames exceeded
11.1 ms. The worst carve time across these singles dropped from 1.54 to 1.11 ms.

Across all four workloads, whole-frame CPU p99 in the retained frame histories was 7.14 / 6.82 ms.
The history holds 256 carve frames and dropped 22 / 15 early frames in the first triple pair.
The full logs include two long stalls in the first pair of runs. The baseline recorded 388 ms
after the single hole appeared (387 ms in screen), the new build 423 ms during the triple
(418 ms in screen, 3 ms in movement and server, worst carve 1.62 ms). Both remain in the
measurements where applicable. Neither stall repeated. The mock cannot rule out display spikes.

Three separate passes at 12 vrstart walls with `vr_geomodx_test blastat` made 11 holes on
both builds each time. Wall 1 produced no carve on either build. Taking the median time per
wall and then across walls gives 35.03 / 24.66 ms. The last two passes also recorded host
frame numbers from the blast through the final cut, inclusive. There were no extra frames
waiting for group commands. Five walls took two frames in both passes. Wall 5 split 13 source
brushes into 82 pieces before merging, exceeded the preparation limit and was slower overall.

| Wall | Final brushes | Median ms before / after | Frames before / after |
|---|---:|---:|---:|
| 0 | 26 | 33.99 / 11.04 | 7 / 2 |
| 2 | 87 | 41.17 / 38.06 | 8 / 7–8 |
| 3 | 25 | 30.48 / 10.85 | 6 / 2 |
| 4 | 69 | 41.09 / 24.83 | 8 / 4–5 |
| 5 | 39 | 36.91 / 42.52 | 7–10 / 10 |
| 6 | 69 | 35.03 / 24.66 | 7 / 4 |
| 7 | 79 | 45.16 / 28.89 | 10 / 5 |
| 8 | 174 | 76.08 / 71.34 | 13 / 12–13 |
| 9 | 20 | 29.01 / 8.60 | 6–7 / 2 |
| 10 | 14 | 30.37 / 8.73 | 6 / 2 |
| 11 | 22 | 20.79 / 9.21 | 5 / 2 |

All timed rocket hashes matched. The wall sweep also matched server hashes and saved brush
and carve records byte for byte. Separate runs without the timer matched these records for
all four timed workloads, the model light grid, world and brush light hashes and the face light
checks. Rebaking all 351 brushes changed none. Two settled fixed-camera vrstart captures
matched pixel for pixel with weather, particles and dynamic lights disabled. The save regression
compares a staged vrstart reference with the same rocket saved at impact and reloaded.
The three uninstrumented vrstart rocket runs went from seven ticks to two every time.

### Building only the brushes left by a rocket (2026-12-31)

The map now indexes usable BSP surfaces once during classification. Promotion, texture
selection and nearest-surface queries visit candidates in BSP order and use the same
double-precision tests as before. If the nearest hit is too far to prove that the local
search found the winner, the query repeats the full scan.

For an isolated single-player impact the worker runs promotion, merge, cut, island
removal and the final merge on brush data. It simulates the staged path's ID allocation
and picks the debris texture before cutting. Only the surviving brushes get models,
lighting and uploads. The renderer requests the same free slots the staged path would
have used, including gaps. Moving lightmaps within the atlas changed filtered pixels
even when all the baked texels matched. The ordinary allocator still handles unavailable
slots. Large merges probe independent pairs on the pool, cache failed comparisons in
operand order and invalidate them when either piece grows. The serial sweep still
chooses the merges.

The combined path requires the local renderer, a blast slice of at least 0.3 ms,
5–192 source brushes, at most 1,024 nearby surfaces and at most 192 promoted and
192 final pieces. Existing brushes in the surrounding region, extra outside pieces,
dark fixtures, a stale snapshot or insufficient room keep the staged path available.
Multiplayer still records the individual edits. Uploads share the existing deadline.
The server checks the map, edit serial, settings, IDs and uploads before publishing
the final brushes and carved hull. No early placeholder and no increase to the budget.

Windows Release mock against `1c27eb0ed7`, fixed frames, 256-pixel eyes, `vr_mock_fast 1`,
default budgets. As above, timing starts on impact and includes the first host frame
ending with a committed hole and no pending group commands. Flight and headset display
time are excluded. Both builds used the same temporary timer. The table gives medians
over six pairs in three ABBA blocks. Ticks count through the last hole. Peak carve is
the median of each run's worst frame of destruction work.

| Workload | First hole (ms) before / after | Last hole (ms) | Ticks | Peak carve (ms) |
|---|---:|---:|---:|---:|
| vrstart, one rocket | 16.81 / 10.32 | 16.81 / 10.32 | 3 / 2 | 1.04 / 0.48 |
| vrstart, three rockets | 11.51 / 9.99 | 105.02 / 56.48 | 17 / 8.5 | 1.49 / 1.47 |
| e1m1, one rocket | 5.89 / 5.66 | 5.89 / 5.66 | 2 / 2 | 0.87 / 0.87 |
| e1m1, ten rockets | 14.87 / 13.09 | 191.73 / 173.92 | 37.5 / 36 | 1.01 / 0.99 |

All six standard vrstart singles took two ticks. The three-rocket runs split between
five ticks (three runs), twelve (two) and thirteen (one). Across these four workloads,
whole-frame CPU p99 on frames with carve work was 8.54 / 7.66 ms and the peak was
31.03 / 15.31 ms. Nine of 2,353 frames versus three of 2,286 exceeded 11.1 ms.

Eight more pairs (four ABBA blocks) each tested 12 fresh vrstart walls with
`vr_geomodx_test find 12` and `blastat`, allowing 120 frames per wall. Wall 1 never
carved on either build. Across the 88 matched holes, median impact-to-hole time fell
from 22.30 to 11.42 ms. Median host frames, counted from the blast through the final
promotion or cut inclusive, fell from four to two. The number finishing within two
frames rose from 36 to 61. The median time in main-thread brush creation fell from
0.74 to 0.15 ms per case.

| Wall | Final brushes | Median ms before / after | Median frames before / after | New range |
|---|---:|---:|---:|---:|
| 0 | 26 | 13.59 / 10.05 | 2.5 / 2 | 2 |
| 2 | 87 | 43.62 / 10.67 | 8 / 2 | 2 |
| 3 | 25 | 12.48 / 10.71 | 2 / 2 | 2 |
| 4 | 69 | 28.99 / 12.75 | 5 / 2 | 2–3 |
| 5 | 39 | 45.12 / 15.56 | 9.5 / 3 | 3–4 |
| 6 | 69 | 22.30 / 11.76 | 4 / 2 | 2 |
| 7 | 79 | 29.02 / 15.73 | 5 / 3 | 2–3 |
| 8 | 174 | 71.82 / 23.65 | 13 / 4 | 3–5 |
| 9 | 20 | 9.80 / 8.68 | 2 / 2 | 2 |
| 10 | 14 | 10.76 / 8.99 | 2 / 2 | 2 |
| 11 | 22 | 9.24 / 8.61 | 2 / 2 | 2–3 |

Across wall frames with blast, promotion, merge or cut work, the worst main-thread
carve dropped from 3.43 to 1.17 ms and peak whole-frame CPU went from 9.63 to
9.61 ms. Including subsequent work such as baking and physics, carve p99 fell from
1.02 to 0.61 ms, but whole-frame CPU p99 rose from 7.64 to 8.51 ms. Frames over
11.1 ms went from 8/6,610 to 18/6,287. Sixteen of the latter were in one run.
The worst frame (49.64 ms) had 0.09 ms of measured carve work. In the last four
pairs the peaks were 14.15 / 13.35 ms. The mock cannot establish spike-free display.

Wall 8 still spent a median 8.80 ms in the combined worker job. Uploading and
publishing 174 brushes can take separate frames under the deadline. The median
worst carve frame there increased from 1.41 to 1.61 ms. In all eight new runs it
contained body and bake work after the hole opened.

All timed rocket hashes matched. The wall pairs also matched the ordered server
brush and box hashes and the saved brush and carve records byte for byte. Separate
Release runs without the timer matched these records on all four workloads, a
repeated impact, mid-carve saves and reloads, a map switch and changes to upload,
island and light settings. Model light grid, world light, brush light and face checks
agreed. Rebaking all 351 brushes changed none. Normal and lightmap screenshots from
a fixed vrstart camera matched pixel for pixel with weather, dynamic lights and
particles disabled. The save regression compares walls 5 and 8 at 0.2 ms and 1 ms
blast budgets (server hashes `ca808543` and `c368ab11` respectively).

The drill shares the surface queries and face measurements but uses staged edits.
In four uninstrumented pairs the 40-sphere e1m1 sweep took a median 1,563.5 / 999
frames to complete. Its 573 brushes, hash `1e4a0387665664d7` and saved brush and
carve records matched. Median total main-thread carve time was 140.25 / 142.51 ms.
One optimized sweep recorded a 26.82 ms wait in a 37.15 ms frame. The other three
peaked at 5.36 ms or less.

### Overlapping rocket flight, crater work and uploads

On a local single-player server, an unobstructed player rocket move gives
`blastcarve::serverFrame` a chance to prepare one crater. It traces up to five
ticks ahead, repeats the last move as a missile and estimates the stock 120
damage hit. This is optional work under the existing frame budget. It needs
an idle crater queue, a classified map, an empty brush shell, 12–192 source
brushes and at most 1,024 nearby surfaces. The usual direct path limits apply.

The worker can finish promotion, CSG, survivor models and initial lighting
during flight. Its static brush list is private. No brush IDs, renderer slots,
collision changes or saves depend on the prediction. At impact the server
independently traces the real blast and builds its plane list. It checks every
plane, crater dimensions, brush order and solidity, world and edit versions,
protection, material and lighting inputs. A mismatch drops the work and uses
the normal path. An unfinished worker is polled on live ticks. A map reset
joins it before releasing its inputs.

On a match, collision preparation runs alongside the hidden uploads and group
job. The first upload pass leaves an estimated 4 µs per surviving brush for
the atomic install. If time is short the uploads carry over and publication
can happen next tick. Collision and drawing still change together. Point-blank
hits, changed trajectories, occupied regions, tight budgets and multiplayer
can still take the ordinary path.

#### Flight timing on vrstart

Windows Release, Vulkan mock, fixed ticks and 256-pixel eyes, against
`3bcb196ffe`. Eight completed pairs alternated order using the same executable
path. Each pass reloaded vrstart for each of the same 12 `blastat` targets.
Wall 1 produced no crater in either build. The temporary timer ran from the
real impact queue entry to the end of the frame with the hole published and
draw commands ready. The impact frame counts as frame one. This measures
engine latency, excluding headset presentation.

| Wall | Final brushes | Median ms before / after | Frames before | Frames after |
|---|---:|---:|---:|---:|
| 2 | 87 | 13.38 / 11.97 | 2–3 | 1–2 |
| 4 | 69 | 13.81 / 10.43 | 2–3 | 2 |
| 5 | 39 | 16.85 / 9.09 | 3–4 | 1–2 |
| 6 | 69 | 12.45 / 8.75 | 2–3 | 1–2 |
| 7 | 79 | 15.71 / 10.94 | 2–4 | 2 |
| 8 | 174 | 26.63 / 12.79 | 4 | 2 |

Across all 11 hits per pass, 60/88 reached the draw check within two frames
before and 88/88 after (six in one frame). Median latency fell from 12.98 to
10.50 ms. On the six walls above, the median promotion job still took
5.51 / 5.43 ms. Moving it earlier accounts for most of the improvement.
All ordered server hashes and saved brush and carve records matched.

Including flight preparation, p99 main-thread carving on active frames fell
from 1.50 to 1.19 ms and p99 whole-frame CPU from 10.23 to 9.54 ms.
Peak carving rose from 1.65 to 1.71 ms. One active frame exceeded 11.1 ms
after the change (wall 3, 13.07 ms with 0.26 ms in carving), versus none
before. Across all measured frames including later baking and physics, CPU
p99 was 8.81 / 8.04 ms and 21/6,551 versus 11/6,498 exceeded 11.1 ms.
The worst later carve was 3.18 / 3.25 ms.

Four additional pairs matched brush counts and hashes for single shots and
bursts. Median time to the last hole fell from 52.19 to 33.06 ms for three
rockets on vrstart. On e1m1 it rose from 5.48 to 6.78 ms for a single rocket
and 145.85 to 148.27 ms for ten. The two-frame result applies to the isolated
vrstart wall sweep.

The uninstrumented builds matched brush, world and light-grid checks. Rebaking
351 brushes across the four workloads and another 174 on wall 8 changed none.
With grass off, wall 8's fixed-camera normal and lightmap images differed by
at most one channel level near the bottom of the frame. With grass on, an
explosion fragment crossed two additional 8-unit grass cells in the faster
run. The saved grass cuts differed there. With explosion debris disabled the
saved effects matched. Publishing collision earlier can change the subsequent
paths of moving objects even with identical final crater geometry.

One instrumented pass crashed loading the next map in `R_FillSurfaceLightmap`
after wall 5. The replacement pass and 32 further map loads on the clean build
passed, including switches while rockets were in flight. See the investigation
below. Separate mixed-map timing checks also showed intermittent spikes
under load, including 44.89 ms in relighting after three rockets. Both builds
passed the repeated mixed-map checks. The save regression passed all 43 checks
on rerun, including the empty world before impact and a changed crater during
flight. See `Misc/quakevr/geomodsave_test.sh`.

### Follow-up on the vrstart reload crash

The main thread faulted reading the first RGB sample on the seventh load,
before firing the next rocket. The dump's atlas entry 48337 maps to BSP face
48730. Its 3 × 4 samples at index 1570644 fit within the 1590864-sample map.

The most likely cause is a hardware memory or CPU fault on the test PC, not
game code. This is not proven, as the dump did not capture the face's memory.
The evidence:

- The address read was `0x41df2efe664`. The dump's heap pointers around it are
  at `0x51d...`, and none are near `0x41d...`. That is bit 40 alone, 1 to 0.
  The low 16 bits match the same sample's address in three other runs.
- The loader had already range-checked this pointer in `Mod_LoadFaces`. The bad
  value would have failed `first < 0` and become NULL, so it changed in the
  fraction of a second between that check and the atlas fill.
- Only the loader assigns this field for BSP faces. In 98 loads under a debugger
  with a write watch on it, no other write appeared. The 40 guarded reloads
  below kept the face array write-protected from load to the end of the atlas
  fill, except while packing, and caught none either.
- A navmesh thread crashed on the same PC on 2026-12-28 with bit 40 of a heap
  pointer lost, in unrelated code. That dump is no longer available.

Rebinding repairs this one pointer. It does not remove the cause, and the same
fault elsewhere would still crash. If "light sample address changed" shows two
addresses one bit apart, suspect the PC first. A memory test is still to be run.

The failure did not recur in 116 loads across the instrumented build, the
build before rocket prediction, destruction disabled, repeated wall 5 shots
and map switches during flight. In 52 of those loads, checks of the RGB and
direction offsets found no disagreement. No link to prediction was established.

`Mod_BindSurfaceLighting` checks the BSP offset and all styles before forming
either pointer. The atlas fill resolves each face against its owning model
again and reports any changed address. A local fault injection on face 48730
reached the old RGB read with an invalid source. Skipping that read alone
still left the direction pass reading the same address. Rebinding restored
both the RGB and direction atlases byte for byte (32 MiB total). The fix
passed 40 guarded reloads and 24 further reloads on the final release build.
All 12 wall cases retained their original geometry hashes and saved brush
and carve records. `vr_worldrelight_test find`
checks stale pointers, a truncated last style, an unlit face and a map without
direction samples on a private test face.

### A hole's physics body and its rubble (2027-01-02)

What follows a hole on the main thread, flat screen at 3440 x 1441 and 360 frames a second. The worst frame of the 60
after each blow or blast, in milliseconds of the main thread's own time, the timing build, `vr_profile`'s scopes:

| Scene | Part | Before | After |
|---|---|---:|---:|
| A shambler through e1m3's wall | `carve body` | 0.82 | 0.26 |
| | `opaque/alias` | 0.51 | 0.22 |
| A rocket on vrstart | `carve body` | 0.13 | 0.03 |
| | `opaque/alias` | 0.22 | 0.20 (0.10 without a hole) |
| A rocket on e1m1 | `carve body` | 0.04 | 0.02 |

- **The body.** A blow on e1m3's wall gives two cells' bodies about 130 new pieces in one tick. Each new piece's convex
  hull was worked out there, and Box3D cloned it again for the shape. Now the pool job that makes the piece's model
  makes its hull too (`vr_box3d_ahead.cpp` prepare), the next sync takes those ready, and the Box3D world keeps them
  (`b3World_KeepHull`): the shapes share them. A hull not ready in time is made in the sync as before, from the same
  planes, so the body is the same whoever makes it, and it is still swapped within one tick: the wall is never without
  a body or with an old one. The pieces a group keeps are found by their order; a map of every key cost more than the
  rest of the match.
- **The rubble's light.** The spike was the first frame of some twenty pieces thrown from one place: each traced up to
  eight lines to the light grid's probes and four to the map's lights, through the carved world. Pieces in the same
  16 units share both answers for a moment, and a frame works out two new ones of each at most
  (`vr_ambient.cpp` chipSeen, `vr_modellight.cpp` chipDirection). A piece over that borrows a neighbour's and asks
  again in the next frame; the step to its own answer fades as any other. Other models read their light as before.
- **Left as they were**, each under 0.03 ms a frame on average: the occluders, the hands' lines against the wall, the flashlight's
  brush casters, the map lights' check for changed pieces. Box3D's step peaks at 0.12 ms.

`worldrelight_test.sh` (`vr_geomodx_test body`) compares each updated body's shapes with its model's pieces. Pictures
of a rocket's hole in two walls, with the same seed, look the same before and after once the rubble lies still. While
it flies, two runs of one build differ too, so those frames only show that its light is plausible.

### A hole without a long frame at 360 a second (2027-01-02)

A frame lasts 2.78 ms at 360 a second, and the server ticks in one of five. All of a hole's work used to fall in that one.

- **Between ticks** (`VR_BetweenTicks`, `blastcarve::betweenTicks`): in single player the hole under way goes on in the
  frames without a tick. Nothing waits for the pool there: the next frame comes soon. What would show before the client
  knows the pieces' group (a promotion's or a cut's swap) is left to the next tick (`carve::showsNow`). Co-op and
  splitscreen carve in the ticks, as before. A shambler's wall opens 13 frames after its last blow, not 26.
- **A share of the frame** (`carve::share`): the carve's steps and the uploads take at most 15 percent of the frame's
  length, at least 0.3 ms, never more than their own settings. At a headset's 90 that is more than the settings give, so
  nothing changes there.
- **The swap waits** up to two frames when this frame's own carve work is over a tenth of it (`State::late`): the swap itself
  cannot be split.
- **Fewer pieces**: the deepest facet cuts first, and a brush that a hole only comes near stays whole. The opening a
  shambler breaks in the yard's wall: 137 pieces, 279 before. Every later step, and the wall afterwards, costs as much less.
- **The cells** hear of a batch's changes once (`~GroupBatch`), not of each piece.
- **A door's pieces** get their models in frames without a tick (`geomoddoors::betweenTicks`), in the tick only if no such
  frame came.
- **Water**: a hole near a pool that lets none of it in leaves the floods' mesh alone (`geomodwater::meshKey`). One that
  does uploads the new mesh in 128 KB parts over several frames, then swaps it in (`syncFloods`).
- **Threads**: on Windows the main, Vulkan recording, presentation and sound threads run ahead of the pool's workers
  (`plat::aheadOfWorkers`). A blast's jobs filled every core, and the sound thread then slept for over 2 ms.
- **Off the tick's frame** (`carve::tickFrame`): the grass's bend map and the rain map's traces wait one frame when this one
  has a tick and those round it have none.

**Measured** on an i9-13900K and an RTX 4090: ThinLTO build, flat screen, `host_maxfps 360`, no vsync, `-vknocheck`, alone on the PC. Five
rockets 2.8 s apart, each at another wall; the 250 frames after each, 1,250 in all. "Before" is `eb6b837dc3`. It has no
`vr_profile_thread`, so its times are by the clock and include what other programs took; "after" is the main thread's own
time, with the clock's in brackets. One run each: two runs of one build differ by about 20 frames over in the start map.

| 960x540, main thread | Frames over 2.78 ms | 99th percentile | Longest |
| --- | ---: | ---: | ---: |
| E1M1, before | 5 | 2.42 | 4.19 |
| E1M1, after | 0 (4) | 2.22 (2.53) | 2.60 (5.34) |
| Start map, before | 315 | 4.59 | 6.50 |
| Start map, after | 190 (240) | 3.50 (3.78) | 5.28 (10.28) |
| Start map without its fire, before | 202 | 4.32 | 8.05 |
| Start map without its fire, after | 82 (202) | 3.12 (3.60) | 4.59 (6.30) |

- A shambler's wall (`foe_breach`, `foe_breach_e1m3`; 4,200 frames each): 1 frame over in each, the longest 3.18 and 2.88 ms.
- **24 rockets in 3.6 seconds** do not hold 360: 875 of 2,900 frames over, the 95th percentile 4.1 ms, the longest 6.2.
- **The start map** keeps going over for what a rocket leaves there, not for its hole. Blasts set the jetty's wood alight
  (`vr_burn_blast`): up to 5,000 more fire particles, and every half second the burn that hurts you, its blood and marks. A
  broken crate's pieces roll (Box3D's step, 0.2 ms a tick). Rain and grass are in every frame.
- **At 3440x1441** the main thread's own time is about the same, but the graphics card sets the pace. With DLSS at full
  resolution (DLAA) and Reflex on + Boost the start map takes 3.5 ms a frame with nothing breaking, E1M1 2.9. The driver counts 3.4 ms
  of GPU work in the start map; the game's own GPU times leave out DLSS. The mean frame is the same before and after
  this work. In the start map: DLSS Quality 3.13 ms, no upscaling 2.94, DLAA with Reflex off 3.28 (99th percentile 3.8, not 5.2).

`wait` in a script counts server ticks, not frames, once frames outnumber ticks: a log of so many frames may end before the
script's later blasts.

## Path 3 stage D: the carved world in multiplayer

`Quake/vr/vr_geomod_net.cpp`. A remote client replays each carve on its own map: the world's pieces are not sent as
entities.

- **Records.** `geomodnet::Recorder` wraps the edits: `geomod::promote` (its box), `deform::carve` (the shape and its
  facets), `blastcarve::mergeIn` (its region) and `blastcarve::cutMergeIn` (a crater's cut and merge in one). The
  brushes' journal (`brushes::setJournal`) lists the brushes made and removed. A record keeps the world pieces among
  them (the server's ids and the pieces) and an FNV-1a checksum over each made piece's id, group and faces (the doubles'
  bits, texture, alignment) and the removed ids. Only on a server with room for others (`svs.maxclients > 1`). A saved
  game's load records its boxes and all its pieces as they are (`noteLoaded`). Rubble (texture, place, normal, radius,
  seed) goes with the crater's cut record.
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
- **Open:** a remote splitscreen client's second seat is not a replica (it gets the pieces as entities). A late joiner
  throws no rubble for the craters cut before he joined (Msg Live ends his history). Path 1's chunk walls and the
  toolgun's brushes are still not replicated (BRUSH_TOOL.md).

## Cross-platform math: the carved world the same to the bit on the PC and the Quest

The author: "all math to be consistent across platforms, within reason". Measured with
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

## Protected progression: a reinforced core round doors and lifts

The author: "geometry within distance of those elements ... has a destructible surface layer, but an indestructible
unique-looking reinforced concrete or steel texture underneath ... strip a bit of geometry without making a hole";
lifts and plats stay unbreakable, "reinforce the shaft". `vr_geomod.hpp` "Protected progression".

- **Zones** (`vr_geomod_protect.cpp`, from the world model's entity lump, so a server and a remote client find the
  same): `func_door` with a key (spawnflags 8/16, AD's `customkey`) and its slide; `func_door_secret` and its real way
  (aside, then forward); `func_plat` and its way down (its shaft); `func_train` at every path corner (its whole way);
  `func_button`; `func_episodegate`, `func_bossgate`. Each box grown by `vr_geomod_protect_radius` (80); an upright
  panel's (a door, button or gate) only by `vr_geomod_protect_across` (24) through its own wall, so a wall facing it
  across a room is not reinforced (geomodprotect2). Plain doors and triggers are not on the list (no gate to get round).
  Movers are brush models: never carved (only world pieces and runtime brushes are cut: `deform::cutGather`).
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
- **Settings** (Advanced Settings > World): Protect Progression (`vr_geomod_protect` 1), Protection Radius,
  Surface Layer Depth. A change applies to walls not promoted yet.
- **Test**: `Misc/quakevr/geomodprotect_test.sh` (vr_geomodprotect_test on/off/look on e1m1, e1m2).

## World cells: one spatial index for the map

The author: "all of the work including physics hull, lighting, ledges, grass/moss/cobwebs, etc could benefit from a
spatial hashing or chunk-based solution that splits the entire map". Built on 2026-12-10: `qvr::cells`
(`Quake/vr/vr_worldcells.cpp/.hpp`, whose header describes the interface). The inventory of map-wide scans that led to
it is in the log; the numbers are in ROUND28 "worldcells".

- **Grid**: 128-unit cubes over the world model's bounds, 256 on a map that would have more than 2^18 of them. 128
  divides the sizes other modules use (grass 256, map style 512), so a module's own chunk is a whole block of cells.
- **Static indexes**: a module's list of items with bounds, made once and read from any thread (geomod's usable
  surfaces, large maps' solid brushes, the bake's surfaces).
- **Dynamic indexes**: runtime brushes and carved boxes by id, on the main thread.
- **Changes**: each change to the carved world names the cells its old and new bounds touch. A subscriber has its own
  dirty cells, grown by its margin, and takes them when it updates (grass, moss and webs; the map lights' cached
  shadows).
- **With no carve** nothing is built.
- Entities stay on the areanodes, which already are a spatial index.

Per-carve scans that use it: point contents, `brushes::blocks`, `rebakeNear`, geomod's own lookups, `mergeGather`,
`cutGather`, the bake's `beginFace`, and `hull::makeCarved` (only the new boxes are subtracted). The per-blast worst
frame was none of these but the PVS openings (`vr_geomod_vis.cpp`), which decompressed every open leaf's PVS at each
carve; each leaf's row is now decompressed once a world. Test: `worldcells_test.sh`.

### What a hole makes the rest of the world do again (2027-01-02)

A hole's steps (promote, merge, cut) each change the carved world, and everything that reads it used to start over at
each step. The aim is 360 frames a second: no such part over about 0.15 ms of the main thread in a frame.

- **Changes have bounds.** `cells::Taken` carries the changes' own boxes beside the cells they touch. Rain, grass and
  moss ask `meets`, which tests the boxes: a hole in a wall no longer reaches what merely shares a 128-unit cell.
- **A share of the frame** (`carve::smallShare`, `vr_carve_budget.hpp`): spread work and waits for a pool job get a
  twenty-fifth of the frame, up to their old limit. 0.11 ms at 360 frames a second, the old limit at a headset's rates.
- **Rain map**: a change under what stops the rain, or above where it starts, is skipped. The pieces' groups do not mark
  their whole 512-unit cell. Liquids are looked for only between the two ends of the column.
- **Grass**: the blades near a change are noted, their floors looked up over the next frames, then the buffer written.
- **Carve openings**: a box's leaves are kept while the box stays, and a leaf's PVS is decompressed when a view needs it.
- **Hub pines**: found at the map's load, not in the frame of its first hole.

Measured with the timing build alone on the PC, 3440x1440 flat, one run each. Main thread's own time, ms; "over" is the
frames over 2.78. Later runs on a quieter PC also had cheaper calm frames, so compare the parts more than the totals.

| Scene | over, before / after | worst frame, before / after |
|---|---|---|
| Rocket on vrstart | 76 / 5 | 6.20 / 4.03 |
| Shambler on e1m3 | 43 / 10 | 6.15 / 4.43 |
| Shambler (`foe_breach`) | 33 / 5 | 3.63 / 3.73 |
| Rocket on e1m1 | 2 / 1 | 3.11 / 3.13 |

The burst of 24 rockets on vrstart stays far over: 1205 frames before, 1096 after, most of it in other parts.

| Part, most in one frame, ms | single holes, before / after | the burst, before / after |
|---|---|---|
| carve openings | 0.40 / 0.04 | 0.90 / 0.00 |
| rain map | 0.28 / 0.20 (3 frames over 0.15; 34 before) | 0.33 / 0.30 |
| grass carved | 0.29 / 0.13 | 0.71 / 0.27 |
| waits for the pool | 0.44 / 0.26 (1 frame over 0.15; 12 before) | 0.60 / 0.30 |
| hub pines (`view entities`) | 0.40 / 0.05 | 0.69 / not measured |
| carve bake (not changed) | 0.30 / 0.30 | 1.24 / 1.34 |

Left: `carve bake` in the frame that queues a hole's bakes again, and the share of the frame, which grows in a long frame.

Tests: `geomod_test.sh` (every leaf's PVS against the engine's), `vr_grass_carve_check` (every blade against a plain
look), `vr_weather_test`, `worldcells_test.sh`.

## Path 3 floods: a crater that breaks into a liquid fills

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
  replica. Main thread 0.04-0.08 ms (gather + apply); the pool 7-25 ms (e1m1 pool wall 2611 cells ~7 ms,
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
