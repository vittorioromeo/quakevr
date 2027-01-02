// vr_deform.cpp -- the Red Faction-like world-deformation experiment (path 1; vr_deform.hpp). Destructible
// geometry is fine `func_qvr_brush` chunks (vr_brushes.hpp): vr_test_chunkwall raises a wall out of them, and the
// vr_test_carve_* commands subtract a shape (sphere, capsule, cylinder) from the chunks near the crosshair.
// Removing a chunk drops its entity, and with it its collision, its reserved-slot draw and its baked light
// (vr_brushes.hpp: an id is reused after its brush goes), so the hole is real -- walkable and shootable -- and
// visible, and the neighbours relight through it (M2 falls out of the brush-light machinery). The navmesh (M3) and
// vis (M4) come later. docs/vr-port/DEFORMATION.md.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "edict.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "strl_fn.h"
#include "sys.h"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "vr_brushes.hpp"
#include "vr_jobs.hpp"
#include "vr_trace_server.hpp"
#include "vr_progs.hpp"
#include "vr_geomod.hpp"
#include "vr_blastkinds.hpp"
#include "vr_geomod_net.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_hull.hpp"
#include "vr_crosshair.hpp"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_worldcells.hpp"

namespace qvr::deform
{
namespace
{

[[nodiscard]] bool serverReady()
{
    if (!sv.active || !sv.worldmodel)
    {
        Con_Printf("deform: no local game (host one, or play single-player)\n");
        return false;
    }
    return true;
}

// ... and the destructible world on (vr_geomod; the carve commands refuse while it is off, saying how to turn it on).
[[nodiscard]] bool carveReady()
{
    if (!geomod::enabled())
    {
        Con_Printf("deform: the destructible world is off (vr_geomod 0: Advanced Settings > World > Destructible World)\n");
        return false;
    }
    return serverReady();
}

// Where the player looks: the eye, and the horizontal forward (the wall and the carve face that way).
struct Aim
{
    glm::dvec3 eye{0.0};
    glm::dvec3 fwd{1.0, 0.0, 0.0};  // horizontal, unit
    glm::dvec3 side{0.0, 1.0, 0.0}; // horizontal, unit, fwd x up
};

[[nodiscard]] Aim aim(edict_t* player)
{
    Aim a;
    a.eye = glm::dvec3{player->v.origin[0] + player->v.view_ofs[0],
                       player->v.origin[1] + player->v.view_ofs[1],
                       player->v.origin[2] + player->v.view_ofs[2]};
    vec3_t f{}, r{}, u{};
    AngleVectors(player->v.angles, f, r, u);
    a.fwd = glm::dvec3{f[0], f[1], 0.0};
    if (glm::length(a.fwd) < 1e-9)
    {
        a.fwd = glm::dvec3{1.0, 0.0, 0.0};
    }
    a.fwd  = glm::normalize(a.fwd);
    a.side = glm::normalize(glm::cross(a.fwd, glm::dvec3{0.0, 0.0, 1.0}));
    return a;
}

// ---------------------------------------------------------------------------------------------------------------------
// The carve shapes. A shape is a spine (a point for a sphere, a segment for a capsule/cylinder) and a radius. The
// `reaches` test below is only the coarse filter -- which chunks the shape could touch; the hole itself is cut by the
// CSG tessellation below (the chunks are cut at the shape's faceted surface, not removed as whole cubes). (ShapeKind
// and Carve: vr_deform.hpp.)

// Does the sphere (c, r) reach the axis-aligned box lo..hi? (the closest point of the box to c, within r)
[[nodiscard]] bool sphereBox(const glm::dvec3& c, double r, const glm::dvec3& lo, const glm::dvec3& hi)
{
    const double qx = c.x < lo.x ? lo.x : (c.x > hi.x ? hi.x : c.x);
    const double qy = c.y < lo.y ? lo.y : (c.y > hi.y ? hi.y : c.y);
    const double qz = c.z < lo.z ? lo.z : (c.z > hi.z ? hi.z : c.z);
    const double dx = qx - c.x, dy = qy - c.y, dz = qz - c.z;
    return dx * dx + dy * dy + dz * dz <= r * r;
}

// Does the segment a..b meet the box lo..hi? (the slab method; t stays within 0..1)
[[nodiscard]] bool segmentBox(const glm::dvec3& a, const glm::dvec3& b, const glm::dvec3& lo, const glm::dvec3& hi)
{
    const glm::dvec3 d    = b - a;
    double           tmin = 0.0, tmax = 1.0;
    for (int i = 0; i < 3; ++i)
    {
        const double ai = a[i], di = d[i];
        if (glm::abs(di) < 1e-12)
        {
            if (ai < lo[i] || ai > hi[i])
            {
                return false;
            }
            continue;
        }
        double t1 = (lo[i] - ai) / di, t2 = (hi[i] - ai) / di;
        if (t1 > t2)
        {
            const double tmp = t1;
            t1               = t2;
            t2               = tmp;
        }
        tmin = glm::max(tmin, t1);
        tmax = glm::min(tmax, t2);
        if (tmin > tmax)
        {
            return false;
        }
    }
    return true;
}

// Does the shape reach the chunk's bounds? The sphere is exact; the capsule/cylinder test the spine segment against
// the bounds grown by the radius (conservative at the corners, fine at chunk sizes), and the cylinder also clips the
// chunk to the segment's length so its ends are flat rather than rounded.
[[nodiscard]] bool reaches(const Carve& s, const glm::dvec3& lo, const glm::dvec3& hi)
{
    if (s.kind == ShapeKind::Sphere)
    {
        return sphereBox(s.a, s.radius, lo, hi);
    }
    const glm::dvec3 grow{s.radius};
    if (!segmentBox(s.a, s.b, lo - grow, hi + grow))
    {
        return false;
    }
    if (s.kind == ShapeKind::Cylinder)
    {
        const glm::dvec3 axis = s.b - s.a;
        const double     len  = glm::length(axis);
        if (len > 1e-9)
        {
            const glm::dvec3 dir    = axis / len;
            const glm::dvec3 centre = (lo + hi) * 0.5;
            const double     t      = glm::dot(centre - s.a, dir);
            const double     ext = glm::abs(hi.x - lo.x) * glm::abs(dir.x) + glm::abs(hi.y - lo.y) * glm::abs(dir.y) +
                                   glm::abs(hi.z - lo.z) * glm::abs(dir.z);
            if (t - ext > len || t + ext < 0.0)
            {
                return false; // (past a flat end)
            }
        }
    }
    return true;
}

// The shape the crosshair meets: what the drawn crosshair is on (crosshair::target: a headset's hand's crosshair or
// gaze, flat screen's middle of the screen), along its ray. With no pose to aim from (no client here): the player's
// view along its yaw, traced to where it hits geometry (serverLine is SV_Move, so it meets the chunk brush models as
// well as the world), or 512 out in front. A capsule/cylinder lies along the ray, centred there; a sphere is that point.
[[nodiscard]] Carve carveFromView(edict_t* player, ShapeKind kind, double radius, double length)
{
    glm::dvec3 centre{0.0}, way{1.0, 0.0, 0.0};
    glm::vec3  from{}, dir{}, at{};
    if (crosshair::target(from, dir, at) && glm::length(dir) > 1e-6f)
    {
        centre = glm::dvec3{at};
        way    = glm::normalize(glm::dvec3{dir});
    }
    else
    {
        const Aim       a = aim(player);
        const glm::vec3 start{float(a.eye.x), float(a.eye.y), float(a.eye.z)};
        const glm::vec3 fwd{float(a.fwd.x), float(a.fwd.y), float(a.fwd.z)};
        const trace_t   tr = worldtrace::serverLine(start, start + fwd * 8192.0f, player);
        centre = tr.fraction < 1.f ? glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]} : a.eye + a.fwd * 512.0;
        way    = a.fwd;
    }

