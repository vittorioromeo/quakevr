// vr_moveguard.hpp -- a remote player's own values bounded (MP_DESIGN P2-6, MP_PLAN 2.2 item 2; REVIEW_MP_2026-11-18
// finding 1). The owner's body is the owner's: his client sends his head, hands, muzzles, loading ports and their
// speeds, his room-scale walk and his fists, and the server writes them into his edict for QC to shoot, swing, grab and
// reload from. Each is held within what a real body does, generously (long two-handed weapons held at arm's length,
// tall players, tracking glitches): a place within an arm's reach and a weapon's length of the move's origin, a hand's
// or a throw's speed a real arm's, the room-scale walk a walking head's over time, a fist's spheres a hand's size. It
// stops the gross abuses (shots from across the map, a speed hack through the room-scale walk, a 500-unit fist), not
// aim assistance or wall-seeing. The server bounds the move at the top of applyVrMove (the funnel of every move); his
// client's prediction bounds the values it replays (predict::inputOf) with the same functions, so an honest player
// never sees a correction from them. Each value held is counted per client (vr_mp_status's "mp_guard:").

#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Use vr_move_limits.hpp for prediction"
#endif
#include "vr_move_limits.hpp"
namespace qvr
{
struct VrMove;
}

namespace qvr::moveguard
{

// The values one move held, by kind.
struct Held
{
    int places{0};
    int speeds{0};
};

// Server: move `m` bounded, its places from `base` (the move's origin; the server's own of him when the move has none),
// for a player at `upm` units a metre.
[[nodiscard]] Held guard(VrMove& m, const glm::vec3& base, float upm, int slot = -1); // (slot: vr_mp_guard_debug's lines)

// Server: client `slot`'s world scale as his avatar calibration says (vr_mpavatar.cpp; scaleFloor until it came).
[[nodiscard]] float slotScale(int slot);

// Server: client `slot`'s room-scale walk `v` (units a second, x and y) over `dt` seconds within his budget (walkMost a
// second, walkBurst at most saved up): what is past it taken off and counted.
void roomscale(int slot, float v[3], double dt, float upm);
// Server: client `slot`'s budget left after his newest move queued (-1: full; QVR_SVC_PREDICT carries it).
[[nodiscard]] float walkLeft(int slot);

// Server: each client's counts (vr_mp_status).
struct Counts
{
    int moves{0};   // moves bounded
    int places{0};  // places held within reach
    int speeds{0};  // speeds held
    int walks{0};   // room-scale moves cut to the budget
    int fists{0};   // fist spheres held (vr_rig)
    int spots{0};   // grab-spot claims refused (out of the hand's reach)
    int rewinds{0}; // lag compensation's rewinds held
};
void                 count(int slot, const Held& h);
void                 countFist(int slot, int n);
void                 countSpot(int slot);
void                 countRewind(int slot);
[[nodiscard]] Counts counts(int slot);
// vr_moveguard_selftest: the bounds on made-up moves ("moveguard: N passed, M failed").
void init();

} // namespace qvr::moveguard
