// vr_hull.cpp -- see vr_hull.hpp.

#include <limits.h>
#include <stdio.h>
#include "q_types.h"
#include "cvar_type.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>
#include "q_limits.h"
#include "vr_carveperf.hpp"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "vr_map_resources.hpp"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Trait/EnableTrivialRelocation.hpp"
#include "Zancle/Trait/IsTriviallyRelocatable.hpp"
#include "vr_engine_server.hpp"
#include "vr_hull.hpp"
#include "vr_blastkinds.hpp"
#include "vr_brushlight.hpp" // (geomodperf2: its bake stopped before the carved world changes)
#include "vr_profile.h"
#include "vr_hull_internal.hpp"
#include "vr_geom.hpp"
#include "vr_alloccount.hpp"
#include "vr_brushes.hpp"
#include "vr_diskcache.hpp"
#include "vr_api_runtime.h"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_hull.hpp"
#include "cvars/vr_cvars_enemy.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "cvars/vr_cvars_stealth.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "vr_files.hpp"
#include "vr_slide.hpp"
#include "vr_player_dimensions.hpp"
#include "vr_server.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/StablePartition.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

namespace qvr::hull::detail
{
mem::Cache<Brushes>      built{"hull brushes", mem::MapChange};
mem::Cache<Tree>         tree{"hull tree", mem::MapChange};
mem::Cache<MonsterTrees> monsterTrees{"hull monster trees", mem::MapChange};
mem::Cache<KeptMaps>     kept{"hull kept maps", mem::Never};
} // namespace qvr::hull::detail

namespace qvr::hull
{
using namespace detail;

namespace
{

#ifdef _MSC_VER
    #define QVR_NOINLINE __declspec(noinline)
#else
    #define QVR_NOINLINE __attribute__((noinline))
#endif

constexpr double distEpsilon = 0.03125;  // Quake's DIST_EPSILON: how far a move stops short of a surface
constexpr double onEpsilon   = 0.001;    // a winding's point this close to a plane is on it (the build)
constexpr double bogus       = 262144.0; // a plane's first winding, far past any map (BSP2's included)
constexpr float headTop = 5.f; // units: the top of a player's head over the headset's middle (hitBox; QC VR_SHOT_OVER_HEAD)

// Its heap bytes (a kept map's: KeptMap).

// ---------------------------------------------------------------------------------------------------------------
// The build: hull 0's tree walked from each model's head node, a convex polytope (faces with their windings)
// split by each node's plane on the way down; at a solid (or sky: solid to Quake's clipping hulls) leaf what is
// left is that leaf's brush.

// A face's points, in place up to 5 (PROFILING_2026-10.md, "Hull build: the containers": a winding starts as 4 points
// and gains one at most a cut; measured on warden, ad_grendel, e4m7 and e1m1: 4.1-4.6 points on average, 9 at the 99th
// percentile, 24 at most). Over 5 they spill to the heap. It was 8 (98.5% of warden's and 99.97% of the others' fit),
// but the pieces held at once are most of a big map's build memory, a face's in place points most of a piece's bytes:
// vrstart's 7 trees' pieces at once 1.06 to 0.86 GB, no slower (archive/ROUND21.md, "The hull build's memory").
constexpr za::SizeT windingInline = 5;
using Winding                     = za::SmallVector<glm::dvec3, windingInline>;

struct Face
{
    glm::dvec3 normal{}; // outward
    double     dist{};
    Winding    w; // empty: the plane bounds the piece but its face was lost to the epsilon (the plane is kept)
    int tag = -1; // method A's build (Tree): the face's plane in the tree's table while not yet split on, else -1
    ZA_ENABLE_TRIVIAL_RELOCATION_IF(za::isTriviallyRelocatable<Winding>); // (Poly's growth: a copy of its bytes)
};
using Poly = za::Vector<Face>;

Winding baseWinding(const glm::dvec3& n, double d)
{
    const glm::dvec3 a     = glm::abs(n);
    glm::dvec3       up    = (a.z >= a.x && a.z >= a.y) ? glm::dvec3{1.0, 0.0, 0.0} : glm::dvec3{0.0, 0.0, 1.0};
    up                     = glm::normalize(up - n * glm::dot(up, n));
    const glm::dvec3 right = glm::cross(up, n) * bogus;
    up *= bogus;
    const glm::dvec3 org = n * d;
    return {org - right + up, org + right + up, org + right - up, org - right - up};
}

// The part of `in` on the kept side of the plane (front: dot(n, p) >= d).
void clipWinding(const Winding& in, const glm::dvec3& n, double d, bool keepFront, Winding& out)
{
    out.clear();
    const za::SizeT count = in.size();
    if (count < 3)
    {
        return;
    }
    const double sign = keepFront ? 1.0 : -1.0;
    // The points' distances and sides: in place for a winding of up to 64 points (all of them in practice: 24 at most
    // measured; the heap's two allocations a call were a third of a large map's hull build, its threads queueing on the
    // heap's lock), on the heap above.
    za::SmallVector<double, 64> dists;
    za::SmallVector<int, 64>    sides;
    dists.resize(count);
    sides.resize(count);
    bool anyBack = false, anyFront = false;
    for (za::SizeT i = 0; i < count; ++i)
    {
        dists[i] = (glm::dot(n, in[i]) - d) * sign;
        sides[i] = dists[i] > onEpsilon ? 1 : (dists[i] < -onEpsilon ? -1 : 0);
        anyFront = anyFront || sides[i] > 0;
        anyBack  = anyBack || sides[i] < 0;
    }
    if (!anyBack)
    {
        out = in;
        return;
    }
    if (!anyFront)
    {
        return;
    }
    // (A convex winding cut by a plane gains one point at most: up to windingInline - 1 points in, it stays in place.)
    for (za::SizeT i = 0; i < count; ++i)
    {
        const za::SizeT j = (i + 1) % count;
        if (sides[i] >= 0)
        {
            out.pushBack(in[i]);
        }
        if (sides[i] == 0 || sides[j] == 0 || sides[i] == sides[j])
        {
            continue;
        }
        const double t = dists[i] / (dists[i] - dists[j]);
        out.pushBack(in[i] + (in[j] - in[i]) * t);
    }
    if (out.size() < 3)
    {
        out.clear();
    }
}

// `in` split by a plane into its front's part and its back's (as clipWinding keeping each side: the same points), from
// its points' distances to the plane (dists: dot(n, p) - d, as clipWinding computes them), worked out once for both.
void splitWinding(const Winding& in, const double* dists, Winding& front, Winding& back)
{
    front.clear();
    back.clear();
    const za::SizeT count = in.size();
    if (count < 3)
    {
        return;
    }
    za::SmallVector<int, 64> sides;
    sides.resize(count);
    bool anyBack = false, anyFront = false;
    for (za::SizeT i = 0; i < count; ++i)
    {
        sides[i] = dists[i] > onEpsilon ? 1 : (dists[i] < -onEpsilon ? -1 : 0);
        anyFront = anyFront || sides[i] > 0;
        anyBack  = anyBack || sides[i] < 0;
    }
    if (!anyBack || !anyFront)
    {
        // all on one side (or on the plane): that side keeps it whole, the other gets nothing (on the plane: both whole)
        if (!anyBack)
        {
            front = in;
        }
        if (!anyFront)
        {
            back = in;
        }
        return;
    }
    // (the back's distances are the front's negated: the same sides turned, the same crossing points, as
    // (-a) / ((-a) - (-b)) is a / (a - b) exactly)
    for (za::SizeT i = 0; i < count; ++i)
    {
        const za::SizeT j = (i + 1) % count;
        if (sides[i] >= 0)
        {
            front.pushBack(in[i]);
        }
        if (sides[i] <= 0)
        {
            back.pushBack(in[i]);
        }
        if (sides[i] == 0 || sides[j] == 0 || sides[i] == sides[j])
        {
            continue;
        }
        const double     t = dists[i] / (dists[i] - dists[j]);
        const glm::dvec3 p = in[i] + (in[j] - in[i]) * t;
        front.pushBack(p);
        back.pushBack(p);
    }
    if (front.size() < 3)
    {
        front.clear();
    }
    if (back.size() < 3)
    {
        back.clear();
    }
}

// `p` split by the plane: front (dot(n, x) >= d) and back. A side the plane leaves nothing of stays empty. Returns the
// side p went to whole (0 front, 1 back; -1: cut, or nothing of it), and its points' distances' range (tlo, thi).
int splitPoly(Poly&& p, const glm::dvec3& n, double d, Poly& front, Poly& back, double& tlo, double& thi)
{
    front.clear();
    back.clear();
    // The points' distances, face after face (in place for the usual pieces: 6-8 faces of 4-5 points), kept for the
    // faces' splits.
    za::SmallVector<double, 96> dists;
    double                      lo = 1e300, hi = -1e300;
    // The faces each side can get (all but those splitWinding leaves wholly to the other side): what each side's Poly
    // is given room for (not all of p's: the pieces held at once are most of the build's memory).
    za::SizeT frontFaces = 0, backFaces = 0;
    for (const Face& f : p)
    {
        double flo = 1e300, fhi = -1e300;
        for (const glm::dvec3& v : f.w)
        {
            const double t = glm::dot(n, v) - d;
            dists.pushBack(t);
            flo = za::min(flo, t);
            fhi = za::max(fhi, t);
        }
        lo               = za::min(lo, flo);
        hi               = za::max(hi, fhi);
        const bool whole = f.w.size() >= 3;
        frontFaces += !(whole && flo < -onEpsilon && fhi <= onEpsilon);
        backFaces += !(whole && fhi > onEpsilon && flo >= -onEpsilon);
    }
    tlo = lo;
    thi = hi;
    if (lo > hi) // no points at all: nothing left
    {
        return -1;
    }
    if (lo >= -onEpsilon)
    {
        front = ZA_MOVE(p);
        return 0;
    }
    if (hi <= onEpsilon)
    {
        back = ZA_MOVE(p);
        return 1;
    }
    // The cap: the plane's winding clipped by each face in turn (two windings, each clip into the other).
    Winding caps[2] = {baseWinding(n, d), {}};
    int     cap     = 0;
    front.reserve(frontFaces + 1); // (and the cap: references stay valid)
    back.reserve(backFaces + 1);
    const double* at = dists.data();
    for (Face& f : p)
    {
        clipWinding(caps[cap], f.normal, f.dist, false, caps[cap ^ 1]);
        cap ^= 1;
        if (f.w.empty())
        {
            front.pushBack(f);
            back.pushBack(f);
            continue;
        }
        // Each side's face split straight into its place, taken back if nothing is left of it, unless nothing is left
        // on both sides (a sliver of a face lost to the epsilon): its plane still bounds both pieces. Dropped, a piece
        // could lose its only bound that way (found with a monster's 24-wide hull on e1m4: a piece reaching to the
        // bogus winding's end, its leaf solid out in the open).
        Face& ff  = front.emplaceBack();
        ff.normal = f.normal;
        ff.dist   = f.dist;
        ff.tag    = f.tag;
        Face& bf  = back.emplaceBack();
        bf.normal = f.normal;
        bf.dist   = f.dist;
        bf.tag    = f.tag;
        splitWinding(f.w, at, ff.w, bf.w);
        at += f.w.size();
        const bool frontLeft = !ff.w.empty(), backLeft = !bf.w.empty();
        if (frontLeft != backLeft)
        {
            (frontLeft ? back : front).popBack();
        }
    }
    // The cap's plane bounds both pieces even when its face is lost to the epsilon.
    front.pushBack(Face{-n, -d, caps[cap]});
    back.pushBack(Face{n, d, ZA_MOVE(caps[cap])});
    return -1;
}

void splitPoly(Poly&& p, const glm::dvec3& n, double d, Poly& front, Poly& back)
{
    double tlo, thi;
    (void)splitPoly(ZA_MOVE(p), n, d, front, back, tlo, thi);
}

// Each face's winding from the planes alone: its plane's clipped by every other face's.
void closeFaces(Poly& p)
{
    Winding tmp;
    for (Face& f : p)
    {
        f.w = baseWinding(f.normal, f.dist);
        for (const Face& g : p)
        {
            if (&g != &f)
            {
                clipWinding(f.w, g.normal, g.dist, false, tmp);
                f.w = tmp;
            }
        }
    }
}

// The bounds of the faces' points; false if there are none.
bool polyBounds(const Poly& p, glm::dvec3& lo, glm::dvec3& hi)
{
    lo = glm::dvec3{1e300};
    hi = glm::dvec3{-1e300};
    for (const Face& f : p)
    {
        for (const glm::dvec3& v : f.w)
        {
            lo = glm::min(lo, v);
            hi = glm::max(hi, v);
        }
    }
    return lo.x <= hi.x;
}

// Whether points spanning rlo..rhi (any: there are some) reach more than half a unit past lo..hi.
bool reachesPast(bool any, const glm::dvec3& rlo, const glm::dvec3& rhi, const glm::dvec3& lo, const glm::dvec3& hi)
{
    return any && (glm::any(glm::lessThan(rlo, lo - 0.5)) || glm::any(glm::greaterThan(rhi, hi + 0.5)));
}

Poly boxPoly(const glm::dvec3& mins, const glm::dvec3& maxs)
{
    Poly p;
    for (int axis = 0; axis < 3; ++axis)
    {
        for (int s = 0; s < 2; ++s)
        {
            glm::dvec3 n{0.0};
            n[axis] = s ? 1.0 : -1.0;
            p.pushBack(Face{n, s ? maxs[axis] : -mins[axis], {}});
        }
    }
    closeFaces(p);
    return p;
}

bool hasPlane(const Brushes& b, za::SizeT first, const glm::dvec3& n, double d)
{
    for (za::SizeT i = first; i < b.planes.size(); ++i)
    {
        const Plane& q = b.planes[i];
        if (glm::dot(glm::dvec3{q.normal}, n) > 1.0 - 1e-6 && za::abs(q.dist - d) < 0.01)
        {
            return true;
        }
    }
    return false;
}

bool hasNormal(const Brushes& b, za::SizeT first, const glm::dvec3& n)
{
    for (za::SizeT i = first; i < b.planes.size(); ++i)
    {
        if (glm::dot(glm::dvec3{b.planes[i].normal}, n) > 1.0 - 1e-6)
        {
            return true;
        }
    }
    return false;
}

// A solid leaf's piece as a brush: its faces' planes, then Quake 2's bevels (qbsp's AddBrushBevels) so that a box's
// sweep meets it where the box meets it, not where the planes' extensions do past its edges and corners.
int emitBrush(Brushes& b, const Poly& p)
{
    glm::dvec3 lo{1e300}, hi{-1e300};
    for (const Face& f : p)
    {
        for (const glm::dvec3& v : f.w)
        {
            lo = glm::min(lo, v);
            hi = glm::max(hi, v);
        }
    }
    if (lo.x > hi.x || hi.x - lo.x < onEpsilon || hi.y - lo.y < onEpsilon || hi.z - lo.z < onEpsilon)
    {
        ++b.dropped;
        return -1;
    }
    const za::SizeT first = b.planes.size();
    for (const Face& f : p)
    {
        if (!hasPlane(b, first, f.normal, f.dist))
        {
            b.planes.pushBack(Plane{glm::vec3{f.normal}, static_cast<float>(f.dist), 1.f});
        }
    }
    // Axial bevels: the piece's bounds, where no face already faces that way.
    for (int axis = 0; axis < 3; ++axis)
    {
        for (int s = 0; s < 2; ++s)
        {
            glm::dvec3 n{0.0};
            n[axis] = s ? 1.0 : -1.0;
            if (!hasNormal(b, first, n))
            {
                b.planes.pushBack(Plane{glm::vec3{n}, static_cast<float>(s ? hi[axis] : -lo[axis]), 1.f});
                ++b.bevels;
            }
        }
    }
    // Edge bevels: along each slanted edge, the planes through it square to an axis that have the whole piece behind.
    for (const Face& f : p)
    {
        const za::SizeT count = f.w.size();
        for (za::SizeT i = 0; i < count; ++i)
        {
            const glm::dvec3& a   = f.w[i];
            glm::dvec3        e   = f.w[(i + 1) % count] - a;
            const double      len = glm::length(e);
            if (len < 0.5)
            {
                continue;
            }
            e /= len;
            if (za::abs(e.x) > 0.9999 || za::abs(e.y) > 0.9999 || za::abs(e.z) > 0.9999)
            {
                continue; // an axial edge: the axial bevels have it
            }
            for (int axis = 0; axis < 3; ++axis)
            {
                for (int s = 0; s < 2; ++s)
                {
                    glm::dvec3 ax{0.0};
                    ax[axis]        = s ? 1.0 : -1.0;
                    glm::dvec3   n  = glm::cross(e, ax);
                    const double nl = glm::length(n);
                    if (nl < 0.5)
                    {
                        continue;
                    }
                    n /= nl;
                    const double d = glm::dot(a, n);
                    if (hasPlane(b, first, n, d))
                    {
                        continue;
                    }
                    bool behind = true;
                    for (const Face& g : p)
                    {
                        for (const glm::dvec3& v : g.w)
                        {
                            if (glm::dot(v, n) - d > 0.1)
                            {
                                behind = false;
                                break;
                            }
                        }
                        if (!behind)
                        {
                            break;
                        }
                    }
                    if (behind)
                    {
                        b.planes.pushBack(Plane{glm::vec3{n}, static_cast<float>(d), 1.f});
                        ++b.bevels;
                    }
                }
            }
        }
    }
    b.brushes.pushBack(
        Brush{static_cast<za::U32>(first), static_cast<za::U32>(b.planes.size() - first), glm::vec3{lo}, glm::vec3{hi}, false});
    return static_cast<int>(b.brushes.size()) - 1;
}

bool solidContents(int contents)
{
    return contents == CONTENTS_SOLID || contents == CONTENTS_SKY;
}

// Each solid leaf's piece to onSolid(node, side, piece).
template <class OnSolid>
void walk(const hull_t& hull, int num, Poly&& poly, OnSolid& onSolid)
{
    if (num < hull.firstclipnode || num > hull.lastclipnode)
    {
        return;
    }
    const mclipnode_t& node  = hull.clipnodes[num];
    const mplane_t&    plane = hull.planes[node.planenum];
    Poly               parts[2];
    splitPoly(ZA_MOVE(poly), glm::dvec3{plane.normal[0], plane.normal[1], plane.normal[2]}, plane.dist, parts[0], parts[1]);
    for (int side = 0; side < 2; ++side)
    {
        const int child = node.children[side];
        if (parts[side].empty())
        {
            continue;
        }
        if (child >= 0)
        {
            walk(hull, child, ZA_MOVE(parts[side]), onSolid);
        }
        else if (solidContents(child))
        {
            onSolid(num, side, parts[side]);
        }
    }
}

// The walk shared out on the game's thread pool: the tree's top `walkSplitDepth` levels split here, in the walk's
// order, into items: the subtrees below them, and the solid leaves' pieces met on the way down; each item then walked
// on its own (a worker's or this thread) with its own output, and the outputs merged in the items' order: the same
// pieces, in the same order, as the walk on one thread.
constexpr int walkSplitDepth = 9; // up to 512 subtrees

struct WalkItem
{
    int  num;  // the subtree's node; a piece's: its leaf's parent node
    int  side; // -1: the subtree from num; 0, 1: that child of num, a solid leaf, and its piece
    Poly poly;
};

void splitTop(const hull_t& hull, int num, Poly&& poly, int depth, za::Vector<WalkItem>& items)
{
    if (num < hull.firstclipnode || num > hull.lastclipnode)
    {
        return;
    }
    if (depth == 0)
    {
        items.pushBack(WalkItem{num, -1, ZA_MOVE(poly)});
        return;
    }
    const mclipnode_t& node  = hull.clipnodes[num];
    const mplane_t&    plane = hull.planes[node.planenum];
    Poly               parts[2];
    splitPoly(ZA_MOVE(poly), glm::dvec3{plane.normal[0], plane.normal[1], plane.normal[2]}, plane.dist, parts[0], parts[1]);
    for (int side = 0; side < 2; ++side)
    {
        const int child = node.children[side];
        if (parts[side].empty())
        {
            continue;
        }
        if (child >= 0)
        {
            splitTop(hull, child, ZA_MOVE(parts[side]), depth - 1, items);
        }
        else if (solidContents(child))
        {
            items.pushBack(WalkItem{num, side, ZA_MOVE(parts[side])});
        }
    }
}

jobs::Site walkSite{"hull walk"}; // (its parallelFor: vr_jobs_sites)

// Each item walked (items[i]'s pieces to onSolid(num, side, piece, outs[i])), on the pool.
template <class Out, class OnSolid>
void walkItems(const hull_t& hull, za::Vector<WalkItem>& items, za::Vector<Out>& outs, const OnSolid& onSolid)
{
    outs.clear();
    outs.resize(items.size());
    jobs::parallelFor(walkSite,
                      items.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            Out& out = outs[i];
            auto on  = [&](int num, int side, const Poly& piece) { onSolid(num, side, piece, out); };
            if (items[i].side < 0)
            {
                walk(hull, items[i].num, ZA_MOVE(items[i].poly), on);
            }
            else
            {
                on(items[i].num, items[i].side, items[i].poly);
            }
            items[i].poly = Poly{};
        }
    });
}

void recoverClips(Brushes& b, qmodel_t* world);

// A model's brushes: hull 0's tree walked from its head node (numnodes: its hull 0's nodes; base: their leaves' place
// in leafBrush). Its bounds and a margin: the world's outside is solid in hull 0, cut off here (no one gets there).
void addSubModel(Brushes& b, const hull_t& hull0, int numnodes, za::U32 base, int head, const float* mins, const float* maxs)
{
    const auto first = static_cast<za::U32>(b.brushes.size());
    if (head >= 0 && head < numnodes)
    {
        hull_t h        = hull0;
        h.firstclipnode = 0;
        h.lastclipnode  = numnodes - 1;
        const glm::dvec3 margin{64.0};
        const glm::dvec3 lo      = glm::dvec3{mins[0], mins[1], mins[2]} - margin;
        const glm::dvec3 hi      = glm::dvec3{maxs[0], maxs[1], maxs[2]} + margin;
        auto             onSolid = [&b, base](int num, int side, const Poly& piece)
        { b.leafBrush[base + static_cast<za::SizeT>(num) * 2 + side] = emitBrush(b, piece); };
        walk(h, head, boxPoly(lo, hi), onSolid);
    }
    b.subs.pushBack(SubModel{hull0.clipnodes, head, base, first, static_cast<za::U32>(b.brushes.size()) - first});
}

