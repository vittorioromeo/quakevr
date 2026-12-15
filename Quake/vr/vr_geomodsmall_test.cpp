// vr_geomodsmall_test.cpp -- small round carves keep a closed wall round their hole (geomodslot, ROUND28;
// Misc/quakevr/geomodsmall_test.sh). A small cylinder, capsule or sphere carved into a world wall (deform::carveWorld,
// as the drill bores: a few carves, each deeper) had left a slot the hole's width up and down the wall, the wall's face
// gone, see-through on vrstart's planks: the cut's pieces round the hole thinner than a unit were dropped (no brush
// could be made under a unit: brushes::minExtent now), and with them the wall. vr_geomodsmall_test <phase>, each ending
// on "geomodsmall_<phase>: N passed, M failed":
//   aim     -- the wall the view looks at (a server line from the view along it): its spot and normal; says
//              "geomodsmall: wall at <distance> units, fov <fov_x>, ..." (geomodsmall_check.py: the hole in pixels).
//   reach <bore's args> -- the bore's whole reach promoted (the wall's pieces made before the shot before: the same
//              looks in both shots), and which of the lines round the hole (along the normal, at a grid of spots 1.5 to
//              10 units past the radius, either side and across its width: the slot's) stop on the old surface.
//   bore <shape> <radius> [depth=10] [steps=1] [tiltU=0] [tiltV=0] [merge=0] -- shape: cylinder, capsule, sphere or
//              drill (the drill's stepped bit, its widest `radius`); carved into the spot `steps` times, each deeper
//              (to `depth`), its axis tilted off the normal by the two angles (degrees); merge 1: the pieces merged
//              after each step (the drill's, as a crater's after its cut). Then: every carve made; the hole open along
//              its axis; every line round it that stopped on the old surface before (reach) still does; no piece
//              spiking out of its reach (geomodslot2: a carve repeated at a spot cut slabs 1e-4 thick, open, across
//              the map).
//   settle  -- frames until 30 quiet ones passed, every brush's light and slot made (the screenshot after).

#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "render.h"
#include "console.h"
#include "world.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_geomodsmall_test.hpp"

