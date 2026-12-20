// vr_toolact.hpp -- the toolgun's one sync path (toolsync, 2026-12-03; docs/vr-port/TOOLGUN.md, "Sync: tool actions").
// Every change a tool makes to the game (an entity made, removed, held and moved, let go or frozen, scaled, joined or
// unjoined; a box made, changed or removed; their permanent entries) is an Action: the seat's toolgun builds it from its
// own aim and choices (vr_toolgun.cpp, vr_toolgun_brush.cpp) and submits it; the server serves it for the player who
// sent it (server-authoritative: he must be alive and hold the toolgun); the game's own networking replicates what it
// changed to every client (entities, ropes, ladders, boxes). One path for every seat: the headset's, a splitscreen seat's,
// the desk seat's (vr_coop_flatseat) and a remote client's.
//
//   client (any seat)            toolact::submit(action)
//     local server (a seat here):  served at once for the seat's own player (its result returned: the entity made, the
//                                  box's id), unless vr_toolact_wire 1 sends it over the wire as a remote client does
//     remote client:               "vr_toolact <op> <numbers> <texts>" on the seat's reliable stream (client::forwardCommand)
//   server                       vr_toolact (a client command: host_client's player) -> dispatch -> the op's serve function
//
// A new tool: give it a row in vr_toolgun.cpp's toolOps (the actions it submits; a static_assert counts the rows), a new
// Op here with its serve function in `entries` (vr_toolact.cpp: a static_assert counts them), and change the game only
// inside serve functions: each begins with TOOLACT_SERVES() (it counts a change made outside a dispatch), and qvr_checks
// toolsync fails a toolgun function that changes the game (spawns, removes, links, writes an entity's fields, joins,
// makes boxes, writes permanent entries) with neither TOOLACT_SERVES() nor TOOLACT_HOST_ONLY(why) (the host's own dev,
// test and preview code: its console's test commands, the ghost's probe). vr_toolact_check checks the tables at run time.

#pragma once

#include <glm/vec3.hpp>

struct edict_s;

