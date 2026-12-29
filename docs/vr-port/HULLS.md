# A smaller player hitbox on unmodified maps

How Quake VR moves the player and monsters with boxes narrower than Quake's, on maps as they are (no recompiling), with
Quake's collision speed and accuracy. For anyone who changes collision. The problem (the author's notes of 2026-09-29):
Quake's player box is 32x32x56 units, so you stop 16 units (0.6 m at Quake VR's scale) from every wall and ledge.

**What is in the game**: the player's box is 16 wide against walls and bodies, with a compiled hull (method A below),
and shots hit a 24-wide box; crouched and lying, the box is lower; monsters move at their own boxes' widths; gaps that
Quake's box never fit are closed at load. The per-map measurements and the first prototypes' walks are in
[archive/HULLS_LOG.md](archive/HULLS_LOG.md).

## Why Quake can't just use a smaller box

Quake never sweeps a box against the map. The map compiler (qbsp) builds three BSP trees for every map:

- **Hull 0**: the drawing tree. It holds the real walls, floors, water and sky. Traces through it are for points.
- **Hull 1**: every solid brush grown by a 32x32x56 box, then compiled into its own tree ("clipnodes").
- **Hull 2**: the same, grown by a 64x64x88 box (shamblers and other big monsters).

To move a box, the engine traces a single *point* (the box's corner-aligned origin) through the hull grown by that
box (`SV_HullForEntity`: width under 3 uses hull 0, up to 32 uses hull 1, larger uses hull 2). That is why collision
is so fast and so exact: a trace is one walk down a small tree. But it also means there are only those sizes. A 20-wide
box still uses hull 1.

Two more details matter for anything that replaces hull 1:

- **Clip brushes** (the `clip` texture) are in hulls 1 and 2 only. Hull 0 knows nothing about them. id's maps use them
  (below, hull 1 blocks moves that nothing in hull 0 blocks on 31 of the 32 maps). They smooth out stairs and trim,
  and block ledges.
- **Bevels.** Growing a brush by a box is only correct at slanted edges and corners if extra "bevel" planes are added
  (Quake 2's compiler adds them). Without them a box snags on invisible extensions of the brush's faces.

## The candidates

A was built on top of B's brushes and is the method in use. For each: correctness (sealed corners, bevels, slopes,
moving brush models), load-time cost, per-trace cost, memory, compatibility (saves, demos, network), and risk to QuakeC
and monster movement.

### A. Build a new clipping hull at map load

Rebuild the solid space of hull 0 as convex pieces, grow each by the new box (with bevels), and run qbsp's hull
compiler on the result at load time, into a new set of clipnodes (the BSP format even has an unused fourth hull slot,
`headnode[3]`).

- Correctness: as good as qbsp's own hull 1 (qbsp does exactly this). Sealed, because the input pieces tile the solid
  space exactly. Slopes and bevels as in qbsp. Moving brush models: each submodel's tree is built the same way.
  Clip brushes are missing (not in hull 0), so they need recovering from hull 1 (see B).
- Load time: the expensive part, a CSG and BSP build on thousands of pieces, for each width (measured: "Numbers").
  Changing the width means building again.
- Per trace: identical to Quake's (the same `SV_RecursiveHullCheck`).
- Memory: one more clipnode tree per width (hull 1 is some 20-40 KB on id's maps).
- Compatibility: nothing changes outside the engine's collision; saves and demos unaffected.
- Risk: the CSG's own numerical problems (qbsp's hulls have sticky spots and leaks of their own). Its
  input is exactly what B builds, so B is the first half of A.

### B. Box-against-brush collision, the brushes rebuilt from hull 0 (Quake 2 / Quake 3 style)

Walk hull 0's tree once at load, cutting a big box by each node's plane on the way down. What is left at each solid
(or sky) leaf is a convex brush. Add Quake 2's bevels (axial planes at its bounds, and planes through each slanted edge
that have the whole brush behind them). Then sweep any box against the brushes the way Quake 2's `CM_BoxTrace` does:
walk hull 0's tree with the box's extent, and clip the box against the brush of each solid leaf it reaches.

