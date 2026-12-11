# Carve performance review (carvefast, 2026-12-11)

What a carved sphere costs, stage by stage, why, and what to do about it. Branch `agent/carvefast`. The four wins made
here are at the end ("Done here"); everything else is ranked under "Ranked optimizations" for later rounds.

## How it was measured

- **Tool:** `vr_geomod_perf reset` ... `vr_geomod_perf sum <label>` (vr_carveperf.cpp; Debug > World and Physics has
  `vr_geomod_perf`). Over the window it prints the frames with carve work, their carve work's sum, mean, p99 and worst,
  those frames' own CPU time, every step's sum and worst frame (the `QVR_CARVE_PERF` scopes, main thread), and the job
  pool's time by job (`carveperf::PoolScope`: promote, merge, cut, layout, bake, relight, hull, box3d).
  `vr_bench_begin/_end` gives every frame's period and CPU; `vr_profile 1; vr_profile_hitch 0.15` logs the top scopes
  of each frame over 1.67 ms (hitches_*.csv).
- **Scenarios** (`scratch/carvefast_prof.sh`; PC, ThinLTO, `run.sh --exclusive -RealTime`, the mock headset, ~900 fps
  idle): `rocket` (one, `vr_geomodx_test perf rocket`), `ten` (ten rockets at ten walls, new kind `perf ten`), and
  `sweep` (new phase `vr_geomodx_test sweep <wall> <count> <step>`: the drill's bore without the drill -- 40 spheres of
  radius 12 through `blastcarve::bore`, one each 0.25 s and never while a crater is under way, 6 units apart in rows
  of 10 across a wall). The real drill pressed by the test's `press` only deepens one hole (8 spheres in 84 s), so
  the sweep stands in for "the drill held and swept 10 s": it is the drill's carve load, without its per-frame hand
  work.
- **Not done:** a Tracy capture (the scopes above answered the questions; the tracy preset was not built), and the
  Quest (the brief: PC only).

## Baseline (origin/next 4c241d4cc8 + the tool), sweep on e1m1: 40 spheres in 16.6 s

12076 frames (727 fps). Frame p50 1.16 ms, p99 4.0, worst 11.3. **5965 of them (half) did carve work**: 1582 ms of
main-thread time in all, **40 ms a sphere**, spread thin (mean 0.27 ms a carve frame, p99 2.2, worst 9.0). The pool
worked 12.3 s (0.3 s a sphere).

| step (main thread) | sum ms | worst frame ms | what it is |
|---|---|---|---|
| lightmap | 752 | 1.1 | the fades of landed bakes: 8 writes of a 64x32 rectangle (and lux) per piece per bake |
| bake | 265 | 0.7 | the frame's requeue loop over every brush, `brushlight::queue` copies, the landed jobs taken |
| cut | 187 | 3.4 | gather, the swap's pieces staged (budgeted), the commit (removes, installs, group remake) |
| merge | 173 | 2.5 | the same for the two merges of a crater |
| wait | 162 | 7.7 | the main thread waiting for the bake's and the relight's slices to stop (`brushlight::sync`) |
| create | 161 | 1.6 | (inside cut and merge) `stage`/`install`/`remove`: models built on the main thread |
| promote | 28 | 2.5 | `geomod::stage` (whole-map scans) and `advance` (creates) |
| relight | 25 | 0.3 | world faces refilled and faded |
| light, upload, blast | 28 | 0.4 | layout hand-over, slot writes, the plan |

| pool job | ms | calls | |
|---|---|---|---|
| bake | 8023 | 7070 | every brush within 512 units of every change baked again, begun again at each of a crater's 4 changes |
| merge | 3592 | 71 | 50 ms a solve: O(N^2) pairs, both pieces' polygons built for each facing pair |
| relight | 395 | 756 | |
| promote, layout, cut, hull, box3d | 291 | | all small |

The frames over 1.67 ms (3125 of them) by their top scopes: `screen/swap` and `screen` 2000 ms (the GPU: the mock's
swap and the frame fence, see "GPU"), the carve lightmap 220 ms, merge 117 + its creates 46, cut 73 + its creates 110,
the wait 99, `box3d new body` 70 (98 frames, worst 1.7), bake 54, promote 20.

