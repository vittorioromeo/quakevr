# Round 28: from 2026-12-10, towards 1.2

A per-feature reference: current behaviour only. Round 27 is `ROUND27.md`; earlier rounds: `archive/`. Grep them; never
read one whole. Each section: one feature or fix, appended at the end (branch, date in its title).

Open work and bugs: BACKLOG.md.

## reviewfix: menu notes' tag and keys; a monster's stand/walk loop in a lift shaft, at its root (branch agent/reviewfix, 2026-12-10)

From the coordinator's review of a2297543..b3a2b531 (his words: "fix all the issues you've encountered in a proper way,
backed by tests").

- **Menu notes' tag leaked into ordinary notes.** `menuNoteTitle` (vr_voicenotes.cpp) was cleared only when the next
  menu note began, so an ordinary note recorded after a menu note showed the old "Recording note: page > entry" status
  line (menuNoteTarget). Now `stop()` (the one place every note ends: saved, too short and dropped, the 3:00 cap) clears
  the title and the context lines, and `startMenuNote` does nothing while a note already records (an ordinary note is
  never turned into a tagged one half way). A note's .txt already took the context only at its start (consumed there).
- **Two notes in one second shared a name** (notes/<map>_<date>_<time>: the second overwrote the first's files). `newBase`
  adds `_2`, `_3`... when the name is the last note's or a .txt of it exists.
- **The VR menu swallowed every key while ANY note recorded.** VR_Menu_Key now holds the menu only for a MENU note
  (menuNoteTarget): Enter, a click or the trigger stop and save it, other keys are ignored. Escape and the other back
  keys (B, right click, mouse 4) always work: they **save** the menu note (nothing lost; a note under 0.8 s is dropped as
  ever) and then go back as usual. Chosen over cancel: a cancelled note's words are gone, a saved one can be ignored.
  The status line says so. An ordinary note (+voicenote, the off hand at the mouth) never blocks the menu.
- **Test:** `vr_menu_note_test` (19 checks, was 6): after the Enter note, a second click records another menu note,
  Escape stops and saves it and the VR menu goes back (Quake's menu at the top); then +voicenote with the VR menu open:
  no menu tag on the status line, a down arrow moves the cursor while it records, its .txt under a name of its own has no
  `menu:` lines.
- **The shaft stand/walk loop, at its root.** 84dfe8b0ae (ai_walk deferring th_stand by 0.1 s) stopped the stack
  overflow but not its cause: a monster standing under a raised lift for no reason is put to its walk (VR_Shaft_Stand,
  .vr_shaft_walked) and its walk stands it again once VR_Shaft_Leave declines (out of the shaft). Leave also declines a
  frame with no step (dist <= 0): the zombie's walk begins on `ai_walk(0)` (the Shalrath's and the mummy's have such
  frames too), so it was stood again while still in the shaft, VR_Shaft_Stand walked it again at once, for ever --
  recursively before 84dfe8b0ae, every 0.1 s after it, never leaving (the lift, meeting it, bounced for ever too).
  Now ai_walk asks navshaft itself on a no-step frame and, still in the shaft, walks on (its next frame steps out).
  VR_Shaft_Leave is unchanged (changing it to TRUE on dist 0 slowed an alerted grunt's way out: stealth 133 failed).
  Belt and braces: VR_Shaft_Stand sets .vr_shaft_walked to 2 while its own th_walk call runs and returns FALSE if
  re-entered (a mod whose th_walk is a stand), ai_walk leaves a 2 alone (its next walk frame stands it): no recursion
  whatever disagrees, in a field (a Host_Error's longjmp leaves no C++ static stale). ai_walk calls th_stand directly
  again (the original QC; no 0.1 s deferral).
- The other direct calls checked: ai_stand's `th_walk()` when its pausetime is past (vanilla; ai_walk stands it again
  only through .vr_shaft_walked, then VR_Shaft_Stand's guard ends it), ai_run's `th_walk()`/`th_stand()` when its enemy
  is gone (entries into the same pair, the same guard): bounded. A monster whose th_walk is its stand AND a pausetime
  in the past would loop in vanilla Quake too (pausetime is 99999999 without a path).
- **Test:** `vr_shaft_crushtest <name> <shaft> monster_zombie <trials> 16 <seed> 3` (under mode 3, vr_navshaft.cpp; scenario
  `shaft_stand`): e1m1's lift, the zombie put standing under the raised lift as he arrives, never woken. Checks: out of
  the footprint within 15 s (7.8 s), at most 2 stand/walk changes of its think once out, never back under, not hurt.
  On origin/next's game code: never out (its think stuck on zombie_stand1), the lift timed out bouncing on it.

Tests: vr_menu_note_test 19/0, shaft_stand 8/0, shaft_crush (knight) 8/0, vr_note_test 9/0, voicemic 4/0, lift_ride
24/0, stealth 133 4/0; stealth 132 9/1 (ride timed out: the same on origin/next); targeted run_baseline (agrunt incl.
infectdog 283, arena, judo, selfchecks): all pass.

- **Source checks fixed (srcchecks):** vr_worldholes.cpp uses Zancle (za::Atomic, fabs, sqrt, fmin, fmax), marks its registry and buffer globals seat-shared, takes the server VM with progs::ServerVm and has a hullMove helper over constexpr hull bounds; vr_deform.cpp's icosahedron table is static constexpr. No allowlist widened, no behaviour change (worldholes_test 6/0).

## geomodA: the carved world, Path 3 stage A -- Red Faction-like carving of the map's own walls (branch agent/geomodA, 2026-12-10)

His words: "Red Faction-style destruction of EXISTING map geometry ... in a proper way, backed by tests". The design and
its gaps: DEFORMATION.md, "Path 3"; stages B/C: BACKLOG.md section 10.

- **World holes off.** `vr_worldholes` defaults to 0: explosions record no spheres; with none recorded SV_MoveHoles,
  the contents check and the HM3 PVS drop do nothing. The code stays; worldholes_test.sh forces it on and passes.
- **Promote, cut, hide.** `vr_test_carve_world [shape=cylinder] [radius=44] [length=64] [detail=2]` (Debug > World and
  Physics > Carve the World Ahead; vr_geomod_dump for the report). The world solid-leaf brushes meeting the shape's box
  (bounds + 8, sides on 8k+4) are clipped to it and made runtime brushes with each world face's texture and alignment
  (vr_geomod.cpp), then Path 1's CSG cuts the shape out of them. Inside the boxes the world's own faces are discarded by
  the world shader (the holes SSBO carries the boxes; `QVR_CF_WORLD_STATIC` marks the world model's own draws) and the
  world's traces/contents meet the world's brushes less the promoted ones (vr_hull.cpp `setCarved`/`carvedTrace`/
  `carvedContents`, hooked in SV_ClipMoveToEntityQVR -- the narrowed hull too -- and SV_PointContents). Overlapping
  carves compose (nothing promoted twice); brushes touching the map's outside are promoted whole as unbreakable and
  never cut; saves keep the boxes (`// qvrgeo` lines) and the pieces.
- **Tests:** `Misc/quakevr/geomod_test.sh` (e1m1; `vr_geomod_test` phases): finds a real wall between two floors, carves
  through it, the player's narrowed box and Quake's 32 box sweep through start to end in 2-unit steps both ways (never
  startsolid), a box beside the hole is blocked, crater empty / wall solid by point contents, a shot passes; a second
  overlapping carve composes; an outside wall stays whole; the player walks through with +forward (SV_Physics) with
  no SV_CheckStuck line; save, map, load keep the hole. 8/0 (find 1, carve 18, overlap 19, outside 4, place 1,
  walked 1, check 11, no CheckStuck).
- **Cost (e1m1):** 176-unit wall, radius 48: 15 brushes promoted into 15 pieces in 9 ms, 9 cut into 52 in 2 ms;
  overlapping carve 12 met, 8 new, 26 cut into 61 in 2 ms; a 16-unit wall 7 promoted (5 ms), 3 cut into 20 (0.6 ms).
- **Rendering check:** screenshots from both sides: the hole shows the room beyond, no void. The crater's faces were
  black: the brush-light bake's occlusion (`worldFirst`) and luxel contents read the compiled world, where the whole
  crater is solid (every luxel skipped or shadowed). Now both read the carved world (vr_hull carvedTrace /
  carvedContents), and a crater face's fill is the world's light at the openings it sees (`carvedFill`). Visible
  faces' baked means: near 55, far 48, crater sides 18 (darkest 10); `vr_geomod_test light` checks it (9/0 now).
- `vr_brush_selftest` (samples 7-12, 24-27: 10 failed) fails the same on next 9de647c023: not this branch's.
- Source checks: vr_worldholes.cpp/vr_deform.cpp/r_world.c debt fixed on this branch too (merged with reviewfix's).

## curlup (agent/curlup)
- Cherry-picked Ironwail d5979e289c (libcurl 8.23, zlib 1.4) by hand, message names the sha. Deviations: x64 only, no .pdb files (untracked libcurl.pdb/libz.pdb left in the tree, not committed).
- zlib1.dll is now libz.dll: FindCURL.cmake (ZLIB1_DLL -> ZLIB_DLL), CMakeLists comment, INSTALLER.md. New libcurl.dll imports libz.dll; build/win-release has libz.dll (stale zlib1.dll moved to scratch/old_dlls).
- Smoke: headless e1m1 loads, curl_global_init runs at startup, no missing-DLL error. run_baseline --targeted: 0 cases for these files.

## geomodB: carve aims at the crosshair; outer walls carve into bedrock; no gaps (branch agent/geomodB, 2026-12-10)

His feedback on geomodA: aim at the crosshair; e1m1's spawn walls changed texture but did not open; carving between
geometry showed the rest of the map; the void as Minecraft-like bedrock. Details: DEFORMATION.md, "geomodB".
- Aim: `crosshair::target` (hand crosshair / gaze in a headset, middle of the screen flat); the cylinder follows its
  pitch. aim test: centre 0.00 from the target, the body turned 90 degrees away.
- Bedrock: the void's flooded leaves only (no neighbour locking): spawn walls carve (e1m1 survey: 57 walls, the outer
  ones cut to bedrock); bedrock promoted, drawn, never cut, baked x0.4 (`vr_brush_bedrock_shade`).
- Gaps: world pieces outside the PVS were never sent to the client (157 pieces, 70 on the client); now sent past the
  PVS (157/157). `carve` all-or-none on the brush slots.
- Uncut look: pieces on world faces copy the world's lightmap; faces over two textures split along the seam.
- Tests: geomod_test.sh 11 verdicts (new: shown, aim; overlap/outside ray checks, bedrock light).

## geomodC: bedrock is dark rock; the PVS kept and opened through the carve (branch agent/geomodC, 2026-12-10)

His feedback on geomodB: a specific rocky darkened bedrock texture; standing inside carved geometry culled doors,
lifts and ladders he could see. Details: DEFORMATION.md, "geomodC".
- Bedrock: every face of a bedrock piece is `qvrbedrock` (vr_geomod_rock.cpp: 128x128 procedural craggy rock made at
  load, palette greys/browns, mipmapped, normal map), world-aligned; `vr_geomod_bedrock_texture` names a map texture
  instead. `vr_brush_bedrock_shade` default 0.4 -> 0.6 (the texture is dark itself; at 0.4 a tunnel's end baked black).
- Culling cause: SV_AddToFatPVS skips solid leaves; an eye in a crater (compiled leaf solid) got an empty fat PVS: no
  entity sent but the world pieces.
- vr_geomod_vis.cpp: boxes that meet = an opening; its open leaves' PVS and their union. A view in a box: the union; a
  view seeing one of its leaves adds the rest and what they see. Hooks: SV_FatPVS, PF_newcheckclient, R_ChooseVis,
  VR_GeomodSendPastPVS (leafless entities in a seen crater). HM3's no-PVS stopgap only for the legacy spheres.
- e1m1: room A's leaf sees 281 of 1148 leaves (151 before the hole; B was not in A's PVS); from the crater 281, not
  all. Cost: the openings made in 0.015 ms after a carve; ~0.1 us added per SV_FatPVS / R_ChooseVis.
- Tests: geomod_test.sh 14 verdicts (new: vis 13 checks, placecrater, visclient; outside +2 bedrock texture checks).


## geomodX: explosions carve rough craters with rubble (2026-12-10, branch agent/geomodX)

- Rockets, grenades and every other T_RadiusDamage blast carve a rough, seeded, convex crater in the map's walls,
  floors and ceilings (and chunk walls). They never carve doors, plats, brush models or near sky. Textured rubble
  bounces, settles and fades, with dust.
- Settings: VR Settings > World > Destructible Walls (on/off, crater size, roughness, rubble on/off, rubble amount).
  Tunables: World > Carved World's Explosions.
- Budget: the promoted and cut pieces are merged where they look the same. A rocket crater is 23 brushes, and 30 blasts
  on e1m1 fit in 1024 with no refused partial carve. Promote surface lookups only near the box: promote 10 to 5 ms.
- Code: `vr_blastcarve.cpp`, `vr_rubble.cpp`, `vr_geomodx_test.cpp`. Additions to `vr_deform` (carve with facets,
  `carveSphereAt(…, carveChunks)`), `vr_geomod` (`skyIn`, `NearScope`) and `vr_hull` (`worldSolidBounds`).
  Details: DEFORMATION.md "Path 3 stage C".
- Test: `bash Misc/quakevr/geomodx_test.sh <tree>` (11/0).
## mpunreach: hosting on a PC with virtual adapters -- no room code, "Network is unreachable" (branch agent/mpunreach, 2026-12-10)

His report: hosting printed `WINS_Write, sendto: Network is unreachable` (x3) and "the room service does not answer".
- Cause (ours, upstream since WinQuake): `WINS_Listen` called `WINS_GetLocalAddress`, which set `myAddr` to the first
  address the PC's name resolves to, and `WINS_OpenSocket` bound every socket opened after it to `myAddr`. This PC's
  name resolves to 172.22.224.1 first (WSL/Hyper-V vEthernet; then 169.254.x.x, VMware 192.168.56.1, the LAN
  192.168.178.70 sixth). Sends from 172.22.224.1 to the internet fail with WSAENETUNREACH (probed per address: only
  192.168.178.70 gets the service's reply), and LAN/loopback players' datagrams to the real address never reached it.
  net_udp.c (Linux, Quest) always bound INADDR_ANY: Windows only.
- The room service was up all along: a JOIN with a bogus code from this PC got ROOM_NOROOM (0x84).
- Fix (net_wins.c, QVR-marked): sockets bind INADDR_ANY (or `-ip`'s); `myAddr` (the address shown, `tcp/ip:`) is the
  default route's (a UDP socket connected to 198.51.100.1, nothing sent; not under -loopbackonly), else the name's first
  non-link-local one. `WINS_Write`'s failure names its destination and repeats once per 10 s.
- Result here: hosting with `vr_mp_room 1` gives a room code at once (`you are <public ip>:<port>`).
- Tests: new mp_anyaddr (in the suite: a server and client without `-ip`, join at 127.0.0.1; fails on the old code: A
  never joins) 6/0; mp_netsafe, coop, dedicated, browser, nat, backoff, lookup, roomnonce all pass. The harness's games
  kept `-ip 127.0.0.1` (Instance.bind_any for the new test), which is why no test saw it.

## geomodperf: explosions carve without the hitch (branch agent/geomodperf, 2026-12-10)

His words: "a visible hitch every time a hole gets created via explosives ... very noticeable on maps like vrstart".
Details and the before/after table: DEFORMATION.md, "Perf notes: the explosion hitch".
- **Causes:** `splitByLooks` walked every surface of the map for each face of each piece (240-930 ms a crater on
  vrstart). The map's brush classification ran on the map's first blast (770 ms on vrstart).
- **Fixes:** the usable surfaces are packed once a map and the lookups use the promote box's near list. The pieces are
  the same: rocket and triple hashes match before and after. The classification is made on the job pool as the map
  starts (parallel, fixed chunks) and adopted when first needed. Worst frame's carve work: vrstart rocket 247 -> 10 ms,
  three rockets 508 (+770) -> 15 ms; e1m1 rocket 8 -> 6 ms.
- **Tool:** `vr_geomod_perf` (Debug > World and Physics > Carved World: Cost a Frame), the profiler's "carved world"
  system, `vr_geomodx_test perf/perfcheck`, and `Misc/quakevr/geomodperf_test.sh` (budget 100 ms, a regression guard: a busy machine stalls a frame 20-60 ms).
- **Not done:** the 2 ms goal. Left: the bake slice, 3 ms a frame (`worldLight` is not thread-safe), rubble spawn
  4-9 ms, uploads 2-5 ms, a big promote 4-12 ms, cut 1-4 ms, merge 1-3 ms.

## geomodD: multiplayer clients replay the carves (2026-12-10, branch agent/geomodD)

- His words: "telling the multiplayer clients when and where a hole was created, so that they can replicate it".
- A host (listen or dedicated) records each carved-world edit: a promote's box, a cut's polyhedron, a crater's merge
  region, the ids of the world pieces it made and a checksum of them and of those it removed (`vr_geomod_net.cpp`).
  Each remote client asks at its signon (`vr_geomod_replica`) and gets every record in order, reliable
  (`QVR_SVC_GEOMOD` 69). It makes the same edit on its own copy of the map: its pieces as runtime brushes without
  entities (drawn by the replica, baked by its own light), the discard boxes, the PVS openings and the carved collision.
  A late joiner gets the whole history first.
- The server sends a replaying client no world piece as an entity (before: every piece every frame).
- A checksum that differs: said on the console, the replay undone, that edit's pieces asked for (`vr_geomod_resend`)
  and taken as they are. Later edits wait for them. A saved game's pieces are sent as they are.
- A remote client's prediction meets the carved world (the map less the promoted brushes, and the pieces): walking
  through a hole no longer snaps. Rubble is thrown by each client from the cut's record, with its own rubble settings.
- Test: `mp_test.py geomod` (in the suite), 24/0 (B throws the rubble, late joiner C none). A listen host carves (a cylinder, a scripted blast, a rocket and a
  grenade); B has the same pieces (hash, 14 records, 3.4 KB). The server sent B 0 piece entities (the host's own
  client got about 25,000 over the run). A forced mismatch takes the fallback. A late joiner has the same hash. B walks
  through the hole with 150 ms lag: corrections max 0.0 units; with the compiled world predicted (`vr_geomod_net
  predict 0`, the red run) 85 units. Screenshots of host and client. geomod_test 14/0, geomodx_test 11/0, mp_coop,
  bandwidth, version, predict, changelevel_signon pass.
- Debug > World and Physics: Carved World in Multiplayer (`vr_geomod_net stats; hash`), Mismatch the Next Carve Replay.

## geomodperf2: explosions carve off the main thread (branch agent/geomodperf2, 2026-12-10)

His words: "Making holes and destroying geometry should feel seamless and without any hitches". Details and the A/B
numbers: DEFORMATION.md, "Perf notes, pass 2".
- **Moved off the main thread:** the brush light's bake (job pool, 2 brushes at once, stopped before anything it reads
  changes; `R_LightPointStyles` instead of the light-style globals), the light laid out for new pieces (`parallelFor`),
  the promote's pieces (`parallelFor`, joined in order: the same pieces). Rubble models skip 3 ms of file lookups; the
  rubble is thrown a frame after the cut. A remote client classifies its map at signon.
- **Worst frame's carve ms (A/B interleaved, headless):** vrstart rocket 8.5 -> 3.6, grenade 9.3 -> 2.8, three rockets
  16 -> 13-17 (the third promote); e1m1 rocket 6.1 -> 1.3, grenade 9 -> 1.5, three rockets 9 -> 2.5. A crater's carve
  work in all drops 4-5x (vrstart three rockets 296 -> 57 ms). The bake ends about twice as soon (the pieces show the
  flat light until then, never black).
- **Test:** `Misc/quakevr/geomodperf_test.sh` runs each case 3 times and checks the median worst frame (budget 25 ms;
  the per-frame regression guard stays 100 ms). `vr_geomodx_test perfcheck` prints each step's worst too. The test's
  walls (`spots`) were kept across map loads: a second round on vrstart fired its three rockets at e1m1's walls and one
  missed (the old build too); they are now found again on another map. mp_test.py geomod 24/0 (hashes host = B).
- **Setting:** `vr_brush_bake_workers` (tunable, 2).
- **Not done:** the 2 ms goal on vrstart's three rockets (the third promote's 87 brushes made on the main thread, its
  pool share), and the cut and merges (1-4 ms) stay on the main thread: DEFORMATION.md names the next split.

## geomodperf3: a crater's work spread over frames, its pieces shown at once (branch agent/geomodperf3, 2026-12-10)

His words: "Making holes and destroying geometry should feel seamless and without any hitches". Details: DEFORMATION.md,
"Perf notes, pass 3".
- **What changed:** a crater's promote runs on the job pool as one job (its pieces and the collision's next carve), its
  brushes are made hidden at most `vr_geomod_blast_ms` (tunable, 1 ms) a frame, then shown together with the box in one
  frame (no z-fighting with the world faces they replace). The cut's CSG and both merges are gathered on the main
  thread, solved on the pool, applied in one frame in the old order (same ids). Blasts stay queued one at a time.
- **Worst frame's carve ms, median of 3 (before -> after):** vrstart rocket 5.5 -> 1.1, grenade 1.9 -> 1.4, three rockets
  13.4 -> 2.2; e1m1 rocket 1.0 -> 0.7, grenade 1.9 -> 1.0, three rockets 2.3 -> 1.2. The hole comes 4 server frames after
  the blast (was 3); the third of three rockets' 13-16 (was 13).
- **Test:** `geomodperf_test.sh` budget 25 -> 5 ms, prints the frames to the hole (`perfcheck`'s "hole after"); 24/0.
  geomodx_test 11/0, geomod_test 14/0, worldholes_test 6/0, tunables_test pass, mp_test.py geomod 24/0 (host = B).

## crouchfps: no frame drop crouched at a wall (branch agent/crouchfps, 2026-12-10)

His note: "a huge FPS drop if you crouch and look at the wall" (his quicksave, e3m1 Termination Central).

- **Cause:** every trace that met the world went through `SV_MoveHoles` (world.c, the carved walls' pass-through),
  and its `buildCarveRecord` (vr_worldholes.cpp) probed the wall's thickness (`probeThickness`: up to 65
  `SV_TruePointContents` 4 units apart, more in a thick wall) *before* checking whether any carved sphere reaches the
  hit -- on a map with no carves at all too. A short line against e3m1's thick wall cost 4.4 us instead of 0.2. A
  flat-screen weapon held against a wall (`vr_flatsight.cpp` pushBack: the way back, the tilt, the slide, the room
  and raise searches, each probe a line from the eye to each of the weapon's ~50 points) traces ~1,300 lines a pose,
  three poses a frame (frame setup, client send, view entities), all meeting the wall: 13 ms a frame. Not IK or
  graphics. In a headset a weapon or hand pressed on a wall paid the same per trace.
- **Fix:** `buildCarveRecord` keeps the spheres that reach the box first and returns at once when none does; the
  thickness is probed only then. Same results (the record is only used when it returns true); the probe's cost now
  only on a carved wall.
- **Numbers (PC, flat-screen, -flatscreenmode, profiler CPU busy):** his save standing at the wall 15.8 -> 3.9 ms,
  crouched 17.3 -> 3.8 ms; one short line against the wall 4.4 -> 0.44 us (`SV_MoveHoles` 4.27 -> 0.03 us). The
  test's scene: crouched at the wall 18.1 -> 3.7 ms against 3.6 / 3.1 standing in the open (4.95x -> 1.21x).
- **Test:** `Misc/quakevr/crouchfps_test.py <agent>`: e3m1 at his spot, the shotgun held, open / crouched-at-the-wall
  interleaved three times, the wall's median CPU busy within 1.5x the open's (fails on next at 4.95x). worldholes_test
  6/0, geomod_test 14/0.
- **Left:** the flat pose's ~1,300 lines a pose against a wall still cost ~0.6 ms a pose (three a frame); computing
  the pose's wall searches once a frame would take two thirds of that.

## mpfast: multiplayer tests start faster; shots checked at both clients (branch agent/mpfast, 2026-12-10)

His words: "automated tests for multiplayer? E.g. two players entering a networked game, shooting something, and
verifying that the shot is correctly registered by both clients ... paying particular care to having fast start-up
times".

- **Where start-up went** (each scenario now prints `mp_time: <test> joined J play P quit Q total T`, the suite a table
  at its end; `summary.json` "timeline"): half the default suite (827 s of 1683) was players joining, ~5.5-7 s a
  scenario. Per client: NetQuake's `NET_Slist_f` LAN scan before every `connect` to an address (1.5 s), the clients
  started only after the server's map was up (~1 s of their own start-up in series), a dedicated server's "start" map
  first (0.3-0.5 s), the map's load ~1.2-1.7 s (mostly the progs' 323 precached models: a bespoke small map,
  vrtesthall measured, saves only 0.24 s, so none was made).
- **Changed:** `net_main.c` NET_Connect skips the LAN scan for a numeric address (`a.b.c.d[:port]`; a player's
  `connect 192.168.x.y` joins 1.5 s sooner too); `host.c`: a dedicated server honours `-nostartmap`; `mp_test.py
  join()` starts A and B while the server loads; connects by 127.0.0.1. `QVR_MP_SLOWSTART=1` (or a comma list of
  `join,connect,startmap`) restores the old start for A/B. mp_lockstep_dm (connect) and mp_geomod (connect, join)
  start as before (`SLOW_START_TESTS`): their play depends on the level's clock at the start (failed fast, passed
  slow).
- **Numbers** (default suite, before/after, a busy machine both times): joined median 6.8 -> 4.8 s, faster in 76 of
  92; joined sum 827 -> 655 s; total median 12.0 -> 10.8 s, suite 1683 -> 1613 s (+35 s of the two new scenarios).
  mp_coop alone: joined 5.4 -> 2.7-3.2 s, total 8.5 -> 5.8-6.2 s.
- **New:** `mp_shoot` (~15 s) and `mp_shoot_lag` (B 150 ms each way, ~20 s): flat A and B on a dedicated e1m1
  (`nomonsters 1`, `vr_debug_shots 1`): B kills a grunt both clients draw (server damage lines and death, both kill
  counts, `kills=` in vr_mp_status; gibs on every hit via `vr_smallgibs_full_damage 1`, drawn and heard by both; the
  death sound heard by both); A breaks a large crate (server "crate: breaks", both hear it, draw the planks); A hurts B
  (B's own health = the server's, pain heard by both) and kills him (death heard by both). 32 checks each.
- **`mp_test.py smoke`**: mp_netsafe, mp_coop, mp_shoot, mp_shoot_lag in ~45-55 s.
- **Found:** under jitter a client drops a reordered unreliable datagram whole (`net_dgrm.c`: only the server takes
  stale moves), and its one-shot sounds with it: at 20 ms jitter B missed the crate break and pain sounds. So
  mp_shoot_lag runs without jitter; the drop is a real gap (BACKLOG candidate).
- **Test:** smoke 3x passed (after the last fixes; one run before them lost a coop walk to a 537 ms hitch). Suite
  failures as on next, plus timing-sensitive ones fixed or kept slow (above).