- Correctness: exact for any box. The solid leaves of a BSP tree tile the solid space with no gaps or overlaps, so
  corners are sealed; with the bevels, each brush is met exactly where the box meets it (Minkowski sum). Slopes: a
  brush face at any angle is a plane like any other; ground detection (`plane.normal[2] > 0.7`) works as before.
  Moving brush models: each submodel's brushes are built from its own head node; the sweep is done in its space, as
  Quake does (Quake doesn't rotate them either). Clip brushes: recovered from hull 1 (below). Quake's trace rules are
  kept: a box starting exactly on a surface is outside, moves stop 1/32 unit short, `allsolid` keeps fraction 1.
  One Quake 2 detail had to change (Quake 3 changed it too): a box starting less than 1/32 off a face and moving into
  it got a large negative fraction, missed the brush and ended up inside it by a hair; the random walk found it on a
  sloped wall in e4m3 (stuck for 11 frames). The fraction is clamped at 0 now.
- Load time: 2-13 ms for the brushes on id's maps, plus 6-86 ms for recovering clip brushes (mean 46 ms in all).
- Per trace: 1.3-1.4 times hull 1 (about 90 ns more: 330 ns against 238 ns on average, 32 maps). A player's frame does
  a few dozen traces, so a few microseconds a frame.
- Memory: 100-400 KB a map (planes, brushes, leaf tables).
- Compatibility: nothing is saved or sent. A save stores the same player box; demos record the results; clients
  don't predict in Quake, so network play follows the server's setting. One catch: a player standing where only the
  narrow box fits, when the setting is turned off (or the save is loaded without it), starts stuck; Quake's
  `SV_CheckStuck` nudges them out.
- Risk: floating-point seams between neighbouring brushes (Quake 2 and 3 live with the same, and the 1/32 back-off
  handles it); the clip brush recovery is a heuristic (below). QuakeC sees the same traces (only the
  world clipping is narrower).

### C. Point or capsule traces against hull 0, plus checks

Trace the box's centre (or several parallel lines at its corners and edges) through hull 0, or sweep a capsule.

- Correctness: poor. Lines miss anything thinner than their spacing (pillars, railings, ledge corners), so the box
  clips into geometry between them, and stepping and ground detection on ledges become unreliable. A capsule needs its
  own sweep against the map's planes, which needs the same expanded planes and bevels as B, so it is B with a rounder
  shape.
- Load time: none. Per trace: several hull-0 traces (hull 0's tree is about as big as hull 1's, so each costs about
  as much as a hull 1 trace).
- Not recommended.

### D. Fixed intermediate sizes built from the existing hulls

Only point, 32 and 64 exist exactly. A 20-wide hull can't be made by combining hull 0's and hull 1's results: neither
their union nor their intersection is the map grown by a 20 box. The one real option is to shrink hull 1: cut it into
its convex leaves (as in B) and move each leaf's faces inward by 6 units. That is only exact for a leaf that is a
whole grown brush. Where hull 1's leaves meet at an inside corner, shrinking each leaf leaves a strip between them
that is solid in truth: the box would sink into the wall at every inside corner (a fall-through risk on floors). I use
this shrinking only for clip brushes (below), where a small error is harmless. Hexen II and Half-Life have more
intermediate hulls, but only because their compilers build them into their own maps.

### E. What other engines and ports do

- **Quake 2 and Quake 3**: the compiler stores the brushes (with bevels) in the BSP, and the engine sweeps any box
  against them (`CM_BoxTrace`). Quake 3 can also sweep capsules. B is this, with the brushes rebuilt from hull 0.
- **Half-Life (GoldSrc)**: four precompiled hulls (point, standing 32x32x72, large 64x64x64, crouching 32x32x36).
  Same approach as Quake, more sizes, all compiled in.
- **Hexen II**: its BSP has room for 8 hulls and its compiler builds extra sizes (a crouch hull among them).
- **FTEQW**: reads a BSPX `BRUSHLIST` lump (ericw-tools' qbsp writes it with `-wrbrushes`) and then sweeps any box
  against brushes, Quake 2 style. That is the same as B, but needs the map recompiled.
- **DarkPlaces**: Quake 3 maps get brush collision; for Quake maps it has an experimental polygon collision option.
- **Rebuilding brushes from hull 0**: ericw-tools' `bsputil --decompile` and Quake 3's `bspc` (which converts Quake 1
  maps for bot navigation) do the same walk as B, cutting a box by the tree down to each leaf.

For Quake VR's own maps (vrclimb and so on) we could later read a `BRUSHLIST` lump when there is one (exact clip
brushes, no recovery) and fall back to the rebuild otherwise.

## Clip brushes

Hull 0 has no clip brushes, so its brushes alone would let the player through them. They are recovered from hull 1:
it cuts hull 1 into its convex solid leaves the same way, and a leaf where Quake's 32 box somewhere meets none of
hull 0's brushes (tested at its centre, near its corners, just inside each face that faces the open, and on a
lattice) is kept as a clip brush. It is kept as it is in hull 1 (already grown by the 32 box), and a narrower box meets
it shrunk on the faces that face the open, by the difference (6 units a side for a 20-wide box). A leaf that is only
partly clip is kept whole (harmless: the rest of it is inside real walls anyway).

This also picks up the places where qbsp's hull 1 is rounder than the exact shape at slanted corners, so those keep
Quake's slight rounding.

What is left: 0-26 random moves in 20000 per map (0.13% at worst, e4m2) still stop sooner in hull 1 than in the
rebuilt brushes, where a clip brush shares a leaf with real geometry and none of the samples found it. Worst case, the
player can get a few units further into a clip brush there than Quake allows. A fallback that would close it: when
hull 1 stops a move sooner at a spot where the 32 box meets no brush, take hull 1's answer (a second trace, about 250
ns, only while the player is 16 units or more from walls).

## In the game

**Every brush model** gets the narrow box: the world's submodels, and each external .bsp model (vrfiringrange's button
panels, id's ammo boxes) (its hull 0 walked into brushes the same way: a few brushes, well under a millisecond; its
leaves get their own range in the brush tables). Func_wall, doors, plats, trains, buttons and rotating brush models all
go through the same code (Quake doesn't turn brush models' collision, and neither does this).

**Against entities**, the player's box is narrowed too (`vr_hull_ent_width`, by default the same width), both ways:

- The player moving: its box against monsters, other players and other solid boxes (the explosive boxes, which are
  SOLID_BBOX, and anything else solid that isn't a brush model) is the narrow one.
- Them moving into the player: a monster's, another player's or a solid box's move (a body's move: a box, not a shot)
  meets the player's box narrowed, so the gap is the same whichever of you moves. Doors, lifts and trains pushing the
  player test the player's position with the narrow box already (`SV_TestEntityPosition` goes through `SV_Move`).
- Loose Box3D props (rocks, bricks, weapons on the floor) never block the player in Quake's movement (they are
  touchable, not solid); the player pushes them with a Box3D capsule of `vr_box3d_player_radius` (15 cm: about 8 units
  wide, already narrower than any of these boxes). It is on the new page as Prop Push Radius; not tied to the width.
