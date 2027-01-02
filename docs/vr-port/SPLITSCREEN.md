# Local splitscreen: how it is used, its design and rules

How this was built, with dates and measurements, is in [archive/SPLITSCREEN_LOG.md](archive/SPLITSCREEN_LOG.md).
A section or phase that is named here and is not on this page is there.

Phase 0 (agent `split`, 2026-11-20): research and design (sections 1-3, its recommendation kept in 4.1). His
decision and the design he chose (true splitscreen, in process): section 4; the phases: section 6. His request (2026-11-20): splitscreen in
flatscreen mode, up to 4 players (keyboard and mouse plus several controllers), vertical or horizontal split, and the
rest. VR stays as it is: splitscreen is a flat-mode feature (except one flat player on the desktop window beside the
headset: section 44, mixed seats).

## Starting it

In flatscreen play open **Multiplayer > Splitscreen**. The keyboard and mouse are player 1. On each controller press A or
Start to join as player 2, 3 or 4; B leaves. Choose Game, Map, Skill and Layout (Auto, Side by side, Stacked, One wide on
top, Grid: `scr_splitlayout`), then Start Game, or Start on a joined controller. In a running local game a free
controller's A or Start joins it. The code: `vr_splitjoin.cpp`.

## Menus and settings of each player

A player's Start opens the game's own menu in that player's tile, driven by that controller alone; one menu is open at a
time. Rows that belong to the machine (display, graphics, brightness, volume, mouse, console, Reset All) are greyed for
players 2 to 4, and their Quit leaves the seat. `scr_splitpause` says when an open menu holds the game (0 never, 1 co-op,
2 co-op and deathmatch); `scr_splitmenu 1` gives the menu the whole window.

A setting with the flag `CVAR_SEATPREF` (every `QVR_PREF` and `QVR_OWN` setting, and the rows of the player's pages) is
each player's own: `vr_seat_prefs` lists them, `seat_look <2-4> <cvar> [value]` reads or sets one. The config keeps them as
`seat_look` lines, and the controllers' buttons as `seat_bind` lines. The code: `vr_seatmenu.cpp`, `vr_seatlook.cpp`.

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
  console, cvars (until the profiles' phase), the window and the Vulkan device, worker threads and their pools. A shared
  file-scope variable follows the typed storage rules in section 5.
- **The access rule**: code reaches a seat's state through the seat it runs for. Where the call depth is shallow the
  seat is **passed** (`Seat&`, or a seat index in C); where it is not, the seat loop makes the seat **current** and
  the code reads `seat::current()`. Per subsystem:

| Phase | Subsystem | The seat's struct | Reached by | Why |
|---|---|---|---|---|
| 1 | Command buttons, impulse (`cl_input.c`) | `seatinput_t input` (C) | current (`CL_SeatInput()`, `seat::current().input`) | `+forward`... run from `Cmd_ExecuteString` (no context to pass) and the move is built deep in the host frame |
| 2 | Keys, bindings, devices (`keys.c`, `in_sdl.c`, `vr_input.cpp`'s flat keys) | `seatkeys_t keys` (C: `keydown[]`, bindings, the mouse's motion) | **passed** from the SDL event (the device names its seat), then current while its binds run | the event is the shallow end; the binds are commands (as phase 1) |
| 3 | View and HUD (`view.c`, `sbar.c`, `gl_screen.c`'s centre print and crosshair, the visor, hit marks, speed FOV, melee HUD) | `seatview_t view`, `seathud_t hud` (C); the VR files' parts (`seat::part<T>`) | **passed** inside the draws, read once at their entries (`V_SetupView`, `V_RenderView`, `SCR_UpdateScreen`), which take the seat with phase 7's loop; messages and commands: current (section 10) | a draw call per seat: shallow; the rectangle is a parameter anyway |
| 4a | Flat play (`vr_flatplay`'s `FlatState`, `vr_flatholster`, `vr_flatsight`, `vr_flattp`, `vr_visor`, the toolgun's keys) | `SeatFlat` and the files' parts (`seat::part<T>`, section 11) | current | ~1,300 uses deep in the VR frame |
| 4b | Hands (`vr_hands`, `vr_held`, `vr_twohand`, `vr_view_hands`, `vr_motion*`, `vr_throw`, `vr_climb`, `vr_grip*`, `vr_avatar*`) | `Rig` (`vr_hands.cpp`: `seat::part<Rig>(s, seat::Part::Hands)`; `hands::current()` is the seat's rig) | current | the same depth; `hands::current()` already is the one door |
| 5 | Client state and netcode (`cl`, `cls`, `vr_predict`, `vr_netsnap`, `vr_netmove`, `vr_client`) | `clientseat_t` (C, `client.h`: `client_state_t`, `client_static_t`, the entity tables) | current (`cl`/`cls` become the current seat's: one pointer the seat loop sets, the 4,600 uses unchanged in form) | 3,900 `cl.` uses in 288 files: passing is not an option |
| 6 | Loopback grown to 4, the seat loop, own slots (`net_loop.c`, `progs::hostSlot`, `clientprefs::ownSlot`) | the seat's loopback pair and slot | **passed** (seat index) | a handful of call sites |
| 7 | Per-seat render (`r_refdef`, TAA history, portals, env cube, shadow "once a frame", dynamic resolution) | `refdef_t refdef` and the files' parts (`seat::part<T>`) | **passed** with the view (phase 3) | the spectator camera's own scene images are the model |
| 8 | Sound listeners (`snd_dma.c`'s `listener_*`) | the seat's listener | **passed** (the mixer loops the seats) | one mixer, nearest listener (FTE's rule), duplicate starts dropped |
| 9 | Menus, console focus (`key_dest`, the menu stack, the VR settings menus) | `keydest_t keyDest` (a desk seat's own) | current | 322 `key_dest` uses |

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
  seat 2's fists wobbled. Now the seat's `Part::HandImpact`. The buzzes due (`vr_input.cpp pendingHapticsNow`,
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
(vr_window.cpp, its own scene images), shows the desk seat's flat view instead: its own scene images (the spectator's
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

In the headset, host a coop game with room (Multiplayer > Host a Game, Max Players 2 or more; or the console:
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
