// vr_box3d_ahead.cpp -- see vr_box3d_ahead.hpp.

#include "vr_box3d_ahead.hpp"
#include "vr_process.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <box3d/collision.h>

namespace box3d::ahead
{
namespace
{
struct Store
{
    za::AtomicMutex  lock;
    float            m2u{0.f};
    za::Vector<Hull> made;
};
qvr::mem::Process<Store> store;

struct LineSpan
{
    glm::dvec3 base{0.0};
    double     from{-1e300}, to{1e300};
};

// corners' test (0.01 out at most) for a whole line, looser by far more than its points' rounding (0.02 at the least
// determinant it takes, on a map's scale): no corner it would find lies outside.
constexpr double cornerSlack = 0.01 + 0.05;

// The line planes `i` and `j` meet in; `dir`: their normals' cross product.
[[nodiscard]] LineSpan clippedLine(za::Span<const HalfSpace> planes, za::SizeT i, za::SizeT j, const glm::dvec3& dir)
{
    LineSpan s;
    s.base = (glm::cross(planes[j].n, dir) * planes[i].d + glm::cross(dir, planes[i].n) * planes[j].d) / glm::dot(dir, dir);
    for (const HalfSpace& h : planes)
    {
        const double along = glm::dot(dir, h.n);
        const double room  = h.d + cornerSlack - glm::dot(h.n, s.base);
        if (along > 1e-9)
        {
            s.to = za::min(s.to, room / along);
        }
        else if (along < -1e-9)
        {
            s.from = za::max(s.from, room / along);
        }
        else if (room < 0.0)
        {
            s.to   = -1e300; // (parallel to it, outside)
            s.from = 1e300;
        }
        if (s.from > s.to)
        {
            break;
        }
    }
    return s;
}
} // namespace

// The convex piece's corners: where three planes meet inside all the others. Each two planes' line is clipped by all of
// them first (fightsync, 2026-12-23): most miss the piece, and the rest meet it in two points, so few third planes are
// left to try. Every third plane was tried for every two: a brush entity of many planes switched on in ad_tears' fight
// stood the Quest still for 0.49 s. The points and their order are the same.
HullCorners corners(za::Span<const HalfSpace> planes, float m2u)
{
    za::SmallVector<glm::dvec3, 16> points;
    const za::SizeT                 count = planes.size();
    for (za::SizeT i = 0; i < count; i++)
    {
        for (za::SizeT j = i + 1; j < count; j++)
        {
            const glm::dvec3 ij = glm::cross(planes[i].n, planes[j].n);
            if (glm::dot(ij, ij) < 1e-12)
            {
                continue;
            }
            LineSpan span;
            if (glm::dot(ij, ij) > 1e-6) // (nearly parallel: their line isn't known well enough to clip)
            {
                span = clippedLine(planes, i, j, ij);
                if (span.from > span.to)
                {
                    continue;
                }
            }
            for (za::SizeT k = j + 1; k < count; k++)
            {
                const double det = glm::dot(ij, planes[k].n);
                if (za::abs(det) < 1e-9)
                {
                    continue;
                }
                const double at = (planes[k].d - glm::dot(planes[k].n, span.base)) / det;
                if (at < span.from || at > span.to)
                {
                    continue;
                }
                const glm::dvec3 p      = (glm::cross(planes[j].n, planes[k].n) * planes[i].d +
                                           glm::cross(planes[k].n, planes[i].n) * planes[j].d + ij * planes[k].d) /
                                          det;
                bool             inside = true;
                for (za::SizeT m = 0; m < count && inside; m++)
                {
                    inside = glm::dot(planes[m].n, p) <= planes[m].d + 0.01;
                }
                if (inside && !za::anyOf(points.begin(), points.end(), [&](const glm::dvec3& q) {
                    return glm::distance(p, q) < 0.05;
                }))
                {
                    points.pushBack(p);
                }
            }
        }
    }
    HullCorners out;
    out.reserve(points.size());
    for (const glm::dvec3& p : points)
    {
        out.pushBack(b3Vec3{static_cast<float>(p.x / m2u), static_cast<float>(p.y / m2u), static_cast<float>(p.z / m2u)});
    }
    return out;
}

[[nodiscard]] HullCorners partCorners(za::Span<const glm::dvec4> planes, float m2u)
{
    za::SmallVector<HalfSpace, 12> path;
    path.reserve(planes.size());
    for (const glm::dvec4& p : planes)
        path.pushBack({glm::dvec3{p}, p.w});
    return corners(path, m2u);
}

b3HullData* makeHull(za::Span<const glm::dvec4> planes, float m2u)
{
    const auto points = partCorners(planes, m2u);
    return points.size() >= 4 ? b3CreateHull(points.data(), static_cast<int>(points.size()), 64) : nullptr;
}

za::U64 planesKey(za::Span<const glm::dvec4> planes)
{
    za::U64 h = 1469598103934665603ull;
    for (const glm::dvec4& p : planes)
    {
        for (int i = 0; i < 4; i++)
        {
            za::U64 bits = 0;
            ZA_MEMCPY(&bits, &p[i], sizeof(bits));
            h = (h ^ bits) * 1099511628211ull;
        }
    }
    return h;
}

void begin(float m2u)
{
    const za::LockGuard guard{store.lock};
    for (const Hull& h : store.made)
    {
        b3DestroyHull(h.hull);
    }
    store.made.clear();
    store.m2u = m2u;
}

void prepare(za::Span<const glm::dvec4> planes)
{
    float m2u = 0.f;
    {
        const za::LockGuard guard{store.lock};
        m2u = store.m2u;
    }
    b3HullData* const hull = m2u > 0.f ? makeHull(planes, m2u) : nullptr;
    if (!hull)
    {
        return;
    }
    const za::LockGuard guard{store.lock};
    if (store.m2u == m2u)
    {
        store.made.pushBack({planesKey(planes), hull});
    }
    else
    {
        b3DestroyHull(hull); // (another world since)
    }
}

bool take(za::Vector<Hull>& out)
{
    const za::LockGuard guard{store.lock};
    out = ZA_MOVE(store.made);
    store.made.clear();
    return !out.empty();
}

} // namespace box3d::ahead
