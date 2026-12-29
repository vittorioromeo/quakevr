#pragma once

#include "vr_selfshot.hpp"
#include "vr_units.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include <glm/trigonometric.hpp>

namespace qvr::selfshot
{
// Drawn and server-reconstructed poses share dimensions and skip-mask parts.
inline void appendBody(Capsules& out, const glm::vec3& pelvis)
{
    const glm::vec3 up{0.f, 0.f, 1.f};
    out.pushBack({pelvis - up * 4.f, pelvis + up * 24.f, 7.5f, PartTorso});
    out.pushBack({pelvis - up * 30.f, pelvis - up * 4.f, 6.f, PartLegs});
}

inline void appendArm(Capsules& out, int hand, const glm::vec3& wrist, const glm::vec3& dir, float length)
{
    const int part = hand == 0 ? PartOffForearm : PartMainForearm;
    out.pushBack({wrist - dir * length, wrist, 2.3f, part});
    out.pushBack({wrist + dir, wrist + dir * 5.5f, 3.2f, part + 1});
}

// A wound uses the whole torso. A self-shot at the face must meet the head first.
inline void appendHead(Capsules& caps, const glm::vec3& eyes, float degrees)
{
    const float chin = eyes.z - 6.f;
    for (Capsule& c : caps)
        if (c.part == PartTorso && c.b.z + c.r > chin)
            c.b.z = za::max(c.a.z, chin - c.r);

    const float     scale = units::metresToUnits();
    const float     yaw   = glm::radians(degrees);
    const glm::vec3 look{za::cos(yaw), za::sin(yaw), 0.f};
    const glm::vec3 middle = eyes - look * (0.08f * scale) - glm::vec3{0.f, 0.f, 0.02f * scale};
    const glm::vec3 halfUp{0.f, 0.f, 0.04f * scale};
    caps.pushBack({middle - halfUp, middle + halfUp, 0.085f * scale, PartHead});
}
} // namespace qvr::selfshot
