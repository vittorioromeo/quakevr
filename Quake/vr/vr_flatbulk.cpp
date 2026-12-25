// vr_flatbulk.cpp -- see vr_flatbulk.hpp.

#include "vr_flatbulk.hpp"

#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "tunables/vr_tunables_flat.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::flatbulk
{

namespace
{

constexpr float nearest = 1.f; // units before the eye
// The view's middle: this much of it each way (a third, and a little for the hands' sway); of a jointed limb, whose
// loose end swings and bends from where it is straight, more.
constexpr float middleOf = 0.36f, middleLoose = 0.5f;

struct Shape // a convex one on the screen (-1..1 both ways)
{
    glm::vec2 p[96];
    int       n{0};
};

[[nodiscard]] float across(const glm::vec2& a, const glm::vec2& b, const glm::vec2& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

[[nodiscard]] float areaOf(const Shape& s)
{
    float twice = 0.f;
    for (int i = 0; i < s.n; i++)
    {
        const glm::vec2 &a = s.p[i], &b = s.p[(i + 1) % s.n];
        twice += a.x * b.y - b.x * a.y;
    }
    return za::fabs(twice) * 0.5f;
}

// `s` cut to the square of half side `half`.
[[nodiscard]] Shape cutTo(Shape s, float half)
{
    for (int side = 0; side < 4; side++)
    {
        const int   k    = side & 1;
        const float sign = side < 2 ? 1.f : -1.f;
        Shape       out;
        for (int i = 0; i < s.n; i++)
        {
            const glm::vec2 &a = s.p[i], &b = s.p[(i + 1) % s.n];
            const float      u = half - sign * a[k], v = half - sign * b[k];
            if (u >= 0.f)
            {
                out.p[out.n++] = a;
            }
            if ((u >= 0.f) != (v >= 0.f))
            {
                out.p[out.n++] = a + (b - a) * (u / (u - v));
            }
        }
        s = out;
    }
    return s;
}

struct Cover
{
    float all{0.f}, middle{0.f}; // shares of the view, and of its middle third both ways
};

// What the thing covers with the hand at `at`, turned `axes`.
[[nodiscard]] Cover coverOf(const Fit&                   fit,
                            const za::Vector<glm::vec3>& outer,
                            const glm::vec3&             at,
                            const glm::mat3&             axes,
                            float                        mid = middleOf)
{
    za::Array<glm::vec3, 32>     eye{};
    const int                    count = static_cast<int>(za::min(outer.size(), eye.size()));
    za::Array<glm::vec2, 32 * 5> seen{};
    int                          n   = 0;
    const auto                   put = [&](const glm::vec3& p)
    {
        if (n < static_cast<int>(seen.size()))
        {
            seen[static_cast<za::SizeT>(n++)] = {-p.y / (p.x * fit.lens.x), p.z / (p.x * fit.lens.y)};
        }
    };
    for (int i = 0; i < count; i++)
    {
        const auto k = static_cast<za::SizeT>(i);
        eye[k]       = at + axes * (fit.origin + fit.turn * outer[k]);
        if (eye[k].x >= nearest)
        {
            put(eye[k]);
        }
    }
    for (int i = 0; i < count; i++) // (some of it behind the eye: where the lines to that leave the view)
    {
        const glm::vec3& a = eye[static_cast<za::SizeT>(i)];
        for (int j = 0; a.x < nearest && j < count; j++)
        {
            const glm::vec3& b = eye[static_cast<za::SizeT>(j)];
            if (b.x > nearest)
            {
                put(a + (b - a) * ((nearest - a.x) / (b.x - a.x)));
            }
        }
    }
    if (n < 3)
    {
        return {};
    }
    // The convex hull round them.
    za::quickSort(seen.begin(), seen.begin() + n, [](const glm::vec2& a, const glm::vec2& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    Shape hull;
    for (int pass = 0; pass < 2; pass++)
    {
        const int from = hull.n;
        for (int i = 0; i < n; i++)
        {
            const glm::vec2& p = seen[static_cast<za::SizeT>(pass == 0 ? i : n - 1 - i)];
            while (hull.n >= from + 2 && across(hull.p[hull.n - 2], hull.p[hull.n - 1], p) <= 0.f)
            {
                hull.n--;
            }
            if (hull.n < 80)
            {
                hull.p[hull.n++] = p;
            }
        }
        hull.n--; // (the other pass begins with it)
    }
    return {areaOf(cutTo(hull, 1.f)) / 4.f, areaOf(cutTo(hull, mid)) / (4.f * mid * mid)};
}

[[nodiscard]] glm::mat3 turned(float pitch, float yaw)
{
    glm::vec3 f, r, u;
    hands::angleVectors(glm::vec3{pitch, yaw, 0.f}, f, r, u);
    return glm::mat3{f, -r, u};
}

} // namespace

bool fits(const Fit& fit, int ent, const glm::vec3& origin, const glm::mat3& turn, const glm::vec2& lens)
{
    return fit.ent == ent && glm::distance(fit.origin, origin) < 0.25f && glm::dot(fit.turn[0], turn[0]) > 0.9995f &&
           glm::dot(fit.turn[2], turn[2]) > 0.9995f && glm::distance(fit.lens, lens) < 0.01f;
}

void solve(Fit&                         fit,
           const za::Vector<glm::vec3>& outer,
           const za::Vector<glm::vec3>& held,
           const glm::vec3&             shoulder,
           float                        span,
           float                        side)
{
    using flatplay::poseNum;
    const float most  = za::clamp(vr_flat_bulk_share.value, 5.f, 100.f) * 0.01f;
    const auto  place = [&](float fwd, float out, float down) { return glm::vec3{fwd, -side * out, -down} * span; };

    bool loose = outer.size() != held.size();
    for (za::SizeT i = 0; !loose && i < outer.size(); i++)
    {
        loose = outer[i] != held[i];
    }

    // In the fist's guard, as any prop: small enough, it stays there.
    const Cover guard = coverOf(fit,
                                outer,
                                shoulder +
                                    place(poseNum(vr_flat_guard_fwd), poseNum(vr_flat_guard_out), poseNum(vr_flat_guard_down)),
                                turned(poseNum(vr_flat_guard_pitch), 0.f));
    fit.on = guard.middle > 0.002f || guard.all > most * 0.4f;
    if (!fit.on)
    {
        return;
    }

    // Else the place and turn nearest the wanted one that leave the middle free and cover little: the nearer first by
    // cost, so most of them are never measured.
    const glm::vec3 wanted{vr_flat_bulk_fwd.value, vr_flat_bulk_out.value, vr_flat_bulk_down.value};
    const float     pitch0 = vr_flat_bulk_pitch.value, yaw0 = vr_flat_bulk_yaw.value;
    struct Try
    {
        float     off; // how far from the wanted one
        glm::vec3 share;
        float     pitch, yaw;
    };
    za::Vector<Try> tries;
    for (const float down : {0.f, 0.15f, 0.3f, 0.45f, 0.6f, 0.75f})
    {
        for (const float out : {0.f, 0.15f, 0.3f, 0.45f, 0.6f})
        {
            for (const float fwd : {0.7f, 0.55f, 0.4f, 0.25f})
            {
                const glm::vec3 share{fwd, out, down};
                for (const float pitch : {0.f, 20.f, -20.f, 40.f})
                {
                    for (const float yaw : {0.f, 20.f, -20.f, 40.f})
                    {
                        if (glm::length(share) <= 0.95f) // (within the arm)
                        {
                            tries.pushBack({glm::distance(share, wanted) + za::fabs(pitch) / 90.f + za::fabs(yaw) / 120.f,
                                            share,
                                            pitch,
                                            yaw});
                        }
                    }
                }
            }
        }
    }
    za::quickSort(tries.begin(), tries.end(), [](const Try& a, const Try& b) { return a.off < b.off; });
    float best = 1e30f;
    for (const Try& t : tries)
    {
        if (t.off >= best)
        {
            break;
        }
        const glm::vec3 at   = shoulder + place(t.share.x, t.share.y, t.share.z);
        const glm::mat3 axes = turned(pitch0 + t.pitch, -side * (yaw0 + t.yaw));
        // (what is in the hand seen a little: gone from the view, he holds nothing)
        float cost = t.off + 25.f * za::max(0.f, 0.05f - coverOf(fit, held, at, axes).all);
        if (cost >= best)
        {
            continue;
        }
        const Cover c = coverOf(fit, outer, at, axes, loose ? middleLoose : middleOf);
        cost += 8.f * c.middle + 10.f * za::max(0.f, c.all - most);
        if (cost < best)
        {
            best     = cost;
            fit.at   = at;
            fit.axes = axes;
        }
    }
}

} // namespace qvr::flatbulk
