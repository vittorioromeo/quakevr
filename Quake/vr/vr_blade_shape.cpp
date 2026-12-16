// Shared by the simulation and blade editor. All inputs are slot settings or model-space points.
#include "vr_blade.hpp"
#include "vr_weapons.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::blade
{
namespace
{
using weapons::Key;
constexpr Key spineKeys[spinePoints][2] = {{Key::BladeSpine1Off, Key::BladeSpine1Side},
                                           {Key::BladeSpine2Off, Key::BladeSpine2Side},
                                           {Key::BladeSpine3Off, Key::BladeSpine3Side},
                                           {Key::BladeSpine4Off, Key::BladeSpine4Side},
                                           {Key::BladeSpine5Off, Key::BladeSpine5Side}};

// The curve's knots: the hand, the five points, the tip.
[[nodiscard]] glm::vec2 knot(const Shape& s, int i)
{
    return i <= 0 || i > spinePoints ? glm::vec2{0.f} : s.point[i - 1];
}

} // namespace

Shape shape(int slot)
{
    Shape s;
    if (slot < 0 || slot >= weapons::numSlots)
    {
        return s;
    }
    s.nearBack = weapons::value(slot, Key::BladeNear);
    s.width    = weapons::value(slot, Key::BladeWidth);
    s.spine    = weapons::value(slot, Key::BladeSpine) >= 0.5f;
    for (int i = 0; i < spinePoints; i++)
    {
        s.point[i] = {weapons::value(slot, spineKeys[i][0]), weapons::value(slot, spineKeys[i][1])};
    }
    s.head      = weapons::value(slot, Key::BladeHead) >= 0.5f;
    s.headLo    = weapons::vec(slot, Key::BladeHeadLoX, Key::BladeHeadLoY, Key::BladeHeadLoZ);
    s.headHi    = weapons::vec(slot, Key::BladeHeadHiX, Key::BladeHeadHiY, Key::BladeHeadHiZ);
    s.from      = weapons::value(slot, Key::BladeFrom);
    s.fromOff   = {weapons::value(slot, Key::BladeFromOff), weapons::value(slot, Key::BladeFromSide)};
    s.origin    = weapons::vec(slot, Key::BladeOrgX, Key::BladeOrgY, Key::BladeOrgZ);
    s.tipOffset = weapons::vec(slot, Key::BladeTipX, Key::BladeTipY, Key::BladeTipZ);
    return s;
}

glm::vec2 fromAt(const Shape& s, float f)
{
    if (!hasFrom(s) || !(f > 0.f && f < 1.f))
    {
        return glm::vec2{0.f};
    }
    return s.fromOff * (f <= s.from ? f / s.from : (1.f - f) / (1.f - s.from));
}

glm::vec2 spineAt(const Shape& s, float f)
{
    if (!(f > 0.f && f < 1.f))
    {
        return glm::vec2{0.f};
    }
    // Uniform knots 1/6 apart: segment i from knot i to i + 1, its neighbours' tangents (the ends' phantoms mirrored: a
    // straight start from the hand, a straight run into the tip).
    const float     x  = f * static_cast<float>(spinePoints + 1);
    const int       i  = za::clamp(static_cast<int>(x), 0, spinePoints);
    const float     t  = x - static_cast<float>(i);
    const glm::vec2 p1 = knot(s, i), p2 = knot(s, i + 1);
    const glm::vec2 p0 = i == 0 ? 2.f * p1 - p2 : knot(s, i - 1);
    const glm::vec2 p3 = i + 1 == spinePoints + 1 ? 2.f * p2 - p1 : knot(s, i + 2);
    const float     t2 = t * t, t3 = t2 * t;
    return 0.5f *
           (2.f * p1 + (p2 - p0) * t + (2.f * p0 - 5.f * p1 + 4.f * p2 - p3) * t2 + (3.f * p1 - p0 - 3.f * p2 + p3) * t3);
}

} // namespace qvr::blade
