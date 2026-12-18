#include "q_types.h"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "vr_hull_query.hpp"
#include "vr_geomod.hpp"
#include "vr_api_phys.h"
#include "vr_tracy.h"
#include "Zancle/Algorithm/NthElement.hpp"
#include "Zancle/Base/Ctzll.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::hull
{
using namespace detail;
namespace detail
{
mem::Cache<Brushes> built{"hull brushes", mem::MapChange};
mem::Cache<Carved>  carved{"hull carved", mem::MapChange}; // seat-shared: the server's world carved (one world)
} // namespace detail
// Only setCarved publishes boxes and promoted brushes, after the hull is built.
// Queries on lighting workers must never settle or rebuild the server's hull.
namespace
{
const Brushes* publishedBrushes()
{
    const auto* world = carvedWorldModel();
    if (!world || built.subs.empty() || !built.clipnodes || built.clipnodes != world->hulls[0].clipnodes ||
        carved.clipnodes != built.clipnodes || carved.pieceFirst.size() != carved.numBrushes)
        return nullptr;
    return &built;
}
#ifdef _MSC_VER
    #define QVR_NOINLINE __declspec(noinline)
#else
    #define QVR_NOINLINE __attribute__((noinline))
#endif
// ---------------------------------------------------------------------------------------------------------------
// The sweep: Quake 2's CM_RecursiveHullCheck and CM_ClipBoxToBrush, with Quake's rules for a box that starts
// exactly on a surface (outside: the drawing hull's "d >= 0 is in front") and for allsolid.

struct Sweep
{
    const Brushes* b;
    const hull_t*  hull;
    glm::dvec3     start, end;             // the box's centre
    glm::dvec3     ext;                    // its half size
    glm::vec3      sweepMins, sweepMaxs;   // the swept box's bounds
    glm::vec3      centreMins, centreMaxs; // its centre's (clip brushes)
    bool           clips      = false;     // the world's clip brushes too
    double         fraction   = 1.0;
    bool           startsolid = false;
    bool           getout     = true; // false: the start brush holds the end too
    const Plane*   hitPlane   = nullptr;
    int            brushTests = 0;
    za::SizeT      base       = 0;       // the model's leaves in leafBrush (SubModel::base)
    const float*   halfspace  = nullptr; // portal body portion: dot(normal, point) >= distance, in model space
    const Plane*   boxPlanes  = nullptr; // a solid entity's six planes
    const BoxTurn* turn       = nullptr; // the box is turned (portal body portion only); ext: its bound's half size
    Plane          hitFace{};            // hitPlane when it is a turned box's own face (clipToTurnedFaces)
    const Carved*  over = nullptr;       // the world carved (carvedTrace): its carved brushes met as their pieces
    // carvedtrace: a carved brush is in every solid leaf it filled as compiled, and a sweep through its craters reaches
    // many of them; its pieces are met once a sweep (a piece met again changes nothing: the same fraction can't be
    // nearer than itself), and only those whose reach the sweep's line meets. oldSweep: as before, for the check.
    bool      oldSweep     = false;
    int       carvedVisits = 0, pieceClips = 0;
    int       numMet = 0;
    za::SizeT met[16]; // the carved brushes whose pieces this sweep met (more: met again, as before)
};

// Minimum projection of the box portion on this side of a portal. Its vertices are retained box corners and
// intersections of the twelve edges with the gate plane. Within a corner-crossing interval these move linearly.
double halfDistance(const Sweep& s, const Plane& p, const glm::dvec3& centre)
{
    if (!s.halfspace)
    {
        return glm::dot(centre, glm::dvec3{p.normal}) - p.dist - support(p, s.ext);
    }
    const glm::dvec3 gate{s.halfspace[0], s.halfspace[1], s.halfspace[2]};
    const glm::dvec3 n{p.normal};
    glm::dvec3       v[8];
    double           d[8], result = 1e30;
    for (int c = 0; c < 8; c++)
    {
        const glm::dvec3 sign{(c & 1) ? 1.0 : -1.0, (c & 2) ? 1.0 : -1.0, (c & 4) ? 1.0 : -1.0};
        v[c] = centre + (s.turn ? s.turn->axes * (s.turn->half * sign) : s.ext * sign);
        d[c] = glm::dot(gate, v[c]) - s.halfspace[3];
        if (d[c] >= -1e-6)
        {
            result = za::min(result, glm::dot(n, v[c]) - p.dist);
        }
    }
    for (int c = 0; c < 8; c++)
    {
        for (int axis = 0; axis < 3; axis++)
        {
            const int other = c ^ (1 << axis);
            if (other > c && (d[c] < 0.0) != (d[other] < 0.0))
            {
                const glm::dvec3 at = v[c] + (v[other] - v[c]) * (d[c] / (d[c] - d[other]));
                result              = za::min(result, glm::dot(n, at) - p.dist);
            }
        }
    }
    // Recovered clip planes already include hull growth; preserve their convention.
    return result < 1e29 && p.grows != 1.0 ? glm::dot(centre, n) - p.dist - support(p, s.ext) : result;
}

} // namespace
namespace
{

// A turned box's own faces against a brush, as clipToBrush's loop meets the brush's faces (the same rules): the brush's
// faces and bevels are square to the world and to its own slants, so past its edges they stand out further than it does
// for a box turned another way, and a box's face can be all that keeps it off a brush's corner. Each face's plane is
// the brush's furthest corner along it; the corners are its planes' meeting points. (Not the edges' cross products: for
// a sloped edge the box stays that bit off it, never into it.) Returns false if the sweep misses the brush.
QVR_NOINLINE bool clipToTurnedFaces(Sweep& s, const Brush& br, double& enter, double& leave, bool& hit, bool& startout, bool& getout)
{
    constexpr za::SizeT mostCorners = 96;
    glm::dvec3          corners[mostCorners];
    za::SizeT           count  = 0;
    const Plane*        planes = s.boxPlanes ? s.boxPlanes + br.first : s.b->planes.data() + br.first;
    for (za::U32 i = 0; i < br.count; ++i)
    {
        const glm::dvec3 a{planes[i].normal};
        for (za::U32 j = i + 1; j < br.count; ++j)
        {
            const glm::dvec3 b{planes[j].normal};
            const glm::dvec3 ab = glm::cross(a, b);
            for (za::U32 k = j + 1; k < br.count; ++k)
            {
                const glm::dvec3 c{planes[k].normal};
                const double     det = glm::dot(ab, c);
                if (za::abs(det) < 1e-6)
                {
                    continue;
                }
                const glm::dvec3 p      = (glm::cross(b, c) * static_cast<double>(planes[i].dist) +
                                           glm::cross(c, a) * static_cast<double>(planes[j].dist) +
                                           ab * static_cast<double>(planes[k].dist)) /
                                          det;
                bool             inside = true;
                for (za::U32 m = 0; m < br.count && inside; ++m)
                {
                    inside = glm::dot(p, glm::dvec3{planes[m].normal}) - planes[m].dist <= 0.01;
                }
                if (inside)
                {
                    if (count == mostCorners)
                    {
                        return true; // (no such brush met yet: as if the box's faces said nothing)
                    }
                    corners[count++] = p;
                }
            }
        }
    }
    if (count == 0)
    {
        return true;
    }
    for (int face = 0; face < 6; ++face)
    {
        const glm::dvec3 n    = s.turn->axes[face / 2] * ((face & 1) ? -1.0 : 1.0);
        double           dist = -1e30;
        for (za::SizeT i = 0; i < count; ++i)
        {
            dist = za::max(dist, glm::dot(corners[i], n));
        }
        const Plane  q{glm::vec3{n}, static_cast<float>(dist), 1.f};
        const double d1 = halfDistance(s, q, s.start), d2 = halfDistance(s, q, s.end);
        getout   = getout || d2 >= 0.0;
        startout = startout || d1 >= 0.0;
        if (d1 >= 0.0 && d2 >= 0.0)
        {
            return false;
        }
        if (d1 < 0.0 && d2 < 0.0)
        {
            continue;
        }
        if (d1 >= 0.0)
        {
            const double f = za::max(0.0, (d1 - distEpsilon) / (d1 - d2));
            if (f > enter)
            {
                enter     = f;
                s.hitFace = q;
                hit       = true;
            }
        }
        else
        {
            leave = za::min(leave, (d1 + distEpsilon) / (d1 - d2));
        }
    }
    return true;
}

// The sweep's box misses the brush's: nothing of it to meet.
[[nodiscard]] inline bool sweepMisses(const Sweep& s, const Brush& br)
{
    const glm::vec3& lo = br.clip ? s.centreMins : s.sweepMins;
    const glm::vec3& hi = br.clip ? s.centreMaxs : s.sweepMaxs;
    return br.mins.x > hi.x || br.mins.y > hi.y || br.mins.z > hi.z || br.maxs.x < lo.x || br.maxs.y < lo.y ||
           br.maxs.z < lo.z;
}

// How far a piece's planes may hold a point past its bounds: where a face within emitBrush's hasNormal of an axis
// stands in for an axial bevel, it leans up to 0.0015 a unit along the piece; half a unit over that for the build's own
// epsilons (its tree's boxes: makePieceTrees).
[[nodiscard]] inline float pieceReach(const Brush& br)
{
    return 0.5f + 0.0015f * ((br.maxs.x - br.mins.x) + (br.maxs.y - br.mins.y) + (br.maxs.z - br.mins.z));
}

// Whether the sweep's centre line meets lo..hi grown by the box's half size and a unit. A carved piece whose reach
// (pieceReach) it misses is one clipToBrush leaves alone: grown by the box (grows 1), the piece's planes hold no point
// outside that reach grown by the box, and the sweep's DIST_EPSILON (a 32nd) is well inside the unit.
[[nodiscard]] bool lineMeets(const Sweep& s, const glm::vec3& lo, const glm::vec3& hi)
{
    double t0 = 0.0, t1 = 1.0;
    for (int a = 0; a < 3; ++a)
    {
        const double l = static_cast<double>(lo[a]) - s.ext[a] - 1.0, h = static_cast<double>(hi[a]) + s.ext[a] + 1.0;
        const double p = s.start[a], d = s.end[a] - s.start[a];
        if (d == 0.0)
        {
            if (p < l || p > h)
            {
                return false;
            }
            continue;
        }
        const double inv = 1.0 / d;
        const double ta = (l - p) * inv, tb = (h - p) * inv;
        t0 = za::max(t0, za::min(ta, tb));
        t1 = za::min(t1, za::max(ta, tb));
        if (t0 > t1)
        {
            return false;
        }
    }
    return true;
}

// ... for a piece: its reach.
[[nodiscard]] inline bool lineMeetsPiece(const Sweep& s, const Brush& br)
{
    const float pad = pieceReach(br);
    return lineMeets(s, br.mins - pad, br.maxs + pad);
}

void clipToBrush(Sweep& s, const Brush& br)
{
    if (sweepMisses(s, br))
    {
        return;
    }
    ++s.brushTests;
    double       enter = -1.0, leave = 1.0;
    const Plane* clip     = nullptr;
    bool         startout = false, getout = false;
    for (za::U32 i = 0; i < br.count; ++i)
    {
        const Plane& p  = s.boxPlanes ? s.boxPlanes[br.first + i] : s.b->planes[br.first + i];
        const double d1 = halfDistance(s, p, s.start), d2 = halfDistance(s, p, s.end);
        getout   = getout || d2 >= 0.0;
        startout = startout || d1 >= 0.0;
        if (d1 >= 0.0 && d2 >= 0.0)
        {
            return; // wholly in front of one face: the sweep misses it
        }
        if (d1 < 0.0 && d2 < 0.0)
        {
            continue;
        }
        if (d1 >= 0.0) // entering
        {
            // Clamped at 0 (as Quake 3 does, not Quake 2): a box starting less than the epsilon off the face and
            // moving into it would otherwise get a large negative fraction, miss the brush, and end up inside it.
            const double f = za::max(0.0, (d1 - distEpsilon) / (d1 - d2));
            if (f > enter)
            {
                enter = f;
                clip  = &p;
            }
        }
        else // leaving
        {
            leave = za::min(leave, (d1 + distEpsilon) / (d1 - d2));
        }
    }
    if (s.turn && !br.clip)
    {
        const Plane savedFace = s.hitFace;
        bool        face      = false;
        if (!clipToTurnedFaces(s, br, enter, leave, face, startout, getout))
        {
            s.hitFace = savedFace;
            return;
        }
        if (face)
        {
            if (!startout || enter >= leave || enter >= s.fraction)
            {
                s.hitFace = savedFace; // (not this brush's hit: the plane a nearer one's may be on stays)
            }
            clip = &s.hitFace;
        }
    }
    if (!startout)
    {
        s.startsolid = true;
        s.getout     = s.getout && getout;
        return;
    }
    if (enter < leave && enter > -1.0 && enter < s.fraction)
    {
        s.fraction = za::max(enter, 0.0);
        s.hitPlane = clip;
    }
}

void sweepChild(Sweep& s, int num, int side, double p1f, double p2f, const glm::dvec3& p1, const glm::dvec3& p2);
// A carved brush met as its pieces (the world carved: carvedTrace); false if `brush` is not carved.
QVR_NOINLINE bool clipCarved(Sweep& s, int brush);

void sweepNode(Sweep& s, int num, double p1f, double p2f, const glm::dvec3& p1, const glm::dvec3& p2)
{
    if (s.fraction <= p1f)
    {
        return; // already hit something nearer
    }
    const mclipnode_t& node  = s.hull->clipnodes[num];
    const mplane_t&    plane = s.hull->planes[node.planenum];
    double             t1, t2, offset;
    if (plane.type < 3)
    {
        t1     = p1[plane.type] - plane.dist;
        t2     = p2[plane.type] - plane.dist;
        offset = s.ext[plane.type];
    }
    else
    {
        const glm::dvec3 n{plane.normal[0], plane.normal[1], plane.normal[2]};
        t1     = glm::dot(n, p1) - plane.dist;
        t2     = glm::dot(n, p2) - plane.dist;
        offset = za::abs(s.ext.x * n.x) + za::abs(s.ext.y * n.y) + za::abs(s.ext.z * n.z);
    }
    // Quake 3's unit of slop past the box's extent.
    if (t1 >= offset + 1.0 && t2 >= offset + 1.0)
    {
        sweepChild(s, num, 0, p1f, p2f, p1, p2);
        return;
    }
    if (t1 < -offset - 1.0 && t2 < -offset - 1.0)
    {
        sweepChild(s, num, 1, p1f, p2f, p1, p2);
        return;
    }
    int    side;
    double frac, frac2;
    if (t1 < t2)
    {
        const double idist = 1.0 / (t1 - t2);
        side               = 1;
        frac2              = (t1 + offset + distEpsilon) * idist;
        frac               = (t1 - offset + distEpsilon) * idist;
    }
    else if (t1 > t2)
    {
        const double idist = 1.0 / (t1 - t2);
        side               = 0;
        frac2              = (t1 - offset - distEpsilon) * idist;
        frac               = (t1 + offset + distEpsilon) * idist;
    }
    else
    {
        side  = 0;
        frac  = 1.0;
        frac2 = 0.0;
    }
    frac              = za::clamp(frac, 0.0, 1.0);
    frac2             = za::clamp(frac2, 0.0, 1.0);
    const double midf = p1f + (p2f - p1f) * frac;
    sweepChild(s, num, side, p1f, midf, p1, p1 + (p2 - p1) * frac);
    const double midf2 = p1f + (p2f - p1f) * frac2;
    sweepChild(s, num, side ^ 1, midf2, p2f, p1 + (p2 - p1) * frac2, p2);
}

// Whether a world-space point lies inside any carved box (for filtering uncarved hull-1 clip brushes at a breach).
[[nodiscard]] bool carvedBoxesContain(const Carved& c, const glm::dvec3& p)
{
    const glm::vec3 q{p};
    if (q.x < c.allLo.x || q.y < c.allLo.y || q.z < c.allLo.z || q.x > c.allHi.x || q.y > c.allHi.y || q.z > c.allHi.z)
    {
        return false;
    }
    for (za::SizeT k = 0; k + 1 < c.blocks.size(); k += 2)
    {
        const glm::vec3* bl = &c.blocks[k];
        if (q.x < bl[0].x || q.y < bl[0].y || q.z < bl[0].z || q.x > bl[1].x || q.y > bl[1].y || q.z > bl[1].z)
        {
            continue;
        }
        const za::SizeT end = za::min((k + 2) * boxBlock, c.boxes.size());
        for (za::SizeT i = k * boxBlock; i + 1 < end; i += 2)
        {
            const glm::vec3* b = &c.boxes[i];
            if (q.x >= b[0].x && q.y >= b[0].y && q.z >= b[0].z && q.x <= b[1].x && q.y <= b[1].y && q.z <= b[1].z)
            {
                return true;
            }
        }
    }
    return false;
}

// The clip brushes reaching into a leaf, each once a sweep. Kept out of sweepChild: inlined there, the loop made
// every sweep through the tree twice as slow (MSVC), clip brushes or not.
QVR_NOINLINE void clipLeafClips(Sweep& s, za::SizeT key)
{
    for (int i = s.b->leafClipStart[key]; i < s.b->leafClipStart[key + 1]; ++i)
    {
        const int c = s.b->leafClipList[i];
        if (s.b->clipStamp[c] != s.b->stamp)
        {
            s.b->clipStamp[c] = s.b->stamp;
            if (!s.over)
            {
                clipToBrush(s, s.b->brushes[c]);
                continue;
            }
            const double       prevFrac   = s.fraction;
            const Plane* const prevPlane  = s.hitPlane;
            const bool         prevStart  = s.startsolid;
            const bool         prevGetout = s.getout;
            clipToBrush(s, s.b->brushes[c]);
            if (s.startsolid && !prevStart)
            {
                if (carvedBoxesContain(*s.over, s.start) ||
                    carvedBoxesContain(*s.over, s.start - glm::dvec3{0.0, 0.0, 24.0}))
                {
                    s.fraction   = prevFrac;
                    s.hitPlane   = prevPlane;
                    s.startsolid = prevStart;
                    s.getout     = prevGetout;
                }
            }
            else if (s.fraction < prevFrac && s.hitPlane)
            {
                const glm::dvec3 hitCenter = s.start + (s.end - s.start) * s.fraction;
                const glm::dvec3 n{s.hitPlane->normal};
                const double back = za::abs(n.x) * 16.0 + za::abs(n.y) * 16.0 + (n.z > 0.0 ? 24.0 : 32.0) * za::abs(n.z);
                const glm::dvec3 contact = hitCenter - n * back;
                if (carvedBoxesContain(*s.over, contact) || carvedBoxesContain(*s.over, hitCenter))
                {
                    s.fraction = prevFrac;
                    s.hitPlane = prevPlane;
                }
            }
        }
    }
}

void sweepChild(Sweep& s, int num, int side, double p1f, double p2f, const glm::dvec3& p1, const glm::dvec3& p2)
{
    const int child = s.hull->clipnodes[num].children[side];
    if (child >= 0)
    {
        sweepNode(s, child, p1f, p2f, p1, p2);
        return;
    }
    const za::SizeT key   = static_cast<za::SizeT>(num) * 2 + side;
    const int       brush = s.b->leafBrush[s.base + key];
    if (brush >= 0 && !(s.over && clipCarved(s, brush)))
    {
        clipToBrush(s, s.b->brushes[brush]);
    }
    if (s.clips && s.b->leafClipStart[key] != s.b->leafClipStart[key + 1])
    {
        clipLeafClips(s, key);
    }
}

} // namespace
namespace detail
{
bool boxInBrush(const Brushes& b, const Brush& br, const glm::dvec3& p, const glm::dvec3& ext)
{
    for (za::U32 i = 0; i < br.count; ++i)
    {
        const Plane& q = b.planes[br.first + i];
        if (glm::dot(p, glm::dvec3{q.normal}) - (q.dist + support(q, ext)) >= 0.0)
        {
            return false;
        }
    }
    return true;
}
} // namespace detail
namespace
{

// Whether the box at p overlaps a brush of the tree (touching is not: Quake's "d >= 0 is in front").
// A carved brush's pieces against the box at p: 1 one overlaps it, 0 none does, -1 the brush is not carved.
int boxInCarved(const Carved& c, int brush, const glm::dvec3& p, const glm::dvec3& ext);

bool boxInTree(const Brushes&    b,
               const hull_t&     hull,
               int               num,
               const glm::dvec3& p,
               const glm::dvec3& ext,
               bool              clips,
               za::SizeT         base,
               const Carved*     over = nullptr)
{
    const mclipnode_t& node  = hull.clipnodes[num];
    const mplane_t&    plane = hull.planes[node.planenum];
    const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
    const double       t      = glm::dot(n, p) - plane.dist;
    const double       offset = za::abs(ext.x * n.x) + za::abs(ext.y * n.y) + za::abs(ext.z * n.z);
    for (int side = 0; side < 2; ++side)
    {
        if (side == 0 ? t <= -offset - 1.0 : t >= offset + 1.0)
        {
            continue;
        }
        const int child = node.children[side];
        if (child >= 0)
        {
            if (boxInTree(b, hull, child, p, ext, clips, base, over))
            {
                return true;
            }
        }
        else
        {
            const za::SizeT key = static_cast<za::SizeT>(num) * 2 + side;
            if (const int brush = b.leafBrush[base + key]; brush >= 0)
            {
                const int carvedIn = over ? boxInCarved(*over, brush, p, ext) : -1;
                if (carvedIn > 0 || (carvedIn < 0 && boxInBrush(b, b.brushes[brush], p, ext)))
                {
                    return true;
                }
            }
            for (int i = clips ? b.leafClipStart[key] : 0, e = clips ? b.leafClipStart[key + 1] : 0; i < e; ++i)
            {
                const int c = b.leafClipList[i];
                if (b.clipStamp[c] != b.stamp)
                {
                    b.clipStamp[c] = b.stamp;
                    if (boxInBrush(b, b.brushes[c], p, ext))
                    {
                        if (!over ||
                            (!carvedBoxesContain(*over, p) && !carvedBoxesContain(*over, p - glm::dvec3{0.0, 0.0, 24.0})))
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// ... or a clip brush (the world's: head 0).
} // namespace
namespace detail
{
bool boxInSolid(const Brushes&    b,
                const hull_t&     hull,
                int               head,
                const glm::dvec3& p,
                const glm::dvec3& ext,
                bool              clips,
                za::SizeT         base,
                const Carved*     over)
{
    const bool withClips = clips && head == 0 && base == 0 && !b.leafClipStart.empty();
    if (withClips)
    {
        ++b.stamp; // (read only with the clip brushes: a test without writes nothing, any thread)
    }
    return boxInTree(b, hull, head, p, ext, withClips, base, over);
}
} // namespace detail
namespace detail
{
void clipEntityBox(const Brush&     br,
                   const Plane*     box,
                   const glm::vec3& from,
                   const glm::vec3& to,
                   const glm::vec3& lo,
                   const glm::vec3& hi,
                   const float*     plane,
                   const BoxTurn*   turn,
                   trace_t&         tr)
{
    const glm::dvec3 centre = (glm::dvec3{lo} + glm::dvec3{hi}) * 0.5;
    Sweep            sweep{};
    sweep.start     = glm::dvec3{from} + centre;
    sweep.end       = glm::dvec3{to} + centre;
    sweep.ext       = (glm::dvec3{hi} - glm::dvec3{lo}) * 0.5;
    sweep.sweepMins = glm::min(from, to) + lo - 1.f;
    sweep.sweepMaxs = glm::max(from, to) + hi + 1.f;
    sweep.halfspace = plane;
    sweep.boxPlanes = box;
    sweep.turn      = turn;
    clipToBrush(sweep, br);
    tr.startsolid = sweep.startsolid;
    tr.allsolid   = sweep.startsolid && !sweep.getout;
    tr.fraction   = static_cast<float>(sweep.fraction);
    if (sweep.hitPlane)
    {
        VectorCopy(sweep.hitPlane->normal, tr.plane.normal);
        tr.plane.dist = static_cast<float>(sweep.hitPlane->dist);
    }
}
// A box (mins..maxs about the point) from start to end through a model's brushes, in its own space; Quake's trace.
Result boxTrace(const Brushes&   b,
                const hull_t&    hull0,
                int              head,
                const glm::vec3& start,
                const glm::vec3& mins,
                const glm::vec3& maxs,
                const glm::vec3& end,
                za::SizeT        base,
                const float*     halfspace,
                const BoxTurn*   turn,
                const Carved*    over,
                bool             clips,
                bool             oldSweep)
{
    Result   r{};
    trace_t& tr = r.trace;
    tr.fraction = 1.f;
    VectorCopy(end, tr.endpos);
    const glm::dvec3 centre = (glm::dvec3{mins} + glm::dvec3{maxs}) * 0.5;
    const glm::vec3  c{centre};
    Sweep            s{&b,
                       &hull0,
                       glm::dvec3{start} + centre,
                       glm::dvec3{end} + centre,
                       (glm::dvec3{maxs} - glm::dvec3{mins}) * 0.5,
                       glm::min(start, end) + mins - 1.f,
                       glm::max(start, end) + maxs + 1.f,
                       glm::min(start, end) + c - 1.f,
                       glm::max(start, end) + c + 1.f};
    s.base      = base;
    s.halfspace = halfspace;
    s.turn      = turn;
    s.over      = over;
    s.oldSweep  = oldSweep || (over && over->asks.oldSweep.loadRelaxed());
    if (head >= 0)
    {
        if (start == end && !halfspace)
        {
            s.startsolid = boxInSolid(b, hull0, head, s.start, s.ext, clips, base, over);
            s.getout     = !s.startsolid;
        }
        else
        {
            s.clips = clips && head == 0 && base == 0 && !b.leafClipStart.empty();
            if (s.clips)
            {
                ++b.stamp; // (only a sweep with the clip brushes reads it: one without writes nothing, any thread)
            }
            sweepNode(s, head, 0.0, 1.0, s.start, s.end);
        }
    }
    r.brushTests   = s.brushTests;
    r.carvedVisits = s.carvedVisits;
    r.pieceClips   = s.pieceClips;
    // Quake's allsolid: the whole move in solid; its trace then keeps fraction 1 and the end (SV_RecursiveHullCheck).
    const bool endsolid = s.startsolid && s.getout &&
                          (halfspace
                               ? boxTrace(b, hull0, head, end, mins, maxs, end, base, halfspace, turn, over, clips, oldSweep)
                                     .trace.startsolid
                               : boxInSolid(b, hull0, head, s.end, s.ext, clips, base, over));
    const bool allsolid = s.startsolid && (!s.getout || endsolid);
    tr.startsolid       = s.startsolid;
    tr.allsolid         = allsolid;
    tr.inopen           = !allsolid;
    if (allsolid || s.fraction >= 1.0)
    {
        return r;
    }
    tr.fraction = static_cast<float>(s.fraction);
    for (int i = 0; i < 3; ++i)
    {
        tr.endpos[i] = static_cast<float>(start[i] + s.fraction * (end[i] - start[i]));
    }
    if (s.hitPlane)
    {
        VectorCopy(s.hitPlane->normal, tr.plane.normal);
        const glm::dvec3 n{s.hitPlane->normal};
        tr.plane.dist = static_cast<float>(
            s.hitPlane->dist + (turn ? za::abs(glm::dot(n, turn->axes[0])) * turn->half.x +
                                           za::abs(glm::dot(n, turn->axes[1])) * turn->half.y +
                                           za::abs(glm::dot(n, turn->axes[2])) * turn->half.z
                                     : support(*s.hitPlane, s.ext)));
    }
    return r;
}
bool sameTrace(const trace_t& s, const trace_t& t)
{
    return s.allsolid == t.allsolid && s.startsolid == t.startsolid && s.inopen == t.inopen && s.inwater == t.inwater &&
           !ZA_MEMCMP(&s.fraction, &t.fraction, sizeof(s.fraction)) && !ZA_MEMCMP(s.endpos, t.endpos, sizeof(s.endpos)) &&
           !ZA_MEMCMP(s.plane.normal, t.plane.normal, sizeof(s.plane.normal)) &&
           !ZA_MEMCMP(&s.plane.dist, &t.plane.dist, sizeof(s.plane.dist));
}
// The world's leaf at p: its key in leafBrush (-1: none) and its contents.
int leafAt(const Brushes& b, const glm::dvec3& p, int& contents)
{
    const mplane_t* planes = carvedWorldModel()->hulls[0].planes; // (b: its brushes)
    int             num    = b.subs[0].head;
    int             key    = -1;
    while (num >= 0)
    {
        const mclipnode_t& node  = b.clipnodes[num];
        const mplane_t&    plane = planes[node.planenum];
        const double d = plane.type < 3
                             ? p[plane.type] - plane.dist
                             : glm::dot(p, glm::dvec3{plane.normal[0], plane.normal[1], plane.normal[2]}) - plane.dist;
        const int    side = d < 0.0 ? 1 : 0;
        key               = num * 2 + side;
        num               = node.children[side];
    }
    contents = num;
    return key;
}
} // namespace detail
namespace
{
[[nodiscard]] bool carvedIndex(const Carved& c, int brush, za::SizeT& i)
{
    const int k = brush - static_cast<int>(c.firstBrush);
    if (k < 0 || k >= static_cast<int>(c.pieceFirst.size()) || c.pieceFirst[static_cast<za::SizeT>(k)] < 0)
    {
        return false;
    }
    i = static_cast<za::SizeT>(k);
    return true;
}

// Carved brush i's tree (its root); null: few pieces (or the test aid's walk of them all).
[[nodiscard]] const PieceNode* treeOf(const Carved& c, za::SizeT i)
{
    if (i >= c.pieceTree.size() || c.pieceTree[i] < 0 || c.asks.walkAll.loadRelaxed())
    {
        return nullptr;
    }
    return &c.treeNodes[static_cast<za::SizeT>(c.pieceTree[i])];
}

constexpr za::SizeT treeMostWords = 256; // a gathered walk's pieces, 64 each: a brush of more is walked whole
constexpr int       treeMostDeep  = 64;  // a walk's nodes waiting (the tree halves: 2 a level)

// Carved brush i's pieces in the leaves the box lo..hi meets (and, with a sweep, its line: lineMeets), as bits in words
// (each once, in their order); false: they are to be walked whole (the box holds the whole tree and there is no line,
// or the brush has more pieces than bits).
[[nodiscard]] bool gatherPieces(
    const Carved&     c,
    const PieceNode&  root,
    za::SizeT         i,
    const glm::dvec3& lo,
    const glm::dvec3& hi,
    const Sweep*      line,
    za::U64*          words,
    za::SizeT&        numWords)
{
    numWords = (static_cast<za::SizeT>(c.pieceCount[i]) + 63) / 64;
    if (numWords > treeMostWords || (!line && lo.x <= root.lo.x && lo.y <= root.lo.y && lo.z <= root.lo.z &&
                                     hi.x >= root.hi.x && hi.y >= root.hi.y && hi.z >= root.hi.z))
    {
        return false;
    }
    for (za::SizeT w = 0; w < numWords; ++w)
    {
        words[w] = 0;
    }
    const PieceNode* nodes = c.treeNodes.data();
    const za::U32*   list  = c.treePieces.data();
    const PieceNode* wait[treeMostDeep];
    int              top = 0;
    wait[top++]          = &root;
    while (top > 0)
    {
        const PieceNode& n = *wait[--top];
        if (lo.x > n.hi.x || lo.y > n.hi.y || lo.z > n.hi.z || hi.x < n.lo.x || hi.y < n.lo.y || hi.z < n.lo.z ||
            (line && !lineMeets(*line, n.lo, n.hi)))
        {
            continue;
        }
        if (n.count == 0 && top + 2 <= treeMostDeep)
        {
            wait[top++] = nodes + n.first + 1;
            wait[top++] = nodes + n.first;
            continue;
        }
        if (n.count == 0)
        {
            return false; // (deeper than any tree made: walked whole)
        }
        for (za::U32 k = n.first, e = n.first + n.count; k < e; ++k)
        {
            words[list[k] >> 6] |= za::U64{1} << (list[k] & 63u);
        }
    }
    return true;
}

bool clipCarved(Sweep& s, int brush)
{
    za::SizeT i = 0;
    if (!carvedIndex(*s.over, brush, i))
    {
        return false;
    }
    ++s.carvedVisits;
    if (!s.oldSweep)
    {
        // Met already this sweep (another of its leaves): nothing to add (Sweep::met).
        for (int k = 0; k < s.numMet; ++k)
        {
            if (s.met[k] == i)
            {
                return true;
            }
        }
        if (s.numMet < static_cast<int>(sizeof(s.met) / sizeof(s.met[0])))
        {
            s.met[s.numMet++] = i;
        }
    }
    const Carved&  c     = *s.over;
    const Brushes* saved = s.b;
    s.b                  = &c.pieces; // (clipToBrush reads its planes from the sweep's brushes)
    const Brush* pieces  = c.pieces.brushes.data() + c.pieceFirst[i];
    // Its pieces met by the line (lineMeets; a box sweep's own, not a turned or halved one's) or, oldSweep, by the bounds.
    const Sweep* line = !s.oldSweep && !s.halfspace && !s.turn && !s.boxPlanes ? &s : nullptr;
    const auto   clip = [&s, line](const Brush& piece)
    {
        if (!sweepMisses(s, piece) && (!line || lineMeetsPiece(s, piece)))
        {
            ++s.pieceClips;
            clipToBrush(s, piece);
        }
    };
    // The pieces of the leaves the sweep meets, in their own order (a tie between two pieces' faces goes to the first).
    za::U64   words[treeMostWords];
    za::SizeT numWords = 0;
    if (const PieceNode* root = treeOf(c, i);
        root && gatherPieces(c, *root, i, glm::dvec3{s.sweepMins}, glm::dvec3{s.sweepMaxs}, line, words, numWords))
    {
        for (za::SizeT w = 0; w < numWords; ++w)
        {
            for (za::U64 bits = words[w]; bits != 0; bits &= bits - 1)
            {
                clip(pieces[w * 64 + static_cast<za::SizeT>(ZA_CTZLL(bits))]);
            }
        }
        s.b = saved;
        return true;
    }
    // (crouchfps: a line near a carve walks some 30 pieces and meets none's box: those left here, not a call each)
    for (int k = 0, e = c.pieceCount[i]; k < e; ++k)
    {
        clip(pieces[k]);
    }
    s.b = saved;
    return true;
}

// Whether a piece of carved brush i (carvedIndex's) overlaps the box at p (a point: ext 0).
[[nodiscard]] bool pieceHolds(const Carved& c, za::SizeT i, const glm::dvec3& p, const glm::dvec3& ext)
{
    const Brush* pieces = c.pieces.brushes.data() + c.pieceFirst[i];
    if (const PieceNode* root = treeOf(c, i))
    {
        const glm::dvec3 lo = p - glm::abs(ext), hi = p + glm::abs(ext);
        const PieceNode* nodes = c.treeNodes.data();
        const za::U32*   list  = c.treePieces.data();
        const PieceNode* wait[treeMostDeep];
        int              top  = 0;
        bool             deep = false;
        wait[top++]           = root;
        while (top > 0 && !deep)
        {
            const PieceNode& n = *wait[--top];
            if (lo.x > n.hi.x || lo.y > n.hi.y || lo.z > n.hi.z || hi.x < n.lo.x || hi.y < n.lo.y || hi.z < n.lo.z)
            {
                continue;
            }
            if (n.count == 0)
            {
                deep = top + 2 > treeMostDeep; // (deeper than any tree made: walked whole, below)
                if (!deep)
                {
                    wait[top++] = nodes + n.first + 1;
                    wait[top++] = nodes + n.first;
                }
                continue;
            }
            for (za::U32 k = n.first, e = n.first + n.count; k < e; ++k)
            {
                if (boxInBrush(c.pieces, pieces[list[k]], p, ext))
                {
                    return true;
                }
            }
        }
        if (!deep)
        {
            return false;
        }
    }
    for (int k = 0, e = c.pieceCount[i]; k < e; ++k)
    {
        if (boxInBrush(c.pieces, pieces[k], p, ext))
        {
            return true;
        }
    }
    return false;
}

int boxInCarved(const Carved& c, int brush, const glm::dvec3& p, const glm::dvec3& ext)
{
    za::SizeT i = 0;
    if (!carvedIndex(c, brush, i))
    {
        return -1;
    }
    return pieceHolds(c, i, p, ext) ? 1 : 0;
}

} // namespace
namespace
{
struct TreeItem
{
    glm::vec3 lo, hi; // the piece's reach
    za::U32   piece;
};
constexpr za::SizeT treeLeafMost = 4;

// items[begin, end) as treeNodes[node]: a leaf of them, or halved at the middle one along the longest side of their
// centres' bounds.
void makePieceNode(za::Vector<PieceNode>& treeNodes,
                   za::Vector<za::U32>&   treePieces,
                   za::Vector<TreeItem>&  items,
                   za::SizeT              node,
                   za::SizeT              begin,
                   za::SizeT              end)
{
    glm::vec3 lo{1e30f}, hi{-1e30f}, clo{1e30f}, chi{-1e30f};
    for (za::SizeT k = begin; k < end; ++k)
    {
        lo                 = glm::min(lo, items[k].lo);
        hi                 = glm::max(hi, items[k].hi);
        const glm::vec3 at = items[k].lo + items[k].hi;
        clo                = glm::min(clo, at);
        chi                = glm::max(chi, at);
    }
    treeNodes[node].lo = lo;
    treeNodes[node].hi = hi;
    if (end - begin <= treeLeafMost)
    {
        treeNodes[node].first = static_cast<za::U32>(treePieces.size());
        treeNodes[node].count = static_cast<za::U32>(end - begin);
        for (za::SizeT k = begin; k < end; ++k)
        {
            treePieces.pushBack(items[k].piece);
        }
        return;
    }
    const glm::vec3 size = chi - clo;
    const int       axis = size.x >= size.y && size.x >= size.z ? 0 : size.y >= size.z ? 1 : 2;
    const za::SizeT mid  = begin + (end - begin) / 2;
    za::nthElement(items.begin() + begin,
                   items.begin() + mid,
                   items.begin() + end,
                   [axis](const TreeItem& x, const TreeItem& y)
    { return x.lo[axis] + x.hi[axis] < y.lo[axis] + y.hi[axis]; });
    const za::SizeT child = treeNodes.size();
    treeNodes[node].first = static_cast<za::U32>(child);
    treeNodes[node].count = 0;
    treeNodes.resize(child + 2);
    makePieceNode(treeNodes, treePieces, items, child, begin, mid);
    makePieceNode(treeNodes, treePieces, items, child + 1, mid, end);
}
} // namespace
namespace detail
{
void makePieceTrees(const Brushes&         pieces,
                    const za::Vector<int>& first,
                    const za::Vector<int>& count,
                    za::Vector<int>&       pieceTree,
                    za::Vector<PieceNode>& treeNodes,
                    za::Vector<za::U32>&   treePieces)
{
    pieceTree.clear();
    pieceTree.resize(first.size(), -1);
    treeNodes.clear();
    treePieces.clear();
    za::Vector<TreeItem> items;
    for (za::SizeT i = 0; i < first.size() && i < count.size(); ++i)
    {
        if (first[i] < 0 || count[i] < pieceTreeFewest)
        {
            continue;
        }
        const Brush*    brushes = pieces.brushes.data() + first[i];
        const za::SizeT num     = static_cast<za::SizeT>(count[i]);
        items.clear();
        for (za::SizeT k = 0; k < num; ++k)
        {
            // A piece's reach: its bounds and what its planes may hold past them. A box met by the planes' test
            // (boxInBrush) is inside the piece's axial bevels, which are its bounds, but for pieceReach.
            const Brush& br  = brushes[k];
            const float  pad = pieceReach(br);
            items.pushBack(TreeItem{br.mins - pad, br.maxs + pad, static_cast<za::U32>(k)});
        }
        pieceTree[i] = static_cast<int>(treeNodes.size());
        treeNodes.resize(treeNodes.size() + 1);
        makePieceNode(treeNodes, treePieces, items, treeNodes.size() - 1, 0, num);
    }
}
} // namespace detail
bool worldSolidPlanes(int i, glm::dvec3& lo, glm::dvec3& hi, za::Vector<glm::dvec4>& planes)
{
    planes.clear();
    const Brushes* b = publishedBrushes();
    if (!b || i < 0 || i >= static_cast<int>(carved.numBrushes))
    {
        return false;
    }
    const Brush& br = b->brushes[carved.firstBrush + static_cast<za::U32>(i)];
    lo              = glm::dvec3{br.mins};
    hi              = glm::dvec3{br.maxs};
    for (za::U32 k = 0; k < br.count; ++k)
    {
        const Plane& q = b->planes[br.first + k];
        planes.pushBack(glm::dvec4{glm::dvec3{q.normal}, static_cast<double>(q.dist)});
    }
    return true;
}
bool carvedReach(const glm::vec3& lo, const glm::vec3& hi)
{
    const qmodel_t* world = carvedWorldModel();
    if (carved.boxes.empty() || !world || carved.clipnodes != world->hulls[0].clipnodes)
    {
        return false;
    }
    if (lo.x > carved.allHi.x || lo.y > carved.allHi.y || lo.z > carved.allHi.z || hi.x < carved.allLo.x ||
        hi.y < carved.allLo.y || hi.z < carved.allLo.z)
    {
        return false;
    }
    const auto meets = [&lo, &hi](const glm::vec3* b)
    { return lo.x <= b[1].x && lo.y <= b[1].y && lo.z <= b[1].z && hi.x >= b[0].x && hi.y >= b[0].y && hi.z >= b[0].z; };
    for (za::SizeT k = 0; k + 1 < carved.blocks.size(); k += 2)
    {
        if (!meets(&carved.blocks[k]))
        {
            continue;
        }
        const za::SizeT end = za::min((k + 2) * boxBlock, carved.boxes.size());
        for (za::SizeT i = k * boxBlock; i + 1 < end; i += 2)
        {
            if (meets(&carved.boxes[i]))
            {
                return true;
            }
        }
    }
    return false;
}

namespace
{
// One of the game's asks of the carved world, counted and timed while vr_hull_carved time is on.
struct AskTimer
{
    AskCell<za::U64>* calls;
    AskCell<za::U64>* ns;
    za::I64           t0;
    AskTimer(AskCell<za::U64>& theCalls, AskCell<za::U64>& theNs) :
        calls{carved.asks.on.loadRelaxed() ? &theCalls : nullptr},
        ns{&theNs},
        t0{calls ? za::Clock::nowNanoseconds() : 0}
    {
    }
    ~AskTimer()
    {
        if (calls)
        {
            calls->fetchAddRelaxed(1);
            ns->fetchAddRelaxed(static_cast<za::U64>(za::Clock::nowNanoseconds() - t0));
        }
    }
    AskTimer(const AskTimer&)            = delete;
    AskTimer& operator=(const AskTimer&) = delete;
};
} // namespace

bool carvedTrace(const glm::vec3& start, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& end, bool clips, trace_t& trace)
{
    const Brushes* b = publishedBrushes();
    if (!b)
    {
        return false;
    }
    const hull_t& hull0 = carvedWorldModel()->hulls[0];
    Result        r{};
    {
        const AskTimer timer{carved.asks.traces, carved.asks.traceNs};
        r = boxTrace(*b, hull0, b->subs[0].head, start, mins, maxs, end, 0, nullptr, nullptr, &carved, clips);
    }
    if (carved.asks.on.loadRelaxed())
    {
        carved.asks.visits.fetchAddRelaxed(static_cast<za::U64>(r.carvedVisits));
        carved.asks.pieceClips.fetchAddRelaxed(static_cast<za::U64>(r.pieceClips));
    }
    if (carved.asks.verify.loadRelaxed())
    {
        const Result old = boxTrace(*b, hull0, b->subs[0].head, start, mins, maxs, end, 0, nullptr, nullptr, &carved, clips, true);
        carved.asks.verified.fetchAddRelaxed(1);
        if (!sameTrace(r.trace, old.trace))
        {
            carved.asks.mismatches.fetchAddRelaxed(1);
        }
    }
    trace = r.trace;
    return true;
}

bool carvedContents(const glm::vec3& p, int& contents)
{
    if (!carvedReach(p, p))
    {
        return false;
    }
    const Brushes* b = publishedBrushes();
    if (!b)
    {
        return false;
    }
    const AskTimer   timer{carved.asks.contents, carved.asks.contentsNs};
    const glm::dvec3 q{p};
    const int        key = leafAt(*b, q, contents);
    za::SizeT        i   = 0;
    if (key < 0 || !carvedIndex(carved, b->leafBrush[static_cast<za::SizeT>(key)], i))
    {
        return true; // (the leaf as compiled: not a carved brush's)
    }
    contents = pieceHolds(carved, i, q, glm::dvec3{0.0}) ? CONTENTS_SOLID : CONTENTS_EMPTY;
    return true;
}

} // namespace qvr::hull
#undef QVR_NOINLINE

extern "C" int VR_GeomodClipWorld(const float* start, const float* mins, const float* maxs, const float* end, trace_t* trace, int rocket)
{
    using namespace qvr;
    if (geomod::boxCount() == 0)
    {
        return 0;
    }
    const glm::vec3 s{start[0], start[1], start[2]}, e{end[0], end[1], end[2]};
    const glm::vec3 mn{mins[0], mins[1], mins[2]}, mx{maxs[0], maxs[1], maxs[2]};
    if (!hull::carvedReach(glm::min(s, e) + mn - 1.f, glm::max(s, e) + mx + 1.f))
    {
        return 0;
    }
    QVR_TRACY_SCOPE(tracyZone, "carved world trace");
    const bool clips = !rocket && (mx.x > mn.x || mx.y > mn.y || mx.z > mn.z);
    return hull::carvedTrace(s, mn, mx, e, clips, *trace) ? 1 : 0;
}
