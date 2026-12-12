// vr_carveislands.cpp -- see vr_carveislands.hpp.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "bspfile.h"
#include "gl_model.h"
#include "strl_fn.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_carveislands.hpp"

namespace qvr::carveislands
{
namespace
{

constexpr double borderSlack  = 0.05;  // a piece this near the box's border reaches it (the merge's touch)
constexpr double facingDist   = 0.02;  // two faces on one plane (the merge's measure)
constexpr double contactArea  = 0.01;  // their common part's least area (an edge or a corner shared: no hold)
constexpr double probeOut     = 0.125; // the world's probe: this far out of an axial face
constexpr double sliverVolume = 1.0; // an island under this (units cubed) goes even if nothing shows the carve made it
// ... at the face's middle, and toward each corner and each side's middle at these shares of the way
constexpr double probeShares[2] = {0.9, 0.5};

// A node of the search: a piece as the cut leaves it, or (after the pieces) a part the cut took: a chunk's part
// inside the shape.
struct Node
{
    const brushes::Brush* brush{nullptr};
    glm::dvec3            lo{0.0}, hi{0.0};
};

// A node's polygons (its faces with area), made at its first use.
struct Shape
{
    bool                   made{false};
    za::Vector<glm::dvec3> points;
    za::Vector<int>        face;  // per polygon: its face
    za::Vector<int>        first; // per polygon: its first point; one more at the end
};

enum class Mark : za::U8
{
    Unseen,
    Group,  // the group being followed
    Held,   // (a group that reached something held: all of it seen so far)
    Island, // (a group that ended without)
};

struct Solve
{
    za::Vector<Piece>&     pieces;
    const World&           w;
    za::Vector<Node>       nodes; // the pieces, then the parts taken
    za::Vector<Shape>      shapes;
    za::Vector<Mark>       marks;   // (the pieces')
    za::Vector<glm::dvec3> a, b;    // (a polygon being cut)
    za::Vector<za::SizeT>  group;   // (the group being followed)
    za::Vector<za::SizeT>  islands; // every island's pieces, an island after the other ...
    za::Vector<za::SizeT>  ends;    // ... each one's end in it
};

const Shape& shapeOf(Solve& s, za::SizeT i)
{
    Shape& sh = s.shapes[i];
    if (!sh.made)
    {
        sh.made = true;
        brushes::forEachPolygon(*s.nodes[i].brush,
                                [&sh](int face, const glm::dvec3* pts, int cnt)
        {
            sh.face.pushBack(face);
            sh.first.pushBack(static_cast<int>(sh.points.size()));
            for (int k = 0; k < cnt; ++k)
            {
                sh.points.pushBack(pts[k]);
            }
        });
        sh.first.pushBack(static_cast<int>(sh.points.size()));
    }
    return sh;
}

[[nodiscard]] double areaOf(const glm::dvec3* pts, za::SizeT cnt)
{
    glm::dvec3 sum{0.0};
    for (za::SizeT k = 2; k < cnt; ++k)
    {
        sum += glm::cross(pts[k - 1] - pts[0], pts[k] - pts[0]);
    }
    return glm::length(sum) * 0.5;
}

// `in` (convex) cut by the plane, the part where dot(p, n) <= d kept, into `out`.
void clip(const za::Vector<glm::dvec3>& in, const glm::dvec3& n, double d, za::Vector<glm::dvec3>& out)
{
    out.clear();
    const za::SizeT cnt = in.size();
    for (za::SizeT i = 0; i < cnt; ++i)
    {
        const glm::dvec3& p  = in[i];
        const glm::dvec3& q  = in[i + 1 == cnt ? 0 : i + 1];
        const double      dp = glm::dot(n, p) - d, dq = glm::dot(n, q) - d;
        if (dp <= 0.0)
        {
            out.pushBack(p);
        }
        if ((dp < 0.0 && dq > 0.0) || (dp > 0.0 && dq < 0.0))
        {
            out.pushBack(p + (q - p) * (dp / (dp - dq)));
        }
    }
}

// Whether nodes i and j hold each other: a face of each on one plane, facing, their common part with area. The lower
// one's polygon cut by the other's planes, so that it is the same asked either way.
[[nodiscard]] bool touch(Solve& s, za::SizeT i, za::SizeT j)
{
    if (i > j)
    {
        const za::SizeT t = i;
        i                 = j;
        j                 = t;
    }
    const Node& na = s.nodes[i];
    const Node& nb = s.nodes[j];
    if (na.lo.x > nb.hi.x + borderSlack || nb.lo.x > na.hi.x + borderSlack || na.lo.y > nb.hi.y + borderSlack ||
        nb.lo.y > na.hi.y + borderSlack || na.lo.z > nb.hi.z + borderSlack || nb.lo.z > na.hi.z + borderSlack)
    {
        return false;
    }
    const za::Vector<brushes::Face>& fa = na.brush->faces;
    const za::Vector<brushes::Face>& fb = nb.brush->faces;
    for (za::SizeT x = 0; x < fa.size(); ++x)
    {
        for (za::SizeT y = 0; y < fb.size(); ++y)
        {
            if (glm::dot(fa[x].normal, fb[y].normal) >= -1.0 + 1e-6 || za::fabs(fa[x].dist + fb[y].dist) >= facingDist)
            {
                continue;
            }
            const Shape& sh = shapeOf(s, i);
            for (za::SizeT k = 0; k < sh.face.size(); ++k)
            {
                if (sh.face[k] != static_cast<int>(x))
                {
                    continue;
                }
                s.a.clear();
                for (int p = sh.first[k]; p < sh.first[k + 1]; ++p)
                {
                    s.a.pushBack(sh.points[static_cast<za::SizeT>(p)]);
                }
                for (za::SizeT c = 0; c < fb.size() && s.a.size() >= 3; ++c)
                {
                    if (c != y)
                    {
                        clip(s.a, fb[c].normal, fb[c].dist, s.b);
                        s.a.swap(s.b);
                    }
                }
                if (s.a.size() >= 3 && areaOf(s.a.data(), s.a.size()) > contactArea)
                {
                    return true;
                }
                break;
            }
        }
    }
    return false;
}

// Whether `p` is in the world not promoted: solid in the map as compiled and in no promoted box (every breakable or
// bedrock brush in a box is its pieces there), or the sky's (never promoted).
[[nodiscard]] bool worldAt(const World& w, const glm::dvec3& p)
{
    float     q[3]     = {static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    const int contents = Mod_PointInLeaf(q, w.model)->contents;
    if (contents == CONTENTS_SKY)
    {
        return true;
    }
    if (contents != CONTENTS_SOLID)
    {
        return false;
    }
    for (za::SizeT k = 0; k + 1 < w.boxes.size(); k += 2)
    {
        const glm::dvec3& lo = w.boxes[k];
        const glm::dvec3& hi = w.boxes[k + 1];
        if (p.x >= lo.x && p.x <= hi.x && p.y >= lo.y && p.y <= hi.y && p.z >= lo.z && p.z <= hi.z)
        {
            return false;
        }
    }
    return true;
}

// Whether piece i is against the world not promoted: a promoted box's side is axial, so only its axial faces are
// probed, just out of each.
[[nodiscard]] bool heldByWorld(Solve& s, za::SizeT i)
{
    const Shape&                     sh    = shapeOf(s, i);
    const za::Vector<brushes::Face>& faces = s.nodes[i].brush->faces;
    for (za::SizeT k = 0; k < sh.face.size(); ++k)
    {
        const glm::dvec3& n = faces[static_cast<za::SizeT>(sh.face[k])].normal;
        if (za::fabs(n.x) < 1.0 - 1e-9 && za::fabs(n.y) < 1.0 - 1e-9 && za::fabs(n.z) < 1.0 - 1e-9)
        {
            continue;
        }
        const glm::dvec3* pts = sh.points.data() + sh.first[k];
        const int         cnt = sh.first[k + 1] - sh.first[k];
        glm::dvec3        mid{0.0};
        for (int p = 0; p < cnt; ++p)
        {
            mid += pts[p];
        }
        mid /= static_cast<double>(cnt);
        const glm::dvec3 out = n * probeOut;
        if (worldAt(s.w, mid + out))
        {
            return true;
        }
        for (int p = 0; p < cnt; ++p)
        {
            const glm::dvec3 corner = pts[p] - mid;
            const glm::dvec3 side   = (pts[p] + pts[p + 1 == cnt ? 0 : p + 1]) * 0.5 - mid;
            for (const double share : probeShares)
            {
                if (worldAt(s.w, mid + corner * share + out) || worldAt(s.w, mid + side * share + out))
                {
                    return true;
                }
            }
        }
    }
    return false;
}

// Whether piece i is held by what it is or where it lies: not the breakable world's, or at the box's border.
[[nodiscard]] bool heldByPlace(const Solve& s, za::SizeT i)
{
    const Node& p = s.nodes[i];
    return p.brush->group != geomod::worldGroup || p.lo.x <= s.w.lo.x + borderSlack ||
           p.lo.y <= s.w.lo.y + borderSlack || p.lo.z <= s.w.lo.z + borderSlack || p.hi.x >= s.w.hi.x - borderSlack ||
           p.hi.y >= s.w.hi.y - borderSlack || p.hi.z >= s.w.hi.z - borderSlack;
}

// The pieces `seed` (not seen yet) holds to, followed until one is held (all of them seen so far marked so) or to
// their end: an island, kept.
void follow(Solve& s, za::SizeT seed)
{
    const za::SizeT pieces = s.pieces.size();
    s.group.clear();
    s.group.pushBack(seed);
    s.marks[seed] = Mark::Group;
    bool held     = false;
    for (za::SizeT head = 0; head < s.group.size() && !held; ++head)
    {
        const za::SizeT i = s.group[head];
        held              = heldByPlace(s, i) || heldByWorld(s, i);
        for (za::SizeT j = 0; j < pieces && !held; ++j)
        {
            // (an island's pieces touch nothing but each other: it was followed to its end)
            if (s.marks[j] == Mark::Group || s.marks[j] == Mark::Island || !touch(s, i, j))
            {
                continue;
            }
            if (s.marks[j] == Mark::Held || heldByPlace(s, j))
            {
                held = true;
            }
            else
            {
                s.marks[j] = Mark::Group;
                s.group.pushBack(j);
            }
        }
    }
    for (const za::SizeT i : s.group)
    {
        s.marks[i] = held ? Mark::Held : Mark::Island;
    }
    if (!held)
    {
        for (const za::SizeT i : s.group)
        {
            s.islands.pushBack(i);
        }
        s.ends.pushBack(s.islands.size());
    }
}

// Piece i's volume, middle and biggest face's texture, into it.
void measure(Solve& s, za::SizeT i)
{
    const Shape& sh   = shapeOf(s, i);
    Piece&       p    = s.pieces[i];
    double       best = -1.0;
    p.volume          = 0.0;
    p.centre          = (p.lo + p.hi) * 0.5;
    for (za::SizeT k = 0; k < sh.face.size(); ++k)
    {
        const brushes::Face& f    = p.brush->faces[static_cast<za::SizeT>(sh.face[k])];
        const glm::dvec3*    pts  = sh.points.data() + sh.first[k];
        const double         area = areaOf(pts, static_cast<za::SizeT>(sh.first[k + 1] - sh.first[k]));
        // (each face's pyramid from the piece's middle: the heights small, whatever the piece's place in the map)
        p.volume += area * (f.dist - glm::dot(f.normal, p.centre)) / 3.0;
        if (area > best && f.texture[0])
        {
            best = area;
            q_strlcpy(p.texture, f.texture, sizeof(p.texture));
        }
    }
}

// Sets of nodes joined (each node's set's root).
[[nodiscard]] za::SizeT rootOf(za::Vector<za::SizeT>& up, za::SizeT i)
{
    while (up[i] != i)
    {
        up[i] = up[up[i]];
        i     = up[i];
    }
    return i;
}
void join(za::Vector<za::SizeT>& up, za::SizeT i, za::SizeT j)
{
    up[rootOf(up, i)] = rootOf(up, j);
}

} // namespace

void snapshot(const glm::dvec3& lo, const glm::dvec3& hi, World& out)
{
    out.model = hull::carvedWorldModel();
    out.lo    = lo;
    out.hi    = hi;
    out.boxes.clear();
    const za::Vector<glm::dvec3>& all = geomod::boxList();
    for (za::SizeT k = 0; k + 1 < all.size(); k += 2)
    {
        // (a probe is at most probeOut past a piece in the box)
        if (all[k].x <= hi.x + 1.0 && all[k + 1].x >= lo.x - 1.0 && all[k].y <= hi.y + 1.0 &&
            all[k + 1].y >= lo.y - 1.0 && all[k].z <= hi.z + 1.0 && all[k + 1].z >= lo.z - 1.0)
        {
            out.boxes.pushBack(all[k]);
            out.boxes.pushBack(all[k + 1]);
        }
    }
}

Found find(za::Vector<Piece>&                    pieces,
           const za::Vector<brushes::Brush>&     chunks,
           const za::Vector<deform::FacetPlane>& facets,
           const za::Vector<int>&                chunkPairs,
           const World&                          w,
           double                                maxVolume)
{
    Found found;
    if (!w.model || pieces.empty())
    {
        return found;
    }
    Solve s{pieces, w, {}, {}, {}, {}, {}, {}, {}, {}};
    for (const Piece& p : pieces)
    {
        s.nodes.pushBack(Node{p.brush, p.lo, p.hi});
    }
    s.shapes.resize(pieces.size());
    s.marks.resize(pieces.size(), Mark::Unseen);
    // What hangs in the air now, round the hole.
    for (za::SizeT i = 0; i < pieces.size(); ++i)
    {
        if (pieces[i].seed && s.marks[i] == Mark::Unseen)
        {
            follow(s, i);
        }
    }
    if (s.ends.empty())
    {
        return found; // (as a rule)
    }
    // What made it so. The world before the cut is the pieces and the parts the cut took (each chunk's part inside the
    // shape): an island goes if, through those parts, it held to something held -- or to an island too big to go.
    za::Vector<brushes::Brush> parts;
    za::Vector<za::SizeT>      partOf; // per chunk: its part's node (0: none)
    parts.reserve(chunks.size());
    for (const brushes::Brush& chunk : chunks)
    {
        partOf.pushBack(0);
        if (chunk.group != geomod::worldGroup)
        {
            continue; // (left whole by the cut -- the bedrock, a core -- or no world's: nothing of it taken, or held)
        }
        partOf.back() = s.nodes.size();
        brushes::Brush part;
        part.faces = chunk.faces;
        for (const deform::FacetPlane& f : facets)
        {
            brushes::Face face;
            face.normal = f.n;
            face.dist   = f.d;
            part.faces.pushBack(face);
        }
        parts.pushBack(ZA_MOVE(part));
        s.nodes.pushBack(Node{&parts.back(), glm::dvec3{1e30}, glm::dvec3{-1e30}});
        s.shapes.pushBack(Shape{});
        const Shape& sh = shapeOf(s, s.nodes.size() - 1);
        Node&        n  = s.nodes.back();
        for (const glm::dvec3& p : sh.points)
        {
            n.lo = glm::min(n.lo, p);
            n.hi = glm::max(n.hi, p);
        }
    }
    const za::SizeT       held = s.nodes.size(); // (the set of what is held)
    za::Vector<za::SizeT> up;
    for (za::SizeT i = 0; i <= held; ++i)
    {
        up.pushBack(i);
    }
    // A piece that is a part of a chunk was one with what the cut took of it (a chunk is convex): no contact to find,
    // however thin the piece (a sliver's faces against the hole have next to no area).
    const auto part = [&partOf](int chunk)
    { return chunk >= 0 && static_cast<za::SizeT>(chunk) < partOf.size() ? partOf[static_cast<za::SizeT>(chunk)] : 0; };
    for (za::SizeT j = 0; j < pieces.size(); ++j)
    {
        if (const za::SizeT p = part(pieces[j].chunk); p != 0)
        {
            if (s.marks[j] == Mark::Unseen)
            {
                follow(s, j);
            }
            join(up, p, s.marks[j] == Mark::Held ? held : j);
        }
    }
    // (two chunks with a part each in one merged piece: one with each other through it)
    for (za::SizeT k = 0; k + 1 < chunkPairs.size(); k += 2)
    {
        if (part(chunkPairs[k]) != 0 && part(chunkPairs[k + 1]) != 0)
        {
            join(up, part(chunkPairs[k]), part(chunkPairs[k + 1]));
        }
    }
    for (za::SizeT i = pieces.size(); i < held; ++i)
    {
        for (za::SizeT j = 0; j < held; ++j)
        {
            if (j == i || (j >= pieces.size() && j < i) || !touch(s, i, j))
            {
                continue;
            }
            if (j >= pieces.size())
            {
                join(up, i, j);
                continue;
            }
            if (s.marks[j] == Mark::Unseen)
            {
                follow(s, j); // (a piece at the hole that the cut did not make)
            }
            join(up, i, s.marks[j] == Mark::Held ? held : j);
        }
    }
    za::Vector<double> volumes;
    za::SizeT          from = 0;
    for (const za::SizeT end : s.ends)
    {
        double volume = 0.0;
        for (za::SizeT k = from; k < end; ++k)
        {
            measure(s, s.islands[k]);
            volume += pieces[s.islands[k]].volume;
            join(up, s.islands[k], s.islands[from]);
        }
        volumes.pushBack(volume);
        if (volume > maxVolume)
        {
            join(up, s.islands[from], held);
        }
        from = end;
    }
    from = 0;
    for (za::SizeT n = 0; n < s.ends.size(); ++n)
    {
        // (a sliver goes whatever held it: a flake whose hold was under contactArea reaches nothing through the parts)
        const bool goes = volumes[n] <= maxVolume &&
                          (volumes[n] < sliverVolume || rootOf(up, s.islands[from]) == rootOf(up, held));
        found.notes.pushBack(
            Found::Note{volumes[n], static_cast<int>(s.ends[n] - from), goes, pieces[s.islands[from]].centre});
        if (!goes)
        {
            ++found.left; // (too big to go, or it hung in the air before the carve)
        }
        else
        {
            for (za::SizeT k = from; k < s.ends[n]; ++k)
            {
                pieces[s.islands[k]].island = static_cast<int>(found.volumes.size());
                ++found.pieces;
            }
            found.volumes.pushBack(volumes[n]);
        }
        from = s.ends[n];
    }
    return found;
}

} // namespace qvr::carveislands
