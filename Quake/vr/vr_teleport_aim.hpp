// vr_teleport_aim.hpp -- where a teleport's aim lands (throughgate, ROUND29): one resolve for the
// client's aim (vr_teleport.cpp) and the server's check of an aim that went through teleporters (vr_portals_gates.cpp).
// Pure queries: the traces, the gates and the plain teleporters come from the caller.
#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include "vr_trace_common.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/Optional.hpp"

struct edict_s;
typedef struct sizebuf_s sizebuf_t;

namespace qvr::portals::detail
{
struct GateSet;
struct Side;
} // namespace qvr::portals::detail

namespace qvr::teleport
{

// teleport2: the player's box swept along the aim (triggers are not solid to it); Valid where it came down on a floor,
// Snapped to the nearest spot he can stand on (vr_teleport_snap across, vr_teleport_snap_drop down, towards the aim's
// start first; swept there from the aimed spot), None (red) otherwise.
enum class Landing
{
    None,
    Valid,
    Snapped,
};

// Through a seamless teleporter: the player's origin on its plane and carried through it, the aim's line there.
struct Passage
{
    int       side = -1; // in the gates' sides
    glm::vec3 in{0.f}, out{0.f};
    glm::vec3 lineIn{0.f}, lineOut{0.f};
    glm::mat3 turn{1.f};
};
inline constexpr int maxPassages = 4; // teleporters in a row an aim goes through (the views within views' most)

struct Aim
{
    Landing   landing{Landing::None};
    glm::vec3 hit{0.f};                // the player's origin where the box stopped
    glm::vec3 spot{0.f};               // where he lands (`hit` when Valid)
    bool      struck{false};           // the aim met something within range
    glm::vec3 mins{}, maxs{};          // box used to resolve this aim and draw its ghost
    Passage   passages[maxPassages]{}; // the teleporters gone through on the way, `spot` in the last one's far room
    int       through{0};
    bool      atGate{false}; // `spot` is before a seamless teleporter's opening (or in it), not gone through
    // `spot` is in a teleporter that isn't seamless: Quake's teleport takes him on from there to `arrive`, facing `arriveYaw`.
    bool      taken{false};
    glm::vec3 arrive{0.f};
    float     arriveYaw{0.f};
};

// An active trigger_teleport no gate carries the player through: its box, and where Quake's teleport puts him.
struct PlainTeleporter
{
    bool      operator==(const PlainTeleporter&) const = default;
    glm::vec3 mins{0.f}, maxs{0.f};
    glm::vec3 dest{0.f};
    float     yaw{0.f};
};

struct AimWorld
{
    // A box (a point: none) swept from start to end past the player: nothing without a map.
    za::FunctionRef<
        za::Optional<trace_t>(const glm::vec3& start, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& end, int type)>
                                                        move;
    const portals::detail::GateSet*                     gates; // null: none is walked through
    za::FunctionRef<bool(const portals::detail::Side&)> open;  // its trigger takes a player now
    const za::Vector<PlainTeleporter>&                  plain;
};

// The aim from `start` (the player's origin) to `end` (the hand's aim at the range), his box `mins`, `maxs`. Where its
// line goes into a seamless teleporter's opening from the front, and his box fits the opening and gets to it, it goes
// on at the exit, turned with it, for the rest of its length; the landing is looked for in the last room.
[[nodiscard]] Aim resolveIn(const AimWorld&  world,
                            const glm::vec3& mins,
                            const glm::vec3& maxs,
                            const glm::vec3& start,
                            const glm::vec3& end);

#ifdef QVR_SERVER_TU
// The server's own resolve of a player's aim, from where it has him: nothing the client says but the aim's end.
[[nodiscard]] Aim serverResolve(edict_s* ent, const glm::vec3& end);
// Takes him through the aim's teleporters, one after another as walking through each would (what their triggers do, the
// view's and the hands' turn): false where something on the way moved him elsewhere (he stays there).
[[nodiscard]] bool serverPassages(edict_s* ent, const Aim& aim);
// A joining client told that this server follows an aim through teleporters (moveTeleportThroughBit): a comment line of
// stuffed text, which an older client drops without a word. A client not told so aims as before there were such aims.
void serverWriteAll(sizebuf_t* msg);
#endif

} // namespace qvr::teleport
