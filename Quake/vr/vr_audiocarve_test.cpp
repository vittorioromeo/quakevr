// vr_audiocarve_test.cpp -- the carved world in the acoustics' scene, its self-test (geomodaudio; vr_audiocarve.hpp;
// Misc/quakevr/geomodaudio_test.sh). `vr_geomodaudio_test` on a map you host, vr_geomod 1, ending on
// "geomodaudio: N passed, M failed": a thin wall with open space on both sides found before the player (server traces
// round him at eye height; the same wall 160 units along it), a scene of its own made from the map (as the live one),
// a listener 48 in front of the wall and a sound 48 behind it, at the hole's spot and at the intact one: both hidden
// (Steam Audio's direct occlusion, one ray). The wall blasted through (a sphere r 56 in its middle), the carved world's
// cells made (CarvedWorld, as the live scene's), put in: the sound through the hole heard, the intact one still hidden.
// A second blast in the same wall 100 the other way: only its cells made again; the first hole still open. Each
// change's cost said (here, on the pool, put in).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "cmd.h"
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "console.h"
#include "world.h"
#include "sys.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_audio.hpp"
#include "vr_audiocarve.hpp"
#include "vr_audiosim.hpp"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"

namespace qvr::audio
{

namespace
{

struct Wall
{
    glm::vec3 at{0.f};     // on its near surface
    glm::vec3 normal{0.f}; // out of it, towards the player
    glm::vec3 side{0.f};   // the intact spot: at + side
    float     thick{0.f};
};

[[nodiscard]] trace_t svLine(const glm::vec3& a, const glm::vec3& b)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(s, zero, zero, e, MOVE_NOMONSTERS, progs::localPlayer());
}

[[nodiscard]] bool solidAt(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return SV_PointContents(v) == CONTENTS_SOLID;
}

// How thick the wall is at `p` along -n (its surface at p): 0 if not open 48 units behind it within 96.
[[nodiscard]] float thicknessAt(const glm::vec3& p, const glm::vec3& n)
{
    if (solidAt(p + n * 4.f) || !solidAt(p - n * 2.f))
    {
        return 0.f;
    }
    for (float t = 4.f; t <= 96.f; t += 2.f)
    {
        if (!solidAt(p - n * t))
        {
            const glm::vec3 behind = p - n * (t + 2.f);
            return svLine(behind, behind - n * 48.f).fraction >= 1.f ? t : 0.f;
        }
    }
    return 0.f;
}

bool findWall(Wall& w)
{
    const glm::vec3 eye = geom::vec(progs::localPlayer()->v.origin) + glm::vec3{0.f, 0.f, 22.f};
    for (int k = 0; k < 72; ++k)
    {
        const float     yaw = glm::radians(5.f * static_cast<float>(k));
        const glm::vec3 dir{za::cos(yaw), za::sin(yaw), 0.f};
        const trace_t   tr = svLine(eye, eye + dir * 1200.f);
        if (tr.fraction >= 1.f || tr.startsolid || tr.ent != qcvm->edicts || tr.fraction * 1200.f < 64.f ||
            za::fabs(tr.plane.normal[2]) > 0.05f)
        {
            continue;
        }
        const glm::vec3 n     = glm::normalize(glm::vec3{tr.plane.normal[0], tr.plane.normal[1], 0.f});
        const glm::vec3 p     = geom::vec(tr.endpos);
        const float     thick = thicknessAt(p, n);
        if (thick <= 0.f || thick > 64.f)
        {
            continue;
        }
        const glm::vec3 t{-n.y, n.x, 0.f};
        for (const float sgn : {1.f, -1.f})
        {
            const glm::vec3 q = p + t * 160.f * sgn;
            if (za::fabs(thicknessAt(q, n) - thick) <= 2.f && svLine(p + n * 48.f, q + n * 48.f).fraction >= 1.f &&
                svLine(p - n * (thick + 48.f), q - n * (thick + 48.f)).fraction >= 1.f)
            {
                w = Wall{p, n, t * 160.f * sgn, thick};
                return true;
            }
        }
    }
    return false;
}

// The direct path's occlusion (1: heard in the open, 0: hidden) from a sound at `from` to a listener at `to`.
[[nodiscard]] float occlusion(Simulation& sim, const glm::vec3& to, const glm::vec3& from, float upm)
{
    const glm::vec3           fwd = glm::normalize(from - to);
    const glm::vec3           right{fwd.y, -fwd.x, 0.f};
    const IPLCoordinateSpace3 lc = coordinates(to, fwd, right, glm::vec3{0.f, 0.f, 1.f}, upm);
    Simulation::Source        s;
    s.active = true;
    s.serial = 1;
    s.pos    = toSteam(from, upm);
    SimSettings ss;
    ss.occlusion        = true;
    ss.occlusionSamples = 1;
    sim.runDirectNow(lc, &s, 1, ss);
    DirectResult r;
    return sim.direct(0, 1, r) ? r.occlusion : -1.f;
}

// The simulations' cost in the scene as it is: a direct run for 32 sounds round `at` (16 occlusion samples each) and a
// room's response there (1024 rays, 8 bounces), the median of 5 runs each.
struct Cost
{
    double directMs{0.0}, reverbMs{0.0};
};
[[nodiscard]] Cost simCost(Simulation& sim, const glm::vec3& at, float upm)
{
    const IPLCoordinateSpace3
        lc = coordinates(at, glm::vec3{1.f, 0.f, 0.f}, glm::vec3{0.f, -1.f, 0.f}, glm::vec3{0.f, 0.f, 1.f}, upm);
    Simulation::Source src[32];
    for (int i = 0; i < 32; i++)
    {
        const float a = static_cast<float>(i) * 0.19635f; // (a turn in 32)
        src[i].active = true;
        src[i].serial = 1;
        src[i].pos    = toSteam(at + glm::vec3{za::cos(a) * 300.f, za::sin(a) * 300.f, 16.f}, upm);
    }
    SimSettings ss;
    ss.occlusion        = true;
    ss.occlusionSamples = 16;
    ss.reverb           = true;
    ss.rays             = 1024;
    ss.bounces          = 8;
    double d[5], r[5];
    for (int k = 0; k < 5; k++)
    {
        const double a = Sys_DoubleTime();
        sim.runDirectNow(lc, src, 32, ss);
        const double b = Sys_DoubleTime();
        sim.runReflectionsNow(lc, ss);
        d[k] = (b - a) * 1000.0;
        r[k] = (Sys_DoubleTime() - b) * 1000.0;
    }
    za::insertionSort(d, d + 5);
    za::insertionSort(r, r + 5);
    return Cost{d[2], r[2]};
}

} // namespace

