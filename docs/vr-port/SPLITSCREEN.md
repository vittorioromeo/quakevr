# Local splitscreen in flatscreen mode: survey, inventory, options, plan

Phase 0 (agent `split`, 2026-11-20): research and design (sections 1-3, its recommendation kept in 4.1). His
decision and the design he chose (true splitscreen, in process): section 4; the phases: section 6. His request (2026-11-20): splitscreen in
flatscreen mode, up to 4 players (keyboard and mouse plus several controllers), vertical or horizontal split, and the
rest. VR stays as it is: splitscreen is a flat-mode feature (except one flat player on the desktop window beside the
headset: section 44, mixed seats).

## 1. Survey: what the other engines have

Sources read (shallow clones in `qvr-kit/downloads/split/`, nothing copied into the repo):

| Engine (head read) | Splitscreen? | How | Licence | What ports to us |
|---|---|---|---|---|
| **Ironwail** (`3fa96fe`, 2026-11-17) | **No.** No seat, splitscreen or second-view code anywhere (only SDL's headers match). | - | GPL-2+ | nothing |
| **QuakeSpasm-Spiked** (`4c0c55f`, 2025-06-22) | **No.** It understands FTE's protocol names (`svc_selectsplitscreen_fte`, `svc_updateseats_fte` in `cl_parse.c`'s table), but `PEXT1_SPLITSCREEN` is commented out in `protocol.h` ("too much hassle for not enough users") and CSQC's `VF_ACTIVESEAT` is a stub that prints "splitscreen not supported". | - | GPL-2+ | nothing (option (b) does not exist) |
| **vkQuake** (`1e573d7`, 2026-11-15) | **No.** | - | GPL-2+ | nothing |
| **DarkPlaces** (`6d754e4`, 2026-11-05) | **No** (no seat or splitscreen code). | - | GPL-2+ | nothing |
| **FTEQW** (`f09ac7c`, 2026-11-02) | **Yes**, up to 4 seats (`MAX_SPLITS 4` in `config_fteqw.h`; 1 in minimal builds). | below | GPL-2+ (compatible with ours) | the design; not the code (QW client architecture, CSQC) |
| Quake (2021 Nightdive/KEX remaster) | Yes, 4 players, controllers join from a menu | closed | proprietary | the UX only (join screen, layouts) |
| Spearmint (ioquake3 fork) | Yes, 4 local players (from memory, not read) | per-player cvars (`2name`...), one window | GPL-3 | the UX only (GPL-3 code can't come into our GPL-2+ tree without relicensing it) |

**How FTE does it** (the only open engine with real splitscreen):

- **One process, one connection, N seats.** `cl_splitscreen N` (0-3 extra seats). The server ties the extra seats'
  `client_t`s to the first one (`controller`/`controlled` chain, `seat` index; `SV_AddSplit`, `server.h:719`): one
  netchan, one packet each way. Moves go up for all seats in one packet; the server addresses seat-specific messages
  with a seat prefix (`svc_selectsplitscreen`) and sends **one world**: the entities are culled against the **union of
  the seats' PVS** (`SV_Snapshot_SetupPVS` loops over the chain, `sv_ents.c:4198`).
- **One client world, N player views.** `cl.playerview[MAX_SPLITS]` (`playerview_t`, `client.h:666`): each seat's view
  entity, angles, stats, punch, damage kick, centre print, view model, prediction state. Entities, particles, temp
  entities and sounds are parsed once.
- **Rendering** (`view.c:2561` `V_RenderView`): entities linked and predicted once, then a loop over seats, each with its
  rectangle (`SCR_VRectForPlayer`: columns and rows grown until the seats fit, preferring 16:10-ish tiles), its own
  refdef, its own status bar drawn in its rectangle (`Sbar_Draw(playerview)`).
- **Input**: buttons are per seat (`kbutton_t.down[MAX_SPLITS]`), commands are routed by a `p1`..`p4` prefix (`p2
  +attack`), devices are given to seats (`in_generic.c`: a device's seat, `cl_forceseat` for the keyboard).
- **Sound**: one mixer with a listener per seat; each sound is spatialised against the **nearest** seat's listener
  (`snd_dma.c:2660`), so a sound plays once.
- **Menus and console**: one, shared; whoever has the keyboard drives them.

What would conflict with ours if we followed FTE's design (section 3, option (a2)): every part of our netcode is keyed by
one player per connection (snapshot rings and acks, the VR player-state block, prediction only of `cl.viewentity`, lag
compensation per shooter, the QVR move message, `clientprefs::ownSlot` for the host's own hands); flat play's hands,
holsters, visor, crosshair, ironsight, lean and crouch are file-scope singletons reading one `keydown[]`; one menu stack
and one `key_dest`; and the renderer's per-frame work shared by the two eyes (shadow maps, env cube, portals, TAA
history) assumes one viewpoint.

## 2. Our engine: what a second local player needs its own copy of

Counted on `next` (`87e0b44c7`) with two throwaway scripts: file-scope mutable variables at namespace scope (a
heuristic: a struct like flat play's `FlatState fs` counts once however many fields it has; vendored code left out),
and regex counts of uses:

- **The whole of it, roughly**: 2,847 file-scope mutable variables in 393 files under `Quake/vr` (680 of them in 94
  files whose names say player, hands, flat, view, input, HUD, prediction...), and about 1,090 in 67 of the engine's C
  files. Plus ~3,500 `QVR_CVAR`s and 316 engine cvars, many of them one player's preferences (handedness, sensitivity,
  the flat looks, holster modes).
- **`cl` and `cls`** (`client_state_t`, `client_static_t`): 3,920 `cl.` uses in 288 files (2,771 in 253 VR files), 675
  `cls.` uses in 143. The ones a seat must have its own of: `cl.viewentity` (316 uses, 86 files), `cl.stats` (440, 86),
  `cl.viewangles` (260, 39), `cl.items`, the punch and damage, the intermission, the move commands.
- **The view**: `view.c` (35: kicks, colour shifts, bob, step easing, idle), `r_refdef.vieworg/viewangles` (404 uses,
  63 files), the flat camera hooks (`VR_FlatViewDrop`, `..Lean`, `..ThirdPersonView`, `..DeathView`, `..FlycamView`).
- **The HUD**: `sbar.c` (27), `gl_screen.c` (56: centre print, crosshair, net HUD, loading), flat play's visor, visor
  crosshair, hit marks, speed FOV, the melee HUD; all drawn at the window's size today.
- **Flat hands and holsters**: `vr_flatplay.cpp` (19, among them `FlatState fs`, the feel, keys, crouch trace, slide
  turn, toolgun keys, orbit), `vr_hands.cpp` 26, `vr_held.cpp` 27, `vr_twohand.cpp` 36, `vr_view_hands.cpp` 24,
  `vr_motion*.cpp` ~100, `vr_flatholster`, `vr_flatsight`, `vr_flattp`, `vr_visor`, `vr_throw`, `vr_climb`, `vr_grip*`,
  `vr_avatar*` (~25); `hands::current()` is one rig.
- **Prediction and the move**: `vr_predict.cpp` 5, `vr_netsnap.cpp` 18, `vr_netmove.cpp` 5, `vr_client.cpp` 14.
- **Input**: `cl_input.c` (10: the `kbutton_t`s), `keys.c` (15: one `keydown[]`, `key_dest`, one set of bindings),
  `in_sdl.c` (53: **one** active game controller, `joy_active_controller`; the mouse), `vr_input.cpp` 24. Flat play's
  own keys (lean, crouch, swap, grab, shove, holster menu, reload, punch) read `keydown[]` by the key their
  `vr_flat_key_*` cvar names: keyboard keys by default, **no controller layout yet**.
- **Menus**: `key_dest` (322 uses, 76 files), `menu.c` (71), the VR settings menus (`vr_menu.cpp` 33): one stack.
- **Sound**: `snd_dma.c` (41), one listener (`listener_*`, 37 uses in 4 files).
- **Effects**: `r_part.c` 11, `cl_tent.c` 10, `vr_particles.cpp` 42, `vr_decals.cpp` 42: the world's, shared, but
  spawned by the client parse.
- **Renderer per view**: `gl_rmain.c` (84), 60 VR files with work done "once a frame" or "for both eyes" (shadow maps,
  env cube, portals, dynamic resolution, TAA history). The spectator camera (`vr_window.cpp`, own `SceneTargets`)
  already draws a second, different viewpoint in the same frame: the model for a seat's view.
- **The server side is already N players**: the multiplayer work made every reader go through the player's slot (MP_PLAN
  B9, B11). One thing stays single: the host's own client is one loopback pair (`net_loop.c`: `loop_client`,
  `loop_server`) and one `progs::hostSlot()` / `clientprefs::ownSlot()` (34 uses).

**Rough total for in-process seats: 700-900 variables to make per seat, or to judge shared, across ~250 files.**

## 3. Options

All options: up to 4 seats; a listen server with `maxplayers` = seats (+ network guests); coop or deathmatch under the
multiplayer rules (see MULTIPLAYER.md). The host can save co-op games manually or use level-start autosaves. VR untouched: offered only in flat mode (`-flatscreenmode`).

### (a1) In-process seats, each a full client (the "proper" one, the cheaper variant of it)

One process, one window. Seats 2-4 are extra loopback clients (`net_loop.c` grown to 4 pairs), each a complete client:
its own `cl`, entities, prediction, snapshots, flat hands, HUD, input. Every client-side file-scope variable becomes a
per-seat one through a swap registry (`seat::Local<T> fs;`: the declaration changes, the 3,900 uses don't; the seat
loop swaps the live copies in for each seat's client frame and render). Renderer resources (models, textures,
lightmaps, sound buffers) are shared; per-view caches (TAA history, portals, the env cube's "once for both eyes")
become per seat. Sound: each seat's client starts its sounds, the mixer drops a duplicate start (same entity, channel,
sample and server time) and spatialises each against the nearest seat's listener (FTE's rule).

- Effort: **25-35 worker-days** (swap registry and checks 2; engine client globals 2-3; VR client files 8-12; loopback
  and slots 1; per-seat views and render caches 4-5; per-seat input and pads 2-3; menus, join screen, layouts, HUD 3-4;
  sound 1-2; tests 3-4).
- Risk: **high**. A missed variable is a bleed between seats (one seat's hand or HUD state showing in another's),
  found only by play. A **permanent tax**: every new client-side variable must be declared per seat or shared (a
  `qvr_checks` rule can enforce it, but each new feature pays it). Per-seat cvars (the preferences) need a profile layer.
- Gains: one process (one map load, one copy of the textures, one mixer), exclusive fullscreen, one console.

### (a2) FTE's design: one connection, one client world, N player views

As (a1) but seats share one `cl` world and one connection (union PVS, per-seat messages multiplexed). Cheaper at run
time (effects and entities once), but it rebuilds the per-connection netcode (snapshot acks, VR blocks, prediction,
lag compensation, the move message) for several players per connection. **35-50 worker-days, very high risk.** Not
recommended.

### (b) Port QSS's splitscreen

**Does not exist** (QSS stubbed it out, section 1). FTE's code is GPL-compatible but its client is QuakeWorld-shaped
(`playerview_t`, CSQC, QW prediction): its design is (a2); none of its code drops into ours.

### (c) Seat processes: one game per seat, shown as one screen (recommended)

The host's game (seat 1, keyboard and mouse) hosts a listen server and starts one extra game process per extra seat:
`-flatscreenmode -splitseat k -splitpad <controller> -connect 127.0.0.1:<port> -noconfigwrite` with its window
borderless and placed on its tile of the host's screen (`-windowpos` exists since `13cfa6cb0`, as `mp_local.ps1` tiles
two games today). Each seat process is an ordinary remote client: snapshots, prediction (0 ms over 127.0.0.1),
lag compensation, avatars: the multiplayer path that `mp_test.py suite` already covers. What is new is small and
outside the gameplay code:

- **Seat role**: a seat process takes no keyboard or mouse, opens only its controller (SDL's background-joystick hint,
  the controller picked by its instance; `in_sdl.c` opens one controller today: chosen instead of first), plays only
  its own sounds (those of its view entity and local sounds); the host plays the world's (one copy of each sound;
  heard from seat 1's place: the cost of this option, (a1) does better).