- **What shots and missiles hit** on the player is its own width, `vr_hull_hit_width` (Width Shots Hit, 24 by default; 0
  Quake's 32): any move that isn't a body's (hitscan traces, missiles, grenades, gibs: points and MOVE_MISSILE) meets
  the player's box narrowed to it about its centre, its height kept (`hull::hitBox`, `SV_ClipMoveToBoxEntityQVR`). The
  author: "still a bit of leniency for enemies to hit you". What doesn't use it: monsters' melee (id's `ai_melee`, the
  dog's bite, the ogre's chainsaw, the fiend's claws: distances between origins, 60 or 100 units), splash damage
  (`T_RadiusDamage`: the distance to the box's centre, and `CanDamage`'s nomonsters traces), monsters' sight (`visible`:
  nomonsters) and range checks (origins), and their pathing (`SV_CloseEnough` compares the goal's `absmin`/`absmax`,
  which stay Quake's 32 box). `CheckAttack`'s traceline (a monster's eye to the player's, which must hit the player)
  ends at the box's centre line, inside any width. A fiend's leap is a body's move (the entity width). What the player
  touches (items, triggers: its own `absmin`/`absmax`) stays Quake's 32 box.

**Keep the width against walls and against bodies the same.** With 16 against walls and 32 against monsters, the box
reaches 8 units further than its world clipping, through grates and thin trims, into a monster standing behind them.

**Method A, the compiled hull** (the only one since 2026-10-16: `vr_hull_method` and B's move path retired, B's sweep
kept for the portals' clipping and `vr_hull_bench`; archive/ROUND22.md, "A/B switches removed"): the same brushes as B (hull 0's, with Quake 2's
bevels, and the recovered clip brushes), each grown by the box (its planes moved out by the box's reach: with the
bevels, exactly the brush's Minkowski sum with the box), then compiled into a BSP tree of Quake's own clipnodes and
planes, as qbsp compiles hull 1: the grown brushes' faces are the splitting planes (qbsp3's choice: the plane most
pieces lie on and that splits fewest, axial first); a leaf is solid where one grown brush fills it (every face of that
brush already split on), empty where none reaches. It is traced by Quake's own `SV_RecursiveHullCheck`, as hull 1 is,
in the box centre's space. Each brush model gets its own tree (external ones on first use); the world's is compiled
with the map, and again when the width changes (a hitch of 30-170 ms, once). One build bug found and fixed on the way: a
face lying on a splitting plane goes to both sides of the split, and on the side the piece is not on it made a flat
"piece" that counted as filling its leaf (a solid leaf out in the open, found by the bench at 1% of moves): pieces
reaching less than 0.01 units past the plane are dropped now.

A and B agree on 99.99% of moves (the rest are grazing contacts, which Quake's hull traces have too: A at 32 wide
against hull 1 disagree on 0.07%, mostly clip brushes). A is a little faster per trace (251 ns against B's 276, hull 1
238), costs about 90 ms more at load (mean; 170 at most, e2m2) and 165 KB (mean). A is the method in use because the
author expects it to be more robust for Quake 1: it is Quake's own trace, with its behaviour on edges, corners and
`startsolid`.

**Settings**: **Advanced Settings > Movement > Player Hitbox** (and a link from Debug > Tests):

| Setting | cvar | Default | What |
|---|---|---|---|
| Width Against Walls | `vr_hull_width` | 16 | 0 Quake's 32, 8, 12, 16, 20, 24, 28, 32: against the world and brush models |
| Doors, Lifts and Walls Too | `vr_hull_brushmodels` | 1 | off: brush models other than the world meet Quake's box |
| Width Against Them | `vr_hull_ent_width` | -1 (Same as Walls) | 0 Quake's 32, or 8-32: against monsters, players, solid boxes |
| Width Shots Hit | `vr_hull_hit_width` | 24 | 0 Quake's 32, or 8-28: the box shots and missiles hit |
| Height Shots Hit: Your Head's | `vr_hull_hit_head` | 1 | the height of that box follows your head |
| Prop Push Radius | `vr_box3d_player_radius` | 15 cm | the Box3D capsule that pushes loose props |

Plus Hitbox Stats, Hitbox Approach and Random Walk (60 s) on the page, and Bench and Probe on Debug > Tests.

Files: `Quake/vr/vr_hull.cpp` and `.hpp` (the brushes, the compiled trees, the test aids), `Quake/world.c`
(`SV_ClipMoveToEntityQVR`, `SV_ClipMoveToBoxEntityQVR`, `moveclip_t`'s narrow boxes), `Quake/vr/vr_api.h`,
`vr_cvars.inc`, `vr_menu.cpp` (Movement > Player Hitbox), `vr_trace.cpp` (lean), `vr_physics.cpp` and `vr_progs.cpp`
(hooks).

Test aids (Debug > Tests; the approach and the walk also on the page):

- `vr_hull_stats`: the map's brushes, clip brushes, brush models (external ones), the compiled hull, memory, times.
- `vr_hull_bench [moves] [width]`: random moves through hull 1, B at 32 and at the width, and A at 32 and at the width
  (each compiled fresh and timed): times per trace, build times, memory, and where they disagree.
- `vr_hull_approach [classname [n]]`: how close the player's box gets, through `SV_Move` as play moves it: with no
  argument, from where you stand in 8 directions to what the box meets; with a classname (`door`, `plat`, `func_wall`,
  `monster_army`, `misc_explobox`, ...), round the n-th such entity from 8 directions, and for a monster also the
  monster moved into the player. It prints the gap from the player's centre to the surface (Quake: 16; the width's
  half: 8 at 16; 11.3 at 45 degrees, the box's corner).
- `vr_hull_probe`: which brush the narrow box is in and by how much, and whether the compiled hull is solid there.
- `vr_hull_walktest <seconds> [seed]`: the random walk (with `god; notarget`); the level's exits closed meanwhile.

### Kept for a reload of the same map (`vr_hull_keep`, 2026-10-06)

The map's brushes and compiled hulls (the player's and the monsters' trees) are kept in memory when the map is left,
under a hash of the world's content, and a load whose world hashes the same gets them back instead of building them: a
death's reload (`restart`, the autosave's `load`), a changelevel back, the same map again (warden's `restart` 2.1 s to
0.4 s, ad_grendel's 1.3 s to 0.3 s). `vr_hull_keep` (default 1, Debug > Keep Hitboxes for Reloads) is how many maps are
kept; 0 is off. A width changed in between is compiled again; external `.bsp` models' brushes and trees are made again.
`vr_hull_keeptest` rebuilds everything from scratch and checks the hashes match.

### Kept on disk (`vr_hull_cache`, 2026-10-07)

The world's compiled trees that took 25 ms or more to build (250 until loadprof) are also written to
`<gamedir>/cache/hulls/<build>/<world>_<box>.hul` (<world>: `keyOf`, the world's content; <box>: the tree's half size;
<build>: vr_hull.cpp's compile time, so changed code never reads an old tree) and read at the next load of the same
map in any session instead of being compiled: vrstart's (then vrstart2) cold start 10.4 s to 1.3 s (four trees of 1.2-1.4 million
nodes, 24 ms each to read, 105 MB on disk). A file is checked as it is read (magic, version, world, box, sizes, every
node's numbers, a sum of its bytes); one amiss is compiled again and written over. 1 GB budget, oldest files first.
The build itself (2026-10-10, archive/ROUND21.md "Map and game loading"): units of 512 pieces or more are split past the top's
10 levels (down to 24 more, keeping no input: a failed check redoes the nearest unit that kept one), a cut's faces are
split once for both sides, pieces left whole by a split keep their bounds, a piece all on one side of an axial plane
skips the per-point pass: vrstart's seven trees 10.5 s to 3.3 s waited (the same trees, hashed).
`vr_hull_cache` (default 1; Debug > Tests, Hitboxes on Disk): 0 off, 2 read, then compiled anyway and compared
(`vr_hull_stats` prints the counts). Details: archive/ROUND21.md, "vrstart2's load".

## Numbers

Means over the 32 id1 maps (the tables a map at a time are in the log):

| | Load | Trace | Agreement |
|---|---|---|---|
| Quake's hull 1 (32) | - | 238 ns | - |
| B at 16, the brush sweep | 46 ms | 276 ns | with A 99.99% of moves |
| A at 16, the compiled hull | 90 ms more (170 at most) and 165 KB | 251 ns | A at 32 with hull 1 99.93%, mostly clip brushes |

- Random walks at 32, 20 and 16 wide (`vr_hull_walktest`, 90 s on each of 7 maps): never stuck, embedded or outside the
  map.
- The gap from the player's centre to a wall, door, button, monster or explosive box is 8 units at 16 wide, from every
  side, where Quake's is 16. Items are still touched at 16.
- The server's traces took 0.015 ms a frame against 0.012 with hull 1.

## What was decided

1. **Width**: 16 (20 was the first suggestion). It puts you 0.3 m from walls and fits 16-unit gaps; those Quake's box
   never passed are closed ("Holes").
2. **Height**: 56 standing; lower when crouched or lying.
3. **Against bodies**: the same width, both ways. Shots and missiles hit a 24-wide box; melee and splash go by distance;
   item pickups keep Quake's 32 box.
4. **Clip brushes**: the recovery's small residue is accepted.
5. **Monsters**: their own boxes' widths, a setting for each class.
6. **Method**: A, the compiled hull: it is Quake's own trace.

## Crouching

The author's note (2026-10-08): crouching in real life should get you through a small teleporter and any low opening.
Crouched, the box is lower: the same compiled-hull machinery as the width, with boxes of a few fixed heights, each
compiled at the map's load beside the standing one.

- **When.** Each client move (`vr_server.cpp`) measures your eyes over your feet (the headset; standing, the mock's 1.7 m
  is 55.5 units, 1.3 m 42.9, 1.0 m 33.5). Your eyes under one of the crouched heights (the lowest `vr_crouch_height`, 36;
  then every `vr_crouch_step`, 8, up to 52: 36, 44, 52), your box is the lowest of them over your eyes; over all of
  them, standing (56). A box only as tall as your eyes, not your head: in a 40-high tunnel your eyes are under its
  ceiling, the top of your head at most 5 units into it.
- **Standing up.** Lower boxes are taken at once (they fit wherever a taller one does). Rising (eyes 2 units past your
  box's top), the standing box is tried where you are (`SV_Move`: the map and bodies), else the tallest crouched box
  that fits; if none fits you keep yours: standing up under the tunnel you stay at 36 until you walk out. Halfway into
  a 48-high teleporter, standing up gives the 44 box (the opening's room), not the standing one.
- **What it changes.** Your box against the map and brush models (`moveBox`, Quake's 32 width with `vr_hull_width` 0),
  against monsters, players and solid boxes both ways (`entBox`, `touchBox`), and what shots and missiles hit (`hitBox`:
  no higher than the crouched box, besides your head, `vr_hull_hit_head`); the client's lean recentring
  (`playerBoxFits`), and a teleporter's crossing (`vr_portals.cpp` takes your box from `moveBox`). Triggers and items
  still touch Quake's box (`absmin`/`absmax`), and monsters' sight looks at your real eyes (`vr_crouch_sight` 1; 0: at
  Quake's eye height, `view_ofs`).
- **Monsters' aim.** QuakeC sees it as `.vrbits0` bit 23 (`QVR_VRBITS0_CROUCHED`). Their bullets (`VR_Crate_ShotAim`)
  aim no higher than 60% of the lowest crouched height over your feet (21.6 units: Quake's aim at your origin passes
  you at 35.7 from a grunt 250 units away): behind waist-high cover the bullets hit the cover. Missiles aim at your
  origin as in Quake (24 over your feet: inside every crouched box).
- **Cost.** Three more trees a map at load on the worker pool (e2m2: 25-31 ms each, 428 KB each), kept for reloads and
  on disk like the monsters' (listed by `vr_hull_stats` among them: 16x36, 16x44, 16x52). A move's crouch check is a
  comparison; an `SV_Move` only on the frames you rise.

Settings (Movement > Player Hitbox > Crouching):

| Setting | cvar | Default | What |
|---|---|---|---|
| Lowest Crouched Height | `vr_crouch_height` | 36 | 24-52 units |
| Heights Above It | `vr_crouch_step` | 8 | 0 (that one only), 4, 8, 12 |
| Crouch Status | `vr_crouch_status` | | your eyes' height, your box's (0 standing), whether you could stand |

**Lying down** (`vr_prone`, 2026-11-07; archive/ROUND24.md, "Lying down and crawling"): your eyes under `vr_prone_eye`
(18) over your feet, the box is `vr_prone_height` (16) and stays so until your eyes are 2 over it *and* the lowest
crouched box fits (then the crouch's own rise). The same `crouchBox` slot, so moveBox, entBox, touchBox, hitBox and the
trees (one extra size) follow; QC sees `.vr_prone` (no jumps). Settings: Player Hitbox > Lying Down; `vr_prone_status`;
test `Misc/quakevr/prone_test.py <agent>`.

Tests: `Misc/quakevr/teleporters/crouch_test.sh <agent>` in vrteleporters' crouching room (east of the hub: a 40-high
tunnel, a 48-high gap, cover 32 and 48 high, a 48x48 teleporter pair); `vr_crouch_test <n>` (Debug > Tests > Crouch
Shots, `vr_crouch_test.cpp`): a grunt ahead fires n bullets as it aims them.

## Monsters

The author (2026-09-30): "smaller hitboxes also for the enemies so that they actually match their models a bit
better. Right now they're quite large."

### Which of a monster's boxes matters where

| What | The box it uses |
|---|---|
| Walking, stepping, falling, `droptofloor`, doors and lifts pushing it (against the map and brush models) | Quake's clipping hull for its width (`SV_HullForEntity`): hull 1 (32 wide, 56 tall) up to 32 wide, else hull 2 (64 wide, 88 tall), whatever its own box |
| Ledges (`SV_CheckBottom`: every corner over ground) | its own box's corners |
| Bodies: you, other monsters, solid boxes | its own box (`SV_HullForBox`); yours narrowed (Width Against Them) |
| Your shots, missiles, grenades, melee, shoves, thrown props | its model as drawn (always; a monster without a Quake .mdl: its box): the box is only the broad phase |
| Splash damage, the headbutt, telefrags, the power shield, Box3D's own prop contacts | the box (or its centre): see "What shots still hit by box" |
| Pathing (`SV_CloseEnough`), its melee and ranges | its `absmin`/`absmax`; the distance between origins |

Quake VR's QC (from the original port) already gives most monsters boxes narrower than id's, but Quake still moves
them against the map with hull 1 or 2, so the box and the width against walls disagree:

| Class | Its box (wide x tall) | Quake moves it with | Model footprint* |
|---|---|---|---|
| Grunt, Knight, Death Knight, Rottweiler, Scrag, Spawn | 24 x 40-66 | 32 x 56 | 29 / 31 / 37 / 56 / 64 / 59 |
| Enforcer | 28 x 52 | 32 x 56 | 34 |
| Zombie, Fiend, Rotfish | 32 x 64 / 48 / 48 | 32 x 56 | 19 / 56 / 45 |
| Ogre | 40 x 62 | 64 x 88 (its feet 2 units lower: its box starts at -22, hull 2 at -24) | 50 |
| Vore, Shambler | 64 x 88 | 64 x 88 | 43 / 101 |

\* Twice the distance (along x or y) within which 90% of the stand, walk and run frames' vertices lie (id1's
`progs/*.mdl`). A dog and a fiend are long (their boxes are their bodies' widths); a shambler's arms reach far out. So
"their own box" is the width to match: it is what you and your shots already meet (the model on top), only the walls
didn't. "Quite large" was mostly the width against walls: an ogre kept 32 units from a wall when its box is 20 from its
centre (and drawn narrower still), a grunt or a knight 16 instead of 12.

### What it does (`vr_mhull`, Movement > Monster Hitbox, on by default since 2026-09-30)

With Narrower Monsters on, a monster of a known class (id1's 13, by classname; alive: `SOLID_SLIDEBOX`) moves against
the map and brush models with a compiled hull (method A, the player's machinery) of its class's width, Quake's hull
height kept (56 for hull 1's, 88 for hull 2's), from its box's feet. A class's width (`vr_mhull_<class>`): -1 **Its Box**
(the default), 0 Quake's hull, or 16-56 (below Quake's width). A width narrower than its own box also meets bodies both
ways (`vr_mhull_ents`, 1) and takes `SV_CheckBottom`'s corners (`vr_mhull_ledges`, 1); at Its Box those two change
nothing. The hulls for the sizes the level's monsters ask for are compiled when the map loads (and when a setting
changes), one per size, shared with the player's when the size is the same: Its Box makes three at most on id's maps
(24 x 56, 28 x 56 for the enforcer, 40 x 88 for the ogre). `vr_mhull_reset` (All Match Their Boxes) sets every class
back to Its Box.

A size first met in play (no monster of it at the load: AD's delayed and triggered spawns, the test spawner) is compiled
on the pool (`vr_hull_async`, 1; 2026-10-20): read from the disk cache or compiled and written there, then the brush
models live edicts can meet, one size at a time (a big map's compile holds over a GB). Until its tree is ready the
monster moves with Quake's own hull (1 or 2: wider, as tall from the same feet, so wherever it stands then is free for
its narrower box too); `developer 1` prints `hull: 40x88 ready in play ...`. Before, the first move compiled it in the
frame: ad_tears' 40 x 88 and 28 x 56 stalled the game 1.4-2.1 s each. Off (0): that again.

**A brush model without a tree** (fightstalls, 2026-12-23): the trees hold only the brush models that something solid used
when they were made. One made solid later (ad_tears' `*754` and `*756`, big `func_wall`s its last fight switches on; an
item's or a prop's box) got its tree from the first move that met it, in that frame: 4 s on a Quest 3. Now that tree is made
alone on the pool (`startModelTree`, one job at a time as above), and until it is ready the box is swept through the
model's brushes (`sweepModel`, the sweep of method B): the same answer (`vr_hull_preloadtest` counts the moves where the
two differ), so nothing is stopped or let through by the change over, for the player's box as for a monster's. A sweep of
those walls takes about 8 us where their tree takes 1. `vr_hull_stats` prints the sweeps and these trees (`swept`,
`model_trees`). A remote client's map, asked by its prediction, gets its tree the same way. The brushes of every brush model the map loaded are added at the load (`addLoadedModels`); one first met
while a job runs is met with Quake's hull until the job ends (`subOf`). In a repeatable game (`srvrandom::repeatable`: a
named server seed, or `vr_fixed_frames`) and with `vr_hull_async` 0 both are made at once as before, the frame waiting
(`madeAtOnce`): sweep and tree differ now and then, and when a job ends is the machine's.

**After the load** (`vr_hull_defer`, 1; Debug > Tests, "Monster Hitbox Builds"; loadprof2 2026-11-25, hullwait
2026-11-26): a map load waits for the map's brushes and the player's boxes' trees (standing, crouched, lying: posted
together at beforeLoad, built at once on the pool within `vr_hull_build_mb`); the monsters' sizes (those the spawned map
asked for) are then made the same way, in one job on the pool, one after another, each usable as soon as it is made,
monsters moving with Quake's hull meanwhile (as above). A player's box is never in a job, so play never waits for a tree
(loadprof2 deferred the crouched and lying ones too: a crouch right after a cold load waited for its tree, 8.6 s on a
Quest 3's ad_sepulcher; the author's call: a pause in play is worse than a longer load). `developer 1`'s `hull: a 16x36
trace waited ...` stays as the guard. While a load waits a second or more, the loading panel (headset and window,
`vr_load_panel`) shows what is being built ("Building collision for crouching (3 of 6)") and a bar driven by the builds'
own progress (each tree's brushes grown, then its top's units built, each worth its share of the split). Off (0): the
monsters' trees waited for by the load too.

Files: `vr_hull.cpp` (the classes, `monsterWidth`, `moveBox`/`entBox`/`touchBox`/`footprint`, the trees by size,
`vr_mhull_walktest`), `sv_move.c` (`SV_CheckBottom`: `VR_HullFootprint`),
`vr_cvars.inc`, `vr_menu.cpp` (Movement > Monster Hitbox, also linked from Debug > Tests).

### A compiled hull bug found on the way (the player's hull too)

The first walks at Its Box had knights on e1m4 "in solid" the whole time. The 24-wide hull had a solid leaf out in the
open: a piece of a recovered clip brush lost its last bounding face to the build's epsilon and ran on to the end of the
bogus winding, so the leaf it ended in was taken as filled. It hit the player's hull the same way at 24 wide:
`vr_hull_bench` on e1m4 at 24 found 3126 of 20000 moves starting solid where the brush sweep had none (84.45%
agreement). Three fixes in the build (`TreeBuilder`, `splitPoly`): a piece reaching out of its brush's padded bounds is
cut by those bounds again, as live faces (1 piece on e1m4 at 24); a face lost to the epsilon on both sides of a split is
kept (without a winding) on both; a face kept without a winding still counts as not yet split on. After: A against B on
all 32 id maps, 20000 moves each, at 8, 12, 16, 20, 24 and 28 wide: no start-solid differences anywhere, 99.94-100%
agreement (the rest grazing contacts, as before); at 16 (the player's default) the counts are the same as before the
fix. `vr_hull_leafdebug [entity]` (Debug > Tests: Hitbox Leaf) compiles the hull again and describes the solid leaf at
that box's centre (the piece, its brush); `vr_hull_probe [entity]` takes a monster too.

### What shots still hit by box

Every player weapon, missile (FLYMISSILE and BOUNCE: nails, rockets, grenades, the hook, thrown weapons and props),
melee blow and shove meets the model. What doesn't: splash damage (`T_RadiusDamage`, the distance to the box's centre;
`CanDamage`'s rays to the origin), the headbutt (`client.cpp`: `findradius` 30 around the head, loose on purpose),
the Hipnotic proximity grenade (MOVETYPE_TOSS: `VR_HitModelMoveFlags` lets only FLYMISSILE and BOUNCE through, and
letting TOSS through would also switch explosive boxes and grabbable weapons, which are TOSS bounding boxes), Box3D's
own contact reports for flung props (`vr_box3d.cpp`: a convex hull of the monster's first frame, turned by yaw),
Mjolnir's chain lightning choosing its target by box, telefrags and the power shield (by design). Made precise now
(cheap): striking a corpse with a hand or what it holds (`VR_Corpse_StrikeFrame`, `combat.cpp`: its two traces take
### Numbers

On 24 id maps (`vr_mhull_walktest`; Quake's hulls against "Its Box"), monsters sent to random spots reached 68% of them
where Quake's hulls gave 65%, were stuck 11% less often and dropped off ledges about as often (612 against 656).
Patrolling on their own AI, every class reached the same corners. The hulls took 186 ms to compile on average when a map
loads (361 at most) and 312 KB. Narrower widths (16 and 32) also walked well, but put half of a dog's or a fiend's body
into walls. The table is in the log. The height is kept at Quake's 56 and 88, because maps were made for them.

## Holes: gaps Quake's box never fit, closed at load (`vr_hull_holes`, 2026-11-21)

The author's note (2026-11-21): grates, gates, pillars and lifts let the player and monsters pass or fall through since
the boxes got narrower. The compiled hulls are exact for the narrower box, so a 16-wide box really does fit between bars
24 apart, where Quake's 32 box never did. `Quake/vr/vr_hull_holes.cpp` (`addHoles`, run at the end of `build`) adds
invisible blocker brushes there. They go into the compiled trees only: hull 0, shots, sight, drawing and the navmesh
input don't have them.

- **Where.** Two solids face each other along x or y with less than 32 units between them on the same line. No 32-wide
  box, whatever its height, can hold a point of that line between them, so Quake's box was never there, and a blocker
  there changes nothing that Quake allowed. The blocker is the space between the two faces. For convex brushes the gap
  is a convex function of where the line is, so a cell whose four corner lines all have a gap under 32 has one
  everywhere inside it. Slanted faces are cut into cells (at most 64 tests a pair, 2 units at the least). Gaps under 8
  (`minWidth`, the narrowest compiled box) are left open, since no box gets into them.
- **Which pairs.** The world's own brushes; each solid `func_*` model's own (a gate's bars, a func_wall grate: the
  blockers move with it); and the world against brush models that stay or travel a line. A func_wall without a
  targetname is used as itself. A func_door's or func_plat's whole travel (from the entity string: QC's lip, height
  and movedir rules) is used as one box. func_trains get their own gaps only. A model with an origin key is skipped.
- **Kept out.** A blocker wholly inside solid. A blocker that Quake's box could reach into by more than 2 units
  somewhere it fits in hull 1 (the world's, or the model's own; clip brushes and all). Every centre of such a box is
  tested at once: that box of centres goes down hull 1's tree, and if it meets any empty leaf the blocker is dropped.
  This errs toward dropping, since a leaf met only past its corners counts too. The test is needed because hull 0 has
  solids that hull 1 doesn't (detail brushes compiled without collision, as in Arcane Dimensions). Duplicates are
  dropped, and boxes side by side with the same cross-section are merged.
- **Cost and caching.** The search runs on the pool (`hull holes` site), over a 64-unit grid of the solids over x
  and y; the checks and the brush models run on it too. The blockers are part of the map's brushes, so
  they are kept for a reload (`vr_hull_keep`) and are inside the disk-cached trees. `keyOf` mixes in `holesKey` (the
  settings and the entity string).
- **Setting.** Movement > Player Hitbox > Close Gaps Quake's Box Never Fit (`vr_hull_holes`, 1). It takes effect at the
  next map load.
- **Debug view.** Debug > Show Gap Blockers (`vr_hull_holes_show`; `vr_hull_holes_show_range` 1024) draws them
  round you as translucent boxes: the world's cyan, between the world and a brush model yellow, a brush model's own
  magenta (where it is now), and the ones dropped because Quake's box reaches them red. The counts float in front of
  you. Scene `brushholes_show`. Since holes2 the world's over a fall are green, and the diagonal ones are drawn turned.
- **Four more searches** (holes2, 2026-11-22; the author: "a few that I can still fall through"); every blocker they add
  is kept only where hull 1 shows Quake's box can't reach into it (the drop test above, now "Quake's box less the reach
  on every side meets the blocker", the same shape the census tests):
  - *Diagonals* (`vr_hull_holes_diag` 1): between two upright prisms with a face turned in x and y (slanted bars,
    turned grates, a round hole's wedges, a turned wall; not rocks' or arches' pieces), along both 45-degree lines,
    under 45.25 (32 x 1.414: for parallel faces at any angle that is exactly where Quake's box stops fitting). The
    blocker is the turned box between the faces (`emitTilt`: its six faces, then its bounds as axial bevels).
  - *Two brush models* (`vr_hull_holes_models` 1): two func_walls, a func_wall and a door's or lift's travel, two
    travels: their gaps go into the world's tree like the world's against a model (never wider than 32).
  - *Seen from above* (`vr_hull_holes_vert` 1): two thin solids (16 or less in z) at different heights, closer in z
    than Quake's box is tall, whose outlines from above face each other with a gap under the limit (a louvred grate):
    the blocker at the lower one's height. Kept only over a fall (nothing under it for 104: Quake's box and its jump)
    with the way down open (nothing over it for 66) and where Quake's box *standing* (its bottom no lower than the
    blocker's, less the reach) can't reach into it: one hanging under a grate over a pit can't be there to stand.
  - *Wide* (`vr_hull_holes_wide` 48): the same for the world's thin solids' gaps along x or y from the limit up to 48
    (a gap Quake's box only can't pass for its shape).
  The world's blockers are [line test][diagonal][over a fall][with brush models] (`SubModel::standHoles`).
- **Settings** (all at the next map load, or Rebuild Gap Blockers Now: `vr_hull_holes_rebuild` saves the game as
  `holes_rebuild` and loads it, one player only): `vr_hull_holes_max` 32 (wider kept only where hull 1 says so; with
  brush models never past 32), `vr_hull_holes_min` 8, `vr_hull_holes_wide` 48, `vr_hull_holes_diag`, `_models`,
  `_vert` 1 (Movement > Player Hitbox); `vr_hull_holes_cells` 64 (tests a slanted pair), `vr_hull_holes_cell` 2,
  `vr_hull_holes_reach` 2 (Debug, beside Show Gap Blockers).
- **Report a miss:** Debug > Print My Position (`viewpos`) gives the place.
- **Aids.** On Debug > Tests > Player Hitbox:
  - `vr_hull_holes_census`: counts, time, and whether Quake's box reaches into any of the world's own blockers on a
    17-point-a-side lattice. Its `HOLECENSUS|...` line has the same numbers.
  - `vr_hull_holes_near [radius]`: lists the blockers near you.
  - `vr_hull_holes_test`: the test map, below.
- **Test map.** `maps/vrbrushholes` (`Misc/quakevr/make_vrbrushholes_map.py`) has a grate over a pit, a bar gate (a
  shut func_door), a lift held up with 20-unit slots, and a row of pillars; since holes2 also a diagonal grate (bars
  turned 45 degrees, 30 apart across them: 42 along x and y), a louvred grate (bars at z -8..0 with 48-unit gaps, one
  at z -16..-8 under each: 20 from above) and two func_walls 24 apart. Its scenes are `brushholes_grate`,
  `_gate`, `_lift`, `_pillars`, `_diag`, `_louvre` and `_walls`. `vr_hull_holes_test` has 27 checks (on and off);
  since backlog1122 it also has Quoth start's drain copied (the `drain` checks: a frame round a 32 x 32 hole).
- **A hole exactly Quake's box's width** (2026-11-22). In Quoth's `start` (-0.2, 2273.8, -392) the author fell through a
  ground decoration, a frame of 8-wide bars round a 32 x 32 hole over a 16-high pit. Two misses: the line test took gaps
  *under* the limit (32), so a gap of exactly 32 was never a blocker, though Quake's box only bridges it (hull 1 is
  solid there, the clip brush recovery didn't fill it); and at a wider limit (46) the hole's blocker was merged with a
  neighbour's that Quake's box reaches, and the merged box was dropped whole. Now a model's own gaps count up to the
  limit itself (hull 1's check as before; with brush models still under 32, the line test alone there), and a dropped
  merged box is put back as its pieces, each checked on its own and the kept ones merged again (`splitDropped`).
- **A lift's corner, and doors' blockers** (2026-11-22). On vrbrushholes (580, 36) the lift's
  slots east and north were each blocked, but the 20 x 20 square between them was not (no pair faces across it: the
  plat's corner is diagonal to the shaft's) and a 16 box fell down there. A blocker is space no point of Quake's box
  was ever in, so it can count as a solid: `crossCorners` pairs each blocker with a brush model with the solids near
  it (both ways, along x and y; the line test alone, as those pairs) and adds the gaps under the limit. On
  DM1 (431.5, 1344) the grate's two middle bars are func_doors that sink into the floor, and their blockers were
  found against each door's whole travel as a box, in the world's tree, so they stayed standing in the opened way.
  Now a door's pairs use its closed box and their blockers go in the door's own tree (`Solid::attach`), moving with
  it; lifts keep their whole travel (the shaft's slots stay shut wherever the plat is). `vr_hull_holes_test` has a
  lift-corner check (29 on and off) and, on dm1, the grate shut and opened (`brushholes_dm1`).

Census (`vr_hull_cache 0`, a low-impact run, so the times are rough):

| Maps | World blockers (own / with models) | In models | Search (most) | Quake's box reaches |
|---|---|---|---|---|
| id1, 38 | 8,018 / 748 | 232 | 53 ms | 0 |
| Quoth, 6 | 3,533 / 345 | 115 | 46 ms | 0 |
| AD, 26 | 103,707 / 7,975 | 9,950 | 500 ms (ad_tears) | 0 |

The world's compiled tree grows by 10-30% in nodes. On ad_tears it took 1,310 ms against 1,131 ms without blockers,
and after the first load it is read from the disk cache. ad_tears' search was 1.4-1.6 s; the grid and the pool cut
it to 0.5-0.7 s in a low-impact run. Most of what is left is slanted faces cut into cells (512k pairs). Coarser cells
(4 units, 32 tests) gave 0.31 s, but 3,918 blockers instead of 11,481, leaving AD's slanted gaps open, so they stay
fine. The blockers aren't on disk: a cold load searches again, while a reload keeps them (`vr_hull_keep`).

holes2's census (the same low-impact runs; Quoth's maps weren't in the kit's base):

| Maps | World blockers (own / with models) | Diagonal / over a fall | In models | Search (most) | Quake's box reaches |
|---|---|---|---|---|---|
| id1, 38 | 9,410 / 814 | 1,276 / 181 | 302 | 34 ms (e2m2) | 0 |
| AD, 14 | 90,427 / 5,178 | 12,473 / 3,330 | 6,571 | 0.98 s (ad_tears) | 0 |

ad_tears in one run: 1,020 ms with the new searches against 680 ms without them (diagonal 1,327 blockers, over a fall
1,951; the player's tree 1,857 against 1,951 ms: noise). The first try (any brush with a turned face, solids up to
32 thick, no open-above test) gave 18,364 diagonal and 29,843 over-a-fall blockers there (rafters, rocks) and 1.6 s.

## Brush models' hulls prepared at load (2026-10-05)

Blocking brush models (doors, platforms, other inline models and precached external `.bsp` models) get their
collision hulls built at map load for every player and monster box size known then, as the world's already were;
before, the first contact built them during play, a burst of allocations (1,549 requests in one frame on `e1m1`,
4,628 on `e2m2`; 37 and 49 after). External brush geometry is recovered on the main thread first; the builds then run
in parallel: since 2026-10-10 every (size, model) is a unit on the pool over its size's table as it was, its brushes'
planes answered beforehand in the models' order, then each size's units are merged in the models' order with the
top's merge check (`buildModelsAtOnce`; a unit that fails it is built again in order: the same trees; mge5m2's 135
models x 7 sizes 226 to 84 ms, none redone). The phase took 10-27 ms on the maps measured and keeps 12-111 KB more. Changing a width or
turning brush-model collision on prepares the missing hulls too; with brush-model collision off nothing is built.
Sizes that first appear later (a monster spawned after load) still build on demand, and the 128-size cache stays
demand-filled.

Checks: `vr_hull_preloadtest` compares traces against freshly built trees without filling the cache;
`vr_hull_audit 1` prints the preparation's counts, bytes and time; `vr_startup_times` includes the phase.
Ammo and health pickups can change from triggers to hand contact after loading. Both states allow
movement through the item. These models still have their brushes available, and neither state requires
a movement tree. On `vrstart`, `e1m1`, `e2m1` and `ad_tears` the check kept all 163,584 comparisons
of prebuilt and fresh traces, with no missing hulls or mismatches.

## BSP trace cost (2026-12-29)

`SV_HullWalk` follows a segment down one side of the tree in a loop. At a split, the first leaf visited
on the far side is the one the old point test looked up separately. A solid leaf there reports the hit
to the split that owns the plane. Starting a move inside solid still sets `startsolid` and allows an exit.
`vr_hull_trace_test` exercises both cases, nested splits, water and stationary boundary points.
`Misc/quakevr/geomodtrace_test.sh` runs it before testing the traces through a freshly carved opening.

On an i9-13900K Windows release build, the two implementations were timed alternately after a warmup.
Their trace records matched byte for byte in 7,392,000 comparisons. The new walk used 26.9% less total
trace time. The comparison used the point and player hulls on `vrstart`, `vrfiringrange`, `start`,
`e1m1`, `e2m2`, `e3m4` and `e4m7`, with 132,000 moves each for four workloads. These included short
and long moves, starts in solid, stationary checks and moves along a coordinate plane. In a separate 650-frame
`vrstart` spawn profile, checking which lights reached wet surfaces took 44 µs per frame, down from 59 µs.
