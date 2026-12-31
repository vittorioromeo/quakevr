# The derived-data cache

A current guide, for who changes a cached maker or a load: work the loads would redo every session, kept on disk
(`Quake/vr/vr_diskcache.hpp`, `.cpp`). Nothing in it is ever
committed: everything is derived from the player's own game files. A release ships a read-only part made for Quake VR's
own maps ("The shipped cache" below).

## Where

`<cache root>/<product>/<build>/<file>`

- **Root:** `vr_cache_dir` when set (tests: point it at an empty folder for a first-ever session), else `<base>/cache`
  (the last base directory's, beside the map index's files). One root for every game folder: a file's name is a hash of
  everything its maker reads, so id1's grunt read through hipnotic or AD is the same file. Until 2026-10-16 each game
  folder had its own `<gamedir>/cache/<kind>` (those old folders are no longer read and can be deleted;
  `<gamedir>/cache/prefetch.txt`, the texture look-ahead's per-game list, stays where it was).
- **Build:** the maker's own version (a constant in its source; see below). Made once a session at its first use; the
  product's other builds' folders are removed then, and its oldest files past its budget.
- **Writes:** beside their place, then renamed (`diskcache::writeAtomic`): another copy of the game never reads half a
  file. Small files are written on the pool (`diskcache::write`).
- **Interrupted starts (2026-12-18):** no cache file can stop a later start. `writeAtomic` syncs
  the temp file to disk (`files::syncFile`) before its rename; the framed files (version 2) end in a hash of their
  numbers and data, the trees, brushes and occlusion bakes had
  their own: a file cut short or damaged is refused, removed (`diskcache::discard`) and made again, said at the load's
  end (`VR: N damaged <kind> cache file(s) made again`). A killed write's `*.tmp` older than 10 minutes is swept when
  its folder is first used (`diskcache::sweepTemps`). The driver checks the
  pipelines' file itself (`cache/pipelines/<device>.bin`: Vulkan's own pipeline cache, vk/vk_pipeline.c); a start that crashed
  after asking for its pipelines (crash/startup_steps.log) has the next start make them anew without reading it.
  The map library's `maps_installed.txt` and `maps_index.txt` are written with `writeAtomic` too. Tests:
  `vr_disk_cache_test`, `cache_recover_test.py` (three starts, every file damaged between).

## Products

| product | folder | made by | key (hash of) | version constant | setting | budget |
|---|---|---|---|---|---|---|
| skins' normal maps | `normalmaps` | `vr_normalmaps.cpp` TexMgr_SkinToNormals | texels, size, heights, texels per unit, islands | `NORMALCACHE_VERSION` | `vr_normalmap_cache` | - |
| weapons' relief maps | `reliefmaps` | `vr_skinrelief.cpp` | the skin's texels and mask, the maker's numbers, units a texel | `cacheBuild` |`vr_normalmap_cache` | - |
| guns' convex pieces | `gunpieces` | `vr_box3d_mesh.cpp` cutGun / `vr_convex.cpp` | triangles, cut settings | `cutVersion` (+ Box3D's) | `vr_gun_pieces_cache` | - |
| compiled hull trees, and the map's brushes they are compiled from (`<world>.hbr`: the walk, clip brushes and holes) | `hulls` | `vr_hull.cpp` | world's nodes and planes, the box (the brushes: `keyOf`, entities and the holes' settings too) | `treeVersion` (+ layout, brushes' `buildVersion`; the brushes' file `brushesVersion`) | `vr_hull_cache` | 1 GB |
| big maps' model light grids | `lightgrid` | `vr_ambient.cpp` | lightmaps, styles and planes, the grid's size, `vr_model_light_grid_near`, the lit liquids' colours | `GRID_CACHE_VERSION` | always (no setting) | 256 MB |
| occlusion bakes (packed) | `ao` | `vr_ao.cpp` | SHA-256 of poses, triangles, scale, origin, the bake's numbers | `BAKE_VERSION` | `vr_ao_cache` | 64 MB |
| skins' edge texels (packed) | `skinedges` | `vr_skinedge.cpp` VR_SkinEdgesModel | skin size, texture coordinates, triangles | `edgeVersion` | `vr_model_cache` | 64 MB |
| dequantised poses (packed since 2026-12-07) | `dequant` | `vr_mdldequant.cpp` | poses, frames (poses, names), the game code's loops it takes | `dequantVersion` | `vr_mdl_dequant_cache` | 256 MB |
| monsters' navmeshes | `navmesh` | `vr_nav.cpp` | the map's solids as triangles (world, clip brushes, still brush entities), the build's settings, the size class | `navVersion` (+ Detour's `DT_NAVMESH_VERSION`) | `vr_nav_cache` | 256 MB |
| the hub gate's pictures (id's and the mods' art: never shipped, never in the repo) | `gatepictures` | `vr_gatepicture.cpp`; made in advance by Setup and `vr_gate_pictures` (`vr_prepare_pictures.cpp`) | the campaign, its first map, the kind of relighting; inside, a hash of the lightmaps, entities and textures (another: taken again) | `pictureVersion` | always (no setting; not on the Quest) | 192 MB |
| ragdoll rigs | `rigs` | `vr_ragdoll.cpp` derive | the seed table, poses, scale and origin, triangles' vertices | `rigVersion` | `vr_ragdoll_rig_cache` | - |