    Carve s;
    s.kind   = kind;
    s.radius = radius;
    if (kind == ShapeKind::Sphere)
    {
        s.a = s.b = centre;
    }
    else
    {
        s.a = centre - way * (length * 0.5);
        s.b = centre + way * (length * 0.5);
    }
    return s;
}

// The last vr_test_carve_world's shape and the point it aimed at (lastWorldCarve).
struct LastCarve
{
    bool       valid = false;
    Carve      shape;
    glm::dvec3 aim{0.0};
};
LastCarve lastCarve; // seat-shared: the console's last world carve (one server)

// ---------------------------------------------------------------------------------------------------------------------
// The smooth cut (CSG tessellation). The shape is approximated by a convex polyhedron -- its facet planes, each an
// outward unit normal and its distance (dot(x, n) <= d inside). A chunk the shape reaches is not removed whole: it is
// cut at the shape, "chunk \ shape", and that is decomposed into convex brushes (the brush system's only primitive --
// a brush is its planes, up to maxFaces). The decomposition is sequential and disjoint: walking the shape's facets,
// the part of what remains outside a facet is entirely outside the shape (a piece), and the part inside the facet goes
// on; what is left inside every facet is the hole. So a hole is the shape's own faceted surface, not cube steps.
// (FacetPlane: vr_deform.hpp.)