// The map as brushes into b (the world's content: key).
} // namespace
namespace detail
{
void build(Brushes& b, qmodel_t* world, za::U64 key)
{
    const auto    t0    = za::Clock::nowNanoseconds();
    const hull_t& hull0 = world->hulls[0];
    b.clipnodes         = hull0.clipnodes;
    b.numnodes          = world->numnodes;
    b.planes.clear();
    b.brushes.clear();
    b.clips.clear();
    b.leafClipStart.clear();
    b.leafClipList.clear();
    b.clipStamp.clear();
    b.bevels      = 0;
    b.dropped     = 0;
    b.hull1Leaves = 0;
    b.leafBrush.clear();
    b.leafBrush.resize(static_cast<za::SizeT>(b.numnodes) * 2, -1);
    b.subs.clear();
    b.modelSub.clear();
    b.modelSub.resize(MAX_MODELS, -2);
    // The world's models (addSubModel's walk for each), their walks shared out on the pool together.
    hull_t h        = hull0;
    h.firstclipnode = 0;
    h.lastclipnode  = b.numnodes - 1;
    za::Vector<WalkItem>  items;
    za::Vector<za::SizeT> subEnd(static_cast<za::SizeT>(za::max(world->numsubmodels, 0)));
    for (int i = 0; i < world->numsubmodels; ++i)
    {
        const dmodel_t& sub  = world->submodels[i];
        const int       head = sub.headnode[0];
        if (head >= 0 && head < b.numnodes)
        {
            const glm::dvec3 margin{64.0};
            splitTop(h,
                     head,
                     boxPoly(glm::dvec3{sub.mins[0], sub.mins[1], sub.mins[2]} - margin,
                             glm::dvec3{sub.maxs[0], sub.maxs[1], sub.maxs[2]} + margin),
                     walkSplitDepth,
                     items);
        }
        subEnd[static_cast<za::SizeT>(i)] = items.size();
    }
    struct Out
    {
        Brushes                              b;      // the item's brushes and their planes, numbered from 0
        za::Vector<za::Pair<za::SizeT, int>> leaves; // (leaf key, its brush in b or -1)
    };
    za::Vector<Out> outs;
    walkItems(h, items, outs, [](int num, int side, const Poly& piece, Out& out) {
        out.leaves.emplaceBack(static_cast<za::SizeT>(num) * 2 + side, emitBrush(out.b, piece));
    });
    za::SizeT item = 0;
    for (int i = 0; i < world->numsubmodels; ++i)
    {
        const auto first = static_cast<za::U32>(b.brushes.size());
        for (; item < subEnd[static_cast<za::SizeT>(i)]; ++item)
        {
            Out&       o         = outs[item];
            const auto planeBase = static_cast<za::U32>(b.planes.size());
            const auto brushBase = static_cast<int>(b.brushes.size());
            b.planes.emplaceBackRange(o.b.planes.data(), o.b.planes.size());
            for (Brush br : o.b.brushes)
            {
                br.first += planeBase;
                b.brushes.pushBack(br);
            }
            for (const auto& [key, brush] : o.leaves)
            {
                b.leafBrush[key] = brush < 0 ? -1 : brush + brushBase;
            }
            b.bevels += o.b.bevels;
            b.dropped += o.b.dropped;
        }
        b.subs.pushBack(
            SubModel{hull0.clipnodes, world->submodels[i].headnode[0], 0, first, static_cast<za::U32>(b.brushes.size()) - first});
    }
    const auto t1 = za::Clock::nowNanoseconds();
    recoverClips(b, world);
    const auto t2 = za::Clock::nowNanoseconds();
    b.clipMs      = (static_cast<double>(t2 - t1) / 1e6);
    addHoles(b, world); // (after the clip brushes: the holes' brushes follow every model's own; b.holeMs)
    b.ms             = (static_cast<double>(t2 - t0) / 1e6);
    b.key            = key;
    b.worldSubs      = b.subs.size();
    b.worldPlanes    = b.planes.size();
    b.worldBrushes   = b.brushes.size();
    b.worldLeafBrush = b.leafBrush.size();
    b.worldBevels    = b.bevels;
    b.worldDropped   = b.dropped;
}
} // namespace detail
namespace
{

// What the map's brushes and compiled hulls are made from, hashed (they are kept for a load of a map with the same:
// keepForReload): hull 0's nodes (the brushes' walk), hull 1's (the clip brushes'), the planes, the models' heads and
// bounds, and the build's version (to be bumped when a change to the build changes its results). 2: the recovered clip
// brushes' bounds grown for the lowest box, lowestBoxHeight (2026-11-08, the lying-down box). 3: the hole blockers
// (vr_hull_holes.cpp, 2026-11-21; their setting and the map's entities: holesKey). 4: the diagonal, from-above, wide
// and brush-model-pair blockers (2026-11-22, their settings in holesKey). 5: own gaps of exactly the limit, a dropped
// merged blocker split back into its pieces (2026-11-22, backlog1122: Quoth start's drain). 6: the corners between
// cross blockers (backlog1122d: vrbrushholes' lift corner). 7: a clip brush whose faces reach past its bounds is cut to
// them, a sliver piece that lost its faces boxed (2026-11-26, ROUND26 clipstray). 8: a brush model's blockers with
// another solid left out of its trees, met only while it stands where they were found (2026-12-01, lifts: treeHoles).
constexpr za::U64 buildVersion = 8;
} // namespace
namespace detail
{
za::U64 keyOf(const qmodel_t* world)
{
    namespace wy   = ankerl::unordered_dense::detail::wyhash;
    za::U64    h   = wy::mix(buildVersion, 0x9e3779b97f4a7c15ull);
    const auto add = [&h](const void* p, za::SizeT bytes)
    { h = wy::mix(h ^ bytes, p && bytes ? wy::hash(p, bytes) : 0); };
    const int counts[] = {world->numnodes, world->numclipnodes, world->numplanes, world->numsubmodels};
    add(counts, sizeof(counts));
    const hull_t& h0 = world->hulls[0];
    const hull_t& h1 = world->hulls[1];
    add(h0.clipnodes, static_cast<za::SizeT>(za::max(world->numnodes, 0)) * sizeof(mclipnode_t));
    add(h1.clipnodes, static_cast<za::SizeT>(za::max(world->numclipnodes, 0)) * sizeof(mclipnode_t));
    const int range[] = {h0.firstclipnode, h0.lastclipnode, h1.firstclipnode, h1.lastclipnode};
    add(range, sizeof(range));
    add(h1.clip_mins, sizeof(vec3_t));
    add(h1.clip_maxs, sizeof(vec3_t));
    for (int i = 0; i < world->numplanes; ++i)
    {
        const mplane_t& p   = world->planes[i];
        const float     v[] = {p.normal[0], p.normal[1], p.normal[2], p.dist};
        add(v, sizeof(v));
    }
    for (int i = 0; i < world->numsubmodels; ++i)
    {
        const dmodel_t& m = world->submodels[i];
        add(&m.headnode[0], sizeof(m.headnode[0]));
        add(m.mins, sizeof(m.mins));
        add(m.maxs, sizeof(m.maxs));
    }
    h = wy::mix(h, holesKey(world));
    return h ? h : 1; // (0: none)
}
} // namespace detail
namespace
{

} // namespace
namespace detail
{
float widthSetting()
{
    return za::clamp(vr_hull_width.value, minWidth, maxWidth);
}
} // namespace detail
namespace
{

// The server's map as brushes, built now if not yet (the setting turned on during a map: a hitch, once).
} // namespace
namespace detail
{
const Brushes* worldBrushes(qmodel_t* world)
{
    settle(); // (the map load's builds on the pool)
    if (!world || world->type != mod_brush || world->numnodes <= 0)
    {
        return nullptr;
    }
    if (built.clipnodes != world->hulls[0].clipnodes)
    {
        joinBackground(); // (none expected: they read the brushes made again here)
        build(built, world, keyOf(world));
        Con_DPrintf("hull: %s rebuilt as %d brushes in %.1f ms\n",
                    world->name,
                    static_cast<int>(built.brushes.size()),
                    built.ms);
    }
    return &built;
}
} // namespace detail
namespace
{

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
namespace detail
{
double support(const Plane& p, const glm::dvec3& ext)
{
    return p.grows * (za::abs(p.normal.x * ext.x) + za::abs(p.normal.y * ext.y) + za::abs(p.normal.z * ext.z)) +
           p.growsZ * za::abs(p.normal.z * ext.z);
}

bool brushReach(const Plane* planes, za::U32 count, const glm::dvec3& ext, glm::dvec3& lo, glm::dvec3& hi)
{
    Poly p;
    p.reserve(count);
    for (za::U32 i = 0; i < count; ++i)
    {
        p.pushBack(Face{glm::dvec3{planes[i].normal}, planes[i].dist + support(planes[i], ext), {}});
    }
    closeFaces(p);
    return polyBounds(p, lo, hi);
}
} // namespace detail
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
            clipToBrush(s, s.b->brushes[c]);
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
                        return true;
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
namespace
{

// The leaves of the world's hull 0 a box reaches into (touching included): a clip brush's box centres.
void leavesOfBox(const hull_t& hull, int num, const glm::dvec3& lo, const glm::dvec3& hi, za::Vector<int>& out)
{
    const mclipnode_t& node  = hull.clipnodes[num];
    const mplane_t&    plane = hull.planes[node.planenum];
    const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
    const glm::dvec3   centre = (lo + hi) * 0.5, half = (hi - lo) * 0.5;
    const double       t     = glm::dot(n, centre) - plane.dist;
    const double       reach = za::abs(n.x * half.x) + za::abs(n.y * half.y) + za::abs(n.z * half.z) + 1.0;
    for (int side = 0; side < 2; ++side)
    {
        if (side == 0 ? t < -reach : t >= reach)
        {
            continue;
        }
        const int child = node.children[side];
        if (child >= 0)
        {
            leavesOfBox(hull, child, lo, hi, out);
        }
        else
        {
            out.pushBack(num * 2 + side);
        }
    }
}

// Clip brushes: solid only to the boxes, so hull 0 has nothing of them, but hull 1 has them grown by Quake's box.
// The world's hull 1 is cut into its solid leaves as hull 0 is; a leaf where Quake's box somewhere meets none of hull
// 0's brushes holds a clip brush (or qbsp's rounding of a corner). It is kept in the box's centre space as it is
// (Quake's 32 box meets it exactly as hull 1 does), and a narrower box meets it shrunk on the faces that face the open
// (the others lie against more of hull 1's solid). Solid to monsters too in Quake; here only to the narrower player.
void recoverClips(Brushes& b, qmodel_t* world)
{
    const hull_t&   hull1 = world->hulls[1];
    const dmodel_t& sub   = world->submodels[0];
    const int       head  = sub.headnode[1];
    if (head < 0 || world->numclipnodes <= 0 || !hull1.clipnodes)
    {
        return;
    }
    hull_t h1           = hull1;
    h1.firstclipnode    = 0;
    h1.lastclipnode     = world->numclipnodes - 1;
    hull_t           h0 = world->hulls[0];
    const glm::dvec3 e32{16.0, 16.0, 28.0};
    const glm::dvec3 lift{0.0, 0.0, 4.0}; // hull 1's point is 4 below the centre of Quake's box (-24..32)
    b.hull1Clip.clear();
    b.hull1Clip.resize(static_cast<za::SizeT>(world->numclipnodes) * 2, -2);
    // Each walk item's (walkItems): its clip brushes and their planes, numbered from 0.
    struct Out
    {
        za::Vector<bool>                      open; // the piece's faces' (a buffer)
        za::Vector<Plane>                     planes;
        za::Vector<Brush>                     brushes;
        za::Vector<za::Pair<za::SizeT, bool>> leaves; // (hull 1 leaf key, a clip brush: its next in brushes)
        int                                   hull1Leaves = 0;
        za::SizeT                             tests       = 0; // boxInSolid's (b.stamp's count)
    };
    // (b is only read here: its hull 0 brushes, complete)
    // A solid leaf's piece: -1 no points, 0 not a clip brush; 1 one, its brush and planes added to out; 2 the same, but
    // its faces as its planes make them reach past the box its points span (see onSolid).
    auto emit = [&b, &h1, &h0, &sub, head, lift, e32](const Poly& piece, Out& out, bool checkClosed) -> int
    {
        za::Vector<bool>& open = out.open;
        // Its faces that face the open (hull 1 empty just past their middle), its centre and bounds.
        open.clear();
        glm::dvec3 c{0.0}, lo{1e300}, hi{-1e300};
        int        count = 0;
        for (const Face& f : piece)
        {
            glm::dvec3 fc{0.0};
            for (const glm::dvec3& v : f.w)
            {
                fc += v;
                lo = glm::min(lo, v);
                hi = glm::max(hi, v);
            }
            c += fc;
            count += static_cast<int>(f.w.size());
            bool isOpen = false;
            if (!f.w.empty())
            {
                fc = fc / static_cast<double>(f.w.size()) + f.normal * 0.5;
                vec3_t q{static_cast<float>(fc.x), static_cast<float>(fc.y), static_cast<float>(fc.z)};
                isOpen = SV_HullPointContents(&h1, head, q) != CONTENTS_SOLID;
            }
            open.pushBack(isOpen);
        }
        if (!count)
        {
            return -1;
        }
        c /= count;
        // Is there room for Quake's box anywhere in it (inside the world: past it, hull 0's brushes stop)? Where hull
        // 1 is rounder or has a clip brush, just inside its open faces: on each (its middle, toward its corners and
        // edge middles) a unit in. Then at its centre, near its corners and on a 3x3x3 lattice across it.
        auto roomAt = [&](const glm::dvec3& p)
        {
            for (int k = 0; k < 3; ++k)
            {
                if (p[k] < sub.mins[k] || p[k] > sub.maxs[k])
                {
                    return false;
                }
            }
            ++out.tests; // (boxInSolid without its clip brushes, b.stamp counted in the merge)
            return !boxInTree(b, h0, 0, p + lift, e32, false, 0);
        };
        bool clip = false;
        for (za::SizeT fi = 0; fi < piece.size() && !clip; ++fi)
        {
            const Face& f = piece[fi];
            if (!open[fi])
            {
                continue;
            }
            glm::dvec3 fc{0.0};
            for (const glm::dvec3& v : f.w)
            {
                fc += v;
            }
            fc /= static_cast<double>(f.w.size());
            const glm::dvec3 in = -f.normal;
            clip                = roomAt(fc + in);
            for (za::SizeT i = 0; i < f.w.size() && !clip; ++i)
            {
                // Toward each corner and edge middle: at 45% and 85% of the way from the face's middle.
                const glm::dvec3 mid = (f.w[i] + f.w[(i + 1) % f.w.size()]) * 0.5;
                clip                 = roomAt(fc + (f.w[i] - fc) * 0.85 + in) || roomAt(fc + (mid - fc) * 0.85 + in) ||
                                       roomAt(fc + (f.w[i] - fc) * 0.45 + in) || roomAt(fc + (mid - fc) * 0.45 + in);
            }
        }
        clip = clip || roomAt(c);
        for (const Face& f : piece)
        {
            for (za::SizeT i = 0; i < f.w.size() && !clip; ++i)
            {
                clip = roomAt(c + (f.w[i] - c) * 0.9);
            }
        }
        for (int k = 0; k < 27 && !clip; ++k)
        {
            const glm::dvec3 t{0.2 + 0.3 * (k % 3), 0.2 + 0.3 * (k / 3 % 3), 0.2 + 0.3 * (k / 9)};
            const glm::dvec3 p      = lo + (hi - lo) * t;
            bool             inside = true;
            for (const Face& f : piece)
            {
                inside = inside && glm::dot(f.normal, p) - f.dist < -0.5;
            }
            clip = inside && roomAt(p);
        }
        if (!clip)
        {
            return 0;
        }
        // Kept in the box centre's space; the open faces shrink back with a narrower box. The others lie against more
        // of hull 1's solid (a floor's, a ceiling's, a wall's, grown by Quake's box): a shorter box (crouched) meets
        // that floor's or ceiling's face nearer its own, so those faces move with its height as the floor's does (their
        // height's part of Quake's box out, the box's in). Kept where they were, a crouched box's centre went under a
        // clip brush lying on a floor (MG1's start: the clip ramp over the west stairs, walked under to the first
        // step's riser; a jump there hit the ramp's underside: NOTES.md start_2026-10-09_17-58-56). Width stays as it
        // was. Only where hull 1 stays solid twice the most it moves (16) past the face: a floor's or ceiling's grown
        // slab. A cut inside a slab near its other side (the stairs' clip brush under their landing) stays: moved, it
        // rose out of the landing's floor, and a crouched box stood 4 units over it.
        const za::SizeT first       = out.planes.size();
        bool            heightMoves = false;
        auto            solidPast   = [&h1, head](const Face& f)
        {
            glm::dvec3 fc{0.0};
            for (const glm::dvec3& v : f.w)
            {
                fc += v;
            }
            fc /= static_cast<double>(f.w.size());
            auto solidAt = [&](const glm::dvec3& p)
            {
                const glm::dvec3 q = p + f.normal * 32.0;
                vec3_t           qf{static_cast<float>(q.x), static_cast<float>(q.y), static_cast<float>(q.z)};
                return SV_HullPointContents(&h1, head, qf) == CONTENTS_SOLID;
            };
            bool solid = solidAt(fc);
            for (za::SizeT i = 0; i < f.w.size() && solid; ++i)
            {
                solid = solidAt(fc + (f.w[i] - fc) * 0.85);
            }
            return solid;
        };
        for (za::SizeT fi = 0; fi < piece.size(); ++fi)
        {
            const Face&  f    = piece[fi];
            const double dist = f.dist + glm::dot(f.normal, lift);
            const double reach = za::abs(f.normal.x) * e32.x + za::abs(f.normal.y) * e32.y + za::abs(f.normal.z) * e32.z;
            if (open[fi])
            {
                out.planes.pushBack(Plane{glm::vec3{f.normal}, static_cast<float>(dist - reach), 1.f});
                continue;
            }
            const double reachZ = za::abs(f.normal.z) * e32.z;
            if (reachZ <= 0.01 || f.w.empty() || !solidPast(f))
            {
                out.planes.pushBack(Plane{glm::vec3{f.normal}, static_cast<float>(dist), 0.f});
                continue;
            }
            heightMoves = true;
            out.planes.pushBack(Plane{glm::vec3{f.normal}, static_cast<float>(dist + reachZ), 0.f, -1.f});
        }
        // (Its bounds then hold a shorter box's centres too: the lowest box (lying down: lowestBoxHeight, 12) is 22
        // under Quake's half height (24 tall, the lowest crouched box, was 16); a face moved that much down or up takes
        // its corners along the faces beside it, twice as far for a 26-degree ramp.)
        constexpr double moveZ = 28.0 - static_cast<double>(lowestBoxHeight) * 0.5;
        const glm::dvec3 grow  = heightMoves ? glm::dvec3{moveZ * 2.0, moveZ * 2.0, moveZ} : glm::dvec3{0.0};
        const glm::vec3  mins{lo + lift - grow}, maxs{hi + lift + grow};
        // Its faces as its planes make them, at Quake's box: the piece's own, unless it lost some (onSolid).
        glm::dvec3 rlo, rhi;
        if (checkClosed &&
            reachesPast(detail::brushReach(&out.planes[first], static_cast<za::U32>(out.planes.size() - first), e32, rlo, rhi),
                        rlo,
                        rhi,
                        lo + lift,
                        hi + lift))
        {
            return 2;
        }
        // ... and at the widest lowest box, where every face is at its farthest: the moved faces of a thin wedge (two
        // floor-like faces meeting at a shallow angle) move by different amounts, and its corner shot along their edge
        // past the bounds: vrstart's 5,500 units through the map in the prone box's tree, ad_tears' 540 (ROUND26
        // clipstray). The sweeps meet a clip brush only within its bounds (the leaves they reach, leavesOfBox), so it
        // is cut to them, the trees and the navmesh then meeting it there too.
        if (heightMoves &&
            reachesPast(detail::brushReach(&out.planes[first],
                                           static_cast<za::U32>(out.planes.size() - first),
                                           glm::dvec3{e32.x, e32.y, lowestBoxHeight * 0.5},
                                           rlo,
                                           rhi),
                        rlo,
                        rhi,
                        glm::dvec3{mins},
                        glm::dvec3{maxs}))
        {
            for (int axis = 0; axis < 3; ++axis)
            {
                for (int s = 0; s < 2; ++s)
                {
                    glm::vec3 n{0.f};
                    n[axis] = s ? 1.f : -1.f;
                    out.planes.pushBack(Plane{n, s ? maxs[axis] : -mins[axis], 0.f});
                }
            }
        }
        out.brushes.pushBack(
            Brush{static_cast<za::U32>(first), static_cast<za::U32>(out.planes.size() - first), mins, maxs, true});
        return 1;
    };
    // A piece cut down to a sliver can lose all but a couple of its faces to the split's epsilon (splitPoly keeps a
    // face only on the sides its points are on): its planes then no longer close it, and the clip brush made of them
    // reached 30,000 units out of old vrstart (two faces 0.2 units across; ROUND26 clipstray). Such a piece gets the
    // box its points span as faces too (as hull 0's brushes get axial bevels, emitBrush) and is looked at again.
    auto onSolid = [&emit](int num1, int side1, const Poly& piece, Out& out)
    {
        ++out.hull1Leaves;
        const za::SizeT first = out.planes.size();
        int             clip  = emit(piece, out, true);
        if (clip == 2)
        {
            out.planes.resize(first);
            Poly       boxed = piece;
            glm::dvec3 lo, hi;
            (void)polyBounds(piece, lo, hi);
            for (int axis = 0; axis < 3; ++axis)
            {
                for (int s = 0; s < 2; ++s)
                {
                    glm::dvec3 n{0.0};
                    n[axis]          = s ? 1.0 : -1.0;
                    const double d   = s ? hi[axis] : -lo[axis];
                    bool         has = false;
                    for (const Face& f : piece)
                    {
                        has = has || (glm::dot(f.normal, n) > 1.0 - 1e-9 && za::abs(f.dist - d) < 0.01);
                    }
                    if (!has)
                    {
                        boxed.pushBack(Face{n, d, {}});
                    }
                }
            }
            closeFaces(boxed);
            clip = emit(boxed, out, false);
        }
        if (clip >= 0)
        {
            out.leaves.emplaceBack(static_cast<za::SizeT>(num1) * 2 + side1, clip > 0);
        }
    };
    const glm::dvec3     margin{96.0};
    za::Vector<WalkItem> items;
    splitTop(h1,
             head,
             boxPoly(glm::dvec3{sub.mins[0], sub.mins[1], sub.mins[2]} - margin,
                     glm::dvec3{sub.maxs[0], sub.maxs[1], sub.maxs[2]} + margin),
             walkSplitDepth,
             items);
    za::Vector<Out> outs;
    walkItems(h1, items, outs, onSolid);
    for (const Out& o : outs)
    {
        b.hull1Leaves += o.hull1Leaves;
        b.stamp += o.tests;
        za::SizeT next = 0;
        for (const auto& [key, clip] : o.leaves)
        {
            b.hull1Clip[key] = clip ? static_cast<int>(b.brushes.size()) : -1;
            if (!clip)
            {
                continue;
            }
            Brush      br   = o.brushes[next++];
            const auto from = o.planes.begin() + br.first;
            br.first        = static_cast<za::U32>(b.planes.size());
            b.planes.emplaceBackRange(from, br.count);
            b.brushes.pushBack(br);
            b.clips.pushBack(static_cast<int>(b.brushes.size()) - 1);
        }
    }

    // Each clip brush into the leaves its box centres reach (a sweep's centre passes through them).
    za::Vector<za::Pair<int, int>> pairs; // (leaf key, clip brush)
    za::Vector<int>                keys;
    for (const int c : b.clips)
    {
        keys.clear();
        leavesOfBox(h0, 0, glm::dvec3{b.brushes[c].mins}, glm::dvec3{b.brushes[c].maxs}, keys);
        for (const int k : keys)
        {
            pairs.emplaceBack(k, c);
        }
    }
    za::quickSort(pairs.begin(), pairs.end());
    b.leafClipStart.clear();
    b.leafClipStart.resize(static_cast<za::SizeT>(b.numnodes) * 2 + 1, 0);
    b.leafClipList.resize(pairs.size());
    for (za::SizeT i = 0; i < pairs.size(); ++i)
    {
        ++b.leafClipStart[pairs[i].first + 1];
        b.leafClipList[i] = pairs[i].second;
    }
    for (za::SizeT k = 1; k < b.leafClipStart.size(); ++k)
    {
        b.leafClipStart[k] += b.leafClipStart[k - 1];
    }
    b.clipStamp.clear();
    b.clipStamp.resize(b.brushes.size(), 0);
}

// A box (mins..maxs about the point) from start to end through a model's brushes, in its own space; Quake's trace.
} // namespace
namespace detail
{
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

// ---------------------------------------------------------------------------------------------------------------
// The world carved (Path 3: vr_geomod.cpp; docs/vr-port/DEFORMATION.md, "Path 3"). The world's own solid leaves'
// brushes (sub 0's) are what a carve promotes to runtime brushes; inside the promoted boxes the world is then each
// promoted brush less the boxes: its pieces, made as the build makes a leaf's (emitBrush: Quake 2's bevels), met in
// the brush's place by the sweep (carvedTrace, its zero-length test included) and by the contents (carvedContents).
// Everything else keeps meeting the world as it was compiled.
struct Carved
{
    const mclipnode_t*    clipnodes = nullptr; // the brushes' world (its hull 0): the state is another's if they differ
    za::U32               firstBrush = 0, numBrushes = 0; // the carve's brushes in Brushes::brushes: sub 0's, then the
    za::U32               worldCount = 0;                 // map's submodels' (geomodents); the world's own: the first
    za::Vector<int>       contents;                       // [world brush]: its leaf's contents (solid or sky)
    Brushes               pieces;     // the carved brushes' pieces: their planes and brushes (emitBrush's)
    za::Vector<int>       pieceFirst; // [world brush]: its first piece in pieces.brushes; -1: not carved
    za::Vector<int>       pieceCount; // ... and how many (0: wholly inside the boxes)
    za::Vector<glm::vec3> boxes;      // lo, hi pairs, near ones together (placeBoxes)
    za::Vector<glm::vec3> blocks;     // lo, hi round each boxBlock of them in turn (carvedReach)
    auto                  members()
    {
        return qvr::mem::list(clipnodes, firstBrush, numBrushes, worldCount, contents, pieces, pieceFirst, pieceCount, boxes, blocks);
    }
};
} // namespace detail
namespace
{

mem::Cache<Carved> carved{"hull carved", mem::MapChange}; // seat-shared: the server's world carved (one world)

// The carved map as brushes (null without one: carvedWorldModel's), the carve's state made for them when they are
// another world's.
const Brushes* serverBrushes()
{
    qmodel_t* const carvedWorld = carvedWorldModel();
    if (!carvedWorld)
    {
        return nullptr;
    }
    const Brushes* b = worldBrushes(carvedWorld);
    if (!b || b->subs.empty())
    {
        return nullptr;
    }
    const SubModel& world = b->subs[0];
    // geomodents: the map's own submodels' brushes follow the world's (the build's order, each sub's after the last):
    // the carve's index covers them all, the world's first (worldSolidCount); if they are not in one run, the world's
    // alone.
    za::U32 total = world.numBrushes;
    {
        za::U32         end  = world.firstBrush + world.numBrushes;
        const za::SizeT subs = za::min(b->worldSubs, b->subs.size());
        for (za::SizeT k = 1; k < subs && b->subs[k].firstBrush == end; ++k)
        {
            end += b->subs[k].numBrushes;
            if (k + 1 == subs)
            {
                total = end - world.firstBrush;
            }
        }
    }
    if (carved.clipnodes != b->clipnodes || carved.numBrushes != total || carved.worldCount != world.numBrushes ||
        carved.pieceFirst.size() != total || carved.contents.size() != total) // (released at a map change)
    {
        const SubModel& w = world;
        carved.clipnodes  = b->clipnodes;
        carved.firstBrush = w.firstBrush;
        carved.numBrushes = total;
        carved.worldCount = w.numBrushes;
        carved.contents.clear();
        carved.contents.resize(total, 0);
        const za::SizeT keys = za::min(static_cast<za::SizeT>(b->numnodes) * 2, b->leafBrush.size());
        for (za::SizeT k = 0; k < keys; ++k)
        {
            const int br = b->leafBrush[k] - static_cast<int>(w.firstBrush);
            if (br >= 0 && br < static_cast<int>(total))
            {
                carved.contents[static_cast<za::SizeT>(br)] = b->clipnodes[k >> 1].children[k & 1];
            }
        }
        carved.pieces.planes.clear();
        carved.pieces.brushes.clear();
        carved.pieceFirst.clear();
        carved.pieceFirst.resize(total, -1);
        carved.pieceCount.clear();
        carved.pieceCount.resize(total, 0);
        carved.boxes.clear();
    }
    return b;
}

// A brush's faces with area (its bevels left out), each with its winding.
void brushFaces(const Brushes& b, const Brush& br, Poly& p)
{
    p.clear();
    for (za::U32 i = 0; i < br.count; ++i)
    {
        const Plane& q = b.planes[br.first + i];
        p.pushBack(Face{glm::dvec3{q.normal}, static_cast<double>(q.dist), {}});
    }
    closeFaces(p);
    za::SizeT kept = 0;
    for (za::SizeT i = 0; i < p.size(); ++i)
    {
        const Winding& w = p[i].w;
        glm::dvec3     area{0.0};
        for (za::SizeT k = 2; k < w.size(); ++k)
        {
            area += glm::cross(w[k - 1] - w[0], w[k] - w[0]);
        }
        if (w.size() >= 3 && glm::length(area) > 0.02)
        {
            if (kept != i)
            {
                p[kept] = ZA_MOVE(p[i]);
            }
            ++kept;
        }
    }
    p.resize(kept);
}

// p less the box lo..hi, as convex pieces into out: each of the box's faces in turn takes the part in front of it (out
// of the box: a piece), the part behind going on; what is left is inside the box, gone.
void subtractBox(Poly&& p, const glm::dvec3& lo, const glm::dvec3& hi, za::Vector<Poly>& out)
{
    for (int axis = 0; axis < 3; ++axis)
    {
        for (int s = 0; s < 2; ++s)
        {
            glm::dvec3 n{0.0};
            n[axis]        = s ? 1.0 : -1.0;
            const double d = s ? hi[axis] : -lo[axis];
            Poly         front, back;
            splitPoly(ZA_MOVE(p), n, d, front, back);
            if (!front.empty())
            {
                out.pushBack(ZA_MOVE(front));
            }
            if (back.empty())
            {
                return;
            }
            p = ZA_MOVE(back);
        }
    }
}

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

} // namespace

int worldSolidCount()
{
    return serverBrushes() ? static_cast<int>(carved.worldCount) : 0;
}

int worldSolidTotal()
{
    return serverBrushes() ? static_cast<int>(carved.numBrushes) : 0;
}

bool subSolids(int sub, int& first, int& count)
{
    first = count    = 0;
    const Brushes* b = serverBrushes();
    if (!b || sub <= 0 || static_cast<za::SizeT>(sub) >= za::min(b->worldSubs, b->subs.size()))
    {
        return false;
    }
    const SubModel& s = b->subs[static_cast<za::SizeT>(sub)];
    first             = static_cast<int>(s.firstBrush) - static_cast<int>(carved.firstBrush);
    count             = static_cast<int>(s.numBrushes);
    if (first < static_cast<int>(carved.worldCount) || first + count > static_cast<int>(carved.numBrushes))
    {
        first = count = 0;
        return false; // (the submodels' brushes not in the carve's run)
    }
    return true;
}

bool carvedSubTrace(int sub, const glm::vec3& start, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& end, trace_t& trace)
{
    int            first = 0, count = 0;
    const Brushes* b = serverBrushes();
    if (!b || !subSolids(sub, first, count))
    {
        return false;
    }
    const SubModel& s = b->subs[static_cast<za::SizeT>(sub)];
    trace = boxTrace(*b, carvedWorldModel()->hulls[0], s.head, start, mins, maxs, end, s.base, nullptr, nullptr, &carved, false)
                .trace;
    return true;
}

bool worldSolid(int                                                                                    i,
                int&                                                                                   contents,
                glm::dvec3&                                                                            lo,
                glm::dvec3&                                                                            hi,
                za::FunctionRef<void(const glm::dvec3& n, double d, const glm::dvec3* pts, int count)> f)
{
    const Brushes* b = serverBrushes();
    if (!b || i < 0 || i >= static_cast<int>(carved.numBrushes))
    {
        return false;
    }
    const Brush& br = b->brushes[carved.firstBrush + static_cast<za::U32>(i)];
    contents        = carved.contents[static_cast<za::SizeT>(i)];
    lo              = glm::dvec3{br.mins};
    hi              = glm::dvec3{br.maxs};
    Poly p;
    brushFaces(*b, br, p);
    for (const Face& face : p)
    {
        f(face.normal, face.dist, face.w.data(), static_cast<int>(face.w.size()));
    }
    return true;
}

bool worldSolidPlanes(int i, glm::dvec3& lo, glm::dvec3& hi, za::Vector<glm::dvec4>& planes)
{
    planes.clear();
    if (!worldSolidBounds(i, lo, hi))
    {
        return false;
    }
    const Brushes* b  = serverBrushes();
    const Brush&   br = b->brushes[carved.firstBrush + static_cast<za::U32>(i)];
    for (za::U32 k = 0; k < br.count; ++k)
    {
        const Plane& q = b->planes[br.first + k];
        planes.pushBack(glm::dvec4{glm::dvec3{q.normal}, static_cast<double>(q.dist)});
    }
    return true;
}

bool worldSolidBounds(int i, glm::dvec3& lo, glm::dvec3& hi)
{
    const Brushes* b = serverBrushes();
    if (!b || i < 0 || i >= static_cast<int>(carved.numBrushes))
    {
        return false;
    }
    const Brush& br = b->brushes[carved.firstBrush + static_cast<za::U32>(i)];
    lo              = glm::dvec3{br.mins};
    hi              = glm::dvec3{br.maxs};
    return true;
}

int worldSolidAt(const glm::dvec3& p, int& contents)
{
    const Brushes* b = serverBrushes();
    contents         = CONTENTS_EMPTY;
    if (!b)
    {
        return -1;
    }
    const int key = leafAt(*b, p, contents);
    if (key < 0)
    {
        return -1;
    }
    const int br = b->leafBrush[static_cast<za::SizeT>(key)] - static_cast<int>(carved.firstBrush);
    return br >= 0 && br < static_cast<int>(carved.numBrushes) ? br : -1;
}

void worldLeavesOn(const glm::dvec3*                                                                pts,
                   int                                                                              count,
                   za::FunctionRef<void(int contents, int brush, const glm::dvec3* pts, int count)> f)
{
    const Brushes* b = serverBrushes();
    if (!b || count < 3)
    {
        return;
    }
    const mplane_t* planes = carvedWorldModel()->hulls[0].planes;
    struct Part
    {
        int     num, key;
        Winding w;
    };
    za::Vector<Part> stack;
    Part             first{b->subs[0].head, -1, {}};
    for (int k = 0; k < count; ++k)
    {
        first.w.pushBack(pts[k]);
    }
    stack.pushBack(ZA_MOVE(first));
    za::SmallVector<double, 64> dists;
    while (!stack.empty())
    {
        Part p = ZA_MOVE(stack.back());
        stack.popBack();
        if (p.num < 0)
        {
            int br = -1;
            if (p.key >= 0)
            {
                br = b->leafBrush[static_cast<za::SizeT>(p.key)] - static_cast<int>(carved.firstBrush);
                br = br >= 0 && br < static_cast<int>(carved.numBrushes) ? br : -1;
            }
            f(p.num, br, p.w.data(), static_cast<int>(p.w.size()));
            continue;
        }
        const mclipnode_t& node  = b->clipnodes[p.num];
        const mplane_t&    plane = planes[node.planenum];
        const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
        dists.resize(p.w.size());
        bool on = true;
        for (za::SizeT k = 0; k < p.w.size(); ++k)
        {
            dists[k] = glm::dot(n, p.w[k]) - static_cast<double>(plane.dist);
            on       = on && za::abs(dists[k]) <= onEpsilon;
        }
        Winding front, back;
        splitWinding(p.w, dists.data(), front, back);
        if (on)
        {
            back.clear(); // (on the plane: leafAt's side, the front)
        }
        // (back pushed first: the front's leaves come first, in the tree's order)
        if (!back.empty())
        {
            stack.pushBack(Part{node.children[1], p.num * 2 + 1, ZA_MOVE(back)});
        }
        if (!front.empty())
        {
            stack.pushBack(Part{node.children[0], p.num * 2, ZA_MOVE(front)});
        }
    }
}

void worldSolidBox(glm::dvec3& lo, glm::dvec3& hi)
{
    lo = hi               = glm::dvec3{0.0};
    const qmodel_t* world = carvedWorldModel();
    if (world && world->numsubmodels > 0)
    {
        const dmodel_t& w = world->submodels[0];
        lo                = glm::dvec3{w.mins[0], w.mins[1], w.mins[2]} - 64.0; // (addSubModel's and build's margin)
        hi                = glm::dvec3{w.maxs[0], w.maxs[1], w.maxs[2]} + 64.0;
    }
}

namespace
{

// The carve's pieces (setCarved's): made from the world's brushes alone (any thread: postCarved's job).
// worldcells: with each carved brush's parts (its polytopes less the boxes, before they are emitted as brushes) kept
// for the lists they were made for, so the next carve (the same brushes and more, the same boxes and more after them)
// subtracts only its new boxes from the parts kept, and makes only the newly met brushes from nothing: the same parts
// as making them all again (the boxes subtracted in the same order, each meeting the brush's bounds), its cost the
// new box's brushes', not every crater's.
struct CarvedParts
{
    za::Vector<glm::dvec3>       boxes; // the boxes they were made for
    za::U32                      numBrushes{0};
    const void*                  clipnodes{nullptr}; // the world's (Brushes::clipnodes: another map's never used)
    za::Vector<za::Vector<Poly>> parts;              // [world brush]: its parts (empty: not carved)
    za::Vector<za::U8>           has;                // [world brush]: made
};
struct CarvedPieces
{
    Brushes         pieces;
    za::Vector<int> first, count;
    CarvedParts     parts;
    int             reused{0}; // brushes whose parts were kept (vr_cells_dump; the test)
};
CarvedParts carvedParts;      // seat-shared: the server's world carved (one world): the last setCarved's parts
int         carvedReused = 0; // seat-shared: ... the brushes whose parts it kept

// The next carve's pieces on the job pool (geomodperf3: postCarved), with the lists they were made for.
struct NextCarve
{
    za::Vector<int>        brushes;
    za::Vector<glm::dvec3> boxes;
    CarvedPieces           made;
    jobs::Future<void>     job;
};
NextCarve nextCarve; // seat-shared: the server's world carved (one world)

void makeCarved(const Brushes&                b,
                za::U32                       firstBrush,
                za::U32                       numBrushes,
                const za::Vector<int>&        brushes,
                const za::Vector<glm::dvec3>& boxes,
                const CarvedParts*            prevParts,
                CarvedPieces&                 out)
{
    out.pieces.planes.clear();
    out.pieces.brushes.clear();
    out.first.clear();
    out.first.resize(numBrushes, -1);
    out.count.clear();
    out.count.resize(numBrushes, 0);
    out.reused = 0;
    const CarvedParts  none;
    const CarvedParts& prev = prevParts ? *prevParts : none;
    CarvedParts&       keep = out.parts;
    keep.boxes              = boxes;
    keep.numBrushes         = numBrushes;
    keep.clipnodes          = b.clipnodes;
    keep.parts.clear();
    keep.parts.resize(numBrushes);
    keep.has.clear();
    keep.has.resize(numBrushes, 0);
    // (the parts kept are good for these lists when their boxes are these boxes' first ones)
    bool usable = prev.clipnodes == b.clipnodes && prev.numBrushes == numBrushes && prev.has.size() == numBrushes &&
                  prev.boxes.size() <= boxes.size();
    for (za::SizeT k = 0; usable && k < prev.boxes.size(); ++k)
    {
        usable = prev.boxes[k] == boxes[k];
    }
    Poly             p;
    za::Vector<Poly> parts, next;
    for (const int i : brushes)
    {
        if (i < 0 || i >= static_cast<int>(numBrushes) || out.first[static_cast<za::SizeT>(i)] >= 0)
        {
            continue;
        }
        const za::SizeT si = static_cast<za::SizeT>(i);
        const Brush&    br = b.brushes[firstBrush + static_cast<za::U32>(i)];
        za::SizeT       k0 = 0;
        parts.clear();
        if (usable && prev.has[si])
        {
            parts = prev.parts[si];
            k0    = prev.boxes.size();
            ++out.reused;
        }
        else
        {
            brushFaces(b, br, p);
            parts.pushBack(p);
        }
        for (za::SizeT k = k0; k + 1 < boxes.size(); k += 2)
        {
            const glm::dvec3& lo = boxes[k];
            const glm::dvec3& hi = boxes[k + 1];
            if (lo.x >= br.maxs.x || lo.y >= br.maxs.y || lo.z >= br.maxs.z || hi.x <= br.mins.x || hi.y <= br.mins.y ||
                hi.z <= br.mins.z)
            {
                continue;
            }
            next.clear();
            for (Poly& part : parts)
            {
                subtractBox(ZA_MOVE(part), lo, hi, next);
            }
            parts.clear();
            for (Poly& part : next)
            {
                parts.pushBack(ZA_MOVE(part));
            }
        }
        out.first[static_cast<za::SizeT>(i)] = static_cast<int>(out.pieces.brushes.size());
        for (const Poly& part : parts)
        {
            (void)emitBrush(out.pieces, part);
        }
        out.count[static_cast<za::SizeT>(i)] = static_cast<int>(out.pieces.brushes.size()) -
                                               out.first[static_cast<za::SizeT>(i)];
        keep.parts[si]                       = ZA_MOVE(parts);
        keep.has[si]                         = 1;
        parts                                = za::Vector<Poly>{};
    }
}

// The posted carve's job finished (its result kept for setCarved).
void joinCarved()
{
    if (nextCarve.job.valid())
    {
        nextCarve.job.wait();
    }
}

} // namespace

void postCarved(const za::Vector<int>& brushes, const za::Vector<glm::dvec3>& boxes)
{
    joinCarved();
    nextCarve.job    = jobs::Future<void>{};
    const Brushes* b = serverBrushes();
    if (!b)
    {
        return;
    }
    nextCarve.brushes = brushes;
    nextCarve.boxes   = boxes;
    // (carvedParts read on the pool: only setCarved changes it, after joining this job)
    nextCarve.job = jobs::async([b, first = carved.firstBrush, n = carved.numBrushes]
    {
        const carveperf::PoolScope poolTime{carveperf::Pool::Hull};
        makeCarved(*b, first, n, nextCarve.brushes, nextCarve.boxes, &carvedParts, nextCarve.made);
    });
}

// The carved boxes for carvedReach: in the order of a curve through the map's cells, so that those near each other are
// in one block, and each block's bounds (a map holds up to geomod::maxBoxes, and every world trace asks).
constexpr za::SizeT boxBlock = 16;

[[nodiscard]] za::U32 curveKey(const glm::dvec3& p)
{
    za::U32 key = 0;
    for (int a = 0; a < 3; ++a)
    {
        const za::U32 c = static_cast<za::U32>(za::clamp((p[a] + 32768.0) / 64.0, 0.0, 1023.0));
        for (int bit = 0; bit < 10; ++bit)
        {
            key |= ((c >> bit) & 1u) << (bit * 3 + a);
        }
    }
    return key;
}

void placeBoxes(const za::Vector<glm::dvec3>& boxes)
{
    struct Placed
    {
        za::U32   key;
        za::SizeT at;
    };
    za::Vector<Placed> order;
    order.reserve(boxes.size() / 2);
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        order.pushBack(Placed{curveKey((boxes[k] + boxes[k + 1]) * 0.5), k});
    }
    za::quickSort(order.begin(), order.end(), [](const Placed& x, const Placed& y) { return x.key < y.key; });
    carved.boxes.clear();
    carved.blocks.clear();
    for (za::SizeT i = 0; i < order.size(); ++i)
    {
        const glm::vec3 lo{boxes[order[i].at]}, hi{boxes[order[i].at + 1]};
        carved.boxes.pushBack(lo);
        carved.boxes.pushBack(hi);
        if (i % boxBlock == 0)
        {
            carved.blocks.pushBack(lo);
            carved.blocks.pushBack(hi);
            continue;
        }
        glm::vec3* b = &carved.blocks[carved.blocks.size() - 2];
        b[0]         = glm::min(b[0], lo);
        b[1]         = glm::max(b[1], hi);
    }
}

void setCarved(const za::Vector<int>& brushes, const za::Vector<glm::dvec3>& boxes)
{
    brushlight::sync(); // (the brush light's bake on the pool traces the carved world: stopped before it changes)
    joinCarved();
    const bool posted = nextCarve.job.valid();
    nextCarve.job     = jobs::Future<void>{};
    const Brushes* b  = serverBrushes();
    if (!b)
    {
        carved.boxes.clear(); // (nothing carved: a remote client's next map, its brushes not made yet)
        carved.blocks.clear();
        return;
    }
    placeBoxes(boxes);
    CarvedPieces  here;
    CarvedPieces* made = &nextCarve.made; // (made on the pool: postCarved)
    if (!posted || nextCarve.brushes != brushes || nextCarve.boxes != boxes || made->first.size() != carved.numBrushes)
    {
        made = &here;
        makeCarved(*b, carved.firstBrush, carved.numBrushes, brushes, boxes, &carvedParts, here);
    }
    carved.pieces.planes  = ZA_MOVE(made->pieces.planes);
    carved.pieces.brushes = ZA_MOVE(made->pieces.brushes);
    carved.pieceFirst     = ZA_MOVE(made->first);
    carved.pieceCount     = ZA_MOVE(made->count);
    carvedParts           = ZA_MOVE(made->parts);
    carvedReused          = made->reused;
}

void clearCarved()
{
    brushlight::sync(); // (as setCarved)
    joinCarved();
    nextCarve = NextCarve{};
    // (the index of the brushes it was made for stays: serverBrushes makes another world's when one is asked for)
    for (int& first : carved.pieceFirst)
    {
        first = -1;
    }
    for (int& count : carved.pieceCount)
    {
        count = 0;
    }
    carved.pieces.planes.clear();
    carved.pieces.brushes.clear();
    carved.boxes.clear();
    carved.blocks.clear();
    carvedParts  = CarvedParts{};
    carvedReused = 0;
}

int carvedPartsReused()
{
    return carvedReused;
}

za::U64 carvedPiecesHash()
{
    za::U64    h   = 1469598103934665603ull;
    const auto mix = [&h](float v)
    {
        za::U32 u = 0;
        ZA_MEMCPY(&u, &v, sizeof(u));
        h = (h ^ u) * 1099511628211ull;
    };
    for (za::SizeT i = 0; i < carved.pieceFirst.size() && i < carved.pieceCount.size(); ++i)
    {
        if (carved.pieceFirst[i] < 0)
        {
            continue;
        }
        mix(static_cast<float>(i));
        for (int k = 0; k < carved.pieceCount[i]; ++k)
        {
            const Brush& br = carved.pieces.brushes[static_cast<za::SizeT>(carved.pieceFirst[i] + k)];
            for (za::U32 j = 0; j < br.count; ++j)
            {
                const Plane& p = carved.pieces.planes[br.first + j];
                mix(p.normal.x);
                mix(p.normal.y);
                mix(p.normal.z);
                mix(p.dist);
            }
        }
    }
    return h;
}

void dropCarvedParts()
{
    joinCarved();
    carvedParts = CarvedParts{};
}