**Bump the version constant** whenever a change could make a different result from the same inputs (the maker, its
constants, a table it reads such as the ragdoll seed tables or Quake's normal table). A forgotten bump shows with the
product's setting at **2**: made anyway and compared with the file; `vr_cache_info` counts "checked N same M differed"
and each difference prints a warning. Setting 0: never read nor written (made every time).

Not cached, on purpose: limb models (built from the .mdl in well under a millisecond; their skins' normal maps, poses
and occlusion go through the products above), decoded textures (raw RGBA is gigabytes for a texture pack; the image
look-ahead decodes them on the pool instead, `vr_texture_prefetch`), runtime prop hulls (one per gib size and frame:
built ahead on the pool).

Gun pieces are prepared for every weapon model the server precaches, at the map's load or later (`prepareHeldGuns`),
read from the file or cut on the pool on a miss, so neither a first pickup nor a monster's drop cuts one in play. One
file a model: a hand's gun and a lying one share its pieces, moved into the box each is drawn in (its scale and offset),
so a changed weapon setting cuts nothing either. Only a gun lying with its parts open, or in another frame than its
first, has pieces of its own, cut when met. Setup's preparation run makes them all (`vr_prepare_server.cpp`
`prepareGuns`).

## Packs

A product with hundreds of small records a load (the dequantised poses: 285 file opens on e1m1, 0.15 ms each on
Windows; the skins' edge texels) keeps them packed (`vr_diskpack.cpp`, `diskcache::readPacked` / `writePacked`;
archive/ROUND26.md "diskcache"): a few `seg-<time>-<n>.qpk` files in its build's folder (`<time>`: the wall clock's
microseconds, past the folder's newest; an older build's uptime names come first, by write time), each
written once and never changed
(header, an index with its hash, each record's key, magic, two numbers and its data's hash, then the data). A session
opens them at its first read and keeps them open; a read is a seek and a hash check. A damaged segment (its index's
hash, cut short, another layout version) is removed and its records made again; a damaged record is a miss, made again
and written to a newer segment (read first). New records wait in memory and go into one new segment on the pool when a
map's load ends, past 32 MB, and at shutdown. A store busy reading at the end of loading keeps its records
until the next flush so that the first frame can proceed. Past 8 segments at a first read they are merged into one (the product's
budget kept). Loose .dqt and .ao files move into a segment after a successful read.
The AO index uses the first 64 bits of the digest. The reader also checks the full 256-bit key, both dimensions
and the exact payload length before using a record. The original loose file survives until the segment is published.
 `vr_model_cache_clear`
(Debug > Profiling and Memory) removes dequantised poses and skin edges; `vr_disk_pack_test` checks the layer; `vr_cache_info` prints
each open product's segments and records.

## The shipped cache

A release's `quakevr/cache_shipped` (made at release time, never committed: `quakevr/.gitignore`): the products made by
loading Quake VR's own first maps, read where the player's cache has no file (or one amiss). Never written nor pruned.

- **Lookup:** `cache_shipped/index.txt`, one line a file: the player's cache's own name `<product>/<build>/<key>.<ext>`
  (the same hash keys and builds: a shipped file is read only for exactly what it was made from), then its file in the
  folder, named by map (`hulls/vrstart_8_8_28.hul`, `lightgrid/vrstart.mlg`) so the next release replaces it in place:
  Setup's Quest step never deletes a file, and keyed names would pile up on the headset at every update (the PC
  installer removes what a release no longer ships). Read once, at the first lookup (main thread). `diskcache::read`
  looks there by itself; the hulls' own reader (`vr_hull.cpp` diskRead) takes `shippedFileOf`'s path from its job.
- **Setting:** `vr_cache_shipped` 1 (Debug > Profiling and Memory, "Read the Shipped Cache"); 0 never read (the
  generator's runs, a first load's timing). `vr_cache_info`: "N read (M shipped, ...)" per product and a last line
  with the shipped folder, its files and size.
- **A miss said:** at a load's end, for a map the index ships files of, a product the shipped cache had no file for
  prints `VR: the shipped cache's <product> for <map> missed (N looked up, M shipped): made by another version of the
  game (their format changed)` (no index entry with the build asked for) or `... made from other data (the map, or a
  setting or file they are made from, changed)` (the build, another key): a cache from another release, e.g. an
  update's APK with the last release's data. Maps it ships nothing for (id's, AD's) say nothing.
