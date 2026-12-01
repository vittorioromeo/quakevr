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

[[nodiscard]] int quant(float x, float scale, int lo, int hi)
{
    return za::clamp(static_cast<int>(za::round(x * scale)), lo, hi);
}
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

void write(sizebuf_s* buf, const State& s)
{
    const int kind = s.kind < KindCount ? s.kind : None;
    MSG_WriteByte(buf, kind);
    if (kind == None)
    {
        return;
    }
    MSG_WriteByte(buf, s.flags);
    MSG_WriteShort(buf, quant(s.since, 1000.f, 0, 32767));
    MSG_WriteByte(buf, quant(s.speed, 255.f, 0, 255));
    MSG_WriteShort(buf, quant(s.aimRel, 8.f, -32767, 32767));
    for (int k = 0; k < 3; k++)
    {
        MSG_WriteChar(buf, quant(s.normal[k], 127.f, -127, 127));
    }
    MSG_WriteShort(buf, quant(s.ahead, 8.f, -32767, 32767));
}

State read()
{
    State s;
    s.kind = static_cast<za::U8>(MSG_ReadByte());
    if (s.kind == None || s.kind >= KindCount)
    {
        return State{};
    }
    s.flags  = static_cast<za::U8>(MSG_ReadByte());
    s.since  = static_cast<float>(MSG_ReadShort()) / 1000.f;
    s.speed  = static_cast<float>(MSG_ReadByte()) / 255.f;
    s.aimRel = static_cast<float>(MSG_ReadShort()) / 8.f;
    for (int k = 0; k < 3; k++)
    {
        s.normal[k] = static_cast<float>(MSG_ReadChar()) / 127.f;
    }
    s.ahead  = static_cast<float>(MSG_ReadShort()) / 8.f;
    s.normal = glm::length(s.normal) > 1e-3f ? glm::normalize(s.normal) : glm::vec3{0.f, 0.f, 1.f};
    return s;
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