namespace qvr::geomodsmall
{
namespace
{

constexpr const char* testName = "geomodsmall";
// A stepped bit (the drill's first bore, drillgun; drill6 made it a sphere): each step's front ring behind the tip, its radius.
constexpr int    drillSteps              = 6;
constexpr double drillFrom[drillSteps]   = {0.0, 7.54, 10.61, 14.24, 17.59, 21.49};
constexpr double drillRadius[drillSteps] = {1.53, 2.61, 3.46, 4.23, 5.03, 5.82};
constexpr double mouth                   = 1.0;                   // units a carve starts before the surface
constexpr double ringPast[4]             = {1.5, 3.0, 6.0, 10.0}; // the lines round the hole: units past the radius
constexpr int    ringLines               = 4 * 5 * 4;             // ... each four ways, at five spots across

struct Spot
{
    bool       valid{false};
    glm::dvec3 hit{0.0};
    glm::dvec3 normal{1.0, 0.0, 0.0}; // out of the wall
};
Spot               spot;            // seat-shared: the self-test's (the server's wall)
za::Vector<za::U8> wasSolid;        // seat-shared: the self-test's (reach's: each line round the hole stopped on it)
int                spikesWere  = 0; // seat-shared: the self-test's (reach's: brushes spiking out of the reach)
int                settleQuiet = 0; // seat-shared: the self-test's (settle's quiet frames)
int                settleTries = 0; // seat-shared: the self-test's

// The bore's arguments (reach's and bore's: from the command's third).
struct Bore
{
    const char*       name{"cylinder"};
    bool              drill{false};
    deform::ShapeKind kind{deform::ShapeKind::Cylinder};
    double            radius{2.5}, depth{10.0};
    int               steps{1};
    bool              merge{false};
    glm::dvec3        u{0.0}, v{0.0}; // along the wall
    glm::dvec3        in{0.0};        // the axis, into the wall
};

[[nodiscard]] Bore parseBore()
{
    Bore b;
    b.name              = Cmd_Argc() > 2 ? Cmd_Argv(2) : "cylinder";
    b.drill             = !q_strcasecmp(b.name, "drill");
    b.kind              = !q_strcasecmp(b.name, "sphere")    ? deform::ShapeKind::Sphere
                          : !q_strcasecmp(b.name, "capsule") ? deform::ShapeKind::Capsule
                                                             : deform::ShapeKind::Cylinder;
    b.radius            = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 2.5;
    b.depth             = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 10.0;
    b.steps             = za::max(1, Cmd_Argc() > 5 ? Q_atoi(Cmd_Argv(5)) : 1);
    const double tiltU  = Cmd_Argc() > 6 ? Q_atof(Cmd_Argv(6)) : 0.0;
    const double tiltV  = Cmd_Argc() > 7 ? Q_atof(Cmd_Argv(7)) : 0.0;
    b.merge             = Cmd_Argc() > 8 && Q_atoi(Cmd_Argv(8)) != 0;
    const glm::dvec3& n = spot.normal;
    b.u                 = glm::normalize(
        za::fabs(n.z) > 0.9 ? glm::cross(n, glm::dvec3{1.0, 0.0, 0.0}) : glm::cross(n, glm::dvec3{0.0, 0.0, 1.0}));
    b.v  = glm::cross(n, b.u);
    b.in = glm::normalize(-n + b.u * glm::tan(glm::radians(tiltU)) + b.v * glm::tan(glm::radians(tiltV)));
    return b;
}

// The shape over the bore's whole reach (the region promoted, the box merged in).
[[nodiscard]] deform::Carve wholeReach(const Bore& b)
{
    deform::Carve s;
    s.kind   = b.kind == deform::ShapeKind::Sphere ? deform::ShapeKind::Capsule : b.kind;
    s.radius = b.radius;
    s.a      = spot.hit - b.in * mouth;
    s.b      = spot.hit + b.in * b.depth;
    return s;
}

// The brushes meeting the bore's reach that spike far out of it (geomodslot2: the slabs a carve cut between its facets
// and the last one's, 1e-4 apart, spiked hundreds of units across the map, drawn black across the wall); `inReach`:
// how many meet it.
[[nodiscard]] int spikes(const Bore& b, int& inReach)
{
    glm::dvec3 lo{}, hi{};
    deform::promoteBox(wholeReach(b), lo, hi);
    int n   = 0;
    inReach = 0;
    brushes::forEach([&](const brushes::Brush& br)
    {
        glm::dvec3 a{}, c{};
        if (!brushes::bounds(br, a, c) || glm::any(glm::greaterThan(a, hi)) || glm::any(glm::lessThan(c, lo)))
        {
            return;
        }
        ++inReach;
        n += glm::any(glm::lessThan(a, lo - 64.0)) || glm::any(glm::greaterThan(c, hi + 64.0)) ? 1 : 0;
    });
    return n;
}

// How far a server line from `from` along `dir` got (`len`: nothing met).
[[nodiscard]] double reach(const glm::dvec3& from, const glm::dvec3& dir, double len)
{
    const trace_t tr = worldtrace::serverLine(glm::vec3{from},
                                              glm::vec3{from + dir * len},
                                              progs::placementPlayer(Cmd_LocalSeat()));
    return tr.startsolid ? 0.0 : static_cast<double>(tr.fraction) * len;
}

// Line `i` round the hole: its spot along the wall from the hole's (ringLines of them).
[[nodiscard]] glm::dvec3 ringSpot(const Bore& b, int i)
{
    const double past   = b.radius + ringPast[i / 20];
    const double across = b.radius * 0.45 * static_cast<double>((i / 4) % 5 - 2);
    switch (i % 4)
    {
        case 0:
            return b.u * past + b.v * across;
        case 1:
            return -b.u * past + b.v * across;
        case 2:
            return b.v * past + b.u * across;
        default:
            return -b.v * past + b.u * across;
    }
}

// How far past the old surface line `i` round the hole got (0: it stopped on it).
[[nodiscard]] double ringPastSurface(const Bore& b, int i)
{
    return reach(spot.hit + ringSpot(b, i) + spot.normal * 4.0, -spot.normal, 64.0) - 4.0;
}

void aim(testkit::Tally& t)
{
    vec3_t fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up);
    const glm::dvec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::dvec3 dir{fwd[0], fwd[1], fwd[2]};
    const trace_t    tr = worldtrace::serverLine(glm::vec3{eye},
                                                 glm::vec3{eye + dir * 1024.0},
                                                 progs::placementPlayer(Cmd_LocalSeat()));
    spot                = Spot{};
    wasSolid.clear();
    if (!t.check(tr.fraction < 1.f && !tr.startsolid && tr.ent == qcvm->edicts, testName, "the view meets the world"))
    {
        return;
    }
    spot = Spot{true,
                glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]},
                glm::dvec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]}};
    char tex[16];
    if (!geomod::textureAt(spot.hit, spot.normal, tex))
    {
        q_strlcpy(tex, "?", sizeof(tex));
    }
    Con_Printf("geomodsmall: wall at %.2f units, fov %.3f, at (%.1f %.1f %.1f) normal (%.2f %.2f %.2f), %s\n",
               static_cast<double>(tr.fraction) * 1024.0,
               static_cast<double>(r_refdef.fov_x),
               spot.hit.x,
               spot.hit.y,
               spot.hit.z,
               spot.normal.x,
               spot.normal.y,
               spot.normal.z,
               tex);
}