// The outward unit normals of an icosphere of `freq` subdivisions (20*freq^2 faces), about the origin: the
// icosahedron's faces split into a grid, each sub-triangle projected to the unit sphere. `freq` clamped 1..4.
void icosphereNormals(int freq, za::Vector<glm::dvec3>& out)
{
    if (freq < 1)
    {
        freq = 1;
    }
    if (freq > 4)
    {
        freq = 4;
    }
    const double g     = 1.61803398874989484820; // the golden ratio
    glm::dvec3   v[12] = {
        {-1.0, g, 0.0},
        {1.0, g, 0.0},
        {-1.0, -g, 0.0},
        {1.0, -g, 0.0},
        {0.0, -1.0, g},
        {0.0, 1.0, g},
        {0.0, -1.0, -g},
        {0.0, 1.0, -g},
        {g, 0.0, -1.0},
        {g, 0.0, 1.0},
        {-g, 0.0, -1.0},
        {-g, 0.0, 1.0},
    };
    for (glm::dvec3& p : v)
    {
        p = glm::normalize(p);
    }
    static constexpr int tri[20][3] = {
        {0, 11, 5},  {0, 5, 1},  {0, 1, 7},  {0, 7, 10}, {0, 10, 11}, {1, 5, 9}, {5, 11, 4},
        {11, 10, 2}, {10, 7, 6}, {7, 1, 8},  {3, 9, 4},  {3, 4, 2},   {3, 2, 6}, {3, 6, 8},
        {3, 8, 9},   {4, 9, 5},  {2, 4, 11}, {6, 2, 10}, {8, 6, 7},   {9, 8, 1},
    };
    // One sub-triangle's outward normal: its corners projected to the unit sphere, the normal flipped to point away
    // from the origin (so the icosahedron's winding never matters).
    const auto emit = [&out](const glm::dvec3& p0, const glm::dvec3& p1, const glm::dvec3& p2)
    {
        const glm::dvec3 q0 = glm::normalize(p0), q1 = glm::normalize(p1), q2 = glm::normalize(p2);
        glm::dvec3       n   = glm::normalize(glm::cross(q1 - q0, q2 - q0));
        const glm::dvec3 mid = (q0 + q1 + q2) * (1.0 / 3.0);
        if (glm::dot(n, mid) < 0.0)
        {
            n = -n;
        }
        out.pushBack(n);
    };
    for (int i = 0; i < 20; ++i)
    {
        const glm::dvec3 a = v[tri[i][0]], b = v[tri[i][1]], c = v[tri[i][2]];
        // P(i,j) = a + (b-a)*i/freq + (c-a)*j/freq, i+j <= freq: the face's grid, split into freq^2 triangles.
        const auto P = [&a, &b, &c, freq](int pi, int pj)
        { return a + (b - a) * (double(pi) / freq) + (c - a) * (double(pj) / freq); };
        for (int pi = 0; pi < freq; ++pi)
        {
            for (int pj = 0; pj + pi < freq; ++pj)
            {
                emit(P(pi, pj), P(pi + 1, pj), P(pi, pj + 1)); // the forward triangle
                if (pj + pi < freq - 1)
                {
                    emit(P(pi + 1, pj), P(pi + 1, pj + 1), P(pi, pj + 1)); // the backward one
                }
            }
        }
    }
}

} // namespace

// The shape's facet planes. `detail` is the icosphere frequency for the sphere and capsule (20*detail^2 faces) and
// drives the cylinder's side count (detail*6, 6..40).
za::Vector<FacetPlane> shapeFacets(const Carve& s, int detail)
{
    za::Vector<FacetPlane> out;
    if (s.kind == ShapeKind::Cylinder)
    {
        const glm::dvec3 axis = s.b - s.a;
        const double     len  = glm::length(axis);
        if (len < 1e-9)
        {
            return out; // degenerate: no axis
        }
        const glm::dvec3 dir   = axis / len;
        glm::dvec3       ref   = glm::abs(dir.z) < 0.9 ? glm::dvec3{0.0, 0.0, 1.0} : glm::dvec3{1.0, 0.0, 0.0};
        const glm::dvec3 u     = glm::normalize(glm::cross(dir, ref));
        const glm::dvec3 w     = glm::cross(dir, u);
        int              sides = detail * 6;
        if (sides < 6)
        {
            sides = 6;
        }
        if (sides > 40)
        {
            sides = 40;
        }
        const double kPi = 3.14159265358979323846;
        for (int i = 0; i < sides; ++i)
        {
            const double ang = 2.0 * kPi * i / sides;
            FacetPlane   f;
            double       sa = 0.0, ca = 0.0;
            geom::portableSinCos(ang, sa, ca); // (the same planes on every machine: xplatmath)
            f.n = glm::normalize(u * ca + w * sa);
            f.d = glm::dot(f.n, s.a) + s.radius; // a side, `radius` off the axis
            out.pushBack(f);
        }
        FacetPlane endB; // the flat ends, perpendicular to the axis
        endB.n = dir;
        endB.d = glm::dot(dir, s.b);
        out.pushBack(endB);
        FacetPlane endA;
        endA.n = -dir;
        endA.d = glm::dot(-dir, s.a);
        out.pushBack(endA);
        return out;
    }

    // Sphere and capsule: an icosphere's face normals, each made the plane tangent to the shape along it.
    za::Vector<glm::dvec3> normals;
    icosphereNormals(detail, normals);
    for (const glm::dvec3& n : normals)
    {
        FacetPlane f;
        f.n = n;
        if (s.kind == ShapeKind::Sphere)
        {
            f.d = glm::dot(n, s.a) + s.radius;
        }
        else // Capsule: tangent to whichever end is farthest along n, plus the radius (the convex hull of two balls).
        {
            const double da = glm::dot(n, s.a), db = glm::dot(n, s.b);
            f.d = (da > db ? da : db) + s.radius;
        }
        out.pushBack(f);
    }
    return out;
}

void shapeBounds(const Carve& s, glm::dvec3& lo, glm::dvec3& hi)
{
    lo = glm::min(s.a, s.b) - s.radius;
    hi = glm::max(s.a, s.b) + s.radius;
}

namespace
{

// Whether a brush encloses some volume (the brush system's own test: four faces with area, no side under minExtent).
[[nodiscard]] bool hasVolume(const brushes::Brush& b)
{
    glm::dvec3 lo{}, hi{};
    return brushes::bounds(b, lo, hi);
}

// A piece cut from a chunk with volume, and within the chunk (a cut never grows it: one past it is the rounding of
// planes all but parallel, an open slab spiking across the map, geomodslot2).
[[nodiscard]] bool hasVolumeWithin(const brushes::Brush& b, const glm::dvec3& chunkLo, const glm::dvec3& chunkHi)
{
    glm::dvec3 lo{}, hi{};
    return brushes::bounds(b, lo, hi) && glm::all(glm::greaterThanEqual(lo, chunkLo - 0.5)) &&
           glm::all(glm::lessThanEqual(hi, chunkHi + 0.5));
}

} // namespace

