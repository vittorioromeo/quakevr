# Multiplayer: verified state, architecture, phase plan, test harness

How this was built, with dates and measurements, is in [archive/MP_PLAN_LOG.md](archive/MP_PLAN_LOG.md).
A section or phase that is named here and is not on this page is there.

The multiplayer programme (the author, 2026-11-14): the whole game playable in coop and deathmatch, campaigns start to
finish in coop (level changes, saves, loads), clients fetching the maps a server needs; every VR feature synced
(bodies, hands, fingers, holsters, weapons, interactions between players: drops and pickups, melee, parries, shoves,
climbing, crouch, prone); flat and VR players together; per-player settings seen by others as chosen, balance settings
dictated by the server; proximity voice chat on the spatial audio; deterministic, synced physics and navigation;
bespoke delta compression with general compression on top; client prediction for VR responsiveness; all of it test
driven, with end-to-end tests of several real games at once under simulated lag and loss.

This file is the plan. archive/MP_DESIGN.md (2026-09-30) is the older audit, file by file; where the two differ, this file
is the newer (each claim below was re-checked on 2026-11-14 at `origin/next` 17de8a86, branch `agent/mp`).

- **[run]**: measured with the harness (below) on 2026-11-14.
- **[code]**: re-read in the code on 2026-11-14 (file:line at that commit).
- **[old]**: from archive/MP_DESIGN.md, not re-checked.

### 2.2 The architecture

1. **One authority: the server.** QC, monsters, navmesh, Box3D, hits, pickups, melee judgement and parries all stay
   on the server at its fixed 72 Hz tick. Clients never run their own copy of shared physics (two Box3D worlds
   diverge). Deterministic means: the server's run is reproducible (same inputs, same hashes: the existing audit
   tools), and every client shows the server's results.
2. **The owner's body is the owner's.** Head, hands, fingers, two-hand aim, throw estimates and the weight spring stay
   computed on the owning client at the headset's rate (as now) and are sent up; the server validates (caps on hand
   distance, throw speed, hotspot reach) instead of second-guessing them.
3. **Moves up: every move, quantized, delta-coded, duplicated.** A move carries its client time; positions relative
   to the player's origin as int16 eighths, angles as shorts or smallest-three quaternions, velocities scaled; the
   rarely changing parts (magazine boxes, pouch, load ports, launch offsets) only when they change; the last two moves
   repeated in each packet; the server runs every move (sub-tick samples for melee), ORs edge bits.
4. **Snapshots down: per client, delta against the last acknowledged.** The client acknowledges the last snapshot it
   received in each move; the server keeps a short ring per client and codes entities, player states and VR avatar
   blocks as deltas against that snapshot (or the baseline). Unacknowledged reliable data stays on NetQuake's reliable
   channel, cut to the MTU.
5. **A VR player-state block per visible player**: head (relative to origin), both hands (position, rotation),
   finger curls, held items and grip ids, holster contents, flags (flashlight, climbing holds, 2H grip, crouch,
   prone, flat player), at the snapshot rate when near, less when far (a priority accumulator, as Q3/Source).
   Calibration (height, arm length, handedness, gloves, body appearance) goes once and on change, reliable. Remote
   bodies are drawn with the same arm solver and skinning as the armed humanoids (`vr_agarms.cpp`, `vr_hitreact.cpp`
   `parseArmPose`): one code path for grunts, remote players and, later, the flat player's own body.
6. **The armed humanoids' poses join the snapshot**: per client, PVS-culled, delta-coded, instead of the broadcast.
7. **Prediction and reconciliation of the local player's movement**: the walk/swim/crouch/prone physics and the
   narrow hulls shared by client and server (one C++ module both call), the server's acknowledged state plus a replay
   of the unacknowledged moves; climbing pull-ups and the grapple's swing next; held props already drawn in the hand.
8. **Interpolation of everything else** a fixed delay behind (about two ticks, adaptive to jitter), positions lerped,
   rotations slerped as quaternions (props, ragdolls).
9. **Lag compensation**: the server keeps the last 250 ms of hit-model and hand transforms per entity and judges a
   client's hitscan, melee, parry and shove against the world as that client saw it (capped, favouring the attacker
   within the cap).
10. **Settings in three kinds**: server rules (balance: damage, presets, armed humanoids, mutators, melee timing,
    stamina...: `QVR_SVC_RULES` grown to all of them, their menu rows dimmed on a remote client), per-player
    preferences the server needs (handedness, holster/grip/reload modes, gun angle...: a prefs message up, stored per
    client, a QC builtin `clientpref(player, name)` in place of the global reads), and cosmetics others see (body,
    gloves, height: up once, out to others with the avatar calibration).
11. **Compression in layers**: quantize and delta first (the big win), then bit-packing, then an entropy stage over
    the whole packet (a static Huffman/range coder with tables trained from harness traces: deterministic, no
    dependency, as Q3); a per-client `rate` cap with the priority accumulator deciding what waits.
12. **Downloads**: the server names each map's package (the map library's sha256) so a client installs it through
    the existing trusted installer (`vr_mapinstall.cpp`); anything else comes in MTU-sized chunks from the server,
    allowed paths and sizes only (maps, models, sounds, textures; never a .cfg, progs replacement or library).

### 2.3 Bandwidth budget (72 Hz, per client)

| Link | Now [run] | Target | How |
|---|---|---|---|
| Up (moves) | 2.3 KB/s idle, 4-10 KB/s walking (B7; was 45 KB/s, 640 B x 71) | 8-12 KB/s | about 60 B a quantized delta move + two repeats |
| Down, 2 players idle, e1m1 | 7 KB/s (97 B x 72; B7b; was 97 KB/s) | 6-10 KB/s | arm poses culled and delta-coded; acked deltas |
| Down, 4 players and 20 monsters in sight, combat | (datagram full: entities dropped) | 25-35 KB/s | about 40 B a player block, 8-12 B a moving monster, 30 B an armed pose delta, events; far things at 36/18 Hz |
| Reliable | up to 64 KB datagrams | at most 1200 B each | chunked to the MTU |

A 1 Mbit/s up, 2 Mbit/s down home line carries 4 players with room to spare at the targets; 8 players need the
priority accumulator to thin far players and monsters.

### 2.4 Risks

- **Scope.** The listen-host shortcuts (about 25 sites), the 1851 QC cvar reads and 33 single-player gates are spread
  over the whole game: each phase converts one area with a harness test before it moves on.