A single rocket on a fresh e1m1 is cheap already: 28 carve frames, 3.1 ms in all, worst carve slice 0.7 ms, worst
frame 3.9 ms. The cost is in carving where much is carved already: it grows with the pieces within 512 units.

## The stages

Thread: M = main, P = job pool. File:line as of this branch's base.

1. **Trigger and plan** (M; vr_blastcarve.cpp `blast`, `bore`, `sphere`, `holdFacets`). Cheap (0.02 ms a sphere), but
   `geomod::skyIn` (vr_geomod.cpp:2134) walks every world solid for each blast and bore, `brushes::count()` every
   entry, and the drill's `metalAt` -> `geomod::textureAt` runs every server frame while grinding with a fallback over
   every usable surface.
2. **Classify/promote** (`geomod::stage` M, the pieces P, `advance` M). `stage` scans the whole map: `refreshEntities`
   (all edicts), `brushesIn` (all world solids, no index), `nearScope` (all usable surfaces), an O(met x promoted)
   loop, list copies for `hull::postCarved`. `advance` makes each piece with a plain `brushes::create`: two polygon
   builds in `invalid`, an O(capacity) id scan, two O(slots) scans in `takeSlot`, the model built on the main thread.
   Its last frame also shows the pieces, remakes the groups, `hull::setCarved` (a wait if the posted job is not done)
   and `noteOwners` (all brushes), and starts the merge's gather. Worst 2.5 ms; 0.7 ms a sphere.
3. **Merge** (gather M, solve P, swap staged M over frames, commit M; twice a crater). `mergeGather` builds each
   candidate's polygons for its bounds and copies each Brush twice. `mergeSolve` is O(N^2) with a restart at each
   merge; `merged` built both pieces' polygons for every facing pair (now kept, s3). If `editSerial` changed since
   the gather, `mergeSwap` gathers and solves again **on the main thread**. 4.3 ms a sphere on the main thread,
   90 ms on the pool.
4. **Cut** (gather M, `cutSolve` P via parallelFor, swap staged M, commit M). `pickTexture` and `cutGather` both
   build bounds over the same ids. `decomposeChunk` builds polygons four times a facet. A chunk the polyhedron misses
   comes back unchanged and is still removed and made again. A stale serial solves again on the main thread, as the
   merge. Worst frame 3.4-4.8 ms (the commit); 4.7 ms a sphere.
5. **Create / swap / group build** (M; vr_brushes.cpp). `swapBegin` fills a `taken[capacity]` table. `swapPrepare`
   builds each piece's model on the main thread inside the budget (1 ms: at 700 fps that is most of a frame; s4).
   `swapCommit` is **not budgeted**: every remove (an empty rebuild and upload, an undo copy, a linear group erase),
   every install (`lowestFree()` O(capacity) each), then at the batch's end `remakeGroup` concatenates **every member
   of the 512-unit cell** and rebuilds its part tree. A crater commits 4 times on 4 frames (promote's show, merge,
   cut, settle merge), so everything keyed on a group's revision runs up to 4 times.
6. **Vertex/index upload** (M; `writeSlots`, `upload`). Three walks of every brush a frame, 4 buffer ranges a slot
   (all 8 commands, 96 vertex-command entries whatever the piece uses), a 1 ms budget. `upload` marks the group
   dirty even for a hidden piece, so the group's commands are written again for nothing. `takeRun` copies and
   insertion-sorts every group's run. Small on the PC (13 ms in the sweep); on the Quest each write is an orphaned
   `glBufferData` plus a copy.
7. **Lightmap alloc / first light / texel upload** (layout P, hand-over M, texels M). `R_RuntimeBrushLightmap` always
   uploads the whole 64x32 slot, and the same again for lux. A landed bake fades in over 8 steps, each a CPU blend and
   an upload, 48 a frame at most. **This was 47% of the main thread's carve time**: nearly all of it for pieces whose
   rebake came out the same as before (s1).
8. **Bake** (queue M, slices P, landing M; vr_brushlight.cpp). `rebakeNear` marks every brush within
   `vr_brush_bake_reach` (512) of a change. Each of the crater's 4 commits flushed its marks, and `queue()` begins a
   brush's job afresh: work thrown away 3 times a crater (s2). `queue()` syncs and deep-copies faces and maps for
   every brush; each job allocates 2 x 8 KB. The pool's biggest job by far.