bool navCarved(const za::Vector<NavSub>&  subs,
               za::Vector<unsigned char>& removed,
               za::Vector<glm::vec4>&     planes,
               za::Vector<NavBrush>&      brushes)
{
    removed.clear();
    const Brushes* b = sv.active ? serverBrushes() : nullptr;
    if (!b || carved.boxes.empty() || carved.pieceFirst.size() != carved.numBrushes)
    {
        return false;
    }
    // Carve index i's (world brush or a static entity's) as the mesh's brush `at`: removed, its pieces outside the
    // boxes in its place.
    const auto take = [&](za::SizeT i, za::SizeT at)
    {
        if (carved.pieceFirst[i] < 0)
        {
            return;
        }
        if (removed.size() <= at)
        {
            removed.resize(at + 1, 0);
        }
        removed[at] = 1;
        for (int k = 0; k < carved.pieceCount[i]; ++k)
        {
            const Brush& br = carved.pieces.brushes[static_cast<za::SizeT>(carved.pieceFirst[i] + k)];
            brushes.pushBack(NavBrush{static_cast<int>(planes.size()), static_cast<int>(br.count), false});
            for (za::U32 j = 0; j < br.count; ++j)
            {
                const Plane& p = carved.pieces.planes[br.first + j];
                planes.emplaceBack(p.normal, p.dist);
            }
        }
    };
    removed.resize(carved.worldCount, 0); // (navSolids(0)'s: the world's own first)
    for (za::SizeT i = 0; i < carved.worldCount; ++i)
    {
        take(i, i);
    }
    // geomodwaterfix: a carved static entity's brushes (geomodents) as the world's.
    for (const NavSub& s : subs)
    {
        int first = 0, count = 0;
        if (s.first < 0 || !subSolids(s.sub, first, count))
        {
            continue;
        }
        for (int k = 0; k < count; ++k)
        {
            take(static_cast<za::SizeT>(first + k), static_cast<za::SizeT>(s.first + k));
        }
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
    const Brushes* b = serverBrushes();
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
    const Brushes* b = serverBrushes();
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

namespace
{

// ---------------------------------------------------------------------------------------------------------------
// Method A (the moves' only since 2026-10-16, the brush sweep's switch vr_hull_method retired; boxTrace, the sweep,
// stays for the portals' clipping and as vr_hull_bench's reference): a clipping hull compiled for the box at load, as
// qbsp compiles hull 1. Each of a model's
// brushes (hull 0's, with their bevels, and the world's recovered clip brushes) is grown by the box: its planes moved
// out by the box's reach, which with Quake 2's bevels is exactly the brush's Minkowski sum with the box. A BSP tree is
// compiled from the grown brushes, their faces the splitting planes: a leaf is solid where one grown brush holds all of
// it (every face of that brush already split on, the leaf on its inside), empty where none reaches. Being Quake's own
// clipnodes and planes, it is traced by SV_RecursiveHullCheck exactly as hull 1 is (in the box centre's space).

long long planeKey(float d)
{
    return static_cast<long long>(za::floor(d * 4.f));
}

// Its bytes, for a set holding trees (found by the set's heldBytes of a vector of them).

cvar_t vr_hull_audit = {"vr_hull_audit", "0", CVAR_NONE};

// ---------------------------------------------------------------------------------------------------------------
// Kept for a reload (vr_hull_keep; PROFILING_2026-10.md, decision 1): at a map change the map's brushes and trees are
// kept, under the world's content (keyOf), for the next load of a map with the same (a death's reload, restart, a
// save's load, a changelevel back). They are the load's own results: the brushes of the world's models (external
// models' let go), each tree as the load left it (checkpoint: its world's tree and the models prepared with the map;
// models compiled later let go), so a load that gets them back has what a load that builds them makes. Their pointers
// into the hunk (the world's hull 0) are cleared while kept and set to the new world's when taken back. The trees are
// kept by box size: a width changed meanwhile is compiled again (its slot's size does not match), the others reused.

// The tree as it is now: what a reload gets back (the load's builds done: its world's tree, then the prepared models).
void checkpoint(Tree& t)
{
    t.keptNodes  = t.nodes.size();
    t.keptPlanes = t.planes.size();
    t.keptSolid  = t.solidLeaves;
    t.keptEmpty  = t.emptyLeaves;
    t.keptHeads  = t.heads;
}

bool keepable(const Tree& t)
{
    return !t.keptHeads.empty() && t.keptHeads[0] >= 0 && t.keptNodes <= t.nodes.size() && t.keptPlanes <= t.planes.size();
}

// Back to its checkpoint, its pointer cleared (kept).
} // namespace
namespace detail
{
void cutBack(Tree& t)
{
    if (t.indexed == t.planes.size())
    {
        for (za::SizeT i = t.planes.size(); i-- > t.keptPlanes;)
        {
            const auto found = t.index.find(planeKey(t.planes[i].dist));
            if (found != t.index.end() && !found->second.empty())
            {
                found->second.popBack(); // (the plane added last is its key's last)
            }
        }
        t.indexed = t.keptPlanes;
    }
    else
    {
        t.index.clear();
        t.indexed = 0;
    }
    t.planes.resize(t.keptPlanes);
    t.nodes.resize(t.keptNodes);
    t.heads        = t.keptHeads;
    t.solidLeaves  = t.keptSolid;
    t.emptyLeaves  = t.keptEmpty;
    t.forClipnodes = nullptr;
}
} // namespace detail
namespace
{

// The world's own brushes (external models' let go), its pointers cleared (kept).
} // namespace
namespace detail
{
void cutBack(Brushes& b)
{
    b.subs.resize(b.worldSubs);
    b.planes.resize(b.worldPlanes);
    b.brushes.resize(b.worldBrushes);
    b.leafBrush.resize(b.worldLeafBrush);
    b.bevels    = b.worldBevels;
    b.dropped   = b.worldDropped;
    b.clipnodes = nullptr;
    for (SubModel& sm : b.subs)
    {
        sm.clipnodes = nullptr;
    }
}
} // namespace detail
namespace
{

} // namespace
namespace detail
{
za::SizeT keepLimit()
{
    return static_cast<za::SizeT>(za::clamp(static_cast<int>(vr_hull_keep.value), 0, 8));
}
} // namespace detail
namespace
{

// The oldest let go, past the setting's count.
void trimKept()
{
    za::Vector<KeptMap>& maps  = kept.maps;
    const za::SizeT      limit = keepLimit();
    if (maps.size() > limit)
    {
        maps.erase(maps.begin(), maps.begin() + (maps.size() - limit));
    }
}

void onKeepChanged(cvar_t*)
{
    if (keepLimit() == 0)
    {
        mem::release(kept.maps);
    }
    else
    {
        trimKept();
    }
}

// The kept map with this content made the server's (its pointers the new world's); false: none.
bool takeKept(const qmodel_t* world, za::U64 key)
{
    za::Vector<KeptMap>& maps  = kept.maps;
    KeptMap*             found = nullptr;
    for (KeptMap& k : maps)
    {
        found = k.key == key ? &k : found;
    }
    if (!found || keepLimit() == 0)
    {
        ++kept.misses;
        return false;
    }
    KeptMap k = ZA_MOVE(*found);
    maps.erase(found);
    const mclipnode_t* clipnodes = world->hulls[0].clipnodes;
    Brushes&           b         = built;
    b                            = ZA_MOVE(k.brushes);
    b.clipnodes                  = clipnodes;
    for (SubModel& sm : b.subs)
    {
        sm.clipnodes = clipnodes;
    }
    b.modelSub.clear();
    b.modelSub.resize(MAX_MODELS, -2); // (looked up again: the models' slots are the new load's)
    if (!k.player.heads.empty())
    {
        Tree& p        = tree;
        p              = ZA_MOVE(k.player);
        p.forClipnodes = clipnodes;
    }
    za::Vector<Tree>& v = monsterTrees.trees;
    v.clear();
    v.reserve(maxMonsterTrees);
    for (Tree& t : k.monsters)
    {
        v.pushBack(ZA_MOVE(t));
        v.back().forClipnodes = clipnodes;
    }
    ++kept.hits;
    return true;
}

// A piece of a grown brush in a node of the tree being built.
struct Frag
{
    Poly         poly;
    glm::dvec3   lo{}, hi{};
    int          live = 0; // its faces (a winding left) on planes not yet split on: none, and it fills its node's space
    const Brush* brush = nullptr; // the brush it is a piece of
    ZA_ENABLE_TRIVIAL_RELOCATION_IF(za::isTriviallyRelocatable<Poly>);
};
// A node's pieces, in place up to 4 (PROFILING_2026-10.md, "Hull build: the containers": a split's sides hold 3 at the
// median, 4.4-6.1 on average; in place, a node's two sides cost no allocation two times in three).
using Frags = za::SmallVector<Frag, 4>;

// A plane asked of the table (TreeBuilder::plane) by a builder on the pool: what it asked and what it got (the merge
// asks the tree's table the same, in the order the build on one thread would have: see Merge).
struct PlaneAsk
{
    glm::dvec3 n;
    double     d;
    int        id;
};

class TreeBuilder
{
public:
    // The builder of a tree: its planes and nodes go straight into t, its planes' index kept in t (made up to date
    // here: the planes added since, or all of them again if the table is shorter than the index, e.g. emptied).
    explicit TreeBuilder(Tree& t) :
        planes_{&t.planes},
        nodes_{&t.nodes},
        solid_{&t.solidLeaves},
        empty_{&t.emptyLeaves},
        ext_{t.ext},
        index_{&t.index},
        indexed_{&t.indexed}
    {
        if (t.indexed > planes_->size())
        {
            t.index.clear();
            t.indexed = 0;
        }
        for (za::SizeT i = t.indexed; i < planes_->size(); ++i)
        {
            (*index_)[key((*planes_)[i].dist)].pushBack(static_cast<int>(i));
        }
        t.indexed = planes_->size();
    }

    // A builder on the pool over `base` (its table as it is now, only read: base does not change while this one works):
    // the planes it adds numbered after base's, its nodes from 0, its leaves counted in solid and empty, and every
    // plane it asks for logged.
    TreeBuilder(const TreeBuilder&       base,
                za::Vector<mplane_t>&    planes,
                za::Vector<mclipnode_t>& nodes,
                int&                     solid,
                int&                     empty,
                za::Vector<PlaneAsk>&    log) :
        base_{&base},
        baseCount_{base.count()},
        root_{base.root_ ? base.root_ : &base},
        rootCount_{base.root_ ? base.rootCount_ : base.count()},
        planes_{&planes},
        nodes_{&nodes},
        solid_{&solid},
        empty_{&empty},
        ext_{base.ext_},
        log_{&log}
    {
    }

    TreeBuilder(const TreeBuilder&)            = delete;
    TreeBuilder& operator=(const TreeBuilder&) = delete;

    // The table's planes (base's, then this one's).
    [[nodiscard]] za::SizeT count() const
    {
        return baseCount_ + planes_->size();
    }
    [[nodiscard]] const mplane_t& planeAt(int i) const
    {
        const auto u = static_cast<za::SizeT>(i);
        if (u < rootCount_)
        {
            return (*root_->planes_)[u]; // (the tree's own: straight there, not down the chain of bases)
        }
        // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): base_ is set whenever baseCount_ > 0
        return u < baseCount_ ? base_->planeAt(i) : (*planes_)[u - baseCount_];
    }

    // The table's plane for n, d (either way round: the table's faces its larger axis positive, as qbsp's do).
    int plane(glm::dvec3 n, double d)
    {
        const glm::dvec3 askedN = n;
        const double     askedD = d;
        for (int a = 0; a < 3; ++a)
        {
            if (za::abs(n[a]) > 1.0 - 1e-6)
            {
                const double s = n[a] > 0.0 ? 1.0 : -1.0;
                n              = glm::dvec3{0.0};
                n[a]           = s;
            }
        }
        const glm::dvec3 a     = glm::abs(n);
        const int        major = a.x >= a.y && a.x >= a.z ? 0 : (a.y >= a.z ? 1 : 2);
        if (n[major] < 0.0)
        {
            n = -n;
            d = -d;
        }
        const long long k  = key(static_cast<float>(d));
        int             id = -1;
        for (long long kk = k - 1; kk <= k + 1 && id < 0; ++kk)
        {
            id = find(kk, n, d);
        }
        if (id < 0)
        {
            mplane_t p{};
            for (int i = 0; i < 3; ++i)
            {
                p.normal[i] = static_cast<float>(n[i]);
                p.signbits  = static_cast<byte>(p.signbits | (p.normal[i] < 0.f ? (1 << i) : 0));
            }
            p.dist = static_cast<float>(d);
            p.type = static_cast<byte>(a.x > 1.0 - 1e-6 ? 0 : (a.y > 1.0 - 1e-6 ? 1 : (a.z > 1.0 - 1e-6 ? 2 : 3 + major)));
            planes_->pushBack(p);
            id = static_cast<int>(count()) - 1;
            (*index_)[k].pushBack(id);
            if (indexed_)
            {
                *indexed_ = planes_->size();
            }
        }
        if (log_)
        {
            log_->pushBack(PlaneAsk{askedN, askedD, id});
        }
        return id;
    }

    // (A builder on the pool) the asked plane answered as `as` (the table's plane of those very values, added if none):
    // logged as asked.
    int planeAs(const glm::dvec3& n, double d, const mplane_t& as)
    {
        const long long k  = key(as.dist);
        int             id = -1;
        for (long long kk = k - 1; kk <= k + 1 && id < 0; ++kk)
        {
            id = findSame(kk, as);
        }
        if (id < 0)
        {
            planes_->pushBack(as);
            id = static_cast<int>(count()) - 1;
            (*index_)[k].pushBack(id);
        }
        log_->pushBack(PlaneAsk{n, d, id});
        return id;
    }

    // The planes added since the table had `to` let go (the last first; the tree's builder only).
    void rollback(za::SizeT to)
    {
        while (planes_->size() > to)
        {
            (*index_)[key(planes_->back().dist)].popBack(); // (the plane added last is its key's last)
            planes_->popBack();
        }
        if (indexed_)
        {
            *indexed_ = planes_->size();
        }
    }

    // A brush grown by the box as a piece (false: nothing left of it).
    // given (growAllOnPool): the planes the table will answer for its brush's planes, found beforehand (a builder on
    // the pool takes those for its cuts, so they are the build on one thread's).
    bool grow(const Brushes& b, const Brush& br, const glm::dvec3& ext, Frag& out, const mplane_t* given = nullptr)
    {
        const glm::dvec3 pad = br.clip ? glm::dvec3{2.0} : ext + 2.0;
        Poly             p   = boxPoly(glm::dvec3{br.mins} - pad, glm::dvec3{br.maxs} + pad), front, back;
        for (za::U32 i = 0; i < br.count; ++i)
        {
            const Plane&     q = b.planes[br.first + i];
            const glm::dvec3 n0{q.normal};
            const int tag = given ? planeAs(n0, q.dist + support(q, ext), given[i]) : plane(n0, q.dist + support(q, ext));
            glm::dvec3 n;
            double     d;
            oriented(tag, n0, n, d);
            splitPoly(ZA_MOVE(p), n, d, front, back);
            if (back.empty())
            {
                return false;
            }
            if (!front.empty())
            {
                back.back().tag = tag; // the cut's face
            }
            p    = ZA_MOVE(back);
            back = Poly{};
        }
        for (Face& f : p)
        {
            if (f.tag < 0 && !f.w.empty()) // the starting box's (only if a brush had no axial bevel there)
            {
                f.tag = plane(f.normal, f.dist);
            }
        }
        out.poly  = ZA_MOVE(p);
        out.brush = &br;
        return finish(out, -1) && bounded(out);
    }

    // Debugging (vr_hull_leafdebug): the leaf holding this point is described as it is made.
    const glm::dvec3* watch        = nullptr;
    const Brushes*    debugBrushes = nullptr;
    int               rebounded    = 0; // pieces cut back to their brush's bounds (bounded)

    // The pieces' leaf: its contents (counted), or 0 when they need a node.
    int leaf(const Frags& frags)
    {
        if (frags.empty())
        {
            ++*empty_;
            return CONTENTS_EMPTY;
        }
        for (const Frag& f : frags)
        {
            if (f.live == 0)
            {
                ++*solid_;
                return CONTENTS_SOLID;
            }
        }
        return 0;
    }

    // The pieces split by the plane chosen for their node (returned; n, d: it facing its way) into the front's and
    // the back's.
    int split(Frags& frags, Frags (&sides)[2], glm::dvec3& n, double& d)
    {
        const int       split = choose(frags);
        const mplane_t& mp    = planeAt(split);
        n                     = glm::dvec3{mp.normal[0], mp.normal[1], mp.normal[2]};
        d                     = mp.dist;
        Poly parts[2];
        // An axial plane (its normal exactly an axis: the table's are snapped) gives each point's distance as its
        // coordinate less d, so a piece's range of them is its bounds' (finish's, of the same points) less d, the same
        // numbers splitPoly works out point by point: a piece all on one side goes there whole without that pass.
        const int axis = mp.type < 3 ? mp.type : -1;
        for (Frag& f : frags)
        {
            double tlo, thi;
            int    whole;
            if (axis >= 0 && ((tlo = f.lo[axis] - d) >= -onEpsilon || (thi = f.hi[axis] - d) <= onEpsilon))
            {
                thi          = f.hi[axis] - d;
                whole        = tlo >= -onEpsilon ? 0 : 1;
                parts[whole] = ZA_MOVE(f.poly);
                parts[whole ^ 1].clear();
            }
            else
            {
                whole = splitPoly(ZA_MOVE(f.poly), n, d, parts[0], parts[1], tlo, thi);
            }
            for (int side = 0; side < 2; ++side)
            {
                if (parts[side].empty())
                {
                    continue;
                }
                Frag g;
                g.brush         = f.brush;
                g.poly          = ZA_MOVE(parts[side]);
                parts[side]     = Poly{};
                const bool kept = whole == side ? finishWhole(g, f, split, side ? -tlo : thi)
                                                : finish(g, split, n, d, side ? -1.0 : 1.0);
                if (kept && bounded(g))
                {
                    sides[side].pushBack(ZA_MOVE(g));
                }
            }
        }
        frags.clear();
        frags.shrinkToFit();
        return split;
    }

    // The tree of the pieces; its root (a node, or a leaf's contents). region: the node's space (only when watching).
    int build(Frags& frags, Poly* region = nullptr)
    {
        bool watched = false;
        if (watch && region)
        {
            watched = true;
            for (const Face& face : *region)
            {
                watched = watched && glm::dot(face.normal, *watch) - face.dist <= 0.0;
            }
        }
        if (watched && !frags.empty())
        {
            for (const Frag& f : frags)
            {
                if (f.live == 0)
                {
                    describe(f, *region);
                    break;
                }
            }
        }
        if (const int contents = leaf(frags))
        {
            return contents;
        }
        Frags      sides[2];
        glm::dvec3 n;
        double     d;
        const int  split = this->split(frags, sides, n, d);
        Poly       regions[2];
        if (watched)
        {
            splitPoly(ZA_MOVE(*region), n, d, regions[0], regions[1]);
        }
        const int node = static_cast<int>(nodes_->size());
        nodes_->pushBack(mclipnode_t{split, {0, 0}});
        const int front = build(sides[0], watched ? &regions[0] : nullptr);
        const int back  = build(sides[1], watched ? &regions[1] : nullptr);
        if (front < 0 && front == back)
        {
            return fold(node, front);
        }
        (*nodes_)[static_cast<za::SizeT>(node)].children[0] = front;
        (*nodes_)[static_cast<za::SizeT>(node)].children[1] = back;
        return node;
    }

    // A node (the last made: its sides are leaves) whose sides are the same leaf taken back out, that leaf in its place
    // (counted once). Its parent may fold in turn. (qbsp's PruneNodes; 2026-11-26, hullspeed)
    int fold(int node, int contents)
    {
        nodes_->resize(static_cast<za::SizeT>(node));
        --*(contents == CONTENTS_SOLID ? solid_ : empty_);
        ++folded;
        return contents;
    }
    int folded = 0; // nodes folded (fold)

    // Its leaf counts added (a merged piece of the build's).
    void addLeaves(int solid, int empty)
    {
        *solid_ += solid;
        *empty_ += empty;
    }

    [[nodiscard]] za::Vector<mclipnode_t>& nodes()
    {
        return *nodes_;
    }

    // Its leaf counts, read and put back (the merge's redo of a unit above a failed one: emit).
    void leafCounts(int& solid, int& empty) const
    {
        solid = *solid_;
        empty = *empty_;
    }
    void setLeafCounts(int solid, int empty)
    {
        *solid_ = solid;
        *empty_ = empty;
    }

private:
    static long long key(float d)
    {
        return planeKey(d);
    }

    // The first plane of the key's within qbsp's epsilons of n, d (in the order they were added: base's first), else -1.
    int find(long long kk, const glm::dvec3& n, double d) const
    {
        if (base_)
        {
            if (const int id = base_->find(kk, n, d); id >= 0)
            {
                return id;
            }
        }
        const auto found = index_->find(kk);
        if (found == index_->end())
        {
            return -1;
        }
        for (const int id : found->second)
        {
            const mplane_t& p = planeAt(id);
            // qbsp's epsilons (a normal's components, not their dot: far from the origin a small turn is far off)
            if (za::abs(p.dist - d) < 0.01 && za::abs(p.normal[0] - n.x) < 1e-5 && za::abs(p.normal[1] - n.y) < 1e-5 &&
                za::abs(p.normal[2] - n.z) < 1e-5)
            {
                return id;
            }
        }
        return -1;
    }

    // The first plane of the key's with these values (base's first), else -1.
    int findSame(long long kk, const mplane_t& as) const
    {
        if (base_)
        {
            if (const int id = base_->findSame(kk, as); id >= 0)
            {
                return id;
            }
        }
        const auto found = index_->find(kk);
        if (found == index_->end())
        {
            return -1;
        }
        for (const int id : found->second)
        {
            const mplane_t& p = planeAt(id);
            if (p.normal[0] == as.normal[0] && p.normal[1] == as.normal[1] && p.normal[2] == as.normal[2] &&
                p.dist == as.dist && p.type == as.type && p.signbits == as.signbits)
            {
                return id;
            }
        }
        return -1;
    }

    // vr_hull_leafdebug: the solid piece making the watched point's leaf.
    void describe(const Frag& f, const Poly& region) const
    {
        glm::dvec3 lo{1e300}, hi{-1e300};
        for (const Face& face : region)
        {
            for (const glm::dvec3& v : face.w)
            {
                lo = glm::min(lo, v);
                hi = glm::max(hi, v);
            }
        }
        Con_Printf("leaf: solid by a piece %.2f %.2f %.2f .. %.2f %.2f %.2f; the leaf %.2f %.2f %.2f .. %.2f %.2f %.2f\n",
                   f.lo.x,
                   f.lo.y,
                   f.lo.z,
                   f.hi.x,
                   f.hi.y,
                   f.hi.z,
                   lo.x,
                   lo.y,
                   lo.z,
                   hi.x,
                   hi.y,
                   hi.z);
        for (const Face& face : f.poly)
        {
            Con_Printf("  face %.3f %.3f %.3f d %.3f, %d points, tag %d\n",
                       face.normal.x,
                       face.normal.y,
                       face.normal.z,
                       face.dist,
                       static_cast<int>(face.w.size()),
                       face.tag);
        }
        if (f.brush && debugBrushes)
        {
            const Brush& br = *f.brush;
            Con_Printf("  brush %d %s %.2f %.2f %.2f .. %.2f %.2f %.2f, %u planes:\n",
                       static_cast<int>(&br - debugBrushes->brushes.data()),
                       br.clip ? "(clip)" : "",
                       br.mins.x,
                       br.mins.y,
                       br.mins.z,
                       br.maxs.x,
                       br.maxs.y,
                       br.maxs.z,
                       br.count);
            for (za::U32 i = 0; i < br.count; ++i)
            {
                const Plane& q = debugBrushes->planes[br.first + i];
                Con_Printf("    plane %.4f %.4f %.4f d %.3f\n", q.normal.x, q.normal.y, q.normal.z, q.dist);
            }
        }
    }

    // A piece reaching out of its grown brush's bounds (the padded box it was cut from) lost a bounding face to the
    // epsilon (a sliver of one: the build can't tell) and runs on to the bogus winding's end: its leaf would be solid
    // out in the open (found with a monster's 24-wide hull on e1m4, a recovered clip brush's piece). It is cut by that
    // box's faces again, as live faces. False: nothing left of it.
    bool bounded(Frag& f)
    {
        if (!f.brush)
        {
            return true;
        }
        const glm::dvec3 pad = f.brush->clip ? glm::dvec3{2.0} : glm::dvec3{ext_} + 2.0;
        const glm::dvec3 lo = glm::dvec3{f.brush->mins} - pad, hi = glm::dvec3{f.brush->maxs} + pad;
        constexpr double slack = 0.5;
        bool             cut   = false;
        for (int axis = 0; axis < 3; ++axis)
        {
            for (int s = 0; s < 2; ++s)
            {
                if (s ? f.hi[axis] <= hi[axis] + slack : f.lo[axis] >= lo[axis] - slack)
                {
                    continue;
                }
                glm::dvec3 n0{0.0};
                n0[axis]       = s ? 1.0 : -1.0;
                const int  tag = plane(n0, s ? hi[axis] : -lo[axis]);
                glm::dvec3 n;
                double     d;
                oriented(tag, n0, n, d);
                Poly front, back;
                splitPoly(ZA_MOVE(f.poly), n, d, front, back);
                if (back.empty())
                {
                    return false;
                }
                if (!front.empty())
                {
                    back.back().tag = tag;
                }
                f.poly = ZA_MOVE(back);
                cut    = true;
            }
        }
        rebounded += cut;
        return !cut || finish(f, -1);
    }

    // The table's plane i, facing the way n does.
    void oriented(int i, const glm::dvec3& n, glm::dvec3& on, double& od) const
    {
        const mplane_t& p = planeAt(i);
        on                = glm::dvec3{p.normal[0], p.normal[1], p.normal[2]};
        od                = p.dist;
        if (glm::dot(on, n) < 0.0)
        {
            on = -on;
            od = -od;
        }
    }

    // Its faces on the plane just split on (n, d; it is on the side `sign` points to) are done with; its bounds and
    // live faces. False: a sliver, nothing of it further than the epsilon from that plane (a face lying on the plane
    // goes to both sides of the split: the side the piece is not on gets the face alone, flat).
    static bool finish(Frag& f, int split, const glm::dvec3& n = glm::dvec3{0.0}, double d = 0.0, double sign = 0.0)
    {
        f.lo         = glm::dvec3{1e300};
        f.hi         = glm::dvec3{-1e300};
        f.live       = 0;
        double reach = 0.0;
        for (Face& face : f.poly)
        {
            if (face.tag == split)
            {
                face.tag = -1;
            }
            for (const glm::dvec3& v : face.w)
            {
                f.lo  = glm::min(f.lo, v);
                f.hi  = glm::max(f.hi, v);
                reach = za::max(reach, (glm::dot(n, v) - d) * sign);
            }
            f.live += face.tag >= 0; // (a face lost to the epsilon too: its plane still bounds the piece)
        }
        return f.lo.x <= f.hi.x && f.hi.x - f.lo.x >= 0.01 && f.hi.y - f.lo.y >= 0.01 && f.hi.z - f.lo.z >= 0.01 &&
               (sign == 0.0 || reach >= 0.01);
    }

    // finish for a piece the split left whole (g: f's faces, on the side `reach` is the furthest of their points from
    // the plane, its sign turned to that side): f's bounds (its points' own: the same numbers finish gets), the rest as
    // finish does it.
    static bool finishWhole(Frag& g, const Frag& f, int split, double reach)
    {
        g.lo   = f.lo;
        g.hi   = f.hi;
        g.live = 0;
        for (Face& face : g.poly)
        {
            if (face.tag == split)
            {
                face.tag = -1;
            }
            g.live += face.tag >= 0;
        }
        reach = za::max(0.0, reach);
        return g.lo.x <= g.hi.x && g.hi.x - g.lo.x >= 0.01 && g.hi.y - g.lo.y >= 0.01 && g.hi.z - g.lo.z >= 0.01 &&
               reach >= 0.01;
    }

    // qbsp's choice (qbsp3's SelectSplitSide, on the pieces' bounds): the plane that most pieces lie on and that splits
    // the fewest, balanced, axial first. Many pieces: a sample of the planes (the build's time).
    int choose(const Frags& frags)
    {
        // The pieces' live faces' planes (in the order first met) and how many faces lie on each: counted in a table
        // the size of the faces (open addressed), not of the tree's planes (an array of all the planes a builder was
        // 5 MB on vrstart, made and zeroed by each of the pool's 2000 builders a tree: a third of its build).
        za::SizeT faces = 0;
        for (const Frag& f : frags)
        {
            faces += f.poly.size();
        }
        za::SizeT size = 16;
        while (size < faces * 2)
        {
            size *= 2;
        }
        const za::SizeT mask = size - 1;
        slots_.clear();
        slots_.resize(size, -1);
        cands_.clear();
        for (const Frag& f : frags)
        {
            for (const Face& face : f.poly)
            {
                if (face.tag < 0)
                {
                    continue;
                }
                za::SizeT i = (static_cast<za::SizeT>(static_cast<za::U32>(face.tag)) * 0x9E3779B97F4A7C15ull >> 20) & mask;
                while (slots_[i] >= 0 && cands_[static_cast<za::SizeT>(slots_[i])].tag != face.tag)
                {
                    i = (i + 1) & mask;
                }
                if (slots_[i] < 0)
                {
                    slots_[i] = static_cast<int>(cands_.size());
                    cands_.pushBack(Cand{face.tag, 0});
                }
                ++cands_[static_cast<za::SizeT>(slots_[i])].facing;
            }
        }
        // The axial planes first, each group in the order met (a stable partition, in two passes over a copy: in place
        // it rotated blocks, N log N moves for every node of the tree)
        sorted_.clear();
        for (int axial = 1; axial >= 0; --axial)
        {
            for (const Cand& c : cands_)
            {
                if ((planeAt(c.tag).type < 3) == (axial != 0))
                {
                    sorted_.pushBack(c);
                }
            }
        }
        cands_.swap(sorted_);
        const za::SizeT step = za::max<za::SizeT>(1, cands_.size() * frags.size() / chooseBudget);
        // The pieces' bounds, their centres and half sizes, an array per axis (the planes are weighed against them in
        // turn: read in a row, not out of the pieces themselves; the same numbers as from the pieces).
        const za::SizeT nf = frags.size();
        bounds_.resize(nf * 12);
        double* const box = bounds_.data();
        for (za::SizeT i = 0; i < nf; ++i)
        {
            const Frag& f = frags[i];
            for (int a = 0; a < 3; ++a)
            {
                box[(0 + a) * nf + i] = f.lo[a];
                box[(3 + a) * nf + i] = f.hi[a];
                box[(6 + a) * nf + i] = (f.lo[a] + f.hi[a]) * 0.5;
                box[(9 + a) * nf + i] = (f.hi[a] - f.lo[a]) * 0.5;
            }
        }
        int       best      = cands_.front().tag;
        long long bestValue = LLONG_MIN;
        for (za::SizeT ci = 0; ci < cands_.size(); ci += step)
        {
            const int        c = cands_[ci].tag;
            const mplane_t&  p = planeAt(c);
            const glm::dvec3 n{p.normal[0], p.normal[1], p.normal[2]};
            const double     dist  = p.dist;
            int              front = 0, back = 0;
            if (p.type < 3)
            {
                const double* const lo = box + (0 + p.type) * nf;
                const double* const hi = box + (3 + p.type) * nf;
                for (za::SizeT i = 0; i < nf; ++i)
                {
                    const bool isBack = hi[i] - dist <= onEpsilon;
                    back += isBack;
                    front += !isBack && lo[i] - dist >= -onEpsilon;
                }
            }
            else
            {
                const double        ax = za::abs(n.x), ay = za::abs(n.y), az = za::abs(n.z);
                const double *const cx = box + 6 * nf, *const cy = box + 7 * nf, *const cz = box + 8 * nf;
                const double *const hx = box + 9 * nf, *const hy = box + 10 * nf, *const hz = box + 11 * nf;
                for (za::SizeT i = 0; i < nf; ++i)
                {
                    const double s      = n.x * cx[i] + n.y * cy[i] + n.z * cz[i] - dist; // (glm::dot's order)
                    const double r      = ax * hx[i] + ay * hy[i] + az * hz[i];
                    const bool   isBack = s + r <= onEpsilon;
                    back += isBack;
                    front += !isBack && s - r >= -onEpsilon;
                }
            }
            const int splits = static_cast<int>(nf) - front - back;
            const long long value = 5ll * cands_[ci].facing - 5ll * splits - za::abs(front - back) + (p.type < 3 ? 5 : 0);
            if (value > bestValue)
            {
                bestValue = value;
                best      = c;
            }
        }
        return best;
    }

    static constexpr za::SizeT chooseBudget = 40000; // planes x pieces weighed at a node, at most

    const TreeBuilder*       base_      = nullptr; // (a builder on the pool) the table it adds to
    za::SizeT                baseCount_ = 0;       // base's planes
    const TreeBuilder*       root_ = nullptr; // (a builder on the pool) the tree's own builder, at the end of the bases
    za::SizeT                rootCount_ = 0;  // ... its planes (unchanged while this one works)
    za::Vector<mplane_t>*    planes_;         // its planes (after base's)
    za::Vector<mclipnode_t>* nodes_;
    int*                     solid_;
    int*                     empty_;
    glm::vec3                ext_; // the box's half size
    za::Vector<PlaneAsk>*    log_ = nullptr;
    PlaneIndex               ownIndex_;             // (a builder on the pool) its own planes' index
    PlaneIndex*              index_   = &ownIndex_; // its planes by key(dist): the tree's, or its own
    za::SizeT*               indexed_ = nullptr; // (the tree's builder) how many of the tree's planes its index holds
    struct Cand
    {
        int tag;    // the plane
        int facing; // the faces on it
    };
    za::Vector<int>    slots_; // (choose) its table: an index in cands_, or -1
    za::Vector<Cand>   cands_;
    za::Vector<Cand>   sorted_; // (choose) cands_ with the axial planes first
    za::Vector<double> bounds_; // (choose) the pieces' bounds by axis: lo, hi, centre, half size
};

// A tree's build shared out on the game's thread pool, the same tree as the build on one thread (buildTree's reference,
// vr_jobs_parallel 0), node for node and plane for plane:
// - The brushes are grown on one thread (they add most of the table's planes, and nearly the same planes as each
//   other: grown apart, nearly every brush would be done again). The tree's top is split `shareDepth` levels down,
//   each node's split and, below the top, each subtree a unit, the two sides of a node at once.
// - A unit asks the table for its planes as it would on one thread, but it only sees the table as it was when it began
//   (its base's), not the planes the units before it (in the order the build on one thread goes) add meanwhile. So it
//   adds its planes to a table of its own, and logs what it asked and got.
// - The merge then goes through the units in that order, asking the tree's table the same: if every answer is the
//   plane the unit had (the same values; a plane it added: a plane new to it, one to one), it computed what the build
//   on one thread computes, and its pieces or nodes are taken, its planes renumbered. Else (rarely: two units adding
//   nearly the same plane) its planes are taken back out of the table and it is done again there, on the merging
//   thread, as the build on one thread does it.
// - Below the top's levels a unit of many pieces (shareBig or more) is split further, down to shareDeepest: a tree's
//   splits are often far from balanced (vrstart's 28x56 tree: a unit of 20,423 pieces at the top's last level, 9.5 s of
//   its 10.9 alone). Those deeper units keep no input (a copy of their pieces at every level would cost gigabytes): one
//   whose check fails fails the unit above it, up to the nearest that kept its input (a unit of the top's last level,
//   or a subtree of the top's levels), which is then done again on the merging thread as before (the same work as
//   without the deeper split, at worst). The splits of the top's levels above the last keep none either, but the top
//   (speculate).
// - What is kept is packed (PackedFrags: about half a Face's bytes), and the pieces of all the trees compiled at once are
//   held within a memory budget (gatedCompile): vrstart's first build peaked at 10.9 GB of working set, now about 3
//   (archive/ROUND21.md, "The hull build's memory").
constexpr int       shareDepth   = 10;  // the top's levels: up to 1024 subtrees
constexpr za::SizeT shareMin     = 48;  // fewer pieces: a subtree of their own (not split further here)
constexpr za::SizeT shareBig     = 512; // below the top's levels: this many pieces or more split further
constexpr int       shareDeepest = -24; // ... down to this depth (the top's levels count down to 0)

// The map load's collision builds as its loading panel shows them (hullwait, 2026-11-26): each tree the load waits for,
// with what its build has done so far (its brushes grown; its top's units built, each unit worth its share of the
// whole: half its parent's, so the leaves add up to shareWhole), written by the pool, read by the panel (settle). The
// main thread fills an entry before the tree's job is posted and publishes it with `count`; the entries are not changed
// but for their counters until the load's trees are done (settle empties the list).
constexpr za::U64 shareWhole   = za::U64{1} << 40; // (the deepest unit: shareDepth - shareDeepest = 34 levels down)
constexpr int     maxLoadTrees = 24;

struct LoadTree
{
    const Tree*         tree = nullptr;
    const char*         what = "";  // the box: "standing", "crouching", "lying down", "monsters"
    za::Atomic<int>     state{0};   // 0 waiting, 1 being read or built, 2 ready
    za::Atomic<za::U64> brushes{0}; // the brushes it grows (as its build begins)
    za::Atomic<za::U64> grown{0};   // of those, grown into pieces
    za::Atomic<za::U64> share{0};   // of shareWhole, its top's units built
};

struct LoadTrees
{
    LoadTree        trees[maxLoadTrees];
    za::Atomic<int> count{0}; // (stored with release once an entry is filled)
};

LoadTrees loadTrees; // seat-shared: the map's hull trees (one map)

// t's entry, if the load waits for it (any thread).
LoadTree* loadTreeOf(const Tree* t)
{
    const int n = loadTrees.count.loadAcquire();
    for (int i = 0; i < n; ++i)
    {
        if (loadTrees.trees[i].tree == t)
        {
            return &loadTrees.trees[i];
        }
    }
    return nullptr;
}

// How much of t's build is done, 0 to 1 (its brushes grown about a quarter of a build's time, its units the rest).
double loadTreeDone(const LoadTree& e)
{
    const int state = e.state.loadAcquire();
    if (state != 1)
    {
        return state == 2 ? 1.0 : 0.0;
    }
    const za::U64 brushes = e.brushes.loadRelaxed();
    const double  grown   = brushes ? static_cast<double>(e.grown.loadRelaxed()) / static_cast<double>(brushes) : 0.0;
    const double  units   = static_cast<double>(e.share.loadRelaxed()) / static_cast<double>(shareWhole);
    return za::min(0.95, 0.25 * grown + 0.7 * units);
}

// A unit's pieces kept for a redo (emit), packed: each face's points as many as it has (a Face holds windingInline in
// place, 4.5 used on average), the same numbers, unpacked into the same pieces.
struct PackedFrags
{
    struct Piece
    {
        glm::dvec3   lo, hi;
        const Brush* brush;
        int          live;
        za::U32      faces;
    };
    struct Side
    {
        glm::dvec3 normal;
        double     dist;
        int        tag;
        za::U32    points;
    };
    za::Vector<Piece>      pieces;
    za::Vector<Side>       faces;
    za::Vector<glm::dvec3> points;
};

PackedFrags pack(const Frags& frags)
{
    PackedFrags p;
    za::SizeT   faces = 0, points = 0;
    for (const Frag& f : frags)
    {
        faces += f.poly.size();
        for (const Face& face : f.poly)
        {
            points += face.w.size();
        }
    }
    p.pieces.reserve(frags.size());
    p.faces.reserve(faces);
    p.points.reserve(points);
    for (const Frag& f : frags)
    {
        p.pieces.pushBack(PackedFrags::Piece{f.lo, f.hi, f.brush, f.live, static_cast<za::U32>(f.poly.size())});
        for (const Face& face : f.poly)
        {
            p.faces.pushBack(PackedFrags::Side{face.normal, face.dist, face.tag, static_cast<za::U32>(face.w.size())});
            for (const glm::dvec3& v : face.w)
            {
                p.points.pushBack(v);
            }
        }
    }
    return p;
}

Frags unpack(const PackedFrags& p)
{
    Frags frags;
    frags.reserve(p.pieces.size());
    za::SizeT face = 0, point = 0;
    for (const PackedFrags::Piece& piece : p.pieces)
    {
        Frag f;
        f.lo    = piece.lo;
        f.hi    = piece.hi;
        f.brush = piece.brush;
        f.live  = piece.live;
        f.poly.resize(piece.faces);
        for (Face& out : f.poly)
        {
            const PackedFrags::Side& side = p.faces[face++];
            out.normal                    = side.normal;
            out.dist                      = side.dist;
            out.tag                       = side.tag;
            out.w                         = Winding(p.points.data() + point, p.points.data() + point + side.points);
            point += side.points;
        }
        frags.pushBack(ZA_MOVE(f));
    }
    return frags;
}

struct Unit
{
    const Unit* parent    = nullptr; // the unit whose split made its pieces (none: the tree's own table is its base)
    za::SizeT   baseCount = 0;       // the planes it saw (its base's)
    za::Vector<mplane_t> planes;     // those it added (numbered from baseCount)
    za::Vector<PlaneAsk> log;
    za::Vector<int>      map; // its planes' numbers in the tree's table (the merge)
    int                  solid = 0, empty = 0, rebounded = 0, folded = 0;
    // A node's: a leaf (kind 0: root its contents), a split (kind 1: split, kids), a subtree (kind 2: root and nodes,
    // numbered from 0); input: its pieces (done again from them if the merge's check fails), packed, kept only by the
    // top, the top's last level and the subtrees of the top's levels (kept).
    int                     kind  = 0;
    bool                    kept  = false;
    int                     root  = 0;
    int                     split = 0;
    za::UniquePtr<Unit>     kids[2]{nullptr, nullptr};
    za::Vector<mclipnode_t> nodes;
    PackedFrags             input;
    double                  ms     = 0.0; // (kind 2) its build's time, and its pieces (the tree's report)
    za::SizeT               pieces = 0;
};

// The merge's state: which unit's plane each plane added to the tree's table since `start` is.
struct Merge
{
    za::SizeT               start = 0;
    za::Vector<const Unit*> owner;      // [plane - start]
    int                     redone = 0; // units done again on the merging thread
    // (buildModelsAtOnce: a model's unit, its base the tree's table before any model) a plane it added may be one an
    // earlier model added since, of exactly the same values: the one-thread build finds that one, and each later ask
    // is checked against it all the same.
    bool reuse = false;

    // A plane number of u's (or of the units above it) in the tree's table.
    [[nodiscard]] int real(const Unit& u, int id) const
    {
        for (const Unit* x = &u; x; x = x->parent)
        {
            if (static_cast<za::SizeT>(id) >= x->baseCount)
            {
                return x->map[static_cast<za::SizeT>(id) - x->baseCount];
            }
        }
        return id;
    }

    [[nodiscard]] bool mine(int id, const Unit& u) const
    {
        const za::SizeT i = static_cast<za::SizeT>(id) - start;
        const Unit*     o = i < owner.size() ? owner[i] : nullptr;
        for (const Unit* x = &u; x && o; x = x->parent)
        {
            if (o == x)
            {
                return true;
            }
        }
        return false;
    }

    void own(za::SizeT from, za::SizeT to, const Unit& u)
    {
        owner.resize(za::max(owner.size(), to - start), nullptr);
        for (za::SizeT i = from; i < to; ++i)
        {
            owner[i - start] = &u;
        }
    }

    static bool same(const mplane_t& a, const mplane_t& b)
    {
        return ZA_MEMCMP(a.normal, b.normal, sizeof(a.normal)) == 0 &&
               ZA_MEMCMP(&a.dist, &b.dist, sizeof(a.dist)) == 0 && a.type == b.type && a.signbits == b.signbits;
    }

    // u's asks put to the tree's table (tb) in turn: whether every answer is the plane u had.
    bool adopt(TreeBuilder& tb, Unit& u)
    {
        u.map.clear();
        u.map.resize(u.planes.size(), -1);
        for (const PlaneAsk& a : u.log)
        {
            const int  got = tb.plane(a.n, a.d);
            const auto id  = static_cast<za::SizeT>(a.id);
            if (id < u.baseCount)
            {
                if (got != (u.parent ? real(*u.parent, a.id) : a.id))
                {
                    return false;
                }
                continue;
            }
            int& to = u.map[id - u.baseCount];
            if (to >= 0)
            {
                if (to != got)
                {
                    return false;
                }
                continue;
            }
            // One it added: the table's must be new to it (not one it or the units above it could see or had) and the
            // same. (reuse: or one an earlier model added, not given to another of its planes)
            const bool earlier = reuse && static_cast<za::SizeT>(got) < start && static_cast<za::SizeT>(got) >= u.baseCount;
            if ((static_cast<za::SizeT>(got) < start && !earlier) || (!earlier && mine(got, u)) ||
                !same(tb.planeAt(got), u.planes[id - u.baseCount]))
            {
                return false;
            }
            if (earlier)
            {
                for (const int other : u.map)
                {
                    if (other == got)
                    {
                        return false;
                    }
                }
            }
            to = got;
            if (!earlier)
            {
                own(static_cast<za::SizeT>(got), static_cast<za::SizeT>(got) + 1, u);
            }
        }
        return true;
    }

    // What u's asks added taken out again, before it is done on the merging thread.
    void undo(TreeBuilder& tb, za::SizeT to)
    {
        tb.rollback(to);
        owner.resize(za::min(owner.size(), to - start));
    }
};

jobs::Site speculateSite{"hull speculate"}; // (its parallelFor: vr_jobs_sites)

// A unit of the tree's top (its pieces), over base; its sides' units at once below it.
void speculate(Unit& u, const TreeBuilder& base, Frags&& frags, int depth, LoadTree* progress)
{
    u.baseCount = base.count();
    TreeBuilder tb{base, u.planes, u.nodes, u.solid, u.empty, u.log};
    u.kept           = depth >= 0;
    const auto built = [&] // (its share of the whole: half its parent's)
    {
        if (progress)
        {
            progress->share.fetchAddRelaxed(shareWhole >> za::min(shareDepth - depth, 40));
        }
    };
    if (frags.size() < shareMin || (depth <= 0 && (frags.size() < shareBig || depth <= shareDeepest)))
    {
        u.kind = 2;
        if (u.kept)
        {
            u.input = pack(frags);
        }
        u.pieces      = frags.size();
        const auto t0 = za::Clock::nowNanoseconds();
        u.root        = tb.build(frags);
        u.ms          = za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - t0);
        built();
    }
    else if (const int contents = tb.leaf(frags))
    {
        u.kind = 0; // (asks for no plane: never done again)
        u.root = contents;
        built();
    }
    else
    {
        u.kind = 1;
        // A split's input kept only by the top and the top's last level (the units below fail up to those). The levels
        // between keep none: their own checks fail only if their split asked for a plane (a piece cut back to its
        // brush's bounds: none of vrstart's 2765 splits there did), and such a failure is redone from the top (the
        // whole tree on the merging thread, as the build on one thread). A copy each, freed after the split, was 5 GB
        // of transient copies for vrstart (and the heap, holding what a load frees, did not always use it again: 11 GB
        // at times).
        u.kept = u.kept && (!u.parent || depth == 0);
        if (u.kept)
        {
            u.input = pack(frags);
        }
        Frags      sides[2];
        glm::dvec3 n;
        double     d;
        u.split = tb.split(frags, sides, n, d);
        for (int side = 0; side < 2; ++side)
        {
            u.kids[side]         = za::makeUnique<Unit>();
            u.kids[side]->parent = &u;
        }
        jobs::parallelFor(speculateSite,
                          2,
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT i = begin; i < end; ++i)
            {
                speculate(*u.kids[i], tb, ZA_MOVE(sides[i]), depth - 1, progress);
            }
        });
    }
    u.rebounded = tb.rebounded;
    u.folded    = tb.folded;
}

