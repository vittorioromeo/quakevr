// vr_teleport.hpp -- aiming and requesting a teleport: with the off hand (+teleport), or with the turning stick's hand
// (vr_teleport_enabled 2, Smooth + Teleport: vr_input.cpp's turning stick pushed forward).

#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

namespace qvr::teleport
{

void init(); // registers +teleport/-teleport, vr_teleport_both_test

// Once per move: aims while +teleport is held (vr_teleport_enabled 1 or 2) or the turning stick aims (2). Returns true,
// with the destination, when a teleport is released onto a valid spot.
[[nodiscard]] bool update(const hands::State& s, glm::vec3& target);

// vr_teleport_enabled 2 (Smooth + Teleport): the turning stick's push forward aims (vr_input.cpp routeSticks).
[[nodiscard]] bool stickMode();

// The input's (vr_input.cpp, Smooth + Teleport): the turning stick of `hand` held forward (aiming with that hand), or
// let go (back to the middle: the teleport, onto a valid spot); `cancel`: pulled back, no teleport.
void stickAim(int hand, bool held, bool cancel);

// The aim now (vr_mp_status's "mp_teleport:" line): aiming, onto a valid spot, where; teleports sent so far.
struct Status
{
    bool      aiming{false};
    bool      valid{false};
    glm::vec3 impact{0.f};
    int       sent{0};
    bool      snapped{false}; // (valid) the spot aimed at snapped to the nearest one he can stand on (teleport2)
};
[[nodiscard]] Status status();

// teleport2: the aim from `start` towards `end` (the player's origin, the hand's aim at vr_teleport_range), as update
// aims: the player's box swept along it (triggers are not solid to it); Valid where it came down on a floor, Snapped to
// the nearest spot he can stand on (vr_teleport_snap across, vr_teleport_snap_drop down, towards `start` first; swept
// there from the aimed spot), None (red) otherwise. `hit`: the player's origin where the box stopped; `spot`: where he
// lands (`hit` when Valid); `struck`: the aim met something within range. Hosting: the server's world, his own box
// (narrowed, crouched as he is); a remote client: his map, Quake's 32 box (worldtrace::move).
enum class Landing
{
    None,
    Valid,
    Snapped,
};
struct Aim
{
    Landing   landing{Landing::None};
    glm::vec3 hit{0.f};
    glm::vec3 spot{0.f};
    bool      struck{false};
};
[[nodiscard]] Aim resolve(const glm::vec3& start, const glm::vec3& end);
// The player's box, as the server checks a teleport's spot (his edict's mins and maxs hosting; Quake's otherwise).
void playerBox(glm::vec3& lo, glm::vec3& hi);
// vr_teleport_snap_test: `target` sent with the next move as if a teleport were released onto it.
void sendForTest(const glm::vec3& target);
// ... and `aim` drawn (the line from the off hand, the ghost) for `frames` moves as if aimed (its screenshots).
void showForTest(const Aim& aim, int frames);

// vr_teleport_snaptest.cpp: vr_teleport_snap_test's command registered, and its step each move (update).
void snapTestInit();
void snapTestTick(int seat, bool active);

} // namespace qvr::teleport
