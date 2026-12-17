#include "q_types.h"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "vr_hull_query.hpp"
#include "vr_geomod.hpp"
#include "vr_api_phys.h"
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
                bool             clips)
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
    r.brushTests = s.brushTests;
    // Quake's allsolid: the whole move in solid; its trace then keeps fraction 1 and the end (SV_RecursiveHullCheck).
    const bool endsolid = s.startsolid && s.getout &&
                          (halfspace ? boxTrace(b, hull0, head, end, mins, maxs, end, base, halfspace, turn, over, clips)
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

bool clipCarved(Sweep& s, int brush)
{
    za::SizeT i = 0;
    if (!carvedIndex(*s.over, brush, i))
    {
        return false;
    }
    const Carved&  c     = *s.over;
    const Brushes* saved = s.b;
    s.b                  = &c.pieces; // (clipToBrush reads its planes from the sweep's brushes)
    // (crouchfps: a line near a carve walks some 30 pieces and meets none's box: those left here, not a call each)
    for (int k = c.pieceFirst[i], e = c.pieceFirst[i] + c.pieceCount[i]; k < e; ++k)
    {
        const Brush& piece = c.pieces.brushes[static_cast<za::SizeT>(k)];
        if (!sweepMisses(s, piece))
        {
            clipToBrush(s, piece);
        }
    }
    s.b = saved;
    return true;
}

int boxInCarved(const Carved& c, int brush, const glm::dvec3& p, const glm::dvec3& ext)
{
    za::SizeT i = 0;
    if (!carvedIndex(c, brush, i))
    {
        return -1;
    }
    for (int k = c.pieceFirst[i], e = c.pieceFirst[i] + c.pieceCount[i]; k < e; ++k)
    {
        if (boxInBrush(c.pieces, c.pieces.brushes[static_cast<za::SizeT>(k)], p, ext))
        {
            return 1;
        }
    }
    return 0;
}

} // namespace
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

bool carvedTrace(const glm::vec3& start, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& end, bool clips, trace_t& trace)
{
    const Brushes* b = publishedBrushes();
    if (!b)
    {
        return false;
    }
    trace = boxTrace(*b, carvedWorldModel()->hulls[0], b->subs[0].head, start, mins, maxs, end, 0, nullptr, nullptr, &carved, clips)
                .trace;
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
    const glm::dvec3 q{p};
    const int        key = leafAt(*b, q, contents);
    za::SizeT        i   = 0;
    if (key < 0 || !carvedIndex(carved, b->leafBrush[static_cast<za::SizeT>(key)], i))
    {
        return true; // (the leaf as compiled: not a carved brush's)
    }
    contents = CONTENTS_EMPTY;
    for (int k = carved.pieceFirst[i], e = carved.pieceFirst[i] + carved.pieceCount[i]; k < e; ++k)
    {
        if (boxInBrush(carved.pieces, carved.pieces.brushes[static_cast<za::SizeT>(k)], q, glm::dvec3{0.0}))
        {
            contents = CONTENTS_SOLID;
            break;
        }
    }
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
    const bool clips = !rocket && (mx.x > mn.x || mx.y > mn.y || mx.z > mn.z);
    return hull::carvedTrace(s, mn, mx, e, clips, *trace) ? 1 : 0;
}