void carveTest_f()
{
    testkit::Tally t;
    const char*    name = "geomodaudio";
    if (!sv.active || !cl.worldmodel || !progs::localPlayer())
    {
        t.check(false, name, "no map hosted");
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    Wall                  w;
    if (!t.check(findWall(w), name, "a thin wall with room on both sides found"))
    {
        t.verdict(name);
        return;
    }
    Con_Printf("geomodaudio: wall at %.0f %.0f %.0f n %.2f %.2f, %.0f thick\n",
               w.at.x,
               w.at.y,
               w.at.z,
               w.normal.x,
               w.normal.y,
               w.thick);
    const float upm = featuresFromCvars().unitsPerMetre;
    CarvedWorld carved; // (before sim: the sim, waiting for its parts' build, goes first)
    carved.oneMesh = Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) != 0; // (vr_geomodaudio_test 1: the cells in the base's mesh)
    Simulation sim;
    if (!t.check(sim.create(48000, 1024, IPL_REFLECTIONEFFECTTYPE_PARAMETRIC, 1, 1.f, 1024), name, "Steam Audio's simulator made"))
    {
        t.verdict(name);
        return;
    }
    Mesh mesh;
    appendBrushModel(cl.worldmodel, mesh, upm);
    sim.buildSceneNow(ZA_MOVE(mesh));
    const glm::vec3 lis   = w.at + w.normal * 48.f;
    const glm::vec3 src   = w.at - w.normal * (w.thick + 48.f);
    const auto      check = [&](const char* when, bool holeOpen)
    {
        const float hole  = occlusion(sim, lis, src, upm);
        const float whole = occlusion(sim, lis + w.side, src + w.side, upm);
        Con_Printf("geomodaudio: %s: through the hole's spot %.2f, through the intact wall %.2f\n", when, hole, whole);
        char what[96];
        q_snprintf(what, sizeof(what), "%s: the hole's spot %s (%.2f)", when, holeOpen ? "heard" : "hidden", hole);
        t.check(holeOpen ? hole > 0.9f : hole >= 0.f && hole < 0.1f, name, what);
        q_snprintf(what, sizeof(what), "%s: the intact wall hidden (%.2f)", when, whole);
        t.check(whole >= 0.f && whole < 0.1f, name, what);
    };
    check("before", false);
    const Cost before    = simCost(sim, lis, upm);
    const int  sceneTris = sim.sceneTriangles();
    const auto blast     = [&](const glm::vec3& at, double r)
    {
        deform::Carve s;
        s.kind = deform::ShapeKind::Sphere;
        s.a = s.b = glm::dvec3{at};
        s.radius  = r;
        deform::WorldCarveStats st;
        return deform::carveWorld(s, 2, st) && st.made > 0;
    };
    const auto update = [&](const char* when)
    {
        carved.frame(sim, cl.worldmodel, upm);
        const bool pending = sim.partsPending();
        sim.partsNow();
        const CarvedWorld::Stats&   cs = carved.stats();
        const Simulation::PartStats ps = sim.partStats();
        Con_Printf(
            "geomodaudio: %s: %d cells and %d base regions made again (%d of %d apart; the map's %d triangles), %.2f ms here, "
            "%.1f ms making and %.1f ms building on the pool (%d triangles), %.2f ms put in; %d parts, %d "
            "triangles\n",
            when,
            cs.lastCells,
            cs.lastRegions,
            cs.detached,
            cs.cells,
            cs.worldTris,
            cs.gatherMs,
            ps.makeMs,
            ps.buildMs,
            ps.builtTris,
            ps.applyMs,
            ps.parts,
            ps.triangles);
        return pending;
    };
    t.check(blast(w.at - w.normal * (w.thick * 0.5f), 56.0), name, "the wall blasted through");
    t.check(svLine(lis, src).fraction >= 1.f, name, "the hole open to the server's traces");
    t.check(update("the first blast"), name, "the first blast's cells built");
    t.check(carved.stats().lastRegions > 0, name, "the first blast made the base's regions (the map's world out)");
    check("after", true);
    const glm::vec3 second = w.at - w.side * (100.f / 160.f) - w.normal * (w.thick * 0.5f);
    t.check(blast(second, 32.0), name, "a second blast in the same wall");
    t.check(update("the second blast"), name, "the second blast's cells built");
    t.check(carved.stats().lastCells > 0 && carved.stats().lastCells < carved.stats().detached + 1,
            name,
            "the second blast made only its own cells again");
    t.check(carved.stats().lastRegions <= 2, name, "the second blast made at most two of the base's regions again");
    check("after the second", true);
    const Cost after = simCost(sim, lis, upm);
    Con_Printf(
        "geomodaudio: the simulations' cost (medians of 5): direct %.2f ms with the map's mesh (%d triangles), %.2f ms in parts; "
        "the room's response %.2f ms, %.2f ms\n",
        before.directMs,
        sceneTris,
        after.directMs,
        before.reverbMs,
        after.reverbMs);
    carved.reset(sim);
    t.verdict(name);
}

} // namespace qvr::audio
