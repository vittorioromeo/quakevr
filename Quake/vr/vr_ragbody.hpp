// vr_ragbody.hpp -- a living ragdoll's body in a player's way (flatshove, 2026-12-25; docs/vr-port/archive/ROUND29.md).
//
// An enemy staggering, falling or getting up is a ragdoll, touchable and not solid: a player running into it as he
// shoved it went through it. Its torso, hips, head and legs, as they stand, now stop him or let him slide along them. The
// server's moves (box3d: VR_RagBodyClip) and a remote client's predicted ones (netrag::clientBodyTrace) meet the same
// parts by the same code: each part a capsule fitted once to its bone's vertices, placed by the ragdoll's pose.
//
// Met level only, as walls: nothing to stand on, no push up. One gone over and mostly down is not met at all until it is
// up again (box3d ragBodyMeets, which a remote client is told). A stagger's reach shrinks as the body comes down
// (upright) to none once its hips and chest are near the floor, and is never more than how near he is already: a body that falls or
// rises onto him, or that he is in as it turns solid, never holds, throws or sticks him; he only gets no deeper into it.

#pragma once

#include "vr_ragdoll.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

struct trace_t;

namespace qvr::ragbody
{

struct Part
{
    glm::vec3 a{0.f}, b{0.f}; // its axis (a fit's: the bone's rest space, units; a shape's: the world)
    float     radius{0.f};
    int       bone{0};
    bool      body{false};       // the hips, spine and chest (what upright goes by)
    glm::vec3 up{0.f, 0.f, 1.f}; // its way up as it stands (the same spaces)
};
inline constexpr int maxParts = 14;

// A rig's parts, fitted once (rest space), and how high its hips and chest are over its feet as it stands.
struct Fit
{
    const ragdoll::Rig*       rig{nullptr};
    za::Array<Part, maxParts> part{};
    int                       count{0};
    float                     stands{0.f}; // units
};
[[nodiscard]] Fit fit(const ragdoll::Rig& rig);

// The parts as they are now (the world), and how much of their reach is left (1 up .. 0 down).
struct Shape
{
    za::Array<Part, maxParts> part{};
    int                       count{0};
    float                     height{0.f}; // its hips' and chest's height, a share of its height standing
    float                     upright{0.f};
    float                     lean{0.f};        // deg: its hips and chest from upright (as it stands: 0)
    glm::vec2                 lo{0.f}, hi{0.f}; // its parts' level bounds
};
// p_world = rot * (scale * p_rest) + pos for each of the pose's `bodies` bones (ragdoll::NetPose).
[[nodiscard]] Shape place(const Fit& f, const ragdoll::NetPose& pose);

// A player's body: a round column.
struct Column
{
    glm::vec2 at{0.f};
    float     radius{0.f};
    float     bottom{0.f}, top{0.f};
};
[[nodiscard]] Column column(const float* origin, const float* mins, const float* maxs);

// Whether his move could come near it at all (level bounds).
[[nodiscard]] bool near(const Shape& s, const float* start, const float* mins, const float* maxs, const float* end);

// His move from `start` to `end` (his box mins, maxs) against it: true if it stops him (trace filled, but its entity).
[[nodiscard]] bool clip(const Shape& s, const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace);

// How deep he is in one of its parts (units; <= 0 outside, `apart` all over his head or by his feet) and the level way out.
inline constexpr float apart = -1e30f;
[[nodiscard]] float    overlap(const Part& p, const Column& c, glm::vec2& out);

// How deep he is in its parts at their whole size, however far down they are (units; <= 0 outside), and the level way
// out of the deepest.
[[nodiscard]] float depth(const Shape& s, const Column& c, glm::vec2& out);

} // namespace qvr::ragbody