9. **World relight** (`carveDelta` P, apply and fades M; vr_worldrelight.cpp). After the first carve `frame()` never
   idles: `fades()` walks the whole `relit` map every frame, `gather` clears a mark for every world surface and tests
   each against every box ever carved. `carveDelta` rebuilds its light list and near boxes at each resumed slice.
   Small in the sweep (25 ms main, 395 ms pool) but it grows with the boxes carved.
10. **Wait** (M). `brushlight::sync()` (every `create`/`rebuild`/`remove`, and each frame) stops the bake's and the
    relight's slices and joins them. A slice stops at the next luxel or `beginFace`; the worst wait was 7.7 ms (one
    frame), 1 ms in ~100 frames. Fewer bake jobs (s1, s2) cut it to a tenth.
11. **Collision** (M). The group's remake drops the group's ledges and `modelcollide` triangles (rebuilt on next use on
    the main thread: the likely "hand relink" frames). `hull::setCarved` waits for `makeCarved` (P), which deep-copies
    the parts of every brush ever promoted: it grows with the session.
12. **Box3D** (chunks P, bodies M). The level mesh's chunks are remade on the pool and never waited for. A **group's
    mover body** is destroyed and made again whenever its revision changes -- up to 4 times a crater -- on the main
    thread (`buildMoverHulls`: every piece hashed, hulls cloned or built, hundreds of shapes): `box3d new body`,
    98 frames, worst 1.7 ms in the sweep. `prebuildMoverHulls` (pool) is used only at the load.
13. **PVS / vis / cells** (M). `makeOpenings` once a crater, lazily: box pairing O(boxes^2), the BSP descended for each
    box; `openView` O(openings x leaves) a view a frame. worldcells is incremental and cheap.
14. **Nav, audio, water, fixtures** (M triggers). Nav's `takeCarveSnap` copies all pieces and all world brushes a
    batch; `CarvedWorld::frame` (audio) allocates two whole-grid arrays and walks every brush at each `editSerial`
    change; light fixtures O(fixtures x points x boxes) a change; water once a crater.
15. **Rubble, particles, sounds** (M, client). Cheap: up to 32 chunks, ~144 dust particles a spawn, a model made the
    first time a texture is seen.
16. **Net and saves.** The recorder is on only with maxclients > 1: each commit copies its brushes twice and checksums
    them. A **remote client replays a whole crater synchronously** in the frame its record arrives (promote with no
    budget, `carveWorld`, `mergeIn`; the as-is promote path ends in a synchronous whole-map `makeCarved`).
    `VR_GeomodBeforeSave` runs every pending crater at once (by design).
17. **Idle cost a frame** (nothing carving): 3 walks of every brush in `writeSlots`, 1 in the rebake loop, the
    `slotUsed` count, 4 loops over the groups, `openView` a view, O(relit) in the relight's fades.

**GPU.** In the real-time runs the frames over 1.67 ms are mostly `screen/swap` and `screen/frame fence wait` (worst
4-6 ms): the GPU finishing behind the CPU at 700-900 fps, with the mock's two eyes. They are there without carving
too; the carve adds buffer and lightmap writes on top. On the PC these numbers came from a machine other agents were
building on, so only the main-thread scopes (CPU time inside the game) are compared below, not the frame's maximum.

## Ranked optimizations (gain / effort), what is left

