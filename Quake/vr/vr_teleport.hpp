// vr_teleport.hpp -- aiming and requesting a teleport: with the off hand (+teleport), or with the turning stick's hand
// (vr_teleport_enabled 2, Smooth + Teleport: vr_input.cpp's turning stick pushed forward).

#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"
#include "vr_teleport_aim.hpp"

namespace qvr
{
class SeatCtx;
}
namespace qvr::teleport
{

void init(); // registers +teleport/-teleport, vr_teleport_both_test

// What a move sends of a teleport let go: the spot; or, for an aim through teleporters or to just before one, the aim's
// end, which the server resolves by itself (protocol::moveTeleportThroughBit).
enum class Send
{
    None,
    Spot,
    Through,
};
// Once per move: aims while +teleport is held (vr_teleport_enabled 1 or 2) or the turning stick aims (2). When it is
// let go onto a valid spot: what to send, in `target`.
[[nodiscard]] Send update(const SeatCtx& ctx, const hands::State& s, glm::vec3& target);

// vr_teleport_enabled 2 (Smooth + Teleport): the turning stick's push forward aims (vr_input.cpp routeSticks).
[[nodiscard]] bool stickMode();

// The input's (vr_input.cpp, Smooth + Teleport): the turning stick of `hand` held forward (aiming with that hand), or
// let go (back to the middle: the teleport, onto a valid spot); `cancel`: pulled back, no teleport.
void stickAim(const SeatCtx& ctx, int hand, bool held, bool cancel);

// The aim now (vr_mp_status's "mp_teleport:" line): aiming, onto a valid spot, where; teleports sent so far.
struct Status
{
    bool      aiming{false};
    bool      valid{false};
    glm::vec3 impact{0.f}; // where he will stand: past a teleporter the spot is in, its exit
    int       sent{0};
    int       through{0}; // teleporters the aim goes through
};
[[nodiscard]] Status status();

// The aim from `start` towards `end` (the player's origin, the hand's aim at vr_teleport_range), as update aims
// (vr_teleport_aim.hpp's resolveIn, through the seamless teleporters it meets). Hosting: the server's world, his own
// box (narrowed, crouched as he is); a remote client: his map and the teleporters his server told him of, Quake's 32
// box (worldtrace::move).
[[nodiscard]] Aim resolve(int seat, const glm::vec3& start, const glm::vec3& end);
// The player's box, as the server checks a teleport's spot (his edict's mins and maxs hosting; Quake's otherwise).
void playerBox(int seat, glm::vec3& lo, glm::vec3& hi);
void snapTestInit();
enum class SnapAction
{
    None,
    Show,
    Send,
    SendThrough
};
[[nodiscard]] SnapAction snapTestTick(const SeatCtx& ctx, bool active, bool tracked, Aim& aim, glm::vec3& target);

} // namespace qvr::teleport