namespace qvr::toolact
{

enum class Op : int
{
    Spawn,     // the spawn tool's choice made (a ladder, a rope hung or strung, an armed monster with its armour, ...)
    Remove,    // an entity removed (a ladder's rail or rung: the ladder; a permanent one out of the companion file)
    DragStart, // the physgun takes an entity (a prop pinned, a ragdoll on a spring)
    DragMove,  // and moves it (or its ragdoll's spring) this frame
    DragEnd,   // and lets go (thrown with the beam's swing) or freezes it
    Scale,     // the scale tool's new scale on an entity
    Joint,     // two props joined
    Unjoin,    // a prop's joints removed
    BrushCreate, // a box made (the Brush tool)
    BrushChange, // a box changed (moved, resized, turned, painted)
    BrushRemove, // a box removed
    Pick,        // (a query: nothing changed) the entity's spawn choice as the server reads it, replied to the seat
    UnfreezeAll, // (systool) every frozen prop let go, but those a player holds (the panel's Unfreeze Everything)
    LiquidPour,  // inject a finite volume of liquid at `a` (kind: CONTENTS_*, num: cells; num <= 0 clears injected)
    Armed,       // query roster generation (num), optionally a ghost for kind and codes num2, flags
    Count
};

// Spawn's flags.
inline constexpr int spawnSetModel  = 1 << 0; // the choice's model set on it
inline constexpr int spawnArmed     = 1 << 1; // an armed monster (armour, infection, elite from `armour`)
inline constexpr int spawnBeast     = 1 << 2; // a beast with the Monsters page's armour (armour[4], [5])
inline constexpr int spawnPermanent = 1 << 3; // kept in the map's companion file (vr_permanent.cpp)
inline constexpr int spawnWall      = 1 << 4; // a ladder against a wall
inline constexpr int spawnStrung    = 1 << 5; // a two-point rope or pole: strung from `a` to `c`
inline constexpr int spawnPlaced    = 1 << 6; // a rope hung as the tool hangs one (climbrope::toolgunPlaced)
inline constexpr int spawnQuiet     = 1 << 7; // no console line
inline constexpr int spawnSettings  = 1 << 8; // `settings` are the creator's (a ladder's, a rope's): else the server's
inline constexpr int spawnAltAmmo   = 1 << 9; // an armed monster's weapons loaded with their alternative ammo (altammo)
inline constexpr int spawnAsMap     = 1 << 10; // made as a map makes it: a grunt's or knight's armed replacement by the
                                               // settings (vr_agrunt_repl...), not the tool's plain one (a scene's
                                               // `spawn`: toolgun::spawnEntryAt's asMap; honoured from the host only)

inline constexpr int blobSize      = 1536; // a box's text (brushes::toText), newlines as spaces
inline constexpr int settingsCount = 12;   // a ladder's (ladders::toNumbers) or a rope's (climbrope::SpawnSettings)

// One tool action: what the server needs to make the change, nothing of the seat's own state. Its fields are named for
// each op in its comment; unused ones stay zero (the wire drops trailing zeros).
struct Action
{
    Op  op{Op::Count};
    int num{0}; // the entity (Remove, Drag*, Scale, Joint's second, Unjoin); Spawn: the list's entry (-1 picked);
                // BrushChange, BrushRemove, BrushCreate (its wanted id, 0 any): the box's id
    int       num2{0};  // Joint's first prop
    int       kind{0};  // Joint's kind (box3d::ToolJoint); Spawn: the armed kind; DragEnd: 1 freeze
    int       flags{0}; // Spawn's flags
    glm::vec3 a{0.f};   // Spawn: the origin; DragStart: the aim's start; DragMove: the entity's origin; DragEnd: its
                        // velocity; Scale: the scale; Joint: the first prop's point
    glm::vec3 b{0.f};   // Spawn: the angles; DragStart, DragMove: the aim's way; Joint: the second prop's point
    glm::vec3 c{0.f};   // Spawn (strung): the other end; DragMove: the angles; Joint: the second's face normal
    glm::vec3 d{0.f};   // DragMove: the beam's point (a ragdoll's spring target)
    float     value{0.f}, value2{0.f}, weaponFlags{0.f}; // Spawn: the choice's keys' values, a weapon's flags
    float     distance{0.f}; // DragStart: the grab's distance along the aim; DragStart: the world's distance
    float     range{0.f};    // DragStart: where the aim meets the world
    float     armour[6]{};   // Spawn: the armed page's armour, pieces, infection, elite; the beast's armour, pieces
    int       seat{0};       // the seat that submitted it (submit's; a reply goes back to it)
    float     settings[settingsCount]{}; // Spawn (spawnSettings): the creator's spawn panel's ladder or rope settings
    char      classname[64]{}, model[64]{}, key[16]{}, key2[16]{};
    char      blob[blobSize]{}; // BrushCreate, BrushChange: the box (brushes::toText)
};

// A dispatch's result: whether it was served, and what it made (Spawn: the entity; BrushCreate: the box's id).
struct Result
{
    bool  ok{false};
    int   num{0};
    bool  sent{false}; // sent to the server (served later: its result unknown here)
    float value{0.f};  // DragStart on a ragdoll: its spring's target past the beam's point (units along the aim)
};

// The client: the current seat's action. Served at once for the seat's own player on this machine's server (the result
// returned), else sent to the server (the result empty: the game's networking brings the change).
Result submit(const Action& a);
// The host's own (its console's commands, the scenarios, the tests: no seat's toolgun): served at once, for the seat's
// player, trusted (no toolgun needed). Not hosting: nothing.
Result submitHost(const Action& a);
#ifdef QVR_SERVER_TU
// Server-authored operations only. The server supplies both the action and its player.
// Never pass a request from the wire here. It must go through the ordinary validation.
Result submitFor(edict_s* player, const Action& a);
#endif
// Whether the current seat's actions can be served (a game: hosted here, or joined).
[[nodiscard]] bool online();
// Whether this machine runs the game's server (the seat's previews may read its entities).
[[nodiscard]] bool hosting();

// The server's: inside a dispatch, and its player (null outside).
[[nodiscard]] bool     serving();
[[nodiscard]] edict_s* actor();
// (systool) Inside a dispatch: its player plays on this machine (a seat here, served at once or over the loopback; the
// host's own), not a remote client (nor a seat vr_toolact_wire 2 plays as one). The host-only writes ask it.
[[nodiscard]] bool actorIsHost();
// (toolsync3) The server's, inside a serve function: the answer to the seat that sent the action (an op with a reply
// function in vr_toolact.cpp's entries: the Pick's choice). A seat here gets it at once (its own frame, as the dispatch's
// result); a remote one as a "vr_toolact_reply" server command on its client's reliable stream, run as it is parsed.
// The previews that need the server's data (a pick, a prop's flags) ask with a query op and are answered this way.
void reply(const Action& r);
// TOOLACT_SERVES(): the first line of a function that changes the game for a tool: outside a dispatch it is counted
// (vr_toolact_stats' "outside") and said once.
void servesHere(const char* function);
#define TOOLACT_SERVES() ::qvr::toolact::servesHere(__func__)
void onHostError(); // longjmp skips dispatch restoration and HostScope destruction.
// The host's own changes made directly (a console test command spawning with the tool's own functions): a dispatch for
// the seat's player while it lives, so the serve functions it calls count as served (any VM current).
struct HostScope
{
    explicit HostScope(int localSeat);
    ~HostScope();
    HostScope(const HostScope&)            = delete;
    HostScope& operator=(const HostScope&) = delete;
};
// TOOLACT_HOST_ONLY("why"): a function that changes the host's own game directly and is no player's tool action (a
// console test command, the ghost's probe): qvr_checks toolsync takes the reason.
#define TOOLACT_HOST_ONLY(why) static_cast<void>(0)

[[nodiscard]] const char* opName(Op op);
// The counters (vr_toolact_stats, the tests): actions served (by op), refused, sent over the wire, changes outside.
[[nodiscard]] int served(Op op);
[[nodiscard]] int refused();
[[nodiscard]] int sent();
[[nodiscard]] int outside();

// vr_toolact (the server's client command), vr_toolact_wire, vr_toolact_stats, vr_toolact_check.
void registerCommands();
void attachLocalView(void (*forget)(int));

// The serve functions (the server's side of each op; vr_toolgun.cpp, vr_toolgun_brush.cpp), in vr_toolact.cpp's table.
namespace serve
{
Result spawn(const Action& a);
Result remove(const Action& a);
Result dragStart(const Action& a);
Result dragMove(const Action& a);
Result dragEnd(const Action& a);
Result scale(const Action& a);
Result joint(const Action& a);
Result unjoin(const Action& a);
Result brushCreate(const Action& a);
Result brushChange(const Action& a);
Result brushRemove(const Action& a);
Result pick(const Action& a);
Result unfreezeAll(const Action& a);
Result liquidPour(const Action& a);
Result armed(const Action& a);
} // namespace serve

// The replies' handlers (the seat's side of a query op, run with that seat current; vr_toolgun.cpp).
namespace replied
{
void pick(const Action& r);
void dragStart(const Action& r); // (systool) what the server holds: the entity (a ladder's rail: the ladder), its flags
} // namespace replied

} // namespace qvr::toolact