QVR_DEBUG_CMD void promote(testkit::Tally& t)
{
    if (!t.check(spot.valid, testName, "aim found a wall first"))
    {
        return;
    }
    const Bore              b = parseBore();
    deform::WorldCarveStats st;
    t.check(deform::carveWorld(wholeReach(b), 2, st, true, false), testName, "the bore's reach promoted");
    wasSolid.clear();
    int solid = 0;
    for (int i = 0; i < ringLines; ++i)
    {
        const bool on = za::fabs(ringPastSurface(b, i)) < 0.1;
        wasSolid.pushBack(on ? 1 : 0);
        solid += on ? 1 : 0;
    }
    int inReach = 0;
    spikesWere  = spikes(b, inReach);
    Con_Printf("geomodsmall: reach %s r %.2f: %d world brushes promoted into %d; %d of %d lines round it on the wall\n",
               b.name,
               b.radius,
               st.promoted,
               st.pieces,
               solid,
               ringLines);
    char what[128];
    q_snprintf(what, sizeof(what), "the wall round the spot: %d of %d lines on it (want 24 or more)", solid, ringLines);
    t.check(solid >= 24, testName, what);
}

QVR_DEBUG_CMD void bore(testkit::Tally& t)
{
    if (!t.check(spot.valid && static_cast<int>(wasSolid.size()) == ringLines, testName, "aim and reach first"))
    {
        return;
    }
    const Bore b   = parseBore();
    int        cut = 0, made = 0, merged = 0, carves = 0;
    bool       allOk = true;
    const auto one   = [&](deform::ShapeKind k, const glm::dvec3& a, const glm::dvec3& c, double r)
    {
        deform::Carve s;
        s.kind   = k;
        s.radius = r;
        s.a      = a;
        s.b      = c;
        deform::WorldCarveStats st;
        allOk = deform::carveWorld(s, r > 3.0 ? 3 : 2, st) && st.made >= 0 && allOk;
        cut += st.cut;
        made += za::max(0, st.made);
        ++carves;
    };
    glm::dvec3 lo{}, hi{};
    deform::promoteBox(wholeReach(b), lo, hi);
    for (int k = 1; k <= b.steps; ++k)
    {
        const double z = b.depth * k / b.steps;
        if (b.drill)
        {
            // A stepped bore (the drill's before drill6): its bit's stepped profile (radius: the widest's), each step's
            // front edge cutting its ring from where it was to where it is now.
            const double was = b.depth * (k - 1) / b.steps, step = b.depth / b.steps;
            const double scale = b.radius / drillRadius[drillSteps - 1];
            for (int i = 0; i < drillSteps; ++i)
            {
                const double from = drillFrom[i] * scale, front = z - from;
                if (front <= 0.0)
                {
                    break;
                }
                const double z0 = za::max(-mouth, za::min(was - from, front - step) - 0.25);
                one(deform::ShapeKind::Cylinder, spot.hit + b.in * z0, spot.hit + b.in * front, drillRadius[i] * scale);
            }
        }
        else if (b.kind == deform::ShapeKind::Sphere)
        {
            const glm::dvec3 c = spot.hit + b.in * za::max(0.0, z - b.radius);
            one(b.kind, c, c, b.radius);
        }
        else
        {
            one(b.kind, spot.hit - b.in * mouth, spot.hit + b.in * z, b.radius);
        }
        if (b.merge)
        {
            merged += blastcarve::mergeIn(lo, hi); // (the drill's: the slivers merged back after each step)
        }
    }
    brushes::settle();
    char what[192];
    q_snprintf(what,
               sizeof(what),
               "%d carves of a %s r %.2f, %.1f deep, made (%d cut, %d made)",
               carves,
               b.name,
               b.radius,
               b.depth,
               cut,
               made);
    t.check(allOk && cut > 0, testName, what);
    // The hole open along its axis (a sphere's: as deep as its middle less a unit).
    const double open = reach(spot.hit - b.in * 4.0, b.in, 64.0) - 4.0;
    const double want = b.kind == deform::ShapeKind::Sphere && !b.drill ? za::min(b.depth, b.radius) - 1.0 : b.depth - 1.0;
    q_snprintf(what, sizeof(what), "the hole open %.2f along its axis (want over %.1f)", open, want);
    t.check(open > want, testName, what);
    // The wall round it kept: each line that stopped on the old surface before still does.
    int        was = 0, kept = 0;
    double     worstPast = 0.0;
    glm::dvec3 worst{0.0};
    for (int i = 0; i < ringLines; ++i)
    {
        if (!wasSolid[static_cast<za::SizeT>(i)])
        {
            continue;
        }
        ++was;
        const double past = ringPastSurface(b, i);
        if (za::fabs(past) < 0.1)
        {
            ++kept;
        }
        else if (za::fabs(past) >= za::fabs(worstPast))
        {
            worstPast = past;
            worst     = ringSpot(b, i);
        }
    }
    q_snprintf(what,
               sizeof(what),
               "the wall round the hole kept: %d of the %d lines on it before still stop on it (worst %.2f past it, at "
               "%.1f %.1f along it)",
               kept,
               was,
               worstPast,
               glm::dot(worst, b.u),
               glm::dot(worst, b.v));
    t.check(kept == was, testName, what);
    // No piece spiking out of the reach (the slabs between a carve's facets and the last one's, geomodslot2).
    int       inReach = 0;
    const int spiked  = spikes(b, inReach);
    q_snprintf(what,
               sizeof(what),
               "no piece spiking 64 units out of the bore's reach: %d (were %d); %d pieces in it",
               spiked,
               spikesWere,
               inReach);
    t.check(spiked <= spikesWere, testName, what);
    Con_Printf("geomodsmall: bore %s r %.2f: %d carves, %d cut, %d made, %d merged away; %d brushes, %d in its reach\n",
               b.name,
               b.radius,
               carves,
               cut,
               made,
               merged,
               brushes::count(),
               inReach);
}

QVR_DEBUG_CMD void test_f()
{
    const char*           phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "aim";
    char                  name[64];
    testkit::Tally        t;
    const progs::ServerVm vm;
    q_snprintf(name, sizeof(name), "%s_%s", testName, phase);
    if (!sv.active || !progs::placementPlayer(Cmd_LocalSeat()))
    {
        t.check(false, name, "a local game");
    }
    else if (!strcmp(phase, "aim"))
    {
        aim(t);
    }
    else if (!strcmp(phase, "reach"))
    {
        promote(t);
    }
    else if (!strcmp(phase, "bore"))
    {
        bore(t);
    }
    else if (!strcmp(phase, "settle"))
    {
        if (settleTries == 0)
        {
            brushes::settle();
        }
        ++settleQuiet;
        if (settleQuiet < 30 && ++settleTries < 600)
        {
            Cbuf_InsertText("wait\nvr_geomodsmall_test settle\n");
            return;
        }
        brushes::settle();
        t.check(settleQuiet >= 30, name, "settled");
        settleQuiet = settleTries = 0;
    }
    else
    {
        t.check(false, name, "a known phase");
    }
    t.verdict(name);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomodsmall_test", test_f);
}

} // namespace qvr::geomodsmall