static brushes::Face cutFace(const glm::dvec3& n, double d, const char* tex, const glm::dvec3* grain)
{
    brushes::Face cf;
    cf.normal = n; // outward from the kept part, toward the discarded side
    cf.dist   = d;
    q_strlcpy(cf.texture, tex && tex[0] ? tex : "base", sizeof(cf.texture));
    brushes::defaultAlignment(cf);
    // Brick courses share the world's height datum even on sloping cuts. Only a
    // horizontal cap needs the floor projection (Z is constant across it).
    if (!q_strcasecmp(cf.texture, geomod::insideNames[3]) && cf.vAxis.z == 0.0 && n.x * n.x + n.y * n.y > 1e-10)
    {
        cf.uAxis = glm::abs(n.x) >= glm::abs(n.y) ? glm::dvec3{0, 1, 0} : glm::dvec3{1, 0, 0};
        cf.vAxis = glm::dvec3{0, 0, -1};
    }
    if (grain)
    {
        const auto along = *grain - n * glm::dot(n, *grain);
        if (glm::dot(along, along) > 0.1)
        {
            cf.uAxis = glm::normalize(along);
            cf.vAxis = glm::cross(cf.uAxis, n);
        }
    }
    return cf;
}

// Both halves of a cut need the same face polygons. Classify their corners once, retaining
// the original face order and each side's own on-plane tolerance.
brushes::Brush clipKeepInside(const brushes::Brush& b,
                              const glm::dvec3&     n,
                              double                d,
                              const char*           tex,
                              const glm::dvec3*     grain,
                              brushes::Brush*       outside)
{
    brushes::Brush inside;
    if (outside)
        *outside = {};
    bool   cutIn = false, cutOut = false;
    double lo = 0.0, hi = 0.0;
    brushes::forEachPolygon(b,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        double least = 1e30, most = -1e30;
        for (int i = 0; i < cnt; ++i)
        {
            const double s = glm::dot(pts[i], n) - d;
            least          = za::min(least, s);
            most           = za::max(most, s);
        }
        lo = za::min(lo, least);
        hi = za::max(hi, most);
        if (least <= 1e-6)
        {
            inside.faces.pushBack(b.faces[face]);
            cutIn |= most > 1e-6;
        }
        if (outside && most >= -1e-6)
        {
            outside->faces.pushBack(b.faces[face]);
            cutOut |= least < -1e-6;
        }
    });
    // Grazing within cutSnap leaves the whole brush on the kept side. Without
    // this a repeated drill stroke can leave long spikes thinner than a texel.
    if (hi <= cutSnap || lo >= -cutSnap)
    {
        const bool keepIn = hi <= cutSnap && (lo < -cutSnap || -lo >= hi);
        if (outside)
            *outside = keepIn ? brushes::Brush{} : b;
        return keepIn ? b : brushes::Brush{};
    }
    if (cutIn)
        inside.faces.pushBack(cutFace(n, d, tex, grain));
    if (cutOut)
        outside->faces.pushBack(cutFace(-n, -d, tex, grain));
    return inside;
}

// Keep even the seventeenth face of a chipped pillar. Halve only the overflowing
// piece. A long column split across its length can keep all its sides, so prefer
// a cut that reduces the face count. Bounded even on degenerate source geometry.
bool fitFaces(brushes::Brush b, const char* tex, za::Vector<brushes::Brush>& out, int depth)
{
    if (b.faces.size() <= brushes::maxFaces)
    {
        out.pushBack(ZA_MOVE(b));
        return true;
    }
    glm::dvec3 lo{}, hi{};
    if (depth > 6 || !brushes::bounds(b, lo, hi))
        return false;
    auto size = hi - lo;
    for (int k = 0; k < 3; ++k)
    {
        const int axis = size.x >= size.y && size.x >= size.z ? 0 : (size.y >= size.z ? 1 : 2);
        size[axis]     = -1.;
        glm::dvec3 n{0.};
        n[axis]          = 1.;
        const double   d = (lo[axis] + hi[axis]) * 0.5;
        brushes::Brush c;
        auto           a = clipKeepInside(b, n, d, tex, nullptr, &c);
        if (k < 2 && za::max(a.faces.size(), c.faces.size()) >= b.faces.size())
            continue;
        if (!hasVolumeWithin(a, lo, hi) || !hasVolumeWithin(c, lo, hi))
            continue;
        return fitFaces(ZA_MOVE(a), tex, out, depth + 1) && fitFaces(ZA_MOVE(c), tex, out, depth + 1);
    }
    return false;
}

