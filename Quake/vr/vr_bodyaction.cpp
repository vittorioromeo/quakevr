// vr_bodyaction.cpp -- flatanimsync: the body actions as one per-player state (vr_bodyaction.hpp).

#include "vr_bodyaction.hpp"
#include "q_types.h"
#include "common.h"
#include <glm/geometric.hpp>
#include <glm/common.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Round.hpp"

namespace qvr::bodyaction
{
namespace
{
const Actor* other = nullptr; // seat-shared: the other body avatar::poseOther poses now (set and cleared round it)

} // namespace

State local()
{
    State s;
    if (flatkick::action(s) || flatlegsweep::action(s) || walljump::action(s))
    {
        return s;
    }
    return State{};
}

const Actor* posingOther()
{
    return other;
}

void setPosingOther(const Actor* a)
{
    other = a;
}

State blend(const State& p, const State& a, float t)
{
    if (p.kind != a.kind || p.flags != a.flags || a.kind == None || p.since > a.since)
    {
        return a;
    }
    State b = a;
    b.since = glm::mix(p.since, a.since, za::clamp(t, 0.f, 1.f));
    return b;
}

const char* kindName(int kind)
{
    switch (kind)
    {
        case Kick:
            return "kick";
        case Sweep:
            return "sweep";
        case WallKick:
            return "wallkick";
        default:
            return "none";
    }
}

} // namespace qvr::bodyaction
