// vr_carveislands.cpp -- see vr_carveislands.hpp.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "console.h"
#include "bspfile.h"
#include "gl_model.h"
#include "sys.h"
#include "strl_fn.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_carveislands.hpp"

namespace qvr::carveislands
{
namespace
{

constexpr double boundsSlack = 0.05;  // two pieces whose bounds are this near may touch (the merge's touch)
constexpr double facingDist  = 0.02;  // two faces on one plane (the merge's measure)
constexpr double contactArea = 0.01;  // their common part's least area (an edge or a corner shared: no hold)
constexpr double probeOut    = 0.125; // the world's probe: this far out of an axial face
// ... at the face's middle, and toward each corner and each side's middle at these shares of the way
constexpr double probeShares[2] = {0.9, 0.5};
// A contact of this area (square units) carries whatever is on it. Less is a hair: it carries its share of the piece
// (hairShare of the volume's two thirds power: a cube's, of a face's area), up to hairVolume; a bigger one any hair
// carries (a lamp on its chain).
constexpr double firmArea   = 1.0;
constexpr double hairShare  = 0.05;
constexpr double hairVolume = 1024.0;
// An island is a remnant when the map as compiled had this many times its volume in one there, and what the map's
// author hung there himself when not.
constexpr double remnantOf  = 4.0;
constexpr double asBuiltOut = 1.0 / 16.0; // (a compiled brush's neighbours: this far out of its faces)

// A node's polygons (its faces with area), made at its first use.
struct Shape
{
    bool                   made{false};
    za::Vector<glm::dvec3> points;
    za::Vector<int>        face;  // per polygon: its face
    za::Vector<int>        first; // per polygon: its first point; one more at the end
};

struct Solve
{
    za::Vector<Piece>&     pieces;
    const World&           w;
    za::Vector<Shape>      shapes;
    za::Vector<glm::dvec3> a, b; // (a polygon being cut)
};

const Shape& shapeOf(Solve& s, za::SizeT i)
{
    Shape& sh = s.shapes[i];
    if (!sh.made)
    {
        sh.made = true;
        brushes::forEachPolygon(*s.pieces[i].brush,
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

// How much pieces i and j hold each other by: the common part's area of two faces, one of each, on one plane and facing
// (0: none past contactArea). The lower one's polygon cut by the other's planes, so that it is the same asked either way.
[[nodiscard]] double contact(Solve& s, za::SizeT i, za::SizeT j)
{
    if (i > j)
    {
        const za::SizeT t = i;
        i                 = j;
        j                 = t;
    }
    const Piece& na = s.pieces[i];
    const Piece& nb = s.pieces[j];
    if (na.lo.x > nb.hi.x + boundsSlack || nb.lo.x > na.hi.x + boundsSlack || na.lo.y > nb.hi.y + boundsSlack ||
        nb.lo.y > na.hi.y + boundsSlack || na.lo.z > nb.hi.z + boundsSlack || nb.lo.z > na.hi.z + boundsSlack)
    {
        return 0.0;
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
                if (const double area = s.a.size() >= 3 ? areaOf(s.a.data(), s.a.size()) : 0.0; area > contactArea)
                {
                    return area;
                }
                break;
            }
        }
    }
    return 0.0;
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

// How much piece i is held by the world not promoted: a promoted box's side is axial, so only its axial faces are
// probed, just out of each (the areas of those against it).
[[nodiscard]] double worldContact(Solve& s, za::SizeT i)
{
    double                           held  = 0.0;
    const Shape&                     sh    = shapeOf(s, i);
    const za::Vector<brushes::Face>& faces = s.pieces[i].brush->faces;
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
        const glm::dvec3 out     = n * probeOut;
        bool             against = worldAt(s.w, mid + out);
        for (int p = 0; p < cnt && !against; ++p)
        {
            const glm::dvec3 corner = pts[p] - mid;
            const glm::dvec3 side   = (pts[p] + pts[p + 1 == cnt ? 0 : p + 1]) * 0.5 - mid;
            for (const double share : probeShares)
            {
                against = against || worldAt(s.w, mid + corner * share + out) || worldAt(s.w, mid + side * share + out);
            }
        }
        held += against ? areaOf(pts, static_cast<za::SizeT>(cnt)) : 0.0;
    }
    return held;
}

// Whether piece i is held by what it is, not the breakable world's, or taken for held: not all its neighbours listed.
[[nodiscard]] bool heldByPlace(const Solve& s, za::SizeT i)
{
    return s.pieces[i].open || s.pieces[i].brush->group != geomod::worldGroup;
}

// Piece i's volume, middle and biggest face's texture, into it.
void measure(Solve& s, za::SizeT i)
{
    const Shape& sh   = shapeOf(s, i);
    Piece&       p    = s.pieces[i];
    double       best = -1.0;
    p.volume          = 0.0;
    p.centre          = glm::dvec3{0.0};
    for (const glm::dvec3& q : sh.points)
    {
        p.centre += q / static_cast<double>(sh.points.size()); // (inside it: it is convex)
    }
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

// Sets of pieces joined (each one's set's root).
[[nodiscard]] za::SizeT rootOf(za::Vector<za::SizeT>& up, za::SizeT i)
{
    while (up[i] != i)
    {
        up[i] = up[up[i]];
        i     = up[i];
    }
    return i;
}

// Whether `pieces` (an island of `volume`) are what the map's author hung there himself: the solid of the map as
// compiled at them, followed through its brushes' faces, ends before it is remnantOf times theirs. What was held, or a
// part of something bigger, is much more at its first brush or two. (Any thread: the compiled map's brushes, built.)
[[nodiscard]] bool hungAsBuilt(const za::Vector<const Piece*>& pieces, double volume)
{
    za::Vector<int> seen;
    bool            held = false; // (against the sky, or at the map's outside)
    const auto      see  = [&](int contents, int brush)
    {
        held = held || contents == CONTENTS_SKY;
        for (const int k : seen)
        {
            if (k == brush)
            {
                return;
            }
        }
        if (brush >= 0)
        {
            seen.pushBack(brush);
        }
    };
    for (const Piece* p : pieces)
    {
        int       contents = CONTENTS_EMPTY;
        const int brush    = hull::worldSolidAt(p->centre, contents);
        see(contents, brush);
    }
    if (seen.empty())
    {
        return false;
    }
    glm::dvec3 mapLo{}, mapHi{};
    hull::worldSolidBox(mapLo, mapHi);
    double                 whole = 0.0;
    za::Vector<glm::dvec3> out;
    for (za::SizeT head = 0; head < seen.size() && !held && whole < volume * remnantOf; ++head)
    {
        int        contents = 0;
        glm::dvec3 lo{}, hi{};
        (void)hull::worldSolidBounds(seen[head], lo, hi);
        const glm::dvec3 mid = (lo + hi) * 0.5;
        held = lo.x <= mapLo.x + 1.0 || lo.y <= mapLo.y + 1.0 || lo.z <= mapLo.z + 1.0 || hi.x >= mapHi.x - 1.0 ||
               hi.y >= mapHi.y - 1.0 || hi.z >= mapHi.z - 1.0;
        (void)hull::worldSolid(seen[head],
                               contents,
                               lo,
                               hi,
                               [&](const glm::dvec3& n, double d, const glm::dvec3* pts, int cnt)
        {
            whole += areaOf(pts, static_cast<za::SizeT>(cnt)) * (d - glm::dot(n, mid)) / 3.0;
            out.clear();
            for (int k = 0; k < cnt; ++k)
            {
                out.pushBack(pts[k] + n * asBuiltOut);
            }
            hull::worldLeavesOn(out.data(),
                                cnt,
                                [&](int leaf, int brush, const glm::dvec3* part, int count)
            {
                if (areaOf(part, static_cast<za::SizeT>(count)) > contactArea)
                {
                    see(leaf, brush);
                }
            });
        });
    }
    return !held && whole < volume * remnantOf;
}

// Whether contacts of `area` in all carry pieces of `volume`.
[[nodiscard]] bool carries(double area, double volume)
{
    return area >= firmArea ||
           (area > 0.0 &&
            (volume > hairVolume || area * area * area >= hairShare * hairShare * hairShare * volume * volume));
}

} // namespace

void snapshot(const glm::dvec3& lo, const glm::dvec3& hi, World& out)
{
    out.model = hull::carvedWorldModel();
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

void contacts(za::Vector<Piece>& pieces, const World& w, za::Vector<Contact>& out)
{
    out.clear();
    Solve s{pieces, w, {}, {}, {}};
    s.shapes.resize(pieces.size());
    for (za::SizeT i = 0; i < pieces.size(); ++i)
    {
        measure(s, i);
        if (heldByPlace(s, i))
        {
            out.pushBack(Contact{static_cast<int>(i), -1, firmArea});
        }
        else if (const double area = worldContact(s, i); area > 0.0)
        {
            out.pushBack(Contact{static_cast<int>(i), -1, area});
        }
        for (za::SizeT j = i + 1; j < pieces.size(); ++j)
        {
            if (const double area = contact(s, i, j); area > 0.0)
            {
                out.pushBack(Contact{static_cast<int>(i), static_cast<int>(j), area});
            }
        }
    }
}

Found find(za::Vector<Piece>& pieces, const World& w, double maxVolume)
{
    Found found;
    if (!w.model || pieces.empty())
    {
        return found;
    }
    Solve s{pieces, w, {}, {}, {}};
    s.shapes.resize(pieces.size());
    // What stands: from the pieces held by what they are or where they lie, through every firm contact. `rest`: the
    // others, each with the area of its hairs to what stands (`hold`).
    za::Vector<za::SizeT> stands, rest;
    za::Vector<double>    hold(pieces.size(), 0.0);
    for (za::SizeT i = 0; i < pieces.size(); ++i)
    {
        (heldByPlace(s, i) ? stands : rest).pushBack(i);
    }
    za::SizeT  head   = 0;
    const auto spread = [&]
    {
        for (; head < stands.size() && !rest.empty(); ++head)
        {
            const za::SizeT i    = stands[head];
            za::SizeT       kept = 0;
            for (const za::SizeT j : rest)
            {
                const double area = contact(s, i, j);
                if (area >= firmArea)
                {
                    stands.pushBack(j);
                    continue;
                }
                hold[j] += area;
                rest[kept++] = j;
            }
            rest.resize(kept);
        }
    };
    spread();
    // ... then from those against the world not promoted (each probed once, and only if nothing else holds it).
    za::Vector<za::U8> probed(pieces.size(), 0);
    for (za::SizeT k = 0; k < rest.size();)
    {
        const za::SizeT i = rest[k];
        if (probed[i])
        {
            ++k;
            continue;
        }
        probed[i]         = 1;
        const double area = worldContact(s, i);
        hold[i] += area;
        if (area >= firmArea)
        {
            rest.erase(rest.begin() + k);
            stands.pushBack(i);
            spread();
            k = 0;
        }
    }
    if (rest.empty())
    {
        return found; // (as a rule)
    }
    // The rest in groups by their firm contacts: a group stands if its hairs carry it (and may then carry others).
    const za::SizeT n = rest.size();
    struct Hair
    {
        za::SizeT x, y;
        double    area;
    };
    za::Vector<Hair>      hairs; // (among them)
    za::Vector<za::SizeT> up;
    for (za::SizeT x = 0; x < n; ++x)
    {
        measure(s, rest[x]);
        up.pushBack(x);
    }
    for (za::SizeT x = 0; x < n; ++x)
    {
        for (za::SizeT y = x + 1; y < n; ++y)
        {
            const double area = contact(s, rest[x], rest[y]);
            if (area >= firmArea)
            {
                up[rootOf(up, y)] = rootOf(up, x);
            }
            else if (area > 0.0)
            {
                hairs.pushBack(Hair{x, y, area});
            }
        }
    }
    za::Vector<za::U8> standing(n, 0); // [a group's root]
    za::Vector<double> areas, volumes; // [a group's root]: its hairs' to what stands, its volume
    for (bool again = true; again;)
    {
        again = false;
        areas.clear();
        volumes.clear();
        areas.resize(n, 0.0);
        volumes.resize(n, 0.0);
        for (za::SizeT x = 0; x < n; ++x)
        {
            const za::SizeT r = rootOf(up, x);
            areas[r] += hold[rest[x]];
            volumes[r] += pieces[rest[x]].volume;
        }
        for (const Hair& h : hairs)
        {
            const za::SizeT x = rootOf(up, h.x), y = rootOf(up, h.y);
            areas[x] += x != y && standing[y] ? h.area : 0.0;
            areas[y] += x != y && standing[x] ? h.area : 0.0;
        }
        for (za::SizeT r = 0; r < n; ++r)
        {
            if (rootOf(up, r) == r && !standing[r] && carries(areas[r], volumes[r]))
            {
                standing[r] = 1;
                again       = true;
            }
        }
    }
    // What is left hangs in the air: an island each, with all it holds to.
    for (const Hair& h : hairs)
    {
        const za::SizeT x = rootOf(up, h.x), y = rootOf(up, h.y);
        if (!standing[x] && !standing[y])
        {
            up[y] = x;
        }
    }
    za::Vector<const Piece*> island;
    for (za::SizeT r = 0; r < n; ++r)
    {
        if (rootOf(up, r) != r || standing[r])
        {
            continue;
        }
        island.clear();
        double volume = 0.0;
        for (za::SizeT x = 0; x < n; ++x)
        {
            if (rootOf(up, x) == r)
            {
                island.pushBack(&pieces[rest[x]]);
                volume += pieces[rest[x]].volume;
            }
        }
        const bool goes = volume <= maxVolume && !hungAsBuilt(island, volume);
        found.notes.pushBack(Found::Note{volume, static_cast<int>(island.size()), goes, island[0]->centre});
        if (!goes)
        {
            ++found.left; // (too big to go, or the map's author hung it there)
            continue;
        }
        for (za::SizeT x = 0; x < n; ++x)
        {
            if (rootOf(up, x) == r)
            {
                pieces[rest[x]].island = static_cast<int>(found.volumes.size());
                ++found.pieces;
            }
        }
        found.volumes.pushBack(volume);
    }
    return found;
}

Found findAll(double maxVolume, za::Vector<int>& gone)
{
    za::Vector<Piece> pieces;
    za::Vector<int>   ids;
    brushes::forEach([&](const brushes::Brush& b)
    {
        Piece p;
        if (geomod::isWorldPiece(b.group) && brushes::bounds(b, p.lo, p.hi))
        {
            ids.pushBack(b.id);
            pieces.pushBack(p);
        }
    });
    for (za::SizeT k = 0; k < pieces.size(); ++k)
    {
        pieces[k].brush = brushes::find(ids[k]);
    }
    World w;
    snapshot(glm::dvec3{-1e6}, glm::dvec3{1e6}, w); // (every piece listed: none open)
    Found found = find(pieces, w, maxVolume);
    gone.clear();
    for (za::SizeT k = 0; k < pieces.size(); ++k)
    {
        if (pieces[k].island >= 0)
        {
            gone.pushBack(ids[k]);
        }
    }
    return found;
}

int dropLoaded(double maxVolume)
{
    if (maxVolume <= 0.0 || geomod::boxList().empty())
    {
        return 0;
    }
    za::Vector<int> gone;
    const double    t0    = Sys_DoubleTime();
    const Found     found = findAll(maxVolume, gone);
    const double    ms    = (Sys_DoubleTime() - t0) * 1000.0;
    if (!gone.empty())
    {
        const brushes::GroupBatch batch;
        for (const int id : gone)
        {
            (void)brushes::remove(id);
        }
    }
    Con_DPrintf(
        "carveislands: the loaded game's carved pieces (%d left): %d hanging in the air taken (%d pieces), %d "
        "stay; searched in %.1f ms\n",
        brushes::count(),
        static_cast<int>(found.volumes.size()),
        found.pieces,
        found.left,
        ms);
    return found.pieces;
}

} // namespace qvr::carveislands