// u's nodes into the tree (in the order the build on one thread makes them); its root. False: u's check (or one below
// it) failed and u kept no input to do it again from: everything it added is taken back out, for the unit above to redo.
bool emit(TreeBuilder& tb, Unit& u, Merge& m, int& root)
{
    const za::SizeT          saved      = tb.count();
    za::Vector<mclipnode_t>& nodes      = tb.nodes();
    const za::SizeT          savedNodes = nodes.size();
    int                      savedSolid = 0, savedEmpty = 0;
    tb.leafCounts(savedSolid, savedEmpty);
    const int savedRebounded = tb.rebounded, savedFolded = tb.folded;
    // u done again from its input (the build on one thread), or false if it has none
    const auto redo = [&]
    {
        m.undo(tb, saved);
        nodes.resize(savedNodes);
        tb.setLeafCounts(savedSolid, savedEmpty);
        tb.rebounded = savedRebounded;
        tb.folded    = savedFolded;
        if (!u.kept)
        {
            return false;
        }
        ++m.redone;
        Frags input = unpack(u.input);
        root        = tb.build(input);
        m.own(saved, tb.count(), u);
        return true;
    };
    if (!m.adopt(tb, u))
    {
        return redo();
    }
    tb.addLeaves(u.solid, u.empty);
    tb.rebounded += u.rebounded;
    tb.folded += u.folded;
    if (u.kind == 0)
    {
        root = u.root;
        return true;
    }
    if (u.kind == 2)
    {
        const int offset = static_cast<int>(nodes.size());
        for (mclipnode_t n : u.nodes)
        {
            n.planenum = m.real(u, n.planenum);
            for (int& c : n.children)
            {
                c = c >= 0 ? c + offset : c;
            }
            nodes.pushBack(n);
        }
        root = u.root >= 0 ? u.root + offset : u.root;
        return true;
    }
    const int node = static_cast<int>(nodes.size());
    nodes.pushBack(mclipnode_t{m.real(u, u.split), {0, 0}});
    int front = 0, back = 0;
    if (!emit(tb, *u.kids[0], m, front) || !emit(tb, *u.kids[1], m, back))
    {
        return redo();
    }
    if (front < 0 && front == back) // (the build on one thread's fold: TreeBuilder::fold)
    {
        root = tb.fold(node, front);
        return true;
    }
    nodes[static_cast<za::SizeT>(node)].children[0] = front;
    nodes[static_cast<za::SizeT>(node)].children[1] = back;
    root                                            = node;
    return true;
}

jobs::Site growSite{"hull grow"}; // (its parallelFor: vr_jobs_sites)

// The brushes grown by the box into pieces (in list's order, into frags) as tb.grow on one thread grows them, but on
// the pool: runs of growRun brushes, each run grown by a builder over tb's table as it is (only read meanwhile), with
// planes of its own and every ask logged. Then, brush by brush in list's order, its asks are put to tb's table as on
// one thread: if every answer is a plane of the same values as the run's answer (so its cuts were the same), its piece
// is taken, its faces' planes renumbered to the table's; else (a nearly equal plane added before it by a brush the run
// did not see) what its asks added is taken back out and the brush grown again here. vrstart's 33k brushes a tree: 1.5
// s on one thread.
constexpr za::SizeT growRun = 256;

// The same plane in value (a zero's sign aside: a plane first asked for facing the other way is stored negated, -0 in
// its zero components; every cut made with either is the same).
bool sameValues(const mplane_t& a, const mplane_t& b)
{
    return a.normal[0] == b.normal[0] && a.normal[1] == b.normal[1] && a.normal[2] == b.normal[2] && a.dist == b.dist &&
           a.type == b.type && a.signbits == b.signbits;
}

void growAllOnPool(TreeBuilder&                    tb,
                   const Brushes&                  b,
                   const za::Vector<const Brush*>& list,
                   const glm::dvec3&               ext,
                   Frags&                          frags,
                   LoadTree*                       progress)
{
    struct Run
    {
        za::Vector<mplane_t>    planes;
        za::Vector<mclipnode_t> nodes; // (unused: a builder's)
        int                     solid = 0, empty = 0;
        za::Vector<PlaneAsk>    log;
        Frags                   frags;
        za::Vector<za::U32>     logStart;  // [brush of the run]: its first ask in log (and one past the last's)
        za::Vector<int>         fragOf;    // [brush of the run]: its piece in frags, or -1 (nothing left of it)
        za::Vector<int>         rebounded; // [brush of the run]: its pieces cut back (bounded)
        za::Vector<int>         map;       // its planes' numbers in tb's table (-1: not yet)
    };
    const za::SizeT baseCount = tb.count();
    // The planes the table gives the brushes' own planes (the most of its asks), asked in list's order of a builder
    // over tb, as on one thread: the runs cut with these, so a brush's cuts are mostly the build on one thread's even
    // where a brush before it, in another run, added a nearly equal plane first (most of vrstart's brushes: its
    // terrain's prisms share their sides' planes to within the table's epsilons).
    za::Vector<za::U32>  givenStart;
    za::Vector<mplane_t> given;
    {
        za::Vector<mplane_t>    planes;
        za::Vector<mclipnode_t> nodes;
        int                     solid = 0, empty = 0;
        za::Vector<PlaneAsk>    log;
        TreeBuilder             pb{tb, planes, nodes, solid, empty, log};
        givenStart.reserve(list.size() + 1);
        for (const Brush* br : list)
        {
            givenStart.pushBack(static_cast<za::U32>(given.size()));
            for (za::U32 i = 0; i < br->count; ++i)
            {
                const Plane& q = b.planes[br->first + i];
                given.pushBack(pb.planeAt(pb.plane(glm::dvec3{q.normal}, q.dist + support(q, ext))));
            }
        }
        givenStart.pushBack(static_cast<za::U32>(given.size()));
    }
    za::Vector<Run> runs((list.size() + growRun - 1) / growRun);
    jobs::parallelFor(growSite,
                      runs.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT r = begin; r < end; ++r)
        {
            Run&            run = runs[r];
            TreeBuilder     lb{tb, run.planes, run.nodes, run.solid, run.empty, run.log};
            const za::SizeT last = za::min(list.size(), (r + 1) * growRun);
            for (za::SizeT i = r * growRun; i < last; ++i)
            {
                run.logStart.pushBack(static_cast<za::U32>(run.log.size()));
                const int before = lb.rebounded;
                Frag      f;
                if (lb.grow(b, *list[i], ext, f, given.data() + givenStart[i]))
                {
                    run.fragOf.pushBack(static_cast<int>(run.frags.size()));
                    run.frags.pushBack(ZA_MOVE(f));
                }
                else
                {
                    run.fragOf.pushBack(-1);
                }
                run.rebounded.pushBack(lb.rebounded - before);
            }
            run.logStart.pushBack(static_cast<za::U32>(run.log.size()));
            if (progress)
            {
                progress->grown.fetchAddRelaxed(static_cast<za::U64>(last - r * growRun));
            }
        }
    });
    za::Vector<za::SizeT> touched; // (a brush's) the run's planes it gave numbers to
    for (za::SizeT r = 0; r < runs.size(); ++r)
    {
        Run& run = runs[r];
        run.map.clear();
        run.map.resize(run.planes.size(), -1);
        for (za::SizeT k = 0; k + 1 < run.logStart.size(); ++k)
        {
            const za::SizeT saved = tb.count();
            touched.clear();
            bool same = true;
            for (za::U32 q = run.logStart[k]; q < run.logStart[k + 1] && same; ++q)
            {
                const PlaneAsk& a   = run.log[q];
                const int       got = tb.plane(a.n, a.d);
                const auto      id  = static_cast<za::SizeT>(a.id);
                const mplane_t& had = id < baseCount ? tb.planeAt(a.id) : run.planes[id - baseCount];
                same                = sameValues(tb.planeAt(got), had);
                if (same && id >= baseCount)
                {
                    int& to = run.map[id - baseCount];
                    if (to < 0)
                    {
                        to = got;
                        touched.pushBack(id - baseCount);
                    }
                    same = to == got;
                }
            }
            const Brush& br = *list[r * growRun + k];
            if (!same)
            {
                tb.rollback(saved);
                for (const za::SizeT p : touched)
                {
                    run.map[p] = -1;
                }
                Frag f;
                if (tb.grow(b, br, ext, f))
                {
                    frags.pushBack(ZA_MOVE(f));
                }
                continue;
            }
            tb.rebounded += run.rebounded[k];
            if (run.fragOf[k] < 0)
            {
                continue;
            }
            Frag& f = run.frags[static_cast<za::SizeT>(run.fragOf[k])];
            for (Face& face : f.poly)
            {
                if (face.tag >= 0 && static_cast<za::SizeT>(face.tag) >= baseCount)
                {
                    face.tag = run.map[static_cast<za::SizeT>(face.tag) - baseCount];
                }
            }
            frags.pushBack(ZA_MOVE(f));
        }
        mem::release(run.frags);
    }
}

// The tree of one model (sub), built into t (its root: a node; a lone leaf gets a node of its own). Only t is written:
// trees for different boxes are built at once on the pool (report false there: the pieces cut back are returned, for
// the main thread to print). On the pool (vr_jobs_parallel) unless watching (vr_hull_leafdebug).
} // namespace
namespace detail
{
int buildTree(Tree& t, const Brushes& b, za::SizeT sub, const glm::dvec3* watch, bool report)
{
    const auto  t0 = za::Clock::nowNanoseconds();
    TreeBuilder tb{t};
    tb.watch        = watch;
    tb.debugBrushes = &b;
    const glm::dvec3         ext{t.ext};
    za::Vector<const Brush*> list;
    eachTreeBrush(b, sub, [&list](const Brush& br) { list.pushBack(&br); });
    if (sub == 0)
    {
        for (const int c : b.clips)
        {
            list.pushBack(&b.brushes[static_cast<za::SizeT>(c)]);
        }
    }
    LoadTree* progress = sub == 0 && !watch ? loadTreeOf(&t) : nullptr; // (the loading panel's: hullwait)
    if (progress)
    {
        progress->brushes.storeRelaxed(static_cast<za::U64>(list.size()));
        progress->state.storeRelease(1);
    }
    Frags frags;
    auto  growAll = [&]
    {
        for (const Brush* br : list)
        {
            Frag f;
            if (tb.grow(b, *br, ext, f))
            {
                frags.pushBack(ZA_MOVE(f));
            }
        }
    };
    int root = 0;
    if (!watch && jobs::parallel() && jobs::pool())
    {
        Merge      m;
        const auto g0 = za::Clock::nowNanoseconds();
        growAllOnPool(tb, b, list, ext, frags, progress);
        const auto g1 = za::Clock::nowNanoseconds();
        Unit       top;
        speculate(top, tb, ZA_MOVE(frags), shareDepth, progress);
        const auto g2 = za::Clock::nowNanoseconds();
        m.start       = tb.count();
        m.owner.clear();
        (void)emit(tb, top, m, root); // (top keeps its input, or can't fail: never false)
        const auto g3 = za::Clock::nowNanoseconds();
        t.growMs += za::nanosecondsToMilliseconds(g1 - g0);
        t.unitsMs += za::nanosecondsToMilliseconds(g2 - g1);
        t.mergeMs += za::nanosecondsToMilliseconds(g3 - g2);
        za::Vector<const Unit*> stack{&top};
        while (!stack.empty())
        {
            const Unit* x = stack.back();
            stack.popBack();
            if (x->kind == 2)
            {
                ++t.units;
                if (x->ms > t.slowestMs)
                {
                    t.slowestMs     = x->ms;
                    t.slowestPieces = x->pieces;
                }
            }
            for (const za::UniquePtr<Unit>& k : x->kids)
            {
                if (k)
                {
                    stack.pushBack(k.get());
                }
            }
        }
        t.redone += m.redone;
    }
    else
    {
        growAll();
        Poly region = watch ? boxPoly(glm::dvec3{-bogus * 0.5}, glm::dvec3{bogus * 0.5}) : Poly{};
        root        = tb.build(frags, watch ? &region : nullptr);
    }
    if (root < 0)
    {
        const int node = static_cast<int>(t.nodes.size());
        t.nodes.pushBack(mclipnode_t{tb.plane(glm::dvec3{0.0, 0.0, 1.0}, 0.0), {root, root}});
        root = node;
    }
    t.heads[sub] = root;
    if (sub == 0)
    {
        checkpoint(t); // (the prepared models' builds move it on: prepareBrushModels)
    }
    if (tb.rebounded && report)
    {
        Con_DPrintf("hull: %d pieces cut back to their brushes' bounds (%gx%g, model %d)\n",
                    tb.rebounded,
                    t.ext.x * 2.f,
                    t.ext.z * 2.f,
                    static_cast<int>(sub));
    }
    t.ms += za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - t0);
    t.folded += tb.folded;
    if (progress)
    {
        progress->state.storeRelease(2);
    }
    return tb.rebounded;
}
} // namespace detail
namespace
{

jobs::Site modelsSite{"hull models"}; // (buildModelsAtOnce's units and merges: vr_jobs_sites)

// The trees of these models (subs, in order) for each of these trees, as buildTree makes them one model after another,
// but all at once: each model of each tree built on the pool as a unit over its tree's table as it is now (only read
// meanwhile: a map's doors, lifts and walls are small, 940 builds of 1-2 ms on mge5m2, a tree's in a row 190 ms), then
// each tree's units merged in the models' order as the units of a tree's top are (Merge, emit: every plane asked of the
// tree's table again, the unit's taken only if each answer is the one it had). A model whose check fails (a plane
// nearly the same as one an earlier model added) is built again by buildTree there, as before. counts: the models built.
void buildModelsAtOnce(const za::Vector<Tree*>& sizes, const Brushes& b, const za::Vector<za::SizeT>& subs, za::Vector<int>& counts)
{
    struct Job
    {
        za::SizeT size = 0, sub = 0;
    };
    za::Vector<Job> work;
    // (each made by its tree's task below, which brings the tree's plane index up to date: a tree read from the disk
    // cache indexes all its planes, 300,000 on vrstart; done before the units read it)
    za::Vector<za::UniquePtr<TreeBuilder>> bases(sizes.size());
    for (za::SizeT i = 0; i < sizes.size(); ++i)
    {
        Tree& t = *sizes[i];
        if (t.heads.size() < b.subs.size())
        {
            t.heads.resize(b.subs.size(), -1);
        }
        for (const za::SizeT sub : subs)
        {
            if (t.heads[sub] < 0)
            {
                work.pushBack(Job{i, sub});
            }
        }
    }
    // The planes the table will give the models' brushes' own planes (most of their asks), asked of a builder over each
    // tree's table in the models' order, as one thread would (growAllOnPool's `given`): a unit cuts with those, so an
    // earlier model's nearly equal plane is the one it uses too.
    za::Vector<za::Vector<mplane_t>> given(sizes.size());
    za::Vector<za::SizeT>            givenAt(work.size()); // [unit]: its first brush's planes in given[its tree]
    jobs::parallelFor(modelsSite,
                      sizes.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            bases[i] = za::makeUnique<TreeBuilder>(*sizes[i]);
            za::Vector<mplane_t>    planes;
            za::Vector<mclipnode_t> nodes;
            int                     solid = 0, empty = 0;
            za::Vector<PlaneAsk>    log;
            TreeBuilder             pb{*bases[i], planes, nodes, solid, empty, log};
            const glm::dvec3        ext{sizes[i]->ext};
            for (za::SizeT k = 0; k < work.size(); ++k)
            {
                if (work[k].size != i)
                {
                    continue;
                }
                givenAt[k] = given[i].size();
                eachTreeBrush(b,
                              work[k].sub,
                              [&](const Brush& br)
                {
                    for (za::U32 q = 0; q < br.count; ++q)
                    {
                        const Plane& pl = b.planes[br.first + q];
                        given[i].pushBack(pb.planeAt(pb.plane(glm::dvec3{pl.normal}, pl.dist + support(pl, ext))));
                    }
                });
            }
        }
    });
    za::Vector<Unit> units(work.size());
    jobs::parallelFor(modelsSite,
                      work.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT k = begin; k < end; ++k)
        {
            const Job&  j  = work[k];
            const Tree& t  = *sizes[j.size];
            Unit&       u  = units[k];
            const auto  t0 = za::Clock::nowNanoseconds();
            u.baseCount    = bases[j.size]->count();
            TreeBuilder      ub{*bases[j.size], u.planes, u.nodes, u.solid, u.empty, u.log};
            const glm::dvec3 ext{t.ext};
            Frags            frags;
            const mplane_t*  g = given[j.size].data() + givenAt[k];
            eachTreeBrush(b,
                          j.sub,
                          [&](const Brush& br)
            {
                Frag f;
                if (ub.grow(b, br, ext, f, g))
                {
                    frags.pushBack(ZA_MOVE(f));
                }
                g += br.count;
            });
            u.kind      = 2;
            u.root      = ub.build(frags);
            u.rebounded = ub.rebounded;
            u.folded    = ub.folded;
            u.ms        = za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - t0);
        }
    });
    bases.clear();
    jobs::parallelFor(modelsSite,
                      sizes.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            Tree&       t = *sizes[i];
            TreeBuilder tb{t};
            for (za::SizeT k = 0; k < work.size(); ++k)
            {
                if (work[k].size != i)
                {
                    continue;
                }
                const za::SizeT sub = work[k].sub;
                Merge           m;
                m.start  = tb.count();
                m.reuse  = true;
                int root = 0;
                if (emit(tb, units[k], m, root))
                {
                    if (root < 0) // (a lone leaf: a node of its own, as buildTree gives it)
                    {
                        const int node = static_cast<int>(t.nodes.size());
                        t.nodes.pushBack(mclipnode_t{tb.plane(glm::dvec3{0.0, 0.0, 1.0}, 0.0), {root, root}});
                        root = node;
                    }
                    t.heads[sub] = root;
                    t.ms += units[k].ms;
                }
                else
                {
                    ++t.redone;
                    (void)buildTree(t, b, sub, nullptr, false);
                }
                ++counts[i];
            }
        }
    });
}

