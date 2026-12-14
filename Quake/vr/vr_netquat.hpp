// vr_netquat.hpp -- a complete orientation in four bytes for ARMPOSE and RAGPOSE.
#pragma once

#include <glm/gtc/quaternion.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::netquat
{
// Omit the largest component, choosing the sign that makes it positive. Its index takes two bits,
// the other three ten signed bits each in [-1/sqrt(2), 1/sqrt(2)]. No previous pose needed.
inline constexpr float step = 0.7071067812f / 511.f;

[[nodiscard]] inline za::U32 pack(const glm::quat& q)
{
    const float c[4]{q.w, q.x, q.y, q.z};
    int         big = 0;
    for (int i = 1; i < 4; ++i)
    {
        if (za::fabs(c[i]) > za::fabs(c[big]))
        {
            big = i;
        }
    }
    const float mult  = (c[big] < 0.f ? -1.f : 1.f) / step;
    za::U32     bits  = static_cast<za::U32>(big);
    int         shift = 2;
    for (int i = 0; i < 4; ++i)
    {
        if (i != big)
        {
            const long v = za::clamp(za::lround(c[i] * mult), -511l, 511l);
            bits |= (static_cast<za::U32>(v) & 1023u) << shift;
            shift += 10;
        }
    }
    return bits;
}

[[nodiscard]] inline glm::quat unpack(za::U32 bits)
{
    const int big = static_cast<int>(bits & 3u);
    bits >>= 2;
    float c[4]{}, sum = 0.f;
    for (int i = 0; i < 4; ++i)
    {
        if (i != big)
        {
            const int v = static_cast<int>(bits & 1023u);
            c[i]        = static_cast<float>(v < 512 ? v : v - 1024) * step;
            sum += c[i] * c[i];
            bits >>= 10;
        }
    }
    c[big] = za::sqrt(sum < 1.f ? 1.f - sum : 0.f);
    return glm::normalize(glm::quat{c[0], c[1], c[2], c[3]});
}
} // namespace qvr::netquat
