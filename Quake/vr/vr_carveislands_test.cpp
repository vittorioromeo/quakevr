// vr_carveislands_test.cpp -- a carve takes the pieces it leaves hanging in the air with it (carveislands, ROUND28;
// vr_carveislands.hpp; Misc/quakevr/carveislands_test.sh). vr_carveislands_test <case>, each ending on
// "carveislands_<case>: N passed, M failed":
//   taken  -- at the thick wall or floor the view looks at, bored as the drill bores (blastcarve::bore, each carved
//             at once): a ring of bores leaves a column standing in its middle, held at its foot; a last bore under
//             it cuts the foot. Before it the column is solid; after it the column is gone (nothing hangs there) and
//             the cuts counted an island taken away.
//   left   -- the same with the script's vr_geomod_island_max too small for the column: it still hangs there, counted
//             as left.
//   unit   -- carveislands::find on pieces made here (no brush made): flakes holding only each other go, on a hair
//             too; on a contact that carries them, a ledge, a plank on its ends and a lamp on a chain stay.
//   audit [reach] -- prints what hangs in the air, of every carved piece now, at several least contacts.
//   sweeps [strokes=40 seed=1 [each]] -- random strokes of the drill (and a crater now and then) over the map's walls and
//             floors, round its things; what hangs in the air after them, over the whole map: nothing but what the cuts
//             left (too big, or the map author's).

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
#include "vr_move.hpp"
#include "vr_server.hpp"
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
#include "vr_random.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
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
constexpr double dust       = 0.5;  // sweeps: a piece of less volume is none to be seen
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

// The islands among `world` (pieces made here, no brush; in the open air, so none is the compiled map's), no promoted
// box's side near (one box over it all: nothing is the world's). `goes` [i]: whether world[i] goes.
[[nodiscard]] carveislands::Found unitFind(const glm::dvec3& o, const za::Vector<brushes::Brush>& world, za::Vector<bool>& goes)
{
    za::Vector<carveislands::Piece> pieces;
    for (const brushes::Brush& b : world)
    {
        carveislands::Piece p;
        p.brush = &b;
        (void)brushes::bounds(b, p.lo, p.hi);
        pieces.pushBack(p);
    }
    carveislands::World w;
    w.model = sv.worldmodel;
    w.boxes.pushBack(o - 4096.0);
    w.boxes.pushBack(o + 4096.0);
    const carveislands::Found f = carveislands::find(pieces, w, 32768.0);
    goes.clear();
    for (const carveislands::Piece& p : pieces)
    {
        goes.pushBack(p.island >= 0);
    }
    return f;
}