// Quake's trace of a point (the box's centre) through a model's tree.
} // namespace
namespace detail
{
trace_t treeTrace(const Tree& t, int head, const glm::vec3& start, const glm::vec3& end)
{
    trace_t tr;
    ZA_MEMSET(&tr, 0, sizeof(tr));
    tr.fraction = 1.f;
    tr.allsolid = true;
    VectorCopy(end, tr.endpos);
    hull_t h{};
    h.clipnodes     = const_cast<mclipnode_t*>(t.nodes.data());
    h.planes        = const_cast<mplane_t*>(t.planes.data());
    h.firstclipnode = head;
    h.lastclipnode  = static_cast<int>(t.nodes.size()) - 1;
    vec3_t a{start.x, start.y, start.z}, e{end.x, end.y, end.z};
    SV_RecursiveHullCheck(&h, head, 0.f, 1.f, a, e, &tr);
    return tr;
}
} // namespace detail
namespace
{

} // namespace
namespace detail
{
int clientNum(const edict_t* ent)
{
    if (!ent || qcvm != &sv.qcvm || !qcvm->edicts || qcvm->edict_size <= 0)
    {
        return -1;
    }
    const za::PtrDiffT bytes = reinterpret_cast<const byte*>(ent) - reinterpret_cast<const byte*>(qcvm->edicts);
    return static_cast<int>(bytes / qcvm->edict_size);
}
} // namespace detail
namespace
{

float hull1Height(const qmodel_t* world)
{
    const float h = world ? world->hulls[1].clip_maxs[2] - world->hulls[1].clip_mins[2] : 0.f;
    return h > 0.f ? h : 56.f;
}

// A player's own box: a client's, 32 wide (not a point, nor a box QC traces with).
bool isPlayerBox(const edict_t* ent, const float* mins, const float* maxs)
{
    const int num = clientNum(ent);
    return num >= 1 && num <= svs.maxclients && maxs[0] - mins[0] == 32.f && maxs[1] - mins[1] == 32.f;
}

// Crouching (always; HULLS.md "Crouching"): a client whose eyes are low has a box only as tall from his feet as
// the lowest of the crouched heights his eyes are under (vr_crouch_height, then every vr_crouch_step up to Quake's 56
// less 4), against the map, bodies and shots; he keeps it, standing up, until a taller box fits where he is. Indexed by
// client number (1..maxclients): the box's height, 0 standing; cleared at each map's load.
constexpr int   crouchSlots       = MAX_SCOREBOARD + 1;
constexpr int   maxCrouchLevels   = 8;
constexpr float crouchStandMargin = 2.f; // units his eyes rise past a box's top before a taller one is tried
float           crouchBox[crouchSlots]{};

// Crouched, slower (vr_crouch_speed; VR_CrouchSpeedMax): per client, his eyes' height over his feet at his last move
// (0: unknown) and the slowing's share now (0 none .. 1 fully crouched), eased towards his eyes' over
// crouchSpeedEaseTime; cleared at each map's load. Fully slowed crouchSpeedBand units under the tallest crouched box's
// top; the crouched most speed never over crouchSpeedQuiet of the stealth AI's footsteps' speed (vr_stealth_run_speed).
constexpr float crouchSpeedBand     = 8.f;
constexpr float crouchSpeedEaseTime = 0.25f;
constexpr float crouchSpeedQuiet    = 0.9f;
// pouchspeed (his notes vrtesthall_2026-12-04_00-39-08, vrtutorial_2026-12-04_00-40-48: "the base speed got slower and
// slower ... maybe the crouch one is being applied to the standing speed"): the slowing starts no higher than his own
// standing eyes (vr_height_calibration over the floor vr_floor_offset puts under his box's origin, as .vr_stand reads
// them) less this, in metres. His eyes at 1.56 m and his floor calibrated stood at 48.5 units over his feet, under the
// tallest crouched box's top (52): half crouched standing upright, 0.78 of every speed at Crouched Speed 0.5.
constexpr float crouchSpeedStandMargin = 0.1f;
float           crouchEye[crouchSlots]{};
float           crouchSlowShare[crouchSlots]{};
// A headset's real crouch also scales every speed the stick asks (armsprint3, his note vrtesthall_2026-12-03_00-56-21:
// "when the player is crouched in real life, then the movement should be a little bit slower"; the cap alone, 0.75 of
// the run, never slowed the walk or the arm-swing sprint's base): per client, the stick's multiplier crouchSpeedMax left
// (1 standing .. vr_crouch_speed_scale fully crouched; 1 lying, the crawl's own, and for a flat screen's crouch key).
float crouchStick[crouchSlots]{}; // seat-shared: the server's, by client slot
// A flat-screen player (-flatscreenmode: .vr_flatscreen) stands with his eyes at Quake's viewheight, under the tallest
// crouched box's top, so his eyes cannot say how crouched he is (they slowed him standing: 260 of 320, crouched 240):
// his crouch key does (updateCrouch's flatscreenCrouch: Left Ctrl, or +flatcrouch, held), and his box kept crouched
// under a low ceiling after he lets go.
bool crouchFlat[crouchSlots]{};
bool crouchFlatHeld[crouchSlots]{};
bool crouchFlatProne[crouchSlots]{}; // seat-shared: the server's, by client slot
// Lying down (vr_prone; archive/ROUND24.md, "Lying down and crawling"): per client, whether he lies -- the lying box's
// own slot: his box is then proneHeight tall (crouchTopNum, so every box above follows), and crouchBox keeps the
// crouched box he gets up into -- and the crawl's slowing share (eased like the crouch's); cleared at each map's load.
bool  proneNow[crouchSlots]{};
float proneSlowShare[crouchSlots]{};
// Lying on the back (lieback, his note vrtesthall_2026-12-02_17-27-29: "If I'm laying down and I raise my head up a
// little bit and my torso up a little bit so that I can see my legs and my pouch, the system thinks I am crouching"):
// per client, when he lay down (sv.qcvm.time) and whether his head has looked up at the ceiling while lying (latched
// until he gets up or turns his face to the floor: proneBackUpdate); cleared at each map's load.
double proneSince[crouchSlots]{}; // seat-shared: the server's, by client slot
bool   proneBack[crouchSlots]{};  // seat-shared: the server's, by client slot
// Standing up under a low ceiling (vr_lowceil; archive/ROUND24.md, "Standing up under a low ceiling"): per client, whether a
// headset player's real head asks for more room over him than there is where he lies or crouches (his eyes within
// vr_lowceil_margin of the ceiling over his box, or past it): 0 no, 1 lying (lie back down), 2 crouched (crouch back
// down); and whether his eyes are past that ceiling seen from his box (the view darkened: vr_lowceil.cpp), the
// ceiling's height over his feet (0: none found) and his eyes' (the status). Held, he keeps his box (updateCrouch's own
// test) and stays where he is: the stick (crouchSpeedMax), the arms' crawl, the room-scale step and the teleport move
// him nowhere, and his hands touch nothing over his box (heldReachTop). Cleared at each map's load.
int   holdKind[crouchSlots]{};
bool  holdHidden[crouchSlots]{};
float holdCeiling[crouchSlots]{};
float holdEye[crouchSlots]{};
// localEyeCap: how far under his crouched box's top a flat-screen player's view stops rising -- the gap his eyes have
// fully crouched under the lowest box (28 of 36 at the defaults), and more than Quake's near plane (4), so the view
// never reaches into the ceiling over the box.
constexpr float flatEyeHeadroom   = 8.f;
constexpr float flatProneHeadroom = 4.f;

// The crouched heights, lowest first: vr_crouch_height (24 to hull 1's height less 4), then every vr_crouch_step (0:
// that one alone). Returns how many (at least 1, at most maxCrouchLevels).
int crouchLevels(const qmodel_t* world, float* out)
{
    const float most   = hull1Height(world) - 4.f;
    const float lowest = za::clamp(vr_crouch_height.value, 24.f, most);
    const float step   = vr_crouch_step.value >= 4.f ? vr_crouch_step.value : 0.f;
    int         n      = 0;
    out[n++]           = lowest;
    while (step > 0.f && n < maxCrouchLevels && out[n - 1] + step <= most)
    {
        out[n] = out[n - 1] + step;
        ++n;
    }
    return n;
}

// The box's height for eyes this high over the feet: the lowest crouched height over them; 0 (standing) over all.
float crouchLevelFor(const qmodel_t* world, float eye)
{
    float     levels[maxCrouchLevels];
    const int n = crouchLevels(world, levels);
    for (int i = 0; i < n; ++i)
    {
        if (eye < levels[i])
        {
            return levels[i];
        }
    }
    return 0.f;
}

bool proneOn()
{
    return vr_prone.value != 0.f;
}

// The lying-down box's height (its own slot: proneNow, not a crouched height): vr_prone_height, 16, from
// lowestBoxHeight (12: the lowest the trees' clip recovery is grown for, recoverClips) up to the lowest crouched height
// less 4. (Until 2026-11-08 the crouch's slot held it, 24 at least: no gap under 24 let a lying player through.)
float proneHeight(const qmodel_t* world)
{
    float levels[maxCrouchLevels];
    crouchLevels(world, levels);
    return za::clamp(vr_prone_height.value, lowestBoxHeight, za::max(lowestBoxHeight, levels[0] - 4.f));
}

// The eyes' height over the feet under which he lies down: vr_prone_eye, 8 up to the tallest crouched box's top less 4
// (48 at the defaults: on all fours, nearly kneeling; never at a standing player's eyes). Not the lying box's top:
// lower than the eyes of a body propped on its elbows, it would ask him to lie flatter than that. (Until 2026-11-08 the
// lowest crouched box's top less 2, 34: his 22 was still too low, his note vrtesthall_2026-11-08_16-58-24. Over the
// lowest crouched box's top, getting up still needs that box to fit; his eyes then over it, the crouch rises on from
// there as from any crouched box.)
float proneEyeLimit(const qmodel_t* world)
{
    // (the tallest crouched box's top whatever vr_crouch_step: crouchLevels' most)
    return za::clamp(vr_prone_eye.value, 8.f, za::max(8.f, hull1Height(world) - 8.f));
}

// The eyes' height over the feet he asks to get up at: vr_prone_rise_margin (2 at least: crouchStandMargin) over the
// lying box's top or the lying limit, the higher: a hysteresis, wider for a high limit his head bobs round.
float proneRiseEye(const qmodel_t* world)
{
    return za::max(proneHeight(world), proneEyeLimit(world)) +
           za::clamp(vr_prone_rise_margin.value, crouchStandMargin, 16.f);
}

// lieback: lying on the back (a headset player's face up at the ceiling, his head looking up past vr_prone_back_pitch
// while lying), his eyes rise to vr_prone_back_rise_eye before he gets up, once he has lain vr_prone_back_settle
// seconds: raising his head and shoulders off the floor to see his legs, his holsters and his pouch is still lying.
// Never under the usual rise, never over the tallest crouched box's top less 4; standing up or sitting up straight
// passes it. Lying on the belly (never looked up that far) or rolled over onto it (his face down past
// vr_prone_back_clear_pitch: the latch let go): the usual rise (proneRiseEye).
float proneBackRiseEye(const qmodel_t* world, int num)
{
    const float usual = proneRiseEye(world);
    if (sv.qcvm.time - proneSince[num] < static_cast<double>(za::clamp(vr_prone_back_settle.value, 0.f, 5.f)))
    {
        return usual;
    }
    return za::max(usual, za::min(vr_prone_back_rise_eye.value, hull1Height(world) - 4.f));
}

// The back's latch, each move while lying (the head's pitch as his client sent it: .v_viewangle, down +).
void proneBackUpdate(edict_t* ent, int num, bool flatscreen)
{
    if (flatscreen || vr_prone_back_rise_eye.value <= 0.f)
    {
        proneBack[num] = false; // (flat-screen: his prone key decides; 0: off)
        return;
    }
    const float pitch = progs::fieldVec(ent, progs::fields().v_viewangle).x;
    if (pitch <= -za::clamp(vr_prone_back_pitch.value, 10.f, 89.f))
    {
        proneBack[num] = true;
    }
    else if (pitch >= za::clamp(vr_prone_back_clear_pitch.value, 10.f, 89.f))
    {
        proneBack[num] = false;
    }
}

// The client's box's height: lying down's (its own slot), else the crouched one's (0: standing).
float crouchTopNum(int num)
{
    if (num < 1 || num >= crouchSlots)
    {
        return 0.f;
    }
    return proneNow[num] && sv.worldmodel ? proneHeight(sv.worldmodel) : crouchBox[num];
}

// A disconnected seat has no stance. Never borrow another player's box.
[[nodiscard]] int localNum(int seatIndex)
{
    const int slot = seat::serverSlot(seatIndex);
    return slot >= 0 && slot + 1 < crouchSlots && svs.clients[slot].active ? slot + 1 : 0;
}

// The client's crouched box's height (0: standing).
float crouchTop(const edict_t* ent)
{
    return crouchTopNum(clientNum(ent));
}

// A crouched box's half extent against the map (the walls' width; Quake's 32 with vr_hull_width 0).
glm::vec3 crouchExt(float height)
{
    const float half = (vr_hull_width.value > 0.f ? widthSetting() : 32.f) * 0.5f;
    return glm::vec3{half, half, height * 0.5f};
}

// Whether a client's box of this height (0: standing) fits where he is (the map, bodies).
bool boxFitsAt(edict_t* ent, int num, float height)
{
    const float was      = crouchBox[num];
    const bool  wasProne = proneNow[num];
    crouchBox[num]       = height;
    proneNow[num]        = false; // (the crouch's slot asked: not the lying box)
    vec3_t        at{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const trace_t tr = SV_Move(at, ent->v.mins, ent->v.maxs, at, MOVE_NORMAL, ent);
    crouchBox[num]   = was;
    proneNow[num]    = wasProne;
    return !tr.startsolid && !tr.allsolid;
}

// vr_crouch_status: the first player's eye height over his feet, his box's height (0: standing) and whether he could
// stand.
void crouchStatus_f()
{
    if (!sv.active || svs.maxclients < 1 || !sv.worldmodel)
    {
        Con_Printf("vr_crouch_status: no game\n");
        return;
    }
    progs::ServerVm vm; // a console command: no VM is current
    edict_t*        ent = progs::placementPlayer(Cmd_LocalSeat());
    if (!ent)
        return;
    const int       headOfs = progs::fields().headpos;
    const glm::vec3 head    = headOfs >= 0 ? progs::fieldVec(ent, headOfs) : glm::vec3{0.f};
    const float     eye     = head == glm::vec3{0.f} ? 0.f : head.z - (ent->v.origin[2] + ent->v.mins[2]);
    const float     top     = crouchTopNum(1);
    Con_Printf("crouch: box %.0f eye %.1f lowest %.0f standfits %d origin %.1f %.1f %.1f\n",
               static_cast<double>(top),
               static_cast<double>(eye),
               static_cast<double>(crouchLevelFor(sv.worldmodel, 0.f)),
               top > 0.f ? (boxFitsAt(ent, 1, 0.f) ? 1 : 0) : 1,
               static_cast<double>(ent->v.origin[0]),
               static_cast<double>(ent->v.origin[1]),
               static_cast<double>(ent->v.origin[2]));
}

// vr_prone_status: the first player lying down or not (vr_prone), his box's height (0: standing), his eyes over his
// feet against the limit he lies down under, his speed along the floor and up, whether he is on the ground, and whether
// the lowest crouched box would fit where he is (he could get up).
void proneStatus_f()
{
    if (!sv.active || svs.maxclients < 1 || !sv.worldmodel)
    {
        Con_Printf("vr_prone_status: no game\n");
        return;
    }
    progs::ServerVm vm; // a console command: no VM is current
    edict_t*        ent = progs::placementPlayer(Cmd_LocalSeat());
    if (!ent)
        return;
    const glm::vec3 head = progs::fields().headpos >= 0 ? progs::fieldVec(ent, progs::fields().headpos) : glm::vec3{0.f};
    const float eye = head == glm::vec3{0.f} ? 0.f : head.z - (ent->v.origin[2] + ent->v.mins[2]);
    float       levels[maxCrouchLevels];
    crouchLevels(sv.worldmodel, levels);
    const float speed = za::sqrt(ent->v.velocity[0] * ent->v.velocity[0] + ent->v.velocity[1] * ent->v.velocity[1]);
    // (stuck: his box as it is now starts in solid where he is -- never, whatever he does)
    vec3_t        at{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const trace_t now = SV_Move(at, ent->v.mins, ent->v.maxs, at, MOVE_NORMAL, ent);
    Con_Printf(
        "prone: on %d lying %d box %.0f eye %.1f limit %.1f height %.0f speed %.1f velz %.1f ground %d "
        "crouchfits %d z %.2f x %.1f\nprone: y %.1f stuck %d water %d\n",
        proneOn() ? 1 : 0,
        proneNow[1] ? 1 : 0,
        static_cast<double>(crouchTopNum(1)),
        static_cast<double>(eye),
        static_cast<double>(proneEyeLimit(sv.worldmodel)),
        static_cast<double>(proneHeight(sv.worldmodel)),
        static_cast<double>(speed),
        static_cast<double>(ent->v.velocity[2]),
        (static_cast<int>(ent->v.flags) & FL_ONGROUND) ? 1 : 0,
        boxFitsAt(ent, 1, levels[0]) ? 1 : 0,
        static_cast<double>(ent->v.origin[2]),
        static_cast<double>(ent->v.origin[0]),
        static_cast<double>(ent->v.origin[1]),
        (now.startsolid || now.allsolid) ? 1 : 0,
        static_cast<int>(ent->v.waterlevel));
    // (lieback: on the back, the time lain and the eyes' height he gets up at)
    Con_Printf("proneback: back %d lain %.2f rise %.1f pitch %.1f\n",
               proneBack[1] ? 1 : 0,
               proneNow[1] ? sv.qcvm.time - proneSince[1] : 0.0,
               static_cast<double>(proneBack[1] ? proneBackRiseEye(sv.worldmodel, 1) : proneRiseEye(sv.worldmodel)),
               static_cast<double>(progs::fieldVec(ent, progs::fields().v_viewangle).x));
}

// The player's width against entities' boxes: 0 Quake's (off).
} // namespace
namespace detail
{
float entWidthSetting()
{
    const float v = vr_hull_ent_width.value;
    if (v < 0.f)
    {
        return vr_hull_width.value > 0.f ? widthSetting() : 0.f;
    }
    return v > 0.f ? za::clamp(v, minWidth, maxWidth) : 0.f;
}
} // namespace detail
namespace
{

// The player's width that shots, missiles and splash traces hit (vr_hull_hit_width): 0 Quake's (off).
} // namespace
namespace detail
{
float hitWidthSetting()
{
    const float v = vr_hull_hit_width.value;
    return v > 0.f && v < maxWidth ? za::clamp(v, minWidth, maxWidth) : 0.f;
}
} // namespace detail
namespace
{

// A box narrowed to the width about its centre, its height kept.
void narrowBox(const float* mins, const float* maxs, float width, float* boxMins, float* boxMaxs)
{
    for (int i = 0; i < 2; ++i)
    {
        const float c = (mins[i] + maxs[i]) * 0.5f;
        boxMins[i]    = c - width * 0.5f;
        boxMaxs[i]    = c + width * 0.5f;
    }
    boxMins[2] = mins[2];
    boxMaxs[2] = maxs[2];
}

// ---------------------------------------------------------------------------------------------------------------
// Monsters' widths (vr_mhull; HULLS.md, "Monsters"): Quake moves a monster against the map with hull 1 (32 wide) or
// hull 2 (64), whatever its own box (Quake VR's QC gives most of them narrower boxes: a grunt's is 24, an ogre's 40).
// With vr_mhull a class's monsters move against the map with a compiled hull of its width instead (by default their
// own box's; Quake's hull height kept: 56 for hull 1's, 88 for hull 2's). A width narrower than their box also meets
// other bodies (vr_mhull_ents) and tests ledges with its corners (vr_mhull_ledges).

constexpr float minMonsterWidth = 16.f;

// Each edict's class (an index in monsterClasses, -1 none), for the classname it had when looked up.
struct ClassCache
{
    za::Vector<int>         names;
    za::Vector<signed char> classes;
    auto                    members()
    {
        return qvr::mem::list(names, classes);
    }
};
mem::Cache<ClassCache> classCache{"hull monster classes", mem::MapChange};

} // namespace
namespace detail
{
int monsterClassOf(const edict_t* ent)
{
    const int num = clientNum(ent);
    if (num <= 0)
    {
        return -1;
    }
    ClassCache& c = classCache;
    const auto  i = static_cast<za::SizeT>(num);
    if (c.names.size() <= i)
    {
        c.names.resize(i + 1, -1);
        c.classes.resize(i + 1, -1);
    }
    const int name = static_cast<int>(ent->v.classname);
    if (c.names[i] != name)
    {
        c.names[i]    = name;
        c.classes[i]  = -1;
        const char* s = name ? PR_GetString(name) : "";
        for (int k = 0; k < monsterClassCount; ++k)
        {
            if (!ZA_STRCMP(s, monsterClasses[k].classname))
            {
                c.classes[i] = static_cast<signed char>(k);
                break;
            }
        }
    }
    return c.classes[i];
}
} // namespace detail
namespace
{

float hull2Height(const qmodel_t* world)
{
    const float h = world ? world->hulls[2].clip_maxs[2] - world->hulls[2].clip_mins[2] : 0.f;
    return h > 0.f ? h : 88.f;
}

// Quake's hull for a box of this width (SV_HullForEntity: hull 1 up to 32, else hull 2): its width and height.
} // namespace
namespace detail
{
void quakeHull(float size, float& width, float& height)
{
    const bool    one = size <= 32.f;
    const hull_t& h   = sv.worldmodel->hulls[one ? 1 : 2];
    width             = h.clip_maxs[0] - h.clip_mins[0];
    width             = width > 0.f ? width : (one ? 32.f : 64.f);
    height            = one ? hull1Height(sv.worldmodel) : hull2Height(sv.worldmodel);
}
} // namespace detail
namespace
{

// A class's width for its monsters' box (size) and Quake's hull for it: 0 when they keep Quake's hull.
} // namespace
namespace detail
{
float classWidth(int klass, float size, float quake)
{
    const float v = monsterClasses[klass].width->value;
    const float w = v < 0.f ? size : v; // -1: its own box's
    if (w <= 0.f)
    {
        return 0.f;
    }
    const float c = za::max(w, minMonsterWidth);
    return c < quake ? c : 0.f;
}
} // namespace detail
namespace
{

// A live monster of a known class moving with its narrower width (vr_mhull): its width, and the height its world
// clipping keeps (Quake's hull's).
// (loading: also while the server spawns the map, for the trees compiled ahead: see spawned)
bool monsterWidth(const edict_t* ent, float& width, float& height, bool loading = false)
{
    if (vr_mhull.value == 0.f || !ent || !(sv.active || loading) || !sv.worldmodel ||
        static_cast<int>(ent->v.solid) != SOLID_SLIDEBOX)
    {
        return false;
    }
    const float size = ent->v.size[0];
    if (size <= 3.f || ent->v.size[1] != size)
    {
        return false;
    }
    const int klass = monsterClassOf(ent);
    if (klass < 0)
    {
        return false;
    }
    float quake = 0.f;
    quakeHull(size, quake, height);
    width = classWidth(klass, size, quake);
    return width > 0.f;
}

// ... and narrower than its own box (a width set below it): what bodies and the ledge test meet.
bool monsterNarrower(const edict_t* ent, float& width)
{
    float height = 0.f;
    return monsterWidth(ent, width, height) && width < ent->v.size[0];
}

// The box is the entity's own (not a box QC traces with).
bool ownBox(const edict_t* ent, const float* mins, const float* maxs)
{
    for (int i = 0; i < 3; ++i)
    {
        if (mins[i] != ent->v.mins[i] || maxs[i] != ent->v.maxs[i])
        {
            return false;
        }
    }
    return true;
}

// The model at a model index as one of b's: the world's submodels, or an external .bsp model's brushes built now (the
// first time it is met). -1: not a brush model.
int subOf(Brushes& b, int index)
{
    if (index < 0 || index >= static_cast<int>(b.modelSub.size()))
    {
        return -1;
    }
    int& known = b.modelSub[static_cast<za::SizeT>(index)];
    if (known != -2)
    {
        return known;
    }
    known       = -1;
    qmodel_t* m = sv.models[index];
    if (!m || m->type != mod_brush || !m->hulls[0].clipnodes || m->numnodes <= 0 || brushes::isRuntime(m))
    {
        return known; // (a runtime brush's: clipBSP meets its planes directly)
    }
    const hull_t& h0 = m->hulls[0];
    for (za::SizeT i = 0; i < b.subs.size(); ++i)
    {
        if (b.subs[i].clipnodes == h0.clipnodes && b.subs[i].head == h0.firstclipnode)
        {
            return known = static_cast<int>(i);
        }
    }
    if (h0.clipnodes == b.clipnodes)
    {
        return known; // the world's, but none of its submodels (not expected)
    }
    joinBackground(); // (the trees compiled in play read b: its layout changes here)
    const bool audit  = vr_hull_audit.value != 0.f;
    const auto before = audit ? alloccount::statsThisThread() : alloccount::Stats{};
    const auto base   = static_cast<za::U32>(b.leafBrush.size());
    b.leafBrush.resize(b.leafBrush.size() + static_cast<za::SizeT>(m->numnodes) * 2, -1);
    addSubModel(b, h0, m->numnodes, base, h0.firstclipnode, m->mins, m->maxs);
    if (audit)
    {
        const auto after = alloccount::statsThisThread();
        Con_Printf("hull_audit: brushes frame=%d target=%s sub=%zu new=%llu bytes=%llu\n",
                   host_framecount,
                   m->name,
                   b.subs.size() - 1,
                   static_cast<unsigned long long>(after.calls[static_cast<int>(alloccount::Kind::New)] -
                                                   before.calls[static_cast<int>(alloccount::Kind::New)]),
                   static_cast<unsigned long long>(after.requestedBytes - before.requestedBytes));
    }
    Con_DPrintf("hull: %s: %u brushes\n", m->name, b.subs.back().numBrushes);
    return known = static_cast<int>(b.subs.size()) - 1;
}

// Method A's hull of a model (sub) for the box of half size ext: compiled now if not yet (the world's with the map or
// the setting; a new width compiles all again).
// The tree for a box size: the player's (the player's size, or what it holds already), else a monster's (vr_mhull).
Tree& slotFor(const mclipnode_t* clipnodes, const glm::vec3& ext)
{
    Tree& p = tree;
    if (p.forClipnodes == clipnodes && p.ext == ext)
    {
        return p;
    }
    const float half = widthSetting() * 0.5f;
    if (vr_hull_width.value > 0.f && sv.worldmodel && ext == glm::vec3{half, half, hull1Height(sv.worldmodel) * 0.5f})
    {
        tree.release();
        p.forClipnodes = clipnodes;
        p.ext          = ext;
        return p;
    }
    za::Vector<Tree>& v = monsterTrees.trees;
    for (Tree& t : v)
    {
        if (t.forClipnodes == clipnodes && t.ext == ext)
        {
            return t;
        }
    }
    if (v.size() >= maxMonsterTrees)
    {
        joinBackground(); // (a tree compiled in play is one of them)
        ++hullAudit.clears;
        if (vr_hull_audit.value != 0.f)
        {
            Con_Printf("hull_audit: clear frame=%d slots=%zu bytes=%zu\n", host_framecount, v.size(), monsterTrees.bytes());
        }
        v.clear();
    }
    ++hullAudit.slots;
    v.emplaceBack();
    v.back().forClipnodes = clipnodes;
    v.back().ext          = ext;
    return v.back();
}

// The tree already made (or being made) for this box, if any (no slot taken).
} // namespace
namespace detail
{
Tree* findSlot(const mclipnode_t* clipnodes, const glm::vec3& ext)
{
    if (tree.forClipnodes == clipnodes && tree.ext == ext)
    {
        return &static_cast<Tree&>(tree);
    }
    for (Tree& t : monsterTrees.trees)
    {
        if (t.forClipnodes == clipnodes && t.ext == ext)
        {
            return &t;
        }
    }
    return nullptr;
}
} // namespace detail
namespace
{

// The trees for these boxes whose world model (sub 0) is not compiled yet: their slots taken (their order kept, each
// once; the player's size is the player's tree); none being compiled already (pending).
bool treeRunning(const Tree* t); // ("Trees compiled in play")

za::Vector<Tree*> claimTrees(const mclipnode_t* clipnodes, const za::Vector<glm::vec3>& exts)
{
    for (const glm::vec3& ext : exts)
    {
        if (!pending.trees.empty() && !findSlot(clipnodes, ext) && monsterTrees.trees.size() >= maxMonsterTrees)
        {
            continue; // (a new slot would let go of the trees being made: this one is made when first used)
        }
        (void)slotFor(clipnodes, ext);
    }
    za::Vector<Tree*> out; // (found after every slot is taken: a new one may move the others)
    for (const glm::vec3& ext : exts)
    {
        Tree* t = findSlot(clipnodes, ext);
        if (t && za::find(pending.trees.begin(), pending.trees.end(), t) == pending.trees.end() && !treeRunning(t) &&
            (t->heads.empty() || t->heads[0] < 0) && za::find(out.begin(), out.end(), t) == out.end())
        {
            out.pushBack(t);
        }
    }
    return out;
}

// The world model's tree in t (after the map's brushes are built); the pieces cut back.
int compileWorldTree(Tree& t, const Brushes& b)
{
    if (t.heads.size() < b.subs.size())
    {
        t.heads.resize(b.subs.size(), -1);
    }
    return t.heads[0] < 0 ? buildTree(t, b, 0, nullptr, false) : 0;
}

void reportTree(const Tree& t, int rebounded)
{
    if (rebounded)
    {
        Con_DPrintf("hull: %d pieces cut back to their brushes' bounds (%gx%g, model 0)\n",
                    rebounded,
                    t.ext.x * 2.f,
                    t.ext.z * 2.f);
    }
    Con_DPrintf("hull: %s compiled for %gx%g: %d nodes, %d planes in %.1f ms (%d pieces done again)\n",
                sv.worldmodel ? sv.worldmodel->name : "?",
                t.ext.x * 2.f,
                t.ext.z * 2.f,
                static_cast<int>(t.nodes.size()),
                static_cast<int>(t.planes.size()),
                t.ms,
                t.redone);
    Con_DPrintf("hull:   brushes grown %.0f ms, units built %.0f ms, merged %.0f ms; %d units, the slowest %.0f ms (%d pieces); %d nodes folded\n",
                t.growMs,
                t.unitsMs,
                t.mergeMs,
                static_cast<int>(t.units),
                t.slowestMs,
                static_cast<int>(t.slowestPieces),
                t.folded);
}

// ---------------------------------------------------------------------------------------------------------------
// The world's compiled trees kept on disk (vr_hull_cache): `<gamedir>/cache/hulls/<build>/<world>_<box>.hul`, <world>
// the world's content (keyOf: hull 0's and hull 1's nodes, the planes, the models' heads), <box> the tree's box,
// <build> the compile's version (treeVersion: bumped when the compile changes). A tree is the same bytes whenever the
// same brushes are compiled for the same box (the build on the pool is the build on one thread's, node for node), so a
// file is that build's result: a cold start of a big map reads it instead of compiling it (vrstart: four trees
// of 1.2-1.4 million nodes, 9 s of 32 threads). Only trees that took diskMinMs or more are written (a small map's build
// is about as quick as its file). A file is read and checked (magic, version, sizes, the world and the box, every
// node's numbers, a sum of its bytes) on the tree's own job; anything amiss is compiled again and written over. Written
// beside its place and renamed (another copy of the game never reads half a file). The first use in a session under a
// game directory removes the other builds' folders and the oldest files past its budget (vr_diskcache.cpp: 1 GB).
// vr_hull_cache 2: read, then compiled anyway and compared (vr_hull_stats counts them).

constexpr char    diskMagic[4] = {'Q', 'V', 'R', 'H'};
constexpr za::U32 diskVersion  = 1;
constexpr double diskMinMs = 25.0; // (was 250, the PC's: e1m1's small trees took 600 ms on a Quest 3 at every load; loadprof)
bool writeEveryTree = false; // seat-shared: the shipped cache's writer (one game folder); setWriteEveryTree: every tree
                             // written however quick (set before the jobs are posted)

// The trees' compile version: BUMP IT whenever a change to the compile (growing, the units, speculate, merging, the
// rebounding, their constants) could change the tree compiled for the same brushes and box. The disk folder is this,
// the file layout's version and the brushes' buildVersion (also in keyOf), no longer the build's compile time
// (2026-10-16, VRTRACE_20261016 D): a new build reads the trees the last one wrote unless the compile changed.
// vr_hull_cache 2 compiles anyway and compares (a forgotten bump shows as "differed" in vr_hull_stats).
constexpr za::U32 treeVersion = 2; // (2: hullspeed, 2026-11-26: nodes with both sides the same leaf folded)

za::String makeDiskBuild()
{
    const za::U32 parts[] = {treeVersion,
                             diskVersion,
                             static_cast<za::U32>(buildVersion),
                             static_cast<za::U32>(sizeof(mclipnode_t)),
                             static_cast<za::U32>(sizeof(mplane_t))};
    static_assert(sizeof(za::U32) == sizeof(unsigned));
    return diskcache::buildOf(parts, sizeof(parts) / sizeof(parts[0]));
}
const za::String diskBuild = makeDiskBuild(); // (made before main, only read)

struct DiskHeader
{
    char    magic[4];
    za::U32 version;
    za::U64 world;
    float   ext[3];
    za::U32 nodes, planes;
    za::I32 root, solid, empty, rebounded;
    za::U64 sum; // of the nodes' and planes' bytes (diskSum)
};

constexpr za::U64 diskSeed = 14695981039346656037ull;

// A sum of the bytes (eight at a time; the rest one by one).
za::U64 diskSum(const void* data, za::SizeT size, za::U64 h)
{
    const unsigned char* c = static_cast<const unsigned char*>(data);
    za::SizeT            i = 0;
    for (; i + 8 <= size; i += 8)
    {
        za::U64 w;
        ZA_MEMCPY(&w, c + i, 8);
        h = (h ^ w) * 0x9E3779B97F4A7C15ull;
        h ^= h >> 29;
    }
    for (; i < size; ++i)
    {
        h = (h ^ c[i]) * 1099511628211ull;
    }
    return h;
}

za::U64 diskSumOf(const za::Vector<mclipnode_t>& nodes, const za::Vector<mplane_t>& planes)
{
    return diskSum(planes.data(),
                   planes.size() * sizeof(mplane_t),
                   diskSum(nodes.data(), nodes.size() * sizeof(mclipnode_t), diskSeed));
}

// What a tree's job does with the disk (made on the main thread when it is posted: the game directory, the setting).
struct DiskJob
{
    int        mode = 0; // vr_hull_cache: 0 off, 1 read and write, 2 read, then compiled anyway and compared
    za::String path;     // its file
    za::String shipped;  // the shipped cache's file of the same name (read where `path` has none or one amiss), or ""
    za::U64    world = 0;
};

// The tree's job's disk (the main thread): off with the setting. key: the world's (keyOf), if known.
DiskJob diskJob(const Tree& t, qmodel_t* world, za::U64 key = 0)
{
    DiskJob d;
    d.mode = static_cast<int>(za::clamp(vr_hull_cache.value, 0.f, 2.f));
    if (d.mode == 0 || !world || !com_gamedir[0])
    {
        d.mode = 0;
        return d;
    }
    d.world = key ? key : keyOf(world);
    char name[96];
    snprintf(name,
             sizeof(name),
             "/%016llx_%g_%g_%g.hul",
             static_cast<unsigned long long>(d.world),
             static_cast<double>(t.ext.x),
             static_cast<double>(t.ext.y),
             static_cast<double>(t.ext.z));
    // (the folder made, the other builds' and the oldest files past the budget removed: once a session, vr_diskcache.cpp)
    d.path    = diskcache::prepare(diskcache::Product::Hulls, diskBuild.cStr()) + name;
    d.shipped = diskcache::shippedFileOf(diskcache::Product::Hulls, diskBuild.cStr(), name);
    return d;
}

// The world's tree read from `path` into t (a fresh tree, its heads sized) and checked: 1 read, 0 no file, 2 one amiss
// (t untouched).
int diskReadAt(Tree& t, const DiskJob& d, const za::String& path, int& rebounded, double t0)
{
    FILE* in = Sys_fopen(path.cStr(), "rb");
    if (!in)
    {
        return 0;
    }
    Sys_fseek(in, 0, SEEK_END);
    const qfileofs_t size = Sys_ftell(in);
    Sys_fseek(in, 0, SEEK_SET);
    DiskHeader h{};
    bool ok = size >= static_cast<qfileofs_t>(sizeof(h)) && fread(&h, 1, sizeof(h), in) == sizeof(h) &&
              ZA_MEMCMP(h.magic, diskMagic, 4) == 0 && h.version == diskVersion && h.world == d.world &&
              h.ext[0] == t.ext.x && h.ext[1] == t.ext.y && h.ext[2] == t.ext.z && h.nodes > 0 && h.root >= 0 &&
              static_cast<za::U32>(h.root) < h.nodes &&
              size == static_cast<qfileofs_t>(
                          sizeof(h) + za::SizeT{h.nodes} * sizeof(mclipnode_t) + za::SizeT{h.planes} * sizeof(mplane_t));
    za::Vector<mclipnode_t> nodes;
    za::Vector<mplane_t>    planes;
    if (ok)
    {
        // (room for the brush models' trees that follow in the same arrays, prepareBrushModels: exact sizes would grow
        // by half at their first node, 10 MB more a tree on vrstart)
        nodes.reserve(za::SizeT{h.nodes} + h.nodes / 16 + 1024);
        planes.reserve(za::SizeT{h.planes} + h.planes / 16 + 1024);
        nodes.resize(h.nodes);
        planes.resize(h.planes);
        ok = fread(nodes.data(), sizeof(mclipnode_t), nodes.size(), in) == nodes.size() &&
             fread(planes.data(), sizeof(mplane_t), planes.size(), in) == planes.size();
    }
    fclose(in);
    ok = ok && diskSumOf(nodes, planes) == h.sum;
    for (za::SizeT i = 0; ok && i < nodes.size(); ++i)
    {
        const mclipnode_t& n = nodes[i];
        ok                   = n.planenum >= 0 && static_cast<za::U32>(n.planenum) < h.planes;
        for (const int c : n.children)
        {
            ok = ok && (c >= 0 ? static_cast<za::U32>(c) < h.nodes : c >= CONTENTS_SKY);
        }
    }
    if (!ok)
    {
        diskCounts.rejected.fetchAddSeqCst(1);
        diskcache::noteRejected(diskcache::Product::Hulls);
        return 2;
    }
    diskcache::noteHit(diskcache::Product::Hulls, static_cast<za::SizeT>(size), Sys_DoubleTime() - t0);
    t.nodes  = ZA_MOVE(nodes);
    t.planes = ZA_MOVE(planes);
    t.index.clear(); // (made again by the next build that needs it: TreeBuilder)
    t.indexed     = 0;
    t.heads[0]    = h.root;
    t.solidLeaves = h.solid;
    t.emptyLeaves = h.empty;
    rebounded     = h.rebounded;
    checkpoint(t); // (as buildTree does for the world)
    return 1;
}

// The world's tree read into t from the player's cache, else the shipped cache's file; false: neither (t untouched).
bool diskRead(Tree& t, const DiskJob& d, int& rebounded)
{
    const double t0  = Sys_DoubleTime();
    const int    own = diskReadAt(t, d, d.path, rebounded, t0);
    if (own == 1)
    {
        return true;
    }
    if (!d.shipped.empty() && diskReadAt(t, d, d.shipped, rebounded, t0) == 1)
    {
        diskcache::noteShippedHit(diskcache::Product::Hulls);
        return true;
    }
    if (d.shipped.empty())
    {
        diskcache::noteShippedMiss(diskcache::Product::Hulls, diskBuild.cStr());
    }
    diskcache::noteMiss(diskcache::Product::Hulls, own == 2 ? "(the world's tree, rejected)" : "(the world's tree)");
    return false;
}

// The world's tree just compiled into t written (all its nodes and planes: the world's, nothing else built yet).
void diskWrite(const Tree& t, const DiskJob& d, int rebounded)
{
    DiskHeader h{};
    ZA_MEMCPY(h.magic, diskMagic, 4);
    h.version                     = diskVersion;
    h.world                       = d.world;
    h.ext[0]                      = t.ext.x;
    h.ext[1]                      = t.ext.y;
    h.ext[2]                      = t.ext.z;
    h.nodes                       = static_cast<za::U32>(t.nodes.size());
    h.planes                      = static_cast<za::U32>(t.planes.size());
    h.root                        = t.heads[0];
    h.solid                       = t.solidLeaves;
    h.empty                       = t.emptyLeaves;
    h.rebounded                   = rebounded;
    h.sum                         = diskSumOf(t.nodes, t.planes);
    const diskcache::Part parts[] = {{&h, sizeof(h)},
                                     {t.nodes.data(), t.nodes.size() * sizeof(mclipnode_t)},
                                     {t.planes.data(), t.planes.size() * sizeof(mplane_t)}};
    if (diskcache::writeAtomic(d.path, parts, 3))
    {
        diskCounts.written.fetchAddSeqCst(1);
        diskcache::noteWrite(diskcache::Product::Hulls, parts[0].size + parts[1].size + parts[2].size);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// The map's brushes kept on disk too (loadprof, 2026-11-25): build() (the walk, the clip brushes, the holes) is the
// whole of a warm load's hull time once the trees come from their files: vrstart's 10.8 s on a Quest 3 (holes 7.0,
// clips 3.5; the PC 0.63 s), ad_sepulcher's 3.1 s. The same folder and setting as the trees (vr_hull_cache: 2 builds
// anyway and compares), the file named by the world's key (keyOf: its nodes, planes, entities, the holes' settings and
// buildVersion: everything build() reads), written for every map (brushesDiskMinMs). Its bytes are the
// Brushes' every field build() sets but the hull 0 pointers (the world's, put back) and the timings; a file amiss is
// built again and written over.

constexpr char    brushesMagic[4] = {'Q', 'V', 'H', 'B'};
constexpr za::U32 brushesVersion  = 1; // the file's layout (what build() makes: buildVersion, in the key)
constexpr double brushesDiskMinMs = 0.0; // (every map's: a small map's file is small, and the Quest takes 10x the PC's time)

struct BrushesHeader
{
    char    magic[4];
    za::U32 version;
    za::U64 world;
    za::U64 payload; // its bytes
    za::U64 sum;     // theirs (diskSum)
};

struct BrushesWriter
{
    za::Vector<char> out;
    void             raw(const void* p, za::SizeT bytes)
    {
        const za::SizeT at = out.size();
        out.resize(at + bytes);
        if (bytes)
        {
            ZA_MEMCPY(out.data() + at, p, bytes);
        }
    }
    void u64(za::U64 v)
    {
        raw(&v, sizeof(v));
    }
    template <typename T>
    void vec(const za::Vector<T>& v)
    {
        u64(v.size());
        raw(v.data(), v.size() * sizeof(T));
    }
};

struct BrushesReader
{
    const char* p{};
    const char* end{};
    bool        ok = true;
    void        raw(void* to, za::SizeT bytes)
    {
        if (!ok || static_cast<za::SizeT>(end - p) < bytes)
        {
            ok = false;
            return;
        }
        if (bytes)
        {
            ZA_MEMCPY(to, p, bytes);
        }
        p += bytes;
    }
    za::U64 u64()
    {
        za::U64 v = 0;
        raw(&v, sizeof(v));
        return v;
    }
    template <typename T>
    void vec(za::Vector<T>& v)
    {
        const za::U64 n = u64();
        if (!ok || n > static_cast<za::U64>(end - p) / sizeof(T))
        {
            ok = false;
            return;
        }
        v.resize(static_cast<za::SizeT>(n));
        raw(v.data(), v.size() * sizeof(T));
    }
};

// A brush as stored (Brush has padding after its flag).
struct BrushRecord
{
    za::U32 first, count;
    float   mins[3], maxs[3];
    za::U32 clip;
};
static_assert(sizeof(BrushRecord) == 36 && sizeof(Plane) == 24 && sizeof(glm::vec3) == 12);

// A submodel as stored (its hull 0 pointer: the world's).
struct SubRecord
{
    za::I32 head;
    za::U32 base, firstBrush, numBrushes, firstHole, numHoles, crossHoles, standHoles;
};

// b's bytes as stored (the payload: read back by brushesFrom; equal bytes are equal brushes).
za::Vector<char> brushesBytes(const Brushes& b)
{
    BrushesWriter w;
    w.vec(b.planes);
    za::Vector<BrushRecord> brushes(b.brushes.size());
    for (za::SizeT i = 0; i < b.brushes.size(); ++i)
    {
        const Brush& s = b.brushes[i];
        brushes[i] = BrushRecord{s.first, s.count, {s.mins.x, s.mins.y, s.mins.z}, {s.maxs.x, s.maxs.y, s.maxs.z}, s.clip ? 1u : 0u};
    }
    w.vec(brushes);
    w.vec(b.leafBrush);
    za::Vector<SubRecord> subs(b.subs.size());
    for (za::SizeT i = 0; i < b.subs.size(); ++i)
    {
        const SubModel& s = b.subs[i];
        subs[i] = SubRecord{s.head, s.base, s.firstBrush, s.numBrushes, s.firstHole, s.numHoles, s.crossHoles, s.standHoles};
    }
    w.vec(subs);
    w.vec(b.modelSub);
    w.vec(b.clips);
    w.vec(b.leafClipStart);
    w.vec(b.leafClipList);
    w.vec(b.clipStamp);
    w.u64(b.stamp);
    w.vec(b.hull1Clip);
    w.vec(b.holeDropped);
    const za::I32 ints[] = {b.bevels, b.dropped, b.hull1Leaves, b.holePairs, b.numnodes, b.worldBevels, b.worldDropped};
    w.raw(ints, sizeof(ints));
    const za::U64 sizes[] = {b.worldSubs, b.worldPlanes, b.worldBrushes, b.worldLeafBrush};
    w.raw(sizes, sizeof(sizes));
    return ZA_MOVE(w.out);
}

// b from a payload (brushesBytes'), the world's hull 0 pointers put back; false: amiss (b then built again).
bool brushesFrom(Brushes& b, const char* data, za::SizeT size, const qmodel_t* world, za::U64 key)
{
    BrushesReader r{data, data + size};
    r.vec(b.planes);
    za::Vector<BrushRecord> brushes;
    r.vec(brushes);
    r.vec(b.leafBrush);
    za::Vector<SubRecord> subs;
    r.vec(subs);
    r.vec(b.modelSub);
    r.vec(b.clips);
    r.vec(b.leafClipStart);
    r.vec(b.leafClipList);
    r.vec(b.clipStamp);
    b.stamp = static_cast<za::SizeT>(r.u64());
    r.vec(b.hull1Clip);
    r.vec(b.holeDropped);
    za::I32 ints[7] = {};
    r.raw(ints, sizeof(ints));
    za::U64 sizes[4] = {};
    r.raw(sizes, sizeof(sizes));
    if (!r.ok || r.p != r.end || ints[4] != world->numnodes)
    {
        return false;
    }
    b.brushes.resize(brushes.size());
    for (za::SizeT i = 0; i < brushes.size(); ++i)
    {
        const BrushRecord& s = brushes[i];
        b.brushes[i]         = Brush{s.first,
                                     s.count,
                                     glm::vec3{s.mins[0], s.mins[1], s.mins[2]},
                                     glm::vec3{s.maxs[0], s.maxs[1], s.maxs[2]},
                                     s.clip != 0};
    }
    const mclipnode_t* clipnodes = world->hulls[0].clipnodes;
    b.subs.clear();
    for (const SubRecord& s : subs)
    {
        b.subs.pushBack(
            SubModel{clipnodes, s.head, s.base, s.firstBrush, s.numBrushes, s.firstHole, s.numHoles, s.crossHoles, s.standHoles});
    }
    b.clipnodes      = clipnodes;
    b.bevels         = ints[0];
    b.dropped        = ints[1];
    b.hull1Leaves    = ints[2];
    b.holePairs      = ints[3];
    b.numnodes       = ints[4];
    b.worldBevels    = ints[5];
    b.worldDropped   = ints[6];
    b.worldSubs      = static_cast<za::SizeT>(sizes[0]);
    b.worldPlanes    = static_cast<za::SizeT>(sizes[1]);
    b.worldBrushes   = static_cast<za::SizeT>(sizes[2]);
    b.worldLeafBrush = static_cast<za::SizeT>(sizes[3]);
    b.key            = key;
    b.clipMs         = 0.0;
    b.holeMs         = 0.0;
    return true;
}

// The brushes' file (the main thread, as diskJob): mode 0 none.
DiskJob brushesJob(qmodel_t* world, za::U64 key)
{
    DiskJob d;
    d.mode = static_cast<int>(za::clamp(vr_hull_cache.value, 0.f, 2.f));
    if (d.mode == 0 || !world || !com_gamedir[0])
    {
        d.mode = 0;
        return d;
    }
    d.world = key;
    char name[48];
    snprintf(name, sizeof(name), "/%016llx.hbr", static_cast<unsigned long long>(key));
    d.path    = diskcache::prepare(diskcache::Product::Hulls, diskBuild.cStr()) + name;
    d.shipped = diskcache::shippedFileOf(diskcache::Product::Hulls, diskBuild.cStr(), name);
    return d;
}

// The map's brushes read from `path` into b and checked: 1 read, 0 no file, 2 one amiss (b then built again).
int brushesReadAt(Brushes& b, const za::String& path, const qmodel_t* world, za::U64 key, za::SizeT& bytes)
{
    za::Vector<char> file;
    if (path.empty() || !qvr::files::readBytes(path.cStr(), file))
    {
        return 0;
    }
    BrushesHeader h{};
    bool          ok = file.size() >= sizeof(h);
    if (ok)
    {
        ZA_MEMCPY(&h, file.data(), sizeof(h));
        ok = ZA_MEMCMP(h.magic, brushesMagic, 4) == 0 && h.version == brushesVersion && h.world == key &&
             h.payload == file.size() - sizeof(h) &&
             diskSum(file.data() + sizeof(h), static_cast<za::SizeT>(h.payload), diskSeed) == h.sum;
    }
    Brushes got; // (b untouched by a file amiss)
    ok = ok && brushesFrom(got, file.data() + sizeof(h), static_cast<za::SizeT>(h.payload), world, key);
    if (!ok)
    {
        return 2;
    }
    b     = ZA_MOVE(got);
    bytes = file.size();
    return 1;
}

// The map's brushes into b from their file (the player's cache, else the shipped one), else built (and written when
// that took long enough); mode 2: built anyway and compared. On the pool (the load's brushes job).
void brushesFromDiskOrBuild(Brushes& b, qmodel_t* world, za::U64 key, const DiskJob& d)
{
    if (d.mode != 0)
    {
        const double t0      = Sys_DoubleTime();
        za::SizeT    bytes   = 0;
        const int    own     = brushesReadAt(b, d.path, world, key, bytes);
        const bool   shipped = own != 1 && brushesReadAt(b, d.shipped, world, key, bytes) == 1;
        if (own != 1 && d.shipped.empty())
        {
            diskcache::noteShippedMiss(diskcache::Product::Hulls, diskBuild.cStr());
        }
        if (own == 1 || shipped)
        {
            latchHoleSettings(); // (the holes' settings, as addHoles leaves them: the census reads them)
            b.ms = (Sys_DoubleTime() - t0) * 1000.0;
            diskcache::noteHit(diskcache::Product::Hulls, bytes, Sys_DoubleTime() - t0);
            if (shipped)
            {
                diskcache::noteShippedHit(diskcache::Product::Hulls);
            }
            if (d.mode == 2)
            {
                Brushes fresh;
                build(fresh, world, key);
                const za::Vector<char> made = brushesBytes(fresh), read = brushesBytes(b);
                const bool same = made.size() == read.size() && ZA_MEMCMP(made.data(), read.data(), made.size()) == 0;
                diskcache::noteChecked(diskcache::Product::Hulls, same, "(the map's brushes)");
            }
            return;
        }
        (own == 2 ? diskcache::noteRejected(diskcache::Product::Hulls)
                  : diskcache::noteMiss(diskcache::Product::Hulls, "(the map's brushes)"));
    }
    build(b, world, key);
    if (d.mode != 0 && b.ms + b.holeMs >= brushesDiskMinMs)
    {
        const za::Vector<char> payload = brushesBytes(b);
        BrushesHeader          h{};
        ZA_MEMCPY(h.magic, brushesMagic, 4);
        h.version                     = brushesVersion;
        h.world                       = key;
        h.payload                     = payload.size();
        h.sum                         = diskSum(payload.data(), payload.size(), diskSeed);
        const diskcache::Part parts[] = {{&h, sizeof(h)}, {payload.data(), payload.size()}};
        if (diskcache::writeAtomic(d.path, parts, 2))
        {
            diskcache::noteWrite(diskcache::Product::Hulls, sizeof(h) + payload.size());
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// The world's trees compiled at once within a memory budget (vr_hull_build_mb). A compile holds its pieces while it
// runs, about buildBytesPerBrush a brush of the world's at its peak (vrstart: 33k a tree, 300-400 MB; its seven trees
// at once took 3.7 GB of working set, three at a time 2.9: archive/ROUND21.md, "The hull build's memory"). A compile
// that would pass the budget while others run is queued, not waited for on a thread: the compile that ends next runs it
// on its own thread (its job, or its parallelFor chunk, ends after it), so the pool's workers keep working meanwhile.
// One always runs, whatever its size. A tree is the same bytes whichever thread compiles it and when.

constexpr za::U64 buildBytesPerBrush = 16u << 10;

// A tree to compile (and write to the disk, when it took long enough: disk.mode not 0).
struct GateWork
{
    Tree*          tree    = nullptr;
    const Brushes* brushes = nullptr;
    DiskJob        disk;
    za::U64        cost   = 0; // its estimate (bytes)
    za::U64        budget = 0; // vr_hull_build_mb when it was handed out (bytes; the main thread's read)
};

struct BuildGate
{
    za::AtomicMutex      lock;
    za::U64              inUse = 0; // the compiles under way's estimates
    za::Vector<GateWork> queue;     // waiting, in the order they came
};
BuildGate buildGate;

// vr_hull_build_mb in bytes (the main thread).
za::U64 buildBudget()
{
    return vr_hull_build_mb.value > 0.f ? static_cast<za::U64>(vr_hull_build_mb.value) << 20 : ~za::U64{0};
}

// t's compile from b (built: its world's brushes counted).
GateWork gateWork(Tree& t, const Brushes& b, DiskJob d, za::U64 budget)
{
    GateWork w;
    w.tree                = &t;
    w.brushes             = &b;
    w.disk                = ZA_MOVE(d);
    const za::U64 brushes = b.subs.empty() ? 0 : b.subs[0].numBrushes + b.clips.size();
    w.cost                = brushes * buildBytesPerBrush;
    w.budget              = budget;
    return w;
}

// w's tree compiled (its pieces cut back in cutBack), then written to the disk if it took long enough.
void compileWork(const GateWork& w)
{
    Tree& t   = *w.tree;
    t.cutBack = compileWorldTree(t, *w.brushes);
    if (w.disk.mode != 0 && (t.ms >= diskMinMs || writeEveryTree) && t.heads[0] >= 0)
    {
        diskWrite(t, w.disk, t.cutBack);
    }
}

// w compiled on this thread now if the budget allows, else queued; then, as each compile here ends, the first queued
// one that fits (any, once none is under way).
void gatedCompile(GateWork w)
{
    {
        za::LockGuard guard{buildGate.lock};
        if (buildGate.inUse != 0 && buildGate.inUse + w.cost > w.budget)
        {
            buildGate.queue.pushBack(ZA_MOVE(w));
            return;
        }
        buildGate.inUse += w.cost;
    }
    while (true)
    {
        compileWork(w);
        za::LockGuard guard{buildGate.lock};
        buildGate.inUse -= w.cost;
        za::Vector<GateWork>& queue = buildGate.queue;
        za::SizeT             next  = 0;
        while (next < queue.size() && buildGate.inUse != 0 && buildGate.inUse + queue[next].cost > queue[next].budget)
        {
            ++next;
        }
        if (next == queue.size())
        {
            return;
        }
        w = ZA_MOVE(queue[next]);
        queue.erase(queue.begin() + static_cast<za::PtrDiffT>(next));
        buildGate.inUse += w.cost;
    }
}

jobs::Site treesSite{"hull trees"}; // (its parallelFor: vr_jobs_sites)

// These trees compiled at once on the pool within the budget (the main thread one of them), reported in their order.
void compileTrees(const za::Vector<Tree*>& todo, const Brushes& b)
{
    const za::U64 budget = buildBudget();
    jobs::parallelFor(treesSite,
                      todo.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            gatedCompile(gateWork(*todo[i], b, DiskJob{}, budget));
        }
    });
    for (Tree* t : todo)
    {
        reportTree(*t, t->cutBack);
    }
}

// The world's tree in t from the disk (its pieces cut back in cutBack), else compiled within the budget (and written
// when it took long enough: gatedCompile).
void diskOrCompile(Tree& t, const Brushes& b, GateWork w)
{
    const DiskJob& d = w.disk;
    if (d.mode == 0 || (!t.heads.empty() && t.heads[0] >= 0) || !t.planes.empty() || !t.nodes.empty())
    {
        w.disk.mode = 0; // (not a fresh tree: a file holds a fresh tree's build)
        gatedCompile(ZA_MOVE(w));
        return;
    }
    t.heads.resize(b.subs.size(), -1);
    const auto t0        = za::Clock::nowNanoseconds();
    int        rebounded = 0;
    LoadTree*  progress  = loadTreeOf(&t); // (the loading panel's: hullwait)
    if (progress)
    {
        progress->state.storeRelease(1);
    }
    if (diskRead(t, d, rebounded))
    {
        if (progress)
        {
            progress->state.storeRelease(2);
        }
        const auto ns = za::Clock::nowNanoseconds() - t0;
        diskCounts.read.fetchAddSeqCst(1);
        diskCounts.readUs.fetchAddSeqCst(static_cast<long long>(ns / 1000));
        t.ms += za::nanosecondsToMilliseconds(ns);
        t.fromDisk = true;
        if (d.mode == 2) // compiled anyway into a fresh tree, compared
        {
            Tree fresh;
            fresh.ext          = t.ext;
            fresh.forClipnodes = t.forClipnodes;
            fresh.heads.resize(b.subs.size(), -1);
            (void)buildTree(fresh, b, 0, nullptr, false);
            const bool same = fresh.heads[0] == t.heads[0] && fresh.solidLeaves == t.solidLeaves &&
                              fresh.emptyLeaves == t.emptyLeaves && fresh.nodes.size() == t.nodes.size() &&
                              fresh.planes.size() == t.planes.size() &&
                              ZA_MEMCMP(fresh.nodes.data(), t.nodes.data(), t.nodes.size() * sizeof(mclipnode_t)) == 0 &&
                              ZA_MEMCMP(fresh.planes.data(), t.planes.data(), t.planes.size() * sizeof(mplane_t)) == 0;
            (same ? diskCounts.same : diskCounts.differed).fetchAddSeqCst(1);
            diskcache::noteChecked(diskcache::Product::Hulls, same, "(the world's tree)");
        }
        t.cutBack = rebounded;
        return;
    }
    diskCounts.missed.fetchAddSeqCst(1);
    gatedCompile(ZA_MOVE(w));
}

const char* boxWhat(const glm::vec3& ext); // (the loading panel's name for a box: below)

// t one of the trees the loading panel follows (before its job is posted: the main thread).
void addLoadTree(const Tree* t)
{
    const int n = loadTrees.count.loadRelaxed();
    if (n >= maxLoadTrees)
    {
        return; // (the panel's bar then counts the trees' jobs alone past these)
    }
    LoadTree& e = loadTrees.trees[n];
    e.tree      = t;
    e.what      = boxWhat(t->ext);
    e.state.storeRelaxed(0);
    e.brushes.storeRelaxed(0);
    e.grown.storeRelaxed(0);
    e.share.storeRelaxed(0);
    loadTrees.count.storeRelease(n + 1);
}

// A tree compiled on the pool once the brushes are built (or read from the disk: vr_hull_cache).
void postTree(Tree* t)
{
    pending.trees.pushBack(t);
    addLoadTree(t);
    t->cutBack = 0;
    pending.run.pushBack(jobs::async([t, d = diskJob(*t, sv.worldmodel), budget = buildBudget()]() mutable
    {
        pending.brushes.wait(); // (only waited on until settle: nothing else touches it meanwhile)
        diskOrCompile(*t, built, gateWork(*t, built, ZA_MOVE(d), budget));
    }));
}

// ---------------------------------------------------------------------------------------------------------------
// Trees compiled in play (vr_hull_async): a monster's box size whose tree the map's load did not make (a size first met
// when a monster spawns in play: AD's delayed and triggered spawns, the test spawner, a class's width changed) was
// compiled by its first move, the frame waiting (ad_tears' 40x88 and 28x56: 1.3-1.9 s; ad_sepulcher 0.4 s). Now its
// tree is read from the disk cache or compiled (and written there) on the pool, with the brush models that can be met
// now, and until it is ready the monster moves with Quake's own hull (moveBox false: hull 1 or 2, as without vr_mhull).
// That hull is wider and as tall from the same feet, so wherever the monster stands then is free for its narrower box
// too: the change over is seamless. While a job runs the main thread touches neither its tree nor `built`'s layout:
// whatever would (an external model's brushes added, a slot taken past the limit, a setting's prepare, a map change,
// the diagnostics) waits for it first (joinBackground).
// The map load's deferred trees (vr_hull_defer, loadprof2) go the same way: the load waits for the player's boxes'
// trees (standing, crouched, lying: hullwait; the Quest 3's cold hub had 85 s for its 8 trees), then the monsters'
// sizes are made in one job, one after another, each ready as soon as it is made (`done`), a monster moving with
// Quake's hull meanwhile, as above. A player's box is never in a job (beforeLoad posts them with the load; a setting's
// change makes them at once: prepare), so a trace never waits in play: joinBackgroundTree waits only for a diagnostic's
// box (developer 1 says so: "hull: a ... trace waited"). One job runs at a time (a size first met in play waits its
// turn on Quake's hull), and a job's trees are made one after another: the build gate (vr_hull_build_mb) then never
// queues a compile behind another job's, which would end before the tree it holds is made.

// A job's progress (the job writes it, the main thread reads it: on the heap, where a move of its job leaves it).
struct JobProgress
{
    za::Atomic<int>    done{0}; // how many of the trees are ready (stored with release, read with acquire)
    za::Vector<double> readyAt; // when each was (written before its `done`)
};

struct BackgroundJob
{
    za::Vector<Tree*>          trees; // made in this order
    za::UniquePtr<JobProgress> progress;
    int                        reported = 0; // of those, reported (the main thread's)
    jobs::Future<void>         job;
    double                     posted = 0.0;
    bool                       load = false; // the load's deferred trees (vr_hull_defer), else a size first met in play
};

struct BackgroundTrees
{
    za::Vector<BackgroundJob> list;        // running, or done and not yet looked at
    int                       started = 0; // trees, this session's
};

BackgroundTrees background; // (the main thread's)

int readyCount(const BackgroundJob& j)
{
    return j.progress->done.loadAcquire();
}

// The job's trees made since the last look, reported (the main thread).
void reportReady(BackgroundJob& j)
{
    const int n = readyCount(j);
    for (; j.reported < n; ++j.reported)
    {
        const Tree& t = *j.trees[static_cast<za::SizeT>(j.reported)];
        reportTree(t, t.cutBack);
        Con_DPrintf("hull: %gx%g ready %s %.0f ms after its job began (%s on the pool; Quake's hull for monsters meanwhile)\n",
                    t.ext.x * 2.f,
                    t.ext.z * 2.f,
                    j.load ? "after the load" : "in play",
                    (j.progress->readyAt[static_cast<za::SizeT>(j.reported)] - j.posted) * 1000.0,
                    t.fromDisk ? "read from the disk" : "compiled");
    }
}

void finishBackground(za::SizeT i)
{
    BackgroundJob& j = background.list[i];
    j.job.get();
    reportReady(j);
    if (j.load)
    {
        int read = 0;
        for (const Tree* t : j.trees)
        {
            read += t->fromDisk ? 1 : 0;
        }
        Con_DPrintf("hull: the load's %d deferred trees ready %.1f s after it (%d read, %d compiled)\n",
                    static_cast<int>(j.trees.size()),
                    j.trees.empty() ? 0.0 : j.progress->readyAt.back() - j.posted,
                    read,
                    static_cast<int>(j.trees.size()) - read);
    }
    background.list.erase(background.list.begin() + static_cast<za::PtrDiffT>(i));
}

// The jobs that ended looked at, and the trees made meanwhile reported.
void pollBackground()
{
    for (za::SizeT i = background.list.size(); i-- > 0;)
    {
        if (background.list[i].job.ready())
        {
            finishBackground(i);
        }
        else
        {
            reportReady(background.list[i]);
        }
    }
}

// Whether t is one of a running job's trees not made yet (its numbers then not to be read).
bool treeRunning(const Tree* t)
{
    for (const BackgroundJob& j : background.list)
    {
        for (za::SizeT k = 0; k < j.trees.size(); ++k)
        {
            if (j.trees[k] == t)
            {
                return static_cast<int>(k) >= readyCount(j);
            }
        }
    }
    return false;
}

// What the loading panel shows of a wait: what is being made, and how much of the whole is done (0 to 1).
struct PanelText
{
    char   heading[64] = "";
    double done        = 0.0;
};

// Waits until poll (the futures' jobs on the pool) says the wait is over, filling the panel's text meanwhile; with the
// loading panel (vr_load_panel), a panel frame each poll after the first second (the headset's runtime paces it), else
// short sleeps. The map load's wait (settle) and a tree's first use while a job makes it (joinBackgroundTree).
template <class Poll>
void waitWithPanel(Poll&& poll)
{
    constexpr double panelAfter = 1.0;
    const bool       panel      = VR_MapLoadingWanted() != 0;
    const char*      map        = sv.name[0] ? sv.name : "the map";
    const double     t0         = Sys_DoubleTime();
    PanelText        text;
    while (!poll(text))
    {
        const double waited     = Sys_DoubleTime() - t0;
        char         detail[96] = "";
        if (panel && waited >= panelAfter)
        {
            q_snprintf(detail, sizeof(detail), "%s: %.0f%% - built once for this version", map, text.done * 100.0);
        }
        if (!panel || waited < panelAfter || !VR_MapLoadingFrame(text.heading, detail, text.done, waited))
        {
            Sys_Sleep(waited < panelAfter ? 1 : 10);
        }
    }
    if (panel)
    {
        VR_MapLoadingDone(map, Sys_DoubleTime() - t0);
    }
}

// These world trees (fresh slots) from the disk or compiled on the pool, one after another, each then with its brush
// models that live edicts can be met with (prepareBrushModels' list, made here: the edicts are the main thread's).
void startJob(za::Vector<Tree*> trees, bool load)
{
    za::Vector<za::SizeT> subs;
    if (vr_hull_brushmodels.value != 0.f)
    {
        progs::ServerVm vm;
        collidingSubs(subs); // (an external model's brushes added here wait for the other jobs first: subOf)
    }
    za::Vector<DiskJob> disks;
    for (Tree* t : trees)
    {
        t->cutBack = 0;
        disks.pushBack(diskJob(*t, sv.worldmodel, built.key));
    }
    background.started += static_cast<int>(trees.size());
    BackgroundJob j;
    j.trees    = trees;
    j.progress = za::makeUnique<JobProgress>();
    j.progress->readyAt.resize(j.trees.size(), 0.0);
    j.posted = Sys_DoubleTime();
    j.load   = load;
    j.job    = jobs::async(
        [trees    = ZA_MOVE(trees),
         subs     = ZA_MOVE(subs),
         disks    = ZA_MOVE(disks),
         progress = j.progress.get(),
         budget   = buildBudget()]() mutable
    {
        for (za::SizeT i = 0; i < trees.size(); ++i)
        {
            Tree& t = *trees[i];
            diskOrCompile(t, built, gateWork(t, built, ZA_MOVE(disks[i]), budget));
            if (!subs.empty() && !t.heads.empty() && t.heads[0] >= 0)
            {
                za::Vector<Tree*> one;
                one.pushBack(&t);
                za::Vector<int> counts(1, 0);
                buildModelsAtOnce(one, built, subs, counts);
            }
            progress->readyAt[i] = Sys_DoubleTime();
            progress->done.storeRelease(static_cast<int>(i + 1));
        }
    });
    background.list.pushBack(ZA_MOVE(j));
}

// The world's tree for a monster's box ready for its move now: true when it is (or when it is made by the first trace
// as before: the setting off, the load's builds not settled, the slots full); false while its job runs (started here
// at its first ask), or while the load defers it (vr_hull_defer: made after the load).
bool worldTreeReady(const glm::vec3& ext)
{
    if (vr_hull_async.value == 0.f)
    {
        return true;
    }
    if (pending.deferring) // (the load's: Quake's hull until its trees are made after it, but a tree kept from the last load)
    {
        const Tree* t = sv.worldmodel ? findSlot(sv.worldmodel->hulls[0].clipnodes, ext) : nullptr;
        return t && za::find(pending.trees.begin(), pending.trees.end(), t) == pending.trees.end() && !treeRunning(t) &&
               !t->heads.empty() && t->heads[0] >= 0;
    }
    if (pending.brushes.valid() || !sv.active || !worldBrushes(sv.worldmodel))
    {
        return true;
    }
    pollBackground();
    Tree* t = findSlot(built.clipnodes, ext);
    if (t && treeRunning(t))
    {
        return false; // (being made: Quake's hull meanwhile)
    }
    if (t && !t->heads.empty() && t->heads[0] >= 0)
    {
        return true;
    }
    if ((!t && monsterTrees.trees.size() >= maxMonsterTrees) || t == &static_cast<Tree&>(tree))
    {
        return true;
    }
    // One compile at a time (a big map's holds over a GB: vr_hull_build_mb's budget, whose gate would queue a second
    // one's work behind the first's job, not in its own): another size waits its turn here, on Quake's hull too.
    if (background.list.empty())
    {
        za::Vector<Tree*> one;
        one.pushBack(&slotFor(built.clipnodes, ext)); // (a slot holding a brush model's tree already: compiled, not read)
        startJob(ZA_MOVE(one), false);
    }
    return false;
}

} // namespace
namespace detail
{
void joinBackground()
{
    while (!background.list.empty())
    {
        finishBackground(0);
    }
}

void joinBackgroundTree(const Tree* t)
{
    for (za::SizeT i = 0; i < background.list.size(); ++i)
    {
        BackgroundJob& j = background.list[i];
        for (za::SizeT k = 0; k < j.trees.size(); ++k)
        {
            if (j.trees[k] != t)
            {
                continue;
            }
            if (static_cast<int>(k) >= readyCount(j)) // (a diagnostic's box being made: its tree alone waited for)
            {
                const double t0 = Sys_DoubleTime();
                if (jobs::workers() > 0)
                {
                    const int wanted = static_cast<int>(k) + 1;
                    waitWithPanel([&j, wanted](PanelText& p)
                    {
                        const int ready = readyCount(j);
                        q_snprintf(p.heading,
                                   sizeof(p.heading),
                                   "Building collision (%d of %d)",
                                   za::min(ready + 1, wanted),
                                   wanted);
                        p.done = static_cast<double>(ready) / static_cast<double>(wanted);
                        return ready >= wanted;
                    });
                }
                else
                {
                    j.job.get(); // (no pool: its job runs here)
                }
                Con_DPrintf("hull: a %gx%g trace waited %.0f ms for its tree (%s)\n",
                            t->ext.x * 2.f,
                            t->ext.z * 2.f,
                            (Sys_DoubleTime() - t0) * 1000.0,
                            j.load ? "made after the load" : "made in play");
            }
            if (j.job.ready())
            {
                finishBackground(i);
            }
            else
            {
                reportReady(j);
            }
            return;
        }
    }
}

int backgroundStarted()
{
    return background.started;
}

int backgroundRunning()
{
    int n = 0;
    for (const BackgroundJob& j : background.list)
    {
        n += static_cast<int>(j.trees.size()) - readyCount(j);
    }
    return n;
}
} // namespace detail
namespace
{

} // namespace
namespace detail
{
void settle()
{
    if (!pending.brushes.valid())
    {
        return;
    }
    const double                   t0    = Sys_DoubleTime();
    za::Vector<jobs::Future<void>> run   = ZA_MOVE(pending.run);
    za::Vector<Tree*>              trees = ZA_MOVE(pending.trees);
    pending.run.clear();
    pending.trees.clear();
    // A long wait (a cold compile: vrstart's first load after it changed, ~45 s on a Quest 3) feeds the headset the
    // loading panel (vr_load_panel; questrelaunch): polled, a panel frame each poll after the first second (the runtime
    // paces it), else a short sleep. Without the panel (or a pool: then only get() runs them): the waits below as before.
    if (VR_MapLoadingWanted() && jobs::workers() > 0)
    {
        waitWithPanel([&run](PanelText& p)
        {
            const bool brushes = pending.brushes.ready();
            bool       all     = brushes;
            for (const jobs::Future<void>& f : run)
            {
                all = all && f.ready();
            }
            if (all)
            {
                return true;
            }
            // The brushes a step, then each tree as far as its build is (in the order posted: the standing box,
            // the crouched ones, the lying one, the monsters' when the load makes them)
            const int   n       = loadTrees.count.loadAcquire();
            const int   total   = 1 + za::max(n, static_cast<int>(run.size()));
            double      sum     = brushes ? 1.0 : 0.0;
            int         ready   = brushes ? 1 : 0;
            const char* what    = nullptr; // the first being built
            const char* waiting = nullptr; // else the first not ready
            for (int i = 0; i < n; ++i)
            {
                const LoadTree& e = loadTrees.trees[i];
                const double    d = loadTreeDone(e);
                sum += d;
                ready += d >= 1.0 ? 1 : 0;
                if (!what && d < 1.0 && e.state.loadAcquire() == 1)
                {
                    what = e.what;
                }
                if (!waiting && d < 1.0)
                {
                    waiting = e.what;
                }
            }
            what           = what ? what : waiting;
            const int step = za::min(ready + 1, total);
            if (!brushes)
            {
                q_snprintf(p.heading, sizeof(p.heading), "Building the map's brushes (%d of %d)", step, total);
            }
            else
            {
                q_snprintf(p.heading,
                           sizeof(p.heading),
                           "Building collision for %s (%d of %d)",
                           what ? what : "monsters",
                           step,
                           total);
            }
            p.done = sum / static_cast<double>(total);
            return false;
        });
    }
    for (jobs::Future<void>& f : run)
    {
        f.get(); // (a compile queued by one ends with the job of the compile that ran it: all are done after these)
    }
    pending.brushes.get();
    loadTrees.count.storeRelease(0); // (the load's trees all made: the panel's list emptied for the next load)
    const double t1 = Sys_DoubleTime();
    VR_TimeAdd("hull: the map's brushes and compiled hulls, waited for (built on the pool)", t1 - t0);
    if (!pending.kept && pending.brushesBegan > 0.0) // where the time went (on the pool: not part of the wait above)
    {
        VR_TimeAdd("  hull: the brushes' job queued, then began", pending.brushesBegan - pending.posted);
        VR_TimeAdd("  hull: the brushes rebuilt (walk, clips, holes)", pending.brushesEnded - pending.brushesBegan);
        VR_TimeAdd("    of which the clip brushes", built.clipMs / 1000.0);
        VR_TimeAdd("    of which the holes", built.holeMs / 1000.0);
        double read = 0.0, compiled = 0.0;
        for (const Tree* t : trees)
        {
            (t->fromDisk ? read : compiled) += t->ms / 1000.0;
        }
        VR_TimeAdd("  hull: the trees read from the disk (their sum)", read);
        VR_TimeAdd("  hull: the trees compiled (their sum)", compiled);
        VR_TimeAdd("  hull: the wait ended, after the brushes", t1 - pending.brushesEnded);
    }
    Con_DPrintf("hull: %s %s as %d brushes in %.1f ms (on the pool; waited %.1f ms, %.1f ms after they began)\n",
                sv.worldmodel ? sv.worldmodel->name : "?",
                pending.kept ? "kept from its last load" : "rebuilt",
                static_cast<int>(built.brushes.size()),
                built.ms,
                (t1 - t0) * 1000.0,
                (t1 - pending.posted) * 1000.0);
    if (!trees.empty() && !built.subs.empty())
    {
        const za::U64 cost = (built.subs[0].numBrushes + built.clips.size()) * buildBytesPerBrush;
        Con_DPrintf("hull: %d trees, about %.0f MB each while compiled (vr_hull_build_mb %g)\n",
                    static_cast<int>(trees.size()),
                    static_cast<double>(cost) / 1048576.0,
                    static_cast<double>(vr_hull_build_mb.value));
    }
    for (const Tree* t : trees)
    {
        reportTree(*t, t->cutBack);
    }
}
} // namespace detail
namespace
{

} // namespace
namespace detail
{
const Tree& treeFor(const Brushes& b, za::SizeT sub, const glm::vec3& ext, const char* target)
{
    settle();
    const bool    audit        = vr_hull_audit.value != 0.f;
    const bool    known        = audit && findSlot(b.clipnodes, ext);
    const za::U64 clearsBefore = hullAudit.clears;
    const auto    before       = audit ? alloccount::statsThisThread() : alloccount::Stats{};
    Tree&         t            = slotFor(b.clipnodes, ext);
    joinBackgroundTree(&t); // (a trace with a box whose tree is compiled in play: a diagnostic's, its box's own)
    if (t.heads.size() < b.subs.size())
    {
        t.heads.resize(b.subs.size(), -1);
    }
    if (t.heads[sub] < 0)
    {
        ++hullAudit.runtimeBuilds;
        const double t0 = audit ? Sys_DoubleTime() : 0.0;
        buildTree(t, b, sub);
        if (audit)
        {
            const auto after = alloccount::statsThisThread();
            const auto delta = [&](alloccount::Kind k)
            {
                const int i = static_cast<int>(k);
                return after.calls[i] - before.calls[i];
            };
            Con_Printf(
                "hull_audit: build frame=%d sub=%zu target=%s size=%.3fx%.3fx%.3f reason=%s new=%llu c=%llu "
                "bytes=%llu retained=%zu ms=%.3f\n",
                host_framecount,
                sub,
                target ? target : "(probe)",
                static_cast<double>(ext.x * 2.f),
                static_cast<double>(ext.y * 2.f),
                static_cast<double>(ext.z * 2.f),
                hullAudit.clears != clearsBefore ? "cache-clear" : (known ? "lazy-submodel" : "new-size"),
                static_cast<unsigned long long>(delta(alloccount::Kind::New)),
                static_cast<unsigned long long>(
                    delta(alloccount::Kind::Malloc) + delta(alloccount::Kind::Calloc) + delta(alloccount::Kind::Realloc)),
                static_cast<unsigned long long>(after.requestedBytes - before.requestedBytes),
                heldBytes(t),
                (Sys_DoubleTime() - t0) * 1000.0);
        }
        if (sub == 0)
        {
            Con_DPrintf("hull: %s compiled for %gx%g: %d nodes, %d planes in %.1f ms (%d pieces done again)\n",
                        sv.worldmodel->name,
                        ext.x * 2.f,
                        ext.z * 2.f,
                        static_cast<int>(t.nodes.size()),
                        static_cast<int>(t.planes.size()),
                        t.ms,
                        t.redone);
        }
    }
    return t;
}
} // namespace detail
namespace
{

void warmCache_f()
{
    if (!sv.active || !sv.worldmodel || !worldBrushes(sv.worldmodel))
        return;
    settle();
    joinBackground();
    za::Vector<glm::vec3> exts;
    if (tree.forClipnodes == built.clipnodes)
        exts.pushBack(tree.ext);
    for (const Tree& t : monsterTrees.trees)
    {
        if (t.forClipnodes == built.clipnodes)
            exts.pushBack(t.ext);
    }
    const auto before = hullAudit.runtimeBuilds;
    for (int i = 1; i < MAX_MODELS; ++i)
    {
        const qmodel_t* model = sv.models[i];
        if (!model || model->type != mod_brush)
            continue;
        const int sub = subOf(built, i);
        if (sub < 0)
            continue;
        for (const glm::vec3& ext : exts)
        {
            (void)treeFor(built, static_cast<za::SizeT>(sub), ext, model->name);
        }
    }
    Con_Printf("hull_audit: warmcache built=%llu sizes=%zu slots=%zu bytes=%zu\n",
               static_cast<unsigned long long>(hullAudit.runtimeBuilds - before),
               exts.size(),
               monsterTrees.trees.size(),
               tree.bytes() + monsterTrees.bytes());
}

// vr_mhull_reset: every class's width back to its own box's (the settings' defaults).
void reset_f()
{
    for (const MonsterClass& c : monsterClasses)
    {
        Cvar_SetQuick(c.width, c.width->default_string);
    }
}

// The world's brushes and its hull for the player's box: built with the map or the setting (not at the first move: a
// hitch in play).
} // namespace
namespace detail
{
bool wanted()
{
    return sv.worldmodel != nullptr; // (the crouched boxes always want it)
}
} // namespace detail
namespace
{

glm::vec3 playerExt(const qmodel_t* world)
{
    const float half = widthSetting() * 0.5f;
    return glm::vec3{half, half, hull1Height(world) * 0.5f};
}

// The boxes the trees are wanted for: the player's (first, if on), then each size the level's monsters ask for
// (vr_mhull), in their order (loading: while the server spawns them).
// The player's boxes (the load always waits for their trees: a trace never waits for one in play, hullwait): the
// standing one (if on), the crouched ones lowest first, the lying one.
za::Vector<glm::vec3> playerBoxExts()
{
    za::Vector<glm::vec3> exts;
    if (vr_hull_width.value > 0.f)
    {
        exts.pushBack(playerExt(sv.worldmodel));
    }
    float     levels[maxCrouchLevels];
    const int n = crouchLevels(sv.worldmodel, levels);
    for (int i = 0; i < n; ++i)
    {
        exts.pushBack(crouchExt(levels[i])); // the crouched player's
    }
    if (proneOn() && proneHeight(sv.worldmodel) < levels[0])
    {
        exts.pushBack(crouchExt(proneHeight(sv.worldmodel))); // lying down (vr_prone)
    }
    return exts;
}

// The loading panel's name for a box's tree (hullwait).
const char* boxWhat(const glm::vec3& ext)
{
    if (!sv.worldmodel)
    {
        return "monsters";
    }
    if (vr_hull_width.value > 0.f && ext == playerExt(sv.worldmodel))
    {
        return "standing";
    }
    float     levels[maxCrouchLevels];
    const int n = crouchLevels(sv.worldmodel, levels);
    for (int i = 0; i < n; ++i)
    {
        if (ext == crouchExt(levels[i]))
        {
            return "crouching";
        }
    }
    if (proneOn() && ext == crouchExt(proneHeight(sv.worldmodel)))
    {
        return "lying down";
    }
    return "monsters";
}

za::Vector<glm::vec3> wantedExts(bool loading)
{
    za::Vector<glm::vec3> exts = playerBoxExts();
    if (vr_mhull.value != 0.f && (sv.active || loading))
    {
        for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts; ++i)
        {
            const edict_t* e = reinterpret_cast<const edict_t*>(
                reinterpret_cast<const byte*>(sv.qcvm.edicts) + static_cast<za::PtrDiffT>(i) * sv.qcvm.edict_size);
            float w = 0.f, h = 0.f;
            if (!e->free && monsterWidth(e, w, h, loading))
            {
                exts.emplaceBack(w * 0.5f, w * 0.5f, h * 0.5f);
            }
        }
    }
    return exts;
}

// Recover every loaded brush model before workers read the shared brushes. Each worker owns one size's Tree:
// its submodels append to the same node/plane arrays, so they must not be built concurrently with each other.
// The brush models a box can collide with now: those of live edicts that are neither triggers nor SOLID_NOT (the
// clipping lists never hold those: world.c's SV_ClipToLinks; func_illusionary, every trigger_*). One made solid later,
// or a model no edict uses yet, is built on its first trace (traceSub's runtime build).
} // namespace
namespace detail
{
void collidingSubs(za::Vector<za::SizeT>& subs)
{
    subs.clear();
    for (int e = 1; e < qcvm->num_edicts; ++e)
    {
        const edict_t* ent   = EDICT_NUM(e);
        const int      index = static_cast<int>(ent->v.modelindex);
        if (ent->free || index <= 0 || index >= MAX_MODELS || ent->v.solid == static_cast<float>(SOLID_TRIGGER) ||
            ent->v.solid == static_cast<float>(SOLID_NOT))
            continue;
        const qmodel_t* model = sv.models[index];
        if (!model || model->type != mod_brush)
            continue;
        const int sub = subOf(built, index);
        if (sub <= 0)
            continue;
        const za::SizeT s = static_cast<za::SizeT>(sub);
        if (za::find(subs.begin(), subs.end(), s) == subs.end())
            subs.pushBack(s);
    }
}
} // namespace detail
namespace
{

void prepareBrushModels()
{
    if (vr_hull_brushmodels.value == 0.f)
        return;
    const double          started     = Sys_DoubleTime();
    const za::SizeT       beforeBytes = built.bytes() + tree.bytes() + monsterTrees.bytes();
    za::Vector<za::SizeT> subs;
    {
        progs::ServerVm vm;
        collidingSubs(subs);
    }
    za::Vector<Tree*> sizes;
    if (tree.forClipnodes == built.clipnodes)
        sizes.pushBack(&tree);
    for (Tree& t : monsterTrees.trees)
    {
        if (t.forClipnodes == built.clipnodes)
            sizes.pushBack(&t);
    }
    za::Vector<int> counts(sizes.size(), 0);
    buildModelsAtOnce(sizes, built, subs, counts);
    int count = 0;
    for (const int n : counts)
        count += n;
    if (built.subs.size() == built.worldSubs) // (with an external model's tree in them, a reload gets the world's alone)
    {
        for (Tree* t : sizes)
        {
            checkpoint(*t);
        }
    }
    const double elapsed = Sys_DoubleTime() - started;
    VR_TimeAdd("hull: loaded brush models prepared", elapsed);
    if (vr_hull_audit.value != 0.f)
    {
        Con_Printf("hull_audit: prepared models=%zu sizes=%zu builds=%d bytes_before=%zu bytes_after=%zu ms=%.3f\n",
                   subs.size(),
                   sizes.size(),
                   count,
                   beforeBytes,
                   built.bytes() + tree.bytes() + monsterTrees.bytes(),
                   elapsed * 1000.0);
    }
}

// World and loaded brush hulls for these boxes, prepared before play (or after a width-setting change). The map load's
// (load) with vr_hull_defer: the player's boxes now (the load made them: beforeLoad), the monsters' sizes after the
// load on the pool ("Trees compiled in play").
void prepare(bool load)
{
    settle();         // (the load's trees made: none claimed twice below)
    joinBackground(); // (every tree's models built below)
    const bool defer  = load && pending.deferring;
    pending.deferring = false;
    if (!wanted() || !worldBrushes(sv.worldmodel))
    {
        return;
    }
    za::Vector<glm::vec3> exts = wantedExts(false);
    za::Vector<glm::vec3> later;
    if (defer)
    {
        // (and the sizes the spawned map asked for, as the load without vr_hull_defer makes them: a monster's class
        // known as it spawned, alive or not yet -- the hub's firing range)
        for (const glm::vec3& ext : pending.later)
        {
            if (za::find(exts.begin(), exts.end(), ext) == exts.end())
            {
                exts.pushBack(ext);
            }
        }
        // wantedExts' order: the player's boxes, then the monsters' sizes as they come: those later
        const za::SizeT player = za::min(playerBoxExts().size(), exts.size());
        for (za::SizeT i = player; i < exts.size(); ++i)
        {
            later.pushBack(exts[i]);
        }
        exts.resize(player);
    }
    compileTrees(claimTrees(built.clipnodes, exts), built);
    prepareBrushModels(); // (before the later trees' slots are taken: their brush models are made by their job)
    if (!later.empty())
    {
        za::Vector<Tree*> trees = claimTrees(built.clipnodes, later);
        if (!trees.empty())
        {
            startJob(ZA_MOVE(trees), true);
        }
    }
}

void onWidthChanged(cvar_t*)
{
    prepare(false);
}

} // namespace

void init()
{
    Cvar_RegisterVariable(&vr_hull_audit);
    Cmd_AddCommand("vr_hull_warmcache", warmCache_f);
    registerHoleCommands(); // vr_hull_holes_census, _test, _near (vr_hull_holes.cpp)
    registerDiagCommands(); // vr_hull_cachetest, _preloadtest, _stats, _strays, _keeptest, _bench, _walktest, _probe,
                            // _leafdebug, _approach, _hittest, vr_mhull_walktest (vr_hull_diag.cpp)
    Cmd_AddCommand("vr_mhull_reset", reset_f);
    Cvar_SetCallback(&vr_hull_width, onWidthChanged);
    Cvar_SetCallback(&vr_hull_brushmodels, onWidthChanged);
    Cvar_SetCallback(&vr_mhull, onWidthChanged);
    Cvar_SetCallback(&vr_crouch_height, onWidthChanged);
    Cvar_SetCallback(&vr_crouch_step, onWidthChanged);
    Cvar_SetCallback(&vr_prone, onWidthChanged);
    Cvar_SetCallback(&vr_prone_height, onWidthChanged);
    Cmd_AddCommand("vr_crouch_status", crouchStatus_f);
    Cmd_AddCommand("vr_prone_status", proneStatus_f);
    Cvar_SetCallback(&vr_hull_keep, onKeepChanged);
    for (const MonsterClass& c : monsterClasses)
    {
        Cvar_SetCallback(c.width, onWidthChanged);
    }
}

void beforeLoad()
{
    settle();
    joinBackground();
    pending.deferring = vr_hull_defer.value != 0.f; // (until afterLoad's prepare)
    pending.later.clear();
    for (int i = 0; i < crouchSlots; ++i)
    {
        crouchBox[i]       = 0.f; // (each map starts standing)
        crouchEye[i]       = 0.f;
        crouchSlowShare[i] = 0.f;
        crouchStick[i]     = 1.f;
        crouchFlat[i]      = false;
        crouchFlatHeld[i]  = false;
        crouchFlatProne[i] = false;
        proneNow[i]        = false;
        proneSlowShare[i]  = 0.f;
        proneSince[i]      = 0.0;
        proneBack[i]       = false;
        holdKind[i]        = 0;
        holdHidden[i]      = false;
        holdCeiling[i]     = 0.f;
        holdEye[i]         = 0.f;
    }
    qmodel_t* world = sv.worldmodel;
    if (!wanted() || world->type != mod_brush || world->numnodes <= 0 || built.clipnodes == world->hulls[0].clipnodes)
    {
        return;
    }
    hullAudit      = HullAudit{};
    pending.posted = Sys_DoubleTime();
    // The last load's of the same map (keepForReload), else built on the pool (the trees found are not built again:
    // claimTrees passes them over).
    const za::U64 key = keyOf(world);
    pending.kept      = takeKept(world, key);
    trimKept();
    VR_TimeAdd("hull: kept maps looked up", Sys_DoubleTime() - pending.posted);
    monsterTrees.trees.reserve(maxMonsterTrees); // (a slot taken while others are made moves none of them)
    pending.brushesBegan = pending.brushesEnded = 0.0;
    pending.brushes                             = pending.kept ? jobs::async([] {})
                                                               : jobs::async([world, key, d = brushesJob(world, key)]
    {
        pending.brushesBegan = Sys_DoubleTime(); // (read by settle, after this job's get)
        brushesFromDiskOrBuild(built, world, key, d);
        pending.brushesEnded = Sys_DoubleTime();
    });
    pending.playerExt                           = vr_hull_width.value > 0.f ? playerExt(world) : glm::vec3{0.f};
    // The player's boxes, standing, crouched and lying, all made with the load (hullwait: a crouch right after a cold
    // load waited for its tree, 8.6 s on a Quest 3's ad_sepulcher), at once on the pool within the build budget
    for (Tree* t : claimTrees(world->hulls[0].clipnodes, playerBoxExts()))
    {
        postTree(t);
    }
}

void entitySpawned(const edict_t* ent)
{
    float w = 0.f, h = 0.f;
    if (pending.deferring || !pending.brushes.valid() || !wanted() || sv.state != ss_loading || ent->free ||
        !monsterWidth(ent, w, h, true))
    {
        return; // (deferring: made after the load)
    }
    const glm::vec3 ext{w * 0.5f, w * 0.5f, h * 0.5f};
    if (vr_hull_width.value > 0.f && playerExt(sv.worldmodel) != pending.playerExt)
    {
        return; // (spawned: see there)
    }
    if (findSlot(sv.worldmodel->hulls[0].clipnodes, ext))
    {
        return; // (made or being made)
    }
    for (Tree* t : claimTrees(sv.worldmodel->hulls[0].clipnodes, {ext}))
    {
        postTree(t);
    }
}

void spawned()
{
    if (!pending.brushes.valid() || !wanted())
    {
        return;
    }
    const za::Vector<glm::vec3> exts = wantedExts(true);
    if (vr_hull_width.value > 0.f && exts.front() != pending.playerExt)
    {
        settle(); // (the player's width changed while the map spawned: its tree is made again, not while it is made)
        return;
    }
    if (pending.deferring)
    {
        pending.later = exts; // (made after the load: prepare)
        return;
    }
    for (Tree* t : claimTrees(sv.worldmodel->hulls[0].clipnodes, exts))
    {
        postTree(t);
    }
}

void finishLoads()
{
    joinCarved(); // (the next carve's pieces: postCarved)
    settle();
    joinBackground(); // (the trees compiled in play: they read the old world)
}

void keepForReload()
{
    settle();
    joinBackground();
    Brushes& b = built;
    if (keepLimit() == 0 || !b.clipnodes || !b.key || b.worldSubs == 0)
    {
        return;
    }
    const mclipnode_t*   clipnodes = b.clipnodes;
    za::Vector<KeptMap>& maps      = kept.maps;
    for (za::SizeT i = maps.size(); i-- > 0;)
    {
        if (maps[i].key == b.key)
        {
            maps.erase(maps.begin() + i);
        }
    }
    KeptMap k;
    k.key     = b.key;
    k.brushes = ZA_MOVE(b);
    cutBack(k.brushes);
    Tree& p = tree;
    if (p.forClipnodes == clipnodes && keepable(p))
    {
        k.player = ZA_MOVE(p);
        cutBack(k.player);
    }
    for (Tree& t : monsterTrees.trees)
    {
        if (t.forClipnodes == clipnodes && keepable(t))
        {
            k.monsters.pushBack(ZA_MOVE(t));
            cutBack(k.monsters.back());
        }
    }
    maps.pushBack(ZA_MOVE(k)); // (trimmed at the next load, once it has looked for its own: beforeLoad)
}

void afterLoad()
{
    prepare(true);
}

void setWriteEveryTree(bool on)
{
    writeEveryTree = on;
}

bool moveBox(const edict_t* passedict, const float* mins, const float* maxs, float* boxMins, float* boxMaxs)
{
    float width = 0.f, height = 0.f;
    if (monsterWidth(passedict, width, height) && ownBox(passedict, mins, maxs))
    {
        narrowBox(mins, maxs, width, boxMins, boxMaxs);
        boxMaxs[2] = mins[2] + height; // Quake's hull's height, from the box's feet as Quake places it
        // (its tree not ready yet: Quake's hull meanwhile, its compile on the pool: "Trees compiled in play")
        return worldTreeReady((geom::vec(boxMaxs) - geom::vec(boxMins)) * 0.5f);
    }
    const float crouch = crouchTop(passedict);
    if ((vr_hull_width.value <= 0.f && crouch <= 0.f) || !sv.active || !sv.worldmodel || !isPlayerBox(passedict, mins, maxs))
    {
        return false;
    }
    const float half = (vr_hull_width.value > 0.f ? widthSetting() : 32.f) * 0.5f;
    const float cx = (mins[0] + maxs[0]) * 0.5f, cy = (mins[1] + maxs[1]) * 0.5f;
    boxMins[0] = cx - half;
    boxMins[1] = cy - half;
    boxMins[2] = mins[2];
    boxMaxs[0] = cx + half;
    boxMaxs[1] = cy + half;
    boxMaxs[2] = mins[2] + (crouch > 0.f ? crouch : hull1Height(sv.worldmodel)); // hull 1's height (or
    // the crouched box's), from the box's feet as Quake places it
    return true;
}

bool entBox(const edict_t* passedict, const float* mins, const float* maxs, float* boxMins, float* boxMaxs)
{
    float       width  = entWidthSetting();
    const float crouch = crouchTop(passedict);
    if (sv.active && isPlayerBox(passedict, mins, maxs) && (width > 0.f || crouch > 0.f))
    {
        narrowBox(mins, maxs, width > 0.f ? width : 32.f, boxMins, boxMaxs);
        if (crouch > 0.f)
        {
            boxMaxs[2] = za::min(boxMaxs[2], mins[2] + crouch); // crouched
        }
        return true;
    }
    if (vr_mhull_ents.value != 0.f && monsterNarrower(passedict, width) && ownBox(passedict, mins, maxs))
    {
        narrowBox(mins, maxs, width, boxMins, boxMaxs);
        return true;
    }
    return false;
}

bool touchBox(const edict_t* touch, const edict_t* mover, float* boxMins, float* boxMaxs)
{
    float       width  = entWidthSetting();
    const float crouch = crouchTop(touch);
    if (sv.active && isPlayerBox(touch, touch->v.mins, touch->v.maxs) && crouch > 0.f)
    {
        // Crouched: a body meets his crouched box, narrowed as below if it would be.
        narrowBox(touch->v.mins, touch->v.maxs, width > 0.f ? width : 32.f, boxMins, boxMaxs);
        boxMaxs[2] = za::min(boxMaxs[2], touch->v.mins[2] + crouch);
        return true;
    }
    if (width > 0.f && sv.active && isPlayerBox(touch, touch->v.mins, touch->v.maxs))
    {
        narrowBox(touch->v.mins, touch->v.maxs, width, boxMins, boxMaxs);
        return true;
    }
    if (vr_mhull_ents.value != 0.f && monsterNarrower(touch, width))
    {
        narrowBox(touch->v.mins, touch->v.maxs, width, boxMins, boxMaxs); // a body moving into a monster (vr_mhull)
        return true;
    }
    return false;
}

bool navSolids(int sub, bool clips, za::Vector<glm::vec4>& planes, za::Vector<NavBrush>& brushes)
{
    const Brushes* b = sv.active ? detail::worldBrushes(sv.worldmodel) : nullptr;
    if (!b || sub < 0 || static_cast<za::SizeT>(sub) >= b->worldSubs)
    {
        return false;
    }
    const auto add = [&](const Brush& br)
    {
        brushes.pushBack(NavBrush{static_cast<int>(planes.size()), static_cast<int>(br.count), br.clip});
        for (za::U32 i = 0; i < br.count; ++i)
        {
            const Plane& p = b->planes[br.first + i];
            planes.emplaceBack(p.normal, p.dist); // a box of no size: the brush itself
        }
    };
    const SubModel& s = b->subs[static_cast<za::SizeT>(sub)];
    for (za::U32 i = 0; i < s.numBrushes; ++i)
    {
        add(b->brushes[s.firstBrush + i]);
    }
    if (clips && sub == 0)
    {
        // A point inside one of the clip brushes as a point meets them (their planes as they are).
        const auto inClip = [b](const glm::vec3& q, za::SizeT skip)
        {
            for (const int c : b->clips)
            {
                if (static_cast<za::SizeT>(c) == skip)
                {
                    continue;
                }
                const Brush& o  = b->brushes[static_cast<za::SizeT>(c)];
                bool         in = true;
                for (za::U32 k = 0; k < o.count && in; ++k)
                {
                    const Plane& p = b->planes[o.first + k];
                    in             = glm::dot(p.normal, q) < p.dist;
                }
                if (in)
                {
                    return true;
                }
            }
            return false;
        };
        for (const int c : b->clips)
        {
            const Brush&    br    = b->brushes[static_cast<za::SizeT>(c)];
            const za::SizeT first = planes.size();
            add(br);
            // A floor-like face that lies against more of hull 1's solid (recoverClips: a face not facing the open) is
            // kept in the centre space of Quake's box (28 over the brush's real top; 56 for a face that moves with a
            // box's height): a monster's navmesh stood that high over the brush. Moved down to the brush's own face
            // (the open faces' rule, recoverClips: Quake's box's reach out), unless that leaves a gap inside another
            // clip brush (a tall clip brush cut in two by hull 1's tree: the cut is no real top).
            for (za::U32 i = 0; i < br.count; ++i)
            {
                const Plane& p = b->planes[br.first + i];
                if (p.grows != 0.f || p.normal.z < 0.7f)
                {
                    continue;
                }
                const glm::vec3 n      = p.normal;
                const float     reachZ = za::abs(n.z) * 28.f;
                const float real    = p.dist + p.growsZ * reachZ - (za::abs(n.x) * 16.f + za::abs(n.y) * 16.f + reachZ);
                const glm::vec2 mid = (glm::vec2{br.mins} + glm::vec2{br.maxs}) * 0.5f;
                const glm::vec3 over{mid.x, mid.y, (real - n.x * mid.x - n.y * mid.y) / n.z + 1.f};
                if (!inClip(over, static_cast<za::SizeT>(c)))
                {
                    planes[first + i].w = real;
                }
            }
        }
    }
    return true;
}

void moveSize(const edict_t* ent, float& width, float& height)
{
    if (monsterWidth(ent, width, height))
    {
        return;
    }
    if (sv.worldmodel)
    {
        quakeHull(ent->v.size[0], width, height);
        return;
    }
    width  = ent->v.size[0] <= 32.f ? 32.f : 64.f;
    height = ent->v.size[0] <= 32.f ? 56.f : 88.f;
}

bool footprint(const edict_t* ent, float* absMins, float* absMaxs)
{
    float width = 0.f;
    if (vr_mhull_ledges.value == 0.f || !monsterNarrower(ent, width))
    {
        return false;
    }
    narrowBox(absMins, absMaxs, width, absMins, absMaxs);
    return true;
}

bool hitBox(const edict_t* touch, float* boxMins, float* boxMaxs, bool projectile)
{
    const float width = hitWidthSetting();
    if (!sv.active || !isPlayerBox(touch, touch->v.mins, touch->v.maxs))
    {
        return false;
    }
    // A bullet or missile only up to the top of his head (vr_hull_hit_head; NOTES.md e1m1_2026-10-01_02-50-03):
    // crouched behind a crate, the box stood as tall as standing, and the shots over the crate and his head hit him.
    // Not a monster's look whether it can hit him (CheckAttack's trace to his box's eyes, which then never met him
    // crouched: it never fired). (Not lower than 24 units: a head on the floor is a mock's or a glitch's.)
    float     top     = touch->v.maxs[2];
    const int headOfs = progs::fields().headpos;
    if (projectile && vr_hull_hit_head.value != 0.f && headOfs >= 0)
    {
        const glm::vec3 head = progs::fieldVec(const_cast<edict_t*>(touch), headOfs);
        if (head != glm::vec3{0.f})
        {
            top = za::clamp(head.z + headTop - touch->v.origin[2], touch->v.mins[2] + 24.f, touch->v.maxs[2]);
        }
    }
    const float crouch = crouchTop(touch);
    if (projectile && crouch > 0.f)
    {
        top = za::min(top, touch->v.mins[2] + crouch); // no higher than his crouched box
    }
    if (width <= 0.f && top >= touch->v.maxs[2])
    {
        return false;
    }
    if (width > 0.f)
    {
        narrowBox(touch->v.mins, touch->v.maxs, width, boxMins, boxMaxs);
    }
    else
    {
        for (int i = 0; i < 3; ++i)
        {
            boxMins[i] = touch->v.mins[i];
            boxMaxs[i] = touch->v.maxs[i];
        }
    }
    boxMaxs[2] = top;
    return true;
}

// A brush model's gated blockers (treeHoles: those between it and another solid), met while it stands where they were
// found (its origin within half a unit of 0): the box (lo..hi about the move's points s, e, in the model's space) swept
// against each (an upright box: emitBox's), the trace (in the world's space) shortened when one is met first. A box
// already overlapping one (the model came back onto it) is let out of it, never held.
void gatedClip(const Brushes&   b,
               za::SizeT        sub,
               const glm::vec3& origin,
               const glm::vec3& s,
               const glm::vec3& e,
               const glm::vec3& lo,
               const glm::vec3& hi,
               trace_t&         trace)
{
    const SubModel& sm   = b.subs[sub];
    const za::U32   from = treeHoles(sm, sub);
    if (from == sm.numHoles || trace.allsolid || glm::dot(origin, origin) > 0.25f)
    {
        return;
    }
    const glm::vec3 d   = e - s;
    const float     len = glm::length(d);
    if (len < 1e-4f)
    {
        return;
    }
    for (za::U32 i = from; i < sm.numHoles; ++i)
    {
        const Brush&    br   = b.brushes[sm.firstHole + i];
        const glm::vec3 bmin = br.mins - hi, bmax = br.maxs - lo; // (where the move's point puts the box into it)
        float           enter = -1.f, leave = 1.f;
        int             axis   = -1;
        bool            inside = true, miss = false;
        for (int k = 0; k < 3 && !miss; ++k)
        {
            inside = inside && s[k] > bmin[k] && s[k] < bmax[k];
            if (za::fabs(d[k]) < 1e-6f)
            {
                miss = s[k] <= bmin[k] || s[k] >= bmax[k];
                continue;
            }
            const float ta = (bmin[k] - s[k]) / d[k], tb = (bmax[k] - s[k]) / d[k];
            const float t0 = za::min(ta, tb), t1 = za::max(ta, tb);
            if (t0 > enter)
            {
                enter = t0;
                axis  = k;
            }
            leave = za::min(leave, t1);
            miss  = enter >= leave;
        }
        if (miss || inside || axis < 0 || enter < 0.f || enter >= trace.fraction)
        {
            continue;
        }
        const float f = za::max(0.f, enter - static_cast<float>(distEpsilon) / len);
        if (f >= trace.fraction)
        {
            continue;
        }
        trace.fraction = f;
        for (int k = 0; k < 3; ++k)
        {
            trace.endpos[k]       = s[k] + d[k] * f + origin[k];
            trace.plane.normal[k] = 0.f;
        }
        trace.plane.normal[axis] = d[axis] > 0.f ? -1.f : 1.f;
        trace.plane.dist         = (d[axis] > 0.f ? -(bmin[axis] + origin[axis]) : bmax[axis] + origin[axis]);
    }
}

bool clipBSP(const edict_t* ent,
             const float*   start,
             const float*   boxMins,
             const float*   boxMaxs,
             const float*   end,
             trace_t&       trace,
             bool           rocket)
{
    if (!rocket && ent != sv.qcvm.edicts && vr_hull_brushmodels.value == 0.f)
    {
        return false; // brush models meet Quake's hull 1 (the setting off)
    }
    const int index = static_cast<int>(ent->v.modelindex);
    qmodel_t* model = index >= 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (model && brushes::isRuntime(model))
    {
        // A box made in the game (vr_brushes.cpp): its convex planes met directly (its model is made again in place
        // when it changes: never in the brushes kept here).
        const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
        if (!brushes::clipBox(model, geom::vec(start) - origin, geom::vec(boxMins), geom::vec(boxMaxs), geom::vec(end) - origin, trace))
        {
            return false;
        }
        ++vr_profcounts.hullchecks;
        for (int i = 0; i < 3; ++i)
        {
            trace.endpos[i] += origin[i];
        }
        return true;
    }
    if (!model || model->type != mod_brush || !worldBrushes(sv.worldmodel))
    {
        return false;
    }
    const int sub = subOf(built, index);
    if (sub < 0)
    {
        return false;
    }
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const glm::vec3 s = geom::vec(start) - origin;
    const glm::vec3 e = geom::vec(end) - origin;
    const glm::vec3 lo{boxMins[0], boxMins[1], boxMins[2]}, hi{boxMaxs[0], boxMaxs[1], boxMaxs[2]};
    ++vr_profcounts.hullchecks;
    if (rocket)
    {
        // Sweep solid leaves directly. Building a new expanded tree on the first shot can stall a frame.
        const SubModel& sm = built.subs[static_cast<za::SizeT>(sub)];
        trace = boxTrace(built, model->hulls[0], sm.head, s, lo, hi, e, sm.base, nullptr, nullptr, nullptr, false).trace;
        VectorAdd(trace.endpos, ent->v.origin, trace.endpos);
        return true;
    }
    const glm::vec3 centre = (lo + hi) * 0.5f;
    const Tree&     t      = treeFor(built, static_cast<za::SizeT>(sub), (hi - lo) * 0.5f, model->name);
    trace                  = treeTrace(t, t.heads[static_cast<za::SizeT>(sub)], s + centre, e + centre);
    for (int i = 0; i < 3; ++i)
    {
        trace.endpos[i] += origin[i] - centre[i];
    }
    gatedClip(*worldBrushes(sv.worldmodel), static_cast<za::SizeT>(sub), origin, s, e, lo, hi, trace);
    return true;
}

// A clipped box changes topology only when a corner crosses the portal. Trace each linear interval.
// `turned` (or null): the box is turned about the middle of mins..maxs (its bound): 9 floats its axes (columns), 3 its half size.
bool clipPortal(const edict_t* ent,
                const float*   start,
                const float*   mins,
                const float*   maxs,
                const float*   end,
                const float*   plane,
                const float*   turned,
                trace_t&       trace)
{
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const glm::vec3 a{start[0], start[1], start[2]}, b{end[0], end[1], end[2]};
    const glm::vec3 lo{mins[0], mins[1], mins[2]}, hi{maxs[0], maxs[1], maxs[2]};
    const glm::vec3 n{plane[0], plane[1], plane[2]};
    float           localPlane[4]{n.x, n.y, n.z, plane[3] - glm::dot(n, origin)};
    float           cuts[10]{0.f, 1.f};
    int             count  = 2;
    const float     travel = glm::dot(n, b - a);
    if (za::fabs(travel) > 1e-6f)
    {
        for (int c = 0; c < 8; c++)
        {
            glm::vec3 corner{(c & 1) ? hi.x : lo.x, (c & 2) ? hi.y : lo.y, (c & 4) ? hi.z : lo.z};
            if (turned)
            {
                corner = (lo + hi) * 0.5f +
                         glm::vec3{turned[0], turned[1], turned[2]} * ((c & 1) ? turned[9] : -turned[9]) +
                         glm::vec3{turned[3], turned[4], turned[5]} * ((c & 2) ? turned[10] : -turned[10]) +
                         glm::vec3{turned[6], turned[7], turned[8]} * ((c & 4) ? turned[11] : -turned[11]);
            }
            const float t = (plane[3] - glm::dot(n, a + corner)) / travel;
            if (t > 0.f && t < 1.f)
            {
                cuts[count++] = t;
            }
        }
    }
    za::quickSort(cuts, cuts + count);
    BoxTurn boxTurn{};
    if (turned)
    {
        boxTurn.axes = glm::dmat3{glm::dvec3{turned[0], turned[1], turned[2]},
                                  glm::dvec3{turned[3], turned[4], turned[5]},
                                  glm::dvec3{turned[6], turned[7], turned[8]}};
        boxTurn.half = glm::dvec3{turned[9], turned[10], turned[11]};
    }
    const BoxTurn* const turn  = turned ? &boxTurn : nullptr;
    const int            index = static_cast<int>(ent->v.modelindex);
    qmodel_t*            model = static_cast<int>(ent->v.solid) == SOLID_BSP && index >= 0 && index < MAX_MODELS
                                     ? sv.models[index]
                                     : nullptr;
    const int            sub   = model && worldBrushes(sv.worldmodel) ? subOf(built, index) : -1;
    if (model && sub < 0)
    {
        return false;
    }
    Plane box[6]{};
    Brush br{};
    br.count = 6;
    br.mins  = origin + geom::vec(ent->v.mins);
    br.maxs  = origin + geom::vec(ent->v.maxs);
    for (int i = 0; i < 6; i++)
    {
        const int axis      = i / 2;
        box[i].normal[axis] = (i & 1) ? -1.f : 1.f;
        box[i].dist         = (i & 1) ? -br.mins[axis] : br.maxs[axis];
        box[i].grows        = 1.f;
    }
    ZA_MEMSET(&trace, 0, sizeof(trace));
    trace.fraction = 1.f;
    VectorCopy(end, trace.endpos);
    for (int k = 0; k < count - 1; k++)
    {
        if (cuts[k + 1] < cuts[k] + 1e-7f && a != b)
        {
            continue;
        }
        const glm::vec3 from = glm::mix(a, b, cuts[k]), to = glm::mix(a, b, cuts[k + 1]);
        trace_t         tr{};
        tr.fraction = 1.f;
        if (model)
        {
            const SubModel& sm = built.subs[static_cast<za::SizeT>(sub)];
            tr = boxTrace(built, model->hulls[0], sm.head, from - origin, lo, hi, to - origin, sm.base, localPlane, turn)
                     .trace;
        }
        else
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
        if (k == 0)
        {
            trace.startsolid = tr.startsolid;
            trace.allsolid   = tr.allsolid;
        }
        if (tr.fraction < 1.f || (k > 0 && tr.startsolid))
        {
            const float f      = tr.startsolid ? 0.f : tr.fraction;
            trace.fraction     = cuts[k] + (cuts[k + 1] - cuts[k]) * f;
            trace.plane        = tr.plane;
            trace.ent          = const_cast<edict_t*>(ent);
            const glm::vec3 at = glm::mix(a, b, trace.fraction);
            VectorCopy(at, trace.endpos);
            return true;
        }
    }
    if (trace.startsolid)
    {
        trace.ent = const_cast<edict_t*>(ent);
    }
    return true;
}

int playerBoxFits(int seatIndex, qmodel_t* world, const glm::vec3& start, const glm::vec3& end)
{
    const float crouch = crouchTopNum(localNum(seatIndex)); // (the local player: the client's lean; the current seat's)
    if ((vr_hull_width.value <= 0.f && crouch <= 0.f) || !world || world != sv.worldmodel || !sv.active)
    {
        return -1;
    }
    if (!worldBrushes(world))
    {
        return -1;
    }
    const float     half = (vr_hull_width.value > 0.f ? widthSetting() : 32.f) * 0.5f;
    const glm::vec3 lo{-half, -half, -24.f}, hi{half, half, -24.f + (crouch > 0.f ? crouch : hull1Height(world))};
    const glm::vec3 centre = (lo + hi) * 0.5f;
    const Tree&     t      = treeFor(built, 0, (hi - lo) * 0.5f);
    const trace_t   tr     = treeTrace(t, t.heads[0], start + centre, end + centre);
    return !tr.startsolid && !tr.allsolid && tr.fraction >= 1.f;
}

bool clientPlayerTrace(qmodel_t* world, qmodel_t* model, float width, float height, const float* start, const float* end, trace_t& trace)
{
    if ((width <= 0.f && height <= 0.f) || !mapresources::isReplica(world) || !model || model->type != mod_brush ||
        model->numnodes <= 0)
    {
        return false; // (a server here keeps its own map's brushes: only a remote client's own player is predicted)
    }
    const Brushes* b = worldBrushes(world);
    if (!b)
    {
        return false;
    }
    int sub = model == world ? 0 : -1;
    for (za::SizeT i = 0; sub < 0 && i < b->subs.size(); ++i)
    {
        if (b->subs[i].clipnodes == model->hulls[0].clipnodes && b->subs[i].head == model->hulls[0].firstclipnode)
        {
            sub = static_cast<int>(i);
        }
    }
    if (sub < 0)
    {
        return false;
    }
    const float     half = width > 0.f ? za::clamp(width, minWidth, maxWidth) * 0.5f : 16.f;
    const glm::vec3 lo{-half, -half, -24.f}, hi{half, half, -24.f + (height > 0.f ? height : hull1Height(world))};
    const glm::vec3 centre = (lo + hi) * 0.5f;
    const Tree&     t      = treeFor(built, static_cast<za::SizeT>(sub), (hi - lo) * 0.5f, model->name);
    trace = treeTrace(t, t.heads[static_cast<za::SizeT>(sub)], geom::vec(start) + centre, geom::vec(end) + centre);
    for (int i = 0; i < 3; ++i)
    {
        trace.endpos[i] -= centre[i];
    }
    return true;
}

namespace
{

// updateCrouch's box: the client's crouched or lying box from his head (or his flat-screen crouch/prone input).
void updateCrouchBox(edict_t* ent, const glm::vec3& head, bool flatscreenCrouch, bool flatscreenProne)
{
    const int num = clientNum(ent);
    if (num < 1 || num >= crouchSlots)
    {
        return;
    }
    crouchEye[num]        = (ent->free || head == glm::vec3{0.f}) ? 0.f : head.z - (ent->v.origin[2] + ent->v.mins[2]);
    const bool flatscreen = !ent->free && progs::fieldFloatOr(ent, progs::fields().vr_flatscreen, 0.f) != 0.f;
    crouchFlat[num]       = flatscreen;
    crouchFlatHeld[num]   = flatscreen && flatscreenCrouch;
    crouchFlatProne[num]  = flatscreen && flatscreenProne;
    const bool flatLow    = flatscreenCrouch || flatscreenProne;
    float&     c          = crouchBox[num];
    bool&      prone      = proneNow[num];
    if (!sv.active || !sv.worldmodel || ent->free || head == glm::vec3{0.f})
    {
        c     = 0.f;
        prone = false;
        return;
    }
    // A headset player's slide (vr_slide; vr_slide.cpp): his box the flat slide's crouched one -- his eyes taken as the
    // flat slide's (slideEye) while it is on, his own head as it is; after it, up as his head asks (as from a crouch).
    const float headEye = head.z - (ent->v.origin[2] + ent->v.mins[2]);
    const float eye     = !flatscreen && slide::headsetOnServer(ent) ? za::min(headEye, slide::slideEye()) : headEye;
    // Lying down (vr_prone): his eyes under vr_prone_eye over his feet -- a headset player lying down for real, a
    // flat-screen one whose prone key (vr_flatplay.cpp) puts his eyes down there -- give the
    // proneHeight box at once (its own slot, prone; a lower box fits wherever his has). Up again: entering deep water
    // (waterlevel >= 2), his eyes 2 units over the box's top or the lying limit (proneRiseEye; a flat-screen player:
    // his prone toggle off), and only where the lowest crouched box fits -- under a ceiling lower than that he stays
    // down (as the crouch keeps its box); then the crouch below takes it from there (standing if it fits and his eyes
    // ask for it). Off (vr_prone 0) while lying: up as a crouch rises, as soon as it fits (meanwhile the lying box).
    if (prone)
    {
        float levels[maxCrouchLevels];
        crouchLevels(sv.worldmodel, levels);
        // (lieback: on the back, a headset player raising his head and shoulders to look down at his legs keeps lying
        // until his eyes pass vr_prone_back_rise_eye: proneBackRiseEye)
        proneBackUpdate(ent, num, flatscreen);
        const float riseEye = proneBack[num] ? proneBackRiseEye(sv.worldmodel, num) : proneRiseEye(sv.worldmodel);
        const bool  rise = ent->v.waterlevel >= 2 || (flatscreen && !flatscreenProne) || eye >= riseEye || !proneOn();
        if (!rise || !boxFitsAt(ent, num, levels[0]))
        {
            return; // still lying (the lying box: crouchTopNum)
        }
        prone          = false;
        proneBack[num] = false;
        c              = levels[0];
    }
    // (Not in a flat-screen slide: his eyes, sent a frame behind, sit low and a stair's step up drops them under the
    // limit for a frame -- it lay him down and ended the slide on the first step. Nor off a ledge mid-slide: no lying
    // down until the slide is over, his bug of 2026-11-10. Nor a headset's eyes coming back up from the slide's view drop,
    // vr_slide_camera: at the slide's eyes, vr_prone_eye's own height, a nod would lay him down: slide::headsetRising.)
    else if (proneOn() && eye < proneEyeLimit(sv.worldmodel) && (!flatscreen || flatscreenProne) &&
             ent->v.waterlevel < 2 && !slide::onServer(ent) && !slide::headsetRising(ent))
    {
        prone           = true;
        proneSince[num] = sv.qcvm.time;
        proneBack[num]  = false;
        float levels[maxCrouchLevels];
        crouchLevels(sv.worldmodel, levels);
        c = levels[0]; // (the crouch's slot: the box he gets up into)
        return;
    }
    // Flatscreen play (-flatscreenmode, the player's own client: vr_flatplay.cpp): his crouch is a key held (Left
    // Ctrl) and his head is let back down by vr_flat_crouch_drop, so his eyes stand at Quake's viewheight -- under
    // the tallest crouched box's top -- and he never asks to stand outright, whatever the box he is in. His key says
    // it instead (flatLow: crouch key or prone toggle), and let go he is asked the way a
    // headset player is: standing first, and the tallest crouched box that fits where he is when standing does not, else
    // the box he has. His client's view rises only as far as that box (localEyeCap), as a headset's eyes stay under it.
    if (flatscreen && !flatLow)
    {
        if (boxFitsAt(ent, num, 0.f))
        {
            c = 0.f; // the key let go: up, if his box fits standing where he is
            return;
        }
        float levels[maxCrouchLevels];
        for (int i = crouchLevels(sv.worldmodel, levels); i-- > 0;)
        {
            if (boxFitsAt(ent, num, levels[i]))
            {
                c = levels[i]; // under a low ceiling: the tallest crouched box that fits, as the rise below picks it
                return;
            }
        }
        return; // nothing fits where he is: he keeps the box he had
    }
    const float want = crouchLevelFor(sv.worldmodel, eye);
    if (flatscreen)
    {
        // The key held: the level his head is let down to. Lower always; taller (his head coming back up as the key is
        // let go, under a low ceiling) only if it fits, as for a headset player.
        if ((want > 0.f && (c <= 0.f || want <= c)) || boxFitsAt(ent, num, want))
        {
            c = want;
        }
        return;
    }
    if (want > 0.f && (c <= 0.f || want <= c))
    {
        c = want; // lower: always (a smaller box fits wherever the taller one does)
        return;
    }
    if (c <= 0.f || eye < c + crouchStandMargin)
    {
        return; // standing, or not risen clear of his box's top yet
    }
    // Taller: standing if his eyes ask for it and it fits, else the tallest crouched box that fits up to the one they
    // ask for; else he keeps his box (under a low ceiling).
    if (want <= 0.f && boxFitsAt(ent, num, 0.f))
    {
        c = 0.f;
        return;
    }
    float levels[maxCrouchLevels];
    for (int i = crouchLevels(sv.worldmodel, levels); i-- > 0;)
    {
        if (levels[i] > c && (want <= 0.f || levels[i] <= want) && boxFitsAt(ent, num, levels[i]))
        {
            c = levels[i];
            return;
        }
    }
}

// updateCrouch's hold (vr_lowceil; heightHold): after the box, a headset player lying or crouched whose eyes, with
// vr_lowceil_margin over them (and vr_lowceil_hysteresis more while held: he must get back down a little further than
// where it caught him), reach past his box's top and meet the map's ceiling over it -- the line straight up from just
// under his box's top at its middle (the room his box would rise into) -- is held. A ceiling over the box's top is room
// for his eyes up to it, wherever his box is kept low (lying in the open, propped up on his elbows: no hold). Hidden:
// his eyes behind that ceiling or a wall from his box (the line from the same point to them, with the margin over
// them). Never a flat-screen player (his view is held under his box's top: localEyeCap) nor one noclipping or standing.
void updateHold(edict_t* ent, const glm::vec3& head)
{
    const int num = clientNum(ent);
    if (num < 1 || num >= crouchSlots)
    {
        return;
    }
    int&        hold = holdKind[num];
    const float top  = crouchTopNum(num);
    const float feet = ent->v.origin[2] + ent->v.mins[2];
    holdEye[num]     = (ent->free || head == glm::vec3{0.f}) ? 0.f : head.z - feet;
    if (vr_lowceil.value == 0.f || !sv.active || !sv.worldmodel || ent->free || head == glm::vec3{0.f} ||
        crouchFlat[num] || top <= 0.f || static_cast<int>(ent->v.movetype) == MOVETYPE_NOCLIP)
    {
        hold             = 0;
        holdHidden[num]  = false;
        holdCeiling[num] = 0.f;
        return;
    }
    const float eye    = head.z - feet;
    const float margin = za::clamp(vr_lowceil_margin.value, 0.f, 16.f);
    const float reach  = eye + margin + (hold != 0 ? za::clamp(vr_lowceil_hysteresis.value, 0.f, 16.f) : 0.f);
    holdHidden[num]    = false;
    holdCeiling[num]   = 0.f;
    if (reach <= top)
    {
        hold = 0; // (within his box: room there, the box fitting)
        return;
    }
    vec3_t        from{ent->v.origin[0], ent->v.origin[1], feet + top - 1.f};
    vec3_t        up{from[0], from[1], feet + reach};
    const trace_t ceiling = SV_Move(from, vec3_origin, vec3_origin, up, MOVE_NOMONSTERS, ent);
    if (!ceiling.startsolid && !ceiling.allsolid && ceiling.fraction >= 1.f)
    {
        hold = 0;
        return;
    }
    holdCeiling[num] = ceiling.endpos[2] - feet;
    hold             = proneNow[num] ? 1 : 2;
    vec3_t        eyes{head.x, head.y, head.z + margin};
    const trace_t sight = SV_Move(from, vec3_origin, vec3_origin, eyes, MOVE_NOMONSTERS, ent);
    holdHidden[num]     = sight.startsolid || sight.allsolid || sight.fraction < 1.f;
}

} // namespace

void updateCrouch(edict_t* ent, const glm::vec3& head, bool flatscreenCrouch, bool flatscreenProne)
{
    updateCrouchBox(ent, head, flatscreenCrouch, flatscreenProne);
    updateHold(ent, head);
}

int heightHold(const edict_t* ent)
{
    const int num = clientNum(ent);
    return num >= 1 && num < crouchSlots ? holdKind[num] : 0;
}

float heldReachTop(const edict_t* ent)
{
    const int num = clientNum(ent);
    if (num < 1 || num >= crouchSlots || holdKind[num] == 0)
    {
        return 1e30f; // (not held: no limit)
    }
    return ent->v.origin[2] + ent->v.mins[2] + crouchTopNum(num);
}

LocalHold localHold(int seatIndex)
{
    LocalHold out{};
    if (!sv.active || !sv.worldmodel || svs.maxclients < 1)
    {
        return out;
    }
    const int n = localNum(seatIndex);
    if (!n)
        return out;
    out.kind    = holdKind[n];
    out.hidden  = holdHidden[n];
    out.eye     = holdEye[n];
    out.ceiling = holdCeiling[n];
    out.top     = crouchTopNum(n);
    return out;
}

bool isCrouched(const edict_t* ent)
{
    return crouchTop(ent) > 0.f;
}

bool isProne(const edict_t* ent)
{
    const int num = clientNum(ent);
    return proneOn() && num >= 1 && num < crouchSlots && proneNow[num];
}

bool proneOnBack(const edict_t* ent)
{
    const int num = clientNum(ent);
    return num >= 1 && num < crouchSlots && proneNow[num] && proneBack[num];
}

bool hasLyingBox(const edict_t* ent)
{
    const int num = clientNum(ent);
    return num >= 1 && num < crouchSlots && proneNow[num];
}

float crouchedHeight(const edict_t* ent)
{
    return crouchTop(ent);
}

int localProne(int seatIndex)
{
    if (!sv.active || !sv.worldmodel || svs.maxclients < 1)
    {
        return -1;
    }
    const int n = localNum(seatIndex);
    if (!n)
        return -1;
    return proneOn() && proneNow[n] ? 1 : 0;
}

bool localRiseFits(int seatIndex)
{
    const int n = localNum(seatIndex);
    if (!sv.active || !sv.worldmodel || !n || !proneNow[n])
    {
        return true;
    }
    progs::ServerVm vm; // (asked from the client's frame: no VM is current)
    edict_t*        ent = svs.clients[n - 1].edict;
    if (!ent || ent->free)
    {
        return true;
    }
    float levels[maxCrouchLevels];
    crouchLevels(sv.worldmodel, levels);
    return boxFitsAt(ent, n, levels[0]);
}

bool isFlat(const edict_t* ent)
{
    const int num = clientNum(ent);
    return num >= 1 && num < crouchSlots && crouchFlat[num];
}

bool flatCrouchHeld(const edict_t* ent)
{
    const int num = clientNum(ent);
    return num >= 1 && num < crouchSlots && crouchFlatHeld[num];
}

float localEyeCap(int seatIndex)
{
    // (Nothing while his crouch key holds him down: that box is the lowest one over his own lowered eyes, chosen by
    // them, so it is no ceiling to them -- capped by it, the view was dragged down a box at a time, 7 units a frame.
    // Only a box the world keeps him in after he lets go caps the view's rise.)
    const int n = localNum(seatIndex);
    if (!sv.active || !sv.worldmodel || !n || crouchFlatHeld[n] || crouchFlatProne[n])
    {
        return -1.f;
    }
    const float top = crouchTopNum(n); // (the local player, as playerBoxFits asks)
    // (Lying down, the lying box is lower than the crouch's headroom: Quake's near plane under its top, 4.)
    const float headroom = proneNow[n] ? flatProneHeadroom : flatEyeHeadroom;
    return top > 0.f ? za::max(0.f, top - headroom) : -1.f;
}

namespace
{
// Slow only below this player's own standing height. A tracked guest's head and floor are in
// the same move, so a custom floor or a jump in prediction does not change the crouch depth.
[[nodiscard]] float crouchSpeedStandTop(const edict_t* ent, int num)
{
    const auto  stance  = mpavatar::standing(num - 1);
    const float margin  = crouchSpeedStandMargin * stance.unitsPerMetre;
    const float tracked = server::remoteHeadHeight(num - 1);
    if (tracked >= 0.f)
        return crouchEye[num] + (stance.eyeHeight - tracked * stance.unitsPerMetre) - margin;
    return stance.eyeHeight + stance.floorOffset - ent->v.mins[2] - margin;
}
} // namespace

float crouchSpeedMax(edict_t* ent, float maxspeed)
{
    const int num = clientNum(ent);
    if (num < 1 || num >= crouchSlots || !sv.worldmodel)
    {
        return maxspeed;
    }
    if (holdKind[num] != 0)
    {
        return 0.f; // standing up under a low ceiling: held where he is (vr_lowceil), the ground's friction stops him
    }
    // The share his eyes ask for: none over the tallest crouched box's top, all crouchSpeedBand units under it.
    // A flat-screen player's: all while his crouch key holds him down or his box is kept crouched under a low ceiling
    // (his view held under it too: localEyeCap), none standing (crouchFlat).
    float want = 0.f;
    if (vr_crouch_speed.value != 0.f && crouchFlat[num])
    {
        want = (crouchFlatHeld[num] || crouchFlatProne[num] || crouchBox[num] > 0.f) ? 1.f : 0.f;
    }
    else if (vr_crouch_speed.value != 0.f && crouchEye[num] > 0.f)
    {
        // (pouchspeed: never over his own standing eyes less crouchSpeedStandMargin -- a shorter player's, or after a
        // floor calibration, stood under the tallest crouched box's top and was slowed standing upright.)
        float       levels[maxCrouchLevels];
        const float top = za::min(levels[crouchLevels(sv.worldmodel, levels) - 1], crouchSpeedStandTop(ent, num));
        want            = za::clamp((top - crouchEye[num]) / crouchSpeedBand, 0.f, 1.f);
    }
    float&      share = crouchSlowShare[num];
    const float step  = static_cast<float>(host_frametime) / crouchSpeedEaseTime;
    share             = want > share ? za::min(want, share + step) : za::max(want, share - step);
    // Lying down (vr_prone): the crawl, vr_prone_speed_scale of the most speed, eased in and out the same way (whatever
    // vr_crouch_speed says: crawling is never at a walk). A VR player crawling with his arms (vr_prone_crawl) has only
    // vr_prone_stick_scale of it on the stick: the arms do most of it (physics::crawlStickScale).
    float&      lying     = proneSlowShare[num];
    const float proneWant = proneOn() && proneNow[num] ? 1.f : 0.f;
    lying                 = proneWant > lying ? za::min(proneWant, lying + step) : za::max(proneWant, lying - step);
    float speed           = maxspeed;
    if (share > 0.f)
    {
        const float scaled   = maxspeed * za::clamp(vr_crouch_speed_scale.value, 0.2f, 1.f);
        const float quiet    = za::max(0.f, vr_stealth_run_speed.value * crouchSpeedQuiet);
        const float crouched = za::min(maxspeed, za::min(scaled, quiet));
        speed                = maxspeed + (crouched - maxspeed) * share;
    }
    if (lying > 0.f)
    {
        const float crawl = za::min(speed,
                                    maxspeed * za::clamp(vr_prone_speed_scale.value, 0.1f, 1.f) *
                                        physics::crawlStickScale(ent));
        speed += (crawl - speed) * lying;
    }
    // A headset's real crouch: every speed the stick asks times vr_crouch_speed_scale (eased with the share; not lying:
    // the crawl has its own), so the walk and the arm-swing sprint's base slow too (crouchStick).
    crouchStick[num] = crouchFlat[num]
                           ? 1.f
                           : 1.f + (za::clamp(vr_crouch_speed_scale.value, 0.2f, 1.f) - 1.f) * share * (1.f - lying);
    return speed;
}

float crouchStickScale(edict_t* ent)
{
    const int num = clientNum(ent);
    return num >= 1 && num < crouchSlots && crouchStick[num] > 0.f ? crouchStick[num] : 1.f;
}

} // namespace qvr::hull

// SV_AirMove (walking, in the air): crouched, the stick's most speed (vr_crouch_speed; qvr::hull::crouchSpeedMax).
extern "C" float VR_CrouchSpeedMax(edict_t* ent, float maxspeed)
{
    return qvr::hull::crouchSpeedMax(ent, maxspeed);
}

// SV_AirMove, after VR_CrouchSpeedMax: a headset's real crouch, the stick's multiplier (qvr::hull::crouchStickScale).
extern "C" float VR_CrouchStickScale(edict_t* ent)
{
    return qvr::hull::crouchStickScale(ent);
}

extern "C" int VR_HullMoveBox(edict_t* passedict, const float* mins, const float* maxs, float* boxmins, float* boxmaxs)
{
    return qvr::hull::moveBox(passedict, mins, maxs, boxmins, boxmaxs);
}

// SV_UserFriction's ledge test (double friction when the floor drops away ahead): Quake looks down 34 units from a
// point 16 ahead of the box's centre at its feet (the leading edge of its 32 box). With vr_hull_edge_probe (on), from
// the narrow box's own leading edge (half its width ahead), and a point that starts inside solid has floor under it
// (Quake called it a drop: a trace starting in solid goes nowhere). Stairs with a clip brush ramp laid over them (MG1's
// start): the feet ride the ramp at the steps' noses (Quake's box exactly on them, a narrower box, standing lower on a
// slope, under them), so that point was inside the next step: double friction every frame, walking up slowed to a
// crawl, and a jump against the steps went nowhere (archive/ROUND21.md, "Stuck on stairs, a fiend stuck on a bridge").
extern "C" int VR_HullOverDropoff(edict_t* ent, const float* origin, const float* vel, float speed)
{
    const bool fix  = qvr::vr_hull_edge_probe.value != 0.f;
    float      edge = 16.f;
    float      lo[3], hi[3];
    if (fix && qvr::hull::moveBox(ent, ent->v.mins, ent->v.maxs, lo, hi))
    {
        edge = za::min(16.f, (hi[0] - lo[0]) * 0.5f);
    }
    vec3_t start, stop;
    start[0] = stop[0] = origin[0] + vel[0] / speed * edge;
    start[1] = stop[1]  = origin[1] + vel[1] / speed * edge;
    start[2]            = origin[2] + ent->v.mins[2];
    stop[2]             = start[2] - 34.f;
    const trace_t trace = SV_Move(start, vec3_origin, vec3_origin, stop, MOVE_NOMONSTERS, ent);
    const bool    drop  = trace.fraction == 1.f && !(fix && trace.startsolid);
    if (qvr::vr_debug_walkmove.value && NUM_FOR_EDICT(ent) == 1)
    {
        Con_Printf("walkmove ledge test %.1f ahead from %.2f %.2f %.2f: %.3f%s%s: %s\n",
                   edge,
                   start[0],
                   start[1],
                   start[2],
                   trace.fraction,
                   trace.startsolid ? ", start solid" : "",
                   trace.allsolid ? ", all solid" : "",
                   drop ? "a drop (double friction)" : "floor");
    }
    return drop;
}

extern "C" int VR_RocketMoveBox(edict_t* ent, const float* mins, const float* maxs, float* boxmins, float* boxmaxs)
{
    using namespace qvr::blastcarve;
    if (!ent || static_cast<int>(ent->v.movetype) != MOVETYPE_FLYMISSILE)
    {
        return 0;
    }
    const Kind kind = kindOf(ent, false);
    if (kind != Kind::Rocket && kind != Kind::EnemyRocket && kind != Kind::AdRocket)
    {
        return 0;
    }
    // BSP geometry only. Preserve larger mod bounds and the separate combat hit tests.
    constexpr float radius = 2.f;
    for (int i = 0; i < 3; i++)
    {
        boxmins[i] = za::min(mins[i], -radius);
        boxmaxs[i] = za::max(maxs[i], radius);
    }
    return 1;
}

extern "C" int VR_HullClipBSP(edict_t*     ent,
                              const float* start,
                              const float* boxmins,
                              const float* boxmaxs,
                              const float* end,
                              trace_t*     trace,
                              int          rocket)
{
    return qvr::hull::clipBSP(ent, start, boxmins, boxmaxs, end, *trace, rocket != 0);
}

extern "C" int VR_HullClipGroup(edict_t* ent, const float* start, const float* mins, const float* maxs, const float* end, trace_t* trace)
{
    // geomoddraw: a group's pieces met through their boxes (brushes::clipBox's parts tree), not its merged hull, whose
    // chained pieces split a long trace at each plane of each (a crater's hundreds: milliseconds a trace). The box is the
    // hull's own (hull 0, 1 or 2 for the move's size, as SV_HullForEntity picks), so the pieces meet it as the hull did.
    const int index = static_cast<int>(ent->v.modelindex);
    qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!model || !qvr::brushes::isGroup(model) || ent->v.angles[0] != 0.f || ent->v.angles[1] != 0.f ||
        ent->v.angles[2] != 0.f)
    {
        return 0;
    }
    const float     width = maxs[0] - mins[0];
    const hull_t&   h     = model->hulls[width < 3.f ? 0 : width <= 32.f ? 1 : 2];
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const glm::vec3 lo = qvr::geom::vec(mins);
    const glm::vec3 hi = lo + (qvr::geom::vec(h.clip_maxs) - qvr::geom::vec(h.clip_mins));
    if (!qvr::brushes::clipBox(model, qvr::geom::vec(start) - origin, lo, hi, qvr::geom::vec(end) - origin, *trace))
    {
        return 0;
    }
    for (int i = 0; i < 3; ++i)
    {
        trace->endpos[i] += origin[i];
    }
    if (trace->fraction < 1.f || trace->startsolid)
    {
        trace->ent = ent;
    }
    return 1;
}

extern "C" int VR_HullEntBox(edict_t* passedict, const float* mins, const float* maxs, float* boxmins, float* boxmaxs)
{
    return qvr::hull::entBox(passedict, mins, maxs, boxmins, boxmaxs);
}

extern "C" int VR_HullFootprint(edict_t* ent, float* absmins, float* absmaxs)
{
    return qvr::hull::footprint(ent, absmins, absmaxs);
}

namespace
{
// How near a monster steps to a hurting field (QC .vr_monster_avoid: a togglewall that hurts), in units between boxes.
static constexpr float fieldKeepOff   = 12.f;
static constexpr int   fieldListSpace = 64;

// The largest of the per-axis gaps between box [amin, amax] and edict e's box (0 overlapping on every axis).
[[nodiscard]] float boxGap(const vec3_t amin, const vec3_t amax, const edict_t* e)
{
    float gap = 0.f;
    for (int i = 0; i < 3; i++)
    {
        gap = za::max(gap, za::max(e->v.absmin[i] - amax[i], amin[i] - e->v.absmax[i]));
    }
    return gap;
}
} // namespace

// SV_movestep: nonzero when a monster's step from `from` to `to` would bring it nearer than fieldKeepOff to a hurting
// field (his note kellbase1 2026-11-22: "an enemy behind it tries to path through it constantly and gets hit"). A step
// along it or away from it is taken, so one already near is never stuck; the chase picks another way round (SV_NewChaseDir).
extern "C" int VR_MonsterAvoidsField(edict_t* ent, const float* from, const float* to)
{
    // Voluntary land steps only. Do not prevent entering shallow water,
    // leaving water, or being shoved or falling into it.
    if (qvr::vr_enemy_liquid_damage.value &&
        (static_cast<int>(ent->v.flags) & (FL_MONSTER | FL_FLY | FL_SWIM)) == FL_MONSTER && ent->v.health > 0.f &&
        static_cast<int>(ent->v.movetype) == MOVETYPE_STEP)
    {
        const float eye = ent->v.view_ofs[2] > 0.f ? ent->v.view_ofs[2]
                                                   : ent->v.mins[2] + .75f * (ent->v.maxs[2] - ent->v.mins[2]);
        vec3_t      p{to[0], to[1], to[2] + eye};
        if (SV_PointContents(p) == CONTENTS_WATER)
        {
            p[0] = from[0];
            p[1] = from[1];
            p[2] = from[2] + eye;
            if (SV_PointContents(p) == CONTENTS_EMPTY)
                return 1;
        }
    }
    const int ofs = qvr::progs::fields().vr_monster_avoid;
    if (ofs < 0 || !(static_cast<int>(ent->v.flags) & FL_MONSTER))
    {
        return 0;
    }
    vec3_t lo, hi;
    for (int i = 0; i < 3; i++)
    {
        lo[i] = to[i] + ent->v.mins[i] - fieldKeepOff;
        hi[i] = to[i] + ent->v.maxs[i] + fieldKeepOff;
    }
    edict_t* list[fieldListSpace];
    int      count = 0;
    SV_AreaEdicts(lo, hi, list, &count, fieldListSpace);
    for (int k = 0; k < count; k++)
    {
        edict_t* e = list[k];
        if (e == ent || e->free || static_cast<int>(e->v.solid) == SOLID_NOT || qvr::progs::fieldFloat(e, ofs) <= 0.f)
        {
            continue;
        }
        vec3_t nmin, nmax, omin, omax;
        for (int i = 0; i < 3; i++)
        {
            nmin[i] = to[i] + ent->v.mins[i];
            nmax[i] = to[i] + ent->v.maxs[i];
            omin[i] = from[i] + ent->v.mins[i];
            omax[i] = from[i] + ent->v.maxs[i];
        }
        const float now = boxGap(nmin, nmax, e);
        if (now < fieldKeepOff && now < boxGap(omin, omax, e) - 0.01f)
        {
            return 1;
        }
    }
    return 0;
}

extern "C" int VR_HullTouchBox(edict_t* touch, edict_t* mover, float* boxmins, float* boxmaxs)
{
    return qvr::hull::touchBox(touch, mover, boxmins, boxmaxs);
}

// Lying down (vr_prone), the lying box's top in the world (its origin plus mins plus the box's height), else the
// absmax's: what SV_TouchLinks meets triggers, teleporters and pickups with (no trigger in the room over a vent he
// crawls through; archive/ROUND24.md, "A lower box for lying down").
extern "C" float VR_HullTouchTop(edict_t* ent)
{
    if (!qvr::hull::hasLyingBox(ent))
    {
        return ent->v.absmax[2];
    }
    return za::min(ent->v.absmax[2], ent->v.origin[2] + ent->v.mins[2] + qvr::hull::crouchTop(ent) + 1.f);
}

// SV_CheckWater's middle point (waterlevel 2): lying down, the lying box's middle, else Quake's (the box's middle): a
// lying player's head under water is under water (drowning, slime) though the standing box's middle is over it.
extern "C" float VR_HullWaistZ(edict_t* ent)
{
    if (!qvr::hull::hasLyingBox(ent))
    {
        return ent->v.origin[2] + (ent->v.mins[2] + ent->v.maxs[2]) * 0.5f;
    }
    return ent->v.origin[2] + ent->v.mins[2] + qvr::hull::crouchTop(ent) * 0.5f;
}

extern "C" int VR_HullHitBox(edict_t* touch, float* boxmins, float* boxmaxs, int projectile)
{
    return qvr::hull::hitBox(touch, boxmins, boxmaxs, projectile != 0);
}

extern "C" int VR_HullClipPortal(
    edict_t*     ent,
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    const float* plane,
    const float* turned,
    trace_t*     trace)
{
    return qvr::hull::clipPortal(ent, start, mins, maxs, end, plane, turned, *trace);
}
