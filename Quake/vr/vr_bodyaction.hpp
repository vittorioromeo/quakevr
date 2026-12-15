// vr_bodyaction.hpp -- flatanimsync (his words 2026-12-01: "Kick, leg sweep, and stomp do not seem to be synchronized in
// splitscreen, they are not seen from the other player ... animation/interaction paths should be consistent in
// singleplayer, splitscreen, and multiplayer"). The body actions that move a player's legs and trunk -- the front kick
// (with its stomp and its jumping kick: vr_flatkick.cpp), the crouched leg sweep (vr_flatlegsweep.cpp), the wall jump's
// foot (vr_walljump.cpp) -- as ONE per-player state: each seat's own taken from its seat's actions (local()), sent up in
// the move's body pose (VrBodyPose::action) and passed on in every avatar (QVR_SVC_AVATAR, QVR_NET_VERSION 54), and every
// body posed from it by the same code: your own from your seat's, another player's (a splitscreen seat's copy, a remote
// client's) from his avatar's (avatar::poseOther sets posingOther() while it poses him). The rule (CODE_STYLE.md, "Body
// actions are per player"; qvr_checks pose_sync): the poser never gates a body action on whose body it is.

#pragma once

#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"

struct sizebuf_s;

namespace qvr::bodyaction
{

enum Kind : za::U8
{
    None     = 0,
    Kick     = 1, // flatkick: the front kick (flagStomp: its stomp; flagJump: a jumping kick)
    Sweep    = 2, // flatlegsweep: the crouched leg sweep
    WallKick = 3, // walljump: the foot out to the wall
    KindCount
};
inline constexpr za::U8 flagRight = 1;  // the right leg (else the left)
inline constexpr za::U8 flagJump  = 2;  // a kick pressed in the air
inline constexpr za::U8 flagStomp = 4;  // a kick looking down: the stomp
inline constexpr za::U8 flagBody  = 16; // a stomp on a body (stomp3: pushed into it)
inline constexpr za::U8 flagAim   = 8;  // a kick's aim found (aimRel: the torso height off his origin, a stomp's spot)

struct State
{
    za::U8            kind{None};
    za::U8            flags{0};
    float             since{0.f};            // seconds into it
    float             speed{1.f};            // a kick's animation speed (low stamina's)
    float             aimRel{0.f};           // a kick's aim height off his origin (flagAim; a stomp's spot always)
    glm::vec3         normal{0.f, 0.f, 1.f}; // a stomp's ground normal; a wall kick's wall facing
    float             ahead{0.f};            // a stomp's spot ahead of him (stomp3: the crosshair's share in)
    [[nodiscard]] int side() const
    {
        return (flags & flagRight) ? 1 : 0;
    }
};

// Wire (inside writeBodyPose / readBodyPose): a kind byte, then, not None, flags, since (ms), speed, aimRel, normal.
void                write(sizebuf_s* buf, const State& s);
[[nodiscard]] State read();
} // namespace qvr::bodyaction
