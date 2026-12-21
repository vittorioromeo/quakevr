// Map-dependent support queries and save restoration. The host and replica replay
// use the same solve and check the original BSP only for candidate islands.
#include "q_types.h"
#include <glm/geometric.hpp>
#include "common.h"
#include "console.h"
#include "bspfile.h"
#include "sys.h"
#include "vr_carveislands_solver.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"

namespace qvr::carveislands
{
namespace
{
using detail::areaOf;
using detail::contactArea;
// An island is a remnant when the map as compiled had this many times its volume in one there, and what the map's
// author hung there himself when not.
constexpr double remnantOf  = 4.0;
constexpr double asBuiltOut = 1.0 / 16.0; // (a compiled brush's neighbours: this far out of its faces)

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

} // namespace

Found find(za::Vector<Piece>& pieces, const World& w, double maxVolume)
{
    return detail::solve(pieces, w, maxVolume, hungAsBuilt);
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
        const brushes::GameEdit   edit;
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
