// Shared geometry for authoritative rope placement and seat-local previews.
#include "vr_rope_placement.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Cos.hpp"
#include <glm/trigonometric.hpp>
#include <glm/geometric.hpp>
#include "cvars/vr_cvars_rope.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/common.hpp>
namespace qvr::climbrope
{
constexpr float strungHeight = 80.f; // units over the ghost the toolgun strings a rope from (overhead: a monkey traverse)
bool isRopeClass(const char* classname)
{
    return !ZA_STRCMP(classname, "vr_rope") || !ZA_STRCMP(classname, "vr_chain") || !ZA_STRCMP(classname, "vr_pole");
}

namespace
{
[[nodiscard]] SpawnSettings clampedSettings(SpawnSettings s)
{
    s.length        = za::clamp(s.length, 16.f, 2048.f);
    s.thickness     = za::clamp(s.thickness, 0.25f, 8.f);
    s.poleThickness = za::clamp(s.poleThickness, 0.25f, placement::poleThickest);
    s.segments      = za::clamp(s.segments, 0, maxPieces);
    s.mass          = za::max(s.mass, 0.f);
    s.stiffness     = za::clamp(s.stiffness, 0.f, 1.f);
    s.damping       = za::max(s.damping, 0.f);
    s.slack         = za::clamp(s.slack, 0.f, 2.f);
    s.span          = za::clamp(s.span, 0.f, 2048.f);
    s.rise          = za::clamp(s.rise, -2048.f, 2048.f);
    return s;
}
} // namespace

SpawnSettings spawnSettingsFromCvars()
{
    SpawnSettings s;
    s.length        = vr_rope_spawn_length.value;
    s.thickness     = vr_rope_spawn_thickness.value;
    s.poleThickness = vr_rope_spawn_pole_thickness.value;
    s.segments      = static_cast<int>(vr_rope_spawn_segments.value);
    s.mass          = vr_rope_spawn_mass.value;
    s.stiffness     = vr_rope_spawn_stiffness.value;
    s.damping       = vr_rope_spawn_damping.value;
    s.pinned        = vr_rope_spawn_pinned.value != 0.f;
    s.metal         = vr_rope_spawn_metal.value != 0.f;
    s.slack         = vr_rope_spawn_slack.value;
    s.span          = vr_rope_spawn_span.value;
    s.rise          = vr_rope_spawn_rise.value;
    return clampedSettings(s);
}

void spawnSettingsToNumbers(const SpawnSettings& s, float* out)
{
    const float v[spawnSettingsCount] =
        {s.length,
         s.thickness,
         s.poleThickness,
         static_cast<float>(s.segments),
         s.mass,
         s.stiffness,
         s.damping,
         s.pinned ? 1.f : 0.f,
         s.metal ? 1.f : 0.f,
         s.slack,
         s.span,
         s.rise};
    for (int i = 0; i < spawnSettingsCount; i++)
    {
        out[i] = v[i];
    }
}

SpawnSettings spawnSettingsFromNumbers(const float* in)
{
    SpawnSettings s;
    s.length        = in[0];
    s.thickness     = in[1];
    s.poleThickness = in[2];
    s.segments      = static_cast<int>(in[3]);
    s.mass          = in[4];
    s.stiffness     = in[5];
    s.damping       = in[6];
    s.pinned        = in[7] != 0.f;
    s.metal         = in[8] != 0.f;
    s.slack         = in[9];
    s.span          = in[10];
    s.rise          = in[11];
    return clampedSettings(s);
}

namespace placement
{
// The spawn settings' thickness of the toolgun's next rope or pole (units across).
[[nodiscard]] float spawnThickness(const SpawnSettings& s, bool pole)
{
    return pole ? s.poleThickness : s.thickness;
}

// The layout of the toolgun's rope (a pole: `pole`) placed at `at` (the ghost's feet), the ghost facing `yaw` (degrees;
// it faces the player, so a strung rope goes away from him); `pass`: the entity made, or null (the preview); `s`: the
// spawn settings (the creator's).
[[nodiscard]] Layout layoutPlaced(bool pole, const glm::vec3& at, float yaw, edict_s* pass, const SpawnSettings& s, Trace trace)
{
    Layout          l;
    const float     length = s.length;
    const glm::vec3 start  = at + glm::vec3{0.f, 0.f, 1.f};
    const bool      strung = s.span > 0.f;
    if (pole && !strung)
    {
        // (ropes7) A pole: from the floor up to the ceiling, or its length (it stands on the floor: make()). (ropes8a)
        // With a Span a pole is strung as a rope is (level or slanted: past vr_rope_monkey_angle a monkey traverse,
        // else climbed), taut.
        const Hit tr = trace(start, start + glm::vec3{0.f, 0.f, length}, pass);
        l.how        = Placing::Standing;
        l.top        = tr.end - glm::vec3{0.f, 0.f, tr.fraction < 1.f ? 1.f : 0.f};
        l.length     = za::max(16.f, l.top.z - at.z);
    }
    else if (strung)
    {
        // (ropes7) Strung: from strungHeight over the ghost (or under the ceiling) to its span the ghost's way and its
        // rise up (short of a wall), its slack longer than the line between.
        const Hit up      = trace(start, at + glm::vec3{0.f, 0.f, strungHeight}, pass);
        l.how             = Placing::Strung;
        l.top             = up.end - glm::vec3{0.f, 0.f, up.fraction < 1.f ? 1.f : 0.f};
        const float     r = glm::radians(yaw + 180.f);
        const glm::vec3 dir{za::cos(r), za::sin(r), 0.f};
        const glm::vec3 want   = l.top + dir * s.span + glm::vec3{0.f, 0.f, s.rise};
        const Hit       across = trace(l.top, want, pass);
        l.end                  = across.end;
        if (across.fraction < 1.f && glm::length(want - l.top) > 1.f)
        {
            l.end -= glm::normalize(want - l.top) * 2.f;
        }
        l.slack = s.slack;
    }
    else
    {
        // Hung (placeWith's): its top the ceiling above the ghost, or its length (and a little) up.
        const Hit tr = trace(start, start + glm::vec3{0.f, 0.f, length + 8.f}, pass);
        l.top        = tr.end - glm::vec3{0.f, 0.f, tr.fraction < 1.f ? 1.f : 0.f};
        l.length     = length;
    }
    return l;
}

namespace
{
constexpr int ghostPieces = 24; // a strung rope's sag

// The ghost's points from `top` to `end` straight or (a rope `length` long, longer than the line) sagging: a parabola
// under the line whose points' length is the rope's (its depth found by halving).
void ghostSag(const glm::vec3& top, const glm::vec3& end, float length, za::Vector<glm::vec3>& out)
{
    const auto at = [&](float depth, int i)
    {
        const float t = static_cast<float>(i) / ghostPieces;
        return top + (end - top) * t - glm::vec3{0.f, 0.f, 4.f * depth * t * (1.f - t)};
    };
    const auto lengthOf = [&](float depth)
    {
        float s = 0.f;
        for (int i = 1; i <= ghostPieces; i++)
        {
            s += glm::distance(at(depth, i - 1), at(depth, i));
        }
        return s;
    };
    float lo = 0.f, hi = length;
    if (lengthOf(0.f) < length - 0.01f)
    {
        for (int k = 0; k < 30; k++)
        {
            const float mid                    = 0.5f * (lo + hi);
            (lengthOf(mid) < length ? lo : hi) = mid;
        }
    }
    out.clear();
    for (int i = 0; i <= ghostPieces; i++)
    {
        out.pushBack(at(lo, i));
    }
}

// The ghost of a rope hanging `length` from `top`: straight down to the floor (make()'s floor: under the rope its half
// thickness up), the rest lying along the floor the `dir` way (level, unit), turned back at a wall.
void ghostHang(const glm::vec3& top, float length, float thickness, const glm::vec3& dir, za::Vector<glm::vec3>& out, Trace trace)
{
    out.clear();
    out.pushBack(top);
    const Hit tr = trace(top, top - glm::vec3{0.f, 0.f, length}, nullptr);
    if (tr.fraction >= 1.f)
    {
        out.pushBack(top - glm::vec3{0.f, 0.f, length});
        return;
    }
    glm::vec3 at{top.x, top.y, za::min(tr.end.z + thickness * 0.5f, top.z)};
    out.pushBack(at);
    float     left = length - (top.z - at.z);
    glm::vec3 way  = dir;
    for (int fold = 0; fold < 4 && left > 0.5f; fold++)
    {
        const Hit       along = trace(at, at + way * left, nullptr);
        const float     run   = za::max(0.f, along.fraction * left - (along.fraction < 1.f ? thickness : 0.f));
        const glm::vec3 next  = at + way * run;
        if (run > 0.5f)
        {
            out.pushBack(next);
        }
        at = next;
        left -= run;
        way = -way;
    }
}

} // namespace

GhostShape preview(const Preview& request, Trace trace, za::Vector<glm::vec3>& p)
{
    const auto  set       = spawnSettingsFromCvars();
    const auto& at        = request.at;
    const auto  yaw       = request.yaw;
    const auto* classname = request.classname;
    GhostShape  s;
    s.pole      = !ZA_STRCMP(classname, "vr_pole");
    s.chain     = !ZA_STRCMP(classname, "vr_chain");
    s.metal     = s.pole && set.metal;
    s.thickness = spawnThickness(set, s.pole);
    Layout l;
    if (request.twoPoint)
    {
        l.how   = Placing::Strung;
        l.top   = at.z >= request.end.z ? at : request.end;
        l.end   = at.z >= request.end.z ? request.end : at;
        l.slack = set.slack;
    }
    else
        l = layoutPlaced(s.pole, at, yaw, nullptr, set, trace);
    s.top = l.top;
    if (l.how == Placing::Strung)
    {
        const glm::vec3 end = !request.twoPoint && l.end == glm::vec3{0.f} ? glm::vec3{0.f, 0.f, 0.01f} : l.end;
        s.end               = end;
        s.length            = za::clamp(glm::distance(l.top, end) * (1.f + (s.pole ? 0.f : l.slack)), 16.f, 2048.f);
        if (s.pole)
        {
            p.clear();
            p.pushBack(l.top);
            p.pushBack(end);
        }
        else
        {
            ghostSag(l.top, end, s.length, p);
        }
    }
    else if (l.how == Placing::Standing)
    {
        // make()'s: down its length to the floor found below.
        const Hit tr = trace(l.top, l.top - glm::vec3{0.f, 0.f, l.length}, nullptr);
        s.end        = tr.fraction < 1.f ? tr.end : l.top - glm::vec3{0.f, 0.f, l.length};
        s.length     = tr.fraction < 1.f ? za::max(16.f, l.top.z - s.end.z) : l.length;
        p.clear();
        p.pushBack(l.top);
        p.pushBack(s.end);
    }
    else
    {
        s.length      = l.length;
        const float r = glm::radians(yaw + 180.f);
        ghostHang(l.top, l.length, s.thickness, glm::vec3{za::cos(r), za::sin(r), 0.f}, p, trace);
        s.end = p.back();
    }
    for (za::SizeT i = 1; i < p.size(); ++i)
        s.drawn += glm::distance(p[i - 1], p[i]);
    return s;
}
} // namespace placement
glm::vec3 strungEnd(const glm::vec3& at, const glm::vec3& normal, bool pole)
{
    return at + normal * (placement::spawnThickness(spawnSettingsFromCvars(), pole) * 0.5f + 1.f);
}

} // namespace qvr::climbrope