// Which of the facets in `left` to cut `region` by next: the one that the region reaches furthest past. The rest then
// lies within many of the others, which need not cut at all (a shambler's opening breaks a wall into a fifth of the
// pieces that the facets in sequence did). Those that it lies within leave `left`. (By the largest share of its depth,
// a few more pieces, and the lip beside a crater cut across: no hold for a hand.)
enum class NextCut
{
    Facet,
    Done,   // within all of them: what is left is cut out
    Outside // past one of them: nothing of the region is
};
[[nodiscard]] NextCut nextCut(const brushes::Brush&         region,
                              const za::Vector<FacetPlane>& facets,
                              za::Vector<za::SizeT>&        left,
                              za::SizeT&                    next)
{
    za::SmallVector<glm::dvec3, 64> corners;
    brushes::forEachPolygon(region,
                            [&](int, const glm::dvec3* pts, int cnt)
    {
        for (int i = 0; i < cnt; ++i)
        {
            corners.pushBack(pts[i]);
        }
    });
    if (corners.empty())
    {
        return NextCut::Outside;
    }
    double    deepest = 0.0;
    za::SizeT kept = 0, at = 0;
    for (const za::SizeT index : left)
    {
        const auto& f  = facets[index];
        double      lo = 1e30, hi = -1e30;
        for (const glm::dvec3& p : corners)
        {
            const double s = glm::dot(p, f.n) - f.d;
            lo             = za::min(lo, s);
            hi             = za::max(hi, s);
        }
        if (hi <= cutSnap && (lo < -cutSnap || -lo >= hi)) // (as clipKeepInside takes a graze)
        {
            continue;
        }
        if (lo >= -cutSnap)
        {
            return NextCut::Outside;
        }
        if (hi > deepest)
        {
            deepest = hi;
            at      = kept;
        }
        left[kept++] = index;
    }
    left.resize(kept);
    if (left.empty())
    {
        return NextCut::Done;
    }
    next = left[at];
    left.erase(left.begin() + static_cast<za::PtrDiffT>(at));
    return NextCut::Facet;
}

// Cut by the facets, the deepest first, then keep the attached corners, splinters or
// glass shards. If the solid cannot be represented, leave that chunk intact.
za::Vector<brushes::Brush> decomposeChunk(const brushes::Brush&         chunk,
                                          const za::Vector<FacetPlane>& facets,
                                          const char*                   tex,
                                          ShapeKind                     profile)
{
    za::Vector<brushes::Brush> pieces;
    brushes::Brush             region = chunk;
    glm::dvec3                 lo{-1e9}, hi{1e9};
    (void)brushes::bounds(chunk, lo, hi);
    const za::SizeT stride = profile == ShapeKind::Courses && facets.size() == 12 ? 3
                             : profile == ShapeKind::Splinters && facets.size() == 14
                                 ? 2
                                 : 0;
    const auto      count  = facets.size() - 2 * stride;

    // The first and last octagon normals are symmetric about the grain once projected
    // onto the wall. Recover it from the planes so replay needs no extra texture data.
    glm::dvec3 grain{};
    const bool wood = stride == 2 && tex && !q_strcasecmp(tex, geomod::insideNames[1]);
    if (wood)
    {
        const auto project = [&](const glm::dvec3& n)
        {
            const auto v = n - facets[0].n * glm::dot(n, facets[0].n);
            return v / za::max(1e-10, glm::length(v));
        };
        grain = project(facets[2].n) + project(facets[9].n);
    }
    const auto clip = [&](const brushes::Brush& b, za::SizeT index, double sign, brushes::Brush* outside = nullptr)
    {
        const auto& f = facets[index];
        return clipKeepInside(b, sign * f.n, sign * f.d, tex, wood ? &grain : nullptr, outside);
    };
    const auto keep = [&](brushes::Brush piece)
    { return !hasVolumeWithin(piece, lo, hi) || fitFaces(ZA_MOVE(piece), tex, pieces); };
    za::Vector<za::SizeT> left(count);
    for (za::SizeT i = 0; i < count; ++i)
    {
        left[i] = i;
    }
    for (za::SizeT i = 0;;)
    {
        const NextCut step = nextCut(region, facets, left, i);
        if (step == NextCut::Done)
        {
            break;
        }
        // Past one of the planes: nothing is cut. The fragments add back up to the chunk: keep it whole, with its
        // continuous faces (each later hit near a hole split the pieces round it again: 537 taken for 758 in a wall
        // hit often).
        if (step == NextCut::Outside)
        {
            return {chunk};
        }
        brushes::Brush outside;
        region = clip(region, i, 1.0, &outside);
        if (!keep(ZA_MOVE(outside)))
            return {chunk};
        if (!hasVolume(region))
            return {chunk};
    }
    // Within the remaining core, retain the intersection of each gate's outside
    // with the outside of its adjoining plane(s). This takes one promotion.
    for (za::SizeT i = count; i < facets.size(); i += stride)
    {
        const auto side = clip(region, i, -1.0);
        if (!hasVolume(side))
            continue;
        for (za::SizeT j = i + 1; j < i + stride; ++j)
            if (!keep(clip(side, j, -1.0)))
                return {chunk};
    }
    return pieces;
}

namespace
{

// Cut the shape out of the chunks it reaches: each is replaced by the convex pieces of "chunk \ shape" (or removed,
// when the shape contains it whole). Returns how many chunks went; `piecesOut` counts the brushes made in their place.
// The carved world's bedrock and reinforced core (geomod::isUncarvable: the void, geomodprotect's core) are left
// whole; the pieces keep their chunk's group (a world piece's stays one). All of it or nothing: 0 when the pieces would not fit.
// `facets`: the polyhedron cut (shapeFacets', or an explosion's rough one: vr_blastcarve.cpp), within `s`'s reach.
int carve(const Carve& s, const za::Vector<FacetPlane>& facets, int& piecesOut)
{
    CutWork w;
    cutGather(s, w);
    cutSolve(facets, w);
    return cutApply(s, facets, w, piecesOut);
}

int carve(const Carve& s, int detail, int& piecesOut)
{
    return carve(s, shapeFacets(s, detail), piecesOut);
}

} // namespace