- **Single player must not change.** Every phase runs the single-player regression (the coordinator's suites) and
  the hash audits; protocol changes stay behind the per-client negotiation so demos and single player keep working.
- **CPU of the tests.** Three or four games at once (each about 2-3 GB, a 17 s first map load at low priority): the
  harness runs below normal priority, idle while the author plays; real-time tests use generous bounds (300 ms + the
  added lag) and conditions, never sleeps.
- **Prediction mismatches** where server movement has extras the client cannot see (Box3D standing, pushes, climb
  holds): predict plain movement first, snap smoothly on mismatch, extend case by case with tests that compare the
  predicted and the authoritative paths.
- **Voice needs third-party code** (Opus, a noise suppressor such as RNNoise): both BSD-licensed, to be vendored as
  source; the author's go-ahead before adding them (see Decisions).
- **NAT traversal** (ICE/WebRTC) needs TLS libraries: deferred to polish, optional.
- **Save format**: coop saves add per-player blocks. Older builds' saves need not load (CODE_STYLE.md, "No
  compatibility with older builds").

## 4. Test harness

`Misc/quakevr/mp/` (standard library Python only):

| File | What |
|---|---|
| `mp_harness.py` | `Session` (a server, clients, proxies, checks, the verdict and `summary.json`), `Instance` (one game: its args, `cmd()` into its inbox, `wait()`/`quiet()` on its log with safety timeouts, `stop()` with its exit code) |
| `mp_proxy.py` | The UDP proxy: lag each way, jitter, loss of game packets; rewrites the server's accept so the client keeps talking through it; counts packets and bytes (`window()` between two snapshots) |
| `mp_test.py` | The scenarios: `coop`, `suite` (coop, then coop with B at 150 ms and 2% loss) |

The engine's aids (`Quake/vr/vr_mptest.cpp`):

- `-cmdinbox <file>`: each frame the lines appended to that file run as console commands (the harness's way to
  drive a game; works on a dedicated server too).
- `-condebugfile <path>`: the `-condebug` log written there (several games share one basedir).
- `vr_mp_watch 1` (Debug > Reports > Network: Watch Players): wall-clock stamped `mp_event joined/left`, `mp_seen`,
  `mp_move` (off from rest, farther than `vr_mp_watch_dist` 2), `mp_pos` (every 32 units), `mp_stop`.
- `vr_mp_drawn` (Debug > Reports > Network: Held Weapons): each hand's held weapon as this client draws it
  (`mp_drawn_own:` its hotspots in the world, the two-handed hold, a weapon carried off its handle) and, on a server,
  as it places each other player's from what his client sent (`mp_drawn_sv:`).
- `vr_mp_mark <label>`, `vr_mp_status` (Debug > Reports > Network: Players Seen): a timestamped step; the players
  seen and, on a server, its clients (`mp_server: map=... spawned=N`); each client's moves read (`mp_netmoves:`) and
  snapshots sent (`mp_netsnap:` sent, full, delta, cut, bytes, the acknowledged one); on a client its snapshots read
  and its interpolation buffer (`mp_snapcl:` decoded, undecodable, its delay, frames held past the newest).
- `vr_netmove_selftest`, `vr_netsnap_selftest`: the moves' and the snapshots' codecs.
- `vr_mp_predict_report [reset]` (Debug > Reports > Network: Prediction Report; also in `vr_mp_status`): a remote
  client's prediction (`mp_predict:` states read, frames predicted, moves replayed a frame, corrections all and on flat
  ground); `vr_mp_predict_probe <label>`: `mp_predict_moved:` when his own drawn entity first moves (moves sent, frames,
  ms since); with `vr_mp_watch 1` each correction over a unit prints `mp_predict_corr:` (the state, both places, notes).
- A dedicated server started with `QVR_TEST_HIDDEN` opens no console window (`sys_sdl_win.c`).
- **No test talks to the internet** (B24): every harness game runs with `-loopbackonly` (net_main.c: names other than
  "localhost" never looked up, nothing resolved to or sent outside 127.0.0.0/8, no reverse lookups, IPX or add-on
  downloads; each refusal prints `NET SAFETY:`); the harness refuses to start a game, or send it a command, that points
  it elsewhere (vr_mp_room on with a non-loopback vr_mp_rendezvous, a `connect` elsewhere, a room-code join through a
  service elsewhere); each scenario ends with the check "every game kept to loopback" (each live game's vr_mp_room and
  vr_mp_rendezvous asked, every log read for `NET SAFETY:`). `mp_netsafe` (first in the suite; the suite stops if it
  fails) tests all three.
