// vr_polyclip.hpp -- convex polygons clipped by axis planes and boxes (Sutherland-Hodgman), in double: the carved
// world's meshes less its boxes (Box3D's level, vr_box3d_carve.cpp; the acoustics' scene, vr_audiocarve.cpp) and cut
// into cells. Any thread.
#pragma once

#include <glm/vec3.hpp>
#include <glm/common.hpp>

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::polyclip
{

// (units) a polygon this near a box meets it; the clipped parts thinner than this are dropped
constexpr double touch = 1e-3;

// A convex polygon, its vertices in order (16 at most: a triangle clipped by a box's six sides stays within).
struct Poly
{
    za::Array<glm::dvec3, 16> p{};
    int                       n{0};
};

// Whether the polygon's bounds meet the box lo..hi by more than `touch`.
[[nodiscard]] inline bool meets(const Poly& poly, const glm::dvec3& lo, const glm::dvec3& hi)
{
    glm::dvec3 a{1e30}, b{-1e30};
    for (int i = 0; i < poly.n; i++)
    {
        a = glm::min(a, poly.p[static_cast<za::SizeT>(i)]);
        b = glm::max(b, poly.p[static_cast<za::SizeT>(i)]);
    }
    return a.x < hi.x - touch && b.x > lo.x + touch && a.y < hi.y - touch && b.y > lo.y + touch && a.z < hi.z - touch &&
           b.z > lo.z + touch;
}

// `in` split by the plane axis = at: the part on the side `sign` (+1: above) into `out` (Sutherland-Hodgman; the
// vertices' order kept, so the winding is). A vertex on the plane is on both sides.
inline void clipSide(const Poly& in, int axis, double at, double sign, Poly& out)
{
    out.n = 0;
    for (int i = 0; i < in.n; i++)
    {
        const glm::dvec3& a  = in.p[static_cast<za::SizeT>(i)];
        const glm::dvec3& b  = in.p[static_cast<za::SizeT>((i + 1) % in.n)];
        const double      da = (a[axis] - at) * sign, db = (b[axis] - at) * sign;
        if (da >= 0.0 && out.n < 16)
        {
            out.p[static_cast<za::SizeT>(out.n++)] = a;
        }
        if (((da > 0.0 && db < 0.0) || (da < 0.0 && db > 0.0)) && out.n < 16)
        {
            // (the same point from either triangle sharing the edge: from its lower end, by the coordinates)
            const bool        ab = a.x < b.x || (a.x == b.x && (a.y < b.y || (a.y == b.y && a.z < b.z)));
            const glm::dvec3& p  = ab ? a : b;
            const glm::dvec3& q  = ab ? b : a;
            const double      t  = (at - p[axis]) / (q[axis] - p[axis]);
            glm::dvec3        x  = p + (q - p) * t;
            x[axis]              = at;
            out.p[static_cast<za::SizeT>(out.n++)] = x;
        }
    }
}

// The parts of `in` outside the box lo..hi appended to `out` (at most six: each side's slab peeled off in turn). A part
// on a side's plane (a face the box only touches) is kept.
inline void subtractBox(const Poly& in, const glm::dvec3& lo, const glm::dvec3& hi, za::Vector<Poly>& out)
{
    Poly rest = in, part, inner;
    for (int side = 0; side < 6 && rest.n >= 3; side++)
    {
        const int    axis = side / 2;
        const bool   high = side & 1;
        const double at   = high ? hi[axis] : lo[axis];
        clipSide(rest, axis, at, high ? 1.0 : -1.0, part); // outside this side
        if (part.n >= 3)
        {
            out.pushBack(part);
        }
        clipSide(rest, axis, at, high ? -1.0 : 1.0, inner); // inside it: on to the next side
        rest = inner;
    }
}

// The part of `in` inside the box lo..hi into `out` (fewer than 3 vertices: none).
inline void clipToBox(const Poly& in, const glm::dvec3& lo, const glm::dvec3& hi, Poly& out)
{
    Poly rest = in;
    for (int side = 0; side < 6 && rest.n >= 3; side++)
    {
        const int  axis = side / 2;
        const bool high = side & 1;
        clipSide(rest, axis, high ? hi[axis] : lo[axis], high ? -1.0 : 1.0, out);
        rest = out;
    }
    out = rest;
}

} // namespace qvr::polyclip