bool cutReaches(const Carve& s, const glm::dvec3& lo, const glm::dvec3& hi)
{
    return reaches(s, lo, hi);
}

void cutGather(const Carve& s, CutWork& w)
{
    // The chunks to work on, collected first (copies: the solve may run on the pool, the frames going on).
    w.insides = vr_geomod_insides.value != 0.f;
    w.profile = s.kind;
    w.chunks.clear();
    w.pieces.clear();
    w.built.clear();
    w.textures.items.clear();
    w.serial = brushes::editSerial();
    q_strlcpy(w.fallback, brushes::defaultTexture(), sizeof(w.fallback));
    // (worldcells: the brushes in the cells the shape's box meets, in the registry's order: not every brush's
    // polygons; `reaches` holds only inside the segment's box grown by the radius, a sphere's included)
    const glm::dvec3 slo = (s.kind == ShapeKind::Sphere ? s.a : glm::min(s.a, s.b)) - s.radius;
    const glm::dvec3 shi = (s.kind == ShapeKind::Sphere ? s.a : glm::max(s.a, s.b)) + s.radius;
    za::Vector<int>  ids;
    cells::listIn(cells::brushIndex(), glm::vec3{slo}, glm::vec3{shi}, ids);
    for (const int id : ids)
    {
        glm::dvec3            lo{}, hi{};
        const brushes::Brush* b = brushes::findWithBounds(id, lo, hi);
        if (b && !geomod::isUncarvable(b->group) && reaches(s, lo, hi))
        {
            // The blade may straddle a seam or reach through thin boards. Use the same main texture as
            // the cut interior, independently of explosion multipliers and the drill's test FX override.
            if (s.woodOnly &&
                (b->faces.empty() || blastcarve::materialOf(b->faces[0].texture) != blastcarve::Material::Wood))
                continue;
            w.chunks.pushBack(*b);
            // (carvefast2: its pieces' textures: its faces', and its inside's -- cutSolve's `tex`)
            brushes::noteTextures(*b, w.textures);
            brushes::noteTexture(geomod::insideTexture(b->faces.empty() ? w.fallback : b->faces[0].texture), w.textures);
        }
    }
}

jobs::Site cutSite{"deform cut"}; // seat-shared: a parallelFor site (vr_jobs_sites)

void cutSolve(const za::Vector<FacetPlane>& facets, CutWork& w, bool prebuild)
{
    w.pieces.clear();
    w.pieces.resize(w.chunks.size());
    w.built.clear();
    w.built.resize(prebuild ? w.chunks.size() : 0);
    jobs::parallelFor(cutSite,
                      w.chunks.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT k = begin; k < end; ++k)
        {
            const brushes::Brush& chunk = w.chunks[k];
            // (geomodinsides: the cut faces the wall's inside, by its main texture -- faces[0])
            const char* tex = geomod::insideTexture(chunk.faces.empty() ? w.fallback : chunk.faces[0].texture, w.insides);
            w.pieces[k] = decomposeChunk(chunk, facets, tex, w.profile);
            for (brushes::Brush& p : w.pieces[k])
            {
                p.group = chunk.group;
                if (prebuild)
                {
                    w.built[k].pushBack(brushes::prebuild(p, w.textures));
                }
            }
        }
    });
}

int cutApply(const Carve& s, const za::Vector<FacetPlane>& facets, CutWork& w, int& piecesOut)
{
    if (!cutSwap(s, facets, w))
    {
        piecesOut = -1; // (refused: WorldCarveStats::made -1)
        return 0;
    }
    return cutCommit(s, facets, w, piecesOut);
}

namespace
{
// The swap's lists from the solve: every cut made first, then all of them or none (a chunk removed whose pieces found
// no room, vr_brush_budget_mb, left a hole into what is behind it: geomodB, the world's solid, the far rooms seen through it).
bool cutLists(CutWork& w)
{
    brushes::swapDrop(w.swap);
    w.swap.remove.clear();
    w.swap.made.clear();
    w.swap.built.clear();
    const bool pre = w.built.size() == w.chunks.size();
    for (za::SizeT k = 0; k < w.chunks.size(); ++k)
    {
        for (za::SizeT j = 0; j < w.pieces[k].size(); ++j)
        {
            w.swap.made.pushBack(ZA_MOVE(w.pieces[k][j]));
            if (pre && j < w.built[k].size())
            {
                w.swap.built.pushBack(ZA_MOVE(w.built[k][j]));
            }
        }
        w.swap.remove.pushBack(w.chunks[k].id); // the chunk goes either way: contained (no pieces) or cut
    }
    w.pieces.clear();
    w.built.clear();
    w.swapSet = true;
    if (brushes::count() - static_cast<int>(w.swap.remove.size()) + static_cast<int>(w.swap.made.size()) >
        geomodnet::carveRoom())
    {
        Con_Printf("deform: not cut: its %d pieces do not fit (room for %d brushes: vr_brush_budget_mb)\n",
                   static_cast<int>(w.swap.made.size()),
                   geomodnet::carveRoom());
        w.swapSet = false;
        return false;
    }
    return true;
}
} // namespace

bool cutSwap(const Carve& s, const za::Vector<FacetPlane>& facets, CutWork& w)
{
    if (w.serial != brushes::editSerial() || w.pieces.size() != w.chunks.size())
    {
        // (a brush made, changed or removed since the gather: gathered and solved again, here)
        cutGather(s, w);
        cutSolve(facets, w);
    }
    return cutLists(w);
}

