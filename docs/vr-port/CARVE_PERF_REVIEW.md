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

**State after carvefast2 (2026-12-11; details under "carvefast2" at the end):** 2 done; 5 dropped (nothing to gain: no
stale serial in any load); 1 tried in full and dropped (exact where it gains nothing, not the same light where it
gains); 3, 4, 6, 7 and 8-14 left.

**State after carvefast3 (2026-12-11; details under "carvefast3" at the end):** the light bug found by carvefast2
fixed (a carve's rebakes now end as a full rebake: 0 brushes differing); 7 done for the fades (the part changed only,
the directions once, time-capped), its GLES half (one write a frame for all pieces) not done; 4 tried as pool-built
hulls and dropped (no gain: the hulls are a small share of a body's remake), the in-place update left; 3, 6, 1 and
8-14 left.

**State after carvefast4 (2026-12-11; details under "carvefast4" at the end):** 3 done another way than spread over
frames: the commit's two biggest parts taken out of its frame (the group's model merged ahead on the pool, the nav
note's bounds from the model): the cut's commit 3.4-3.5 -> 1.3 ms, carve p99 -26%. The worst carve frame is now a
wait for the pool's light work to stop (3-4 ms on e1m1, 6-14 on vrstart: a slice that takes that long to stop); one
fix tried and dropped. 6, 4b (the body in place), 1b and 8-14 left.

**State after carvefast5 (2026-12-12; details under "carvefast5" at the end):** the waits were the OS not running a
slice's worker thread (1-8 ms off its CPU mid-trace), not the slice's work: the stop is now bounded
(`brushlight::trySync`, `vr_brush_sync_ms` 0.3) and the frame's light step or the crater's step waits a frame instead
of the main thread: wait worst 3-12 ms -> 0.3-0.4, vrstart's carve p99 -43%. 4b done: a group's Box3D body updated in
place (the `body` step -47% on e1m1, carve p99 and worst -12%). The worst carve frame is now 2.8-2.9 ms on e1m1 (a
merge commit and a body), 2.5-3.2 on vrstart (the relight's own main-thread step). 6, 1b and 8-14 left.

**State after carvefast6 (2026-12-12; details under "carvefast6" at the end):** 6 done: a crater's cut and the merge of
its pieces are one commit (3 a crater, were 4): sweep e1m1's main-thread carve work -31%, carve p99 -32%, the body
step -48%, fewer pieces (506 for 551); the ids and the net record changed (net version 62). Of carvefast5's two leads:
the body's "hand it the swap's pieces" measured and dropped unbuilt (the key match is 4 of a sweep's 240 ms; the new
pieces' hulls are the body's cost), and vrstart's relight frame was the map's lights and fixtures read for the first
time: now read at the map's start (worst carve frame 2.6-2.8 -> 2.0-2.2 ms). The worst carve frame on e1m1 is now the
promote's last frame with the merge's gather (2.6-2.7 ms). 1b and 8-14 left; two new leads measured.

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


## carvefast2 (2026-12-11): items 1-7 asked for; what came of each

Branch `agent/carvefast2`. Harness: `scratch/cf2/prof.sh` (a scenario, exclusive, real time), `ab.sh` (A B B A of the
three scenarios on two saved ThinLTO exes), `ab_sum.py`; `lightcheck.sh` and `check3.sh` for item 1's light.

| # | outcome |
|---|---|
| 2 | **Done (s1, f41e97cf34).** The merge's and the cut's solve jobs build each made piece's model (`brushes::prebuild`); `stage` takes it. The textures a build looks up are resolved at the gather on the main thread (`brushes::TextureTable`), since built-ins are made at first use. Same models, ids and hashes. |
| 5 | **Dropped: nothing to gain.** 0 solves redone on the main thread in all 12 timing runs: within a crater nothing edits a brush between a gather and its swap. Only another source of edits mid-crater (a second seat, a door's fracture) would make it matter. |
| 1 | **Tried in full, dropped: exact where it gains nothing, not the same light where it gains** (below). |
| 7, 4, 3, 6 | **Not done** (the budget went on item 1). Unchanged from the table above. |

**Item 2, A B B A** (PC, ThinLTO, exclusive, real time; A = origin/next 976ff26ae0, B = s1; both runs shown):

| | A | B | |
|---|---|---|---|
| sweep e1m1: main-thread carve work, sum | 603, 583 ms | 486, 498 ms | **-17%** (14.8 -> 12.3 ms a sphere) |
| ... create | 136, 127 | 9.9, 11.5 | -92% |
| ... cut / merge | 174, 170 / 162, 157 | 93, 95 / 131, 133 | -45% / -17% |
| ... lightmap / bake / wait | 144, 138 / 79, 79 / 12, 9 | 140, 145 / 79, 79 / 8, 10 | the same |
| ... carve work in a frame, p99 / worst | 2.00, 1.93 / 3.45, 3.35 ms | 1.99, 1.99 / 3.39, 3.51 ms | **the same** (the cut's commit) |
| pool: cut / merge / total | 25, 24 / 1089, 1080 / 4372, 4313 | 38, 35 / 1095, 1111 / 4272, 4280 | the builds moved there |
| ten rockets e1m1: main-thread carve work | 48.1, 49.6 ms | 42.2, 43.7 ms | -12% |
| sweep vrstart: main-thread carve work | 345, 346 ms | 313, 325 ms | -8% |
| hashes (sweep, ten, vrstart) | 8b576f57/551, 459a5c34/219, b88f78fb/487 | the same | |

What is still built on the main thread: the promote's pieces (`geomod::advance`'s plain `create`; the whole promote
step is 22 ms a sweep), a swap gone stale, and a piece whose texture the table lacks.

**Item 1, what it would take.** The patch (`scratch/cf2/item1_dropped.diff`; kit `scratch/carvefast2_item1_dropped.diff`)
has the parts: `brushes::SolidChange` (the cut says the solid changed inside its shape only; a merge says nowhere; a
promote says "traced another way"), `brushlight::changeReach`/`changeReaches` (a brush is baked again only if the box
meets it, one of its fill's lines, the brush swept towards the sun, or the hull of the brush and a light in reach --
exact box tests, with the brush's planes as separators), `brushlight::BakeReach` (the fill's lines of a brush's last
bake), and `vr_brush_rebake check` (every brush baked again: how many bakes change their brush's light, and a hash of
all the light). Why it is not in:

1. By the changed brushes' bounds the box is the wall (a merged slab cut by a small sphere is removed and made again
   all over): 98% of the brushes in reach still marked. The cut's shape as the box fixes that.
2. A promote changes no solid but moves the lines that reach its box from the compiled hull to the carved world's
   hull (`brushlight::worldFirst`), and they differ at grazing angles: promote as "no change" left 14 of 248 (ten
   rockets) and 120 of 496 (sweep vrstart) brushes with a light a full rebake changes. With a promote baking all in
   reach again, as it does today: 2 and 86 (today's rule itself: 0 and 85) -- and then only the dense sweep gains
   anything, since nearly every crater promotes.
3. The remaining gain was leaving out the pieces made at the cut or after it (3089 of 11827 rebakes in the sweep,
   -26%; 0 of 572 brushes changed by a full rebake there). Those are the 2 of 248 in ten rockets: not the same light.
4. So an exact version needs, first, lines traced one way whether or not they reach a promoted box (or the promote's
   neighbours baked on its box only), and `brushes::blocks` closed at the seams between pieces. Then the cone test
   stands as written.

**Found by the check: the rule as it is now is not exact on vrstart.** 85 of 496 brushes end the sweep with a light a
full rebake changes (0 on e1m1's sweep and ten rockets). Most likely the fill (`residualFor`: the world's light under
a face) read before the world relight landed; a rebake of the brushes whose fill reads a surface when the relight
lands on it would settle it. Not done here.

**Quest estimate, updated.** A sphere into a carved wall: ~12.3 ms of main-thread time on the PC now -> **50-60 ms on
the Quest, 1.7-2 ms a frame** over its ~30 frames (was 60-75). The commit frame is as before: 3.4-3.5 ms on the PC,
**14-17 ms on the Quest, a dropped frame per commit, up to 4 a crater** -- item 3 is the one that matters most there
now, then the lightmap writes (item 7: 140 ms of the sweep's 490 on the PC, more on GLES) and the mover bodies
(item 4).


## carvefast3 (2026-12-11): the light bug, item 7, item 4 measured; 3, 6 and 1 not reached

Branch `agent/carvefast2` (continued). Harness as carvefast2's (`scratch/cf2/`), plus `scratch/cf3_shot.sh` (a
scenario, then `vr_geomod_test slotlight` and the wall shot), `scratch/cf3_lc.sh` (`vr_brush_rebake check`). All
A B B A below: PC, ThinLTO, exclusive, real time, both runs shown; every run's `vr_geomod_net hash` equal (sweep e1m1
8b576f57 / 551, ten rockets 459a5c34 / 219, sweep vrstart b88f78fb / 487).

| # | outcome |
|---|---|
| 0 | **Fixed (s2, 551761be2e): a carve's rebakes end as a full rebake.** A brush's bake reads the world's light in two places: its fill (`residualFor`, `carvedFill`: the lightmap under points near the face) and, for a carved world's piece, the luxels on the world surfaces it lies on (`worldOn`). The world relight changes those samples after the bakes the carve queued. With the relight off the check gave 0 differing; with the fill off, 59 of 496 still differed (the `worldOn` luxels). Now each bake notes the surfaces it read (`Texels::worldReads`) and the relight's change count when it was queued (`worldStamp`); `worldrelight::apply` stamps each surface it changes; once the relight has nothing queued, the brushes whose bake a change overtook are baked again (vr_brushes.cpp `frame`). vrstart sweep: 79 of 496 -> 0; e1m1: 0 -> 0. Check: `vr_brush_rebake check` (`brushes::rebakeCheck`), and worldrelight_test's `same` phase (one crater on e1m1, the 17-crater sweep on vrstart). |
| 7 | **Done for the fades (s3, c64916acb8).** A bake landing on a shown brush fades in over 8 writes, each the slot's whole 64x32 rectangle. Now the landing finds the part outside which old and new texels are equal (`differing`; the slot holds those already), the fade blends and writes that part only (`R_RuntimeBrushLightmapPart`), the light directions go in once a fade (their own part), and a frame's fade writes stop after `vr_brush_upload_ms` (one at least). A brush with a 3+-style map keeps its whole rectangle (drawn from another layout). Every write through `drawnLight`. **Not done: one write a frame for all pieces on GLES** (a band or PBO): it cannot be measured without the headset, and a band over scattered slots can be megabytes a frame. |
| 4 | **Tried as pool-built hulls, dropped (no gain); the in-place update left.** New perf step `body` (a brush mover's Box3D body made again: destroy, hulls, shapes): 71, 72 ms of a sweep (worst 1.7 ms), 2.3 ms of ten rockets, 4.7 ms of vrstart's sweep. With a group's pieces' hulls cloned or made in chunks over the pool (`buildMoverHulls`): sweep 66.5, 69.4 ms (-5%, worst 1.2-1.4 ms), ten rockets 2.68, 2.50 (+13%), vrstart 5.2, 5.8 (+17%); main-thread carve work 491, 513 -> 480, 530 ms (the same). The hulls are a small share of the remake: the rest is destroying and creating hundreds of shapes, which only keeping the body and changing the pieces that changed would remove (the hulls' ownership by model revision, `moverHulls` / `retiredHulls`, has to become per piece first). Reverted; the `body` step stays. |
| 3, 6, 1 | **Not reached** (the budget went on 0, 7 and 4). |

| A B B A | A | B | |
|---|---|---|---|
| item 0, sweep e1m1: main-thread carve work | 710 (first run, noisy), 585 ms | 580, 588 ms | the same |
| ... ten rockets: pool bake / main bake step | 219, 217 / 25.5, 24.5 ms | 423, 422 / 28.5, 26.6 ms | the rebakes after each relight |
| ... sweep vrstart: pool bake | 1364, 1375 ms | 1426, 1431 ms | +4% |
| item 7, sweep e1m1: main-thread carve work | 621, 587 ms | 448, 462 ms | **-25%** (11.4 ms a sphere) |
| ... lightmap step (sum / worst) | 161 / 0.75, 156 / 0.85 ms | 18.2 / 0.68, 18.5 / 0.71 ms | **-88%** |
| ... carve work in a frame, p99 / worst | 2.12, 2.09 / 3.9, 6.5 ms | 2.44, 2.48 / 3.9, 6.1 ms | worst the same (the cut's commit); p99 of fewer, heavier frames |
| ... ten rockets / sweep vrstart: lightmap step | 9.2, 9.6 / 23.8, 18.9 ms | 0.81, 0.74 / 4.2, 6.9 ms | -92% / -74% |

**Same picture (item 7):** `vr_geomod_test slotlight` after each sweep, before and after: every slot's texels in the
lightmap's copy as its brush's light (e1m1 572 slots / 3608 maps, vrstart 496 / 3196: 0 drawn otherwise); the texture
is written from the same part as the copy. The wall shots are not a proof on these maps: two runs of one exe differ
(vrstart 70637 of 259200 pixels, e1m1 ~12000: animated surfaces), s2 against s3 within that (68055; 7413).

**Note for later numbers:** the `body` step is now part of "main-thread carve work" (+~70 ms a sweep against the
figures above).

**Quest estimate, updated.** The fades' lightmap writes were the largest GL cost left after the commits: up to 48
whole-rectangle `glTexSubImage2D` a frame (8 KB each; ~1 ms a call was measured there earlier, ROUND28), now the changed part only
(often a few rows) and at most `vr_brush_upload_ms` of them a frame. Still one call a piece a step: the GLES band
write, item 3 (the commit frame, 14-17 ms there) and the body's in-place update are what is left for the headset.


## carvefast4 (2026-12-11): item 3 done as the group's model merged ahead; the waits looked at; 6, 4b, 1b not reached

Branch `agent/carvefast4`. Harness: `scratch/cf4/` (`prof.sh`, `ab.sh`, `ab_sum.py`, `tests.sh`: carvefast2's, plus
the `ahead` counts and the tool's new `carveperf_worst` line: the worst carve frame's own steps). A B B A as before:
PC, ThinLTO, exclusive, real time, both runs shown; every run's `vr_geomod_net hash` equal (sweep e1m1 8b576f57 / 551,
ten rockets 459a5c34 / 219, sweep vrstart b88f78fb / 487); the hole comes after 11 server frames at most on both sides.

**What the commit frame was** (lap timers inside `swapCommit`, sweep e1m1; the worst one: 170 removes, 331 pieces
made, the cell's group 658 parts, 3.55 ms):

| part | ms | |
|---|---|---|
| the group's model merged again from every member (`merge`) | 1.76 (1.3-2.0 in every late commit) | grows with the cell's parts, not with the swap |
| the nav note of each installed piece (`nav::addBrushObstacle` -> `brushes::bounds`: its polygons built again) | 0.58 | |
| the installed pieces' bakes queued (`litFaces`, `brushlight::queue`) | 0.39 | |
| the removes (empty rebuild, slot, group leave) | 0.41 | |
| cells, entity, slot bind, undo, the rest | 0.4 | |

| # | outcome |
|---|---|
| 3 | **Done (s3, 17ab0e9790): the cut's commit 3.4-3.5 -> 1.3 ms, the merges' 2.4 -> 1.4 ms; carve p99 -26%.** Not spread over frames (the flip stays one frame: removes, installs and the group's model together, as before): the two biggest parts are taken out of the frame instead. (a) Once a swap's pieces are staged, the groups its commit will change are foreseen on the main thread (each group's members less the swap's removes, then the made pieces by cell in install's order: `aheadStart`) and their models merged on the job pool while the pieces' light and slots are written (`mergeBody`: everything but the surfaces; pool job `group`, 1.7 ms each). At the commit `remakeGroup` takes the model only if the group's parts are exactly the ones foreseen (the same `Built` pointers in the same order, and no brush changed since: the swap's serial), sets its surfaces from the parts as they are then (`mergeSurfaces`: the upload writes `vbo_firstvert` into a piece's surfaces, so they are copied on the main thread, at the commit), else merges as before. `merge` is now those two halves in turn: the same model either way. A `Built` is never freed or made again while a merge reads it (`aheadWait` in `rebuild` and `reset`, as `brushlight::sync`). (b) `install` hands the nav note the piece's bounds from its model (built in world space from the same polygons: the same floats), not built again from its faces. |
| the waits | **Looked at, one fix tried and dropped (no gain).** With the commit down, the worst carve frame is a wait: the main thread stopping the pool's light work (`brushlight::sync`). Timed: the main thread wakes 0.01-0.17 ms after the slice returns, so it is the slice that takes long to stop, not the scheduler: 7 waits over 1 ms in a sweep of e1m1 (the bake's slices up to 3.0 ms, the relight's up to 3.3), 38 in vrstart's (bake up to 6.7, relight up to 4.9). Tried: the bake's luxel resumable between its lights, and the relight's slice looking at its stop between faces (`scratch/cf4/s3w_dropped.diff`; kit `scratch/carvefast4_s3w_dropped.diff`): wait worst 4.19, 2.15 -> 5.63, 3.30 ms (sweep), 6.12, 8.97 -> 6.42, 6.10 (vrstart): no gain, dropped. So the long stretch is neither; what is left unbroken in a slice is the bake's `beginFace` (`residualFor`: the face's fill, read and traced in one go) and `carveDelta`'s set-up for a face. The next step is a timer round those two, then making the one that shows resumable. |
| 6, 4b, 1b | **Not reached** (the budget went on 3 and the waits). 4b's finding, for whoever takes it: a group's Box3D pieces are keyed by their planes (`planesKey`), and a chunk the cut does not touch is made again with the same planes, so an in-place update that matches old and new pieces by key would keep nearly all of a body's shapes (a cut's 170 removes and 331 makes are mostly such chunks), not just halve the work. |

**Item 3, A B B A** (A = origin/next 9da02225db, B = s3):

| sweep e1m1, 40 spheres | A | B | |
|---|---|---|---|
| main-thread carve work, sum | 521, 513 ms | 394, 404 ms | **-23%** (12.9 -> 10.0 ms a sphere) |
| carve work in a frame: p99 | 2.42, 2.57 ms | 1.88, 1.83 ms | **-26%** |
| carve work in a frame: worst | 3.57, 3.49 ms | 3.24, 3.22 ms | -9%: no longer the commit but a wait (3.3-4.3 ms in three later runs of B), or a merge commit 1.4 + a body 1.9: **the worst frame is not down until the waits are** |
| ... cut (sum / worst frame) | 94.6 / 3.41, 95.3 / 3.49 | 54.4 / 1.30, 54.0 / 1.31 | **worst -62%** |
| ... merge | 135 / 2.40, 138 / 2.43 | 77.0 / 1.42, 78.4 / 1.36 | **worst -43%** |
| ... create | 13.8 / 1.38, 14.2 / 1.11 | 13.9 / 0.81, 13.1 / 0.98 | |
| ... wait | 69.0 / 3.32, 60.9 / 3.22 | 44.1 / 2.58, 49.3 / 2.54 | varies run to run (worst 2.2-4.2 ms in later runs of B) |
| those frames' CPU: p99 / worst | 4.22, 4.21 / 11.2, 10.5 ms | 3.70, 3.59 / 10.3, 9.95 ms | p99 -13% |
| pool: group / total | - / 6399, 6279 ms | 160, 165 / 6291, 6453 ms | 95 merges, 1.7 ms each |
| ten rockets: merge / cut / create (worst frame) | 2.35, 0.31 / 0.45, 0.50 / 2.15, 0.42 ms | 0.11, 0.10 / 0.31, 0.34 / 0.29, 0.35 ms | |
| sweep vrstart: merge / cut (sum / worst) | 7.0 / 0.49, 6.3 / 0.38; 7.1 / 0.71, 6.0 / 0.61 | 4.8 / 0.23, 4.9 / 0.28; 4.5 / 0.34, 4.7 / 0.34 | its worst frames are the waits (6-14 ms either side) |

The first half alone ((a), before the nav bounds): cut worst 3.34, 3.52 -> 1.73, 1.73 ms; merge 2.43, 2.55 -> 1.25,
1.25; p99 2.43, 2.51 -> 2.01, 1.94.

**Same result:** `vr_geomodx_test ahead on` ... `ahead` (the check: each model taken from the pool is also merged the
plain way and compared, array by array; each installed piece's bounds from its model against its faces'): sweep e1m1
95 models taken, 0 merged at the commit, 95 checked, 0 differed; 6681 bounds, 0 differed. worldrelight_test.sh runs
it in its vrstart sweep.

**What is left in the commit frame** (1.3 ms): the removes (0.4), the bakes queued for the installed pieces (0.2-0.4;
they could go through the frame's requeue loop under a budget), cells and entity (0.2), the surfaces' copy and the
group's entity. And outside it: the promote's last frame (1.7-1.9 ms: `geomod::stage`'s whole-map scans, and its
show's group remake, which could take a model merged ahead the same way), the body (1.9 ms: 4b), the waits.

**Quest estimate, updated.** The commit frame was the dropped frame of each commit (3.4-3.5 ms on the PC, 14-17 ms
there); at 1.3-1.4 ms on the PC it is **5-7 ms on the Quest**: inside a 72 Hz frame's slack, 4 times a crater. The
merge on the pool is 1.7 ms of one PC worker (7-9 ms of a Quest one) while the pieces' slots are written, and did not
delay the hole on the PC (11 server frames either way). What is left for the headset, in order: the waits (the PC's
3-7 ms are 12-30 ms there), the body's in-place update, the GLES band write.


## carvefast5 (2026-12-12): the waits were the OS, not the slice -- bounded; 4b done (the body in place); 6, 1b not reached

Branch `agent/carvefast5`. Harness: `scratch/cf5/` (`prof.sh`, `ab.sh`, `ab_lines.sh`: carvefast4's, plus the
`carveperf_put_off` line and `vr_geomodx_test body`; `diag*_edit.py`: the timers below, never committed). A B B A as
before: PC, ThinLTO, exclusive, real time, both runs shown; every run's `vr_geomod_net hash` equal (sweep e1m1
8b576f57 / 551, ten rockets 459a5c34 / 219, sweep vrstart b88f78fb / 487).

**Item A, what the wait was.** The two suspects were timed first (a mark at the end of each part of a slice; the time
a part ran on after the stop was asked, kept per part): neither. The part that ran past the stop was a different one
every time -- a luxel's point, one light's line, the sun's line, `candidates` (pure arithmetic, 1.2 ms) -- and often
two or three slices at once by the same amount. With the thread's cycle count read at each mark
(`QueryThreadCycleTime`): **every gap over 1 ms in a slice (193 in a sweep of vrstart, all 193) had 0.02-0.3 million
cycles in it: the worker thread was off its CPU for 1-8 ms in the middle of a trace**, usually coming back on another
core. The pool was not full (2-22 of 31 workers busy; the water mesh's parallelFor wakes up to 31 at once, a likely
cause of the preemptions). So no stop check inside a slice can shorten the wait -- which is why carvefast4's finer
stops changed nothing -- and the same will happen on any OS (the Quest's fewer cores more so).

| # | outcome |
|---|---|
| A | **Done (s1, b0ce0a7d8b + 93c9d49899): the main thread no longer waits for a slice that is not running.** `brushlight::trySync`: the bake's, the world relight's and the light grid's slices are asked to stop and given `vr_brush_sync_ms` (0.3 ms, a tunable) to; a job no worker has taken is run on the spot (it sees the stop), a running one is looked at until the bound (`jobs::doneBy`, `Future::readyOrRun`: never a blocking wait). If one is still running its stop stays asked and the caller leaves its change for the next frame: (a) the frame's light step (`brushes::frame`: slots, fades, rebakes queued, the relight's hand-over, the next slices) is skipped, unless a shown brush's slot is due this frame (then the old wait); (b) a crater's step that changes the brushes (`blastcarve::step`: stage, promote, and the merge / cut / settle once their pool job is done) waits a frame (`lightStopped`; a save's flush waits as before). The other `brushlight::sync` callers (tools, a client's replay, resets) wait as before. `vr_geomod_perf sum` prints `carveperf_put_off`: 28-48 light steps and 0-4 carve steps a sweep. |
| 4b | **Done (s2): a group's Box3D body is updated in place when a carve makes its model again; the `body` step -47% on e1m1.** The body is kept; the shapes of the pieces the model still has (matched by their planes' key, duplicates in order) stay with their contacts, the others' are destroyed (what rested on them woken), and a hull is asked for and a shape made only for a piece the body does not have (`updateMoverBody`, `forEachMoverPart`, `partHull`). Sweep e1m1: 115 bodies updated, 31698 shapes kept, 6078 made, 5557 destroyed. Two findings on the way: (1) with the keys taken from the model's parts and the hulls from `moverHulls`, one sliver without a hull put the two lists out of step and the body was made whole again -- all but 15 of the sweep's remakes, -5% only; the keys are now kept beside the hulls (`moverHullKeys`); (2) in place but still asking for the model's whole hull list (a clone a kept piece) the list was 33.7 of the update's 46.5 ms a sweep (the shapes: 6.7 made, 1.3 destroyed, 1.7 matching, 3.1 the mass) -- carvefast3 was right that the hulls matter, wrong that they were a small share. A Box3D shape copies its hull into the world's own database, so nothing here owns hulls by revision. |
| 6, 1b | **Not reached** (the budget went on A's diagnosis and 4b's two findings). |

| A B B A | A | B | |
|---|---|---|---|
| **s1** (A = origin/next de8a23ce8f), sweep e1m1: wait, sum / worst | 48.1 / 3.10, 71.5 / 4.76 ms | 25.3 / 0.36, 22.3 / 0.34 ms | **worst -91%** |
| ... carve work in a frame: p99 / worst | 1.93, 1.95 / 3.16, 4.81 ms | 1.84, 1.79 / 3.32, 3.01 ms | worst: no longer a wait but a merge commit 1.4 + a body 1.8 |
| ... main-thread carve work, sum | 398, 398 ms | 376, 343 ms | -10% |
| ten rockets: wait worst; carve p99 / worst | 6.76, 25.70; 1.54, 1.72 / 6.81, 25.76 ms | 0.30, 0.30; 0.57, 0.50 / 1.95, 1.95 ms | **worst -71% / -92%** (now the blast's plan, 1.7) |
| sweep vrstart: wait, sum / worst | 176 / 6.66, 182 / 12.02 ms | 61.8 / 0.38, 62.6 / 0.34 ms | **worst -95%** |
| ... carve p99 / worst; sum | 2.98, 2.58 / 6.69, 12.05; 482, 453 ms | 1.56, 1.59 / 2.84, 2.54; 334, 339 ms | **p99 -43%, worst -60%, sum -28%** |
| ... the hole, server frames at most (sweep / ten / vrstart) | 10, 11 / 75, 75 / 8, 7 | 12, 11 / 76, 74 / 8, 8 | a frame later at most |
| **s2** (A = s1), sweep e1m1: body, sum / worst | 74.6 / 1.94 ms | 39.6 / 1.56, 39.3 / 1.62 ms | **-47% / -18%** |
| ... carve p99 / worst; sum | 1.80, 1.82 / 3.31, 3.22; 384, 372 ms | 1.58, 1.60 / 2.92, 2.82; 336, 340 ms | **-12% / -12% / -11%** |
| ten rockets: body sum; carve worst | 2.32, 2.76; 1.96, 1.94 ms | 1.90, 2.16; 1.97, 2.03 ms | the same (the blast's plan) |
| sweep vrstart: body sum; carve p99 / worst | 4.98, 4.69; 1.69, 1.60 / 2.53, 3.10 ms | 3.98, 3.88; 1.74, 1.75 / 3.16, 2.69 ms | body -20%; the rest the same |

**origin/next to s2, the worst carve frame (`carveperf_worst`):** sweep e1m1 3.2-4.8 ms (a wait) -> 2.8-2.9 (merge
commit 1.3 + body 1.6); ten rockets 6.8-25.8 (a wait) -> 2.0 (the blast's plan 1.75); vrstart 6.7-12.1 (a wait) ->
2.5-3.2 (the relight's own main-thread step: `worldrelight::frame` inside the bake step, there before).

**Same result.** s1: the hashes; and `vr_geomodx_test late 1` (half of `trySync`'s answers made "still running", in a
fixed pseudo-random order) through vrstart's sweep in worldrelight_test.sh: 886 of 1727 stops put off, the same
pieces' hash as the sweep without, every brush's light as a full rebake gives it (0 of 496 differ), the groups'
models merged ahead the same. s2: `vr_geomodx_test body on` ... `body` in the same sweeps: each updated body's shapes
are as many as its model's pieces made the plain way and each has its piece's hull (49 bodies in vrstart's sweep, 0 wrong). What is not
the same as a body made anew: the order of the shapes in the body (kept ones first), so the order contacts are made
in, and a prop resting on a kept piece keeps its contact (it lost and remade it before).

**What is left** (PC, ms): on e1m1 the merge commit (1.3) and the body (1.6: `forEachPart` over a 650-piece group and
the keys' matching; the next step is to hand `updateMoverBody` the swap's removed and made pieces, not the whole
group) in one frame; on vrstart the relight's main-thread step (2.5-3.2: `worldrelight::frame`'s hand-over and
`apply` of a crater's surfaces in one frame, not budgeted); the blast's plan (1.75); the promote's last frame
(1.7-2.0). Then 6, 1b, 8-14 as before.

**Quest estimate, updated.** The waits were the largest hitch left: 3-12 ms on the PC at the OS's whim, and on the
Quest (fewer, slower cores, the same scheduler behaviour) likely whole dropped frames; they are now bounded at
`vr_brush_sync_ms` (0.3 ms) a stop, at the price of the light or the hole a frame later now and then. The body's
update: 1.9 -> 1.6 ms worst on the PC, **~6-8 ms on the Quest**, half the sum. Not measured on the headset.


## carvefast6 (2026-12-12): item 6 done (one commit fewer); the body lead measured and dropped; vrstart's relight frame was a first-time read; 1b not reached

Branch `agent/carvefast6`. Harness: `scratch/cf6/` (`prof.sh`, `ab.sh`, `lto_ab.sh`, `ab_lines.sh`, `tests.sh`,
`oldsave.sh`: carvefast5's, plus the relight's worst parts printed in each run, `vr_brush_bake_world_info`;
`diag*_edit.py`: the timers below, never committed). A B B A as before: PC, ThinLTO, exclusive, real time, both runs
shown.

| # | outcome |
|---|---|
| 6 | **Done (s1, 7346cba05b): a crater's cut and the merge of its pieces are one commit.** The pieces round the cut are gathered as a merge's while the pool solves the cut (`settleGather`, the frame after the cut's own gather: not in the merge's commit frame); once the cut is solved a second pool job puts the cut's pieces among them in place of their chunks, merges the list (`mergeSolve`, as before) and builds the model of each piece left (`settleSolve`); one swap then removes the chunks and the pieces merged away and makes the cut's pieces left and the grown ones (`settleSwap`, `settleCommit`). A piece the merge takes is never made; the group's model, its Box3D body, the cells and the light's marks run 3 times a crater, not 4. **What changed for others:** the ids (the cut's pieces take the lowest free ids after the merge, not before it) and the merge's order (the cut's pieces come after the pieces left, not by id): the same solid, other pieces -- fewer in the dense sweep (506 for 551), the same count elsewhere. The server records it as one geomod record (kind 5, `CutMerge`: a cut's parameters; `Recorder::cutMerge`) that a client replays with `blastcarve::cutMergeIn` (the same lists in the same order, the server's ids): `QVR_NET_VERSION` 62. The old kinds stay (a test's plain cut, the merge before the cut, a demo's). Saves hold pieces as they are: a save of before loads the same (below). |
| B, the body | **Measured, dropped unbuilt.** carvefast5's lead was to hand `updateMoverBody` the swap's removed and made pieces and skip the key match. Timed after s1 (sweep e1m1, 85 updates, 21.4 ms): the old keys' table 1.0, the walk of the model's pieces and their match 3.2, **the new pieces' hulls 11.0** (`partHull`: `b3CreateHull` on the main thread), their shapes 3.4, the destroys 0.6, the mass 2.2. The worst update (303 kept, 155 made, 104 gone; 0.99 ms): hulls 0.69, shapes 0.18, table and match 0.08. So skipping the match saves at most 4 of a sweep's 240 ms and 0.08 ms of the worst update: not built. The body's cost is the hulls of the pieces it has not seen: made on the pool with the pieces' models is the lead (below). |
| B, the relight | **Done another way (s2b, 7ed012fed5): vrstart's worst carve frame 2.6-2.8 -> 2.0-2.2 ms.** carvefast5 took that frame for the hand-over and `apply` of a crater's surfaces. Timed: the hand-over is 0.15-0.3 ms at its worst; the frame was the step before the gather -- 2.11 of 2.59 ms -- in the map's first carve: `brushlight::prepare` parsing the map's entities for its lights and `lightfixtures` finding every light-textured surface's fixture, both made at first use. A world that can be carved (`geomod::enabled`) now has both read in the relight's first frame, the map's start (`worldrelight` `frameBody`, `state.warmed`; `lightfixtures::prepare`). The same lists either way. **Tried first and taken out (s2, d3654a2c95, reverted):** the fixtures looked at again only in the cells that changed (their own `cells::Subscriber`): exact (100000 fixtures left alone worked out again in vrstart's sweep and 95000 in worldrelight_test: 0 wrong) but no gain -- the relight step 98.5, 103.4 -> 96.0, 94.6 ms a sweep, the worst frame the same: the scan of every fixture at each change is small. |
| 1b | **Not reached** (the budget went on 6, the two leads' timing and the dropped s2). |

**Item 6, A B B A** (A = origin/next 3b810f2bd1, B = s1):

| sweep e1m1, 40 spheres | A | B | |
|---|---|---|---|
| main-thread carve work, sum | 322, 338 ms | 232, 226 ms | **-31%** (8.2 -> 5.7 ms a sphere) |
| carve work in a frame: p99 | 1.60, 1.63 ms | 1.10, 1.10 ms | **-32%** |
| carve work in a frame: worst | 2.63, 3.11 ms | 2.60, 2.70 ms | the same: no longer a merge commit 1.2-1.5 + a body 1.4-1.6 but the promote's last frame 1.5-1.8 + the merge's gather 0.9-1.1 |
| ... merge (sum / worst frame) | 74.2 / 1.58, 76.0 / 1.54 | 49.1 / 1.13, 47.6 / 1.06 | -35% |
| ... cut | 54.2 / 1.28, 55.8 / 1.34 | 41.2 / 1.04, 41.6 / 1.07 | -25% |
| ... body | 37.7 / 1.41, 40.0 / 1.55 | 20.1 / 0.79, 20.3 / 0.85 | **-48% / -45%** |
| frames with carve work; those frames' CPU worst | 2394, 2485; 10.8, 10.3 ms | 1917, 1895; 4.2, 4.3 ms | |
| commits that remake a group (models merged ahead); bodies updated; shapes made | 95; 115; 6078 | 65; 85; 2590 | **4 -> 3 commits a crater** (the promote's show, the merge, the cut) |
| pool: merge / bake | 1894, 1867 / 4024, 3890 ms | 1505, 1336 / 2902, 2896 ms | fewer pieces to bake again |
| pieces at the end; hash | 551; 8b576f57 | 506; 53d18341 | the ids changed, the merge's order: fewer pieces |
| the hole, server frames at most (the last crater's) | 11, 11 (10, 11) | 15, 13 (11, 12) | the merge's solve is before the hole now; a server frame is 1/72 s: one later as a rule, up to 4 (56 ms) |
| ten rockets: sum; p99; worst | 38.8, 41.9; 0.54, 0.60; 1.95, 1.97 ms | 31.1, 31.2; 0.40, 0.37; 1.94, 1.95 ms | -23%; -32%; the same (the blast's plan); 219 pieces both, hole 74, 75 -> 69, 70 frames |
| sweep vrstart: sum; p99; worst | 333, 359; 1.66, 1.73; 2.63, 3.17 ms | 285, 306; 1.64, 1.72; 2.55, 2.83 ms | -15%; the same; the same (the relight: s2b); 487 pieces both, hole 7, 8 -> 9, 9 |

**The price of 6: the hole comes later.** A crater's steps run once a server frame (1/72 s). The cut was made the
frame after its gather; now that frame gathers the pieces round the cut and starts their merge, and the hole comes
when the merge is solved (15-20 ms of one pool thread in a wall carved to slivers, under 1 ms in a fresh wall): one
server frame later in a fresh wall (vrstart 7, 8 -> 9, 9), one to four in a dense one (sweep e1m1 11 -> 13-15 at
most: 14-56 ms on the PC; more on the Quest's slower cores, where that solve is 60-100 ms). The crater as a whole
ends sooner (a swap fewer to stage: ten queued rockets' last hole after 69-70 frames, was 74-75), so the drill's
next bore starts sooner. If the frame matters in a fresh wall: gather the pieces in the cut's own gather frame and
solve both in one pool job when the merge before the cut gathered few pieces (the gather is then small); in a dense
wall that gather is the 1 ms that was kept out of the merge's commit frame on purpose.

**s2b, A B B A** (A = s1, B = s2b): sweep vrstart worst carve frame 2.84, 2.61 -> 2.20, 1.97 ms; the relight step
(sum / worst) 106.4 / 2.84, 99.0 / 2.60 -> 94.4 / 1.59, 96.2 / 1.63; carve p99 1.78, 1.56 -> 1.50, 1.47; sum 304, 281
-> 274, 287 (the same). Ten rockets on e1m1: the same (30.8, 31.2 -> 31.6, 29.8 ms; worst the blast's plan).

**Same result.** s1: server and client the same in mp_geomod and mp_drill (every record replayed, 0 mismatches, the
same hash; the forced mismatch still answered with the pieces as they are); a save made by origin/next (ten rockets
on e1m1: 219 pieces, hash 459a5c34) loaded by s1: the same pieces and hash, ten more rockets carved on top (403
pieces), saved and loaded again the same (`scratch/cf6/oldsave.sh`); geomodsave's saves mid-crater hold it whole;
two PC runs of the xplat script equal (9 / 0). Against the xplat reference of before, e1m1's world hash differs as it
must (315 pieces both, 84 at other ids): **the Quest's reference needs a new run** (not done: no headset here). The
groups' models merged ahead and the bodies in place check the same (worldrelight_test: 0 differed, 0 wrong). s2b:
the lists are made by the same code, only earlier.

**What is left** (PC, ms; sweep e1m1 after s1, 240 a sweep):

- **The merge's gather: 39.6 of the merge step's 50.7 ms, 0.9-1.1 ms of the worst frame.** `mergeGather` calls
  `brushes::bounds` for each of ~245 candidates (their polygons built again), 80 times a sweep. A piece's bounds kept
  as doubles with its model (they are made from the same polygons: `install`'s float ones already are, carvefast4)
  would take most of it, and the cut's gather's too: about -16% of the sum and the worst frame to ~1.7.
- **The promote's last frame (1.5-1.85):** `geomod::stage`'s whole-map scans and the show's group remake (item 9;
  the model could be merged ahead as a swap's).
- **The body's hulls (11 of the body's 21 ms, 0.7 of its worst 1.0):** built on the pool with the made pieces' models
  and handed to `partHulls` at the commit.
- **vrstart's relight step: ~95 ms of 280, worst 1.6** (after s2b; not split further: its gather is 0.5 ms for 5130
  surfaces considered and 3402 queued, the rest of that frame is not timed yet).
- The blast's plan (1.75, ten rockets' worst). Then 1b, 8-14 as before.

**Quest estimate, updated.** A sphere into a carved wall: 5.7 ms of main-thread time on the PC (was 8.2) -> **23-28
ms on the Quest, under 1 ms a frame** over its frames; 3 commit frames a crater instead of 4, each 1.0-1.1 ms on the
PC (4-5 ms there), and a body update fewer. The map's first carve no longer reads the lights (a one-off 1 ms on the
PC, 4-5 ms there, moved to the map's start). Not measured on the headset.