| # | what | gain | effort / risk |
|---|---|---|---|
| 1 | **Rebake only the brushes a light can reach through the changed box** (a light-to-brush hull against the box, as `carveDelta`'s `meets`), not all within 512 units | big: the bake is still 2.8 s of pool time in the sweep, and its landings and waits the main thread's | medium; the light must come out the same: needs the bake's light list per brush, and a pixel compare |
| 2 | **Models built on the pool** (`Built` made in `piecesOf`, `mergeSolve`, `cutSolve`; the main thread takes a slot and installs) | big for the worst frame and p99: `create` is ~135 ms of the sweep | medium; `build` is pure, ids unchanged: identical |
| 3 | **A budgeted commit**: `swapCommit`'s removes and installs over frames behind one visible flip, or the group's remake incremental (append/splice parts, remake the tree) or on the pool | big for the worst carve frame (cut 3.4-4.8 ms) | high: the flip must stay atomic for collision and drawing |
| 4 | **Group mover bodies updated in place** or their hulls prebuilt on the pool at the group's remake (`prebuildMoverHulls` exists) | medium-big: `box3d new body` up to 1.7 ms, 2-4 times a crater | medium; in-place changes the contact order |
| 5 | **No main-thread re-solve on a stale serial** (`mergeSwap`, `cutSwap`, `cutCommit`, `swapCommit`'s plain creates): post the solve again; make staleness regional (the gathered ids' revisions, not the global `editSerial`, which a group remake anywhere bumps) | removes a class of long frames (a whole gather + solve + creates in one frame) | medium; identical |
| 6 | **One commit fewer**: the settle merge solved in memory with the cut's pieces before the cut is committed | medium (a quarter of the commits and of the side systems' runs) | high: changes ids and the MP records; server and client together |
| 7 | **Lightmap writes sized to the piece** (the union of its faces' rectangles, lux once), capped by time, and one write a frame for all pieces (a band or PBO) on GLES | medium on PC, big on the Quest | low-medium; identical picture |
| 8 | **O(capacity) scans gone**: a lowest-free hint/bitset for `create`, `lowestFree`, `swapBegin`, `takeSlot`, `count()`, the `slotUsed` count | medium as the map fills | low; same ids |
| 9 | **Whole-map scans indexed**: `skyIn`, `brushesIn`, `nearScope`, `refreshEntities`, `noteOwners`, the drill's `textureAt` | medium for promote (worst 1.7-2.5 ms) and the drill's every frame | low-medium; keep the order |
| 10 | **Unchanged chunks not remade** by the cut (a chunk the polyhedron misses) | medium: fewer creates, removes, rebakes | changes the ids handed out: MP and saves together |
| 11 | **Merge solve**: pairs from a grid, not O(N^2); the facing-plane test on quantised planes | medium pool time (1.2 s left in the sweep): more spheres a second | low; order-sensitive (the restart): keep the pair order |
| 12 | **Idle walks**: dirty lists for the slots, the rebake marks and the fades; the relight's fades idle when none | small a frame, every frame | low |
| 13 | **Remote clients**: the replay budgeted over frames, `syncBoxCells` instead of `setBoxes` | big on clients | medium; the order kept |
| 14 | **Fewer facets** for the drill's sphere (18 now) | fewer pieces a sphere, everything downstream | a look trade-off: a tunable, eye shots |

## Quest estimate (from the PC numbers; 4-5x the PC's main thread, ROUND28 drill6/questnight)

Per sphere, main thread, carving a wall already carved: before ~40 ms on the PC -> **160-200 ms on the Quest**, over
the ~30 frames a sphere takes at 72 Hz: 5-7 ms a frame, with worse on GLES for the lightmap step (each fade step a
`glTexSubImage` of 8 KB plus lux; buffer writes orphan and copy on Adreno: geomodquest3). After this branch ~15 ms on
the PC -> **60-75 ms a sphere, 2-2.5 ms a frame**. What matters most there, in order: (1) the lightmap and buffer
writes (items 7 and the slot ranges: one staged write a frame), (2) the commit frame (item 3: 3-5 ms on the PC is
15-25 ms on the Quest, a dropped frame per commit, 4 a crater), (3) the models on the pool (item 2), (4) the bake's
volume (item 1: the Quest has fewer pool threads, so the bake delays the crater's light and the next crater).
`vr_geomod_blast_share` changes nothing at 72-90 Hz (the millisecond budget is the smaller there).

## Done here

Three wins, each its own commit, none changing a piece: every run of a scenario ended on the same pieces' hash
before and after (`vr_geomod_net hash`: sweep e1m1 8b576f57 / 551 pieces, sweep vrstart b88f78fb / 487, ten rockets
95c160c2 / 134, one rocket d05b7f62 / 10).

- **s1 (7bc7f8368f): a rebake that lands with the light the piece already has writes nothing** (vr_brushes.cpp
  `frame`, the bake's landing). A carve marks every brush within 512 units; nearly all of them come out the same, and
  each still faded in over 8 lightmap writes. The texels are compared; equal: no fade, no upload, no slot written
  again. Same picture by construction (a blend of equal texels).
- **s2 (af471e11d0): a crater's rebake marks held to its end** (`brushes::holdRebakes`, vr_blastcarve.cpp
  `serverFrame`). The promote's show, the merge, the cut and the settle merge each flushed their marks, and each flush
  began every near brush's bake again. Now one flush when the crater is done. The same final light; a neighbour's new
  light starts at the crater's end (tens of milliseconds later) instead of being begun four times.
- **s3 (2b7eaa8c62): the merge's solve keeps each piece's corners and volume** (vr_blastcarve.cpp `merged`,
  `MergeItem`): its polygons built once, not for every facing pair; a union of under four planes rejected before its
  polygons are built. The same merges in the same order.
- **Dropped: s4, the crater's budget as a share of the frame** (`vr_geomod_blast_ms` capped at a quarter of the frame's
  time). Interleaved against s3 it changed nothing (carve p99 1.94-2.0 ms either way): the ~0.9 ms slices are not the
  budgeted loop but single pieces' builds, the gathers and the commits. Not shipped (`scratch/carvefast_s4_dropped.diff`).

Interleaved runs (PC, ThinLTO, exclusive, real time; A = the base with the tool, B = this branch; two runs each, A B B A;
other agents were building on the machine, so the frame's maximum is noisy: the scopes' sums are the game's own CPU).

| sweep e1m1, 40 spheres | A | B | |
|---|---|---|---|
| main-thread carve work, sum | 1173, 1189 ms | 584, 584 ms | **-51%** (29.5 -> 14.6 ms a sphere) |
| ... lightmap | 552, 575 | 140, 141 | s1 |
| ... bake (requeue, landings) | 235, 240 | 69, 71 | s1 + s2 |
| ... merge / cut / create | 162 / 174 / 145 | 161 / 175 / 136 | unchanged |
| pool time, sum | 7888, 7744 ms | 4264, 4242 ms | **-45%** |
| ... bake | 5797, 5691 | 2813, 2794 | s2 |
| ... merge solve | 1710, 1686 | 1075, 1073 | s3 (24 -> 15 ms a solve) |
| carve work in a frame: p99 | 2.37, 1.76 ms | 1.99, 2.02 ms | unchanged |
| carve work in a frame: worst | 3.68, 3.41 ms | 3.39, 3.47 ms | unchanged (the cut's commit) |
| frames with carve work | 3432, 6421 | 3694, 3693 | |
| frame: mean / p99 / worst | 1.52, 1.03 / 5.1, 3.4 / 14.2, 10.9 ms | 0.98, 0.99 / 3.2, 3.3 / 10.4, 10.1 ms | mean -4% against the quiet A run; p99 and worst the same |

| other scenarios (main-thread carve work, sum; pool bake) | A | B | |
|---|---|---|---|
| sweep vrstart (17 craters cut) | 268, 269 ms; 1775, 1759 | 203, 223 ms; 922, 1046 | -21%; bake -44% |
| ten rockets e1m1 (8 craters) | 39.4, 40.6 ms; 208, 211 | 25.4, 29.2 ms; 111, 137 | -32%; bake -41% |
| one rocket, fresh e1m1 | 2.2, 2.7 ms | 2.0, 2.5 ms | the same (nothing near to rebake) |

Per step, chained (S1 against A; S2 against S1; S3 against S2, same harness): lightmap 746, 622 -> 218, 174 ms (s1);
bake main 146, 131 -> 70, 69 ms, pool bake 6485, 5988 -> 2821, 2787 ms, the wait 23, 15 -> 9, 8 ms (s2); pool merge
1683, 1673 -> 1156, 1087 ms (s3).

**What this did not fix, plainly:** the worst frame and the p99. The mean main-thread cost of a sphere is halved, but
a crater's longest slices are as long as before: the cut's commit (3.4-4.8 ms: removes, installs, the cell's group made
again), the merges' gather and commit (2.2-2.5 ms), the promote's stage (1.7 ms), `box3d new body` (1.7 ms). The
~10 ms worst frames of the sweep are not carve scopes at all: `screen/swap` and `screen/frame fence wait` (the GPU), and
once the brush reserve's growth. Items 2, 3, 4 and 5 above are the ones that shorten those; each is a larger change
than fits here safely.