int cutCommit(const Carve& s, const za::Vector<FacetPlane>& facets, CutWork& w, int& piecesOut)
{
    piecesOut = 0;
    if (!w.swapSet || w.serial != brushes::editSerial())
    {
        // (a brush made, changed or removed since the swap was set: gathered, solved and set again, here)
        cutGather(s, w);
        cutSolve(facets, w);
        if (!cutLists(w))
        {
            piecesOut = -1;
            return 0;
        }
    }
    geomodnet::Recorder rec; // (the world pieces it cuts: the remote clients cut them again, vr_geomod_net.cpp)
    const int           cut = static_cast<int>(w.swap.remove.size());
    piecesOut               = brushes::swapCommit(w.swap);
    rec.cut(s, facets);
    w.swap.remove.clear();
    w.swap.made.clear();
    w.swap.built.clear();
    w.swapSet = false;
    return cut;
}

namespace
{

[[nodiscard]] const char* shapeName(ShapeKind kind)
{
    switch (kind)
    {
        case ShapeKind::Sphere:
            return "sphere";
        case ShapeKind::Capsule:
            return "capsule";
        case ShapeKind::Cylinder:
            return "cylinder";
        case ShapeKind::Courses:
            return "courses";
        case ShapeKind::Splinters:
            return "splinters";
        case ShapeKind::Taper:
            return "taper";
    }
    return "shape";
}

// The shared body of the vr_test_carve_* commands: read the radius (and length), carve the shape, report.
void carve_f(ShapeKind kind)
{
    if (!carveReady())
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        Con_Printf("deform: no player\n");
        return;
    }

    double radius = Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 48.0;
    if (radius < 1.0)
    {
        radius = 1.0;
    }
    double length = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 128.0;
    if (length < 1.0)
    {
        length = 1.0;
    }
    // The cut's fidelity: the icosphere frequency for the sphere and capsule (20*detail^2 facets), the cylinder's
    // sides run from it. More is smoother and costs brushes (vr_brush_budget_mb); the cut falls back to the naive one
    // where a piece would not fit a brush's planes.
    int detail = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 2;
    if (detail < 1)
    {
        detail = 1;
    }
    if (detail > 4)
    {
        detail = 4;
    }

    const Carve s       = carveFromView(player, kind, radius, length);
    int         pieces  = 0;
    const int   removed = carve(s, detail, pieces);
    pieces              = za::max(pieces, 0);
    if (kind == ShapeKind::Sphere)
    {
        Con_Printf("deform: carved %s r=%g at (%.0f %.0f %.0f) -- %d chunks cut into %d brushes\n",
                   shapeName(kind),
                   radius,
                   s.a.x,
                   s.a.y,
                   s.a.z,
                   removed,
                   pieces);
    }
    else
    {
        Con_Printf("deform: carved %s r=%g len=%g along the view -- %d chunks cut into %d brushes\n",
                   shapeName(kind),
                   radius,
                   length,
                   removed,
                   pieces);
    }
}

void carveSphere_f()
{
    carve_f(ShapeKind::Sphere);
}

void carveCapsule_f()
{
    carve_f(ShapeKind::Capsule);
}

void carveCylinder_f()
{
    carve_f(ShapeKind::Cylinder);
}

// vr_test_chunkwall [distance] [width] [height] [thickness] [chunk] [texture]: a wall of fine chunks raised ahead
// of the player, facing them, standing on the floor where there is one. The chunks are ordinary runtime brushes, so
// the wall is solid, lit and drawn like the map's own geometry -- and the carve commands take it apart.
void chunkWall_f()
{
    if (!serverReady())
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        Con_Printf("deform: no player\n");
        return;
    }

    double distance = Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 160.0;
    double width    = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 192.0;
    double height   = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 128.0;
    double thick    = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 24.0;
    double chunk    = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 32.0;
    if (chunk < 4.0)
    {
        chunk = 4.0;
    }
    const char* tex = Cmd_Argc() > 6 ? Cmd_Argv(6) : brushes::defaultTexture();

    const Aim  a      = aim(player);
    glm::dvec3 centre = a.eye + a.fwd * distance;

    // Stand it on the floor (as vr_brush_here does): trace down from the centre.
    {
        const glm::vec3 start{float(centre.x), float(centre.y), float(centre.z)};
        const trace_t   tr = worldtrace::serverLine(start, start - glm::vec3{0.f, 0.f, 1024.f}, player);
        if (tr.fraction < 1.f && tr.plane.normal[2] > 0.999f)
        {
            centre.z = tr.plane.dist + height * 0.5;
        }
    }

    // A proper turn (det +1, so no brush comes out inside-out): local X -> side (width), local Y -> fwd
    // (thickness), local Z -> up (height). side = fwd x up makes (side, fwd, up) right-handed.
    glm::dmat3 R{};
    R[0] = a.side;
    R[1] = a.fwd;
    R[2] = glm::dvec3{0.0, 0.0, 1.0};

    const int nx   = int(width / chunk);
    const int ny   = int(height / chunk);
    int       made = 0;
    for (int i = 0; i < nx; ++i)
    {
        for (int j = 0; j < ny; ++j)
        {
            const glm::dvec3 lc{(i + 0.5) * chunk - width * 0.5, 0.0, (j + 0.5) * chunk - height * 0.5};
            const glm::dvec3 half{chunk * 0.5, thick * 0.5, chunk * 0.5};
            brushes::Brush   b = brushes::box(lc - half, lc + half, tex);
            brushes::rotate(b, R, glm::dvec3{0.0}, true);
            brushes::translate(b, centre);
            if (brushes::create(b) != 0)
            {
                ++made;
            }
        }
    }
    Con_Printf("deform: chunk wall -- %d chunks (%dx%d of %g, %g thick) %g ahead\n", made, nx, ny, chunk, thick, distance);
}