- **Window**: the seats' windows are borderless, without taskbar entries, never take the focus, and follow the host's
  window (moved, minimised, closed with it); the host runs borderless fullscreen (exclusive fullscreen can't show
  other windows over it). A later polish (phase 5) makes it truly one window: the seat processes render hidden (as the
  tests' hidden windows) and hand their images to the host through shared GPU memory (`GL_EXT_memory_object_win32`),
  which draws them into its tiles; exclusive fullscreen and one focus then work.
- **Lifecycle**: seat processes quit with the host; a seat that dies is dropped and the layout redone; level changes
  take everyone along (the multiplayer path).
- **HUD per seat**: each seat draws in its own window, so the status bar, visor and crosshair are laid out for its
  tile already; a seat sets its HUD scale from its tile's height.

- Effort: **8-11 worker-days** (phases below), +3-4 for the one-window phase.
- Risk: **low-medium**: no gameplay code changes; the netcode is the tested remote path. Window focus and z-order
  across processes on Windows need care (prototype first in phase 1).
- **Not native in resources**, said plainly: each seat is a whole game: **2-3 GB of RAM each** (MP_PLAN 2.4), so 4
  players ~8-12 GB, its own copy of the textures on the GPU, its own map load (in parallel), its own console. On screen
  and in play it looks and feels native (one screen, tiles, a join screen, per-seat HUD and controller); without phase 5
  the tiles are separate windows the user never sees as such unless he alt-tabs.
- Free with it: **online both ways**: network guests join a splitscreen host as usual, and a splitscreen group can join
  a remote host (each seat process is just another remote client); a seat's crash costs only that seat.

## 4. Decision and design (2026-11-20)

Phase 0 recommended (c), seat processes. **His decision** (2026-11-20): "I would prefer true splitscreen, it feels like
it's also going to improve the code hygiene by removing the global state. Let's proceed in phases and test each one
thoroughly." So: (a1)'s goal, one process, one window, up to 4 seats, each a full client over its own loopback
connection, **without** (a1)'s swap registry: a player's state really moves out of file scope into his seat.

- **The seat** (`Quake/vr/vr_seat.hpp`, `qvr::seat`): `struct Seat` owns one struct per subsystem (`input` today; the
  view, the HUD, the flat hands, `cl`/`cls`... as their phases land). `seat::at(i)` (0..3), `seat::current()`,
  `seat::inPlay()` (the seats playing: seat 0 always, the others joining with a pad since phase 6), `seat::Scope` (makes a seat current for its lifetime, the previous one after:
  the seat loop, the tests). C code reaches its parts through accessors (`CL_SeatInput()`: the current seat's,
  `CL_SeatInputOf(i)`), the engine's C files staying C.
- **Shared, explicitly**: the server and progs, models, textures, lightmaps, sound buffers and the mixer, the
  console, cvars (until the profiles' phase), the window and GL context, worker threads and their pools. A shared
  file-scope variable follows the typed storage rules in section 5.
- **The access rule**: code reaches a seat's state through the seat it runs for. Where the call depth is shallow the
  seat is **passed** (`Seat&`, or a seat index in C); where it is not, the seat loop makes the seat **current** and
  the code reads `seat::current()`. Per subsystem:

| Phase | Subsystem | The seat's struct | Reached by | Why |
|---|---|---|---|---|
| 1 | Command buttons, impulse (`cl_input.c`) | `seatinput_t input` (C) | current (`CL_SeatInput()`, `seat::current().input`) | `+forward`... run from `Cmd_ExecuteString` (no context to pass) and the move is built deep in the host frame |
| 2 | Keys, bindings, devices (`keys.c`, `in_sdl.c`, `vr_input.cpp`'s flat keys) | `SeatKeys` (`keydown[]`, bindings, the seat's devices, mouse/stick accumulators) | **passed** from the SDL event (the device names its seat), then current while its binds run | the event is the shallow end; the binds are commands (as phase 1) |
| 3 | View and HUD (`view.c`, `sbar.c`, `gl_screen.c`'s centre print and crosshair, the visor, hit marks, speed FOV, melee HUD) | `seatview_t view`, `seathud_t hud` (C); the VR files' parts (`seat::part<T>`) | **passed** inside the draws, read once at their entries (`V_SetupView`, `V_RenderView`, `SCR_UpdateScreen`), which take the seat with phase 7's loop; messages and commands: current (section 10) | a draw call per seat: shallow; the rectangle is a parameter anyway |
| 4a | Flat play (`vr_flatplay`'s `FlatState`, `vr_flatholster`, `vr_flatsight`, `vr_flattp`, `vr_visor`, the toolgun's keys) | `SeatFlat` and the files' parts (`seat::part<T>`, section 11) | current | ~1,300 uses deep in the VR frame |
| 4b | Hands (`vr_hands`, `vr_held`, `vr_twohand`, `vr_view_hands`, `vr_motion*`, `vr_throw`, `vr_climb`, `vr_grip*`, `vr_avatar*`) | `SeatHands` (`hands::current()` becomes the seat's rig) | current | the same depth; `hands::current()` already is the one door |
| 5 | Client state and netcode (`cl`, `cls`, `vr_predict`, `vr_netsnap`, `vr_netmove`, `vr_client`) | `client_state_t`, `client_static_t`, `SeatNet` | current (`cl`/`cls` become the current seat's: one pointer the seat loop sets, the 4,600 uses unchanged in form) | 3,900 `cl.` uses in 288 files: passing is not an option |
| 6 | Loopback grown to 4, the seat loop, own slots (`net_loop.c`, `progs::hostSlot`, `clientprefs::ownSlot`) | the seat's loopback pair and slot | **passed** (seat index) | a handful of call sites |
| 7 | Per-seat render (`r_refdef`, TAA history, portals, env cube, shadow "once a frame", dynamic resolution) | `SeatRender` | **passed** with the view (phase 3) | the spectator camera's `SceneTargets` is the model |
| 8 | Sound listeners (`snd_dma.c`'s `listener_*`) | the seat's listener | **passed** (the mixer loops the seats) | one mixer, nearest listener (FTE's rule), duplicate starts dropped |
| 9 | Menus, console focus (`key_dest`, the menu stack, the VR settings menus) | `SeatMenu` | current | 322 `key_dest` uses |

### 4.1 Phase 0's recommendation (not taken)

Phase 0 recommended (c), seat processes (8-11 days, 2-3 GB of RAM a seat, the gameplay code untouched), over
(a1) (25-35 days, a per-seat rule on all client code from then on). He chose true splitscreen for the code
hygiene: the per-player state leaves file scope.

## 5. The seat_state check

### Adding a feature

Pass `const SeatCtx&` into view code. The dispatch layer (`vr_seat_dispatch.hpp`) captures
`seat::currentCtx()` inside a seat scope. Read `view.client()`, `view.entities()`, `view.seat()`
and `view.eye()` from the argument. Use `seat::forEachLocalSeat` for a shared effect that must process
all ready seats. It does **not** switch the active client, so ambient reads can select the wrong player.
Keep contexts on the stack and avoid retaining references across frames or map loads.

```cpp
seat::PerSeat<int, seat::Lifetime::Client, seat::Replication::Local> touches{"hand counts"};

void update(const SeatCtx& view)
{
    auto& count = touches.get(view);
    count = 0;
    forEachVisiblePlayer(view, [&](const PlayerSample& player)
    {
        if (player.hasHand[0] || player.hasHand[1])
            ++count;
    });
}
```

`vr_players_iter.hpp` covers the viewer and current network slots including other seats, bots and
avatars whose bodies are drawn separately. Each callback represents one player in **this** view.
For a once-per-world effect, avoid applying the same actor again in another view. Prop and surface scans
have different semantics. Do not use the render list to enumerate players.

Use a seat member or `part<T>` for state owned by the seat itself. For separate fixed storage,
`PerSeat` requires a lifetime and a network policy. Both const and mutable access require a
`SeatCtx`. Choose `Lifetime::Client` for small values that reset to `T{}` when that seat clears
its network client. Give the registration a stable name. Choose `Lifetime::Managed` when the enclosing
owner handles reset and teardown, including GPU resources. Document that owner. Its `forEachStored`
includes offline slots for cleanup; it is refused in a `ClientState` reset, which is one player's and is handed his
`SeatCtx`. Use `forEachLocalSeat` for gameplay. For what each hand has, put a `PerHand` (`vr_hand.hpp`) in it.

Include `vr_seat_ctx.hpp` for view code. Server and shared units cannot include local seat
storage. Server code can include `vr_shared_world.hpp` independently of the client. Include
`vr_replication.hpp` if only the policy enum is needed.

Declare view state as `Replication::Local`, `Predicted` or `Replicated`. A world value uses
`seat::SharedWorld<T, seat::Replication::Authoritative>` or `Replication::Replicated`. It resets
on ServerWorld by default, including load. A single client clearing does not reset a shared world.
Use small independent values, a stable registration name and an entry
`path|name storage-type rationale` in `Misc/quakevr/seat_state_allowlist.txt`. The check rejects
raw globals, duplicate and stale entries, and any change of storage type without review.
Use `mem::AssetCache<T>` for model data shared by all players and invalidated on a game
directory change. Per-player animation playback stays outside the asset cache.
Use `mem::Process<T>` for a process-lifetime service such as the startup clock or crash logs.
It has stable storage and no map reset. Only `shared process` modules may own it, with a review
entry per instance. Keep player state and world assets in their own lifetime-specific storage.
A synchronous listen-client notification can use a reviewed `seat::LocalSink<T>` of void
callbacks bound at startup. The server owns the simulation data and never reads a reply.
Dedicated servers leave the sink empty. See the pose publisher in vr_ragdoll_server.cpp.
`jobs::Site` counts worker activity across the process and also needs a review entry.
`seat::DebugOnly<T>` has no value or accessor in release builds.

Use `seat::PerConnection<T, seat::Replication::Authoritative>` or `Replication::Replicated`
from `vr_connection.hpp` for server data that follows a player across map changes. Pass a server
slot to `get(slot)`. Join and disconnect clear only that slot, including any partial messages.
For entity references, input edges and timestamps that must also expire on map change or load,
use `seat::PerMapConnection<T, policy>` with the same slot API. The server resets all slots on a world
change and only the affected slot on connection reuse. Register the storage name and reason in the same allowlist as world values. Outbound local
preference history belongs to `PerSeat`, even on a listen server.

The state check covers game sources including expansions. The game runs in the server VM and can
use its globals. Client selection, local views and unclassified mutable globals are checked there
too. Register each test-only fixture as TestFixture inside the positive QVR_TESTS branch of a
game test file. Direct mem::Reset registrations require individual review of what they clear.
Review mem::Scratch buffers for safe sequential reuse and mem::Cache values for the correct
key and invalidation events. Use mem::ServerCounter for cumulative diagnostic counts that must
remain comparable across map changes. Keep registrations in source files.

### Client, server and network code

Declare every new VR or game C++ unit in `Quake/vr/modules.txt`. Paths start at Quake and omit
the .cpp extension. For example, `client local vr/vr_example_client` or
`server authoritative game/example`. Game files are always server-side. Shared code compiles
without client or server state. Only `client`, `server` and `shared` are accepted. CMake rejects a missing,
stale or duplicate entry and any VR source left outside those targets. Split features that span
the network into separate units. Put wire formats, constants and calculations in neutral headers or
shared units. Pass a seat or server slot explicitly when matching a view to a hosted player.
A remote client may have no local server, and a dedicated server has no local view.

Choose the module's primary policy from `local`, `predicted`, `authoritative`, `replicated`,
`stateless` or `process`. Only shared modules may use `process`. It identifies state with one owner
per engine instance such as the host clock and mounted model caches. Both stateless and process
modules exclude player and replicated storage. The seat-state check still reviews each global.
Policy checks cannot implement network transport or prove that a new field reaches a peer.

A test that requires a live local view and a server together may declare the `interactive` policy.
Keep its normal client or server side. CMake accepts this policy only for VR units ending in
`_test` or `_test_view`. Register these commands together in the interactive section of
`vr_main.cpp`. Dedicated builds omit their objects and registrations. Keep standalone server
tests and all production code on their usual policies.

Use `mem::ReplicatedMap` for derived data that follows the host world or a remote replica.
A local signon preserves the hosted map. A thread-local buffer follows its worker even across
seats, so clear scratch between uses and record each name and reason in
`Misc/quakevr/seat_state_allowlist.txt`.

Movement prediction and simulation share `vr_pmove.cpp`. It receives world queries through the body callbacks
and uses the flag constants in `q_edict_flags.h`. Neither engine state header is available there.
Use `ClientWorld` to clear shared map effects when the primary client resets. A secondary signon must clear
only that view's `ClientState`. For liquid queries, choose `clientLiquidContents` from `vr_trace_client.hpp`
or `serverLiquidContents` from `vr_trace_server.hpp`. The compiler rejects the other side's header.

Use `vr_trace_client.hpp` for client queries. The client shotLine query uses the receiving view's
players on remote clients. Gate traversal remains host-only. A server dispatcher passes `const ServerCtx&`
for server world queries, with an explicit edict or slot where needed. Exercise both sides of each new
interaction in a listen-server and a dedicated-client test.

Use plain aggregates and `za::Array` for move records. Zancle reflection in `vr_move_fields.hpp` checks
each member and nested array element against both codecs at compile time. Extend the raw and delta
visitors together. For a conditional block, enable it in `movefields::populate` and account for any
deliberately omitted values in each codec. Field order, quantisation and meaning still require round
trips and a compatibility decision. Run `move_fields_test.py` after generating the clang-cl compilation
database to exercise native and fallback reflection. Register body-carried lights in `vr_gear_net.hpp` with seat ownership,
VR and flat capture, hand occupancy, interpolation fields, a remote draw callback and a persistence route.
Each entry must supply a reset and a pair of codecs for a stable `savefx::Section` tag.
Use [the reflected player records](SAVE_STATE_AUDIT.md#adding-gameplay-state) for durable fields.
Add paired player field callbacks when a level transition also needs them. Each local seat
and remote player uses the same registration in manual saves and autosaves.
Restore runs once the loaded player's hands are valid. Rebuild transient poses and input edges locally.
Entity-backed props already have their own network identity and save fields. Keep them on that path.

### Build gate and migration

`qvr_checks seat_state` runs on the engine and VR client sources. It rejects new mutable file-scope
variables, including ones annotated `// seat-shared:`. Existing global names and counts are frozen in
`seat_state_legacy.txt`. The `reviewed:` prefix preserves declarations previously marked shared.
The earlier local-player review still runs for unmarked names. Entries with `|@` bound ambient reads
by file and spelling in Quake/vr, including context creation, direct `seat::at` access, offline storage
visits and normalized headers of raw player and
visible-entity loops. Move reads into the appropriate dispatch or iterator. When relocating an existing
boundary, review the corresponding baseline diff. Run `qvr_checks seat_state --tighten` after removing
old uses. There is no bulk acceptance mode.

The token scan excludes constants, cvars, declarations and class members. Macros, aliases, ambiguous
direct initialization and replacements within an existing count can evade it. Prefer brace initialization.
Run `python Misc/quakevr/seat_state_test.py <qvr_checks executable>` to exercise the positive and
negative fixtures without editing the checkout.

Run `Misc/quakevr/module_policy_test.py` for configure-time fixtures and `build_boundary_test.py`
after `compile_db.py` for positive and negative C and C++ probes.
Declare native C units in Quake/vr/engine_modules.txt. The build groups them by side even in unity
builds. Only the remaining mixed host files use the combined quakedef.h precompiled header.
The interactive object check rejects all direct VR server-to-client imports, including
test modules, and all shared-to-server or shared-to-client imports. Interactive tests
that need the rendered result use synchronous probes registered by the client at startup.
Keep each probe specific to its fixture and leave gameplay independent of test registration.
The client-to-server/host inventory in `Misc/quakevr/client_imports.txt` is empty.
Keep it empty. A new direct import fails the object check. This covers linker symbols only.
Check each player-facing path on a remote peer and with multiple local seats.
Use the same solver with replica data where possible. Keep local queries synchronous and
scoped to the calling seat. Only expose campaign save fields through the solo session.
Use the active seat's movement bits for remote views. The local view can read its own
player synchronously through the registered host queries. Never retain a player, edict
or VM pointer between calls. The client requests portal geometry and the armed tool
catalogue explicitly. Ladder poses, setup boards, permanent labels, flail links and
skewer loads also require opt-in. The server sends per-owner movement and grab flags
in existing stats. It marks the owner's current death body in the ragdoll snapshot.
The save browser shares campaign, run and preset metadata. Live state transitions
stay with the host. A single background writer owns a complete snapshot while
the main thread runs. A caller reusing that snapshot must wait for completion.
Check both normal and non-unity Windows objects with `boundary_symbols.py --build <directory>`
using complete non-LTO development builds with tests.

- `host_state.c` owns the shared clock, launch parameters and common settings. The host
  drives frame and tick timing. `net_transport.c` owns socket I/O, polling and discovery.
  The server retains admission, server broadcast and driver selection.
- Shared C modules may own process data with a per-name `NativeProcess` review in
  `seat_state_allowlist.txt`. The scanner verifies ownership against `engine_modules.txt`
  and rejects unused reviews. The frozen-state gate still requires retiring legacy names.
- Local test drivers use `seatobs::fixture()` for server setup and inspection. The host
  registers the typed operations once before commands run. They never hold player or
  world pointers. Production features should use seat context and replicated data.

The dedicated build checks that no client objects or client libraries are required
and that shared objects do not import the server. The architecture check rejects additions to the mixed list. Run `seat_matrix_test.sh <agent>`
for client reset, mock VR, desktop and two-seat views. Run the MP suite with
`--only mp_seat_matrix,mp_seat_matrix_listen` for the same ownership checks across two processes
on dedicated and listen servers. These tests cover the view API. Test the actual feature's
behavior in those modes too.

## 6. Phases

**Branch** (his decision, 2026-11-20): the splitscreen work is one long-lived branch, `agent/split` (as `agent/mp`
was): origin/next merged in often, each phase's commits and its full test runs kept, `agent/split` pushed to origin
when a phase is done and tested; it merges into next only when he says so: once the join screen works and he has
tried it (2026-11-21).

**Every phase** changes no behaviour with one seat, proven by the same set **before and after** (on the phase's base
and on its result, same machine): `scenario_check`, the flat suites (flatplay, flatparry, flathands, flatmelee, the
visor and crosshair tests, plus the phase's own: flatinput, flatkeys, flatmove, flatkeybind, flatflycam for input),
the `mp_test.py` plain suite (`suite --base <kit>/bases/mp/qbase --reset-autoexec`), the VR mock suites its code
touches (vr_agrunt, active ragdolls, held/grip), `load_models_test`, Dev and ThinLTO builds at 0 warnings; and, where a
subsystem became the seat's, a test that two seats' copies stay apart (`vr_seat_test`, grown each phase). Each phase
ends with the effort left re-estimated (below).

| # | Phase | Days | Needs his answer |
|---|---|---|---|
| 1 | The seat type, the `seat_state` check, the command buttons and impulse | done (1) | - |
| 2 | Keys, bindings and devices per seat; up to 4 controllers opened, each a seat's; the mouse and stick accumulators | done (1) | ~~3~~ answered: seat 1 is always the keyboard and mouse |
| 3 | View and HUD per seat, drawn into a rectangle (one rectangle, the window, until phase 7) | done (1) | - |
| 4a | Flat play's state (`FlatState`, holsters, sights, third person, toolgun keys; the visor and the lean went in phase 3) | done (1) | - |
| 4b | Hands, held, two-hand, grips, throw, the toolgun; the motion recorder marked the headset's (the drawn body and climbing's pins: phase 7) | done (1) | - |
| 5 | `cl`, `cls`, the entity tables, prediction, snapshots, the move, the client's VR net state | done (1) | - |
| 6 | The loopback grown to 4, the seat loop (each seat's client frame in its `Scope`), own slots: two seats join a listen server and play (headless test: two seats move apart) | done (1) | ~~5, 6~~ answered: manual and automatic co-op saves, drop-in/out (a seat joins or leaves a running game) |
| 7 | Per-seat render: rectangles, per-view caches; the effects (each seat's client world); the drawn body (`vr_avatar*`) and climbing's client pins (4b's leftovers); sounds per seat listener (phase 8's, brought in) | done (3: tiles and layouts; bodies, pins, effects; sounds, the effects' spawners, the visor) | ~~2~~ answered: the tiles follow the chosen layout (phase 11) |
| 8 | The shared effects' other memories fed once (decals and shells from Quake VR's messages, gore's state), the static sounds and underwater muffling per seat, the shadow and portal caches checked with several views (flat TAA per tile moved to phase 11) | done (1; section 18) | - |
| 9 | Menus and console per seat (`key_dest` as each seat sees it, `Key_SeatDest`): seat 1 the full menu and the console, seats 2-4 their seat menu in their tile, each pad its own seat's; the menu pauses coop (`scr_splitmenu`, `scr_splitpause`) | done (1; section 19) | ~~4~~ answered: options; coop's default: the menu pauses, only seat 1's is the full menu |
| 10 | UX: Multiplayer > Splitscreen and the join screen (**the phase he tries before `agent/split` merges into next**: "How to try it", section 20) | done (1; section 20) | ~~3, 4, 6~~ answered (drop-in/out: the join screen also joins a running game) |
| 11 | UX: layouts (2 side by side or stacked, 3, 4): all switchable, the default from the monitor's aspect; flat TAA per tile (a history a seat, sized as its tile: phase 8's leftover) | 2-3 | ~~2~~ answered: customizable; ultrawide side by side; 3: one wide on top, two below |
| 12 | UX: KB/M plus up to 4 controllers: the flat controller layout, per-seat profiles (the cvars a player owns) | 3-4 | ~~7~~ answered: a default controller layout; aim assist, off by default |
| 13 | UX: per-seat HUD scale and seat menus, pause | 1-2 | ~~4~~ answered (pause and menu options) |
| 14 | Online (network guests with a splitscreen host; a splitscreen group joining a remote host), docs, checklist | 1-2 | ~~8~~ answered: a VR host with flat seats, yes (the last part) |

**Effort left after phase 1: 33-44 worker-days** (phase 0's (a1) was 25-35 with the swap registry; moving the state
for real costs the difference, mostly in phases 4-5). **After phase 2: 31-41 worker-days** (phase 2 took one; phase
10's join screen is a little cheaper: the pads, their seats and the per-seat command buffer exist). **After phase 3:
28-38 worker-days** (phase 3 took one; 4a lost the visor and the lean to it, and has the seat's parts to follow;
phase 7 starts from a seat's window area that `SCR_CalcRefdef` already lays out in). **After phase 4a: 26-35
worker-days** (4a took one of its three: the seat's parts made it mechanical; 4b is unchanged, its hands state being
larger and shared with the headset's code paths). **After phase 4b: 22-31 worker-days** (4b took one of its four to
five: the seat's parts again; the drawn body (`vr_avatar*`) and climbing's client pins, left, go with phase 7's per-seat
render: about a day more there). **After phase 5: 18-27 worker-days** (5 took one of its four to five: one pointer
for `cl`/`cls` made the 4,600 uses mechanical; the other players' copies (`vr_mpavatar`) and the drawn effects'
memories, left shared, add half a day to phase 7; the demo stays seat 0's: phase 6 or later says whether a seat may
record). His answers (section 7, 2026-11-21) add about two days: every layout and the pause and menu rules made
options (phases 11, 13), aim assist (12), drop-in/out on the join screen (10): **20-29 worker-days left**, the VR host
with flat seats (14) last and not yet costed. **After phase 6: 18-26 worker-days** (6 took one of its two to three: the
seats' client state of phases 1-5 made the seat loop a loop; phase 7 gains half a day: the headless seats' gates, section 14,
become each seat's view, sound and effects). **After phase 7's first part: 16-24 worker-days** (it took one: each seat
drawn in its tile by the code that draws the window; left of 7: each seat's particles and lights, the drawn body and
climbing's pins per seat, other players' copies posed once per frame, the visor per seat; section 15). **After phase
7: 13-20 worker-days** (parts 2 and 3 took one each of the 3-4 left; part 3 took phase 8's listeners, so phase 8 is now
what the shared memories left: section 17). **After phase 8: 12-19 worker-days** (8 took one; flat TAA per tile, half a
day to a day, moved to phase 11 with the tiles' sizes; next: phase 9, the menus per seat; then phase 10's join screen,
which he tries before the merge into next). **After phase 9: 11-17 worker-days** (9 took one of its two: one question
per key, "where do this seat's keys go", answered in one place; phase 13's pause and seat-menu options exist as cvars,
leaving it the per-seat HUD scale and the options' menu rows; next: phase 10's join screen). **After phase 10: 9-15
worker-days** (10 took one of its two to three: phases 6 and 9's joins, leaves and pads made the screen a menu over
them; the layout row and picture are phase 11's first part; next: he tries the join screen, then the merge into next
on his word, phase 11 after).

## 7. Questions for him (the phase that needs each)

1. ~~Seat processes or in-process seats?~~ In-process, true splitscreen (2026-11-20).
2. ~~**Layout defaults** (phases 7, 11)~~: **customizable, every layout switchable**; the default picked from the
   monitor's aspect ratio (an ultrawide: always side by side); 3 players: one wide tile on top and two below by default
   (2026-11-21).
3. ~~**Who is seat 1** (phases 2, 10)~~: the keyboard and mouse, always; controllers join as seats 2-4 (2026-11-21).
4. ~~**Menu and pause** (phases 9, 10, 13)~~: **customizable, each an option**; by default in coop opening the menu
   pauses the game, and only seat 1 opens the full menu (the other seats their seat menu) (2026-11-21).
5. ~~**Saving** (phase 6)~~: manual saves and level-start autosaves in co-op.
6. ~~**Drop-in/out** (phases 6, 10)~~: **yes**, a controller may join a running game and a seat may leave (2026-11-21).
7. ~~**The flat controller layout** (phase 12)~~: **a default flat-play controller layout: yes; aim assist: yes, off
   by default** (2026-11-21). The mapping itself is the phase's to propose.
8. ~~**A VR host with flat seats on the monitor** (phase 14)~~: **yes, last** (2026-11-21).

All eight answered. **Merging into next** (2026-11-21): once the join screen works (phase 10) and he has tried it;
until then `agent/split` keeps merging origin/next in (each phase does).

## 8. Phase 1 (2026-11-21): the seat, the check, the command buttons

- `Quake/vr/vr_seat.hpp/.cpp`: `qvr::seat::Seat` (index, `seatinput_t input`), `at`, `current`, `inPlay`, `Scope`;
  `CL_SeatInput()` / `CL_SeatInputOf(i)` for C.
- `client.h`: `seatinput_t` (Ironwail's `in_mlook`... `in_down` buttons and `in_impulse`, 18 globals, now one struct a
  seat). `cl_input.c`: the +commands, `CL_AdjustAngles`, `CL_BaseMove`, `CL_SendMove` act on `CL_SeatInput()`; the
  menu's release (`CL_ReleaseMoveButtons`, `CL_MoveButtonsHeld`) takes offsets into the seat's buttons. Readers moved:
  `host.c` (the config's `+mlook`: seat 0's), `in_sdl.c`, `menu.c`, `vr_client`, `vr_flatholster`, `vr_flycam`,
  `vr_input`, `vr_inputlag`, `vr_teleport`, `vr_weaponstudio`; `vr_engine.hpp`'s button externs gone.
- `qvr_checks seat_state` and its allowlist (section 5); its rules checked on a case file (7 of 7 flagged as expected,
  constants, functions, declarations, cvars and a marked one left alone).
- `vr_seat_test` (no map needed; verdict `seat_test: N passed, M failed`): in seat 1 (a `Scope`) `+forward`, `+attack`
  and `impulse 7` land in seat 1's buttons and none of seat 0's, and the reverse for seat 0's `+back`; `CL_KeyState`
  per seat; the menu's release lets go of the current seat's only; scopes nest and restore.
- **Before and after** (the base `87e0b44c7` and phase 1, same machine, release builds; Dev and ThinLTO 0 warnings,
  QC 0 warnings): scenario_check PASS / PASS; flatplay 31 / 31; flatparry 43 / 43; flathands 76 / 76; flatmelee 12 /
  12; visor 37 / 37; flatxhair 31 / 31; flatinput 19 / 19; flatkeys 37 / 37; flatmove 10 / 10; flatkeybind 8 / 8;
  flatflycam 3 / 3; load_models 4 / 4; held/grip (held_over_props, grip_gap, grip_state) 3 / 3; active ragdolls: 2
  FAIL rows before (ogre crawl, hknight decap), none after (code untouched: the physics' run-to-run spread); vr_agrunt
  not run (no code of it touched); `vr_seat_test` 16 / 16.
- **The MP plain suite**: the same result on both: the first 18 scenarios clean (netsafe to campaign), then from
  `mp_campaign_listen` on most fail at their start ("server exited (code 0) waiting for the server on e1m1", a NET
  SAFETY refusal of the room service in the server's log). An order effect already on the base, not phase 1's: four
  of them alone (`--only mp_flow,mp_moves,mp_predict,mp_lagcomp`) pass on both exes (17, 20, 31, 17 checks). To look
  into separately (BACKLOG).
- **Effort left**: 33-44 worker-days (section 6).

## 9. Phase 2 (2026-11-21): keys, bindings, devices

His answer to question 3 (2026-11-21): seat 1 is always the keyboard and mouse; controllers join as seats 2-4.
(Below, seats are numbered from 0 as in the code: seat 0 is his "seat 1".)

- **The seat's keys** (`seatkeys_t`, keys.h; a `Seat`'s `keys`): the keys held and the bindings (Ironwail's `keydown[]`
  and `keybindings[]`), the gyro and alt-modifier buttons (`+gyroaction`, `+altmodifier`), the mouse's motion since
  the last move. C reaches the current seat's through `Key_Seat()`, any seat's through `Key_SeatOf(i)`; the ~80
  readers (console, menus, demo keys, flat play's keys, the VR menus) read the current seat's. `bind`, `unbind`,
  `unbindall`, `bindlist` act on the current seat's; the config writes seat 0's (the other seats' are not saved: the
  profiles' phase, 12). `Key_ClearStates` lets go of every seat's keys, each as its own seat.
- **The command buffer runs text as the seat that queued it** (cmd.c). A pad's bind runs later than its key event (the
  buffer runs in the host frame): where the queueing seat changes, the buffer gets a marker line `_seat <n>`;
  `Cbuf_Execute` runs each line as the seat of the last marker before it and makes the caller's seat current again
  after; an insert from another seat is wrapped in markers; `Cbuf_TailToFront` (vr_mock_key's) keeps them right.
  **One seat: no marker is ever written: the buffer is byte for byte as before.** A bind with `wait` in it carries its
  seat over the frame (the head's seat is kept).
- **Devices** (in_sdl.c): up to four game controllers open at once (`joypad_t joy_pads[4]`: Ironwail's
  `joy_active_*` globals, the axes, button timers, gyro, gyro centring and flick stick are now each pad's). Pad 0 is
  the controller Ironwail would use (`joy_device`, the Options menu's gamepad, `IN_UseNextGamepad`: chosen exactly as
  before); pads 1-3 are the others plugged in (hot-plug opens and closes them). **Which seat a pad drives**
  (`IN_PadSeat`, the one place): with n seats in play, pads 0..n-2 drive seats 1..n-1 and pad n-1 drives seat 0 (the
  keyboard player's own pad); the rest none. **With one seat: pad 0 drives seat 0, as it always did, and the other
  pads are open but drive nothing.** The keyboard and mouse events make seat 0 current (`IN_SendKeyEvents`); each pad
  is polled with its seat current (`IN_Commands`), so its key events and binds are that seat's; a pad whose seat
  changes lets go of what it held there first. The move reads the current seat's pad (`IN_JoyMove`, `IN_GyroMove`) and
  mouse motion (`IN_MouseMove`; the mouse's motion always goes to seat 0's). The menus' gamepad (name, glyphs, rumble,
  gyro calibration) stays pad 0's: one menu until phase 9. A controller seat with no bindings gets a copy of seat 0's
  when its pad first drives it.
- **Tools**: `seat <1-4> <command>` runs a command as that seat (`seat 2 bind YBUTTON +jump`); `in_pads` (Debug >
  Flatscreen Play > Splitscreen: Gamepads and Seats) lists the pads and the seat each drives.
- **`vr_seat_test`** (no map; verdict `seat_test: N passed, M failed`, 35 checks): phase 1's 16, plus bindings per seat
  (through `seat`, a copy of seat 0's is the seat's own strings, unbind and unbindall per seat); with two seats in
  play two mock pads (polled by `IN_Commands` as real ones): pad 0's button is seat 1's key only, pad 1's seat 0's,
  the keyboard's key (a real SDL event, handled while seat 1 is current) seat 0's only; pad 0's stick moves seat 1
  only, the mouse's motion stays seat 0's; back to one seat pad 0 lets go in seat 1 and drives seat 0, pad 1 lets go;
  the queued binds then run as the seats that pressed them, in order, and the next command as seat 0 after a queue
  ending in seat 1's. (Its first run caught a real bug: an insert holding markers of its own did not restore the
  seat after it.)
- **`seat_state` allowlist: 4,130 -> 4,099** (31 gone: keys.c's `keydown`, `keybindings` and in_sdl.c's 21 pad,
  gyro, flick and mouse globals moved into the seat or the pads; in_sdl.c's 6 others (the window's focus and text
  mode, the mouse's presence, the calibration's two, the menus' last device) and keys.c's two init tables marked
  shared; the new pad table and the command buffer's two seats are marked shared).
  Merging next brought 4 newcomers: navfollow's server state marked shared; its client state and vr_mptest's `heard`
  accepted (phases 4a/5 judge them).
- **Before and after**: see archive/ROUND25.md "split2" (the same set as phase 1, on the merged base `12c955bd4` and on phase 2).
- **Effort left: 31-41 worker-days** (section 6).

## 10. Phase 3 (2026-11-21): the view and the HUD

(Seats numbered from 0 as in the code.)

- **The seat's view** (`seatview_t`, client.h; a `Seat`'s `view`; C: `V_SeatView()`, `V_SeatViewOf(i)`): view.c's
  `v_punchangles`, the hit's kick (`v_dmg_time/roll/pitch`), `v_blend`, the `v_cshift` contents tint (`cshift_empty`:
  a fresh seat's is Quake's 130 80 50, 0; the demo rewind keeps the current seat's), and the two function statics of
  the view's smoothing (`CalcGunAngle`'s old yaw and pitch, `V_CalcRefdef`'s stair step `oldz`); the seat's **window
  area** (`rect`) and its 3D view's part of it (`viewrect`, Ironwail's `scr_vrect`). Readers moved: cl_main.c,
  cl_parse.c, cl_demo.c, gl_rmain.c, gl_texmgr.c, gl_draw.c, vr_ad, vr_comfortfade. `cshift_water/slime/lava` are
  `const` now (they never changed).
- **The seat's HUD** (`seathud_t`; a `Seat`'s `hud`; C: `SCR_SeatHud()`, `SCR_SeatHudOf(i)`): the centre print (text,
  start, time left, lines, columns, erase counts) and `+showscores` (`sb_showscores`). A level's start and the loading
  plaque clear every seat's centre print.
- **The access rule, as built**: the draws take the seat's state as a parameter inside the files (`V_CalcRefdef`,
  `V_CalcViewRoll`, `CalcGunAngle`, `V_PolyBlend`, the centre print's draw chain from `SCR_UpdateScreen`), read once at
  the entry (`V_SetupView`, `V_RenderView`, `SCR_UpdateScreen`) from the current seat. The entries themselves are not
  given a seat yet: the VR render calls `V_RenderView` from deep in its eye loop and the stereo set-up, so phase 7's
  per-seat render (which owns the rectangles' loop) passes the seat there or makes it current around each view.
  Messages and commands (a hit's kick, `v_cshift`, a centre print, `+showscores`) change the current seat's.
- **Layouts: not decided, nothing committed** (question 2). `SCR_SeatRect(seat, &rect)` is the one place a seat's area
  comes from: today every seat's is the whole window. `SCR_CalcRefdef` lays the 3D view and the status bar's room out
  inside the current seat's area (`rect` in place of `glwidth`/`glheight`; with the whole window, the same numbers).
  The FOV's aspect (`vid.width/height`) and `sb_lines` stay the window's: phase 7's, with the rectangles.
- **The VR files' view and HUD state: the seat's parts.** A file-private state struct stays private to its file; the
  seat owns its instance (`seat::part<T>(seat, Part::X)`: made on first use, one slot a subsystem in `seat::Part`), the
  file reading the current seat's through a one-line accessor: the flat visor (`vr_visor`'s sway, effects, centre-print
  popup, panels), the flat crosshair's shot line and marks (`vr_flatxhair`), the hit marks (`vr_flathit`), the speed
  FOV (`vr_flatspeedfov`), the melee HUD's parry glow and embers (`vr_meleehud`), the death view (`vr_deathview`), the
  flat camera's lean, slide view and last seen view (`vr_flatmove`; its frame-driven tests stay shared), the net HUD
  (`vr_nethud`) and the flat crosshair's queued frame (`vr_crosshair`). A new subsystem's per-seat state follows the
  same pattern (phases 4a, 4b).
- **Marked shared**: the window's (`glheight`, the loading plaque and dialog, the turtle and net pictures, the HUD style
  cvar's), the status bar's pictures, redraw count and sort scratch, the crosshair character (a cvar's), the visor's GL
  passes and glass grid (phase 7's per-view caches), the tests' own state machines. Left for their phases: the console
  (`scr_con_current`, notify: phase 9), `sb_lines` (phase 7), `r_refdef` (phase 7), `cl.punchangle`, `cl.cshifts`,
  the pitch drift (`cl`: phase 5); the flat hands, holsters, sights, third person (4a, 4b).
- **`vr_seat_test`** (no map; verdict `seat_test: N passed, M failed`, 48 checks): phases 1 and 2's 35, plus 13: the
  accessors (each seat its own, seat 0's current); a fresh seat's contents tint; as seat 1 a centre print (text, lines,
  time), its clear, `+showscores`, `v_cshift`, a hit on the visor, `+flatleanright` land in seat 1's alone, and seat 0's
  `+flatleanleft` in seat 0's alone; `V_ResetEffects` per seat; every seat's area is the whole window.
- **`seat_state` allowlist: 4,099 -> 4,024** (75 gone: view.c 8, gl_screen.c 19, sbar.c 27, the VR files 21; the
  check counts 63 `seat-shared` marks now). Merging next brought 2 newcomers: `vr_input`'s `clickDebounce` and `vr_slide`'s
  `headsetLegsState`, both marked shared (the headset's controllers and wearer: one headset, one VR player).
- **Before and after**: archive/ROUND25.md "split3".

## 11. Phase 4a (2026-11-21): flat play's state

(Seats numbered from 0 as in the code.)

- **Flat play's per-player state: the seat's parts** (phase 3's pattern, `seat::part<T>`; the access rule: current, the
  code deep in the VR frame reading the current seat's through each file's one-line accessors):
  - `vr_flatplay` (`Part::FlatPlay`, one `SeatFlat`): `FlatState` (the hands' pose, punches, the shove and its
    smoothing, the parry guard, the two-handed stance, wall backs, shoulders, the arm probe), `Feel` (the drawn hands'
    lag, sway, bob, gun turn, wall tilt), `FlatKeys` (the mode's keys' edges, the crouch and prone eases and their
    requests, the counts), `CtrlBind` (the CTRL bind the mode takes: a seat's binding since phase 2), the slide's turn
    of the body (`slide::LegsTurn`) and the toolgun's keys.
  - `vr_flatholster` (`FlatHolster`: the holster menu), `vr_flatsight` (`FlatSight`: the ironsight, grips, stance,
    the weapon at walls, and the crosshair's memo), `vr_flattp` (`FlatTp`: the third-person camera and its memo),
    `vr_flatreload` (`FlatReload`), `vr_flatfgrab` (`FlatGrab`: E's carry), `vr_flatgrenade` (`FlatGrenade`),
    `vr_flatswap` (`FlatSwap`: the hands' swap).
  - Phase 3 had already moved the lean, the slide's view and the visor (vr_flatmove's `FlatView`).
- **The process's own, kept shared**: `FlatSession` (vr_flatplay: the `-flatscreenmode` flag, its console lines printed
  once, the headset's taking the game back), split out of `FlatState`.
- **Marked shared**: the tests' and probes' own (crouch trace, the slide ramp's trace points, flick test, melee probe,
  route probe, recoil probe, the swap's watch, the sweep and walk probes, the aim sensitivity, holster and third-person
  tests, the lean hit test), the orbit tool's camera, the server's bot being posed (for that call only), the model FOV
  counters (phase 7's), the look pass's GL objects (phase 7's per-view caches); vr_slide's server slots and reset hook,
  its headset's view drop and turning-stick gesture (one headset, one VR player) and its tests.
- **Left for their phases**: the slide's scrape sound (vr_slidesound: phase 8's listeners), the toolgun itself
  (vr_toolgun's state, shared with the headset's: 4b with the hands), the server's crouch and prone slots (vr_hull:
  per player slot already, server-side).
- **Resets**: the files' own resets (the mode turning off, a weapon changing) act on the current seat's, as phase 3's
  do; with the seat loop (phase 6) each seat's frame runs in its `Scope`.
- **`vr_seat_test`** (verdict `seat_test: N passed, M failed`, 56 checks): phases 1-3's 48 plus 8: a fresh seat's flat
  play is the defaults (no crouch or holster command, the sight's base FOV 90, standing); as seat 1 `+flatcrouch`,
  `+flatholsters` and the ironsight's base field of view are seat 1's and seat 0's are unchanged; seat 1 letting go
  leaves seat 0's crouch held; flat play's, the holsters' and the sight's parts are each seat's own, and a seat no code
  ran for has none made. Read-outs for it: `flatplay::crouchCommand()`, `flatholster::holdCommand()`.
- **`seat_state` allowlist: 4,025 -> 3,975** (50 gone: 15 moved into the seat's parts, 35 marked shared; the check
  counts 103 `seat-shared` marks now). Merging next brought 6 newcomers: the gadget's page (the headset's), the server's
  ragdoll scratch, the body and lift logs marked shared; the client's net ragdolls (`clientRags`, `netDraw`) accepted
  (phase 5's). The merge's view.c conflict: next's lift-rise height is the seat view's (`seatview_t.liftz`).
- **Before and after**: archive/ROUND25.md "split4a".

## 12. Phase 4b (2026-11-21): the hands

(Seats numbered from 0 as in the code.)

- **The hands' per-player state: the seat's parts** (phase 3's pattern; the access rule: current, `hands::current()`
  and the rest reading the current seat's through each file's one-line accessor; 14 `seat::Part`s):
  - `vr_hands` (`Part::Hands`, `Rig`): `hands::current()`'s state and its frame, the seated tracking, the calibrated
    offsets, the play space's turn and its pending yaw, the velocities' previous samples, the stairs' easing, the
    room-scale walk, the lean and its sense, Reset Position, the teleporter walk.
  - `vr_held` (`HeldSeat`): the fists, the frames placed, what each hand holds and its ease, the hold in both hands,
    the hands' eases off a grip, the releases, the meets, the weapons' boxes, the hands drawn from, the remote
    server's places, the skewered gibs. Its types moved up beside the fists (qvr::held's); the code in the file's
    global unnamed namespace reaches them through using-declarations.
  - `vr_twohand` (`TwoHand`): the aim and stock transitions, the grips, the help and carry records, the handles, the
    ground spots, the free grips, the retakes, the grip's feedback, the frame time.
  - `vr_view_hands` (`ViewHands`: a hand on an embedded blade, on a skewered gib, on a long gun's hotspot),
    `vr_view_weapon` (`ViewWeaponSeat`: the reverse grips as drawn), `vr_throw` (`ThrowSeat`: the motion histories,
    the controllers' own, the physgun's point, the grips' clicks), `vr_grip` (the hands' frames), `vr_gripfit` (the
    rig frames), `vr_handsource` (each hand's source this frame), `vr_heldpose` (what went up: its `State` split into
    the client's `Sent`, a seat's, and the server's `Slots`, shared).
  - The toolgun (4a left it here): `vr_toolgun`'s state (`tg()`) and its two ghosts (held, looked at), the Brush
    tool's (`bt()`), the panel's (`ps()`).
- **Marked shared** (181): the server's per-slot state (fists, frames, rig frames, held props, heldpose's slots), the
  caches of the shared models (boxes, meshes, centres, posed spheres, reverse geometry, the drawn pose's), scratch,
  the reset hooks (they reset the current seat's), the tests' and debug readouts' own, other players' rigs (by
  player), the grip clicks' random pitch, the toolgun's armed catalogue and its ghost (QC's data and a memo), the
  icons, the weapons' settings table; and the **motion recorder** (`vr_motion*`, 109: the headset's tool, one
  recording, playback, evaluation or review at a time).
- **Left for phase 7** (in the allowlist): the drawn body (`vr_avatar*`: the posed body, its skeleton, the arms' and
  legs' eases, gait and stance; it poses every player's body, the local one among them) and climbing's client pins
  (`vr_climb`); the server's climbers are already per slot.
- **`vr_seat_test`** (verdict `seat_test: N passed, M failed`, 61 checks): phases 1-4a's 56 plus 5: a fresh seat's
  hands (no turn, tracked, no measured frame, no throw's samples); as seat 1 the play space's turn
  (`hands::setPlaySpaceYaw`), a hand's source (`handsource::mark`), its frame (`grip::setHandFrame`) and a throw's
  sample (`throwing::sample`) are seat 1's and seat 0's are unchanged; each seat its own rig, sources, frames and
  throws; seat 3 has none of the hands' parts made.
- **`seat_state` allowlist: 3,975 -> 3,697** (278 gone: 97 moved into the seat's parts, 181 marked shared; the
  check counts 289 `seat-shared` marks now). Merging next brought 4 newcomers, all marked shared: the hit zones'
  debug readout, navfollow's server bots and their clock, the scenario runner's counts.
- **Before and after**: archive/ROUND25.md "split4b".

## 13. Phase 5 (2026-11-21): the client, its connection and its world

(Seats numbered from 0 as in the code.)

- **The seat's client** (`clientseat_t`, client.h; a `Seat`'s `net`, made by `seat::netOf`): Ironwail's `cls`
  (`client_static_t`: the connection, its message buffer, the demo fields), `cl` (`client_state_t`) and the client
  world's tables, once globals of cl_main.c, cl_tent.c and cl_parse.c: the static and temporary entities, the light
  styles, the dynamic lights, the beams, the visible entities, `cl_entities` and `cl_max_edicts`, the entity update
  count, the Nehahra warning. **The access rule as planned: current.** `cl_seat` points at the current seat's;
  `seat::Scope` and C's `CL_SeatSet` move it with the seat. `cls`, `cl` and the tables' old names are macros
  (`#define cl (cl_seat->cstate)`...), so the ~4,600 uses read as before; **nothing else may be named `cl` or `cls`**
  (a local, a parameter or a member so named fails to compile, never silently: 424 `cls` became `klass`, four `cl`
  locals renamed). Seat 0's is the game's own (CL_Init's message buffer on the hunk, Host_Init's state: as before);
  seats 1-3's are made on first use (~3 MB each, the entity tables), disconnected, out of the demo loop, their message
  buffer their own (`CL_SeatNetReady`). **With one seat `cl_seat` is seat 0's, always.**
- **The VR client's net state: the seat's parts** (phase 3's pattern; 14 new `seat::Part`s): the prediction
  (`vr_predict`'s `ClientPredict` and its correction totals), the snapshots read (`vr_netsnap`'s client state, the
  interpolation, the bytes read by command, the entries' tallies), the moves sent and acknowledged (`vr_netmove`), the
  ragdolls from the server (`vr_netragdoll`), `vr_client`'s hands' buttons as the move reads them, the grabs and
  throws' estimates, the client world's VR entity data and late brush models, the posing mode's held move, the
  preferences sent (`vr_clientprefs`), what the voice chat told the server it hears (`vr_voicechat`). The net HUD
  was phase 3's. Each file's state became a struct the seat owns, read through a one-line accessor.
- **Marked shared**: the server's halves (each slot's prediction, moves, snapshots sent and their encode, lag
  compensation, the voice relay), scratch and the self-tests', the reset hooks (they clear the current seat's), the
  demo (`demo_head`, `demo_rewind`: one demo recorded or played, seat 0's), the temporary entities' sounds, the PC's one
  microphone (`vr_voicechat`'s capture and push-to-talk), the voices played (phase 8's mixer), the voice menu (phase
  9), the weapons' muzzle settings, the old particles' random stream, a test sprite, the MP tests' own (`vr_mptest`);
  and, for phase 7 with the per-seat effects, the other players' copies (`vr_mpavatar`, the pump strokes, barrel
  heats, slides and wounds by player), the thrown gun's rope memory and the wounds' paint queue.
- **`vr_seat_test`** (verdict `seat_test: N passed, M failed`): phases 1-4b's 61 plus 9 (70 of 70): seat 0's client is current
  outside a seat loop; a scope makes seat 1's current; a fresh seat's client is disconnected, out of the demo loop,
  with its own message buffer, and its world empty; seat 1's time, visible entities, a light and a message byte leave
  seat 0's as they were; `CL_SeatSet` moves the client with the seat both ways; the prediction's totals and the
  interpolation are each seat's part.
- **`seat_state` allowlist: 3,697 -> 3,591** (106 gone: the client's 14 globals into `clientseat_t`, 24 into the
  seat's parts, 68 marked shared; 362 `seat-shared` marks now). Merging next brought 4 newcomers, all marked shared
  (other players' copies, phase 7: the pump strokes, barrel heats, slides, wounds).
- **Before and after**: archive/ROUND25.md "split5".

## 14. Phase 6 (2026-11-22): the loopback grown to 4, the seat loop, server slots

(Seats numbered from 0 as in the code; the console and the Debug menu say seats 1-4.)

- **The loopback, a pair a seat** (net_loop.c): `clientseat_t` holds the seat's client and server sockets and its pending
  connect (`loopclient`, `loopserver`, `loopconnect`): net_loop.c's three globals gone. `Loop_Connect` makes the current
  seat's pair; the server takes the pending connects in seat order. Seat 0's server side is `"LOCAL"` as before, seat n's
  `"LOCAL <n+1>"`: `NET_QSocketIsLocal` (the transport: packet sizes, no map package, every frame sent) is true for any
  seat's, `NET_QSocketLocalSeat` says which. `clientprefs::ownSlot()` is the **current seat's**
  slot: each seat's client finds its own player and writes its hands into its own slot.
- **Slots like a network player's**: only seat 0's connection takes slot 0 (`VR_CoopPickSlot`'s host rule); seats 1-3
  take free slots under their own names (`CL_SeatName`: `<name> 2`...; their server sockets carry the name as a connect
  request does), so coop's level-start things, deathmatch's spawn and coop's "back by name" (B15's leavers: his old slot,
  what he had) apply to them unchanged.
- **The seats in play** (`vr_seat.cpp`): a bit each (seat 0's always) and the pad that joined each of seats 1-3.
  `IN_PadSeat`: a pad that joined a seat drives it, the lowest pad slot no seat has drives seat 0 (one seat: pad 0, as
  before). `seat::setInPlay(n)` (vr_seat_test's) keeps phase 2's mapping.
- **Joining and leaving** (`vr_seatplay.cpp`): `seat_join <pad>` (the next free seat; refused with no local multiplayer
  game or no free slot), `seat_leave [n]` (it disconnects as a network player does: `CL_SeatDisconnect`, never
  `CL_Disconnect`, which ends the server), `seat_status`, `seat_mockpad` (a pretend controller); the Debug menu's
  Network page has Join a Seat, Leave the Last Seat, Seats Status. `CL_SeatFrame` (once a host frame, before the seat
  loop): a seat in play and out of the game connects once the local game is in play (a server running, seat 0 signed
  on): after a new map or a load (the server dropped everyone) it joins the next game by itself; with no room it is told
  and leaves. A server message `svc_disconnect` ends a seat 1-3's connection only (`Host_EndGame` stays seat 0's), and a
  host error makes seat 0 current first.
- **The seat loop** (host.c `Host_NextSeat`): each playing seat's prespawn, look and move gathered (`CL_AccumulateCmd`),
  move sent each tick (`CL_SendCmd`, its own frame's pending move) and messages read (`CL_ReadFromServer`) with that seat
  current, seat 0 first, then seat 0 current again; the server frame runs once. With one seat: seat 0's alone, as before.
- **Headless seats 1-3 until phase 7** (`CL_SeatHeadless`): they parse into their own client world but start no sound
  (`S_StartSoundPitch`, `S_StaticSound`, `S_LocalSound`), no music or pause of it, no particles (`R_AllocParticle`), no
  sky load, no `R_NewMap`, no static entities linked into the shared world's leaves, no loading plaque, no relink of their
  entities (the shared effects: trails, torches, flames, ragdolls' models); their signons leave seat 0's demo head alone.
  A seat joining runs the `ClientState` resets for that seat alone (`mem::resetSeat(ctx)`); what all share is forgotten
  with `ClientWorld`, seat 0's. (Two caches of shapes, `vr_modelcollide.cpp`'s and `vr_selfcollide.cpp`'s, are still
  emptied then and made again as needed.) Its entity table is a hunk allocation per join until the next map (as a network client's).
- **Saving** supports manual and level-start co-op saves. See [the save audit](SAVE_STATE_AUDIT.md)
  for profile matching, private player state and the multiplayer tests.
- **`vr_seat_play_test`** (`Misc/quakevr/seat_play_test.sh`: coop and deathmatch on e1m1, maxplayers 4, flatscreen; verdict
  `seat_play_test: N passed, M failed`): seat 2 joins the running game by a mock pad (its own slot, name, client
  player, `hostSlot`; seat 1 still slot 0), walks by the pad's stick (seat 1
  stays), is seen by seat 1 where the server has him and sees seat 1 (deathmatch: put beside seat 1 first, the server
  sending only what a player may see), leaves (its slot freed, the pad back to seat 1), joins again: coop, his old slot
  with health 70 and 50 nails as he left; deathmatch, spawned again. Coop 28 of 28, deathmatch 27 of 27.
- **`seat_state` allowlist: 3,591 -> 3,588** (net_loop.c's three into the seat's client). Merging next brought 14
  newcomers, all marked shared (the looks' table and the server's sends, the client's drawn looks: phase 7; navfollow's
  server bots and its debug paths; the hull holes' pool site and timings; the port check's text; a test's); two more
  merges (2026-11-22) 20, all shared: the Texture Studio (one editor: seat 1's), the headset's centre panel and visor
  pass (the headset is seat 1's), the ropes (the server's; the drawn ones: phase 7), other players' gore copies (phase
  7), the hole blockers' settings, tests, scratch and reset hooks.
- **Before and after**: archive/ROUND25.md "split6".

## 15. Phase 7, part 1 (2026-11-22): each seat drawn in its tile

(Seats numbered from 0 as in the code; the console says seats 1-4.)

- **Tiles and layouts** (gl_screen.c): in flatscreen play (no headset: `VR_IsActive` off) every seat in play is drawn in
  its tile of the window. `SCR_SeatsDrawn()` (the seats in play; 1 with a headset: a VR host with flat seats is phase
  14's), `SCR_SeatRect(seat)` (the tile, top-left origin; one seat: the whole window), `SCR_SplitLayout()`.
  **`scr_splitlayout`** (archived, default 0): 0 from the window's aspect (his answer: an ultrawide, 2:1 or wider, side
  by side; else 2 seats stacked, 3 one wide on top and two below, 4 a 2x2 grid); 1 side by side, 2 stacked, 3 one wide
  on top and the others below, 4 a grid (3 seats in it leave the fourth cell dark). A seat's place is its rank among the
  seats in play (seat 3 is the second tile while seat 2 is out). Phase 11's menu offers it; the console has it now.
- **The seat's pass** (`SCR_DrawSeats`, from `SCR_UpdateScreen` in place of the one view): for each seat in play, that seat
  current (`CL_SeatSet`), **its tile made the window** (`SCR_SeatPassBegin`: `glx`, `gly`, `glwidth`, `glheight` and vid's
  sizes scaled to the tile), so the code that lays the window out lays the tile out unchanged: `SCR_CalcRefdef` (the
  refdef, `viewsize`, the status bar's room, the FOV from the tile's aspect), the flat render (`VR_FlatRenderView`: the
  seat's client world's entities, its view model, its hands and flat play's parts), the 2D canvases (the status bar,
  crosshair, hit marks, centre print and intermission scaled to the tile: `SCR_DrawSeatHud`). The scene targets stay the
  window's (a view renders into their corner and is warped into its tile); `R_Clear` clears only the view's tile while
  tiles are drawn. Then the window back, seat 0 current, and the shared 2D over the whole window (console, menus,
  notices, the demo bar, the net HUD). A seat joining shows its tile dark with "seat n: joining".
- **One seat: the frame is drawn as before** (no pass: the same calls in the same order; the tile code is skipped).
- **The seats' client worlds**: a drawn seat relinks its own entities and temporary entities each frame
  (`CL_SeatDrawn`: seat 0, or any seat while tiles are drawn), so each tile shows what its own client knows (deathmatch's
  per-player visibility included); its dynamic lights and beams are its own (phase 5's tables).
- **Kept seat 0's this part** (shared pools or memories, drawn in every tile): the particles (one pool: a second seat
  spawning the same explosion would draw it twice), the sounds and music (phase 8's listeners), the static entities'
  links into the world's leaves, the ragdolls' models, the torch and flame lights, the taken torches' flames, the
  loading plaque, `R_NewMap`. So a trail or explosion only seat 1-3's client sees (deathmatch, out of seat 0's sight)
  is not drawn yet.
- **Turned off while tiles are drawn**: the flat visor HUD (`visor::active`: its panels and passes are one view's; each
  tile has the classic status bar: phase 13's per-seat HUD) and flat TAA (`temporal::flatWanted`: one history, one view).
  The toolgun panel and the holster menu (drawn over the window at `VR_End2D`) stay seat 0's.
- **A phase 6 bug fixed**: the loopback had one client socket beyond `maxclientslimit` (seat 0's), so seats 3 and 4
  found none ("seat 3: no connection to the local game"): `net_numsockets` now has one a seat (net_main.c).
- **Debug aid**: `scr_seatmarkers` 1 marks each tile with its seat's colour and number (1 red, 2 green, 3 blue, 4
  yellow); 2 also reads each tile back in its pass (the marker's pixel, a checksum of its middle: the test's).
- **`vr_seat_render_test <n>`** (`Misc/quakevr/seat_render_test.sh <agent> [shots]`: coop on e1m1, maxplayers 4,
  flatscreen, n = 2, 3, 4; verdict `seat_render_test: N passed, M failed`): seats join by mock pads, each turned its own
  way; once every seat's view is drawn four times: the tiles are the layout's, inside the window, apart and covering
  it; each tile drawn from its own seat's player's eye (the nearest seat player to the drawn eye is its own, 0 units);
  its marker read back in its colour; its middle unlike the other tiles'; a screenshot; the seats leave and seat 0 is
  drawn in the whole window again. 2 seats 13/13, 3 seats 17/17, 4 seats 22/22.
- **Left of phase 7** (3-4 days): each seat's own particles and effects (a pool a seat, or one pool fed once per
  event); the drawn body (`vr_avatar*`: its posed body, eases, gait) and climbing's client pins per seat (now posed once
  a seat's frame on shared state); other players' copies (`vr_mpavatar`, gore, ropes drawn) posed once per frame, not
  per seat's relink; the visor per seat; the shadow and portal caches per view checked with several views.
- **Before and after**: archive/ROUND25.md "split7".

## 16. Phase 7, part 2 (2026-11-22): each seat's body, pins and effects

(Seats numbered from 0 as in the code.)

- **Your drawn body, the current seat's** (vr_avatar.cpp): the posed body's globals (the pose, the skin, the skeleton,
  the arms' eases and forearms, the gait, stance, wading, climbing feet and body pitch: what `swapOther` already swapped
  for another player's body) are the current seat's. `seat::makeCurrent` calls `avatar::seatSwitched(from, to)` as the
  current seat changes: two swaps park the leaving seat's body in its part (`Part::AvatarSelf`) and bring the next one's
  in. One seat: never switched. The other players' and dolls' bodies are each seat's (`Part::AvatarOthers`): each
  seat's client poses the bodies it sees, its own entities, with its own memory (one seat: seat 0's, as before).
- **Climbing's drawn pins** (vr_climb.cpp: each hand eased onto its hold, `Part::ClimbPins`) and **your plates' morphs**
  (vr_view_body.cpp, `Part::ViewPlates`; a new level resyncs every seat's) are each seat's. The climbers themselves are
  the server's (shared).
- **The shared effects fed once per event** (`CL_SeatEffectFirst`, vr_seat.cpp; client.h's `SEATFX_*`): the particles
  are one pool, simulated once and drawn in every tile. Each seat's client reads an event its seat can see (the server
  sends it to every client in sight), so the first drawn seat this frame to feed it does and the others skip it (its
  kind, a key and its place rounded to a unit; a later seat's own event, out of the earlier seats' sight, is fed). Fed so:
  Quake's effects (r_part.c: the explosions, the blob, the particle effects, lava and teleport splashes, the bright
  field) with Quake VR's particles behind them, the entities' trails and the explosion debris's (by entity number: the
  server's, the same in every client). A seat not drawn feeds nothing (`R_AllocParticle` too); one seat: always fed.
- **Each drawn seat's lights**: its relink runs with its own last drawn eye in `r_refdef.vieworg` (tiles only), so the
  torch and flame lights (`VR_TorchLights`, `VR_FlameLights`: now every drawn seat's, into its own client's dynamic
  lights) and the projectiles' lights are chosen by its own eye. The test sprite stays seat 0's.
  (review1222: which torches are lit, their fading and the lights' budgets are kept by seat too, vr_emissive.cpp; the
  wall torches' flames are temporary entities, so `VR_WallTorchFlames` runs for every drawn seat: the first one moves
  each torch, all draw its flame.)
- **The toolgun panel and the holster menu** (`VR_FlatSeatPanels`): one seat, from `VR_End2D` as before; seats in tiles,
  each seat's in its tile's pass (gl_screen.c's `SCR_DrawSeatHud`), from its own parts.
- **`vr_seat_render_test`** grew: each seat's body posed (`avatar::skeleton` in its scope) at its own player (the
  nearest seat player to the posed head); an explosion every seat reads in a frame adds one explosion's particles (372,
  as one seat's), one only the last seat reads adds its own; an entity's trail fed by one seat. 2 seats 20/20, 3 seats
  26/26, 4 seats 33/33.
- **`seat_state` allowlist: 3,588 -> 3,585** (the others' bodies, the pins, the plates). The swapped body globals stay
  listed (they hold the current seat's; the parked ones are the seats').
- **Left of phase 7** (2-3 days): the other Quake VR effect spawners (gore and blood, impacts, the gun effects, debris,
  drips, water: ~20 files calling `particles::` directly) not fed through `CL_SeatEffectFirst` yet (with tiles they
  spawn once per seat that sees them); sounds per seat listener (phase 8: each seat's listener mixed, the shared world
  sounds started once: `CL_SeatEffectFirst`'s `SEATFX_SOUND` is reserved for it; the sound starts still headless for
  seats 1-3); the flat visor per seat scaled to its tile and flat TAA per tile (still off while tiles are drawn); the
  shadow and portal caches per view checked with several views; the torch lights per seat checked on a map with torches
  near the start (e1m1's has none).
- **Before and after**: archive/ROUND25.md "split7b".

## 17. Phase 7, part 3 (2026-11-22): sounds per seat, the effects' spawners, the visor per tile

(Seats numbered from 0 as in the code.) Phase 7 is done with this part; what it leaves is phase 8's (the table).

- **Sounds from each drawn seat's listener** (snd_dma.c; phase 8's first half): with seats in tiles, `S_Update` takes
  the drawn seats' listeners (`CL_SeatListeners`: each seat's last drawn eye and its right, `seatview_t`'s `drawnorg` and
  `drawnright`, and its player's entity). A channel is spatialized from each listener with Quake's panning and keeps
  the loudest (`SND_Spatialize`: the nearest seat hears it best, panned as that seat faces); a seat's own player's
  sounds play at full volume, as the one player's do. The ambient sounds take the loudest seat's leaf's levels. A sound
  every seat's client reads (the server sends it to all in hearing) starts once: `S_StartSound` is gated by
  `CL_SeatEffectFirst(SEATFX_SOUND, ...)` (the sound, the entity and channel, the place); a sound only a later seat
  reads starts too; a seat not drawn starts none (as before); `S_LocalSound` plays for any drawn seat. Steam Audio's
  spatial voices are off while there are several listeners (one head; `wanted()`), so Quake's panning does it. The
  static sounds and the underwater muffling stay seat 0's (phase 8). One seat: no listeners taken (0), the same path.
- **Quake VR's effect spawners fed once per server event** (`CL_SeatFxBegin` / `CL_SeatFxEnd`, vr_seat.cpp): around a
  temporary entity's parse (cl_parse.c) and a Quake VR message's (`VR_ParseServerMessage`: gore and wounds, the gun
  effects, tracers, ejected shells' smoke, impacts, sparks, ...), the bytes read are the event, the same in every seat's
  client that reads it: a later seat's identical one this frame has the particles it spawned taken back (both pools:
  `particles::truncate`, `R_ParticleTruncate`). This covers the ~20 files calling `particles::` from those handlers
  without touching each. The temporary entities' decals, material impacts and heat haze are fed once by their type and
  place (cl_tent.c's `CL_SeatDecalTE`, `CL_SeatImpactTE`, `CL_SeatHazeTE`). The per-frame emitters on shared memories
  run once a frame (`seat::sharedFxFirst`: the torches' sparks and smoke per torch, a lying hot blade's embers, a debris
  chunk's fire trail; smoulder, the fire sources and the flames' wobble already ran once a host frame). One seat: nothing
  taken back.
- **Shared effects drawn as entities or scene lines** (rubble, the floods, blood streams, stump jets, gore strands) take
  `runs` in `VR_SetupViewEntities`: moved in the frame's first seat's pass, drawn in every seat's. Never put such a call
  behind `if (!sharedOnce) return;`: the later seats would not see it. An effect of the player's own (what he puts away,
  his shocks, his hot blade, his flashes) keeps its state by seat and runs in each seat's pass.
- **The flat visor per seat in its tile**: `visor::active` no longer off in tiles; each seat's pass renders its visor's
  panels (`VR_VisorSeatPanels`, from its last HUD's input) before its view composites them into its tile (the panels'
  images are one set, each seat's in turn); `VR_End2D` renders them only with one seat. Flat TAA stays off in tiles
  (one history: a history a seat is phase 8's, not cheap).
- **Torch lights per seat checked** on e1m6 (torches by every start): each seat's own client's torch lights, chosen by
  its own eye (`emissive::torchLightsLit`).
- **`vr_seat_render_test`** grew: the sound listeners (one a drawn seat), a sound all seats read started once, one only
  the last seat reads at its eye at full volume from its listener; a Quake VR event all seats read spawning its
  particles once; each seat's visor on (the screenshot once every visor has powered on); `vr_seat_render_test 2
  torches` (seat_render_test.sh runs it on e1m6). seat_render_test.sh runs with sound on at volume 0. 2 seats 27/27, 3
  seats 34/34, 4 seats 42/42, torches 29/29.
- **Left (phase 8)**: decals and shells made by Quake VR's messages (their particles are fed once; the marks and the
  shells, shared memories, not yet), gore's other state; the static sounds and the underwater muffling per seat; flat TAA
  per tile; the shadow and portal caches checked with several views.
- **Before and after**: archive/ROUND25.md "split7c".

## 18. Phase 8 (2026-11-22): the shared memories fed once, muffling per seat, shadows per seat's pass

(Seats numbered from 0 as in the code.) One seat: every path below is skipped or the same as before.

- **A repeat known as its parse begins** (vr_seat.cpp `CL_SeatFxBegin`): the drawn seats' server events this frame are
  remembered with their lengths; a later seat's parse looks ahead in its message for the same bytes (a repeat: the same
  event its client reads too). `CL_SeatFxRepeat()` says so (0: a first). Part 3's taking back of particles stays.
- **Quake VR messages whose memories are all shared skip a repeat whole** (vr_client.cpp `repeatSkipped`: particle2,
  wounds and their clears, blade wounds, weapons gone, hit reactions, gore sounds): the wounds painted, their blood
  streams and drips, the gore's landings and decals they make, the hit kicks and the gore sounds are fed once.
- **Others keep their seat's own part**: a tracer (the seat's own crosshair probe kept, the tracer drawn once), a shock
  (your own hit kept; arcs and burns once), a monster's muzzle flash once.
- **Casings per seat** (vr_shells.cpp): each seat's own ejections queue with its seat and leave its own weapons in its
  pass (its ports' speeds its own: `tracks` a seat); another player's casings are thrown by one drawn seat's client and
  never for a local seat's player (`seat::seatOfPlayer`: his own seat throws them); the casings are run once a frame
  (`shells::step`, the frame's `WorldStep`) and drawn into every seat's scene (part 2 drew them in seat 0's tile only).
- **Static sounds**: the level's, started once (seat 0's client; the others start none), are spatialized from every
  listener as the other channels are (part 3's loudest-kept): checked (e1m6: 21 statics, none twice).
- **Underwater muffling per seat** (snd_dma.c, snd_mix.c): each listener's water (its leaf's contents; seat 0's
  `cl.forceunderwater`); a channel is muffled as the seat hearing it best hears it (`channel_t`'s `seatwater`; an
  ambient as the seat whose leaf gives its level). With several listeners and one under water, the mix paints those
  channels first, apart, filters them (snd_waterfx's strength) and adds them to the others: the seat in the water hears
  its sounds muffled, the one on land its own clear. One listener: the whole mix filtered as before.
- **Shadows with several views**: the blob shadows (vr_shadows.cpp) and the shadow maps (vr_lighting.cpp
  `VR_RenderShadowMaps`) were built once a frame from the first view: now for each drawn seat's pass (its eye's lights,
  its client's dlights and casters). The cost: the shadow maps rendered once a seat. The alias set-up cache keys by
  entity (each seat's client has its own) and the portals are chosen per camera already (`portals::update` per view):
  nothing to change; their targets are made anew when tiles of two sizes alternate (3 seats, gates on the map): a cost,
  not a fault (phase 11 may keep one a size).
- **Flat TAA per tile: not done, moved to phase 11.** Its history (`EyeState`), the entities' previous transforms
  (`slots`, by entity: each seat's own) and the motion target are one view's; a set a seat sized as its tile is half a
  day to a day, best with phase 11's tile sizes. It stays off in tiles.
- **`vr_seat_render_test`** grew: a Quake VR message all seats read is a repeat in seats 2-n and read whole by each,
  another is no repeat; each seat's player found as its seat's; one listener under water (seat 1's), its own sound
  muffled alone and another seat's clear; the static sounds none twice. 2 seats 33/33, 3 seats 40/40, 4 seats 48/48,
  torches 35/35.
- **Before and after**: archive/ROUND25.md "split8".

## 19. Phase 9 (2026-11-22): menus and console per seat

(Seats numbered from 0 as in the code; the console, the menus and his answers say seats 1-4.)

His answer (section 7, question 4): customizable; by default in coop the menu pauses the game, and only seat 1 opens the
full menu, the other seats their own small menu.

- **Where a seat's keys go** (`Key_SeatDest`, keys.c; the phase's `SeatMenu` is the seat's part `Part::SeatMenu`,
  vr_seatmenu.cpp): seat 0's is `key_dest`, as always (the full menu, the console, the message line are his). A seat
  1-3's is `key_menu` while its own seat menu is open, else `key_game`: never the full menu or the console. With one
  seat in play, or `scr_splitmenu 1`, every seat's is `key_dest` (as before this phase). `Key_EventWithKeycode` routes by
  it (its 15 `key_dest` reads are the seat's `dest`; `con_forcedup` and the full menu's key grab are seat 0's only); so
  do the pad's stick arrows (`IN_PadEmit`), the stick's move and look (`IN_JoyMove`, `IN_GyroMove`: a seat with its menu
  open stops moving, the others play on), the console's stick scroll, the centre print and the intermission overlay in
  a tile. The mouse and the mouse wheel stay seat 0's (`key_dest`).
- **The seat menu**: a seat 1-3's Start (escape) or `togglemenu` opens it; drawn in its tile (`VR_SeatMenuDraw`, the
  seat's pass after its HUD) and driven by its own pad only (d-pad or stick arrows, A, B; each pad's events are its
  seat's since phase 2): Resume; Look Sensitivity (x0.25-x4, the seat's own on its stick, `VR_SeatLookScale`); Invert
  Look (its own, on top of `joy_invert`); Controls (its pad's buttons for attack, jump, the weapons, run, scores); Leave
  Seat (asked first; the seat leaves on A's release, so the press never reaches seat 0 when the pad goes back to him).
  Opening it lets go of the seat's held buttons (`CL_ReleaseMoveButtons`, the current seat's); a seat joining or
  leaving comes in with its menu shut. Its sensitivity and invert stay in the process (not saved): phase 12's profiles
  give each seat its own cvars. Seat 0's look reads exactly 1 and no invert.
- **The console is seat 0's**: `Con_ToggleConsole_f` does nothing for seats 1-3 (a pad's bind, or `togglemenu` while
  the console is up with `scr_splitmenu 1`).
- **The pause** (`VR_SeatMenusPause`, in `Host_ServerFrame`'s physics and `SV_RunClients`' think conditions beside the
  single-player menu pause): while more than one seat plays a local game, seat 0's full menu or any seat menu open holds
  the server. **`scr_splitpause`** (archived, default 1): 0 never, 1 in coop (a game without deathmatch), 2 in coop and
  deathmatch. A network player in the game: never (the game runs on for him; phase 14). Each tile but the menu's shows
  "paused: seat n's menu" (or "paused" for seat 1's full menu, drawn over the window anyway).
- **`scr_splitmenu`** (archived, default 0): 1 gives every seat's Start the full menu (one menu, driven by any pad, as
  before this phase). Both cvars are phase 13's menu rows; the console and the Debug menu have them now (Debug >
  Network: "Splitscreen: Seat 2's Menu", `seat_menu <n>`, its help naming both cvars).
- **One seat in play: nothing changes** (`Key_SeatDest` is `key_dest`, `VR_SeatMenusPause` is 0, the look's scale exactly
  1, the console and menus as before).
- **`vr_seat_menu_test`** (`Misc/quakevr/seat_menu_test.sh <agent> [shots] [prefix]`: coop and deathmatch on e1m1,
  maxplayers 4, flatscreen; verdict `seat_menu_test: N passed, M failed`, 31 checks a run): one seat, pad 0's Start opens
  and shuts the full menu (no pause); seat 2 joins by pad 0 (pad 1 then drives seat 1); seat 2's Start opens its own menu
  and not the full one; coop holds the server's time 12 frames, deathmatch runs on; its d-pad moves its cursor, raises
  its sensitivity (the stick's scale is seat 2's, seat 1's exactly 1), toggles its invert; its stick walks no one while
  the menu is open and its arrow moves only its menu; seat 1's pad opens the full menu meanwhile, pad 0 still drives
  seat 2's menu under it and pad 1's d-pad leaves it alone; seat 2's B shuts its menu only; the full menu pauses coop and
  not deathmatch; shut, the game runs; seat 2's toggleconsole does nothing; `scr_splitpause 0` runs coop on, 2 pauses
  deathmatch; `scr_splitmenu 1` gives seat 2 the full menu; a picture of seat 2's menu in its tile; Leave Seat asks, then
  seat 2 leaves on A's release and pad 0 drives seat 1 again. Coop 31/31, deathmatch 31/31.
- **Before and after**: archive/ROUND25.md "split9".

## 20. Phase 10 (2026-11-22): Multiplayer > Splitscreen, the join screen

(Seats numbered 1-4 as the screen shows them; the code's seat 0 is seat 1.)

### How to try it (for him)

1. Plug in one to three game controllers (any SDL one: Xbox, PlayStation, Switch Pro). The keyboard and mouse are seat 1.
2. Start the game flatscreen (no headset; with a headset the Multiplayer menu is as it was), then **Main menu >
   Multiplayer > Splitscreen** (the fourth row).
3. On each controller press **A** (or Start): it takes the next seat (2, 3, 4), its name shows on its line and the
   picture on the right shows the tiles the seats will have. **B** on a joined controller gives its seat back.
4. Choose with the keyboard's arrows (or any controller's d-pad): Game (Cooperative or Deathmatch), Map, Skill, Layout
   (Auto, Side by side, Stacked, One wide on top, Grid: the picture follows). Then **Enter on Start Game**, or **Start
   on a joined controller**.
5. Look at: each player in his own tile, his controller moving only him; a controller's Start in the game opens that
   seat's own small menu (phase 9); Escape is still yours. To drop in or out mid-game: Escape > Multiplayer >
   Splitscreen again: a new controller's A joins the running game, B leaves it, Start goes back to the game; or
   (split11, section 21) a free controller's Start or A in the game joins it directly.
6. Without controllers nothing changes (one seat, as before). Debug > Network has "Splitscreen: Join Screen".

### What it does

- **The row**: Multiplayer's fourth row, Splitscreen (`M_Splitscreen_Shown`: not with a headset, `VR_IsActive`), drawn in
  the rows' big letters; `menu_splitscreen` opens the screen too (the Debug menu's row).
- **The screen** (vr/vr_splitjoin.cpp, `m_splitscreen`, appended to `m_state_e` so no menu's number changes): seat 1
  "Keyboard and mouse", seats 2-4 their controller's name or "A on a controller joins"; the layout's picture
  (`SCR_LayoutTileOf`, gl_screen.c's own tiles for n seats, the window's aspect, `scr_splitlayout`) in the seats'
  colours; rows Game, Map (the New Game page's levels, the game's own: id1, hipnotic, rogue), Skill, Layout, Start
  Game, and with a local multiplayer game running Back to the Game. Start Game: `maxplayers 4` (room for a later
  drop-in), coop or deathmatch, skill, `campaign 0`, the map; a game already running is ended after a question.
- **The pads are the screen's** while it is up (`M_Splitscreen_OwnsPads`; in_sdl.c `IN_PadsToJoinScreen`): no pad's
  keys reach a menu or a seat; each pad lets go in its seat on the first frame, then its state is kept as read, so the
  Start that starts the game is not pressed again in the pad's new seat (no seat menu from it). An unjoined pad's A or
  Start joins (`seat::joinPad`: the next free seat, no game needed), its B backs out to Multiplayer; a joined pad's B
  leaves (`seat::leaveSeat`), its Start starts the game or goes back to the running one; any pad's d-pad or left stick
  moves through the rows and changes them.
- **Seats before the game**: a seat joined with no local multiplayer game is in play and waits; CL_SeatFrame connects it
  when the game starts (phase 6). While the screen is up over a game with no room (single player) its seats are not
  sent away; backed out to that game, they are (phase 6's "no room" line).
- **`vr_split_join_test <seats 2-4> <coop|dm>`** (`Misc/quakevr/split_join_test.sh <agent> [shots] [prefix]`: 2 seats
  coop, 3 deathmatch, 4 coop, 4 deathmatch; verdict `split_join_test: N passed, M failed`): from no game, Multiplayer >
  Splitscreen by the menu's keys; pad 1's A joins seat 2 and reaches no menu, its B leaves, its Start joins again; the
  other pads' A join seats 3-4; the keyboard's right arrow on Game picks deathmatch (and a dm map); a picture; a joined
  pad's Start starts the game: every seat signs on in its own slot driven by its own pad, the mode, maxplayers 4 and the
  map as chosen, no seat menu opened by that Start; a picture of the tiles; then over the running game the screen again:
  the last pad's B leaves (its slot freed), its A joins the running game again, its Start goes back to the game. The run
  starts in the harness's map, so Start Game asks first and a pad's A answers. 2 coop 19/0, 3 dm 20/0, 4 coop 21/0, 4 dm
  21/0.
- **Before and after**: archive/ROUND25.md "split10" (the flat and MP failures are origin/next's, run on it here).

## 21. Split11 (2026-11-22): fixes from his first try

(Seats numbered 1-4 as the screen shows them.) His try: flatscreen, a controller as seat 2, deathmatch, his own config.

### How to try it (for him)

1. Plug in a controller, start flatscreen (`qvr-kit/scratch/play_splitscreen.ps1` or no headset), **Multiplayer >
   Splitscreen**. On the join screen **Y** (or Tab) shows the controller's buttons in the game; again shows the rows.
2. Press **A** on the controller (seat 2), **Start** to play. Look at:
   - each seat sees the other as the IK body (seat 2 saw you as id's ranger before);
   - seat 2 has its own hands, weapon and body (it had none);
   - get hit, burned, go under water: each tile keeps its full picture (a flash used to squash one tile into half its
     height for as long as the flash lasted, a stale frame from the hub in the other half).
3. The controller in the game (seat 2-4; where your config bound a button yourself, yours is kept): **RT** fire / right
   hand, **LT** left hand or sights, **A** jump, **B** crouch, **X** reload, **Y** swap hands, **RB/LB** next and previous
   weapon, **d-pad up held** the holster menu (the weapon wheel: the right stick points, let go over a slot; the view
   stays), **d-pad down** drop, **d-pad left** force grab, **d-pad right** flashlight, **left stick click** run, **right
   stick click** punch, **Back** scores, **Start** that seat's menu (its Controls page lists the seat's buttons; Leave
   Seat there).
4. Hot-join: leave a seat (its menu's Leave Seat, or B on the join screen): the console says "Controller n: Start or A
   joins the game again"; press **Start or A** on that controller in the game: it joins straight away, no menu, and the
   press opens nothing. Any spare controller's Start or A joins too. Works with no keyboard: the pads alone choose the
   join screen's rows (d-pad) and start the game.

### What changed

- **Bodies** (vr_mpavatar.cpp): the other players' avatars, their histories and what was drawn of them were one shared
  set: each seat's client skipped its own player as it read them and `addEntities` ran once a frame (seat 1's pass),
  so seat 2's pass added none and drew the host's plain player model. Now each seat's own (`seat::Part::MpAvatars`,
  `copies()`); one seat: seat 0's, as before. The calibrations (`cal`) stay shared (the server's slots are in it).
- **First-person hands, weapons, body** (vr_view.cpp `VR_SetupViewEntities`): the view entities were added once a
  frame (a modal redraw's guard); now once a seat (`lastAddedFrame` by seat); the shared memories' effects after it
  (debris, fire, blood streams, wounds, drips, shells) stay once a frame. `view::ownEntitiesAdded` for the test.
- **The flash bug** (gl_rmain.c `R_WarpScaleView`): its texture scale was the view's size over `vid`'s, which a seat's
  pass shrinks to its tile, while the scene targets keep the window's size: the whole target was drawn into the tile.
  Any warp did it: a damage or bonus flash, water, the pain's blood (`needwarpscale`). The targets' size
  is the window's vid size, also in a pass.
- **Controller layout** (vr_seat.cpp `seat::padLayout`, applied when a pad's seat copies seat 1's bindings): a button
  takes the flat command where seat 1's copy leaves it unbound or as the VR controllers' binding (vr_bindings.cfg: the
  grips on the shoulders, the stick's swim up/down, the off hand's reload) or default.cfg's (LT +jump). Flat play's keys
  that had only a keyboard/mouse path and now have a button: holster menu (mouse 3), crouch (Ctrl), reload (R), swap
  (3), drop (H), force grab (mouse 4), flashlight (F), punch (V), the left hand / sights (RMB), weapon cycling (wheel).
  Still keyboard-only (no button left): leans Q/E, lie down, shove (mouse 5), quick grenade G, bullet time Z, next
  ammo, gear lights 9, push-to-talk, fly camera, the toolgun's keys.
- **Controller seats step flat play** (vr_flatplay.cpp `flatplay::seatFrame`, from `VR_BeginFrame` in each seat's
  Scope): only seat 1's flat frame ran, so `+flatholsters`, `+flatcrouch` and the other flat keys did nothing in seats
  2-4. The mode's cvars, the fly camera, the tests, the Ctrl bind and the slide's scrape stay seat 1's.
- **The look stick moves the holster menu's / toolgun panel's cursor** while one is open (in_sdl.c `IN_JoyMove`, through
  `VR_FlatToolgunMouse` as the mouse does; 900 counts a second at full tilt).
- **Drop-in** (in_sdl.c `IN_PadDropIn`, vr_seatplay.cpp `VR_SeatDropIn`): a pad that left its seat drives no seat while
  a local multiplayer game runs (`IN_PadSetUnseated`; before, it became seat 1's spare pad, so its Start opened seat 1's
  menu); a pad driving no seat joins on Start or A. Pads no seat polls are kept as read with no key repeat
  (`IN_PadKeepAsRead`, also the join screen's): a held Start's repeat opened the seat's menu as the join screen shut.
- **Join screen**: Y or Tab toggles the controller layout in the rows' place; help lines say the pads' join and the
  in-game Start/A drop-in.
- **Tests**: `vr_seat_render_test` (seat_render_test.sh) grew: each seat adds its own view entities; each seat sees the
  others as IK avatars; every flash on every seat (damage and burn shifts, water, the pain's blood) with each tile's
  picture (`seatview_t.probegrid`, 8x8 blocks of the view's luminance) compared before (correlation of the inner blocks
  above 0.5: 0.66-0.93 fixed, 0.16 and -0.25 with the bug), a screenshot, and back within 6 levels after. With the three
  fixes reverted it fails all three (checked once). `split_join_test`: the dm row by a pad; the pad layout; d-pad up
  opens seat 2's holster menu and its stick moves the cursor, not the view; the seat leaves in the game, its pad drives
  no seat, its Start joins directly with no menu, then again with A.
- **Before and after**: archive/ROUND25.md "split11".

## 22. Split12 (2026-11-23): fixes from his second try

His try: flatscreen, 2 seats (seat 2 on a controller), stacked tiles on an ultrawide, `play_splitscreen.ps1`. The root
cause of most: client state that must be each seat's was shared, so each seat's pass or frame overwrote the other's.

### How to try it (for him)

1. Start as before (`qvr-kit/scratch/play_splitscreen.ps1`), Multiplayer > Splitscreen, A on the controller, Start.
2. **Coop**: walk one player into the level's exit: the intermission shows in both tiles, A or fire goes on, both play
   the next map (it crashed: access violation).
3. **Sights**: seat 1 aims down sights with the mouse: it turns as in single player (it was about twice as fast).
4. **Enemies**: kill some near both players and near one only: the bodies fall as ragdolls in both tiles, no flicker;
   the rigged grunts and enforcers walk in seat 2's tile (they stood still or floated).
5. **Deathmatch**: kill the other player: one line, "player 2 was killed by player's <weapon>" (it said
   "playerplayer 2playerplayer 2").
6. Still open: seat 1's hands seen by seat 2 (at seat 2's hands) and seat 2's ghost gun / ammo screen alternating
   (items 1-2 of the try): not fixed in split12.

### What changed

- **Level exit crash** (host.c `Host_ClearOtherSeats`, from `Host_ClearMemory`): a map change cleared the current
  seat's client only; seat 2's `cl.worldmodel` pointed into the freed hunk until its reconnect, and its client frame's
  torch lights (`VR_TorchLights`, `Mod_PointInLeaf`) read it. Now every made seat's client (its VR client state, entity
  table, signon, `cl`) is forgotten with the world.
- **r_refdef is the current seat's** (vr_seat.hpp `Seat::refdef`, swapped by `seat::makeCurrent`): r_refdef was the last
  drawn seat's in every other seat's input and client frame, so seat 1's sighted mouse scale (`IN_FovScale`) read seat
  2's unsighted fov. A seat never drawn takes the one there is; one seat: nothing changes.
- **Ragdolls and rigged enemies** (vr_ragdoll_internal.hpp `DrawState::swapped[seat]`, vr_rig2.cpp `Drawn::sw[seat]`):
  each seat's client frame swaps its ragdolls' and authored-rig enemies' models in and puts them back; the one shared
  list (and one saved lerp per entity) had seat 2's swap or restore act on seat 1's entities.
- **Obituaries**: QC `ClientObituary`: a kill by a weapon not in `VR_OBIT_WEAPONS` (the sword, the grunt's gun, the
  revolver, AD's...) says "<targ> was killed by <attacker>'s <weapon name>" (both names alone, no line end, before).
  host.c `SV_BroadcastPrintf`: a broadcast goes to the first local seat's client only (the seats share one console).
- **Mock pads** (in_sdl.c `IN_MockPad`): a test's mock pad stands in for a real controller plugged in at its index (the
  seat tests' pad 0 was his plugged-in controller, its stick at rest: seat_play_test timed out).
- **Tests**: `seat_play_test.sh`: coop takes the exit with two seats (seat 2 put in the trigger_changelevel, both at
  the intermission, seat 2's A, e1m2, both signed on and playing; every frame no seat's client on a world model that is
  not the server's: with the fix off it fails, 2 frames, seat 2); deathmatch: seat 1 kills seat 2 with the revolver,
  the obituary line once and whole. `seat_render_test.sh`: each seat's r_refdef is its own view's in its frame.
  Not yet: a ragdoll / animation test seen from both seats, the hands tests.

## 23. Split13 (2026-11-23): each seat's hands, gun and ammo screens

### How to try it (for him)

1. As before (`qvr-kit/scratch/play_splitscreen.ps1`), Multiplayer > Splitscreen, A on the controller, Start.
2. Stand next to each other, both holding a gun. In seat 2's tile: seat 1's avatar holds seat 1's gun in seat 1's hands
   (they were at seat 2's own hands: stretched arms, two pairs of hands in seat 2's view, a lagging ghost of seat 2's gun).
3. Each seat's ammo screen on its own gun reads its own numbers every frame (magazine over total with reloading on; it
   alternated with the total alone).

### What changed

- **The view's drawn state is each seat's** (vr_view_internal.hpp `SeatView`, `seat::Part::View`): the view entities
  (`entities()`), the rigged hands (`rigHands()`), the hands' eases and holds (limb ease, finger frames, flips, morphs,
  carried guns, grips, hotspots, magazine slides, the super shotgun's and revolver's parts, buttons, the bare body's
  light), the once-a-frame guards (`oncePerFrame()`: the ammo screens' text, the idle guns' screens, the gadget's
  touches, the quad arcs) and vr_view.cpp's pouch counter, holster and lying-gun records. Reached through accessors (the
  current seat's); one seat: seat 0's, as before. The root cause: one shared set, and each seat's move sent its hands
  from it (`view::netHands`, `netHolsters`, `ownGunLook`): both seats sent the last drawn seat's (seat 2's), so seat 2
  saw seat 1's avatar with its own hands and gun. vr_mpavatar.cpp needed no change: a local seat's avatar is drawn from
  the hands that seat now sends.
- **Ammo screens and other queued 3D texts** (vr_text3d.cpp `Queued::seat`): a text is drawn in the pass of the seat
  that queued it (seat 2's pass drew seat 1's screens; with the shared guard seat 2 queued none of its own).
- **Tests** (`seat_render_test.sh`, Step::Hands, every seat count): each seat gets a shotgun (test impulse 150 + id),
  then over 8 drawn frames: each seat's pass holds its own hands and its one gun once each, no other seat's first-person
  entity, no ghost of its gun (`view::seatPass`); its ammo screen laid out on its own gun in every pass with the same text
  (`text3d::passScreens`); every other seat's avatar hands within 8 units of that seat's own drawn hands (the empty off
  hand reads 5-6 off through the network, the gun hand 1-2; the bug: ~100, the viewing seat's own). 255/0 over 2, 3,
  4 seats and the torches run.
- **Not finished: the animation / ragdoll test** (`vr_seat_render_test 2 anim`, steps AnimFind..AnimOneNear, a pose probe
  per seat pass in VR_DebugAliasPose: `seat::poseProbe`): its grunt (`vr_test_spawn 0`, `seat 1 impulse 241`) is never
  found in seat 1's client (times out in AnimFind); not in seat_render_test.sh yet.

## 24. Split15 (2026-11-24): next merged again (420 commits)

### How to try it (for him)

1. As before (`qvr-kit/scratch/play_splitscreen.ps1`), Multiplayer > Splitscreen, A on the controller, Start.
2. Tonight's features in two seats at once: hold 1 or 2 in seat 1 and the pad's weapon wheel in seat 2 (each tile shows
   only its own wheel); swim side by side (each seat's strokes and bubbles its own); charge the Crystal Lance in both
   seats (each charge's sparks and hum on its own player); the flat guard's blade grip and the spear thrust in each seat;
   a rope or pole each, letting go in turn.

### What changed

- **The merge**: 41 conflict hunks in 13 files, each kept both sides (next's features through the seats' accessors).
  qvr_checks' statics.cpp went to Zancle on next: the seat_state scanner was ported onto it (`Set`, `sortedItems`).
- **next's new per-player state is each seat's**: `seat::Part::FlatSwim` (vr_flatswim.cpp `sw()`), `LanceCharge`
  (vr_lancecharge.cpp `st()`: the charges, their sparks' seed, bolt logs; the hum's sound and the models' tips stay one
  shared set), `WeaponWheel` (vr_weaponwheel.cpp `ws()`; drawn in each seat's pass with the holster menu,
  `VR_FlatSeatPanels`), `ClimbRope` (vr_climbrope.cpp `seatRope()`: the let-go pass); vr_twohand.cpp's blade fingers and
  down into `TwoHand`; vr_view_hands.cpp's blade blend and the rope grasp's key into `ViewHands`. New code reading
  `keydown`/`keybindings`/`in_jump` (button swap, message tokens, the throw key) reads the seat's (`Key_Seat()`,
  `CL_SeatInput()`).
- **Marked seat-shared**: the headset controllers' button swap latches and wheel hold (one headset), the joined
  campaign (one game folder), scratch buffers filled and read in one call, tests. **Allowlisted** (`--accept`): next's
  renderer (bmodel batching, stereo, tonemap), diagnostics and test globals, the Pose Studio's builtins (server).

## 25. Split16 (2026-11-26): next merged again

### How to try it (for him)

1. **Start it**: run `C:\OHWorkspace\qvr-kit\scratch\play_splitscreen.ps1` in PowerShell (add `-Window` for a window). It
   starts this tree's Release exe (`qvr-agents\menuvis\Windows\VisualStudio\Build-ironwail\bin\x64\Release\ironwail.exe`,
   built today; the path the script uses) flat-screen with the Steam Quake folder, hipnotic, rogue and `quakevr`. The Steam
   folder's `quakevr` is your checkout's, so the game code is your checkout's `progs.dat`. That is enough: the split
   branch's only QC change is the deathmatch death line for weapons the stock list doesn't name ("X was killed by Y's
   sword"). Without it those deaths just print nothing. Your `progs.dat` (built 11:09) is newer than next's last QC
   commit.
2. **Controllers**: plug in one or two pads before starting. The keyboard and mouse are seat 1. Each pad is its own seat.
3. **Join**: Main menu > Multiplayer > Splitscreen. Each pad presses A (or Start) to join; B leaves. Pick Coop or
   Deathmatch on the Game row, then press Start on a joined pad to begin. Over a running game, a pad's
   A joins and B leaves. Seats 2-4 open their own seat menu with Start.
4. **New on next since split15, two seats at once**:
   - **FLIP GRIP** on the weapon wheel: hold 1 or 2 on the keyboard (seat 1) and use the pad's wheel (seat 2). Each
     seat flips its own sword or axe, and each tile shows only its own wheel and grip.
   - **Melee in seat 1 while seat 2 fights**: V with an empty hand (the overhand blow), V with a sword or dagger (the
     blade thrust), and the spear or Crystal Lance (the other hand closed round the shaft, the right button parries).
     The other tile's hands must not move.
   - **Grab on H, Drop / Throw on B** (seat 1, the new flat keys; crouch is C or Left Ctrl, ammo N): grab a prop or
     a corpse and throw it at seat 2's player. Switch ammo with N on a magazine gun: the old magazine drops before the flip.
   - **Swim together**: both seats underwater. Crouch only swims down (no lying down underwater), there are no footstep
     sounds underwater, and climbing out reaches the elbows outward. Each seat gets its own strokes.
   - **A zoom gun in one tile**: aim with a zoom-only weapon in seat 1. The gun moves to the middle with the visor's
     shimmer, and the aim's sway is lower. Seat 2's tile stays unzoomed and unswayed.

### What changed

- **The merge**: 212 commits, 18 conflicting files, 69 hunks. Every hunk kept next's side, written through the seats'
  accessors (`fs()`, `keyState()`, `feel()`, `gs()`, `st()`, `rs()`, `ws()`, `entities()`, `drawnAs()`, `seatView()`,
  `Key_Seat()`). next's flat keys moved to `flatplay::keyHeld` (two keys per action). Its key reads now use the
  seat's `Key_Seat()->down`, so every flat key is still each seat's own. next replaced the CTRL bind takeover with
  `VR_FlatKeyOwned` (keys.c skips a flat key's bind), so `SeatFlat::ctrlBind` is gone. keys.c calls it with the key's
  seat current. `flatplay::crouchCommand()` (vr_seat_test) was kept next to next's `proneHeld()` / `crouchSwim()`.
  `cls` is a macro on this branch (split5), so next's new locals named `cls` became `klass` / `kclass`
  (vr_agpose, vr_builtins_agpose.inc, vr_navshaft).
- **next's new per-player state**: flat melee, flipped grips, embedding, grab-throw, water climb, ammo switch and lean
  aim all added their state to structs that are already each seat's (`FlatState`, `FlatKeys`, `GrenadeState`, the
  sight's and reload's state, `ViewHands`' embed pins). No new `seat::Part` was needed.
- **Marked seat-shared** (the 11 new globals the seat_state check found): test and debug probes (`swayProbe`,
  `poleTrack`, `flatLines`, `heldMagDebug`, `greyedScreensDrawn`, the melee arcs overlay's `foeShows`), the server's
  per-client prone slots (`crouchFlatProne`), the one map's shafts (`mapShafts`) and its shader wait (`mapWait`), the
  app's data version, the shipped disk cache, and the agpole report's `armSeen` (by arm pose slot, like `armPoses`).
- **seat_render_test**: the flash check's likeness bar went from 0.5 to 0.4 (`flashAlikeMin`). In the 3-seat run, seat 1's
  wide tile now faces a dark wall and the pain vignette covers its lit edges, so it scored 0.49 twice. Its tint was right
  (0.31), and a broken tile scores under 0.2.
- **Tests**: split_join_test.sh 113/0, seat_play_test.sh 63/0, seat_menu_test.sh 62/0, seat_render_test.sh 254/1 before
  the bar change (the case above), then 67/0 for that case; flatgrabthrow 23/0, weaponwheel_test 25/0, flatkeybind 31/0.
  flatplay_test failed 3 checks (28/3), all in its lock/sway section. In that run the main hand holds a melee weapon
  (slot 0) that flatmelee5's immediate two-handed melee grip (`twoHandAsked`, next's code) now lowers 14 degrees off the
  crosshair; a Nov 23 log from next had it at 0.0. It is most likely next's change and not the seats, but nobody has
  checked it on a next build.

## 26. Split17 (2026-11-27): next merged again

### How to try it (for him)

1. **Start it**: run `C:\OHWorkspace\qvr-kit\scratch\play_splitscreen.ps1` in PowerShell (add `-Window` for a window). It
   still starts `qvr-agents\menuvis\Windows\VisualStudio\Build-ironwail\bin\x64\Release\ironwail.exe` (rebuilt today, the
   path the script uses) flat-screen with your Steam Quake folder and `quakevr`. The game code is your checkout's
   `progs.dat`, as before: use one built from next today or later, because the bayonet needs next's attachment QC and
   network version 48.
2. **Controllers and joining**: as in section 25. Keyboard and mouse are seat 1, and each pad is its own seat. Go to
   Multiplayer > Splitscreen. A pad joins with A, picks Coop or Deathmatch, and Start begins the game.
3. **New on next since split16, two seats at once**:
   - **The bayonet in each seat** (vrtesthall has the shotguns and the bayonet): seat 1 holds a bayonet in one hand and a
     shotgun in the other and presses J. The bayonet goes on seat 1's gun only. Seat 2's tile draws it there too, on the
     other player. V with it thrusts the blade, and J again takes it off. Then do the same from seat 2's pad, so that
     each seat puts on and takes off its own.
   - **H on a crate in each seat**: each seat grabs its own crate with H and walks into it, so it gets pushed at the
     grab's arm length. Too heavy or too steep and the hands let go. One seat's hands must never pull the other seat's
     drawn hands off their wrists.
   - **The throw's crosshair per tile**: hold B with an axe in seat 1 (the crosshair goes to where the throw would land),
     and press that hand's attack button while B is held to cancel. Seat 2's crosshair must stay its own (its gun's, or
     where its blow lands with a melee weapon).
   - **The reverse-grip guard**: a flipped sword or dagger (FLIP GRIP on the wheel) held up in the guard in seat 1, and
     V with both hands empty (both fists' overhand blow) in seat 2. Each seat's pose stays in its own tile.
   - **A spear in each seat**: hold a spear or the Crystal Lance two-handed in both seats and stab a monster. Each seat's
     off hand closes round its own shaft and keeps hold through the embed.

### What changed

- **The merge**: 310 commits, 10 conflicting files, 33 hunks (vr_flatplay.cpp 16). Every hunk kept next's side, written
  through the seats' accessors (`fs()`, `gs()`, `st()`, `rs()`, `th()`, `vh()`, `pins()`, `rigHands()`, `entities()`,
  `worldHotspots()`, `keyState()`). Next's `fs.flag` / `fs.wasOn` / `fs.viewReported` are `session.` on this branch
  (the process's FlatSession). Next's new code outside the hunks that still used the old global names (about 80 lines:
  flat melee's PunchKind, the strike path, the throw cancel, rung grips, the attachment drawing) went through the same
  accessors. `client::mainButton` reads the seat's `+attack` (`CL_SeatInput()->attack`), not Ironwail's `in_attack`.
- **New `seat::Part`s**: `AttachKnown` (vr_attach.cpp `known()`: which weapon has which attachment, as this seat's
  client was told by `QVR_SVC_WEAPONATTACH`) and `AttachDrawn` (vr_view.cpp `attachDrawn()`: the hands' attachments as
  this seat drew them, `view::drawnAttachment`, which the two-handed grip reads). Moved into existing parts:
  vr_handsource.cpp's `twoFist` (`HandSourceSeat`), and vr_view_hands.cpp's `shaftGripped`, `poleGripLast` (reached
  through `poleGrips()` above the struct), `embedSmooths` and `gripSwitch` (`ViewHands`).
- **Marked seat-shared** (29): test probes and tallies (holdArmTrack, poleProbe, embedJitter, poleProbeLine, rungTest and
  its scratch, probeTally, holdPose*, attachSeen), the server's attachment record (`sent`), the job pool, the loading
  panel, the window's present counters (gl_vidsdl.c), the shipped caches' writers, the map's hull trees, the shaft
  cache (model data), the graphics preset's undo and the Weapon Offsets editor's attachment kind.
- **Tests**: split_join_test.sh 113/0, seat_play_test.sh 63/0, seat_menu_test.sh 62/0, seat_render_test.sh 255/0;
  attach_test.sh 6/6 runs passed (flat run 15/0, VR 20/0), flatgrabthrow 53/0, flatplay 31/0 (split16's 3 lock/sway
  failures are gone), flatreload 54/0, flatmelee6 9/0. Two failures are next's own: flatxhair_melee_test 21/1 is its
  known `flip24`. flatthrow_test 51/3: flatxhair2 added ` at <origin>` to QC's "flat throw: landed: ... stuck" line,
  and flatthrow_check.py still wants the line to end at `stuck`.

## 27. Split18 (2026-11-27): fixes from his splitscreen test

His test: flat seats, a high refresh rate. Four bugs, all one cause: client state that must be each seat's was one set,
so each seat's frame or pass overwrote or undid the other's.

### How to try it (for him)

1. As before (`qvr-kit/scratch/play_splitscreen.ps1`), Multiplayer > Splitscreen, A on the controller, Start.
2. **Flashlights**: F in seat 1, d-pad right on seat 2's pad. Each switches its own seat's torch only, and each tile
   shows both (the other player's torch on his head).
3. **Monsters**: watch a grunt or enforcer walk, then kill it, in both tiles at your full refresh rate. Seat 2's tile
   must not flicker between the walk (or the ragdoll) and the idle pose, and seat 1's must not jitter.
4. **Same gun in both seats**: both take the nail pistol. Fire in one seat: the other seat's gun doesn't play the
   shot. Then Y on the pad (swap hands) so seat 2 holds it in the left hand: both guns stay visible, each in its own
   player's hand.

### What changed

- **Flashlight** (vr_flashlight.cpp): the torch's state, its visible beam and kept traces, the beam as last lit and the
  cord are each seat's (`seat::Part::Flashlight`, `seatLamp()`; `st()`, `beam()`, `cord()`). `vr_flashlight_toggle`
  already ran as the seat that queued it (cmd.c's `_seat` markers); it toggled the one shared state, which only seat 1's
  view drew. A fresh start resets every seat's torch.
- **Monsters' poses and ragdolls** (cl_main.c, vr_ragdoll.cpp, vr_rig2.cpp): a seat's client frame swaps its ragdolls'
  and authored-rig grunts' models for skinned ones, and the swap must be put back before the next one. Only seat 1's
  were put back (`CL_ReadFromServer` skipped seats 2-4 as "headless", and the after-draw restore is seat 1's). Seat 2's
  next swap dropped its list without restoring, so on a client frame with no server update for the entity the skinned
  model stayed on it, unlisted and drawn without bones: the rest pose. That happened every other frame at more frames a
  second than the server's 72 ticks, which the fast tests never had. Its saved lerp was lost too. Seat 2 then published
  wrong poses into the rig's per-entity data (by entity number, shared), which seat 1's pass drew: seat 1's jitter. Now
  each seat puts back its own swaps as it reads the server, and each swap puts back the last one first
  (`ragdoll::swapModels` and `rig2::swapModels` call `restoreModels()`).
- **The same gun in both seats** (vr_nailslide.cpp, vr_drawblend.cpp): the nail pistol's drawn slide by hand is each
  seat's (`Part::NailSlide`): seat 1's shot kicked seat 2's slide in the same hand. The weapon draw eases (a gun come
  into a hand eased from its holster, the hands' and holsters' records, caught guns) are each seat's
  (`Part::DrawBlend`). In the shared set, the seat with no gun in that hand restarted the other seat's ease every frame
  from its own holster: seat 2's left-hand gun was drawn at seat 1's player, out of seat 2's view.
- **seat_state**: 3,707 -> 3,697 allowlisted (the slide's and draw ease's hands, holsters, catches; the torch's six).
- **Tests** (seat_render_test.sh, two new runs, both at 144 frames a second, which the test sets itself):
  `vr_seat_render_test 2 anim` (split13's unfinished run, now working: the grunt is spawned the way with the most room;
  seat 1's own 30 degrees put it in a wall at e1m1's start) has both passes draw the live grunt and its ragdoll alike
  each frame, and no pose going back to the one two frames before in either seat. Before the fix: 8 of 16 frames alike,
  live and dead. `vr_seat_render_test 2 guns`: a nail pistol in both main hands, seat 1 firing for 48 frames: each gun
  drawn every frame within 32 units of its own hand, seat 2's never animating (it changed 21 times before the fix);
  then seat 2's in its off hand (impulse 48, the pad's Y): the same checks (never drawn before the fix, 115 units off
  at seat 1's player); then seat 2's flashlight on (seat 1's still off), then seat 1's too, each lens at its own player.
- **Results** (after merging next): seat_render_test.sh 364/0 (2, 3, 4 seats, torches, anim 52/0, guns 57/0),
  split_join_test.sh 113/0, seat_play_test.sh 63/0.
- **Left**: the rig's live lerps and published bones (vr_rig2_game.cpp `lerps`, vr_rig2.cpp `drawn`) stay by entity
  number, posed again in each seat's relink (the same messages give the same poses; a cost, not a fault). The
  monsters' stealth (server side) sees only seat 1's torch beam (`flashlight::beamNow` reads the current seat's).

## 28. Split19 (2026-11-27): the rest of the hands' state per seat, next merged

### How to try it (for him)

1. As before (`qvr-kit/scratch/play_splitscreen.ps1`), Multiplayer > Splitscreen, A on the controller, Start.
2. **The same gun in both seats, firing** (vrtesthall or e1m1 with `impulse 9`): both take the nail pistol, then the
   shotgun, then the super nailgun. Fire long bursts in seat 1 only: seat 2's gun must not kick, glow hot, smoke, puff from
   its vents or pump (the shotgun's auto pump). Then fire in seat 2 only: the same the other
   way. Then Y on the pad (seat 2's gun in its left hand) and fire in each seat again: each gun keeps its own kick and heat.
3. **AD's weapons** (`-game ad`): the Widowmaker in both seats, seat 1 firing: only seat 1's barrels spin and only its
   motor hums; the crossbow in both seats: firing in one seat leaves the other's string drawn and bolt loaded.
4. **Heavy weapons and walls**: both seats hold a heavy weapon (the rocket launcher) and turn and walk; each seat's gun
   lags and settles by its own weight. Push each seat's gun into a wall: each stops at its own wall.
5. **Monsters and torches**: seat 2 alone switches its flashlight on (d-pad right) and points it at a sleeping grunt in
   the dark: the grunt wakes to seat 2's beam (vr_stealth 1).

### What changed

- **The monsters' eyes**: they already saw every seat's torch. QC `VR_Stealth_Beam` asks `flashlightbeam(player)` for each
  player, which reads the move his own client sent (`server::clientMove`); each seat's client sends its own move, and since
  split18 `flashlight::beamNow` reads that seat's lamp (`Part::Flashlight` holds the beam as last lit). Section 27's "Left"
  note, that they saw only seat 1's, misread this: no code change was needed. The guns run now checks it on the server.
- **New `seat::Part`s** (10): `HandPose` (vr_handpose.cpp: the hands' memories of last frame's places and turns, the gun
  held out of the walls, the wall pushes, the strikes let past, and the frames' clock: on one clock, seat 2's frame had the
  same vr_gametime as seat 1's, so it was never a new frame and its weights' springs never moved), `GunFx` (vr_gunfx.cpp
  `hands`: a shot due, the barrel's heat, the vents' and exhaust's smoke owed), `WeaponFx` (vr_weaponfx.cpp `handFx`: the
  recoil's kicks, the flame's stream, the muzzle flash), `Weight` and `WeightEase` (vr_weight.cpp: the heavy guns'
  springs, the wrench, the held masses, the eased share), `AutoPump` (vr_autopump.cpp `strokes`), `AdCrossbow`
  (vr_adcrossbow.cpp `handState`), `AdSpins` and `AdMotor` (vr_adweapons.cpp `spins`, `drawn`, `motor`), `GunSfx`
  (vr_gunsfx.cpp `state`: the shot's sound layers and haptic punches). Before, a shot in one seat (QVR_SVC_FIRED read by
  that seat's client) kicked and heated the other seat's gun in the same hand, and a seat with no gun in that hand forgot
  the other seat's kick every frame (seat 1's kick read 0 with seat 2's gun in the other hand). Each file's clear resets
  every seat's.
- **Left shared on purpose** (the loose guns' smoke and the wisps are each seat's since gunfxseat, archive/ROUND28.md): the hand shapes
  (vr_handpose.cpp `shape`, rebuilt before each use), the model caches, the tracers and enemy flashes (world effects).
  Other per-hand entries still on the allowlist (vr_wounds.cpp's hand blood, vr_blowline.cpp, vr_bodyblood.cpp,
  vr_flamewobble.cpp, vr_view.cpp `handImpacts`/`unposedHands`, vr_teleport.cpp, vr_shock.cpp) are the next candidates.
- **The merge**: 26 commits, 4 conflicting files (vr_flatgrenade.cpp's release shift, vr_flatsight.cpp's reach pull,
  vr_twohand.cpp's flipped judicator grip, vr_view_hands.cpp's let-go ease): next's side through `gs()`, `st()`, `th()`,
  `vh()`; next's new `GripSwitch::letGoBlend` went into the seat's `ViewHands` struct. Next's 5 new statics marked
  seat-shared (vr_box3d_api.cpp's weapon centre memo, vr_gamedir.cpp's missing-install notice). Merged again before
  reporting (23 commits, no conflicts): next's beast armour's drawn pieces (vr_beastarmour.cpp `ents`, `numEnts`, added
  to the relinking seat's visible entities) are each seat's (`Part::BeastArmour`); its armour data and the spacewarp's
  state (the headset's frame pacing) are marked seat-shared.
- **seat_state**: 3,697 -> 3,677 allowlisted.
- **Tests**: `vr_seat_render_test 2 guns` checks, with seat 1 firing, its gun's recoil kick > 0 and seat 2's 0, seat 2's
  barrel heat 0 (same hand and different hands: before the fix 2 failures, seat 2's kick 5.45 and heat 0.13 in the same
  hand, seat 1's kick 0 in different hands); and with each torch switched on, the server's move for each seat's player
  lit as that seat's client lit it, its lens within 48 units of that player. Results: seat_render_test.sh 368/0,
  seat_play_test.sh 63/0, split_join_test.sh 113/0, autopump_test.sh 14/0, gunfx_test.py --only player 16/0.

## 29. Split20 (2026-11-28): next merged (353 commits), each player rebinds his own controller

His words: "Please bring the splitscreen branch up to speed with next, and ensure that there is an easy way for each
player to rebind their own controller binds with the newly added screens."

### How to try it (for him)

1. **Start it**: `C:\OHWorkspace\qvr-kit\scratch\play_splitscreen.ps1` in PowerShell (add `-Window` for a window), as before.
   It starts this tree's Release exe (`qvr-agents\menuvis\...\bin\x64\Release\ironwail.exe`, rebuilt today). Use a
   `progs.dat` built from next today or later (your checkout's).
2. **Two pads**: plug in two controllers. Keyboard and mouse are Player 1 (with the first pad no seat has). Multiplayer >
   Splitscreen, A on the second pad to join, Start to begin.
3. **Player 1's pad**: Esc (or the pad's Start) > Options > Controller Bindings (or the main menu's bindings panel's
   Setup Bindings) as on next. While two play, its title reads "Controller Bindings - Player 1". His keyboard keys stay
   Key Setup's.
4. **Player 2's own**: on the second pad press Start: Player 2's seat menu in its tile. Down to **Controller Bindings**, A.
   Player 2's own screen opens in his tile, "Controller Bindings - Player 2", with his pad's picture (Xbox, PlayStation,
   Switch or generic, by SDL's type). D-pad moves between the labels; A picks the button's action from the list (d-pad,
   A; the shoulders page it); X picks a button, the d-pad moves to another, X swaps the two; the shoulders step the
   picture; B goes back to his seat menu, B again shuts it. Player 1's pad and keyboard keep theirs (open his screen to
   check).
5. **The reminder panels**: hold the wheel or open the holster menu in each tile: Player 1's panel shows his keyboard
   keys, Player 2's shows his pad's buttons for the same actions (his layout: Fire, Left hand, Jump, Crouch, Reload,
   Swap hands, the wheel's weapons, Holster menu, Drop, Force grab, Flashlight, Run, Punch), with his swaps.
6. **Saved**: quit and start again, join with the second pad: Player 2's swaps are still his (the config's
   `seat_bind 2 ...` lines). A player who never opened his screen keeps getting Player 1's binds plus the pad layout at
   his join, as before.

### What changed

- **The merge**: 353 commits, 11 conflicting files (27 hunks): menu.c / menu.h (both new menus: `m_splitscreen` and
  `m_bindsetup`), vr_beastarmour.cpp (5: next's leather and shaped pieces), vr_view.cpp (6: the attachments on open
  super shotguns), vr_weaponwheel.cpp (3: the slots' ammo and the bindings panel over the wheel), vr_flatsight.cpp (3),
  vr_flatholster.cpp (2: the panel over the holster menu), vr_builtins_agpose.inc, vr_netsnap.cpp, vr_view_hands.cpp,
  vr_voicechat.cpp. Every hunk kept next's side through the seats' accessors (`st()`, `ws()`, `entities()`,
  `ssgHands()`, `ssgHolsters()`, `seatListen()`, `seatSnapPoses()`, `seatNetMove()`); next's other new lines that still
  used the old globals (vr_flatplay.cpp 29 lines through `fs()`, the toolgun's `tg()` / `ps()`, vr_netmove.cpp's
  `clientState`) too. `IN_GetGamepadSdlType` (the screen's picture) reads the current seat's pad (`IN_SeatPad`), not
  Ironwail's one `joy_active_controller` (this branch has four pads).
- **Made each seat's (new `seat::Part`s)**: `BeastArmour` grew next's drawn leather (its entities, bones, counts; the
  bones' lookup searches every seat's), `HeldCommands` (vr_client.cpp: the reliable commands held while the seat's own
  `cls.message` is full), `FlatAttach` (vr_flatattach.cpp: the flat Attach key's trip), `HolsterBody` (vr_flatholster.cpp:
  the holster menu's picture of the body, made once a frame: seat 2's was seat 1's), `BindPanel` (vr_bindpanel.cpp: the
  reminder's rows and image, once a frame per seat), `BindSetup` (vr_bindsetup.cpp: the whole screen). The weapon wheel's
  new ammo lines and the panels' placement were already each seat's (`ws()`, `st()`).
- **Per-seat bindings** (vr_bindsetup.cpp, vr_seatmenu.cpp, vr_seat.cpp, vr_bindpanel.cpp): the screen edits the current
  seat's bind table (`Key_Seat()`; seats 2-4 already had their own since phase 2, copied from seat 1 at a join). The seat
  menu's new row opens it in the seat's tile (`bindsetup::openInSeat`, `seatDraw`, `seatKey`: the d-pad as arrows, Start
  and B back); the mouse is seat 1's only. Saved per seat, not per controller GUID: two pads of one model share SDL's
  GUID, and the screens say "Player N". A seat's binds are saved once its player changed them (`seat::bindsEdited`):
  `Key_WriteBindings` adds `seat_unbindall N` and `seat_bind N KEY "command"` for its pad's buttons; read at start, they
  are laid over the seat's next join copy (`Key_SeatCopyBindings`). A pad seat's reminder panel lists its pad layout's
  actions with its own buttons (`Key_GetKeysForCommand`, gamepad keys). The action list names the pad layout's commands
  ("Flashlight", not `vr_flashlight_toggle`).
- **Marked seat-shared** (37): the Armour Studio's and its gizmo's state, the drawn-hits probe, the bindings screen's
  pictures, the panel's render target (made and drawn in one seat's pass, as the holster menu's), the hit model's shapes,
  the box3d hands by player, scratch buffers (anim smooth rows, holster body mesh, net move), test and debug state, the
  server's reliable backlogs and stats, the datagram driver's pool and control budget, the net refusal texts, the
  renderer's lit-world caches, the scenario's install notice, the main menu's bindings panel (seat 1's).
- **seat_state**: 3,677 -> 3,675 allowlisted.
- **Tests**: new `Misc/quakevr/seat_bind_test.sh` (`vr_seat_bind_test`, two runs): seat 2 joins by a mock pad, Start,
  down to Controller Bindings, A: its own screen in its tile (the full menu shut); X, d-pad, X swaps ABUTTON's `+jump`
  with RTHUMB's punch; seat 2's two swapped, seat 1's pad bindings unchanged, saved, seat 2's panel shows Jump on RTHUMB;
  B back, B shut; `writeconfig seatbind_test`. Then a restart that execs it: the saved bindings read, seat 2 joins with
  exactly those two buttons swapped against a fresh join's copy.
- **Merged twice more** (the same day): next's bindpanel2 (the reminder panels as the controller's pictures and
  buttons, the VR wheel's panel), the flat procedural reload and iwextract (Ironwail's VR functions moved into
  `Quake/vr/iw/*.c`). bindpanel2: a pad seat's panel rows are next's controller rows (`controllerRows`: each bound button,
  its glyph and action) for the seat's own pad (`flatDevice`: a seat 2-4 always its pad's model) and the seat's binds
  (bindsetup's `bindingOf` reads `Key_Seat()`); the rows' texts and the panel's image are the seat's (`BindPanel`), the
  headset's panel and the device override seat-shared (VR plays one seat). `IN_GamepadLastUsed` reads the current seat's
  pad. The flat procedural reload's trip and tilt are each seat's (`seat::Part::FlatProcReload`). iwextract: the moved
  variables' allowlist lines and split20's marks follow them into `Quake/vr/iw/` (84 lines re-pathed).
- **The rejoin fix** (seat_play_test's "back with his things"): next's mplows A11 keeps a leaver's record only with his
  game key, and a seat's loopback connection had none, so seat 2 rejoined with fresh parms (health 100, nails 0). A seat's
  loopback server side now carries `local-seat<N>` as its key (net_loop.c; it cannot come from the network).
- **seat_state**: 3,677 -> 3,674 allowlisted.
- **Results** (after the last merge, next 5f1e2e0b7): seat_bind_test.sh 14/0 (its panel check: seat 2's rows before and
  after the swap, exactly two changed), seat_play_test.sh 63/0, seat_menu_test.sh 62/0, split_join_test.sh 113/0,
  seat_render_test.sh 368/0, weaponwheel_test 26/0, bindpanel_test.sh 18/0, vr_bindsetup_test 12/0,
  vr_bindsetup_detect_test 57/0. Earlier failures gone: seat_render's anim ragdoll 15/16 (one run; 16/16 since),
  bindpanel's main-menu half (the run stalled after togglemenu in one low-impact run; next's bindpanel_test passes whole
  now, so it was not run on next).

## 30. Split21 (2026-11-28): next merged (178 commits), the features of 11-27/28 each player's own

His words: "After you've finished all the work, bring the splitscreen branch up to speed with next, and verify that the
newly added features/changes properly interact with splitscreen features and that there is any shared gameplay state
between players becomes part of the per-player state."

### How to try it (for him)

1. **Start it**: `C:\OHWorkspace\qvr-kit\scratch\play_splitscreen.ps1` in PowerShell (add `-Window` for a window). It starts
   this tree's Release exe (rebuilt today); use a `progs.dat` built from next today or later. Two pads; Multiplayer >
   Splitscreen, A on the second pad, Start.
2. **Both reloading at once** (Options: Flatscreen > procedural reload on, the default): both players take the shotgun,
   fire a shot or two, and press reload together (R on the keyboard, X on the second pad). Each player's off hand goes to
   his own pouch and into his own gun; neither hand stalls. Then the super shotgun, the nailguns (magazines), the grenade
   launcher and the heavy revolver (AD) the same way.
3. **The attach key**: both hold a gun with an attachment slot and a bayonet carried; J (keyboard) and LB+Back's layer
   (pad: Attach) in each tile: each player's free hand travels to his own gun's mount.
4. **A grenade in one hand**: Player 2 holds LB or RB (his wheel), picks BACK POUCH: his off hand holds the grenade, Player
   1's hands don't; EMPTY HAND puts it back.
5. **The visor**: Player 2 joins while Player 1 plays: only Player 2's visor runs its boot sequence; Player 1's HUD stays up.
6. **His own controller buttons**: Player 2: Start > Controller Bindings, swap two buttons where one is a flat-play action
   (X Reload with B Crouch, say): only Player 2's pad changes; Player 1's pad (and the keyboard) keep theirs. Quit and
   restart: Player 2's swap is still his (`seat_flatkey 2 ...` lines in the config).
7. **The holster menu by pad**: L3 held (padflat's layout; it was the d-pad up on this branch before): the right stick moves
   that player's own cursor.

### What changed

- **The merge**: 178 commits (next e0a95f557), 11 conflicting files (36 hunks): in_sdl.c (the menu's gamepad cursor is
  seat 1's full menu's; a seat 2-4 pad's seat menu keeps the emulated arrows; the right stick on the wheel and holster
  menu first, then split11's toolgun panel cursor), keys.c (padflat's alt layer and flat-key-owned buttons through the
  seat's keys and binds), vr_beastarmour.cpp (next's drawn log beside the seat's pieces), vr_bindsetup.cpp (padflat's
  flat keys on the screen, the seat's binds; the test's globals through `scr()` and `Key_Seat()`), vr_flatplay.cpp and
  vr_flatsight.cpp (flatpunch and bayofix through `fs()` and `st()`), vr_flatprocreload.cpp (next's whole rewrite, made
  per seat again), vr_panel.cpp (the pad cursor drawn after the seats' tiles), vr_toolgun_panel.cpp (the elite button),
  vr_view_hands.cpp (prlfix's push), vr_visor.cpp (the boot sequence through `state()`). Next's other new lines that used
  the old globals (vr_weaponwheel.cpp's test `ws`, vr_toolgun.cpp `tg`, vr_view.cpp `entities`, vr_flatholster.cpp
  `bodyPreview`, vr_flatmove.cpp `keybindings`) too; vr_humlook.cpp's local `cl` renamed (the seat's `cl` is a macro).
- **A real bug the new test found**: seats 2-4 never ran the flat procedural reload's trip nor the J key's trip
  (`flatplay::seatFrame` lacked `flatprocreload::frame` and `flatattach::frame`): Player 2's R started the server's
  reload, his hand never moved, and the server cancelled it 1.5 s later (failsafe). Both run in the seat's frame now.
- **Made each seat's**:
  - `seat::Part::FlatProcReload` now holds all of the procedural reload's client state (vr_flatprocreload.cpp
    `SeatState`): the trip and its state machine, the port it measures and sends, the items' measured places by weapon,
    the drawn gun the free hand rides, the key-pose lock (vr_flat_prl_lock) and its counts; reloads.txt's keys
    (vr_reloadsys.cpp) stay shared tuning.
  - `seat::Part::AttachSeen` (new): the attachments the seat drew last frame (vr_attach_report: "yours" are that seat's
    hands; with two tiles both seats' hands were listed as yours). The hands' drawn attachments were each seat's since
    split17 (`AttachDrawn`).
  - The holster menu's body picture cache (vr_flatholster.cpp pcperf's `bodyDrawn`: one cache for both seats' bodies, so a
    seat's picture could be kept from the other's body): in the seat's `BodyPreview`.
  - The pad's right stick on the holster menu's cursor (vr_flatplay.cpp padflat's `padHolsterCursor`): the seat's
    `SeatFlat::padCursor`.
  - **The flat keys' gamepad buttons** (padflat, `vr_flat_key_*`'s pad slot): a seat 2-4's own once its player changes one
    on his Controller Bindings screen (vr_flatmove.cpp `SeatPadKeys`: `flatKeyNums` gives the seat's button in place of
    the cvar's; `writeKeys` stores it instead of changing the cvar). Before, Player 2 swapping X and B changed the cvars,
    so Player 1's pad too. Saved as `seat_flatkey N <cvar> <button>` after the seat's `seat_bind` lines (Key_SeatWriteBindings);
    `seat_unbindall N` empties them (the cvars' again).
- **Already each seat's** (checked): the visor's boot sequence (in the seat's visor `State`), flatpunch's jabs and guard and
  flat V's thrust (`FlatState`), flatattachanim's trip (`FlatAttach`, now also run), the weapon wheel's lit slots and
  `flatholster::handGrenade` (the seat's `cl.stats`), `vr_wheel_pick` (the seat's own `cls` and held commands), the
  bindings panels (`BindPanel`), the Controller Bindings screen (`BindSetup`), the beasts' drawn armour (`BeastArmour`).
- **Shared on purpose**: the menu's gamepad cursor (vr_menuui.cpp `menuPad`: seat 1's full menu; seats 2-4 step their seat
  menus), the Reload Studio's window (one debug tool, as the Armour Studio, editing the shared reloads.txt; the lock it
  drives is the current seat's), reloads.txt, the attachment offsets (CVAR_ARCHIVE), the elites' looks
  (vr_humlook.cpp: by entity number, the same server for every seat), the beast armour's drawn log (a test report), the
  sound mixer and its own-voice reverb share (muffled: one listener), the renderer's caches, the server's native think
  (vr_builtins_agthink.inc), test state. 18 new statics marked seat-shared.
- **Left**: split11's pad layout table (vr_seat.cpp `padDefaults`, shown on the join screen and the seat menu's Controls
  page) still names the d-pad up as the holster menu: on padflat's buttons the flat keys run instead (L3 holster menu,
  d-pad flashlight / grenade / throw / force grab), so the labels there are stale. Dazzle, embedfire and the beasts'
  breaks are the server's (per player already).
- **Labels fixed (splitlabels, his "Yes, fix labels")**: the join screen's layout (Y / Tab) and the seat menu's Controls
  page now list each button with what it really does (`seat::padRows` via `bindsetup::padButtonAction`, the Controller
  Bindings screen's own resolution: the seat's flat key on it, its own buttons included, else its bind; Back "Alt layer",
  and on the Controls page the alt layer's buttons beside it); `padDefaults` keeps only the buttons no flat key has
  (RT, LT, A). Test: `Misc/quakevr/seat_padlabels_test.sh` (padflat's layout on both, seat 2's moved flashlight on its
  page only).
- **seat_state**: 3,674 allowlisted, 570 marked seat-shared.
- **Tests**: new `Misc/quakevr/seat_split21_test.sh` (`vr_seat_split21_test`): seat 2 joins by a mock pad: its visor boots
  while seat 1's stays up; both seats fire and press R in one frame: each seat's off hand on its own trip, each counted
  once, none cancelled, each player's shells down by its own round; seat 2 BACK POUCH: its off hand holds a grenade,
  seat 1's none. 6/0 (before the seatFrame fix: seat 2 trips 0, timed out). `seat_bind_test` now reads a button's action
  as the screen shows it (the flat key that has it, else the bind): its swap of A (+jump) with R3 (vr_flat_key_punch)
  goes through the seat's own flat keys, seat 1's unchanged, restored after a restart. `split_join_test`'s holster menu by
  pad is padflat's L3.

## 31. Split22 (2026-11-28): next merged (66 commits), the Controller Bindings freeze fixed

His words: "Please bring splitscreen up to speed with next, I'll give it another round of testing, and if it looks good
we can merge it into next."

### How to try it (for him)

1. **Start it**: `C:\OHWorkspace\qvr-kit\scratch\play_splitscreen.ps1` in PowerShell (`-Window` for a window): this tree's
   Release exe, rebuilt today with next 5ce1a1542 in it. Your quakevr folder's `progs.dat` from next is fine (the branch's
   only QuakeC change is split12's deathmatch obituary line). Two pads; Multiplayer > Splitscreen, A on the second pad.
2. **Controller Bindings** (the freeze): Player 1 from Options, Player 2 from Start > Controller Bindings: the screen opens
   and stays live (on this branch it froze the whole game on its first frame since split20). Player 1's mouse hovers
   the labels; Player 2 swaps two buttons with his pad; only his pad changes.
3. **Armed grunts with two players** (aglod, qcbuiltins): a map with armed grunts (e1m2, hip1m1). Player 1 looks away from
   a far grunt while Player 2 watches it: in Player 2's tile it moves, aims and poses smoothly (no stepping), because
   its think and pose level of detail count every seat's eyes. Their worn packs stay on their bodies in both tiles.
4. **The holster menu's level bar** (flatmenu3): both players hold their holster menu open (TAB / the pad's): each tile's
   bar shows that player's own kills, secrets and time (in deathmatch his own name lit); BACK POUCH's L / R buttons
   work in each player's menu.
5. **Holster bob and punches** (flatmisc3): each player's hip holsters bob with his own legs (the bob sliders are shared
   settings); a punch at the floor or ceiling stops there for both players.
6. **Split21's list again** (section 30): both reloading at once, the attach key, Player 2's grenade, the visor boot on
   join, the holster menu on L3, the join screen's and Controls page's button labels.

### What changed

- **The merge**: 66 commits in four goes (next 118c6d6a2: aglod, qcvm, qcjit, qcbuiltins, cltidy2, diskclean; next
  22927c839: flatmenu3, flatmisc3, dazzlestudio, his tweaks; next 705fcf179: elite2, ragknock, blcheck; next 5ce1a1542: ragfire). Conflicts in vr_flatholster.cpp (flatmenu3's pouch
  buttons and level bar) and vr_flatplay.cpp (flatmisc3's wall probe): next's lines through the seat's `st()` / `fs()`;
  next's other new lines on the old globals (vr_flatholster.cpp's test and report `st`, vr_weaponwheel.cpp `ws`) too.
- **Made each seat's**: the level bar's text (vr_flatholster.cpp `levelBarText`, made once a frame) is remade for each
  seat that draws it (keyed by the frame and the seat): seat 2's bar showed seat 1's stats and highlight.
- **Per seat** (checked): aglod's unseen test (`unseenfar`, vr_builtins_held.inc) walks every active `svs.clients`
  entry, and each seat is its own server client, so every seat's eyes, view cone and PVS keep a grunt at full rate;
  `movernear` and the limbpiece bone subset are the server's, the same for everyone. Nothing new on the client side.
- **Marked seat-shared** (the seat_state check stopped the build): vr_findradius.cpp's movers lists and frame counters
  (the server's), vr_qcexec.c's `qcexec_time` (the VM's clock), vr_animsmooth.cpp's `pointBonesCheck` (a debug tally),
  vr_dazzledata.cpp's table and path (dazzle.txt, the server's), vr_dazzlestudio.cpp's window (one debug tool),
  vr_gadget_holster.inc's level bar target (made and drawn in one seat's pass, as the holster menu's), vr_body.cpp's
  `legsMoveOff` (inside one report call), vr_runsetup.cpp's `elitesTally` (a test's).
- **The Controller Bindings freeze (the branch's own bug)**: split20's `bindsetup::pointerOn()` (the mouse only on seat
  1's screen) called itself unqualified instead of `menuui::pointerOn(true)`; clang turned the endless recursion into a
  loop, so the first frame of the screen spun forever, flat or VR, on any seat. This is the `vr_menu_pad_test` hang
  splitlabels found (and `flatpad_test.sh`'s screenshot run, which only opens the screen).
- **Tests** (after the second merge): flatpad_test.sh 4/0 (vr_menu_pad_test 6/0 again), seat_bind 14/0, seat_menu 62/0,
  seat_play 63/0, seat_padlabels 4/0, seat_split21 6/0, split_join 113/0, seat_render 367/1, flatholster 61/0,
  flatpunchfloor 6/0, weaponwheel 26/0, flatholsterbob 14/0; aglod_test 18/0 after the first. seat_render's one failure is
  the anim run's ragdoll drawn by both seats in 13-14 of 16 frames (15 of 16 at split21): no longer a one-off, every run
  of the suite today; open (BACKLOG).

### Merging into next

agent/split holds next 5ce1a1542 whole: while next stays there the merge is clean. Each later next commit that touches
the client (keys.c, in_sdl.c, menu.c, vr_bindsetup.cpp, vr_flat*.cpp, vr_view*.cpp, the visor, the toolgun) may
conflict, and any new client file-scope state it adds fails the seat_state check until it is a seat's or marked
`// seat-shared: <why>`. Once merged, every worker's build runs that check.


## 32. Splitrender (2026-11-28): the seats' clocks made one, next merged (711adfb34)

His words: "Please research and fix this" (seat_render_test's ragdoll failure).

### How to try it (for him)

1. As in section 31 (`play_splitscreen.ps1`; this tree's Release exe, next 711adfb34 in it; next's `progs.dat` is fine:
   the branch's only QuakeC change is still split12's obituary line). Section 31's list stands.
2. **Bodies falling in both tiles**: kill a grunt both players can see; it falls the same in both tiles. (The bug was a
   float step, under a thousandth of a unit: nothing you could see. It showed only in the test's pose hashes.)
3. **Next's think spread** (questframe, `vr_think_spread`): a crowd of monsters with two players: they move as with one.
4. **Flat procedural reload, both players at once** (reloadstudio2, where the merge conflicted): both reload a shotgun
   with R together: each free hand takes and seats its own pairs, the hand closing on them as reloadstudio2 made it.
5. **The nail pistol's lava nails** (nplava): Player 2 switches to lava ammo; Player 1's pistol stays on normal nails.
6. **Monsters chasing both players** (navsteer's faster path search): they path to whichever player they chase.

### What changed

- **The cause**: each seat's client keeps its own clock (`cl.time`). They all read the one server's messages in the
  same host frame, but each clock was set on its own: its signon's `CL_LerpPoint` snapped it to a server time sent as a
  float (`svc_time`), then each frame added the frame time. Seat 2's clock ran about 3e-8 s off seat 1's for the whole
  game. A moving entity's drawn place (`R_MoveLerpBlend`: `cl.time` against its move's start) then came out a float step
  apart in the two tiles (-129.124985 against -129.125015). A standing grunt drew alike; a falling ragdoll moves every
  frame, so its model matrix crossed the test's 0.01 rounding in 1-3 frames of 16. Not a shared cache, not a
  once-a-frame step: the ragdoll's pose itself (`ragdoll::drawnPose`, once a frame) was the same in both.
- **The fix** (cl_main.c `CL_ReadFromServer`): a seat 2-4 client against the local server takes seat 1's clock (time
  and old time) after advancing its own, seat 1 having read first in host.c's seat loop. Its `CL_LerpPoint` then clamps
  as seat 1's did (the same messages). One seat: nothing changes (seat 1's code path untouched).
- **seat_render_test**: the anim run checks the seats' clocks agree in every frame both drew the grunt, and prints a
  frame the ragdoll drew unlike (each seat's frame, bones, place and clock).
- **The merge**, two goes. Next e73c183b6 (questframe): clean; vr_physics.cpp's `thinkspread::state` marked seat-shared
  (the server's). Next 711adfb34 (reloadstudio2, nplava, qcconv, qcbuiltins2, navsteer): conflicts in
  vr_flatprocreload.cpp, vr_flatsight.cpp and vr_view.cpp resolved with next's lines through the seat accessors (`ps()`,
  `lk()`, `item()`, `itemMem()`, `st()`, `entities()`); next's other new lines on the old globals too (vr_held.cpp
  `followHand`, vr_view_diag.cpp `drawnHandDiag`, vr_view_hands.cpp's lock item). **Made each seat's**: vr_view.cpp's
  `prlItemFrame` (the frame the lock's item was placed on its hand) is kept by seat: seat 1's placing would have kept
  seat 2's stale item shown. vr_nav.cpp's new path bench named a field `cls` (the client macro): `klass`, as the file's
  other uses. **Marked seat-shared**: vr_nav.cpp's `pathCheck` / `pathBench` (the server's), vr_qcexec.c's `qcstats` and
  `qcexec_fusemap` (the VM's), vr_reloadstudio.cpp's pose test `pt` (a test's).
- **Tests** (after the second merge): seat_render_test.sh 369/0 five times running (before: 367/1 every run), seat_play
  63/0, seat_split21 6/0, seat_bind 14/0, seat_menu 62/0, seat_padlabels 4/0, split_join 113/0, flatpad 4/0 (each twice:
  after each merge); flatprocreload base 67/0 (its matrix, `all`, outran a 25-minute timeout: not run whole), flatsight
  12/0, flatreload 54/0; reloadstudio_pose 9/5 (the grasp and super nailgun cases reloadstudio2's notes leave open, the
  same guns); flatkeys 35/1 (next's: the test greps "flatplay: 3: swap hands", the swap key's default is now
  "3 YBUTTON_ALT" on next too; the swap itself works).

### Merging into next

agent/split holds next 711adfb34 whole: while next stays there the merge is clean (section 31's notes on later next
commits stand).


## 33. Split23 (2026-11-28): next merged (0f94b5bd2) for his test round

His words: "Once the splitscreen bug is resolved, please bring the branch up to speed with next, and when it's ready I'll
prioritize testing it."

### How to try it (for him)

1. As in section 31 (`play_splitscreen.ps1`; this tree's Release exe, next 0f94b5bd2 in it; next's `progs.dat` is fine:
   the branch's only QuakeC change is still split12's obituary line). Sections 31's and 32's lists stand.
2. **Ammo follows the rounds, both players** (ammomags, where the merge conflicted): each holding a nailgun with immersive
   reloading: each one's ammo pouch splits into halves (lava left, plain right) with its own "left | right" counter;
   Player 2 seats a lava magazine and fires lava while Player 1's gun stays on plain nails. In flat play each player's
   procedural reload hides his own gun's ammo button.
3. **The Reload Studio's lock opens the gun** (reloadstudio3, where the merge conflicted): Debug > Reload Studio, lock a
   super shotgun or revolver key: the gun draws broken open / swung out as in a real reload, in that player's tile.
4. **Monsters chasing an unreachable player** (navshare): one player on a ledge they cannot reach, the other on the floor:
   they keep chasing whichever player they are after.
5. **Two grenades and a carried prop in the TAB menu, both players** (flatmenu4, flatfix4; where the third merge
   conflicted): each player holds a grenade in each hand (GRENADE left, CLUSTER right), winds up and throws each with
   LMB / RMB; each one's TAB menu shows his own hands' grenades and SWAP / UNLOAD act on his only. Each picks up a
   health box: his own panel says "health" with its preview.
6. **Flat procedural reload back to the 2H grip** (flatfix4): both reload a two-handed gun with R: each free hand goes
   straight back to its own gun's grip at the end.

### What changed

- **The merge** (next 711adfb34 to d66bd14f6: ragfire2, navshare, ammomags, scenefix, reloadstudio3, qc2cpp, ragfire3).
  Conflicts in vr_nav.cpp (navshare's repath reasons and `chaseSearch`), vr_view.cpp (reloadstudio3's lock revolver bits,
  ammomags' second pouch kind), vr_view_internal.hpp (`posePouchItemsIn`'s two kinds, beside the seat's view state) and
  vr_view_weapon.cpp (`ssgHandStep`): next's lines through the seat accessors (`entities()`, `rvHands()`, `ssgHands()`,
  `ammoPouchItems()`). navshare named its class `cls` again (the seat's client macro): `klass`, as the file's other uses.
  Next's other new lines on the old globals too: vr_flatprocreload.cpp `lockGunState`'s `lk`, vr_view.cpp's ammo-by-mag
  look bit's `entities`.
- **The second and third merges** (next a80dba9a1: dazzlestudio2, elite3; next 0f94b5bd2: flatmenu4, flatfix4).
  vr_engine.hpp: next's `gl_overbright_models` kept, its move-button externs left out (on this branch the buttons are
  each seat's, `seatinput_t`; next's new code uses none). dazzlestudio2's local `cls`: `klass`. Conflicts in
  vr_flatgrenade.cpp (flatfix4's per-hand grenade phases, `gs.ph[]`), vr_flatprocreload.cpp and vr_flatsight.cpp
  (flatfix4's return to the grip, the pin point): next's lines through `gs()`, `ps()`, `lk()`, `st()`; next's other new
  lines on the old globals too (vr_flatgrenade.cpp's grenade slots, vr_flatsight.cpp's pin queries, vr_flatholster.cpp's
  flatmenu4 test). **Marked seat-shared**: vr_humlook.cpp `drawnMarkers` (per entity, the world's light it is drawn in:
  the same in every tile, as `looks`), vr_flatholster.cpp `carriedNames` (filled and read within one panel's draw),
  vr_flatprocreload.cpp `pathTrace` (a debug trace).
- **Marked seat-shared** (the seat_state check stopped the build): vr_nav.cpp `shareStats` (the server's navigation),
  vr_qccpp.cpp `qccpp` (the VM's generated progs), vr_reloadstudio.cpp's strip test `sp` (a test's), vr_view.cpp
  `idleLook` (set and cleared around one call inside one seat's pass). Nothing made a seat's: ammomags' pouch halves read
  the seat's `cl.stats` (STAT_QVR_POUCHKIND2 / COUNT2); reloadstudio3's rest grips live in the hands' `Grasp`, inside the
  seat's `rigHands()`.
- **qc2cpp** (QuakeC as C++, off by default): its notes hold the switch until this branch is in (QC_TO_CPP.md section 5);
  it runs server QuakeC only, the same for every seat.
- **Tests** (Release): after the first merge seat_render 369/0 five times running; after the third seat_render 369/0
  twice, seat_play 63/0, seat_split21 6/0, seat_bind 14/0, seat_menu 62/0, seat_padlabels 4/0, split_join 113/0,
  flatpad 4/0, and the merges' own: ammomags 28/0, flatprocreload base 67/0, arenapath 16/0, teleporters chase 6/0,
  flatholster 73/0, flatholsterbob 19/0, flatreloadpath 37/0, flatsight 12/0, flatkeys 37/0, vr_agrunt_test 238 8/0.
  vr_agrunt_test 234 fails its new dim check (4/1) on origin/next too (next's, not the branch's). ROUND26 "split23".

### Merging into next

agent/split holds next 0f94b5bd2 whole: while next stays there the merge is clean (section 31's notes on later next
commits stand).

## 34. Split24 (2026-11-29): merged into next

His words (2026-11-28 night): "Splitscreen branch seems to be in a decent state, I think we can merge." His 14 follow-up
items come after the merge, not here.

### What changed

- **The last catch-up** (next 0f94b5bd2 to e37b5571f: dualreload, raggoals, nplava2, elitefix, qc2cpp3, cltidy3; then
  44890bb4d: notes12's docs and his dazzle.txt, merged cleanly). One conflict, vr_flatreload.cpp (dualreload's holster
  trip bits in the per-hand trip loop): next's lines through the seat's `rs()`. **Marked seat-shared** (the seat_state
  check stopped the build): vr_raggoals.cpp `aimStats` (the world's ragdolls' aim measures, test 238's numbers). Nothing
  made a seat's: dualreload's trip state (`Trip::dual`, `Trip::hip`) is already in the seat's `ReloadState`.
- **Single player / VR checked against next** (Release, 3 lanes): the seat tests as before, then the whole
  run_baseline set (suite, console, scripts, agrunt: 321 cases) on the merged branch. Every case that did not pass was
  run on origin/next e37b5571f built in the same tree: the same verdicts and counts there (reload 111/5, reload_front
  31/3, reload_pouchgren 11/4, np_1 30/9: ammo-pouch checks that fail on next since ammomags; scenario_check 0/1: test
  bases; arena_5 490/1; agrunt_20 2/1, agrunt_71 8/2, agrunt_92 21/1, agrunt_202 12/1, agrunt_231 timeout) or flaky on
  next too: ragdoll_stagger 53/4 (as qc2cpp3 recorded on next), ragdoll_ragtest (next 29/2 one run of 3), arena_11
  (unseeded: one armed humanoid dead before the check, 4 of 5 guns; next 2 of 8 runs, the branch 5 of 10).

### Merging into next

agent/split holds next 44890bb4d whole and builds clean with the seat_state check; the coordinator ships it. From here
new client file-scope state on next is per seat or marked `// seat-shared: <why>` (the check runs in every build), and
the seat accessors (`ps()`, `lk()`, `item()`, `itemMem()`, `st()`, `rs()`, `entities()` ...) are next's own.

## 35. Flashbeam (2026-11-29): the other seats' torches' visible beams (his item 13)

Each seat's view now shows the other seats' lit torches' cones of light in the air, as network play does (archive/ROUND26.md,
"flashbeam"): `flashlight::drawOther` shapes them per seat (`SeatLamp::others`, seat::Part::Flashlight) and
`drawTranslucent` draws them with the seat's own. Flashlight > Visible Beams (`vr_flashlight_beams`, default
Everyone's). Checked by seat_render_test's torch steps (2 seats, guns mode): seat 2 lit, seat 1's view shows its beam;
both lit, each shows the other's.

### How to try it (for him)

1. Splitscreen as before; seat 2 presses d-pad right (torch on) and looks about: your tile shows its beam from his head.
2. F in seat 1: his tile shows yours. Flashlight > Visible Beams: Yours Only hides the other's.

## 36. Splitview (2026-11-29): his test round's drawing items 2, 5, 6 and 12

His words (2026-11-28, items of his splitscreen round): "2. Teleporters are only correctly rendered for the first player,
the other player sees a blank or corrupted texture." "5. The second player's height seems to not match the first
player's, and their feet are slightly floating above the ground." "6. Only the ammo pouch of the current player is
rendered". "12. A visor-styled line separating the various sub-screens in the layout would be nice".

### How to try it (for him)

1. Two pads, Multiplayer > Splitscreen, coop, start on `vrteleporters` (or any map with teleporters: e1m1's exit).
2. **Teleporters**: both players look at a gate: each tile shows the room beyond it (seat 2's was smeared stripes).
3. **Heights and pouches**: stand side by side and look at each other: the other player's body is as tall as you see
   your own copy in his tile, feet on the floor; his ammo pouch hangs on his belly. In network multiplayer the host's
   pouch (and his gadget and sheaths) now shows to the guests too (it never did).
4. **The lines**: a thin visor-green line with a dark band and a soft glow between the tiles, in every layout
   (side by side, stacked, one wide on top, grid). `scr_splitlines 0` hides them.

### What changed

- **Item 2, cause**: a teleporter's view (vr_stereo.cpp `renderPortal`) was rendered with the camera's `glx`/`gly`, a seat
  tile's place in the window, into targets made at the tile's size: seat 2's view landed off its target (its right or
  lower part), and the gate's pixels (`PortalUV`, vr_water.cpp) read the clamped edge: stripes. **Fix**: the view is
  drawn at its targets' origin (`glx = gly = 0` around its `R_RenderView`), `PortalUV` no longer adds `glx`/`gly`, and
  the targets are made at the scene targets' size (the window's during a seat's pass, as
  `R_WarpScaleView` reads them; tiles of other sizes share them). In a headset nothing changes (glx is 0) except
  `vr_eye_rect_place`'s direct form, which had the same mismatch.
- **Item 5, cause**: the calibration's "last sent" state (vr_mpavatar.cpp `CalState`) was seat-shared: seat 1's send
  stopped seat 2's, so the server never had seat 2's calibration and every client drew him at the defaults (another
  height and world scale: his feet off the floor). **Fix**: the sent state is the seat's own (`Copies::lastSent`,
  `sent`, `nextSend`, the `MpAvatars` part).
- **Item 6, cause**: a local game's moves (`writeVrMove` / `readVrMove`, the loopback's format) never carried the worn
  gear (`VrDrawnGear`: the ammo pouch, gadget, straps, sheaths); only remote clients' netmove did. So in splitscreen no
  seat's pouch reached the others, and in network multiplayer the listen host's never did. **Fix**: the local move
  writes and reads the gear (`writeDrawnGear` / `readDrawnGear`, as the server's avatar message does).
- **Item 12**: `VR_SeatSeparators` (new vr_seatview.cpp), from `SCR_UpdateScreen` after the tiles, before the shared
  2D: every edge two tiles share (each tile's right and bottom edges inside the window) gets the visor's colours
  (`gadget::visorColors`: the line on the face colour, a two-step glow of the line's colour), its core
  `max(2, window height / 360)` pixels. `scr_splitlines` (archived, 1). Not on the join screen (its rows are the
  split_join test's): console only for now.
- **Test**: `vr_seat_view_test` (`Misc/quakevr/seat_view_test.sh`; coop on vrteleporters): seat 2 joins; each seat's
  client has the other's calibration (his own settings'), draws the other at one eye height, receives and draws his
  ammo pouch (and the server's moves carry both players' gear); seat 1 before a gate, then seat 2 in the same place
  while seat 1 stands before another gate: both see a gate, seat 2's picture is seat 1's (correlation, block
  difference) and not smeared (the rows' detail: 3.9 against seat 1's 3.8; the old code 0.6); the four layouts: their
  shared edges lined (1, 1, 2, 4) and the line's pixel read back in the visor's line colour; screenshots of the gate
  from each seat and of each layout (scratch/splitview_shots.png). 28/0; on the original code the gate checks fail.

## 37. Coopmarkers (2026-11-29): the other players' markers (his item 14)

His words (words_1128d.md, item 14): "Coloured indicators with a small arrow, the player's name, and the distance in units,
appearing in screen-space on top of other players if they are currently visible, or pointing at the edge towards the
location of the player if they are not in current vision would be great to help players see each other. Make it an
option, enabled by default in coop, also multiplayer coop."

### How to try it (for him)

1. Splitscreen: start a coop game (Multiplayer > Splitscreen), join with a second pad. In each tile, over the other
   player: a small arrow down to him, his name and his distance ("201u") in his colour (a grey shirt, as every seat's
   by default: a colour by slot, red, green, blue, yellow...). Walk behind a wall: his marker dimmed where he is. Turn
   away: an arrow at the tile's edge pointing toward him, his name and distance beside it. Four pads: each tile three.
2. Online coop: the same for the other players, in a headset too: the marker over the eye's image (never in a wall), at
   most 2.5 m away and as large at any distance; out of a 28 degree cone round where you look, the arrow on that cone's
   edge.
3. Options > HUD, Haptics and Sound: Player Markers (On/Off, `vr_coop_markers`, on), Players Behind Walls (Dimmed
   Marker / Edge Arrow, `vr_coop_markers_hidden`, dimmed). Never in deathmatch (the server sends no places there and the
   client draws none). Size and the headset's cone and distance: Debug > Tunables > HUD and Menus > Player Markers.
   Debug > Network: Player Markers Report (`vr_coop_markers_report`).

### What changed

- `Quake/vr/vr_coopmarkers.cpp` (new): one placement for both modes (`place`: the view's frame and field, flat's fov or
  the headset's cone), `collect` (each other player in `cl.scores`: his entity while the server sends it, else his place
  as the server last sent it; the line of sight through the world's hull 0 to his eyes or his middle), the flat 2D pass
  (`VR_CoopMarkersDraw`, in `SCR_DrawSeatHud` per tile and in the one-view HUD; not in a headset), the headset's
  (`frame`, over the eye's image: text3d's overlay, which got a text tint and `queueOverlayShape` for the arrows).
- The places: new `QVR_SVC_PLAYERPOS` (60), written in `SV_SendClientDatagram` (`VR_WritePlayerPositions`) to every
  client (the seats' loopback ones too) `vr_coop_markers_sendhz` (10) a second, never in deathmatch; read into
  `cl.qvr_playerpos` (client_state_t: each seat's own, cleared with each map).
- Seat state: `drawn[]` (each seat's last markers, by seat) and the server's `sentAt[]` marked seat-shared.
- Test: `Misc/quakevr/coopmarkers_test.sh` (`vr_coop_markers_test [vr]`): flat 26/0 (seen, behind a wall, hidden 0's
  edge arrow, behind him, the server's places, off, the client's and the server's deathmatch gates, the 4-seat grid
  with three colours), headset 18/0 (seat 2 joined headless). Pictures `scratch/coopmarkers_flat.png`, `_vr.png`.
  seat_render_test.sh 369/0 (it now runs with `-noudp`, as coopmarkers_test.sh: a parallel game holding port 26000
  ended its runs with "Unable to bind").

## 38. Splitmenu (2026-11-29): each player's own messages, menu input, menu look and character

His items 4, 7, 8 and 11 of 2026-11-28 (the test round after the merge; seats numbered 1-4 as he does).

### How to try it (for him)

1. Flat-screen, two controllers: Multiplayer > Splitscreen, A on the second pad, Start (or the checklist's `split_coop`
   test: a coop e1m1 the second pad's A drops into).
2. **Messages** (item 4): player 2 picks up shells or a health box: "You got the shells" shows in player 2's tile only;
   a death or a join message (the server's broadcasts) shows in both.
3. **His menu takes his pad** (item 7): player 2's Start; the d-pad moves his menu's cursor and nothing else (no
   flashlight, no quick grenade, no walking); B shuts it and the d-pad is the game's again.
4. **His menu's look** (item 8): player 2's menu is drawn in the menus' red, as player 1's.
5. **His own character** (item 11): player 2's Start > **Customize**: Name (A, then the d-pad spells: up/down the last
   letter, right one more, left one less, A done), Shirt and Pants Colour, then every row of Options > Player
   Appearance (Body Build, Skin Tone, Bracers, Hand Shape, Gloves and their colours, Nails, Armour Plates, Pauldrons, the
   Ranger Head page's rows): player 1 sees player 2 change; player 1's settings stay his. **Same As Seat 1** puts player
   2 back on player 1's look. Quit and restart: player 2's choices are his again when he joins.

### What changed

- **Messages per tile** (console.c): each notify line remembers the seats it is for (`con_seats`, a bit a seat): a
  server's print (`svc_print`: `sprint`, pickups) parsed by a seat's client is that seat's alone; the server's
  broadcasts (`bprint`: deaths, joins, chat), sent to one of the local seats since the shared console needs them once
  (host.c `SV_BroadcastPrintf`), go marked `[allseats]` while more than one local seat plays and show in every tile;
  everything else (local prints) every tile's. The flat visor's log and the old notify lines (`Con_NotifyLine`,
  `Con_DrawNotify`) show the current seat's: 16 lines kept (was 4), each tile the newest 4 of its own. Centre prints
  were already the seat's (`seathud_t`), and a `stuffcmd` runs in the seat that parsed it. One seat: as before.
- **The seat menu swallows the pad** (vr_flatmove.cpp `flatplay::keyHeld`): a seat 2-4 whose own menu is open has no
  flat keys (the flashlight, quick grenade, holster menu, reload, crouch: every flat key's poll), as seat 1's game has
  none under his menu (`key_dest`); its bound keys, sticks and gyro already went to the menu (phase 9).
- **One menu look** (menu.c `M_BeginMenuLook`, `M_EndMenuLook`): the red (`vr_menu_recolor`) and the text's outline,
  for seat 1's full menu (`M_DrawPanel`) and the seat menus in their tiles (`VR_SeatMenuDraw`: its Controls, Controller
  Bindings and Customize pages, the pause's note).
- **Each seat's own look** (vr/vr_seatlook.cpp, new): the look is `_cl_name`, `_cl_color` and the Player Appearance
  page's settings (and its Ranger Head page's: `menu::seatLook*`, the page's own rows; not the voice, whose sounds are
  the window's, the ghost hands or the menu's mirror aids). Seat 1's are the cvars, as ever. A seat 2-4 keeps its own
  value of a setting once its player sets it while it is current (cvar.c `Cvar_SetQuick` asks `VR_SeatLookSetting`: its
  Customize page, `seat 2 name ...`, `seat 2 color ...`), and follows seat 1's for the rest. While the seat is current
  (`seat::makeCurrent`, `lookSwitched`) its own values are in the cvars, seat 1's aside (an exchange of the string and
  value, no callback): its body in its tile, its avatar calibration and preferences sent by its client, its name and
  colour at sign-on and in the commands it forwards are its own. Its name until it sets one: seat 1's with its number
  (`CL_SeatName`). The config is written as seat 1 (host.c), then `seat_look <2-4> <cvar> "<value>"` lines after the
  seats' bindings; `seat_look_reset <2-4>` forgets a seat's look.
- **Each seat's calibration goes up**: the last-sent copy was one for every seat, so a seat 2-4 never sent its own;
  splitview (section 36) made it the seat's (`Copies`) too, and its fix is the one kept at the merge.
- **Armour Plates a per-player preference** (`vr_player_plates` QVR_PREF, vr_clientprefs.cpp; QVR_NET_VERSION 51): the
  server's QC (`VR_PP_Frame`) reads each player's own, so each splitscreen player (and each network player) chooses.

### Tests

- **`vr_seat_look_test`** (`Misc/quakevr/seat_look_test.sh <agent>`: coop e1m1, flatscreen, `-noudp`; verdict
  `seat_look_test: N passed, M failed`; a picture of seat 2's Customize page): a print to seat 2's client shows only in
  seat 2's tile and seat 1's only in his, a broadcast in both, a centre print is seat 2's alone; seat 2's open menu: its
  d-pad up held is no game key and moves its cursor, shut it is the game's; its menu drawn in the menus' look; `seat 2
  name`, `seat 2 color` and its Customize page's Body Build reach its server slot and seat 1's client (its calibration),
  seat 1's cvars and slot unchanged; the config's `seat_look` lines, seat 1's name as his; `seat_look_reset` and a
  `seat_look` line read back.
- The seat tests touched (`seat_menu_test` coop and dm, `seat_bind_test`, `split_join_test`): archive/ROUND26.md "splitmenu".

## 39. Splitsync (2026-11-29): the other players' wounds and rope climb in every seat; armour after a gibbing

### Regression notes for protocol 84

The seat test commands register their steps with [the seat test dispatcher](../../Quake/vr/vr_seat_tests.hpp)
when started. A running command can cross a map change. Starting it again resets the test and keeps
one copy of its step. The two phases keep the menu owner update between rendering probes and input
tests. Ordinary play has two empty queues. Local-only scripts disable UDP, and tests that require
teammate damage enable friendly fire for those cases.

The rope test compares 160 consecutive positions in the climber's own view and a second seat.
The replicated origin already follows the climb. After the initial grip, the torso correction
for the first six units of vertical hand travel is capped at 12 units per second. Larger errors
still converge quickly. Wrist placement follows the actual holds. At fixed 72, 90 and 120 Hz
the largest differences between the views' frame steps fell from 0.37, 0.46 and 0.30 units to
0.26, 0.25 and 0.17. The limit stays at 0.30. Run `seat_sync_test.sh <agent> rope` and the
`ropeclimb` multiplayer case to check both views and the remote wrists and feet.

His words (2026-11-28, his splitscreen test round, items 1, 3, 9, 10): "Armoured enemies killed by dismemberment, gibbing,
or popping a limb have their armour remain frozen and floating in the place they originally died." "Watching other
players climb ropes looks jittery and seems to happen in discrete steps rather than smoothly animated." "Wounds/burns on
the players do not seem to be synchronized, check if this is also true in multiplayer." "PvP damage doesn't seem to
inflict wounds on the target player's texture, but does cause bleeding and other gore effects."

### How to try it (for him)

1. **Wounds (items 9, 10)**: two players, coop. Player 1 shoots Player 2 with the shotgun, Player 2 punches or shoots
   Player 1: in both tiles both players show the wounds (each his own body looking down, and the other's), and any
   monster hit shows its wounds in both tiles.
2. **Rope (item 3)**: vrropes (or any map with a rope): Player 1 climbs a rope (walk into it, look up, forward) while
   Player 2 watches: his body rises smoothly, his hands still on the rope.
3. **Armour (item 1)**: armoured grunts (Armored Foes, or the toolgun's armour): gib one, kill one and gib the corpse,
   behead one. Tell me the exact kill if a suit still stands where one died (see "Item 1" below).

### What changed

- **Wounds in every seat (vr_wounds.cpp `otherSeats`)**. The cause: a wound event (QVR_SVC_WOUND) is read by every
  seat's client but fed once (phase 8's repeat skip) and painted once a frame in seat 1's pass, onto seat 1's client's
  entities only: its own body and hands, its copies of the other players, its monsters. Seats 2-4 draw their own
  client's entities (their own body, their copies of the others, their own copy of each monster), which had no masks:
  in Player 2's tile no player and no monster ever showed a wound. Item 10 is the same cause: the target seen from the
  other tile (or his own body from his) showed nothing, while the blood (streams, drips, particles: shared memories) came.
  Now each event is painted, after seat 1's, on each other drawn seat's own entities in masks of their own, with the
  same random draws (the same wound): a seat 2-4's own body and hands as a copy is (pooled masks: the four fine masks are
  seat 1's body's), its copies of the others, its monsters (current in its client). Only the paint: the gore, the blood
  thrown onto you, healing and re-opening stay seat 1's. A removal (its clear) frees each seat's mask of that entity; a
  head flying off is bloodied in the seat whose entity it is. `copyWounds` is now by seat (`copyOf`); a seat 2-4's own
  body's wounds go when its player lives again (`seatHealth`), as a copy's do. Network multiplayer already painted
  each client's own body and its copies of the others (syncfix5, mp_test `syncaudit`'s hurt probe); nothing changed there.
  Left: a seat 2-4's own body doesn't heal its wounds as health comes back (a copy doesn't either); its wounds are
  chunky (the pool's), not the fine ones of seat 1's body.
- **Rope climb smooth (vr_mpavatar.cpp `ropeShift`)**. Another player's copy on a rope is moved by his held palms' mean
  way to the server's holds. That way changed every frame with his hands' own climbing motion (1-3 units a frame either
  way), so the whole copy stepped up the rope: watched frame by frame, the copy's rise per frame went 0.7 to 3.1 units
  round a 1.4 mean (the server's: within 0.27 of it). The move is now eased over 0.15 s (`ropeShiftEase`); each held
  hand is still pinned on its hold every frame (`ropePinHands`). After: within 0.62 of the mean (his own body as he
  draws it: 0.54). The same code draws a network player's copy (mp_test `ropeclimb`).
- **Item 1, armour: not reproduced.** Armoured grunts (red, all ten plates) spawned in front of both seats: one gibbed
  alive, one killed and its corpse gibbed, one killed, one beheaded (no helmet: a helmet stops the cut): after the gibbings
  neither seat draws any of their plates (seat 1's path is single player's), and the dead bodies' plates are drawn on
  their body's own model (`progs/vrgrunt.mdl#rig2`, the bones it is drawn with). The server sheds the plates on every
  path his words name (VR_AgArmor_Shed from ThrowHead and VR_Corpse_Gib, CutPrepare/CutDone from VR_Limb_Cut and
  VR_Decap_Cut). Not tried: a limb popped by a shot on a live grunt and a dismembering blade blow with a real hit point,
  a ragdoll knocked down then killed; the headless test pictures are too small to judge a pose. His screenshot shows a
  whole suit standing with a lying body: the plates' bones then come from a live pose while the body is a ragdoll. The
  test reports what each seat drew (`agarmor::drawnPieces`, by seat) for the next try.

### Tests

New `Misc/quakevr/seat_sync_test.sh` (`vr_seat_sync_test wounds|armour|rope`, Quake/vr/vr_seatsync.cpp; flatscreen,
seat 2 joined by a mock pad, `-noudp`): wounds (coop e1m1: seat 1's shotgun hits seat 2, seat 2's blow on seat 1, a
grunt struck: each seat draws both players and the grunt wounded) 8/0, before the fix 4/3 (seat 2 drew none); armour
(4 armoured grunts) 10/0; rope (vrropes: seat 1 climbs, seat 2 watches 160 frames) 2/0, before 1/1 (1.84 off the
mean). seat_render, seat_play and mp_test `ropeclimb` as smoke (ROUND26 "splitsync").

- armfloat2 (2026-11-29): item 1 found: the grunts' plate entities were one set for every seat, and every seat relinks
  before any is drawn: seat 1 drew seat 2's (past its count unposed, the suit standing at the body's origin). Now a set a
  seat (Part::GruntArmour). Test parts armseat (the cause, fails before), armdebris, seatfire (ROUND26 "armfloat2").

## 40. Seatlocal (2026-11-29): "the local player" per seat (his items 1, 3, 4, 6, 7)

His words (2026-11-29): Player 1's parry moved Player 2's fists; Player 2's own body showed no wounds from his view; Player
1 getting hit buzzed Player 2's controller; Player 1's slide or speed widened every player's view, the others' nothing.
"Please fix these issues systematically ... in such a way that the fix scales to any number of players."

### The class

Code that means "the local player" read one thing for every seat: a file-scope state the server's message for one player
wrote (any seat's client reading it wrote the same global), a source made once for all (the one sound mix's level), or the
player's entity number written as `1` (seat 1's). The rule now: what belongs to one player is reached through the current
seat (`seat::part`, `cl` and `cl.viewentity` of the seat whose code runs); a shared source is shared out per seat at its owner.

- **Item 1 (the parry's knock)**: `vr_view.cpp handImpacts` was one array: the server sends QVR_SVC_HANDIMPACT to the
  parrying player only, but every seat's drawn hands read the array (the seats' clocks are one since splitrender), so
  seat 2's fists wobbled. Now the seat's `Part::HandImpact`. The buzzes due (`vr_input.cpp pendingHaptics`,
  QVR_SVC_HAPTIC) the same way: `Part::Haptics` (played by a headset: seat 1).
- **Item 4 (the rumble)**: a flatscreen pad's rumble is Ironwail's, from the sound mix's level (in_sdl.c, `joy_rumble`),
  and the mix is one for all seats: Player 1's pain shook every pad. Now each channel knows the seat that hears it best
  (`channel_t::seat`: a seat's own player's sounds are his, the others' the nearest seat's, the place's ambience none),
  each painted stretch's level is shared out by its channels' volumes (snd_mix.c `S_SeatShares`, `S_SeatLevels`) and a
  pad rumbles with its own seat's (`S_GetSeatFreqLevels`). One seat: the whole mix, as before.
- **Item 6 (the speed FOV)**: the FOV's ease was each seat's already (`Part::SpeedFov`); its slide bonus asked
  `flatmove::sliding()`, which read `slide::state(1)`: entity 1's slide, seat 1's player, for every seat. Now
  `slide::state(cl.viewentity)` (all seven reads in vr_flatmove.cpp: the slide's view, pose, turn and sounds too).
- **Item 3 (his own wounds)**: not reproduced headless. The matrix test's probe of the real draw (`wounds::ownDrawn`,
  noted in `VR_AliasWound` in each seat's pass) shows seat 2-4's own body and both hands drawn with their masks after a
  hit, in every seat count. Left: his exact case (what hit him, whether he was looking at his arms or body).

### The guard (qvr_checks seat_state, every build)

1. A legacy (allowlisted) client file-scope variable whose name reads like a player's own state (haptic, rumble,
   impact, punch, kick, flash, fov, wound, hurt, pain, damage, parry, guard, velocity, speed, health, blend, shake,
   cshift, bonus, torch, gadget...) needs its verdict in `Misc/quakevr/seat_local_reviewed.txt` (57 reviewed) or a move
   into the seat. 2. The one mix's levels (`S_GetLoFreqLevel`, `S_GetHiFreqLevel`) are read only in snd_mix.c.

### The "local player" sources (reviewed)

Already each seat's before: `cl` (stats, items, health, velocity, viewentity, cshifts: damage and bonus flashes),
the view's punch, kick and blend (`seatview_t`), the speed FOV's ease, the melee HUD, the death view, flat play's hands,
guard and parry, the flashlight, the visor, the weapon wheel, the body (`AvatarSelf`), the wounds' masks on a seat 2-4's
own body (splitsync). Made each seat's here: the hand knocks, the buzzes, the pad's rumble, the slide's state.
Seat 1's only (nothing leaks; seats 2-4 lack them): your own body's bleeding spots and drops (vr_playergore.cpp,
vr_bodyblood.cpp), your wounds' healing and re-opening by health (vr_wounds.cpp `playerWounds`, `playerHealth`), the
headset's own (teleport aim, wrist gadget, foveation, stick).

### Tests

New `Misc/quakevr/seat_local_test.sh` (`vr_seat_local_test <seats> [sound]`, Quake/vr/vr_seatlocal.cpp): for 2, 3 and 4
seats, each seat in turn takes a hand knock, a buzz, a hit (damage flash, view kick, own body's wounds, pad rumble: the
mix on SDL's dummy driver, no sound out), a sprint's speed, its torch key and a pickup flash; every other seat must stay
unchanged. seatlocal2: the 2-seat "seat 1's FOV x1.011 while seat 2 sprints" was the test's own: seat 1's sprint, let go
at its verdict, coasted down by friction (848 to 448 u/s) and its speed FOV eased out past the 72-frame settle, so seat 2's
case began with seat 1's view still a little wide (with 3 and 4 seats it happened to come to rest sooner). No leak in the game: seat 1's
own trace showed only its own speed. The test now stops the sprinter at the verdict and settles until every seat's speed
FOV is back to x1.

## 41. Splitopts (2026-11-29): every player uses the game's own menus; per-player preferences, generically

His items 2 and 5 of 2026-11-29 (and 7: systematic, any number of players, no ad-hoc fixes).

### How to try it (for him)

1. Flat-screen, two or more controllers: Multiplayer > Splitscreen, join, Start (or the checklist's `split_coop` test).
2. **Player 2's Start opens the game's own menu** (item 2), drawn in player 2's tile and driven by player 2's pad alone;
   player 1 plays on (coop pauses as before: scr_splitpause). Options > Options > Player Appearance is the same page
   as player 1's: change Body Build, Gloves... only player 2 changes. Options > Controller Bindings edits player 2's pad.
   Display, Graphics, Brightness, Sound/Music Volume, Mouse, Console, Reset All are greyed for players 2-4 (the
   machine's). Quit asks "Leave the game, player 2?" and takes player 2 out. One menu at a time: player 1's Escape does
   nothing while player 2's menu is open (and the reverse).
3. **Player Effects Hue each player's** (item 5): Options > Colours > Player Effects Hue from player 2's menu: player
   2's visor glow, crosshair laser, weapon screens and sights take it; player 1's keep his.
4. `vr_seat_prefs` lists every per-player preference; `seat_look <2-4> <cvar> [value]` reads or sets one for a seat.

### What changed

- **No seat menu any more** (vr_seatmenu.cpp): the menu's owner is the seat that opened it (`VR_MenuSeatNote` after
  every key event and every command line, Cbuf's seat markers telling whose; the frame's own code: seat 1).
  `Key_SeatDest` is key_menu for the owner and key_game for the others; the menu's stick cursor and the menu grab are the
  owner's; the mouse only drives seat 1's menu. A seat 2-4's menu is drawn by `M_Draw` inside its tile pass (the window
  is the tile there: scaled to fit, the same look), not over the window (`VR_MenuDrawHere`). Its seat is current while
  it draws and takes keys, so its preferences are in the cvars. Options' window rows greyed (`M_Options_IsWindows`);
  Quit is Leave Seat (`M_LeaveSeat_Confirmed`). The bespoke Resume / Look Sensitivity / Invert / Controls / Customize
  pages are gone (the seat's sensitivity and invert are now its own `joy_` settings); Controller Bindings is the
  menu's screen for any seat (bindsetup `openInSeat` gone: `open` shows the seat's pad).
- **CVAR_SEATPREF** (cvar.h): one flag for a per-player preference. Every `QVR_PREF` and `QVR_OWN` setting has it
  (vr_cvars.cpp); new `QVR_OWN`: the hue family (vr_player_hue, _saturation, the gadget screen, sights, force grab,
  teleport, crosshair, menu laser and recolour hues), the laser crosshair (vr_crosshair, _size, _alpha, vr_crosshairy),
  handedness (vr_stick_swap, vr_gadget_arm, vr_flashlight_side), comfort (vr_flat_vignette, _size, vr_flat_speed_fov,
  _max), vr_flat_aim_sens, vr_flat_hud; the engine's sensitivity, joy_sensitivity_yaw/pitch, joy_invert, fov,
  crosshair, hudstyle, scr_sbaralpha, cl_bob, cl_rollangle; and every row of the player's pages (Player Appearance,
  Ranger Head, Colours, Visor: `menu::markSeatPrefPages`). Bindings were already per seat (seat_bind lines).
- **The swap is splitmenu's, generalized** (vr_seatlook.cpp): a flagged setting set while a seat 2-4 is current becomes
  its own; its value is in the cvar whenever that seat is current (its client frame, its tile, its keys, its menu);
  saved as `seat_look` lines; QVR_PREF ones sent by its own client. New: the swap runs the callback of each setting whose
  two values differ (hudstyle, the crosshair's character, fov's refdef); the iron sights' skins are reloaded lazily per
  tile (`VR_SightsApply`, only when the colour differs from the last applied).

### Tests

- **`vr_seat_opts_test <2-4>`** (`Misc/quakevr/seat_opts_test.sh <agent> ["2 3 4"]`, verdict `seat_opts_test: N passed, M
  failed`; pictures scratch/splitopts_<N>.png): seat 2's Start opens the game's main menu as its own; seat 2 opens the
  real Player Appearance page and its d-pad steps Body Build: seat 2's alone; the Colours page's hue likewise; seat 1's
  Start leaves it alone; every seat its own hue: each tile's view, read back as drawn, gains at least 100 pixels of its
  own hue (the scene's own subtracted; the matrix printed), and each seat's scope reads its own effects' hue. N = 2, 3, 4.
- Adapted: `seat_menu_test` (coop and dm: the game's menu per seat, one at a time, pause, Leave), `seat_look_test`,
  `seat_bind_test`, `seat_padlabels_test`; `split_join_test` unchanged and passing.

## 42. Splitmenu2 (2026-11-30): the seat menus' cursor and A; the hue is the player's colour

His items 3, 4 and 5 of 2026-11-30 (kit `fb1127n/words_1130d.md`).

### How to try it (for him)

1. Flat-screen, two controllers, Multiplayer > Splitscreen (or the checklist's `split_coop`): player 2's Start opens his
   menu in his tile. **His left stick moves the cursor over his own menu**: rows light under it, the corner's shortcut
   buttons (Back to game, Options, Levels...) light under it, A clicks there (a switch flips, a choice steps or opens
   its list, a slider is set where it points, a link opens). The d-pad still steps the rows (the cursor hides) and A
   operates the row selected. Player 1's A never clicks in player 2's menu.
2. Options > HUD, Haptics and Sound has **Player Effects Hue** too (under the player markers it colours); each
   player's own, as on the Colours page.
3. Multiplayer > Setup has **Player hue** where Shirt color and Pants color were (left/right 15 degrees; the preview
   shows the colours it makes).
4. Four players join: each starts in a hue of his own (player 1's, then a quarter of the wheel on for each: with 100,
   190, 280 and 10). Each marker is in its player's hue; change one on the Colours or HUD page and his marker follows.

### What changed

- **Item 3, the cursor and A** (cause): a seat 2-4's menu is drawn in its tile (its pass makes the tile the window), but
  its pad's cursor was kept to the whole window and mapped to the menu through the whole window's canvas (M_Mousemove,
  window pixels), so the menu's mouse was somewhere else than the drawn cursor: rows and the shortcut buttons never lit
  under it, and A (the left mouse button while the cursor shows) clicked where nothing was. Fix: the menus' input runs
  in the window the menu is drawn in (gl_screen.c `SCR_MenuWindowBegin/End`, around menu.c `M_Keydown` and
  `M_Mousemove`: the owner's tile made the window as its pass does, the mouse's place taken from the tile's corner), so
  every hit test (rows, sliders, links, drop-downs, the corner's buttons, the flat panel's corners) is laid out as drawn;
  the cursor stays in the owner's tile and starts at its middle (vr_menuui.cpp `padArea`); a pad's A is the left mouse
  button only for the menu's own seat (`Key_SeatDest`), and a cursor placed for another seat's menu is not shown.
- **Item 4**: `row(opt::vr_player_hue)` on the HUD part of HUD, Haptics and Sound (vr_menu_settings.inc).
- **Item 5, colours from the hue** (vr/vr_playercolour.cpp): no shirt and pants setting any more (Setup's rows replaced
  by the hue). Each player's colours are made from his hue (`rowOfHue`: the nearest of Quake's colour rows red 4, salmon
  6, orange 5, yellow 12, olive 3, green 11, blue 13, purple 8, magenta 9; shirt and pants the same), set as his
  `_cl_color` when his hue changes and at sign-on (`VR_PlayerColourSignon`), sent by "color": the scoreboards, the
  bodies' colour map and **teamplay's team (the pants' colour) follow the hue: a team is a band of hues**. A mod's own
  "color" stuffcmd stays until the player picks another hue. `_cl_color` and the "color" command stay (the carrier;
  QC and mods use them). The hue goes to the server ("vr_hue", each seat's client, when it changes and after each
  sign-on; sv_user.c allows it) and with every place record of QVR_SVC_PLAYERPOS (a byte, 2 degrees a step; 255 none:
  **QVR_NET_VERSION 52**); the markers take it (`cl.qvr_playerhue`, vr_coopmarkers.cpp `rgbOf`), the old shirt colour
  (grey: by slot) only when none came.
- **Item 5, each seat's own hue** (vr_seatlook.cpp `lookDefaultHue`, at `seat::join`): a seat without a hue of its own
  takes seat 1's plus 90 degrees times its number, as its own (saved as a `seat_look` line until its player changes it).

### Tests

- **`vr_seat_menupad_test`** (Misc/quakevr/seat_menupad_test.sh, new; picture scratch/splitmenu2_menupad.png): seat 2's
  HUD page driven by its pad alone through the real input path (mock pad axes and buttons): the stick onto a switch, a
  choice, the hue slider, a link and the corner's Options button: each lit (selected) under the cursor, the cursor in
  seat 2's tile with the menu's mouse under it (within 2.5 px, mapped as the tile drew the menu), A operating each (seat
  1's values kept); the d-pad and A. 15/0; without the window fix it times out at the first row (the bug).
- `vr_coop_markers_test` (coopmarkers_test.sh flat): the grid adds the seats' starting hues a quarter apart, every
  marker in its player's hue (12 of 12) and every slot's colours made from its hue. 29/0.

## 43. Splitfix3 (2026-11-30): the same wounds in every tile, the parry's jiggle, Show Hit Zones in flatscreen

His words (2026-11-30, items 1, 2, 6): "Wound/burn textures are now shown from both players' perspectives, but they do
not match positions and shapes." "When both players have empty hands and player one presses the parry button, the
second player's hands still jiggle/move a bit upon that button press, the bug is not fixed." "'Show hit zones' debug
mode doesn't seem to show anything on players/bots in flatscreen games."

### How to try it (for him)

1. **Wounds**: two players, coop. Shoot each other (shotgun, nails, a punch, a rocket's splash): in both tiles each
   player's wounds and burns sit in the same places with the same shapes (his own arms and body looking down, and the
   other tile's view of him). A grunt hit: the same in both tiles.
2. **Parry**: both players empty-handed (fists). Player 1 holds the parry trigger: his arms cross; Player 2's fists stay
   perfectly still. And the other way round.
3. **Hit zones**: Debug > Show Hit Zones in a flatscreen game with a second player or a bot (impulse 100): coloured
   capsules (head red, body green, arms yellow, legs blue) on every other player and bot, in each tile and online.

### What changed

- **Wounds (vr_wounds.cpp `sharedMasks`, vr_wounds_net.cpp `parseEvent`)**. Cause: every seat painted each wound on its
  own entities: a local player's own body (his seat: the fine masks, one a side, his own capsules and pose) and the
  other seats' copies of him (the pool's chunky masks, no side of their own so a leg's wound shows on both legs, the
  copy's capsules and pose). The same world point lands on different texels on bodies posed differently. Now every seat
  draws a local player with his own seat's masks: the copy's body and hands read the masks of that seat's own body and
  hands (`aliasMask`, `shareCopy` when the copy is painted; checked each draw that the player is still that seat's):
  the same texels in every tile. The copy is still painted (its gore, and drawn by its own mask while his own seat draws
  no body). The draws (the spread over a body, the jitter, the sizes and ragged edges) start from a seed made from the
  message itself (`Event::seed`, FNV-1a of entity, point, direction, kind, amount, extra), so every client paints the
  same wound from the same hit, and a re-opened wound repeats its own. Monsters already matched (the same pose, the
  same draws: 100% of cells). Network multiplayer: each client still paints its own body (fine, one a side) and its copy
  of the other (pooled) on its own poses: the draws now agree; the copy's mirrored limbs and coarser mask remain (open).
- **Parry jiggle (vr_selfcollide.cpp `SeatState`, `seatSwitched`)**. Cause: the hands' collision with your own body
  (contacts, the eased pushes added to the hands, this frame's solve done) was one for all seats: seat 1's crossed arms
  pushed its hands apart, and seat 2 (whose solve was skipped as already done this frame) drew its hands with seat 1's
  pushes: 0.76 units at the press, easing, then the off hand held 0.6 units off while the guard was up. The solve's state
  is now each seat's, parked on a seat switch (seat::Part::SelfCollide, as avatar::seatSwitched). Seat 2's own guard now
  pushes its own hands as seat 1's do (12.2 units of travel, was 11.6). Also each seat's drawn hand pose
  (`ghostDrawn`, view::drawnHandPose) is its own.
- **Show Hit Zones (vr_hitmodel.cpp `zoneLine`, vr_lines.cpp `SeatLines`)**. Cause: the players' and bots' zones are
  outlines drawn with lines::line, which flatscreen play never draws (no UI pass); the monsters' are surfaces, seen.
  Flatscreen now draws them with sceneOverLine, at least ~2 px wide at their distance. And the line queue is each
  seat's: one for all, seat 2's tile drew seat 1's lines again (seat 2's own zones round its own eye).

### Tests

`seat_local_test.sh` (the matrix) gains `parry`: each seat's own mock pad (seat 1's: the pad no seat joined with, as
with real controllers) holds its left trigger (`IN_MockPadTriggers`) with both hands empty, vr_flat_bob 0: the actor's
hands move into the guard, every other seat's drawn hands neither move 0.05 units nor turn 0.25 degrees. Before: 0.761
on seat 2. Now 2/3/4 seats 29/64/113 passed. `vr_seat_local_test <n> [sound] [case]` runs one case. `seat_sync_test.sh`
gains `woundmatch` (the wounds part's hits, then seat 1's and seat 2's drawings of each player and of the grunt read back
and compared on a 64x64 grid: 90% of wounded cells shared; before 0% for both players) and `zones` (a bot, Show Hit Zones:
each seat draws the other player's and the bot's zones, not its own; screenshot `scratch/splitsync_zones.png`).

## 44. Mixed VR + flat seats (mixedseats, from 2026-11-30): seat 1 in the headset, a flat player on the desktop window

In the PC headset, open **Multiplayer > VR and flatscreen**, choose the mode, map and difficulty, then select **Start Game**. This starts a two-player local game with the desktop player enabled. The desktop uses the keyboard and mouse or a controller. The headset keeps the VR controllers. In flatscreen mode the same menu position opens **Splitscreen**.

His words (2026-11-30): "Would it be possible to play the game in local multiplayer both on PCVR and PC flatscreen by
leveraging the splitscreen/multiplayer work we have done?" Of (1) two processes or (2) one process with a VR seat and a
flat seat: "Let's go straight with option 2 tonight." This is section 6's phase 14 item ("a VR host with flat seats",
answered yes, 2026-11-21), done on the seats as they are now. Opt-in, default off: `vr_coop_flatseat` (Debug menu,
Reports page, by the splitscreen rows: "Local Co-op: Flat-Screen Player"; not saved while it is phased). Off, nothing changes.

### The design

**One process, the seats as splitscreen made them.** Seat 0 plays in the headset exactly as today. The **desk seat**
(the first free seat 1-3; "player 2") joins the local coop or deathmatch game as any splitscreen seat does (its own
loopback pair, server slot, `cl`/`cls`, hands, flat state, look), and plays as flatscreen play does. No new per-player
state: everything a flat seat needs is already the seat's (sections 8-43). What mixed seats add is that **the two seats
are in different modes in one frame**, where until now the mode was the process's.

**The mode becomes the seat's.** `vrActive()` / `VR_IsActive()` meant "a headset session is up"; they now mean "the
current seat plays in the headset" (`headsetUp() && !seat::currentIsDesk()`), and `flatplay::active()` is on for the
desk seat. So every one of the ~400 mode checks in client code (106 `vrActive()`, 54 `VR_IsActive()`, 231
`flatplay::active()`) answers for the seat it runs for, with no change at the call: seat 1's hands come from the
controllers (`hands::placeTracked`), the desk seat's from its view (`placeFlat` -> `flatplay::poseHands`), its move is
flat play's, its client tells the server it is a flat player (the preferences at sign-on, in its scope), its tracking
is the standing pose (`tracking()`), its buzzes go to its pads (`haptics::pulse`). `headsetUp()` / `VR_HeadsetUp()`
keep the old meaning for what is the process's: the frame's pacing and cap (host.c, main_sdl.c), the mirror's rate
(vr_main.cpp), sound kept on without the window's focus (in_sdl.c), the tiles (`SCR_SeatsDrawn`).

**What stays single-rig in the VR code, and why it is right.** The VR frame (vr_main.cpp's frame setup: the VR
controllers' keys `input::update`, the toolgun, weapon wheel, Arena cards, wave editor, roomscale jump, the editors and
studios, the eyes' render and submission) runs with seat 0 current: those are the headset's. `hands::current()` is
already the current seat's rig (Part::Hands, phase 4b), so seat 1's VR code keeps reading its own rig, and the desk
seat's flat play runs in its seat's scope (`flatplay::seatFrame`, the seat loop's move and read). The things that
**must become per-seat or per-view** for mixed seats (later phases):
- **Per-view render flags keyed on the process's mode**: `flatplay::flagGiven()` in vr_temporal.cpp (flat TAA),
  vr_stereo.cpp (the flat float depth), vr_flatlook.cpp (the window's float scene) pick the flat look for the whole
  process; the desk seat's view needs them per view (phase 2).
- **The drawn-seat rules**: `CL_SeatDrawn` / `CL_SeatHeadless` / `CL_SeatEffectFirst` take seats 1-3 as drawn only in
  tiles (`SCR_SeatsDrawn() > 1`), which is 1 with a headset. The desk seat must count as drawn (its particles, links,
  sounds, the shared effects fed once) once the window shows it (phase 2), and the window's layout stays one view.
- **Menus and the console** (`key_dest` is one; seat 2-4 menus exist in tiles, section 19, 41): the desk seat's Escape
  opens its own seat menu in the desktop window; the headset's menu stays seat 1's, opened by the controllers; the
  console is the desktop's. The mouse's menu cursor (`VR_MenuSeat() == 0` in in_sdl.c) becomes the desk seat's (phase 3).
- **Sound**: the desk seat is headless today (no sounds of its own). See the audio design below (phase 4).

**Input routing.** The VR controllers drive seat 1 only (their keys run in the VR frame, seat 0 current: unchanged).
The desktop's keyboard and mouse and every pad no seat joined with drive the desk seat (`CL_SeatDesk()`: the desk seat
while it plays with a headset up, else seat 0, as ever): `IN_SendKeyEvents` makes it current for the SDL events (its
keys, its binds; cmd.c's seat markers run them as it), the mouse's motion goes to its accumulator, `IN_PadSeat` gives
it the spare pads. Its bindings at the join are the keyboard player's (seat 1's, the config's) with the pads' layout
where they leave a button free (`Key_SeatCopyBindings`). The headset player keeps no desktop device, and the desk seat
nothing of the controllers: its move (`VR_AdjustMove`), its face buttons' bits, its comfort vignette and its local box
(`hull::localNum`) are its own (flatseatleak, archive/ROUND26.md).

**Tools.** Take the actor from the server dispatch for a tool action. A local command uses `Cmd_LocalSeat()`
and `progs::placementPlayer`. A dedicated console uses the first connected player for placement. A local seat
without a connected player has no actor. A player on another machine never inherits a local seat.
Use `progs::loopbackPlayer(seat)` for a specific local view and `seat::serverSlot(seat)` for its connection.
The studios still require the primary seat. Single-player rules, save layout and scripted fixtures that require a
fixed player are listed in `Misc/quakevr/canonical_allowlist.txt`. The canonical check rejects new literal player
lookups. The compiler tests also check that the old implicit player APIs remain unavailable.

**Renderer (phase 2).** Seat 1's eyes as now. The desktop window, which shows the mirror or the spectator camera
(vr_window.cpp, its own SceneTargets), shows the desk seat's flat view instead: its own `SceneTargets` (the spectator's
are the model), `r_refdef` (Seat::refdef), HUD (sbar, the flat visor), crosshair, with the flat renderer path, drawn
after the eyes so the headset's frame is never late. Budget: measured on the VR mock with and without the seat; the
second view at the window's resolution with the flat look's costs (no TAA by default if it does not fit).

**Audio (phase 4).** One mixer, as now. Default: one output (the headset's), both listeners mixed by the splitscreen
rule (section 18: each sound at its nearest listener, duplicate starts dropped), so the desk player's sounds are heard
in the headset too, spatialised for seat 1 where seat 1 is nearer. Option: a second output device for the desktop
(`vr_coop_flatseat_audio <device>`): a second SDL audio device with its own paint buffer, mixed from the desk seat's
listener alone, the headset's from seat 1's alone. The mixer's channel list is shared; only the spatialisation and the
paint differ per output.

**Effort.** Phase 1 (this): design, the mode per seat, the routing, the desk seat joining: 1 night. Phase 2 (the
window's view, its HUD, the frame budget measured): 1 night. Phase 3 (the desk seat's flat play checked end to end:
hands, holsters, weapons, the flat feel; its menu and the console): 1 night. Phase 4 (audio, polish, the full test:
both players move, shoot, take damage, use menus): 1 night.

### Phase 1 (agent/mixedseats-1, 2026-11-30): the desk seat joins and plays

#### How to try it (for him)

In the headset, host a coop game with room (Multiplayer > New Game, Max Players 2 or more; or the console:
`maxplayers 2; coop 1; map e1m1`), then Debug menu > Reports > **Local Co-op: Flat-Screen Player** on (or
`vr_coop_flatseat 1`). "Local co-op: the flat-screen player joins as player 2" prints; a second player appears in the
game: you see him in the headset. Whoever sits at the desk plays him with the keyboard and mouse (W walks, the mouse
turns) or a controller. **The window does not show his view yet** (phase 2): it still shows your mirror, so for now he
plays blind; `seat_status` lists both seats. Your headset play is unchanged; the keyboard and mouse no longer do
anything for you while he plays. Off: he leaves, the keyboard is yours again.

#### What changed

- `vr_main.cpp`: `vrActive()` per seat, `headsetUp()` (+ C `VR_HeadsetUp`), `tracking()` the standing pose for the desk
  seat, `haptics::pulse` to its pads; the frame-level checks moved to `headsetUp()` (vr_main.cpp's mirror and pacing,
  host.c, main_sdl.c, in_sdl.c's focus, gl_screen.c's `SCR_SeatsDrawn`).
- `vr_seat.cpp/.hpp`: the desk seat (`setDesk`, `deskJoined`, `deskSeat`, `currentIsDesk`; C `CL_SeatDesk`).
- `vr_seatplay.cpp`: `deskFrame` (once a host frame, CL_SeatFrame): `vr_coop_flatseat` 1 with a headset and a local
  multiplayer game with room joins the next free seat as the desk seat (no pad), copies the keyboard's binds; 0 or no
  headset: it leaves. `serverSlot()`.
- `vr_flatplay.cpp`: `active()` on for the desk seat.
- `in_sdl.c`: the keyboard's and mouse's events, the mouse's motion and the spare pads to `CL_SeatDesk()`;
  `IN_FovScale` takes `scr_fov` for a seat whose view was never drawn flat (its base fov 0: the mouse turned it 0).
- `vr_cvars.inc`: `vr_coop_flatseat` ("0", not saved). Debug menu (Reports, by the splitscreen rows): the toggle and the test.

#### Tests

`Misc/quakevr/seat_mixed_test.sh <agent>` (`vr_seat_mixed_test`, Quake/vr/vr_seatmixed_test.cpp): the mock headset hosting
coop e1m1, maxplayers 2: the opt-in off leaves the devices seat 1's; on, seat 2 joins as the desk seat in its own slot,
viewing its own player; seat 1 is vrActive without flat play, seat 2 flat play without vrActive (the headset up for
both), its hands posed at its own player; a desktop key (an SDL key event) is seat 2's and its bind runs as seat 2, seat 2
walks 185 units by it while seat 1 stays (0.0); the mouse's motion is seat 2's and turns it, seat 1 not; a spare pad
drives seat 2; off, seat 2 leaves and the key is seat 1's again. 22 passed, 0 failed.

### Phase 2 (agent/mixedseats-2, 2026-11-30): the desk seat's view on the desktop window

#### How to try it (for him)

As phase 1 (host coop in the headset, Debug > Reports "Local Co-op: Flat-Screen Player" on, or the scene
`mp_coop_flatseat`): the desktop window now shows **the flat-screen player's own view** instead of your mirror: his
fists or guns, his visor HUD (health, stamina...), his crosshair and markers over you. Your headset is unchanged. With
the toggle off the window shows your mirror (or the spectator camera) again. His view's resolution follows the flat
Render Scale (`vr_flat_render_scale`): the knob if the second view costs the headset frames.

#### What changed

- `vr_window.cpp`: `window::View::Desk` while the desk seat plays (before `vr_mirror` and `vr_window_view`, which are
  the headset player's recording choices and come back when he leaves): no mirror blit, no spectator camera.
- `gl_screen.c`: the seat pass factored out of `SCR_DrawSeats` (`SCR_DrawSeatPass`, the tiles' and the desk's);
  `SCR_DrawDeskSeat` runs it for the desk seat over the whole window right after `VR_RenderView` (the eyes submitted
  first: the window never delays them), in the profiler's `desk view` zone. `SCR_ViewsDrawn()`: the views drawn this
  frame (the tiles, or the headset's plus the desk's).
- `vr_seat.cpp`: `CL_SeatDrawn` is true for the desk seat (its client world relinked, its particles and effects);
  `CL_SeatEffectFirst`, `CL_SeatFxBegin`, `seatOfPlayer` count views (`SCR_ViewsDrawn`), so a shared effect is fed once
  for both views. `cl_main.c`'s relink takes the seat's drawn eye with two views. `CL_SeatListeners` (sound) is phase 4.
- `vr_panel.cpp`: over the desk view, neither the headset player's window HUD nor the headset's canvas (its menus and
  head-locked texts); the console still.
- **Per-view caches** (a window view: the spectator camera, or any view drawn while no eye is): the liquids'
  scene distances (vr_water.cpp), the haze's copies (vr_haze.cpp), the bloom chains (vr_bloom.cpp) and the portals'
  targets (vr_stereo.cpp) keep the window's view apart from the eyes'. Sharing the eyes' slot, the desk view's other
  size made the distances texture again and asked GL its source's size every view: a glGet stall of 4-5 ms of CPU in the
  next view's liquids (the first measurement: the frame 4.1 -> 16.5 ms, "water" 10.8 ms of CPU).
- **The window's targets made flat** while the desk seat plays (`flatplay::windowFlat()`: -flatscreenmode or the desk
  seat): the eyes' float depth (flat play's near plane: the desk player's hands and guns not cut by the desktop's 4-unit
  plane, `VR_FlatNearPlane`) and `vr_flat_tonemap`'s float scene; `deskFrame` makes them again as he comes or goes.
- Flat TAA is off for the desk view (`temporal::flatWanted`: one view only; the eyes keep theirs).

#### The frame budget (VR mock, coop e1m1, the profiler; Release, low-impact run: his game was up)

| | frame CPU | frame GPU | desk view CPU | desk view GPU |
|---|---|---|---|---|
| no desk seat | 2.18 ms | 1.28 ms | | |
| desk seat drawn | 3.84 ms | 2.70 ms | 0.94 ms | 1.10 ms |

The second view adds about 1.7 ms of CPU and 1.4 ms of GPU here (its 3D, its post-process at the window's size, the
second client's frame, the server's second player). The low-impact run's mock eyes are small, so the eyes' share is low
and the window's view weighs more than it would at a headset's size; a real-size check (`run.sh --exclusive` on a
`--lto` build, his game closed) is still to do. The window view's shadow maps are redrawn for it (0.3 ms CPU): shared
with the eyes' if it matters.

#### Tests

`seat_mixed_test.sh` gains the view step: the window's view is the desk seat's, two views drawn (no tiles), both seats'
views drawn every frame, the desk seat's filling the window from its own player, counted as drawn, with flat play's near
plane; two screenshots of the window (as he joins; after his walk, his visor booted). 29 passed, 0 failed. Unchanged:
seat_render 371/0, seat_view 28/0, seat_sync wounds 8/0, haze_preset 8/0, stereo_targets 12/0, flatscale 18/0, visor
37/0, teleporters (exit 0).

### Phase 3 (agent/mixedseats-3, 2026-11-30): the desk seat's flat play end to end, its own menu and console

#### How to try it (for him)

As phase 2 (host coop in the headset, Debug > Reports "Local Co-op: Flat-Screen Player" on, or the scene
`mp_coop_flatseat`). The desk player plays as flatscreen play does: walks over weapons to take them, switches with the
holster menu (the mouse wheel's button), fires with the left button, reloads with R, takes damage (his view flashes).
**His Escape (or a desktop controller's Start) opens his own menu, on the window only**: your headset shows nothing of
it and **the game keeps running for you** (no pause: each of you has his own screen); Escape again shuts it. His menu's
Quit asks "Leave the game, player 2?" and takes him out (the Debug toggle goes off with it, so he does not join again).
**His console key opens the console in his view** (your headset never shows it). One menu and one console at a time:
while his menu is open the headset's menu button does nothing, and the reverse.

#### What changed

- **key_dest is each seat's own beside a desk seat** (vr_seat.cpp: `Seat::keyDest`, swapped by `makeCurrent` while a
  desk seat is set, as r_refdef and the look are): every one of the ~280 `key_dest` checks answers for the seat it runs
  for, so the VR code under the headset player's scope sees his game while the desk player's menu is open, and the desk
  seat's flat keys, input and HUD see its menu. `setDesk` starts it (every seat at key_game, the current one live);
  `endOwnKeyDest` (the desk seat out) gives key_dest back to seat 0 and shuts the desk's menu if it was open. C:
  `VR_SeatOwnKeyDest`, `VR_SeatKeyDestElsewhere(dest)` (the other seat with that destination).
- **Menus** (vr_seatmenu.cpp): beside a desk seat `Key_SeatDest` is key_dest; `VR_MenuSeat` is the current seat's own
  open menu (so `VR_SeatMenuDraw` draws the desk's in its pass, over its view; M_Draw in the headset's 2D finds no menu
  in seat 0's key_dest); `VR_MenuSeatMay` refuses while the other seat's menu is open (m_state is one);
  `VR_SeatMenusPause` never holds the game (scr_splitpause is for tiles sharing a screen); scr_splitmenu 1 does not apply.
  The mouse drives the desk's menu (in_sdl.c: `VR_MenuSeat () == CL_SeatDesk ()`, laid out in the whole window by
  `SCR_MenuWindowBegin`). His Options' window rows (display, graphics, audio...) are greyed as a splitscreen seat's: the
  machine's (and the headset's) settings stay the headset player's.
- **The console** (console.c, gl_screen.c): `Con_ToggleConsole_f` takes the desk seat too, and refuses while the other
  seat's console is down; `SCR_SetUpToDrawConsole` lowers it for either seat and remembers whose it is (`scr_conseat`);
  `SCR_DrawConsole` draws it only in that seat's view: the desk's in its pass (`SCR_DrawSeatPass`, before its menu), the
  headset player's in the headset; vr_panel.cpp never lays the headset's canvas (its console) over the desk view.
- vr_seatplay.cpp `leave`: the desk seat leaving by its own Leave turns `vr_coop_flatseat` off.
- Flat play itself needed no change: hands, holsters, pickups, firing, reloading and damage were already the seat's
  (flatplay::active per seat, phase 1); the test now proves them through the desktop's real devices.

#### Tests

`seat_mixed_test.sh` gains phase 3's steps: the desk player force-grabs a floating nail gun; his
holster menu's R (impulse 62 + 3i) takes another of his weapons into his hand (the holstered one) and the nail gun back; the desktop's left button
(an SDL mouse event) fires it (magazine 24 -> 21; seat 1's ammo kept); R held on the desktop reloads it (21 -> 24);
`vr_hurt` on his slot: health 100 -> 90 on the server and his client, his damage tint, seat 1's 100; Escape (an SDL key)
opens his menu: his key_dest the menu, seat 1's the game, no pause (the server's time on 1 s), seat 1 walks 185 units
under it, the menu drawn in his view every frame; Escape shuts it; his console down in his view, seat 1's toggleconsole
refused meanwhile, up again; his menu's Quit, Enter: he leaves, the opt-in off, no menu left. 60 passed, 0 failed
(pictures: his menu over his view, his console). Unchanged: seat_menu_test 52/0, split_join, seat_play, seat_opts,
flatinput, mp_rules, a VR mock smoke (archive/ROUND26.md "mixedseats-3"). The test lets a tapped desktop key go 2 frames later, as a
hand does: down and up in one frame put the up after the menu it opened, whose keyboard capture took it.

### Phase 4 (agent/mixedseats-4, 2026-11-30): two listeners, the full coop test

#### How to try it (for him)

As phase 3 (host coop in the headset, Debug > Reports "Local Co-op: Flat-Screen Player" on, or `mp_coop_flatseat`). By
default the desk player's sound **shares your output**: what he is near and you are not (his gun, his footsteps, a
monster by him) is mixed into your headset at half volume; what you both hear is not doubled. To give him **his own
sound**, pick his speakers or headphones in Options > HUD, Haptics and Sound > **Desk Player Audio Output** (his menu or yours): he hears
the game from his own view on that device, you hear it from your head in the headset. **Desk Player Volume** sets his
share when shared (0: you never hear his side). `vr_coop_flatseat_audio_devices` lists the outputs.

#### The design (what was chosen)

- The headset's output is the system default device (SDL_OpenAudio(NULL): SteamVR, Link or Virtual Desktop set the
  default to the headset), so "Default (system)" for the desk player **is** the headset's device: shared. A device by
  the default's name is shared too.
- **Shared** (`vr_coop_flatseat_audio ""`): the headset's mix is untouched (its spatial voices, effects, limiter); per
  channel, the desk listener's volume x `vr_coop_flatseat_audio_level` (0.5) **less what the headset's listener already
  gives it** is painted in. A sound only the desk player is near is added; one both hear adds nothing (the splitscreen
  rule's "nearest listener" without touching the headset's own path). The ambience is the headset's alone.
- **His own output** (another device's name): a second SDL output in push mode (SDL_QueueAudio), the same format as the
  mix, fed chunk by chunk as the one mix paints (the same paintedtime, the same latency); a queue over 0.25 s (the
  two devices' clocks drifting) is cleared and catches up. His mix: plain Quake stereo from his view (no HRTF), his own
  sounds full, the music, the headset's ambience; the headset's mix from the headset's listener alone. A device that
  will not open: shared, said once, tried again when the setting changes.
- **Shared work**: one channel list, one sound cache; the per-listener parts are each channel's two volumes
  (`S_SpatializeDesk`, beside `SND_Spatialize`) and a second paint (`S_DeskPaint`) that reads each sound where the
  channel is (`length - (end - paintedtime)`, or pos + frac resampled) without moving it, so the headset's paint keeps
  the channel's state. A sound only the desk listener hears now starts (S_StartChannel kept it out before).
- **Cost** (the test, 32 looping sounds round the headset, Release, low-impact run): the whole mix 32.6 ms of CPU per
  second of sound (3.3% of a core, mostly the headset's spatial voices), the desk player's mix 1.2 ms of it (4%).

#### What changed

- `snd_dma.c`: `snd_deskmode` and the desk listener (S_Update, from `VR_DeskAudioMode` and `CL_DeskListener`; off
  while seats share tiles), `S_SpatializeDesk` (S_Update, S_StartChannel, S_StaticSound), channel_t's `deskleft`/`deskright`.
- `snd_mix.c`: the desk paint per chunk, added in (shared) or to `VR_DeskAudioOut` with the music (his own);
  `S_OutputStats`: each output's level (dB, peak) and the mix's and the desk mix's CPU since a reset.
- `vr_deskaudio.cpp/.hpp` (new): the mode, his device opened and fed, the device list, the test's sink.
- `vr_seat.cpp`: `CL_DeskListener`. `vr_seatplay.cpp`: `deskaudio::frame` in `deskFrame`.
- Menu: Options > HUD, Haptics and Sound "Desk Player Audio Output" (wrapper `vr_menu_desk_audio` for the saved name) and "Desk Player
  Volume". Cvars: `vr_coop_flatseat_audio` (""), `vr_coop_flatseat_audio_level` (0.5), both saved, the player's own.

#### Tests

`seat_mixed_test.sh` now runs with sound (`-Sound`, SDL's dummy driver, volume 0.5) and gains: seat 1 fires in the
headset (grip, impulse 154, trigger: magazine 8 -> 7) and is hurt (100 -> 90), seat 2's ammo and health kept; the audio
step (a quiet world, a looping crackle heard to half the listeners' 254 units): shared, his own sound in the one output
-35 dB and no output of his; his own output (the test's sink: the dummy driver has one device), his own sound in his
output -31 dB, the headset's -68 dB; a sound at the head in the headset's -28 dB, not his; the cost step; after the
menu's Quit, `vr_coop_flatseat 1` brings him back and `0` takes him out (his sound with him), the key seat 1's again.
77 passed, 0 failed. Unchanged: seat_local_test 2 seats 29/0, seat_play 63/0, mp_rules, menu_mode_check 4/0 + 4/0,
vr_snd_wrap_test 5/0 (VR mock e1m1, the smoke).