- **Made by** `Misc/release/make_shipped_cache.py` (make_release.ps1's "Shipped cache" step, RELEASING.md): the
  packaged game, in a copy of the package's `quakevr` (no player config: the shipped defaults), loads each map alone
  (`-prepare <file> -preparemaps <map>`: the installer's preparation run limited to those maps, then quit;
  `+vr_setup_pending 0`, or a first start's calibration room replaces the map) with an empty `vr_cache_dir` and
  `vr_cache_shipped 0`, and copies the products' files of that run. With `-preparemaps` the run writes every product
  however quick it was on this PC (`hull::setWriteEveryTree`, `ambient::setWriteEveryGrid`: the 25 ms and 0.1 s bars
  are skipped) and, before a map ends, finishes what is still on the pool (`hull::finishLoads`: the monsters' deferred
  trees; `nav::finishBuilds`: the navmesh's size classes), so any exe gives the same files byte for byte
  (2026-11-26: 30 files, 169.0 MB; every player and monster box of each map, the three light grids,
  vrtutorial's and vrstart's navmeshes).
- **What ships** (2026-11-25): vrstart's 8 hull trees (130.6 MB, 61 MB deflated: the player's and the
  monsters' boxes) and light grid (47.7 MB, 21 MB), vrtutorial's light grid (4.7 MB) and 2 small trees (0.4 MB), and the
  three maps' brushes (`.hbr`, the hull's walk, clip brushes and holes: vrstart 15.0 MB, 4.8 MB deflated; vrtutorial
  0.9 MB; vrcalibration 0.1 MB; ~10 s of the Quest 3's hub load): 15 files, 199.4 MB, 84.8 MB deflated. The generator's
  summary lists the brushes apart; no default map builds a navmesh (`navmesh` is in the product list: one made
  would ship, ~240 KB). Only products of our maps' geometry, lightmaps and entities: nothing keyed by a model, skin or
  texture (occlusion, normal maps, poses, rigs, gun pieces), which may be id Software's, and no id map's.
  vrropesdemo (the ropes demo, Debug menu) joined the default maps on 2026-12-07: 7 files, 4.3 MB (its
  brushes 1.5 MB, 5 hull trees 1.1 MB, light grid 1.8 MB).
- **Platforms:** the files are the same bytes on the PC (x64) and the Quest (arm64): little-endian both; the layouts
  are plain ints, floats and shorts (`mclipnode_t`, `mplane_t`: their sizes are in the hulls' build; `GridEntry`);
  the keys are wyhash/FNV over the same loaded bytes; both builds compile without FP contraction
  (`-ffp-contract=off`: Quake/vr/vr.cmake, Android/android.cmake) and the makers use no libm transcendental. A key that
  differs on a platform (another texture's liquid colour in the light grid's key, a setting) is only a miss.
- **Measured (PC, cold `vr_cache_dir`, vrstart):** without (vr_cache_shipped 0) the load 17.4 s (trees 5.4 s, light
  grid 5.8 s); with it 6.1 s (trees 0.14 s, grid 0.04 s: 8 + 1 shipped reads, 0 builds). `vr_hull_cache 2` with the
  shipped trees: "checked 8 same" (a fresh compile gives the same bytes). A stale index (other keys: a changed map)
  or a file amiss (counted rejected): built and written to the player's cache as before.

## Counts and gaps

`vr_cache_info` (Debug > Profiling and Memory > Cache Info): per product its build's files and size on disk, and this
session's reads (MB, ms), misses, writes, rejected files and checks; then the warm-up's progress. A miss while a map
is in play (not during a load) counts as "in play" and, with `developer 1`, prints `cache miss in play: <product>
<what>`: a first use the loads didn't prepare. Its last line counts the models loaded from their files in play
("models loaded in play"; `developer 1`: `model loaded in play: <name>, <ms>`), each a frame's hitch. (A load's
occlusion bakes finish on their task after the load, so the VR-derived models' bakes show there on a first visit.)

## The warm-up

`vr_cache_warmup 1` (Debug > Profiling and Memory, with its status line; `vr_cache_warmup_info`): five seconds after
the start-up, every installed game's `.mdl` files (each base directory's game folders: their `.pak` entries and loose
`progs/**.mdl`) are listed on the pool, then their occlusion bakes are made one model at a time on one pool thread at
idle priority. Paused while a map loads and for 2 s after a frame over 14 ms; the model under way finishes. Done pak
files and loose files go into `<root>/warmup/done_w<warm-up version>_ao<bake version>.txt`, so the next session goes
on from there (and a finished warm-up lists nothing). Off in test runs (`QVR_TEST_HIDDEN`) unless
`vr_cache_warmup_debug 2`, and in the installer's preparation run (`-prepare`), which loads maps and every model with
the real loaders and so fills every product.

Only the occlusion bake can be made from a model's file alone; the other products need the loaded model (normal maps:
the texture manager's skin conversion and islands; dequantised poses: the game code's loops; rigs: the loaded header) or
the loaded map (hulls). They come from the loads (and the map load's look-ahead: the probes of what can appear later,
`vr_probe_kinds`, and the limbs prebuilt, `vr_limbs_prebuild`) and from the installer's preparation run.
