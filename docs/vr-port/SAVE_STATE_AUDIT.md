# Save and load audit

The test for a saved choice is to make two saves with different choices, load
them in reverse order, then load one in a fresh process. A save immediately
followed by a load can hide state that lives for the lifetime of the process.

## What owns each value

| State | Owner and restore point |
| --- | --- |
| Health, inventory, held weapon instances, holsters, ammo, pickups, lit fuses, dropped items | Game globals and edicts. The game restores these before the client signs on. Entity IDs are meaningful again after the edict table is loaded. |
| Solo level transitions and spent bullet-time meter | Solo player fields carry the lamp and saw hint between levels. A level transition has separate rules for the switch. |
| Lighter hand, lid, strike, flame, draw and stow, loose lighter and lamp | The gear table in `vr_gear_net.hpp`. The client consumes its sections once the player's own hands are available. Flight stores position, rotation, velocities and relative timer values. The lamp section also keeps its switch and mount. |
| Prone, request to stand under a low ceiling, lean, aim toggle, headset crouch, sprint toggle, chainsaw cord hint, gear lights, running bullet time and cooldown | Client sections in `vr_player_controls.hpp`. Apply once after signon before processing fresh input. Flat and headset choices apply in the matching mode. Bullet time reads the meter from the loaded player, and signon consumes no meter time. |
| Frozen props, toolgun joints, damage to doors still standing | Server `qvrworld` lines in the save header. Resolve against live edicts after resetting physics. Rebuild joints from their local frames and rest length when the new bodies exist. A temporary drag pin expires with its beam. |
| Permanent decals, wet marks, grass, moss, webs and tree damage | Existing client world records. Grass also keeps ignition times for burning cells and the advancing fire front. The clock shifts with the loaded world. |
| Dynamic brushes, carving, liquids and broken lamps | Existing server journals restored after model rebinding. Detached door pieces are entities. |

## The shared player snapshot

Single player, local seats and network players use the same encoder and
restore tables in `vr_savefx.cpp`. Each occupied slot has a bounded,
versioned `qvr_player_state` record. The server samples local seats directly
at save time. Remote clients send changed records reliably with a signon
generation. The save captures the latest complete record received by the
server. Changes still in flight at the instant of saving can miss that save.
The connection determines the slot. The server returns each player's
record privately during signon. The original host-only `qvrfx` player
sections still load in older solo saves.

Co-op format 2 matches the saved body and spawn parameters by profile.
The ID derives from the archived client key and, for additional local
players, their local seat number. This identifies a profile for continuity
and provides no authentication. Keep the profile config with the save.
A saved player who has yet to reconnect keeps their slot through subsequent
saves. Incompatible live slot assignments require reconnecting. Format 1
retains its legacy name matching.

## Boundaries

* World marks such as grass burns remain local to the host's world.
  Server records for props and doors travel with the world.
* Physical keys, controller poses, trigger edges and grip gestures come from
  live input. In hold-to-grip mode the loaded weapon can drop after
  `vr_weapon_load_grace` if the grip remains released. The grip preference
  itself is a setting. A held speed key and a double-tap gesture are also
  distinct from the sprint toggle.
* Tool selection, preview offsets, unfinished two-click operations, open
  panels, prediction history and render caches are outside the world
  snapshot. Preview models have a per-seat render queue and pickup placement
  uses geometry alone. Only placement creates a gameplay entity.
* A load rebuilds transient animation and effects. The game owns weapon,
  reload and grenade state. A procedural hand path, climbing contact, melee
  swing, haptic pulse or sound loop may restart or end on load. The save
  does not capture an exact animation frame or a physics solver's history.
* Older saves cannot recover omitted choices. Unknown sections are skipped.
  A saved off value is explicit. Current feature settings still apply, e.g.
  disabling prone or using hold-to-aim. The primary seat's gear light switch is also the
  archived `vr_gear_lights` setting and loading restores its value.

## Adding gameplay state

Keep authoritative state on the server in game fields. For client-owned
player state use `player::State<Persistent, Transient>`. The final type
combines two plain structs so gameplay can access their members directly.
Keep input edges, pointers, live clocks and derived poses in the transient
struct. Only `persistent()` enters the player record.

For example, the headset crouch toggle and eased height live together in
`seated::CrouchState`. The transient struct owns the controller gesture,
last update time and test counters. Adding a supported value to the
persistent struct includes it in both directions in all game modes that
use that section. Zancle's `za::rfl::forEachField` walks the members in
declaration order. `vr_save_fields.hpp` defines their on-disk encodings
and rejects unsupported types such as pointers at compile time.

Moss burns, strand cuts and web cuts use the same visitor. Their encoded
sizes are checked at compile time. The owner still validates counts, shifts
times and restores damage to the map.

For a new control, declare the persistent struct in `vr_player_controls.hpp`.
Its `capture()` copies the whole persistent state and normalizes values such
as elapsed time. Its `apply()` validates the record, assigns the persistent
state and rebuilds any derived values. Register the type, stable section
tag and input mode once in `vr_savefx.cpp`. Equipment uses the same member
visitor inside the gear table's versioned sections. Optional trip and
flight records are present only when the corresponding action is active.

The compiler runs the writer against a byte counter for both input modes.
Each total includes section headers, versions and optional gear data. A
conditional field must visit its longest form for `savefx::MaxBytes`, as
the lighter trip does in `vr_gear_save.hpp`. Both totals must fit
`PlayerSnapshot::capacity`. The runtime bounds check remains in place.

Every player tag must have exactly one registration. The compiler checks
coverage across both tables. `checkedBytes` also checks each reflected
record against a compile-time fingerprint of its ordered field names,
encoding tags, nested records and arrays. The fingerprints never go into
a save or packet. Reordering two floats or changing an integer to a float
fails the build even if the total size stays the same.

Review any mismatch before replacing the expected value with the one
reported by the compiler. A rename alone can trigger this check. Changes
to meaning, enum values or conditions for optional fields still require
manual review. Version the section and keep a reader for
old layouts when needed. The flashlight illustrates this with its current
reflected record and its two earlier encodings.

## Regression coverage

* `Misc/quakevr/mp/mp_test.py` runs `campaign`, `campaign_listen`,
  `split_campaign` and `mixed_campaign` for saves on dedicated and listen
  servers, renamed and absent profiles, and manual and automatic saves
  with local seats and remote guests.
* `Misc/quakevr/save_state_test.sh` exercises both play modes, loose lamp
  recall, a drag versus a freeze and weld, a fire in progress and a door
  taking one rocket on either side of a load.
* `Misc/quakevr/lighter_test.sh` covers the flatscreen lighter in either hand.
* `Misc/quakevr/toolgun_preview_test.sh` compares burnt cells before preview,
  during preview and after placement for a torch and a large flame.
* `vr_savefx_test` checks nested player fields, byte order, transient state,
  malformed booleans and world marks across map changes.
