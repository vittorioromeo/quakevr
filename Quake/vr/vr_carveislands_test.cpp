// vr_carveislands_test.cpp -- a carve takes the pieces it leaves hanging in the air with it (carveislands, ROUND28;
// vr_carveislands.hpp; Misc/quakevr/carveislands_test.sh). vr_carveislands_test <case>, each ending on
// "carveislands_<case>: N passed, M failed":
//   taken  -- at the thick wall or floor the view looks at, bored as the drill bores (blastcarve::bore, each carved
//             at once): a ring of bores leaves a column standing in its middle, held at its foot; a last bore under
//             it cuts the foot. Before it the column is solid; after it the column is gone (nothing hangs there) and
//             the cuts counted an island taken away.
//   left   -- the same with the script's vr_geomod_island_max too small for the column: it still hangs there, counted
//             as left.
//   unit   -- carveislands::find on pieces made here (no brush made): a block hanging in the air cut at a corner stays
//             (it hung before the carve); a block held by an arm whose middle the cut takes goes, with the arm's stub.

#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "bspfile.h"
#include "cmd.h"
#include "console.h"
#include "mathlib.h"
#include "progs.h"
#include "render.h"
#include "server.h"
#include "world.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_carveislands.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_carveislands_test.hpp"

namespace qvr::carveislandstest
{
namespace
{

constexpr double boreRadius = 12.0; // each bore's sphere
constexpr double ringRadius = 16.0; // the ring's bores' centres round the middle ...
constexpr double ringDepth  = 6.0;  // ... this far under the surface (the column left: 4 to 5.6 units wide)
constexpr int    ringBores  = 8;
constexpr double footDepth  = 22.0; // the last bore's centre under the surface, on the column's axis
constexpr double thickLeast = 40.0; // the solid's least depth as compiled

[[nodiscard]] bool solidAt(const glm::dvec3& p)
{
    vec3_t q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    return SV_PointContents(q) == CONTENTS_SOLID;
}

// A bore carved now; false: not queued.
[[nodiscard]] bool boreNow(const glm::dvec3& c, const glm::dvec3& n, double radius = boreRadius)
{
    if (blastcarve::bore(c, n, radius) != blastcarve::Outcome::Queued)
    {
        return false;
    }
    blastcarve::flush();
    return true;
}

// One of unit's worlds: `whole` (world pieces the cut does not reach) and `chunk` cut by a sphere at `centre`; the
// islands found in a box `reach` round `o`, no promoted box's side near (one box over it all: nothing is the world's).
[[nodiscard]] carveislands::Found unitFind(
    const glm::dvec3&                 o,
    const za::Vector<brushes::Brush>& whole,
    const brushes::Brush&             chunk,
    const glm::dvec3&                 centre,
    double                            radius,
    double                            reach,
    int&                              cutPieces)
{
    deform::Carve shape;
    shape.a = shape.b                           = centre;
    shape.radius                                = radius;
    const za::Vector<deform::FacetPlane> facets = deform::shapeFacets(shape, 1);
    za::Vector<brushes::Brush>           chunks;
    chunks.pushBack(chunk);
    za::Vector<brushes::Brush> cut = deform::decomposeChunk(chunk, facets, chunk.faces[0].texture);
    cutPieces                      = static_cast<int>(cut.size());
    for (brushes::Brush& b : cut)
    {
        b.group = chunk.group; // (as the cut's solve gives its pieces their chunk's)
    }
    za::Vector<carveislands::Piece> pieces;
    const auto                      add = [&pieces](const brushes::Brush& b, bool ofChunk)
    {
        carveislands::Piece p;
        p.brush = &b;
        if (brushes::bounds(b, p.lo, p.hi))
        {
            p.seed  = ofChunk;
            p.chunk = ofChunk ? 0 : -1;
            pieces.pushBack(p);
        }
    };
    for (const brushes::Brush& b : whole)
    {
        add(b, false);
    }
    for (const brushes::Brush& b : cut)
    {
        add(b, true);
    }
    carveislands::World w;
    w.model = sv.worldmodel;
    w.lo    = o - reach;
    w.hi    = o + reach;
    w.boxes.pushBack(o - 4096.0);
    w.boxes.pushBack(o + 4096.0);
    return carveislands::find(pieces, chunks, facets, {}, w, 32768.0);
}

void unit(const edict_t* player, testkit::Tally& t, const char* name)
{
    const glm::dvec3 o{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const auto       block = [&o](const glm::dvec3& lo, const glm::dvec3& hi)
    {
        brushes::Brush b = brushes::box(o + lo, o + hi, brushes::currentTexture());
        b.group          = geomod::worldGroup;
        return b;
    };
    // A block hanging in the air, a corner of it cut: what is left hung before the carve.
    {
        int cutPieces = 0;
        const carveislands::Found f = unitFind(o, {}, block(glm::dvec3{0.0}, glm::dvec3{24.0}), o, 10.0, 200.0, cutPieces);
        Con_Printf("carveislands: unit -- a hanging block cut at a corner: %d pieces, %d islands taken, %d left\n",
                   cutPieces,
                   static_cast<int>(f.volumes.size()),
                   f.left);
        t.check(cutPieces > 0 && f.volumes.empty() && f.left == 1, name, "a block that hung before the carve stays");
    }
    // A block held by an arm to a wall past the box's border; the cut takes the arm's middle: the block goes, with
    // the arm's stub on it; the stub on the wall stays.
    {
        za::Vector<brushes::Brush> whole;
        whole.pushBack(block(glm::dvec3{8.0, 0.0, 0.0}, glm::dvec3{32.0, 24.0, 24.0}));
        whole.pushBack(block(glm::dvec3{64.0, -40.0, -40.0}, glm::dvec3{400.0, 60.0, 60.0}));
        int                       cutPieces = 0;
        const carveislands::Found f         = unitFind(o,
                                                       whole,
                                                       block(glm::dvec3{32.0, 8.0, 8.0}, glm::dvec3{64.0, 16.0, 16.0}),
                                                       o + glm::dvec3{48.0, 12.0, 12.0},
                                                       12.0,
                                                       200.0,
                                                       cutPieces);
        Con_Printf(
            "carveislands: unit -- a block cut off its arm: %d pieces of the arm, %d islands taken (%d pieces, "
            "%.0f units cubed), %d left\n",
            cutPieces,
            static_cast<int>(f.volumes.size()),
            f.pieces,
            f.volumes.empty() ? 0.0 : f.volumes[0],
            f.left);
        t.check(cutPieces >= 2 && f.volumes.size() == 1 && f.pieces >= 2 && f.left == 0,
                name,
                "a block the cut made hang goes");
        t.check(!f.volumes.empty() && f.volumes[0] > 13824.0 && f.volumes[0] < 13824.0 + 2048.0,
                name,
                "... the block and its arm's stub, no more");
    }
}

// sweep [radius=18 cols=6 rows=3 spacing=14 depth=6]: the drill swept over the surface at `top` (facing `n`, `u` and
// `v` along it): cols x rows bores of `radius` (the drill's: vr_drill_bore_radius), `spacing` apart, their centres
// `depth` under the surface, each carved at once. What the cuts took as islands, and the surface's points (a grid of 4
// units, a unit under it) that were solid and are not, past every bore's own reach: `near` (taken as islands, or the
// holes' rough edges), and `far`, past any island's reach (the cut's bounds and 16 units): none.
void sweep(testkit::Tally& t, const char* name, const glm::dvec3& top, const glm::dvec3& n, const glm::dvec3& u, const glm::dvec3& v)
{
    const auto arg = [](int i, double def) { return Cmd_Argc() > i ? static_cast<double>(Q_atof(Cmd_Argv(i))) : def; };
    const double           radius = arg(2, 18.0), spacing = arg(5, 14.0), depth = arg(6, 6.0);
    const int              cols = static_cast<int>(arg(3, 6.0)), rows = static_cast<int>(arg(4, 3.0));
    const double           w = cols * spacing * 0.5 + 96.0, h = rows * spacing * 0.5 + 96.0;
    za::Vector<glm::dvec3> probes;
    for (double a = -w; a <= w; a += 4.0)
    {
        for (double b = -h; b <= h; b += 4.0)
        {
            const glm::dvec3 p = top + u * a + v * b - n;
            if (solidAt(p))
            {
                probes.pushBack(p);
            }
        }
    }
    blastcarve::resetStats();
    const int              before = brushes::count();
    za::Vector<glm::dvec3> centres;
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            // (each row from the other end, as a hand sweeps)
            const double a = ((r & 1 ? cols - 1 - c : c) - (cols - 1) * 0.5) * spacing;
            centres.pushBack(top + u * a + v * ((r - (rows - 1) * 0.5) * spacing) - n * depth);
            if (!boreNow(centres.back(), n, radius))
            {
                t.check(false, name, "a bore queued");
            }
        }
    }
    const double own = radius * 1.2 + 2.0, reach = (radius * 1.2 + 16.0) * 1.75;
    int          gone = 0, near = 0, far = 0;
    for (const glm::dvec3& p : probes)
    {
        if (solidAt(p))
        {
            continue;
        }
        double least = 1e30;
        for (const glm::dvec3& c : centres)
        {
            least = glm::min(least, glm::length(p - c));
        }
        ++gone;
        near += least > own ? 1 : 0;
        far += least > reach ? 1 : 0;
    }
    const blastcarve::Stats& st = blastcarve::stats();
    Con_Printf(
        "carveislands: sweep -- %d bores of %.0f carved; islands taken %d (%d pieces), left %d; %d brushes (%d "
        "before); of %d solid points of the surface %d gone, %d past the bores' own reach, %d past an island's\n",
        st.carved,
        radius,
        st.islands,
        st.islandPieces,
        st.islandsLeft,
        brushes::count(),
        before,
        static_cast<int>(probes.size()),
        gone,
        near,
        far);
    // (a bore past a board's edge finds nothing to carve)
    t.check(st.carved > 0 && st.refused == 0, name, "bores carved, none refused");
    t.check(far == 0, name, "nothing past an island's reach is gone");
}

QVR_DEBUG_CMD void test_f()
{
    const char* which  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const bool  taken  = !strcmp(which, "taken");
    const bool  left   = !strcmp(which, "left");
    const bool  units  = !strcmp(which, "unit");
    const bool  sweeps = !strcmp(which, "sweep");
    if (!sv.active || (!taken && !left && !units && !sweeps))
    {
        Con_Printf(
            "usage: vr_carveislands_test <taken|left|unit|sweep [radius cols rows spacing depth]> (a local game; "
            "taken, left: the view on a thick wall; sweep: on any wall or floor)\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::playerEdict();
    const char*           name   = taken   ? "carveislands_taken"
                                   : left  ? "carveislands_left"
                                   : units ? "carveislands_unit"
                                           : "carveislands_sweep";
    testkit::Tally        t;
    if (!t.check(player != nullptr && geomod::enabled(), name, "a player, the destructible world on"))
    {
        t.verdict(name);
        return;
    }
    if (units)
    {
        unit(player, t, name);
        t.verdict(name);
        return;
    }
    // The surface the view looks at (as vr_geomodsmall_test aim), and how deep its solid goes as compiled.
    vec3_t fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up);
    const glm::dvec3 from{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::dvec3 dir{fwd[0], fwd[1], fwd[2]};
    const trace_t    hit = worldtrace::serverLine(glm::vec3{from}, glm::vec3{from + dir * 1024.0}, player);
    const glm::dvec3 top{hit.endpos[0], hit.endpos[1], hit.endpos[2]};
    const glm::dvec3 n{hit.plane.normal[0], hit.plane.normal[1], hit.plane.normal[2]};
    double           thick = 0.0;
    for (; thick < 64.0 && solidAt(top - n * (thick + 0.5)); thick += 1.0)
    {
    }
    Con_Printf("carveislands: %s at (%.0f %.0f %.0f) normal (%.1f %.1f %.1f), solid %.0f deep\n",
               which,
               top.x,
               top.y,
               top.z,
               n.x,
               n.y,
               n.z,
               thick);
    if (!t.check(hit.fraction < 1.f && !hit.startsolid && hit.ent == qcvm->edicts && (sweeps || thick >= thickLeast),
                 name,
                 sweeps ? "the view on a surface of the world's" : "the view on a thick wall of the world's"))
    {
        t.verdict(name);
        return;
    }
    const glm::dvec3 ref = glm::abs(n.z) < 0.9 ? glm::dvec3{0.0, 0.0, 1.0} : glm::dvec3{1.0, 0.0, 0.0};
    const glm::dvec3 u = glm::normalize(glm::cross(n, ref)), v = glm::cross(n, u);
    if (sweeps)
    {
        sweep(t, name, top, n, u, v);
        t.verdict(name);
        return;
    }
    const glm::dvec3 mid = top - n * ringDepth;
    blastcarve::resetStats();
    const int before = brushes::count();
    int       bores  = 0;
    for (int k = 0; k < ringBores; ++k)
    {
        const double a = glm::radians(360.0 * k / ringBores);
        if (!t.check(boreNow(mid + (u * glm::cos(a) + v * glm::sin(a)) * ringRadius, n), name, "a bore queued"))
        {
            break;
        }
        ++bores;
    }
    // The column: its axis from just under the surface to past the ring's depth, and a little to each side.
    const auto column = [&]
    {
        int solid = 0;
        for (int z = 0; z < 3; ++z)
        {
            for (int k = 0; k < 5; ++k)
            {
                const glm::dvec3 side = u * (k == 1   ? 1.0
                                             : k == 2 ? -1.0
                                                      : 0.0) +
                                        v * (k == 3   ? 1.0
                                             : k == 4 ? -1.0
                                                      : 0.0);
                solid += solidAt(top + side - n * (z == 0 ? 0.5 : z == 1 ? 4.0 : 8.0)) ? 1 : 0;
            }
        }
        return solid;
    };
    const blastcarve::Stats& st = blastcarve::stats();
    t.check(column() == 15, name, "the ring leaves its column standing");
    t.check(boreNow(top - n * footDepth, n), name, "the bore under it queued");
    ++bores;
    const int hanging = column();
    Con_Printf(
        "carveislands: %s -- %d bores carved, %d of 15 points of the column solid; islands taken %d (%d pieces), "
        "left %d; %d brushes (%d before)\n",
        which,
        st.carved,
        hanging,
        st.islands,
        st.islandPieces,
        st.islandsLeft,
        brushes::count(),
        before);
    t.check(st.carved == bores && st.refused == 0, name, "every bore carved");
    if (taken)
    {
        t.check(hanging == 0, name, "the column is gone: nothing hangs there");
        t.check(st.islands >= 1 && st.islandPieces >= 1 && st.islandsLeft == 0, name, "the cuts took every island away");
    }
    else
    {
        t.check(hanging > 0, name, "the column still hangs there (past the size)");
        t.check(st.islandsLeft >= 1, name, "the column counted as left");
    }
    t.verdict(name);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_carveislands_test", test_f);
}

} // namespace qvr::carveislandstest
