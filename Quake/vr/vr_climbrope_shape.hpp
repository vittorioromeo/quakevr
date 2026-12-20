#pragma once
#include <glm/vec2.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_geom.hpp"
namespace qvr::climbrope::shape
{
// (ropecut, his VR note 2026-12-05: a held cut rope "looks like it's a stick rather than a rope") degrees a carried
// loose piece's first pieces either side of the fist may bend off its grip channel (they were laid along it, rigid)
inline constexpr float carryBendMost = 60.f;


[[nodiscard]] inline glm::vec3 vecOf(const float* v)
{
    return glm::vec3{v[0], v[1], v[2]};
}
constexpr int   maxSolids = 32;
constexpr float solidNear = 24.f; // units round a pole a climber holding a rope is let through it from (he takes it)
// Units a body must be in its box to be let out of it (made over him, or let go of it still in it). (ropes11, his note
// 2026-11-23: off a pole he slid down it slowly: a body in a box by under this was neither let through nor free: every
// move started in it, and he crept down a gravity's step a frame) Any overlap: a body stopped at a face is DIST_EPSILON
// off it, never in it (ropes8e's walk-through came from the wider absmin / absmax, not this).
constexpr float solidInside = 0.f;
// (ropes8d) How many boxes a pole from `a` to `a` + `d` of `thickness` has (placeSolids; the clients' prediction makes
// the same from the pole as sent: solidTrace).
[[nodiscard]] inline int solidCount(const glm::vec3& d, float thickness)
{
    const float     len    = glm::length(d);
    const glm::vec3 u      = len > 1e-3f ? glm::abs(d / len) : glm::vec3{0.f, 0.f, 1.f};
    const float     across = u.x >= u.y && u.x >= u.z ? za::max(u.y, u.z)
                             : u.y >= u.z             ? za::max(u.x, u.z)
                                                      : za::max(u.x, u.y);
    return za::clamp(static_cast<int>(za::ceil(len * across / za::max(thickness, 1.f))), 1, maxSolids);
}

// ... and its box `k` of `n`: the bounds of its piece grown by half its thickness.
inline void solidBounds(const glm::vec3& a, const glm::vec3& d, float thickness, int k, int n, glm::vec3& lo, glm::vec3& hi)
{
    const glm::vec3 p0 = a + d * (static_cast<float>(k) / static_cast<float>(n));
    const glm::vec3 p1 = a + d * (static_cast<float>(k + 1) / static_cast<float>(n));
    lo                 = glm::min(p0, p1) - glm::vec3{thickness * 0.5f};
    hi                 = glm::max(p0, p1) + glm::vec3{thickness * 0.5f};
}

// (ropes11, his note 2026-11-23: off a slanted pole he crept down it) Whether a move that met box `k` of a pole along `d`
// (`n` boxes: solidBounds) on the face whose normal's height is `normalZ` met a ledge of its boxes' staircase, which the
// pole itself hasn't: a top (bottom) face, not the highest (lowest) box's, of a pole too steep to stand on (its upper
// side's slope past Quake's ground slope: the up normal's height, the axis' level share, under 0.7). Such a ledge is
// passed (the body goes on into the box, and is let through while in it: passSolids), so a body beside or landing on a
// steep pole falls on at gravity's pace, its side faces still stopping him level; a level or gently slanted pole keeps
// the tops he stands on, an upright one its cap. Server moves (VR_PoleSolidLedge) and the clients' prediction.
[[nodiscard]] inline bool solidLedge(const glm::vec3& d, int k, int n, float normalZ)
{
    const float len = glm::length(d);
    if (len < 1e-3f || za::abs(normalZ) < 0.7f || glm::length(glm::vec2{d.x, d.y}) >= 0.7f * len)
    {
        return false;
    }
    const int highest = d.z >= 0.f ? n - 1 : 0;
    return normalZ > 0.f ? k != highest : k != n - 1 - highest;
}
// (ropefray) The outward direction of end `end` of points `p` (0 the first, 1 the last): out of the rope along its
// end piece.
[[nodiscard]] inline glm::vec3 endOut(const za::Vector<glm::vec3>& p, int end)
{
    const za::SizeT n = p.size();
    if (n < 2)
    {
        return glm::vec3{0.f, 0.f, end ? -1.f : 1.f};
    }
    const glm::vec3 d   = end ? p[n - 1] - p[n - 2] : p[0] - p[1];
    const float     len = glm::length(d);
    return len > 1e-4f ? d / len : glm::vec3{0.f, 0.f, end ? -1.f : 1.f};
}

// (ropefray) `v` turned as the least rotation turns unit `from` to unit `to` does (unturned when they are opposite).
[[nodiscard]] inline glm::vec3 turnedWith(const glm::vec3& v, const glm::vec3& from, const glm::vec3& to)
{
    const float c = glm::dot(from, to);
    if (c < -0.999f)
    {
        return v;
    }
    const glm::vec3 k = glm::cross(from, to);
    return v * c + glm::cross(k, v) + k * (glm::dot(k, v) / (1.f + c));
}

// (ropefray) A fixed unit axis across unit direction `out` (where round it a saved cut face's slant leans from).
[[nodiscard]] inline glm::vec3 acrossOf(const glm::vec3& out)
{
    const glm::vec3 ref = za::fabs(out.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    return glm::normalize(glm::cross(ref, out));
}
constexpr float faceTurns = 64.f; // a saved cut face's lean round its end: in 64ths of a turn

// (ropefray) The cut face a save's `code` (faceCode) gives an end going `out` (zero: not cut).
[[nodiscard]] inline glm::vec3 faceOfCode(float code, const glm::vec3& out)
{
    if (code < 0.5f)
    {
        return glm::vec3{0.f};
    }
    const int       c    = static_cast<int>(za::lround(code)) - 1;
    const float     tilt = glm::radians(static_cast<float>(c % 90));
    const float     turn = 2.f * geom::pi * static_cast<float>(c / 90) / faceTurns;
    const glm::vec3 a = acrossOf(out), b = glm::cross(out, a);
    return glm::normalize(za::cos(tilt) * out + za::sin(tilt) * (za::cos(turn) * a + za::sin(turn) * b));
}

// (ropefray) The slant of cut face `face` from its end's direction `out` (degrees).
[[nodiscard]] inline float faceSlant(const glm::vec3& face, const glm::vec3& out)
{
    return glm::degrees(za::acos(za::clamp(glm::dot(face, out), -1.f, 1.f)));
}
constexpr int flagChain    = 1;   // QVR_SVC_CLIMBROPE's flags: drawn as a chain
constexpr int flagGone     = 2;   // the rope is gone (no points follow)
constexpr int flagPole     = 4;   // (ropes7) a climbing pole: drawn as a straight pole
constexpr int flagMetal    = 8;   // ... of metal (else wood)
constexpr int flagMonkey   = 16;  // (ropes7) traversed hanging under it (a monkey traverse): the legs hang
constexpr int flagCutFirst = 32;  // (ropefray) its first point's end cut: the face's normal follows the points
constexpr int flagCutLast  = 64;  // ... its last point's (both: the first's, then the last's)
constexpr int flagModelled = 128; // (sysprefs2, A Loco 9) drawn by another entity's model (a mod's rope): not drawn
[[nodiscard]] inline glm::vec3 coneLimit(const glm::vec3& c, const glm::vec3& p, const glm::vec3& want, float most)
{
    const glm::vec3 d   = p - c;
    const float     len = glm::length(d);
    const float     cm  = za::cos(glm::radians(most));
    if (len < 1e-4f || glm::dot(d, want) >= cm * len)
    {
        return p;
    }
    const glm::vec3 u    = d / len;
    glm::vec3       side = u - want * glm::dot(u, want);
    if (glm::length(side) < 1e-3f)
    {
        side = glm::vec3{0.f, 0.f, -1.f} + want * want.z;
        side = glm::length(side) < 1e-3f ? glm::vec3{1.f, 0.f, 0.f} - want * want.x : side;
    }
    return c + (want * cm + glm::normalize(side) * za::sin(glm::radians(most))) * len;
}
} // namespace qvr::climbrope::shape
