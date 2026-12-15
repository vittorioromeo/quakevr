// Sampling and rendering body actions are client responsibilities.
#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Body action views are client-only"
#endif
#include "vr_bodyaction.hpp"

namespace qvr::bodyaction
{
// The current seat's own actions now (each module's seat state; never another body's).
[[nodiscard]] State local();

// The other player's body being posed (avatar::poseOther): his action, and what the actions read of a body (the local
// player's from his seat's client: cl.viewangles, cl.onground, his entity's drawn origin).
struct Actor
{
    State     action;
    float     viewYaw{0.f};
    bool      onGround{true};
    glm::vec3 origin{0.f}; // his entity's drawn origin
    int       player{0};   // his entity (a listen host's traces pass his own box by; 0: none)
};
// Null while the local player's body is posed.
[[nodiscard]] const Actor* posingOther();

// `p` to `a`, `t` of the way (the avatars' lerp): the same action's time lerped, else `a`.
[[nodiscard]] State       blend(const State& p, const State& a, float t);
[[nodiscard]] const char* kindName(int kind);

} // namespace qvr::bodyaction

// Each module's own seat state as a State (false: none running): vr_bodyaction.cpp's local() asks each.
namespace qvr::flatkick
{
[[nodiscard]] bool action(bodyaction::State& out);
// The sounds of player `ent`'s action his own client plays alone (a stomp's swooshes), from his body at `at`, as his
// action went from `was` to `now` here (vr_mpavatar.cpp: another player's, seat 0's pass, never a local seat's player).
void otherSounds(int ent, const glm::vec3& at, const bodyaction::State& was, const bodyaction::State& now);
} // namespace qvr::flatkick
namespace qvr::flatlegsweep
{
[[nodiscard]] bool action(bodyaction::State& out);
}
namespace qvr::walljump
{
[[nodiscard]] bool action(bodyaction::State& out);
}