// vr_test_carve_world [shape=cylinder] [radius=44] [length=64] [detail=2]: the map's own wall carved where the
// crosshair meets it (Path 3, vr_geomod.hpp; carveFromView). A capsule or cylinder lies along the crosshair's ray from
// 8 units before the wall into it, `length` long (a tunnel through a wall up to length - 8 thick); a sphere is centred
// on the hit.
void carveWorld_f()
{
    if (!carveReady())
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        Con_Printf("deform: no player\n");
        return;
    }
    const char*     name   = Cmd_Argc() > 1 ? Cmd_Argv(1) : "cylinder";
    const ShapeKind kind   = q_strcasecmp(name, "sphere") == 0    ? ShapeKind::Sphere
                             : q_strcasecmp(name, "capsule") == 0 ? ShapeKind::Capsule
                                                                  : ShapeKind::Cylinder;
    const double    radius = za::max(Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 44.0, 4.0);
    const double    length = za::max(Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 64.0, 8.0);
    const int       detail = za::clamp(Cmd_Argc() > 4 ? Q_atoi(Cmd_Argv(4)) : 2, 1, 4);
    Carve           s      = carveFromView(player, kind, radius, length);
    glm::dvec3      centre = (s.a + s.b) * 0.5;
    if (kind != ShapeKind::Sphere)
    {
        const glm::dvec3 into = glm::normalize(s.b - s.a) * (length * 0.5 - 8.0);
        s.a += into;
        s.b += into;
    }
    if (Cmd_Argc() > 7) // (at a point instead of where you look: vr_weather_test's roofs)
    {
        s.a = s.b = centre = glm::dvec3{Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6)), Q_atof(Cmd_Argv(7))};
    }
    lastCarve = LastCarve{true, s, centre};
    WorldCarveStats st;
    if (!carveWorld(s, detail, st))
    {
        return;
    }
    Con_Printf(
        "deform: carved the world (%s r=%g len=%g) at (%.1f %.1f %.1f) -- %d world brushes promoted into %d (%d "
        "bedrock) in %.1f ms; %d brushes cut into %d in %.1f ms\n",
        shapeName(kind),
        radius,
        length,
        centre.x,
        centre.y,
        centre.z,
        st.promoted,
        st.pieces,
        st.bedrock,
        st.promoteMs,
        st.cut,
        st.made,
        st.cutMs);
}

} // namespace

bool lastWorldCarve(Carve& s, glm::dvec3& aimedAt)
{
    s       = lastCarve.shape;
    aimedAt = lastCarve.aim;
    return lastCarve.valid;
}

void promoteBox(const Carve& s, glm::dvec3& lo, glm::dvec3& hi)
{
    shapeBounds(s, lo, hi);
    snapPromotion(lo, hi);
}

void snapPromotion(glm::dvec3& lo, glm::dvec3& hi)
{
    // The region: the shape's bounds and a margin, its sides on 8k+4 (the maps' brushes on 8 and 16: no sliver of a
    // brush is left under a unit between a side and a face).
    for (int i = 0; i < 3; ++i)
    {
        lo[i] = glm::floor((lo[i] - 8.0 - 4.0) / 8.0) * 8.0 + 4.0;
        hi[i] = glm::ceil((hi[i] + 8.0 - 4.0) / 8.0) * 8.0 + 4.0;
    }
}

bool carveWorld(const Carve& s, int detail, WorldCarveStats& st, bool promoteStep, bool cutStep, const za::Vector<FacetPlane>* facets)
{
    st = WorldCarveStats{};
    if (!hull::carvedWorldModel())
    {
        return false; // (no server map, nor a remote client's replica: vr_geomod_net.cpp)
    }
    if (promoteStep)
    {
        // The region: the shape's bounds and a margin, its sides on 8k+4 (the maps' brushes on 8 and 16: no sliver of
        // a brush is left under a unit between a side and a face).
        glm::dvec3 lo{}, hi{};
        promoteBox(s, lo, hi);
        geomod::PromoteStats ps;
        if (!geomod::promote(lo, hi, ps))
        {
            return false;
        }
        st.promoted  = ps.promoted;
        st.pieces    = ps.pieces;
        st.bedrock   = ps.bedrock;
        st.promoteMs = ps.ms;
    }
    if (cutStep)
    {
        const double          t0 = Sys_DoubleTime();
        const progs::ServerVm vm;
        st.cut   = facets ? carve(s, *facets, st.made) : carve(s, detail, st.made);
        st.cutMs = (Sys_DoubleTime() - t0) * 1000.0;
    }
    return true;
}

void registerCommands()
{
    Cmd_AddCommand("vr_test_chunkwall", chunkWall_f);
    Cmd_AddCommand("vr_test_carve_sphere", carveSphere_f);
    Cmd_AddCommand("vr_test_carve_capsule", carveCapsule_f);
    Cmd_AddCommand("vr_test_carve_cylinder", carveCylinder_f);
    Cmd_AddCommand("vr_test_carve_world", carveWorld_f);
}

} // namespace qvr::deform
