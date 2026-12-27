// vr_ragbody.cpp -- a living ragdoll's body in a player's way: see vr_ragbody.hpp.

#include "vr_ragbody.hpp"
#include "q_types.h"
#include <glm/common.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "mathlib.h"
#include "progs.h"
#include "world.h"

#include "vr_region_shared.h"
#include "tunables/vr_tunables_misc_r.hpp"

#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::ragbody
{
namespace
{

constexpr float stepUp = 18.f; // units: a move stopped is tried again this much higher (a step up): not over its legs

constexpr float backOff = 0.03125f; // units he is kept off a part (Quake's DIST_EPSILON)
constexpr float inward  = 1e-4f;    // a move this little inward (units) goes along it

// A capsule round a bone's vertices: its axis their longest way (a chest's is across, a thigh's along), its radius
// their mean distance from it.
[[nodiscard]] Part fitBone(const ragdoll::Bone& bone)
{
    Part        p;
    const float n = static_cast<float>(bone.points.size());
    glm::vec3   mid{0.f};
    for (const glm::vec3& v : bone.points)
    {
        mid += v;
    }
    mid /= n;
    glm::mat3 spread{0.f};
    for (const glm::vec3& v : bone.points)
    {
        spread += glm::outerProduct(v - mid, v - mid);
    }
    glm::vec3     way{0.57f, 0.6f, 0.56f};
    constexpr int rounds = 24; // (the power method: enough to tell the longest way from the next)
    for (int k = 0; k < rounds; k++)
    {
        const glm::vec3 next = spread * way;
        const float     len  = glm::length(next);
        if (len <= 1e-6f)
        {
            break;
        }
        way = next / len;
    }
    way      = glm::normalize(way);
    float lo = 0.f, hi = 0.f, off = 0.f;
    for (const glm::vec3& v : bone.points)
    {
        const glm::vec3 d     = v - mid;
        const float     along = glm::dot(d, way);
        lo                    = za::min(lo, along);
        hi                    = za::max(hi, along);
        off += glm::length(d - way * along);
    }
    p.radius      = za::min(off / n, 0.5f * (hi - lo));
    const float a = lo + p.radius, b = za::max(hi - p.radius, a);
    p.a = mid + way * a;
    p.b = mid + way * b;
    return p;
}

// The hips' and chest's height over the lowest part.
[[nodiscard]] float bodyHeight(const za::Array<Part, maxParts>& part, int count)
{
    float low = 1e30f, sum = 0.f;
    int   n = 0;
    for (int k = 0; k < count; k++)
    {
        const Part& p = part[static_cast<za::SizeT>(k)];
        low           = za::min(low, za::min(p.a.z, p.b.z) - p.radius);
        if (p.body)
        {
            sum += 0.5f * (p.a.z + p.b.z);
            n++;
        }
    }
    return n > 0 ? sum / static_cast<float>(n) - low : 0.f;
}

[[nodiscard]] Part placed(const Part& p, const glm::quat& rot, const glm::vec3& pos, float scale)
{
    Part out   = p;
    out.a      = rot * (p.a * scale) + pos;
    out.b      = rot * (p.b * scale) + pos;
    out.radius = p.radius * scale;
    out.up     = rot * p.up;
    return out;
}

// The piece of a part's axis beside the column (level); false: it is all over his head or by his feet.
[[nodiscard]] bool beside(const Part& p, const Column& c, glm::vec2& a, glm::vec2& b)
{
    const float lo = c.bottom - stepUp - p.radius;
    const float hi = c.top + 0.5f * p.radius;
    glm::vec3   q0 = p.a, q1 = p.b;
    if (q0.z > q1.z)
    {
        const glm::vec3 swap = q0;
        q0                   = q1;
        q1                   = swap;
    }
    if (q1.z < lo || q0.z > hi)
    {
        return false;
    }
    const float     tall = q1.z - q0.z;
    const glm::vec3 way  = q1 - q0;
    if (tall > 1e-4f)
    {
        const float t0 = za::clamp((lo - q0.z) / tall, 0.f, 1.f), t1 = za::clamp((hi - q0.z) / tall, 0.f, 1.f);
        q1 = q0 + way * t1;
        q0 = q0 + way * t0;
    }
    a = glm::vec2{q0};
    b = glm::vec2{q1};
    return true;
}

[[nodiscard]] glm::vec2 nearestOn(const glm::vec2& a, const glm::vec2& b, const glm::vec2& p)
{
    const glm::vec2 d   = b - a;
    const float     len = glm::dot(d, d);
    return len > 1e-8f ? a + d * za::clamp(glm::dot(p - a, d) / len, 0.f, 1.f) : a;
}

// When a point going `d` from `p` first comes within `r` of `c` (a share of d; 1: never).
[[nodiscard]] float meetsCircle(const glm::vec2& p, const glm::vec2& d, const glm::vec2& c, float r)
{
    const glm::vec2 m   = p - c;
    const float     A   = glm::dot(d, d);
    const float     B   = glm::dot(m, d);
    const float     C   = glm::dot(m, m) - r * r;
    const float     det = B * B - A * C;
    if (A <= 1e-12f || B >= 0.f || det < 0.f)
    {
        return 1.f;
    }
    return za::clamp((-B - za::sqrt(det)) / A, 0.f, 1.f);
}

// ... of the line from `a` to `b` (its round ends too).
[[nodiscard]] float meetsLine(const glm::vec2& p, const glm::vec2& d, const glm::vec2& a, const glm::vec2& b, float r)
{
    float           t     = za::min(meetsCircle(p, d, a, r), meetsCircle(p, d, b, r));
    const glm::vec2 along = b - a;
    const float     len   = glm::length(along);
    if (len > 1e-4f)
    {
        const glm::vec2 way = along / len;
        glm::vec2       n{-way.y, way.x};
        float           off = glm::dot(p - a, n);
        if (off < 0.f)
        {
            n   = -n;
            off = -off;
        }
        const float into = -glm::dot(d, n);
        if (off >= r && into > 1e-8f)
        {
            const float at = (off - r) / into;
            const float s  = glm::dot(p + d * at - a, way);
            if (at < t && s >= 0.f && s <= len)
            {
                t = at;
            }
        }
    }
    return t;
}

} // namespace

Fit fit(const ragdoll::Rig& rig)
{
    Fit f;
    f.rig = &rig;
    za::Array<Part, maxParts> stood{};
    for (int b = 0; b < rig.numBones && f.count < maxParts; b++)
    {
        const ragdoll::Bone& bone   = rig.bones[b];
        const int            region = ragdoll::boneRegion(bone);
        if (bone.joint == ragdoll::Joint::Loose || bone.points.size() < 3 ||
            (region != VR_REGION_BODY && region != VR_REGION_HEAD && region != VR_REGION_LEG))
        {
            continue;
        }
        Part p = fitBone(bone);
        p.bone = b;
        p.body = region == VR_REGION_BODY;
        glm::quat r{1.f, 0.f, 0.f, 0.f};
        glm::vec3 at{0.f};
        if (rig.numPoses > 0)
        {
            ragdoll::bonePose(rig, 0, b, r, at); // (its first frame: standing)
        }
        p.up                                    = glm::inverse(r) * glm::vec3{0.f, 0.f, 1.f};
        stood[static_cast<za::SizeT>(f.count)]  = placed(p, r, at, 1.f);
        f.part[static_cast<za::SizeT>(f.count)] = p;
        f.count++;
    }
    f.stands = bodyHeight(stood, f.count);
    return f;
}

Shape place(const Fit& f, const ragdoll::NetPose& pose)
{
    Shape s;
    for (int k = 0; k < f.count; k++)
    {
        const Part& p = f.part[static_cast<za::SizeT>(k)];
        if (p.bone < pose.bodies && !(pose.cut & (1u << p.bone)))
        {
            s.part[static_cast<za::SizeT>(s.count++)] = placed(p, pose.rot[p.bone], pose.pos[p.bone], pose.scale);
        }
    }
    s.lo = glm::vec2{1e30f};
    s.hi = glm::vec2{-1e30f};
    glm::vec3 up{0.f};
    for (int k = 0; k < s.count; k++)
    {
        const Part&     p = s.part[static_cast<za::SizeT>(k)];
        const glm::vec2 a{p.a}, b{p.b};
        s.lo = glm::min(s.lo, glm::min(a, b) - p.radius);
        s.hi = glm::max(s.hi, glm::max(a, b) + p.radius);
        up += p.body ? p.up : glm::vec3{0.f};
    }
    s.lean             = glm::degrees(za::atan2(glm::length(glm::vec2{up}), up.z));
    const float stands = f.stands * pose.scale;
    s.height           = stands > 1.f ? bodyHeight(s.part, s.count) / stands : 0.f;
    const float down   = za::clamp(vr_ragbody_down.value, 0.f, 0.95f);
    const float t      = za::clamp((s.height - down) / za::max(vr_ragbody_up.value - down, 0.05f), 0.f, 1.f);
    s.upright          = t * t * (3.f - 2.f * t);
    return s;
}

Column column(const float* origin, const float* mins, const float* maxs)
{
    Column c;
    c.at     = glm::vec2{origin[0] + 0.5f * (mins[0] + maxs[0]), origin[1] + 0.5f * (mins[1] + maxs[1])};
    c.radius = 0.5f * za::min(maxs[0] - mins[0], maxs[1] - mins[1]);
    c.bottom = origin[2] + mins[2];
    c.top    = origin[2] + maxs[2];
    return c;
}

bool near(const Shape& s, const float* start, const float* mins, const float* maxs, const float* end)
{
    const float past = za::max(vr_ragbody_margin.value, 0.f) + 1.f;
    for (int i = 0; i < 2; i++)
    {
        if (za::max(start[i], end[i]) + maxs[i] + past < s.lo[i] || za::min(start[i], end[i]) + mins[i] - past > s.hi[i])
        {
            return false;
        }
    }
    return s.upright > 0.f;
}

bool clip(const Shape& s, const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace)
{
    ZA_MEMSET(&trace, 0, sizeof(trace));
    trace.fraction = 1.f;
    trace.inopen   = true;
    VectorCopy(end, trace.endpos);
    const Column    c = column(start, mins, maxs);
    const glm::vec2 d{end[0] - start[0], end[1] - start[1]};
    const float     len = glm::length(d);
    if (s.upright < 0.01f || len <= 1e-5f)
    {
        return false; // (down, or a move straight up or down: never a floor)
    }
    float     best = 1.f;
    glm::vec2 normal{0.f};
    for (int k = 0; k < s.count; k++)
    {
        const Part& p = s.part[static_cast<za::SizeT>(k)];
        glm::vec2   a, b;
        if (!beside(p, c, a, b))
        {
            continue;
        }
        const float     whole = (p.radius + c.radius + vr_ragbody_margin.value) * s.upright;
        const glm::vec2 out   = c.at - nearestOn(a, b, c.at);
        const float     dist  = glm::length(out);
        if (dist <= whole + backOff)
        {
            // In it, or at it: out of it and along it, never deeper. (At its very middle: any way.)
            if (dist > 0.01f && glm::dot(d, out) < -inward * dist)
            {
                best   = 0.f;
                normal = out / dist;
                break;
            }
            continue;
        }
        const float t = meetsLine(c.at, d, a, b, whole);
        if (t < best)
        {
            const glm::vec2 at = c.at + d * t;
            const glm::vec2 n  = at - nearestOn(a, b, at);
            const float     l  = glm::length(n);
            if (l > 1e-4f)
            {
                normal           = n / l;
                const float into = -glm::dot(d, normal);
                best             = za::max(t - backOff / za::max(into, 1e-3f), 0.f);
            }
        }
    }
    if (best >= 1.f)
    {
        return false;
    }
    trace.fraction = best;
    for (int i = 0; i < 3; i++)
    {
        trace.endpos[i] = start[i] + (end[i] - start[i]) * best;
    }
    trace.plane.normal[0] = normal.x;
    trace.plane.normal[1] = normal.y;
    trace.plane.normal[2] = 0.f;
    trace.plane.dist      = normal.x * trace.endpos[0] + normal.y * trace.endpos[1];
    return true;
}

float overlap(const Part& p, const Column& c, glm::vec2& out)
{
    glm::vec2 a, b;
    out = glm::vec2{0.f};
    if (!beside(p, c, a, b))
    {
        return apart;
    }
    const glm::vec2 off  = c.at - nearestOn(a, b, c.at);
    const float     dist = glm::length(off);
    out                  = dist > 0.01f ? off / dist : glm::vec2{0.f};
    return p.radius + c.radius - dist;
}

float depth(const Shape& s, const Column& c, glm::vec2& out)
{
    float most = apart;
    out        = glm::vec2{0.f};
    for (int k = 0; k < s.count; k++)
    {
        glm::vec2   way;
        const float in = overlap(s.part[static_cast<za::SizeT>(k)], c, way);
        if (in > most)
        {
            most = in;
            out  = way;
        }
    }
    return most;
}

} // namespace qvr::ragbody
