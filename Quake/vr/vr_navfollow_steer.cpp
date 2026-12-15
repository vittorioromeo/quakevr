#include "vr_navfollow_path.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "vr_geom.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"
namespace qvr::navfollow
{
float flatDist(const glm::vec3& a, const glm::vec3& b)
{
    return glm::length(glm::vec2{a.x - b.x, a.y - b.y});
}

namespace
{

constexpr float  reachedUnits  = 12.f; // a corner this near (flat) is reached: on to the next
constexpr float  passedSegment = 24.f; // ... or passed: beyond it along the next leg, this near that leg's line
constexpr float  stuckUnits    = 8.f;  // walking, moved under this in stuckSeconds: a hop
constexpr double stuckSeconds  = 0.5;
float            yawTo(const glm::vec3& from, const glm::vec3& to)
{
    return geom::yawOf(to - from);
}
} // namespace
Input steer(Steer& s, const nav::PathCorner* corners, int count, za::U32 serial, const glm::vec3& feet, double now, float stop)
{
    Input in;
    if (count < 2)
    {
        s.stuckSince = -1.0;
        in.standing  = true;
        return in;
    }
    if (serial != s.serial)
    {
        s.serial = serial;
        s.next   = 1; // (the first is where the plan found it)
    }
    // On past the corners reached, or passed (beyond one along its next leg and near that leg: the plan was made where
    // the server had it a round trip ago). A teleporter's or lift's corners are walked to, never cut.
    while (s.next < count - 1)
    {
        const nav::PathCorner& c = corners[s.next];
        if (flatDist(feet, c.at) <= reachedUnits)
        {
            if (c.link == nav::LinkKind::ride && s.next > 0 && corners[s.next - 1].link == nav::LinkKind::ride)
            {
                break; // (on the lift's middle: stands, till a plan from wherever it carries him)
            }
            ++s.next;
            continue;
        }
        const glm::vec2 leg{corners[s.next + 1].at.x - c.at.x, corners[s.next + 1].at.y - c.at.y};
        const glm::vec2 off{feet.x - c.at.x, feet.y - c.at.y};
        const float     len = glm::length(leg);
        if (c.link == nav::LinkKind::none && len > 1.f && glm::dot(off, leg) > 0.f &&
            za::abs(off.x * leg.y - off.y * leg.x) / len < passedSegment && za::abs(feet.z - c.at.z) < 48.f)
        {
            ++s.next;
            continue;
        }
        break;
    }
    const nav::PathCorner& to = corners[s.next];
    // How far along the path to its end.
    float left = flatDist(feet, to.at);
    for (int i = s.next; i + 1 < count; ++i)
    {
        left += glm::length(corners[i + 1].at - corners[i].at);
    }
    const bool onLift = to.link == nav::LinkKind::ride && s.next > 0 &&
                        corners[s.next - 1].link == nav::LinkKind::ride && flatDist(feet, to.at) <= reachedUnits;
    in.arrived        = left <= stop || (s.next == count - 1 && flatDist(feet, to.at) <= reachedUnits);
    s.arrived         = in.arrived;
    in.yaw            = yawTo(feet, in.arrived ? corners[count - 1].at : to.at);
    if (in.arrived && flatDist(feet, corners[count - 1].at) < 1.f)
    {
        in.yaw = yawTo(feet, to.at);
    }
    in.move     = !in.arrived && !onLift;
    in.standing = !in.move;
    // Stuck while walking (a lip, a corner's edge, a closed door opening): a hop, as a human would.
    if (!in.move)
    {
        s.stuckSince = -1.0;
    }
    else if (s.stuckSince < 0.0 || glm::length(feet - s.stuckAt) > stuckUnits)
    {
        s.stuckAt    = feet;
        s.stuckSince = now;
    }
    else if (now - s.stuckSince > stuckSeconds)
    {
        in.jump      = true;
        s.stuckAt    = feet;
        s.stuckSince = now;
    }
    return in;
}
} // namespace qvr::navfollow