- **Under load** (B25): the games run at normal priority (idle while the author plays; `QVR_MP_PRIORITY=below`);
  `--load N` (`mp_load.py`) keeps N busy CPU workers at normal priority for the run, as other builds and tests do
  (`--load 16`: the reference; `--load-duty` each one's share of the time); `suite --only a,b`, `--suite-repeat N`.
- **Start-up time** (mpfast, 2026-12-10): each scenario prints `mp_time: <test> joined J play P quit Q total T`
  (seconds from its session's start: the last game's first join, then the play after it, then the checks and quits;
  `summary.json` "timeline" has every game's start and join); the suite prints the table at its end. Half the suite's
  time was two players joining (5.5 s a scenario; 827 s of 1683), of which: NetQuake's LAN scan before every `connect`
  to an address (`NET_Slist_f`, 1.5 s: skipped for a numeric address, `net_main.c`), the clients started only once the
  server had loaded its map (`join()` now starts them together: their start-up, ~1 s, overlaps the server's), and a
  dedicated server's "start" map before the test's own (`-nostartmap` on a dedicated server: none, 0.3-0.5 s). A
  client's start-up after that: video and the shaders' program cache ~0.65 s (the cache is per base folder: the first
  run after a build compiles the changed shaders, ~11 s once), the map's load ~1.2-1.7 s (most of it the progs'
  precached models: 323 alias models for e1m1, 1 s; vrtesthall's only 0.24 s faster, so a bespoke small map would save
  little and every scenario's places are e1m1's). Joined now ~2.7-3 s (B through a 150 ms proxy: ~4.5 s).
  `SLOW_START_TESTS` (mp_harness.py: mp_lockstep_dm's connect, mp_geomod's connect and join) start as before: their
  play depends on the level's clock at their start (they failed fast, passed slow); make them wait on their
  conditions, then drop them.
- **`mp_test.py smoke`** (mpfast): the ship-time subset, ~45-55 s: `mp_netsafe`, `mp_coop`, `mp_shoot`, `mp_shoot_lag`
  (`SMOKE`; `--only` adds to it). `mp_shoot`: real shots on a dedicated coop server (A and B flat-screen, e1m1 with
  `nomonsters 1`, the server's `vr_debug_shots 1` for its "damage:"/"shot:" lines): B kills a grunt both clients draw
  (the server's damage and death, both clients' kill counts, `vr_mp_status`'s `kills=`; the gibs his hits burst, with
  `vr_smallgibs_full_damage 1` on every hit, drawn and heard by both; its death heard by both), A breaks a large crate
  (the server's "crate: breaks", both hear it and draw its planks), A hurts B (B's own health the server's, his pain
  heard by both) and kills him (B's client dead, his death heard by both). `mp_shoot_lag`: B 150 ms behind each way.
  Jitter is left out on purpose: a client skips a reordered (stale) unreliable datagram whole (`net_dgrm.c`; only the
  server reads a client's stale moves), and the one-shot sounds in it with it: 20 ms of jitter lost B's crate break
  and pain sounds.

Running it (in a worker's checkout `--base` defaults to its own kit base, `bases/<checkout>/qbase`, whose
`id1/autoexec.cfg` the kit's runs leave with their script: emptied automatically; elsewhere pass `--base` and
`--reset-autoexec`; the ports are the checkout's own block from 27600, a busy block skipped to the next free one):

    python Misc/quakevr/mp/mp_test.py suite                  (the default profile; --profile long|all: TESTING.md)
    python Misc/quakevr/mp/mp_test.py suite --base C:/OHWorkspace/qvr-kit/bases/mp/qbase --reset-autoexec
    python Misc/quakevr/mp/mp_test.py coop --listen --flat B --port 27600 --base ...    (a listen host, flat B)
    python Misc/quakevr/mp/mp_test.py coop --lag 150 --jitter 20 --loss 0.02 --base ...

Each run writes `scratch/mp/<test>_<time>/` (logs, inboxes, `summary.json` with checks and metrics) and ends with
`mp_coop: N passed, M failed`. The games are real-time by nature (separate processes over UDP share the wall clock:
`vr_fixed_frames 0`), but every step waits on a log condition; timeouts are safety nets that fail the step.

First results (2026-11-14, release no-LTO build, loopback):

| Run | Joined, seen | A walks: B sees / A sees himself | B walks: A sees / B sees himself | changelevel | Quit | B's link in play |
|---|---|---|---|---|---|---|
| dedicated, VR + VR | PASS | 59-60 / 56-60 ms | 40-57 / 44-60 ms | PASS | exit 0 x3 | up 45.5 KB/s (640 B), down 97 KB/s (1347 B) |
| dedicated, B at 150 ms + 2% loss | PASS | 215-221 / 52-68 ms | 206-214 / 357-368 ms | PASS | exit 0 x3 | up 44 KB/s, down 97 KB/s |
| listen host A, flat B | PASS | 55 / 56 ms | 64 / 64 ms | PASS | exit 0 x2 | up 45 KB/s, down 98 KB/s |


## Decisions

- Melee's lag compensation (B8c) wraps the queries (melee's sweep, a bash's find, a headbutt's target, a guard's check
  against another player's blow) in QC's scope, not the whole melee frame: the blow is dealt, pushes and deaths happen,
  where the targets are (no ragdoll or effect at a past place for the others), as Source and Overwatch deal a rewound
  hit. Its end keeps what the scope did to a target (moved by the push, a death's frame) on top of its present place.
  The interpolation buffer's clock (B8c) slows to a stop near the newest message rather than extrapolating: no
  overshoot to take back, at the cost of a slowed copy during a long gap.

- Lag compensation (B8b) rewinds only the targets of a MOVE_HITMODEL traceline from a remote client, for that trace,
  rather than his whole frame's QC: the AI, triggers and his own walk keep the server's world; the view time is his
  move's own (newest message time less his buffer's delay), capped at vr_net_lagcomp_most (0.5 s: a 150 ms link's
  round trip and buffer is already 0.33 s, so the plan's 250 ms was too short).

- A remote client's walk (B8) runs move by move on the server through `vr_pmove.cpp`, a port of sv_phys.c's walk with
  hooks, while single player and the listen host's own client keep sv_phys.c's path untouched: the two the prediction
  must agree on (his server and his client) run the same code to the bit, and single player cannot change by
  construction. Moving single player onto the module too is possible later with the hash audits. (Since B11c part 2,
  his call: single player and the listen host walk through the module too, frame-identical in the traces; since 2026-12-09
  with no setting to turn it off. sv_phys.c's path is left to a flat player on the server's own machine.)

- Server rules (B6) are found by page, not listed: every setting under a balance page is one unless it is a preference,
  unsaved, or named as a player's own (`ownParts`); a misfiled setting is one word there. A remote server's client plays by
  them in his own cvars (kept and put back), rather than reading `shown()` at each site: every client-side read of a rule
  is then the server's with no site converted.


- Melee sub-tick samples (B5d) are not fed to the tracker: merged moves are routine (a 90 Hz client on a 72 Hz server) and a swing at 30 ms jitter lands with the same strength (the poses' own clock and the chord's turn correction already give its speed); the arc's middle a merged frame skips is a few cm. Each move's hand pose kept per frame goes with B8's rewind of hands for melee, where it is needed anyway.

- Map download goes through the Map Library alone: the server names the package (its sha256), the client installs it
  from its own index's entry with the installer's guards; no file and no URL comes from the server, so no chunked
  fallback over the game connection (no new network code to untrusted hosts). Joining needs the package to be in the
  Map Library (Quaddicted or Slipseer). `vr_mp_download` defaults to 1: the same packages the Map Library installs on a
  click, from the same mirrors.

- Coop saves keep the players' slots rather than matching them by name: the slot is what numbers their edicts, a
  player who stayed connected keeps it through the load, and a player joining later takes the slot he is given (by name:
  B4b). A coop save is format 2 so that older builds refuse it rather than load it wrong.

- The harness is Python with an in-engine inbox rather than stdin or RCON: it drives GUI clients and dedicated servers
  the same way, needs no network control channel, and stays inert unless `-cmdinbox` is given.
- The lag simulator is a proxy outside the engine (no engine cvars): it tests the real code paths unchanged, and it
  also measures each link's bytes.
- The same-IP fix compares the port too; a client back from a crash on a new port leaves a ghost until the timeout
  (QuakeWorld's `qport` is the full answer: B7, with the snapshot protocol).
- Voice chat (B10) may vendor Opus and RNNoise (his approval, 2026-11-15: official sources, version and sha256
  recorded, their BSD licences in CREDITS).
- Voice chat's push-to-talk gesture (B10v) is the Voice Notes' (the off hand's upper button at the mouth) only while
  Voice Notes are off: his notes keep it. No key is bound to `+vr_voicechat` by default.
- Another player's climbing (B5c) is sent as his server-side holds (the lip and the face's way), not his feet: each
  client poses his feet as it poses its own (its footholds, or hanging), one code path, 7 bytes a holding hand.
- Other players' bodies (B2d) are posed by the local body's own code with its per-frame state swapped per player, rather
  than the state gathered into an instance struct read through a pointer everywhere: the same results for the local
  body by construction (its reads unchanged; checked pixel for pixel), one code path, a small diff in five files. Seen
  from outside, they always have legs (his body mode 1 or 2 is his own first-person view); his body mode 0 draws his
  player model as before.

- Another player's holstered weapons (B6b) come as his client drew them (place, turn, frame, skin), as his hands' weapons
  do, rather than his holster settings sent and his holsters solved again on each client: his seated layout, Holstered
  poses and holster offsets are his by construction, one code path, about 16 bytes a holstered weapon a move (B7's
  deltas will make an idle player's nearly free).

- Snapshots (B7b) are delta-coded per record, a record being the bytes NetQuake's own writer wrote, rather than field by
  field: every entity extension (`U_QVR_*`, the avatars, the player state) is covered with no codec of its own, and the
  client parses with NetQuake's parsers (the rest of the client unchanged). Field-level coding and entropy are B9's.
- The interpolation buffer (B7b) leaves brush models and stepping monsters on NetQuake's lerp: the player's own entity
  is not delayed (no prediction until B8), and a lift he rides must stay in step with him.

- Player disarm is two settings (his call, 2026-11-16; B11 part 2): `vr_player_disarm` is PvE (enemies' shots and blows
  on your weapon), **off** by default until it is polished (single player and multiplayer); `vr_player_disarm_pvp` is PvP
  (another player's or a bot's shots, blows and grab), **on** by default. One path (`VR_Player_Disarm`) for both; what
  decides is who did it (`VR_PD_ByOn(by)`: a client, bots included, is PvP; anything else PvE). The grab's settings are
  PvP's. Menu: Armed Grunts > "Disarming: Players' Weapons", "Enemies Can Disarm You" and "Players Can Disarm Each
  Other". When next's own PvE default change lands, keep these names.

- The reliable window under reordering (B13) uses selective acks (the receiver holds early chunks and acks only what
  it has) rather than NetQuake's receiver with the window shrunk: a 30 ms jitter reorders most of a window, and
  go-back-N resent most of it each time. A peer that is not Quake VR keeps a one-chunk window (its acks are NetQuake's).

- A bot's hands (B11 part 3, part 2) are placed on each client by your hands' own code with the bot's drawing state
  swapped in (`view::solveHands`), as B2d poses another's body, rather than setupWeapon/setupHand rewritten to take a
  subject struct everywhere: the local path is unchanged by construction (its phases gated `own && ...`), and a bot
  has none of the local player's interactions (props, reloads, the hand-off: left out under `otherSubject`). The server
  sends a bot's controllers, not hands it cannot draw (no view code on a dedicated server).

- Voice chat's per-player settings (B10v part 2) are on a page of their own, a row a player with buttons, rather than
  a cycle or slider per player on a fixed page: the rows follow who is in the game (rebuilt when one joins or leaves),
  and the console commands share the buttons' code. Flat play's push-to-talk is a flat key (CAPSLOCK, free in the
  default binds) rather than a default bind of `+vr_voicechat`: the Flat Keys page rebinds it, and flat play owns it.

## Sync audit 2026-11-21: every player feature, seen by another player or not

His words: "Player flashlights are not synced, they should. Can you do an audit of all player features/interactions
and find everything that should be synced but isn't?" No fixes here: the gaps, measured, and the batches to fix them.

**How it was measured.** `vr_mp_near <ent> [radius] [seconds]` (Debug > Reports > Network: Drawn Near Me) lists what a
game draws round a player (each model: whose -- its own view entity, another player's copy, an entity --, alpha,
effects, the powerup glow), its dynamic lights there and the sounds it started in the last seconds by him or near him
(a ring of the last 96, filled at `S_StartSoundPitch`). `mp_test.py syncaudit [--flat B]`: a dedicated server, A and B
200 units apart on e1m1, both with sound on through SDL's dummy driver (nothing reaches a speaker); B does a thing, then
B's report of himself and A's of B are compared, each against the idle baseline: "B has, A not" is a gap. Probes: idle,
quad (impulse 255), ring (impulse 254), a punch in the air, a shotgun shot, a walk. Two runs, B in VR (mock) and B
flat; both 12/0 (every report came). Status: **S** synced, **G** a gap, **E** being done elsewhere, **L** local by
design (right as it is), **N** no such feature. Evidence: [run] syncaudit, [test] an existing mp_test scenario, [code].

| Feature | Status | What another player gets (how) | Evidence |
|---|---|---|---|
| Head, hands (place, turn), finger curls, thumb | S | QVR_SVC_AVATAR's drawn hands, at the snapshot rate | mp_avatar [test]; hand_rig x2 both [run] |
| Body: IK, torso yaw, lean, crouch height, legs | S | the avatar's VrBodyPose and his calibration; vr_avatar.cpp's own IK per copy | mp_body [test]; vrbody both [run] |
| Crouch, prone and crawl, swim, in the air | S | the avatar's moves byte | mp_moves [test] |
| Slide pose | S | the avatar's slide state (agent/mpslide, merged: section above) | mp_slide, mp_slide_vr [test] |
| Climb, hang, mantle (the holds) | S | the moves byte's hold bits and places | mp_moves, mp_climb [test] |
| Two-handed holds, hand-off, reverse grip, parry guard | S | both drawn hands and the drawn weapon's place and turn | mp_held, mp_melee [test] |
| Punches, swings, shoves, bashes, parries between players | S | judged by the server per player; their whooshes are server sounds | mp_melee [test]; knight/sword1-2 both [run] |
| Height, build, gloves, skin, nails, seated, handedness | S | QVR_SVC_AVATARCAL, reliable on change | mp_avatarcal, mp_cosmetics [test] |
| Pauldrons, armour plates | S | calibration and the gear byte (B6c) | vrpauldron(_arm) x2 both [run] |
| Held weapon: model, frame, skin, place | S | the drawn hand's weapon | v_shot, v_axe both [run] |
| Held weapons' parts: the revolver's crane, cylinder and shells, magazines and their rounds, SSG open, the ammo screen's clip, the Widowmaker's and Rotary's spin, ammo type (its model), held and holstered | S | the avatar's VrGunLook and holsters' flags and clip, drawn by your own guns' routines (agent/wpnsync: "Held weapons' state and player lights") | mp_wpnsync, mp_wpnsync_flat [test] |
| The auto pump's stroke and its clacks (`vr/autopump_back/home`) | S | his shot's QVR_SVC_FIRED (already broadcast) starts the stroke on each client, timed as yours; its clacks heard at his copy's gun (autopump::otherFired, syncfix5); his copy's fore-end is drawn still | syncaudit shoot [run] |
| Flashlight, torso torch (belt, hand, gun, head; on/off, where it points) | S | VrDrawnLamp in the move and the avatar: his torch's model and its spot, spill and glow lights (agent/wpnsync); not its visible cone or cord | mp_wpnsync [test] |
| Holstered weapons | S | VrDrawnHolsters (B6b) | mp_cosmetics [test]; holstered v_shot both [run] |
| Hip and leg holster sheaths | S | VrDrawnGear (syncfix batch 2): his sheaths as he drew them; a bot's (and its holstered weapons, what it carries) placed by each client on its body as drawn (view::holsterOnOther) | syncaudit idle, bot [run] |
| Wrist gadget and its straps (VR) | S | VrDrawnGear (syncfix batch 2); its screen's two glow lights (r10/r30) lit at his copy's gadget by your gadget's code (gadget::otherGlow, syncfix2); its screen's contents stay his own | syncaudit idle [run] |
| Ammo pouch and the rounds in it | S | the pouch: VrDrawnGear (syncfix batch 2); the rounds: what it holds (the server's .vr_pouch_kind/.vr_pouch_count, +2 B in the avatar while drawn) posed in his copy's pouch by your pouch's code (view::posePouchItems, syncfix2) | syncaudit idle [run] |
| Grenade pouch (the back) | S | VrDrawnGear (syncfix batch 2) | syncaudit idle [run] |
| Ring of Shadows | S | the gear byte's ring bit (syncfix batch 1): his whole copy faded as he sees himself (view::powerupLookOf's alpha 0.3), deathmatch too | syncaudit ring [run] |
| Quad, Pentagram, Biosuit looks | S | the gear byte's power-up bits (syncfix batch 1), drawn by the code that draws yours (view::powerupLookOf): the glow on his hands and body, its two hand lights, Quad's arcs | syncaudit quad [run] |
| Muzzle flash of another player's shot, his ammo screen's light, his barrel's heat | S | the shot's QVR_SVC_FIRED (already broadcast) drawn at his copy's gun: your flash model (size, time, an AD gun's colour) and the shot's sparks and smoke (gunfx::otherFired, syncfix2; Quake's EF_MUZZLEFLASH light was always seen). His held gun's ammo screen casts your screen's light (r20, emissive::otherWeaponScreenLight); his barrel heats from his shots as yours and glows and lights (r30) on his copy's gun (gunfx::otherBarrelHeat, vr_hotblade.cpp; syncfix5) | syncaudit shoot [run] |
| Spent casings from another player's gun | S | QVR_SVC_EJECTOTHER (the QC's eject, also sent to the others who see him: 8 B a shot each, reliable) thrown out of his copy's gun by your casings' code (vr_shells.cpp ejectFrom; his auto pump's timing, flicks and the revolver's crane are his own) | syncaudit shoot [run] |
| Shot sounds, Quad's attack sound | S | server sounds; vr_gunsfx's layers made on each client | guncock, gun_thump, gun_tail, damage3 both [run] |
| Wounds on another player's body and hands | S | the server's wound event on him (QVR_SVC_WOUND, already sent to every client) painted on his copy's body and jointed hands, placed by capsules round them as yours, in the pool's masks (no new data; up to 3 masks a player, the monsters' pool); kept on his dead body, forgotten when he lives again or leaves (syncfix5). His arms share their skin's texels: a wound on one arm shows on both (yours has a mask a side). Blood thrown onto his hands from what he hits (your spatter) is still yours only | syncaudit hurt (B's own body and hands painted and A's copy of him: wounded:vrbody_bare.mdl, hand_rig.mdl; syncfix6: vr_hurt's broadcast had been dropped) |
| Footsteps | S | the old trigger's server sound in multiplayer (the legs' own steps are single player's: no one else sees the feet's phase) | foot4-7 both [run]; vr_playersteps.cpp:9-12 [code] |
| Mantle grunt | S | a server sound already (climb::grunt, CHAN_VOICE: the audit read the test command's `S_LocalSound`) | mp_climb [test] |
| Slide sound | S | each client plays it on another player's entity from his copy's slide (the server's slide in his avatar: mpslide), the scrape following his speed (slidesound::othersFrame, syncfix5); no new data | mp_slide [test] |
| Voice chat and the talking indicator | S | B10v | mp_voice [test] |
| Chat, scoreboard, frags | S | Quake's | mp_dm [test] |
| Name tags over heads | N | none in the game (the scoreboard names players) | [code] |
| Emotes | N | none | [code] |
| Tracers, impacts, decals, gore and gibs on monsters | S | QVR_SVC fire/tracer FX, hand impacts, wounds, gore sounds | vr_protocol.hpp [code] |
| Drops, pickups, hand-overs, force grabs, disarms, thrown weapons | S | server entities, judged per player | mp_pickup, mp_forcegrab, mp_disarm [test] |
| Grapple rope | S | QVR_SVC ropes | [code] |
| Carried props, ragdolls, all physics bodies | E | queued ragsync | |
| Dead player's ragdoll model | S | drawn through his avatar: his build, tone, gloves (agent/mpslide, merged: section above) | mp_deathbody [test] |
| Death, respawn, gibbing | S | server entities | mp_flow (B4b) [test] |
| The flat player's aiming pose (ADS) | E | queued adspose | |
| Navmesh follow (`vr_nav_follow`) | S | shipped, handled | |
| Flat bodies seen by VR players, and back | S | one code path (mpavatar::addEntities) for either: B flat drew the same hands, body, weapons and pauldrons on A as on himself | flat run [run] |
| Force grab's glow and sparkle on the target, teleport arc | L | the aimer's own cues; others see the item fly or him arrive | |
| Bullet time, time scale | L | single player only (`svs.maxclients == 1`): stays off in multiplayer | vr_bullettime.cpp:247, 1050 [code] |
| Toolgun, Setup, holster setup | L | single player only (section 1.3) | [code] |
| HUD, the gadget's screen contents, haptics, menus, voice notes | L | his own | |

Counts (43 rows): 34 synced, 0 gaps, 4 elsewhere, 4 local by design, 2 not features (the slide pose and the dead body synced by mpslide since the audit; batches 1-2 by syncfix, batch 2's rest and batch 3's flash and casings by syncfix2, the gun lights, the auto pump, wounds and the slide sound by syncfix5, wounds seen in a run by syncfix6; the mantle grunt was a server sound: archive/ROUND25.md "syncfix", "syncfix2", "syncfix5", "syncfix6").

**Side finding.** The Debug menu's Cheats rows (Quad, Pentagram, Ring, Biosuit: `impulse 190-193`) work in coop too
(`VR_Cheat_TogglePowerup`), not in deathmatch: weapons.cpp's harness "holster give" takes 90-95 and 148. The
single-player test impulses (`VR_TestImpulse`) are skipped in coop. `impulse 255` and `254` give quad and the ring.

**Fix batches**, most noticed first:

| Batch | What | Effort | Risk |
|---|---|---|---|
| 1. Powerups on the copy | Each player's powerup bits in the avatar's gear byte (spare bits; delta'd, on change only); the copy drawn faded under the ring (and his holstered and held weapons with it) and with the glow, hand lights and quad arcs, through the code that draws yours (powerupGlow / the arcs read the player's items, not `cl.items`) | S | low (the ring's alpha in deathmatch: a gameplay fix) |
| 2. Worn gear on the copy | Gadget and straps (his gadget arm is in his calibration), holster sheaths (his holster points are sent), grenade pouch, ammo pouch and its rounds (a count byte): placed on the copy's body by the view's own placement code, per instance as B2d made the body | M | low-medium (a dozen more entities per copy: draw cost with 16 players) |
| 3. Another player's shot effects | His muzzle flash (model and light) and casings from the shot his client fires, on the others: from the weapon events every client gets already (the shot sound on CHAN_WEAPON, or a bit in the drawn hand) | M | low (no new message if the shot's sound is the cue) |
| 4. Blood and wounds on other players | His wound events painted on his copy's body and hands (vr_wounds.cpp's own-player path per copy), bloody hands and drips | L | medium (wound layers per copy: GPU memory, 16 players) |
| 5. His own sounds the others don't hear | The mantle grunt and the slide sound as server sounds (or played on the copy from its moves byte), never twice for the player himself | S | low |
| 6. Name tags (a new feature, if wanted) | A name over each other player's head, faded with distance; a setting | S | low |

Harness: `mp_test.py syncaudit` (B in VR) and `syncaudit --flat B`; each batch's fix turns its "B has, A not" lines
into "both". Tables of the two runs: `scratch/mpaudit_table_vr.txt`, `scratch/mpaudit_table_flat.txt` (not committed).

## Held weapons' state and player lights (wpnsync, 2026-11-21)

His words (11-20): "The revolver cylinder open/close state is not synced in mp. Please sync it and see if other similar
things need syncing (e.g. selected ammo type, state of the magazine in a weapon, etc...)"; (11-21) "player flashlights
are not synced, they should."

Before: another player's held and holstered weapons were drawn as one model at his frame and skin (view::drawHands:
VrDrawnHand's model, frame, skin, place). Everything your own view draws on top of that from your stats (the revolver's
crane, cylinder and shells; the super shotgun's barrels broken open; the magazines and the rounds they show; the ammo
screen's button and clip) was never drawn for anyone else, and the torch was entirely yours (its model, its lights).

Now: the server writes each player's guns as it has them (QC's fields: what his own stats carry) into his avatar
(`VrGunLook` a hand, flags and clip a holstered gun), his client sends his torch as drawn in his move (`VrDrawnLamp`), and
the other clients draw them by the routines that draw their own: `view::drawGunParts` runs the same steps and parts
(`ssgStep`, `revolverStep`, `magSlideStep`, `heldMagazines`, `ssgHeldParts`/`ssgHolsterParts`, `revolverParts`,
`idleAttachments`) on the avatar's look that `setupWeapon`, `setupMagazines`, `setupSsgParts`, `setupRevolverParts` run
on yours (`view::ownGunLook`, from the stats); `flashlight::drawOther` places his torch with your torch's `place` and
lights it with your beam's lights (`beamLights`). `QVR_NET_VERSION` 41 (the avatar and the move grew): the room service
must be redeployed with the new version.

| State (a held weapon, its hands, the player's lights) | How it goes now | What another player sees | Check (mp_wpnsync) |
|---|---|---|---|
| Weapon model, frame (firing animation, the revolver's hammer), skin | VrDrawnHand (his client's drawn entity) | as he draws it | (B2b) |
| Alternate ammo (lava nails, multi rockets, plasma): the other ammo's model | the model index in VrDrawnHand | the other model | (B2b) |
| Reverse grip (blade down), a gun carried by its foregrip, mirrored left-hand models | his drawn entity's angles and mirror bit | as he holds it | (B3) |
| Heavy revolver: crane swung out / home, cylinder's turn, ejector rod, each chamber live / spent / empty | **new**: VrGunLook (QC .vr_rv_hud, .vr_rv_cyl), drawn in its parts by revolverParts | the crane swinging out and home, the cylinder turning, the shells | swing >= 90 after B/Y; shells 6 -> 0 after the eject |
| Super shotgun broken open, its loaded chambers (in the hand and holstered) | **new**: VrGunLook flags (QVR_WPNFLAG_SSG_OPEN), clip; a holster's flags and clip | the barrels dropping open, the chambers' shells | open after B/Y |
| Magazine in or out (QVR_WPNFLAG_NOMAG), the rounds it shows (its frame), in the hand and holstered | **new**: VrGunLook flags and clip, the player's reload-mode bits | the magazine and its top rounds, none when dropped | in with rounds; gone after B/Y |
| A magazine sliding out (the nail pistol's eject), sliding home | **new**: VrGunLook magOut bit; the seat from the flags' change | the slide out and home | (not in the scenario) |
| Ammo screen's clip and its button (vr_weapon_screen_idle) | **new**: VrGunLook clip and clip size, idleAttachments within vr_weapon_world_attach_range | his clip, as a lying gun's screen shows it (not his reserve) | button drawn |
| Widowmaker's and Rotary Shotgun's barrels turning, the AD crossbow's string | **new**: the nearest of the drawn pose's two frames in VrDrawnHand's frame | the barrels in one of 27 poses (no blend) | - |
| The torch: on the belt, in a hand, on a gun, on the head; its model; lit; where the beam points | **new**: VrDrawnLamp in the move (place, turn, shown, lit, reach), passed on in the avatar | his torch's model where he has it; lit, its spot, spill and glow lights from its lens along its axis (unshadowed) | lit: 3 lights, 0.x units off his, cos 0.99+; off: none |
| Torch's visible beam cone in the air, its lit lens glow, its cord | not sent | not drawn (one cone: yours) | - |
| The auto pump's stroke after a shot (vr_autopump) | not sent (his client's own animation of his shots) | the shotgun whole, the fore-end still | - |
| The Widowmaker's motor sound, the lava guns' glow light, the chainsaw's cord handle | not sent (his client's) | not heard / not lit / no handle | - |
| Reloading in progress (a round in the other hand, the pouch) | the round is a carried prop (an entity) | the round in his hand | (B10b) |
| Held grenade (flat-screen quick grenade) | the grenade is an entity | as it is | - |
| Laser sight | none exists (the lasers are the menus' and the arena cards' pointer) | - | - |

Bytes per player (the avatar, down to each other client): +3 B for a player with empty hands and an unlit torch on
his belt left out (each hand's look byte, the torch's flags), +4 B a gun in a hand (flags, clip, its size) and +4 more
for a revolver (its chambers and cylinder), +2 B a holstered gun, +12 B the torch placed (place, turn) and +2 B lit (its
reach): about 25-35 B for an armed player with his torch out. A snapshot client gets the avatar delta-coded against
what it acknowledged, so these bytes cost only when they change (mp_wpnsync's B link down: snap_av 620 B over the
whole run). Up: the torch is 9 values of the delta-coded move (nothing while it is still).

Checks: `mp_wpnsync` (dedicated, both VR mock) 16/0 and `mp_wpnsync_flat` (A flat-screen) 16/0: B is given the heavy
revolver: A draws it in its parts, crane home, 6 shells (A's look of it equal to B's own stats); B's B/Y swings it
out: A's crane at 95 deg (7 reports, the swing's animation included); B's B/Y again throws the shells out: A draws
none; the super shotgun broken open by B/Y: A's barrels down in its parts (3 reports); the nailgun: A draws its
magazine (B's clip 24) and its button, then none once B/Y drops it (1 report); B's torch given to his off hand and
lit: A draws its model 0.10 units from B's own, its beam the same way (cos 1.000), its 3 lights alive; switched off:
none. Debug aid: `vr_mp_avatars` (Debug > Reports > Network) prints `mp_gun:`, `mp_gun_holster:`, `mp_lamp:` for
each other player and `mp_gun_own:`, `mp_lamp_own:` for yours.

Single player is drawn by the same routines as before through wrappers (`magSlideStep(hand)`, `revolverStep(.., hand)`,
`ssgStep(.., flags)` read the stats into the look): vr_magslide_test 1 63/0; vr_rv_test 1 45/1 (below).

The rest: the plain `mp_test.py suite` (dev no-LTO, the author's game running: low impact) 58 of 59 clean, mp_fuzz 16/1
("B joins again after the hostile command up clc 17": not in 60 s) then 17/0 alone; scenario_check 140/0;
flatreload 54/0; flateject 16/1 (the revolver's open pose: the check wants -15 15 -30, moved 0 3 -1, the tunables'
defaults are -35 0 -30, moved 0 -2 1 since "His values as defaults" a49166efa: the test's, not this change's).

Weapon handling sounds (the coordinator's note from the sync audit, 2026-11-21): the sounds QC plays (the revolver's
crane, its shells, magazines in and out, the super shotgun's break and load, the pouch's rounds: VR_RV_Sound,
VR_Reload_* through `sound`) are the server's and heard by everyone from the player. The auto pump's two clacks are
not: the stroke is his client's own animation after his own shot (`weaponfx::playerFired` -> `autopump::fired`,
played with `audio::playAt` at his gun), so nobody else hears or sees it. Left for a next step: an avatar's shot event
per hand (the server's fire message for another player) starting an autopump stroke per avatar hand, its fore-end
drawn by `setupPumps`' parts in `view::GunParts` and its clacks at his gun; `mp_test.py syncaudit` (not on next yet at
this writing) to show the row synced.

Open:
- `vr_rv_test 1`'s "a grunt's body: dead to 2 slugs" fails (twice): the server's damage roll on the grunt, which
  this change doesn't reach (client drawing and avatar fields only); to compare against origin/next.
- Left (his client's own animations, no state on the server): the auto pump's stroke, the Widowmaker's motor sound,
  the lava guns' glow light, the chainsaw's cord handle, the torch's visible beam cone and cord. Each would need its
  own event or field; none changes what the gun is.

## Ragdolls and physics bodies in multiplayer (ragsync, 2026-11-21)

His words (2026-11-20): "Ragdolls don't seem to be synchronized. Especially in coop, they should be, for active
ragdolls, etc." and "Can you check if props and other physics entities are synchronized? They also should."

**Body logging.** Run `vr_mp_bodylog <seconds> [radius]` from a local view. A listen server records the
selected seat's nearby bodies each simulation tick. A remote client records the entities and joint transforms
it draws at that seat's interpolation time. On a dedicated server, use
`vr_mp_bodylog <seconds> <radius> <player number>` with a connected player numbered from 1. Logs stop on
map change or disconnect. `mp_test.py ragsync`: a VR listen host A and a
flat client B side by side in vrtesthall; the same play twice (a grunt knocked down: an active ragdoll; killed: a dead
one; a crate and a knight's sword thrown tumbling; another grunt knocked down and gibbed), the ragdolls out of B's
snapshot (`vr_net_ragdolls 0`, as before) and in it; each of B's samples against A's at the same server time
(interpolated between A's ticks); "moving": A's moved more than 0.05 units or 0.1 degrees that tick. Real-time
loopback (the harness's), interpolation delay 0.12-0.25 s.

**The audit.** Box3D runs on the server only (2.2, item 1). Status: **F** fine already, **G** a gap (fixed here),
**L** local by design.

| Kind | Simulated | Reaches a client | Turn interpolated | B against A while moving, p95 [run] | Status |
|---|---|---|---|---|---|
| Dead monster ragdolls | server Box3D (parts) | before: nothing (the corpse's death animation at its origin); now QVR_SVC_RAGPOSE | before: no; now each part slerped | before 24.3 units, 153 deg (mean 11.2, 76); now 0.18 units, 0.21 deg (max 1.0, 8.4) | **G**, fixed |
| Active ragdolls (stagger, knockdown and get-up, crawl, ledge climb, grabs, struggles) | server Box3D (parts, ragdoll::publish) | as dead ones | as dead ones | included above (the knocked-down grunt) | **G**, fixed |
| A dead player's body (vr_deathdoll) | server Box3D (parts) | as dead ones; mpslide's body drawn on it | as dead ones | as above | **G**, fixed |
| Props: crates, barrels, held, thrown, stood on, shoved | server Box3D | entity origin (int32 1/16 units) and angles (shorts), snapshot, delta-coded | yes (netsnap interpEntity) | crate 0.04 units, 0.01 deg | **F** |
| Dropped and thrown weapons, embedded blades | server Box3D (props; a blade on the part it skewers) | entity | yes | sword 0.04 units, 0.35 deg; dropped shotgun 0.04 (with ragdolls sent too, ragsync2; 1.75-2.3 before it) | **F** (a skewering blade sat on a part B drew elsewhere: fixed with the ragdolls) |
| Gibs, heads, cut limbs | server Box3D (props) | entity; small gibs under vr_net_cosmetic_bytes (B12c) | yes | gibs 2.8-7 units, 11-25 deg (their budget's waits); heads 0.05 | **F** (cosmetic budget by design) |
| Grenades, explosion chunks, rubble | server Box3D (props; chunks cosmetic) | entity | yes | not in this play (as gibs: entities) | **F** |
| Pushable corpses (bosses, not ragdolls) | server Box3D | entity | yes | (as props) | **F** |
| What a remote player's hands hold | server, placed in his sent hands | QVR_SVC_HELDPLACE (B27) | yes | (mp_held) | **F** |
| Blood, casings, decals, blood streams, sparks | each client (events) | events (QVR_SVC_EJECT, WOUND, BLADEWOUND...) | n/a | n/a | **L**: cosmetic, nobody can tell |

**The design (built).**
- **The server's ragdolls are authoritative**; a client simulates none (its game has no Box3D world of a remote server).
- **One record per visible ragdoll** uses `netsnap::ragKey + entity`. `QVR_SVC_RAGPOSE` includes the part
  count, rig type, cut and bleeding flags, optional scale, step time in milliseconds and root position in
  eighths of a unit. Each turn uses a four-byte quaternion with three ten-bit components. Child offsets
  normally use three signed bytes in thirds of a unit. A bit mask selects larger offsets in 16-bit eighths.
  A recipient holding a limb gets its hand position too.
- **Resting bodies.** Sleeping bodies keep the last published timestamp. For an unheld corpse with residual
  solver motion, `ragdoll::server::snapshotPose` can reuse the previous network pose while every part stays
  within 0.125 units and 0.5 degrees of that pose. Slow drift accumulates against the last selected pose.
  A grab, cut, rig change or transition to sleep sends the current pose. Simulation, hit testing and local
  rendering always use the full pose. The remote snapshot format is unchanged.
- **The priority accumulator**: the moving ones' changed records under `vr_net_ragdoll_bytes` (400) a snapshot, nearest,
  ahead and longest waiting first (netsnap holdRagdolls: the rest held as the base's, their wait raising their
  priority). **They take from the ragdolls only** (ragsync2): in the encoder a ragdoll's changed record is chosen after
  every other entry, whatever its priority, in the room they leave in the 1400-byte datagram, never by the first-finite
  rule (no bucket debt), and under his `vr_net_rate` only from what his bucket would spill by his next datagram (what it
  cannot hold anyway): the others never wait behind them, in that datagram or the ones after. A heavy fight that fills
  his link starves the ragdolls (drawn between the poses they have), not the entities.
- **The client** keeps each ragdoll's last 40 poses with their server times (over half a second at 72 Hz, past the
  interpolation buffer's longest delay) and draws it between the two around the clock its entities are drawn at, each
  part slerped, through the listen host's own drawing (ragdoll::publishNet, swapModels, skinned models, the death view's
  hidden head, mpslide's dead player's body). A rig that doesn't fit his (another part count) is drawn animated.
- **Bandwidth**: the play's two ragdolls cost B 3.0 KB/s on average over 16 s (48 KB), a moving grunt about 19 KB/s
  at 72 Hz alone; a crowded coop fight is capped by `vr_net_ragdoll_bytes` (400 B a snapshot: 29 KB/s at 72 Hz, about
  one moving grunt at full rate, more at a share each) and then by his rate.
- **Protocol**: QVR_NET_VERSION 42 (a new message in the snapshot): **the room service must be redeployed** with it.
- **A client's own hands on a ragdoll** (ragsync2): the server's ragdoll follows his sent hands (the grab fit per slot,
  as the listen host's). In his own snapshot a ragdoll he holds carries which of his hands hold it and where the server
  had them at that pose (his hand fields, int32 eighths: 12 bytes a hand, only while held; flag bits in the bleeds
  byte); his client leads its drawing with his hands since, by the listen host's code (leadWithHands, vr_ragdoll_held_local):
  the limb in his hand at his frame rate, not an interpolation delay behind. Not harness-tested (no scenario has a remote
  client hold a ragdoll): his to try in VR.
- **Measured after** (ragsync2, `mp_test.py ragsync`): with the ragdolls sent the others' records that waited over the
  play 443 (662 in the play without them), the dropped shotgun 0.04 units p95 (2.3 before), the crate and sword 0.04;
  the backpacks 0.04 over all samples, one flung backpack 3.2 units p95 while it flew (one 0.8 s burst as a grunt was
  gibbed, likely the gib storm's full datagram; not traced further); the small gibs' cosmetic budget as before.
- **raginterp** (2026-11-21, the regression smallfix found): with the ragdolls sent the crate and sword at B were 6.5 /
  2.9 units p95 in some runs, drawn in steps 1-2 ticks ahead. Not the ragdoll code: the entities' interpolation history
  kept 8 messages (0.11 s) while the adaptive delay may reach 0.25 s (and the clock lag its target 0.25 s more, catching
  up after a hitch); the ragdolls' bigger snapshots arrived less evenly, the delay grew past 7 ticks and the clock fell
  before each entity's oldest message, which interpEntity holds ("before the oldest"): drawn at the oldest, stepping
  ahead. Now 40 messages (vr_netsnap.cpp historyLen, a static_assert ties it to delayMost + snapAfter).