void unit(const edict_t* player, testkit::Tally& t, const char* name)
{
    const glm::dvec3           o{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    za::Vector<brushes::Brush> world;
    za::Vector<bool>           goes;
    const auto                 add = [&](const glm::dvec3& lo, const glm::dvec3& hi, int group = geomod::worldGroup)
    {
        brushes::Brush b = brushes::box(o + lo, o + hi, brushes::defaultTexture());
        b.group          = group;
        world.pushBack(b);
    };
    // The ground every case has: a bedrock slab, its top at z 0.
    const auto fresh = [&]
    {
        world.clear();
        add({-150.0, -150.0, -20.0}, {150.0, 150.0, 0.0}, geomod::bedrockGroup);
    };
    const auto find = [&](const char* what)
    {
        const carveislands::Found f = unitFind(o, world, goes);
        Con_Printf("carveislands: unit -- %s: %d pieces, %d islands taken (%d pieces), %d left\n",
                   what,
                   static_cast<int>(world.size()),
                   static_cast<int>(f.volumes.size()),
                   f.pieces,
                   f.left);
        return f;
    };
    // His kind of sliver: three flakes holding each other, nothing else (no piece of any cut among them).
    fresh();
    add({0.0, 0.0, 10.0}, {9.0, 2.0, 11.0});
    add({9.0, 0.0, 10.0}, {12.0, 3.0, 11.0});
    add({12.0, 0.0, 10.0}, {14.0, 2.0, 14.0});
    carveislands::Found f = find("three flakes in the air");
    t.check(f.volumes.size() == 1 && f.pieces == 3 && !goes[0], name, "flakes that hold only each other go, as one");
    // The same on a hair: a stalk of a tenth of a unit square under it.
    add({9.0, 0.0, 0.0}, {9.1, 1.0, 10.0});
    f = find("... on a stalk a tenth of a unit thick");
    t.check(f.pieces >= 3 && goes[1] && goes[2] && goes[3] && !goes[0], name, "... and on a hair's contact too");
    // ... and on a stalk that carries them.
    fresh();
    add({0.0, 0.0, 10.0}, {9.0, 2.0, 11.0});
    add({4.0, 0.0, 0.0}, {5.0, 1.0, 10.0});
    f = find("a flake on a stalk a unit thick");
    t.check(f.pieces == 0, name, "a contact of a square unit carries");
    // An edge shared is no hold.
    fresh();
    add({0.0, 0.0, 0.0}, {8.0, 8.0, 8.0});
    add({8.0, 0.0, 8.0}, {16.0, 8.0, 16.0});
    f = find("a block on another's edge");
    t.check(f.pieces == 1 && goes[2] && !goes[1], name, "a block at another's edge goes, the other stays");
    // A ledge, a bridge and a lamp on a thin chain: what is really held stays.
    fresh();
    add({0.0, 0.0, 0.0}, {8.0, 32.0, 64.0});    // a wall ...
    add({8.0, 0.0, 56.0}, {48.0, 32.0, 58.0});  // ... its ledge: 40 out, 2 thick
    add({48.0, 0.0, 57.0}, {120.0, 4.0, 58.0}); // ... a plank on its end, a unit thick
    add({120.0, 0.0, 0.0}, {128.0, 4.0, 64.0}); // ... to a post
    add({20.0, 8.0, 50.0}, {20.5, 8.5, 56.0});  // a chain half a unit thick under the ledge ...
    add({12.0, 0.0, 34.0}, {28.0, 16.0, 50.0}); // ... its lamp, a block of 16
    f = find("a ledge, a plank to a post, a lamp on a chain");
    t.check(f.pieces == 0, name, "a ledge, a plank and a lamp on its chain stay");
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

// audit [reach=4096]: every carved piece of the world within `reach` of the player, followed over the whole map (no
// cut's box), each contact's area measured: what hangs in the air with every contact counted, and with only those of
// at least a few areas.
void audit(const edict_t* player)
{
    const double     reach = Cmd_Argc() > 2 ? static_cast<double>(Q_atof(Cmd_Argv(2))) : 4096.0;
    const glm::dvec3 o{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const glm::dvec3 eye = o + glm::dvec3{player->v.view_ofs[0], player->v.view_ofs[1], player->v.view_ofs[2]};
    za::Vector<brushes::Brush>      all;
    za::Vector<carveislands::Piece> pieces;
    brushes::forEach([&](const brushes::Brush& b)
    {
        glm::dvec3 lo{}, hi{};
        if (geomod::isWorldPiece(b.group) && brushes::bounds(b, lo, hi) && glm::length(glm::clamp(o, lo, hi) - o) < reach)
        {
            all.pushBack(b);
        }
    });
    for (const brushes::Brush& b : all)
    {
        carveislands::Piece p;
        p.brush = &b;
        (void)brushes::bounds(b, p.lo, p.hi);
        pieces.pushBack(p);
    }
    carveislands::World w;
    carveislands::snapshot(glm::dvec3{-1e5}, glm::dvec3{1e5}, w);
    za::Vector<carveislands::Contact> held;
    carveislands::contacts(pieces, w, held);
    for (const double least : {0.0, 0.1, 0.25, 0.5, 1.0, 2.0, 4.0})
    {
        za::Vector<int> up;
        for (int i = 0; i <= static_cast<int>(pieces.size()); ++i)
        {
            up.pushBack(i);
        }
        const auto root = [&up](int i)
        {
            while (up[static_cast<za::SizeT>(i)] != i)
            {
                i = up[static_cast<za::SizeT>(i)] = up[static_cast<za::SizeT>(up[static_cast<za::SizeT>(i)])];
            }
            return i;
        };
        const int ground = static_cast<int>(pieces.size());
        for (const carveislands::Contact& c : held)
        {
            if (c.b < 0 || c.area >= least)
            {
                up[static_cast<za::SizeT>(root(c.a))] = root(c.b < 0 ? ground : c.b);
            }
        }
        int groups = 0;
        for (int r = 0; r < ground; ++r)
        {
            if (root(r) != r || root(ground) == r)
            {
                continue;
            }
            ++groups;
            glm::dvec3 lo{1e30}, hi{-1e30};
            double     volume = 0.0, most = 0.0;
            int        n = 0;
            for (int i = 0; i < ground; ++i)
            {
                if (root(i) == r)
                {
                    const carveislands::Piece& p = pieces[static_cast<za::SizeT>(i)];
                    lo                           = glm::min(lo, p.lo);
                    hi                           = glm::max(hi, p.hi);
                    volume += p.volume;
                    ++n;
                }
            }
            for (const carveislands::Contact& c : held)
            {
                if (c.b >= 0 && (root(c.a) == r) != (root(c.b) == r))
                {
                    most += c.area;
                }
            }
            const glm::dvec3 at = (lo + hi) * 0.5 - eye;
            Con_Printf(
                "audit: least %.2f: %d pieces, %.2f units cubed, (%.1f %.1f %.1f) size (%.1f %.1f %.1f), held by %.3f; "
                "from the eye %.0f away, yaw %.0f pitch %.0f\n",
                least,
                n,
                volume,
                (lo.x + hi.x) * 0.5,
                (lo.y + hi.y) * 0.5,
                (lo.z + hi.z) * 0.5,
                hi.x - lo.x,
                hi.y - lo.y,
                hi.z - lo.z,
                most,
                glm::length(at),
                glm::degrees(glm::atan(at.y, at.x)),
                glm::degrees(glm::atan(-at.z, glm::length(glm::dvec3{at.x, at.y, 0.0}))));
        }
        Con_Printf("audit: least %.2f: %d groups hang in the air of %d pieces\n", least, groups, ground);
    }
}

// sweeps [strokes seed]: each stroke from a random thing of the map toward a surface, 4 to 9 bores of the drill's size
// along it (a hand's: 3 to 12 units apart, at a depth that wanders) or 24 round one hole, a crater for one in six.
void randomSweeps(testkit::Tally& t, const char* name)
{
    const int  strokes = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 40;
    za::U32    seed    = static_cast<za::U32>(Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 1) * 2654435761u | 1u;
    const auto draw    = [&seed](double lo, double hi)
    { return static_cast<double>(vrand::xorshiftRange(seed, static_cast<float>(lo), static_cast<float>(hi))); };
    za::Vector<int> gone;
    const int       was  = static_cast<int>(carveislands::findAll(1e9, gone).notes.size());
    const bool      each = Cmd_Argc() > 4; // (searched after each bore: which one left it)
    int             seen = 0;
    blastcarve::resetStats();
    int done = 0;
    for (int tries = 0; done < strokes && tries < strokes * 20; ++tries)
    {
        const edict_t* e = EDICT_NUM(1 + static_cast<int>(draw(0.0, qcvm->num_edicts - 1.001)));
        if (e->free)
        {
            continue;
        }
        const glm::dvec3 from = (glm::dvec3{e->v.absmin[0], e->v.absmin[1], e->v.absmin[2]} +
                                 glm::dvec3{e->v.absmax[0], e->v.absmax[1], e->v.absmax[2]}) *
                                0.5;
        const glm::dvec3 dir{draw(-1.0, 1.0), draw(-1.0, 1.0), draw(-1.6, 0.6)};
        if (solidAt(from) || glm::length(dir) < 0.1)
        {
            continue;
        }
        const trace_t hit = worldtrace::serverLine(glm::vec3{from},
                                                   glm::vec3{from + glm::normalize(dir) * 600.0},
                                                   const_cast<edict_t*>(e));
        if (hit.fraction >= 1.f || hit.startsolid)
        {
            continue;
        }
        const glm::dvec3 n{hit.plane.normal[0], hit.plane.normal[1], hit.plane.normal[2]};
        glm::dvec3       at{hit.endpos[0], hit.endpos[1], hit.endpos[2]};
        const glm::dvec3 ref = glm::abs(n.z) < 0.9 ? glm::dvec3{0.0, 0.0, 1.0} : glm::dvec3{1.0, 0.0, 0.0};
        const glm::dvec3 u = glm::normalize(glm::cross(n, ref)), v = glm::cross(n, u);
        double           way = draw(0.0, 6.28);
        if (draw(0.0, 6.0) < 1.0)
        {
            (void)boreNow(at, n, 40.0);
        }
        // (one in four digs one hole wider and deeper, as a hand does; else a stroke along the surface)
        const bool dig   = draw(0.0, 4.0) < 1.0;
        const int  bores = dig ? 24 : 4 + static_cast<int>(draw(0.0, 5.99));
        for (int k = 0; k < bores; ++k)
        {
            const glm::dvec3 c      = at - n * draw(0.0, dig ? 34.0 : 14.0);
            const double     radius = draw(14.0, 18.0);
            (void)boreNow(c, n, radius);
            if (each && carveislands::findAll(1e9, gone).pieces > seen)
            {
                seen = static_cast<int>(gone.size());
                for (const int id : gone)
                {
                    glm::dvec3 lo{}, hi{};
                    (void)brushes::bounds(*brushes::find(id), lo, hi);
                    Con_Printf(
                        "carveislands: sweeps -- left by the bore at (%.1f %.1f %.1f) radius %.1f: %d, (%.1f %.1f "
                        "%.1f) to (%.1f %.1f %.1f)\n",
                        c.x,
                        c.y,
                        c.z,
                        radius,
                        id,
                        lo.x,
                        lo.y,
                        lo.z,
                        hi.x,
                        hi.y,
                        hi.z);
                }
            }
            way += dig ? draw(0.4, 2.0) : draw(-0.8, 0.8);
            at += (u * glm::cos(way) + v * glm::sin(way)) * draw(3.0, 12.0);
        }
        ++done;
    }
    const blastcarve::Stats&  st    = blastcarve::stats();
    int                       loose = 0;
    const carveislands::Found f     = carveislands::findAll(1e9, gone);
    for (const carveislands::Found::Note& k : f.notes)
    {
        Con_Printf("carveislands: sweeps -- still hanging: %d pieces, %.2f units cubed, at (%.1f %.1f %.1f), %s\n",
                   k.pieces,
                   k.volume,
                   k.at.x,
                   k.at.y,
                   k.at.z,
                   k.taken ? "loose" : "the map author's");
        loose += k.taken && k.volume >= dust ? 1 : 0;
    }
    Con_Printf(
        "carveislands: sweeps -- %d strokes, %d cuts; islands taken %d (%d pieces), left %d; %d brushes; hanging now %d "
        "(%d loose of %.1f units cubed or more), before %d\n",
        done,
        st.carved,
        st.islands,
        st.islandPieces,
        st.islandsLeft,
        brushes::count(),
        static_cast<int>(f.notes.size()),
        loose,
        dust,
        was);
    t.check(st.carved > strokes, name, "bores carved");
    t.check(loose == 0, name, "nothing the carves made loose hangs in the air");
}

QVR_DEBUG_CMD void test_f()
{
    const char* which  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const bool  taken  = !strcmp(which, "taken");
    const bool  left   = !strcmp(which, "left");
    const bool  units  = !strcmp(which, "unit");
    const bool  sweeps = !strcmp(which, "sweep");
    const bool  audits = !strcmp(which, "audit");
    const bool  random = !strcmp(which, "sweeps");
    if (!sv.active || (!taken && !left && !units && !sweeps && !audits && !random))
    {
        Con_Printf(
            "usage: vr_carveislands_test <taken|left|unit|audit|sweeps [strokes seed]|sweep [radius cols rows spacing depth]> (a local game; "
            "taken, left: the view on a thick wall; sweep: on any wall or floor)\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    if (audits && player)
    {
        audit(player);
        return;
    }
    const char*    name = taken    ? "carveislands_taken"
                          : left   ? "carveislands_left"
                          : units  ? "carveislands_unit"
                          : random ? "carveislands_sweeps"
                                   : "carveislands_sweep";
    testkit::Tally t;
    if (!t.check(player != nullptr && geomod::enabled(), name, "a player, the destructible world on"))
    {
        t.verdict(name);
        return;
    }
    if (random)
    {
        randomSweeps(t, name);
        t.verdict(name);
        return;
    }
    if (units)
    {
        unit(player, t, name);
        t.verdict(name);
        return;
    }
    // Trace the issuing player's reported view, independent of which seat rendered last.
    const VrMove*    move   = server::clientMove(player);
    glm::vec3        angles = move ? move->headAngles
                                   : glm::vec3{player->v.v_angle[0], player->v.v_angle[1], player->v.v_angle[2]};
    const glm::dvec3 from = move ? glm::dvec3{move->headPos}
                                 : glm::dvec3{player->v.origin[0], player->v.origin[1], player->v.origin[2]} +
                                       glm::dvec3{player->v.view_ofs[0], player->v.view_ofs[1], player->v.view_ofs[2]};
    vec3_t           fwd, right, up;
    AngleVectors(&angles.x, fwd, right, up);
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
