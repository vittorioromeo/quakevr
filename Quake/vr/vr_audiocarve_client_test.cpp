#include "vr_audiocarve_probe.hpp"
#include "q_types.h"
#include <glm/geometric.hpp>
#include "common.h"
#include "console.h"
#include "sys.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_audio.hpp"
#include "vr_audiocarve.hpp"
#include "vr_audiosim.hpp"
#include "vr_testkit.hpp"

namespace qvr::audio
{
namespace
{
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

void runCarveProbe(testkit::Tally& t, qmodel_s* world, const TestWall& w, CarveBlast blast, CarveTrace unblocked)
{
    const char* name = "geomodaudio";
    const float upm  = featuresFromCvars().unitsPerMetre;
    CarvedWorld carved; // (before sim: the sim, waiting for its parts' build, goes first)
    Simulation  sim;
    if (!t.check(sim.create(48000, 1024, IPL_REFLECTIONEFFECTTYPE_PARAMETRIC, 1, 1.f, 1024), name, "Steam Audio's simulator made"))
    {
        t.verdict(name);
        return;
    }
    Mesh mesh;
    appendBrushModel(world, mesh, upm);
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
    const auto update    = [&](const char* when)
    {
        carved.frame(sim, world, upm);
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
    t.check(unblocked(lis, src), name, "the hole open to the server's traces");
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
    // Hold the listener still. An edit should avoid waiting the stationary interval,
    // while still obeying the rate limit when many edits finish in quick succession.
    const auto  listener = coordinates(lis, -w.normal, w.side / 160.f, glm::vec3{0.f, 0.f, 1.f}, upm);
    SimSettings room;
    room.reverb          = true;
    room.rays            = 512;
    room.bounces         = 4;
    room.reverbStill     = 1.f;
    room.reverbInterval  = 0.25;
    room.reverbStillTime = 2.0;
    const auto runs      = [&](double now)
    {
        sim.update(listener, nullptr, 0, room, now);
        (void)occlusion(sim, lis, src, upm); // waits for the scheduled simulation
        return sim.runs().reflections;
    };
    const int initial = runs(1.0);
    // The thin strip between the two holes is already in detached cells. Check actual
    // rebuilt triangles as well as the reported dirty regions, including the worker.
    const int apart = carved.stats().detached;
    t.check(blast(second + w.side * (38.f / 160.f), 16.0), name, "chipped the strip between the holes");
    t.check(update("another hit in those cells"), name, "the touched cells rebuilt");
    const Simulation::PartStats parts = sim.partStats();
    t.check(carved.stats().detached == apart && carved.stats().lastRegions == 0 && parts.builtTris > 0 &&
                parts.builtTris < parts.triangles,
            name,
            "a repeat hit reused the base acoustic mesh");
    check("after the chip", true);
    t.check(runs(1.1) == initial, name, "the new hole respected the reverb rate limit");
    t.check(runs(1.3) == initial + 1, name, "the room changed before the standing-still timeout");
    t.check(runs(1.6) == initial + 1, name, "the unchanged room uses the longer interval again");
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
