// vr_flatbulk.cpp -- see vr_flatbulk.hpp.

#include "vr_flatbulk.hpp"
#include "vr_seat.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Math/Tan.hpp"
#include <glm/trigonometric.hpp>

#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_tracy.h"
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
        const glm::vec2 &a = s.p[i], &b = s.p[i + 1 < s.n ? i + 1 : 0];
        twice += a.x * b.y - b.x * a.y;
    }
    return za::fabs(twice) * 0.5f;
}

// The area of what `whole` has within the square of half side `half`.
[[nodiscard]] float areaWithin(const Shape& whole, float half)
{
    Shape        cut[2];
    const Shape* s = &whole;
    for (int side = 0; side < 4; side++)
    {
        const int   k    = side & 1;
        const float sign = side < 2 ? 1.f : -1.f;
        bool        over = false; // (most sides cut nothing)
        for (int i = 0; !over && i < s->n; i++)
        {
            over = half - sign * s->p[i][k] < 0.f;
        }
        if (!over)
        {
            continue;
        }
        Shape& out = cut[s == cut ? 1 : 0];
        out.n      = 0;
        for (int i = 0; i < s->n; i++)
        {
            const glm::vec2 &a = s->p[i], &b = s->p[i + 1 < s->n ? i + 1 : 0];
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
        s = &out;
    }
    return areaOf(*s);
}

jobs::Site boundsSite{"flat: a big held thing's places"}; // seat-shared: a parallelFor site's counters (vr_jobs_sites)

// A thing's outermost points in the hand's own axes.
struct Try
{
    float     off; // how far from the wanted one
    glm::vec3 share;
    int       turn;       // of `turns`
    float     dear{0.f};  // what its corners alone cost for what they cover
    float     least{0.f}; // and all of it at the least
};
struct Candidates
{
    glm::vec3                              wanted{};
    za::InPlaceVector<Try, 6 * 5 * 4 * 16> tries;
    auto                                   members()
    {
        return mem::list(wanted, tries);
    }
};
// The ordering is independent of geometry, hand, view and reach. Each solve
// overwrites the scores it uses and joins its workers before the next seat.
mem::Cache<Candidates> grabCandidates{"flat grab candidates", mem::MapChange}; // seat-shared

struct Points
{
    za::Array<glm::vec3, held::outlineCapacity> p{};
    int                                         n{0};
};

[[nodiscard]] Points inHand(const Fit& fit, const held::Outline& outer)
{
    Points out;
    out.n = static_cast<int>(za::min(outer.size(), out.p.size()));
    for (za::SizeT i = 0; i < static_cast<za::SizeT>(out.n); i++)
    {
        out.p[i] = fit.origin + fit.turn * outer[i];
    }
    return out;
}

// Those of them furthest to the 8 corners of a box: their outline is never more than the whole thing's.
[[nodiscard]] Points corners(const Points& of)
{
    Points out;
    for (int c = 0; c < 8 && of.n > 0; c++)
    {
        const glm::vec3 to{c & 1 ? 1.f : -1.f, c & 2 ? 1.f : -1.f, c & 4 ? 1.f : -1.f};
        za::SizeT       far = 0;
        for (za::SizeT i = 1; i < static_cast<za::SizeT>(of.n); i++)
        {
            far = glm::dot(of.p[i], to) > glm::dot(of.p[far], to) ? i : far;
        }
        out.p[static_cast<za::SizeT>(out.n++)] = of.p[far];
    }
    return out;
}

[[nodiscard]] Points turnedBy(const glm::mat3& axes, Points points)
{
    for (za::SizeT i = 0; i < static_cast<za::SizeT>(points.n); i++)
    {
        points.p[i] = axes * points.p[i];
    }
    return points;
}

// Their outline on the screen (they turned as the hand is) with the hand at `at`.
[[nodiscard]] Shape outlineOf(const Points& points, const glm::vec2& lens, const glm::vec3& at)
{
    za::Array<glm::vec3, held::outlineCapacity> eye;
    // With f points in front we emit f + f*(N-f) candidates, at most
    // floor((N+1)^2/4). Dropping a late intersection changes the silhouette.
    constexpr int                         side = held::outlineCapacity + 1;
    za::Array<glm::vec2, side * side / 4> seen;
    const int                             count = points.n;
    int                                   n     = 0;
    const auto                            put   = [&](const glm::vec3& p)
    {
        if (n < static_cast<int>(seen.size()))
        {
            seen[static_cast<za::SizeT>(n++)] = {-p.y / (p.x * lens.x), p.z / (p.x * lens.y)};
        }
    };
    for (int i = 0; i < count; i++)
    {
        const auto k = static_cast<za::SizeT>(i);
        eye[k]       = at + points.p[k];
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
    Shape hull;
    if (n < 3)
    {
        return hull;
    }
    // The convex hull round them: those inside the four outermost ones' first dropped, so few are sorted.
    if (n > 8)
    {
        za::SizeT end[4]{};
        for (za::SizeT i = 1; i < static_cast<za::SizeT>(n); i++)
        {
            end[0] = seen[i].x < seen[end[0]].x ? i : end[0];
            end[1] = seen[i].y < seen[end[1]].y ? i : end[1];
            end[2] = seen[i].x > seen[end[2]].x ? i : end[2];
            end[3] = seen[i].y > seen[end[3]].y ? i : end[3];
        }
        const glm::vec2 q[4] = {seen[end[0]], seen[end[1]], seen[end[2]], seen[end[3]]};
        // (well inside: no rounding decides it)
        const float slack = 1e-4f * (q[2].x - q[0].x) * (q[3].y - q[1].y);
        int         kept  = 0;
        for (int i = 0; i < n; i++)
        {
            const glm::vec2 p = seen[static_cast<za::SizeT>(i)];
            if (!(across(q[0], q[1], p) > slack && across(q[1], q[2], p) > slack && across(q[2], q[3], p) > slack &&
                  across(q[3], q[0], p) > slack))
            {
                seen[static_cast<za::SizeT>(kept++)] = p;
            }
        }
        n = kept;
    }
    za::quickSort(seen.begin(), seen.begin() + n, [](const glm::vec2& a, const glm::vec2& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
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
    return hull;
}

// The share of the view (its middle `mid` both ways) an outline covers.
[[nodiscard]] float shareOf(const Shape& outline, float mid = 1.f)
{
    return outline.n ? areaWithin(outline, mid) / (4.f * mid * mid) : 0.f;
}

// At most this share of the view is covered by them: the upright box round them on the screen (nothing sorted or cut).
[[nodiscard]] float mostOf(const Points& points, const glm::vec2& lens, const glm::vec3& at)
{
    glm::vec2 lo{1e30f}, hi{-1e30f};
    glm::vec3 low{1e30f}, high{-1e30f}; // (before the eye's own plane)
    for (za::SizeT i = 0; i < static_cast<za::SizeT>(points.n); i++)
    {
        const glm::vec3 eye = at + points.p[i];
        low                 = glm::min(low, eye);
        high                = glm::max(high, eye);
        if (eye.x >= nearest)
        {
            const float     to = 1.f / eye.x;
            const glm::vec2 p{-eye.y * to, eye.z * to};
            lo = glm::min(lo, p);
            hi = glm::max(hi, p);
        }
    }
    if (high.x < nearest)
    {
        return 0.f;
    }
    if (low.x < nearest) // (some behind the eye: the lines to it leave the view somewhere between the ends)
    {
        lo = glm::min(lo, glm::vec2{-high.y, low.z} / nearest);
        hi = glm::max(hi, glm::vec2{-low.y, high.z} / nearest);
    }
    const glm::vec2 seen = glm::max(glm::min(hi / lens, glm::vec2{1.f}) - glm::max(lo / lens, glm::vec2{-1.f}),
                                    glm::vec2{0.f});
    return seen.x * seen.y * 0.25f;
}

[[nodiscard]] glm::mat3 turned(float pitch, float yaw)
{
    glm::vec3 f, r, u;
    hands::angleVectors(glm::vec3{pitch, yaw, 0.f}, f, r, u);
    return glm::mat3{f, -r, u};
}

} // namespace

// The current seat's last rendered projection includes its tile, zoom and status bar.
glm::vec2 viewLens()
{
    const auto& view = seat::projection();
    return {za::tan(glm::radians(view.fov_x) * 0.5f), za::tan(glm::radians(view.fov_y) * 0.5f)};
}

Settings settings()
{
    using flatplay::poseNum;
    return {{poseNum(vr_flat_guard_fwd), poseNum(vr_flat_guard_out), poseNum(vr_flat_guard_down)},
            {vr_flat_bulk_fwd.value, vr_flat_bulk_out.value, vr_flat_bulk_down.value},
            poseNum(vr_flat_guard_pitch),
            vr_flat_bulk_pitch.value,
            vr_flat_bulk_yaw.value,
            vr_flat_bulk_share.value,
            flatplay::armReach()};
}

bool fits(const Fit&           fit,
          int                  ent,
          const glm::vec3&     origin,
          const glm::mat3&     turn,
          const glm::vec2&     lens,
          const held::DrawnAs& shape,
          const Settings&      options,
          const glm::vec3&     shoulder)
{
    return fit.ent == ent && fit.shape == shape && fit.options == options &&
           glm::distance(fit.shoulder, shoulder) < 0.25f && glm::distance(fit.origin, origin) < 0.25f &&
           glm::dot(fit.turn[0], turn[0]) > 0.9995f && glm::dot(fit.turn[2], turn[2]) > 0.9995f &&
           glm::distance(fit.lens, lens) < 0.01f;
}

void solve(Fit& fit, const held::Outline& outer, const held::Outline& held, float side)
{
    QVR_TRACY_SCOPE(tracyScope, "flat: a big held thing's place");
    const Settings& opt      = fit.options;
    const glm::vec3 shoulder = fit.shoulder;
    const float     span     = opt.reach;
    const float     most     = za::clamp(opt.share, 5.f, 100.f) * 0.01f;
    const auto      place = [&](float fwd, float out, float down) { return glm::vec3{fwd, -side * out, -down} * span; };

    bool loose = outer.size() != held.size();
    for (za::SizeT i = 0; !loose && i < outer.size(); i++)
    {
        loose = outer[i] != held[i];
    }

    // In the fist's guard, as any prop: small enough, it stays there.
    const Points whole = inHand(fit, outer);
    const Shape  guard = outlineOf(turnedBy(turned(opt.guardPitch, 0.f), whole),
                                   fit.lens,
                                   shoulder + place(opt.guard.x, opt.guard.y, opt.guard.z));
    fit.on             = shareOf(guard, middleOf) > 0.002f || shareOf(guard) > most * 0.4f;
    if (!fit.on)
    {
        return;
    }

    // Else the place and turn nearest the wanted one that leave the middle free and cover little: the nearer first, so
    // the far ones are never measured.
    const glm::vec3 wanted = opt.wanted;
    const float     pitch0 = opt.pitch, yaw0 = opt.yaw;
    constexpr float leans[] = {0.f, 20.f, -20.f, 40.f};
    struct Turn
    {
        glm::mat3 axes;
        Points whole, held, few; // the thing's, those of its part in the hand (a jointed one's), and `whole`'s corners
    };
    za::Array<Turn, 16> turns;
    const Points        part = loose ? inHand(fit, held) : Points{};
    for (int i = 0; i < 16; i++)
    {
        Turn& t = turns[static_cast<za::SizeT>(i)];
        t.axes  = turned(pitch0 + leans[i / 4], -side * (yaw0 + leans[i % 4]));
        t.whole = turnedBy(t.axes, whole);
        t.held  = turnedBy(t.axes, part);
        t.few   = corners(t.whole);
    }
    auto& tries = grabCandidates.tries;
    if (tries.empty() || grabCandidates.wanted != wanted)
    {
        grabCandidates.wanted = wanted;
        tries.clear();
        for (const float down : {0.f, 0.15f, 0.3f, 0.45f, 0.6f, 0.75f})
        {
            for (const float out : {0.f, 0.15f, 0.3f, 0.45f, 0.6f})
            {
                for (const float fwd : {0.7f, 0.55f, 0.4f, 0.25f})
                {
                    const glm::vec3 share{fwd, out, down};
                    for (int i = 0; i < 16 && glm::length(share) <= 0.95f; i++) // (within the arm)
                    {
                        tries.pushBack(
                            {glm::distance(share, wanted) + za::fabs(leans[i / 4]) / 90.f + za::fabs(leans[i % 4]) / 120.f,
                             share,
                             i});
                    }
                }
            }
        }
        za::quickSort(tries.begin(), tries.end(), [](const Try& a, const Try& b) { return a.off < b.off; });
    }
    const float mid  = loose ? middleLoose : middleOf;
    const auto  at   = [&](const Try& t) { return shoulder + place(t.share.x, t.share.y, t.share.z); };
    const auto  dear = [&](const Shape& o) { return 8.f * shareOf(o, mid) + 10.f * za::max(0.f, shareOf(o) - most); };
    // (what is in the hand seen a little: gone from the view, he holds nothing)
    const auto gone = [](float shown) { return 25.f * za::max(0.f, 0.05f - shown); };
    // Of each lot, the nearest first: what they cost at the least (what the thing's corners alone cover, and the square
    // round what is in the hand), then only those that could be the best measured in full, the likeliest first. Of two
    // as good the one nearer the wanted one.
    constexpr int           lot = 128, lotMost = 512; // (the first, most often the last; the rest shared with the pool)
    constexpr float         slack = 0.001f;           // (rounding)
    const int               count = static_cast<int>(tries.size());
    const auto              tryOf = [&](int i) -> Try& { return tries[static_cast<za::SizeT>(i)]; };
    float                   best  = 1e30f;
    int                     won   = 0;
    za::Array<int, lotMost> order;
    for (int from = 0, size = lot; from < count && tryOf(from).off < best; from += size, size = lotMost)
    {
        int end = from;
        while (end < za::min(from + size, count) && tryOf(end).off < best)
        {
            end++;
        }
        const auto atLeast = [&](za::SizeT begin, za::SizeT stop) // (each its own try; `best` as the lot began)
        {
            for (za::SizeT k = begin; k < stop; k++)
            {
                Try&        t    = tryOf(from + static_cast<int>(k));
                const Turn& turn = turns[static_cast<za::SizeT>(t.turn)];
                t.least          = t.off + gone(mostOf(loose ? turn.held : turn.whole, fit.lens, at(t))) - slack;
                if (t.least <= best)
                {
                    t.dear = dear(outlineOf(turn.few, fit.lens, at(t)));
                    t.least += t.dear;
                }
            }
        };
        jobs::parallelFor(boundsSite, static_cast<za::SizeT>(end - from), 32, atLeast, size > lot);
        int n = 0;
        for (int i = from; i < end; i++)
        {
            order[static_cast<za::SizeT>(n)] = i;
            n += tryOf(i).least <= best;
        }
        za::quickSort(order.begin(), order.begin() + n, [&](int a, int b) { return tryOf(a).least < tryOf(b).least; });
        for (int k = 0; k < n && tryOf(order[static_cast<za::SizeT>(k)]).least <= best; k++)
        {
            const int   i    = order[static_cast<za::SizeT>(k)];
            const Try&  t    = tryOf(i);
            const Turn& turn = turns[static_cast<za::SizeT>(t.turn)];
            Shape       seen;
            float       cost = t.off;
            if (loose)
            {
                cost += gone(shareOf(outlineOf(turn.held, fit.lens, at(t))));
                if (cost + t.dear - slack > best)
                {
                    continue;
                }
                seen = outlineOf(turn.whole, fit.lens, at(t));
            }
            else
            {
                seen = outlineOf(turn.whole, fit.lens, at(t));
                cost += gone(shareOf(seen));
            }
            cost += dear(seen);
            if (cost < best || (cost == best && i < won))
            {
                best = cost;
                won  = i;
            }
        }
    }
    fit.at   = at(tryOf(won));
    fit.axes = turns[static_cast<za::SizeT>(tryOf(won).turn)].axes;
}

#ifndef QVR_NO_TESTS
bool projectionOrderTest()
{
    // This 26-point sphere straddles the near plane. The old 160-candidate
    // limit discarded an extreme edge in just one of these two orders.
    const glm::vec3 x = glm::normalize(glm::vec3{1.f, -3.f, 2.f});
    const glm::vec3 y = glm::normalize(glm::cross(glm::vec3{0.f, 0.f, 1.f}, x));
    const glm::vec3 z = glm::cross(x, y);
    Points          forward, reverse;
    for (int i = 0; i < 27; ++i)
    {
        if (i == 13)
            continue;
        const glm::vec3 v = glm::normalize(glm::vec3(i % 3 - 1, i / 3 % 3 - 1, i / 9 - 1)) * 3.f;
        const glm::vec3 point{glm::dot(v, x), glm::dot(v, y), glm::dot(v, z)};
        forward.p[static_cast<za::SizeT>(forward.n++)]      = point;
        reverse.p[static_cast<za::SizeT>(25 - reverse.n++)] = point;
    }
    const auto  share = [](const Points& p) { return shareOf(outlineOf(p, glm::vec2{1.f}, {1.f, -1.f, -2.f})); };
    const float area  = share(forward);
    return za::fabs(area - 0.763872f) < 0.0001f && za::fabs(area - share(reverse)) < 0.0001f;
}
#endif
} // namespace qvr::flatbulk
