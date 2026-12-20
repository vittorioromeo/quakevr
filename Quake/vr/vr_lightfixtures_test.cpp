#include "vr_carve_observations.hpp"
// vr_lightfixtures_test.cpp -- a light fixture blasted away puts its lights out, self-test (vr_lightfixtures.hpp;
// Misc/quakevr/lightfixtures_test.sh). vr_lightfixtures_test <phase>, on e1m1, each ending on
// "lightfixtures_<phase>: N passed, M failed":
//   find    -- a light (style 0) held by a fixture, and a world surface it lights (most of that surface's light its own),
//              away from the fixture: the light, the fixture, the surface's point, its compiled light.
//   view    -- the player looking at the surface from near the light (screenshots: before, after).
//   models before -- (modellight) a monster moved near the light (in its pool) and frozen; its light, your view model's and your
//              own entity's (the light grid's reading, what R_AliasLightPoint gives them).
//   blast   -- (again each frame) the fixture blasted from the light's side until the light is out (4 blasts at most).
//   models  -- (after blast; again each frame until the relight and the light grid's probes are done) the models
//              darker as the wall is, none of them changed before the wall's lightmap did; the main thread <= 0.5 ms.
//   check   -- (again each frame until the relight is idle) the surface's light now its compiled light less every
//              light out's compiled share there (as the bake computes it, unshadowed through the compiled world): the
//              expected factor within 15% of the compiled light; the lightmap shows it; the main thread <= 0.5 ms a frame.
//   loaded  -- after a save and its load: the light out again, the surface the same (and the relight's hash).
//   minlight -- (geomodlights2) a map minimum set between the surface's light and its compiled light: the surface
//              relit at it (the relight never goes under the map's "_minlight"), not over its compiled light.
//   again [noskip] -- (a bench) every surface round the boxes relit again: its time and hash; noskip: carveDelta's
//              skip of lines blocked outside the boxes off (the A of its A/B, the same hash).
//   perf <room|map> -- the lights within 384 units of the surface (room) or every light (map) forced out, then (again
//              each frame until idle) the relight's time: surfaces, traces, the pool's milliseconds, frames, seconds.

#include "q_types.h"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "sys.h"
#include "world.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <stdlib.h>
#include "vr_ambient.hpp"
#include "vr_api_render.h"
#include "vr_blastcarve.hpp"
#include "vr_brushlight.hpp"
#include "vr_geomod.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_worldcells.hpp"
#include "vr_worldrelight.hpp"

namespace qvr::lightfixtures
{
namespace
{

struct Case
{
    bool       found{false};
    int        light{-1};
    glm::dvec3 origin{0.0}, fixture{0.0}, fixtureNormal{0.0}, at{0.0}, atNormal{0.0};
    glm::vec3  compiled{0.f}, now{0.f}, minimum{0.f}; // (minimum: the minlight phase's, lightmap bytes)
    glm::dvec3 mapMinlight{0.0};
    za::U64    hash{0};
    int        tries{0}, blasts{0}, lastBlastFrame{0};
    double     wallStart{0.0};
    int        frameStart{0};
};
Case kase; // seat-shared: the self-test's (kept across the save's load)

[[nodiscard]] float sum(const glm::vec3& v)
{
    return v.x + v.y + v.z;
}

[[nodiscard]] trace_t line(const glm::dvec3& a, const glm::dvec3& b)
{
    return worldtrace::serverLine(glm::vec3{a}, glm::vec3{b});
}

// Nothing of the compiled world (hull 0) between a and b.
[[nodiscard]] bool compiledClear(const glm::dvec3& a, const glm::dvec3& b)
{
    const qmodel_t* w = sv.worldmodel;
    trace_t         tr;
    ZA_MEMSET(&tr, 0, sizeof(tr));
    tr.fraction = 1.f;
    tr.allsolid = true;
    vec3_t p1{static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z)};
    vec3_t p2{static_cast<float>(b.x), static_cast<float>(b.y), static_cast<float>(b.z)};
    SV_RecursiveHullCheck(const_cast<hull_t*>(&w->hulls[0]), w->hulls[0].firstclipnode, 0.f, 1.f, p1, p2, &tr);
    return !tr.startsolid && tr.fraction >= 1.f;
}

// The surface's compiled light less every light out's compiled share there (lightmap bytes).
[[nodiscard]] glm::vec3 expected()
{
    glm::dvec3       e = glm::dvec3{kase.compiled};
    const glm::dvec3 q = kase.at + kase.atNormal * 1.0;
    for (int j = 0; j < carveobs::view().lightCount(); j++)
    {
        brushlight::LightView l;
        if (!carveobs::view().lightView(j, l) || !l.off || l.style != 0 ||
            glm::dot(kase.atNormal, l.origin - q) <= 0.0 || !compiledClear(q, l.origin))
        {
            continue;
        }
        e -= l.colour * carveobs::view().lightShareAt(j, q, kase.atNormal);
    }
    return glm::vec3{glm::max(e, glm::dvec3{0.0})};
}

void find(testkit::Tally& t)
{
    kase = Case{};
    glm::vec3 now, compiled, shown;
    int       style = 0; // (the surface's first: the one the probe reads, the light's)
    for (int j = 0; j < carveobs::view().lightCount() && !kase.found; j++)
    {
        brushlight::LightView l;
        glm::dvec3            fc, fn;
        if (!carveobs::view().lightView(j, l) || l.generated || l.style != 0 || l.value < 150.0 ||
            carveobs::view().lighting.fixtureOf(j, fc, fn) == 0)
        {
            continue;
        }
        for (int a = 0; a < 96 && !kase.found; a++)
        {
            const double     yaw = (a / 3) * 0.19634954084936207, pitch = (a % 3) * -0.35 - 0.2;
            const glm::dvec3 d{glm::cos(yaw) * glm::cos(pitch), glm::sin(yaw) * glm::cos(pitch), glm::sin(pitch)};
            const trace_t    w = line(l.origin, l.origin + d * za::min(l.reach * 0.7, 320.0));
            if (w.fraction >= 1.f || w.startsolid || w.ent != qcvm->edicts)
            {
                continue;
            }
            const glm::dvec3 p{w.endpos[0], w.endpos[1], w.endpos[2]};
            const glm::dvec3 n{w.plane.normal[0], w.plane.normal[1], w.plane.normal[2]};
            // (away from the fixture: the blast leaves the surface whole; most of its light this light's)
            if (glm::dot(n, -d) < 0.5 || glm::length(p - fc) < 140.0 || geomod::skyIn(p - 80.0, p + 80.0) ||
                !carveobs::view().relight.probe(glm::vec3{p}, glm::vec3{n}, now, compiled, shown, &style) ||
                style != 0 || sum(compiled) < 60.f)
            {
                continue;
            }
            const double own = carveobs::view().lightShareAt(j, p + n, n) * 3.0;
            if (own < 0.35 * static_cast<double>(sum(compiled)) || own > 0.8 * static_cast<double>(sum(compiled)) ||
                !compiledClear(p + n, l.origin))
            {
                continue;
            }
            kase.found         = true;
            kase.light         = j;
            kase.origin        = l.origin;
            kase.fixture       = fc;
            kase.fixtureNormal = fn;
            kase.at            = p;
            kase.atNormal      = n;
            kase.compiled      = compiled;
            Con_Printf(
                "lightfixtures: light %d (%.0f %.0f %.0f) %.0f, fixture (%.0f %.0f %.0f), surface (%.0f %.0f %.0f) "
                "light %.0f (its own %.0f)\n",
                j,
                l.origin.x,
                l.origin.y,
                l.origin.z,
                l.value,
                fc.x,
                fc.y,
                fc.z,
                p.x,
                p.y,
                p.z,
                static_cast<double>(sum(compiled)),
                own);
        }
    }
    t.check(kase.found, "lightfixtures_find", "a light held by a fixture, lighting a surface away from it");
    if (kase.found) // (mp_test geomodlights: the point a remote client probes, vr_brush_bake_world_info)
    {
        Con_Printf("lightfixtures_probe: %.3f %.3f %.3f %.4f %.4f %.4f\n",
                   kase.at.x,
                   kase.at.y,
                   kase.at.z,
                   kase.atNormal.x,
                   kase.atNormal.y,
                   kase.atNormal.z);
    }
}

void view()
{
    edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        return;
    }
    // (back from the surface towards the light, looking at the surface)
    const glm::dvec3 d   = glm::normalize(kase.origin - kase.at);
    const trace_t    tr  = line(kase.at + kase.atNormal * 8.0, kase.at + kase.atNormal * 8.0 + d * 200.0);
    const glm::dvec3 cam = glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]} - d * 16.0;
    for (int i = 0; i < 3; i++)
    {
        player->v.origin[i]   = static_cast<float>(cam[i]);
        player->v.velocity[i] = 0.f;
    }
    player->v.origin[2] -= 22.f;
    const glm::dvec3 to = kase.at - cam;
    player->v.angles[0] = player->v.v_angle[0] = static_cast<float>(
        -glm::degrees(glm::atan(to.z, glm::length(glm::dvec2{to.x, to.y}))));
    player->v.angles[1] = player->v.v_angle[1] = static_cast<float>(glm::degrees(glm::atan(to.y, to.x)));
    player->v.angles[2] = player->v.v_angle[2] = 0.f;
    player->v.fixangle                         = 1.f;
    SV_LinkEdict(player, false);
}

// The fixture blasted from the light's side, as T_RadiusDamage's (an inflictor 4 out, flying in).
void blastFixture()
{
    edict_t* e = ED_Alloc();
    for (int i = 0; i < 3; ++i)
    {
        e->v.origin[i]   = static_cast<float>(kase.fixture[i] + kase.fixtureNormal[i] * 4.0);
        e->v.velocity[i] = static_cast<float>(-kase.fixtureNormal[i] * 600.0);
    }
    SV_LinkEdict(e, false);
    (void)blastcarve::blast(e, 240.f, qcvm->edicts);
    ED_Free(e);
    blastcarve::flush();
    kase.blasts++;
    kase.lastBlastFrame = host_framecount;
}

[[nodiscard]] bool lightOut()
{
    brushlight::LightView l;
    return carveobs::view().lightView(kase.light, l) && l.off;
}

// Again next frame (false) until the relight is idle; true: settled (or out of tries).
[[nodiscard]] bool settle(const char* phase)
{
    const bool settled = carveobs::view().relight.idle() && carveobs::view().relight.stats().requests > 0 &&
                         blastcarve::pending() == 0 && carveobs::view().lighting.gridRelightIdle();
    if (!settled && ++kase.tries < 3000)
    {
        Cbuf_InsertText(va("wait\nvr_lightfixtures_test %s\n", phase));
        return false;
    }
    return true;
}

void report(const char* phase)
{
    const worldrelight::Stats& s = carveobs::view().relight.stats();
    Con_Printf(
        "lightfixtures: %s -- %d surfaces done, %d changed, %d traces, pool %.1f ms\n"
        "lightfixtures: %s -- %d frames, %.2f s wall, the last change at frame %d; main thread worst %.3f ms\n",
        phase,
        s.faces,
        s.changed,
        s.traces,
        s.poolMs,
        phase,
        host_framecount - kase.frameStart,
        Sys_DoubleTime() - kase.wallStart,
        s.lastChangeFrame < 0 ? -1 : s.lastChangeFrame - kase.frameStart,
        s.mainMsWorst);
    const ambient::GridRelightStats& g = carveobs::view().lighting.gridRelightStats();
    Con_Printf(
        "lightfixtures: %s -- models' light probes: %d gathered (%d changed), pool %.1f ms, main thread worst %.3f "
        "ms%s\n",
        phase,
        g.probes,
        g.changed,
        g.poolMs,
        g.mainMsWorst,
        carveobs::view().lighting.gridRelightIdle() ? "" : " (still working)");
}

// modellight: what models near the light are lit by (the light grid's reading, R_AliasLightPoint's): a monster stood
// under the light (frozen), your view model and your own entity (the body's place).
constexpr int     MODELS              = 3;
const char* const MODEL_NAMES[MODELS] = {"monster", "view model", "player"};
struct Models
{
    int       monster{-1}; // its edict (and client entity) number
    int       waited{0}, steady{0};
    bool      verifying{false};
    int       verifyDiffer{-1};
    bool      ok[MODELS]{};
    glm::vec3 before[MODELS]{}, after[MODELS]{};
    float     wallBefore{0.f};
    int       start{0}, wallFirst{-1}, first[MODELS]{-1, -1, -1};
};
Models models; // seat-shared: the self-test's

[[nodiscard]] bool modelLight(int k, glm::vec3& out)
{
    return carveobs::view().lighting.modelLight(k, models.monster, out);
}

// A live monster moved to the floor near the light (40% of the way from under it to the surface: in its pool of light
// and in view's sight), frozen there (no think): its edict number, -1 none.
[[nodiscard]] int placeMonster()
{
    const glm::dvec3 above = kase.origin + glm::dvec3{kase.at.x - kase.origin.x, kase.at.y - kase.origin.y, 0.0} * 0.4;
    const trace_t    floor = line(above, above - glm::dvec3{0.0, 0.0, 512.0});
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts && floor.fraction < 1.f; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || !e->v.classname || strncmp(PR_GetString(e->v.classname), "monster_", 8) != 0 || e->v.health <= 0.f)
        {
            continue;
        }
        for (int k = 0; k < 3; k++)
        {
            e->v.origin[k]   = floor.endpos[k] + (k == 2 ? 24.f : 0.f);
            e->v.velocity[k] = 0.f;
        }
        e->v.nextthink = static_cast<float>(qcvm->time) + 100000.f;
        SV_LinkEdict(e, false);
        return i;
    }
    return -1;
}

// `models before` (again until the client has it, then its light); `models` (after blast: again each frame until the
// relight and the light grid's are done): the first frames the wall (what its lightmap shows) and each model changed,
// and the models' light before and after against the wall's factor. True: the verdict now.
[[nodiscard]] bool modelsPhase(testkit::Tally& t, const char* name)
{
    const bool before = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "before");
    if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "verify"))
    {
        // (the grid built anew from the relit samples; a few frames on, the models read it)
        if (!models.verifying)
        {
            models.verifying                  = true;
            const ambient::GridRelightCheck c = carveobs::view().lighting.gridRelightVerify();
            Con_Printf(
                "lightfixtures: models verify -- the grid built anew: %d probes, %d the same exactly, %d differ "
                "(out of reach)\n",
                c.probes,
                c.exact,
                c.differ);

            models.verifyDiffer = c.ok ? c.differ : -1;
            Cbuf_InsertText("wait\nwait\nwait\nvr_lightfixtures_test models verify\n");
            return false;
        }
        models.verifying = false;
        t.check(models.verifyDiffer >= 0, name, "the grid built anew");
        for (int k = 0; k < MODELS; k++)
        {
            glm::vec3  light{0.f};
            const bool ok = modelLight(k, light);
            Con_Printf("lightfixtures: models verify -- %s %.1f (the grid built anew), %.1f (gathered again)\n",
                       MODEL_NAMES[k],
                       static_cast<double>(sum(light)),
                       static_cast<double>(sum(models.after[k])));
            const char* const what[MODELS] = {"the monster's light as the grid built anew gives",
                                              "the view model's light as the grid built anew gives",
                                              "the player's light as the grid built anew gives"};
            t.check(ok && za::abs(sum(light) - sum(models.after[k])) <= za::max(0.02f * sum(light), 3.f), name, what[k]);
        }
        return true;
    }
    glm::vec3 now, compiled, shown;
    (void)carveobs::view().relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr);
    if (before)
    {
        if (models.waited == 0)
        {
            models         = Models{};
            models.monster = placeMonster();
        }
        // (until every model's light has stayed the same 8 frames: the monster in place, you landed from view's move)
        bool same = true;
        for (int k = 0; k < MODELS; k++)
        {
            glm::vec3 light{0.f};
            (void)modelLight(k, light);
            same             = same && light == models.before[k];
            models.before[k] = light;
        }
        models.steady = same ? models.steady + 1 : 0;
        if (++models.waited < 300 && (models.waited < 10 || models.steady < 8))
        {
            Cbuf_InsertText("wait\nvr_lightfixtures_test models before\n");
            return false;
        }
        models.wallBefore = sum(shown);
        for (int k = 0; k < MODELS; k++)
        {
            models.ok[k] = modelLight(k, models.before[k]);
            Con_Printf("lightfixtures: models before -- %s %s %.1f\n",
                       MODEL_NAMES[k],
                       models.ok[k] ? "lit by" : "no grid reading",
                       static_cast<double>(sum(models.before[k])));
        }
        t.check(models.monster > 0 && models.ok[0], name, "a monster under the light, lit by the light grid");
        models.start = host_framecount;
        carveobs::view().lighting.gridRelightResetStats();
        return true;
    }
    // (each frame: the first change of the wall and of each model)
    const int frame = host_framecount - models.start;
    if (models.wallFirst < 0 && za::abs(sum(shown) - models.wallBefore) > 1.5f)
    {
        models.wallFirst = frame;
    }
    for (int k = 0; k < MODELS; k++)
    {
        glm::vec3 light;
        if (models.ok[k] && modelLight(k, light) && models.first[k] < 0 &&
            za::abs(sum(light) - sum(models.before[k])) > 0.01f * za::max(sum(models.before[k]), 1.f))
        {
            models.first[k] = frame;
        }
    }
    const bool settled = carveobs::view().relight.idle() && carveobs::view().relight.stats().requests > 0 &&
                         blastcarve::pending() == 0 && carveobs::view().lighting.gridRelightIdle();
    if (!settled && ++kase.tries < 3000)
    {
        Cbuf_InsertText("wait\nvr_lightfixtures_test models\n");
        return false;
    }
    kase.tries                            = 0;
    const float                      wall = sum(shown) / za::max(models.wallBefore, 1.f);
    const ambient::GridRelightStats& g    = carveobs::view().lighting.gridRelightStats();
    Con_Printf("lightfixtures: models -- the wall %.0f -> %.0f (factor %.2f), first shown changed at frame %d\n",
               static_cast<double>(models.wallBefore),
               static_cast<double>(sum(shown)),
               static_cast<double>(wall),
               models.wallFirst);
    float factor[MODELS]{};
    for (int k = 0; k < MODELS; k++)
    {
        models.ok[k] = models.ok[k] && modelLight(k, models.after[k]);
        factor[k]    = sum(models.after[k]) / za::max(sum(models.before[k]), 1.f);
        Con_Printf("lightfixtures: models -- %s %.1f -> %.1f (factor %.2f), first changed at frame %d\n",
                   MODEL_NAMES[k],
                   static_cast<double>(sum(models.before[k])),
                   static_cast<double>(sum(models.after[k])),
                   static_cast<double>(factor[k]),
                   models.first[k]);
    }
    Con_Printf("lightfixtures: models -- probes: %d rounds (%d interrupted), the last %d; %d gathered, %d changed\n",
               g.rounds,
               g.interrupted,
               g.roundProbes,
               g.probes,
               g.changed);
    Con_Printf("lightfixtures: models -- probes: pool %.1f ms, main thread worst %.3f ms, handed over by frame %d\n",
               g.poolMs,
               g.mainMsWorst,
               g.doneFrame < 0 ? -1 : g.doneFrame - models.start);
    Con_Printf(
        "lightfixtures: models -- probes: main thread's worst parts: hand-over %.3f, fades %.3f, round %.3f, "
        "start %.3f ms\n",
        g.partMsWorst[0],
        g.partMsWorst[1],
        g.partMsWorst[2],
        g.partMsWorst[3]);
    t.check(models.ok[0] && factor[0] < 0.9f, name, "the monster under the light darker");
    // (the checks' names fixed strings: `name` is va's, which a va here would write over)
    const char* const darker[MODELS] = {"", "the view model darker", "the player darker"};
    const char* const after[MODELS]  = {"the monster's light changed with the wall's, not before",
                                        "the view model's light changed with the wall's, not before",
                                        "the player's light changed with the wall's, not before"};
    for (int k = 0; k < MODELS; k++)
    {
        if (k > 0)
        {
            t.check(models.ok[k] && factor[k] < 0.97f, name, darker[k]);
        }
        t.check(models.ok[k] && models.wallFirst >= 0 && models.first[k] >= models.wallFirst, name, after[k]);
    }
    t.check(g.changed > 0 && g.mainMsWorst <= 0.5, name, "probes gathered again, the main thread <= 0.5 ms a frame");
    return true;
}

QVR_DEBUG_CMD void test_f()
{
    if (Cmd_Argc() < 2 || !sv.active)
    {
        Con_Printf(
            "vr_lightfixtures_test <find|view|models before|blast|models|check|loaded|minlight|again [noskip]|perf room|perf "
            "map> (a map running)\n");
        return;
    }
    const progs::ServerVm vm;
    const char*           phase = Cmd_Argv(1);
    testkit::Tally        t;
    const char*           name = va("lightfixtures_%s", phase);
    if (!strcmp(phase, "find"))
    {
        find(t);
    }
    else if (!kase.found)
    {
        t.check(false, name, "find found a light");
    }
    else if (!strcmp(phase, "view"))
    {
        view();
        return;
    }
    else if (!strcmp(phase, "blast"))
    {
        if (kase.blasts == 0)
        {
            carveobs::view().relight.resetStats();
            kase.tries      = 0;
            kase.wallStart  = Sys_DoubleTime();
            kase.frameStart = host_framecount;
        }
        const bool waited = blastcarve::pending() == 0 && host_framecount - kase.lastBlastFrame > 4;
        if (!lightOut() && waited && kase.blasts < 4)
        {
            blastFixture();
        }
        if (!lightOut() && !(waited && kase.blasts >= 4) && ++kase.tries < 600)
        {
            Cbuf_InsertText("wait\nvr_lightfixtures_test blast\n");
            return;
        }
        Con_Printf("lightfixtures: blast -- %d blasts, light %s\n", kase.blasts, lightOut() ? "out" : "still lit");
        t.check(lightOut(), name, "the fixture's light out");
        kase.tries = 0;
    }
    else if (!strcmp(phase, "check") || !strcmp(phase, "loaded"))
    {
        if (!settle(phase))
        {
            return;
        }
        glm::vec3 now, compiled, shown;
        const bool found = carveobs::view()
                               .relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr);
        const glm::vec3 want = expected();
        const float     tol  = za::max(9.f, 0.15f * sum(compiled));
        Con_Printf(
            "lightfixtures: %s -- surface %.0f %.0f %.0f (compiled %.0f %.0f %.0f, shown %.0f %.0f %.0f, expected "
            "%.0f %.0f %.0f): factor %.2f, expected %.2f\n",
            phase,
            now.x,
            now.y,
            now.z,
            compiled.x,
            compiled.y,
            compiled.z,
            shown.x,
            shown.y,
            shown.z,
            want.x,
            want.y,
            want.z,
            static_cast<double>(sum(now) / za::max(sum(compiled), 1.f)),
            static_cast<double>(sum(want) / za::max(sum(compiled), 1.f)));
        report(phase);
        t.check(found, name, "the surface found");
        t.check(lightOut(), name, "the light out");
        t.check(sum(now) < sum(compiled) * 0.85f, name, "the surface darker than compiled");
        t.check(za::abs(sum(now) - sum(want)) <= tol, name, "the surface's light the expected one");
        t.check(za::abs(sum(shown) - sum(now)) <= 3.f, name, "the lightmap showing it");
        if (!strcmp(phase, "check"))
        {
            t.check(carveobs::view().relight.stats().mainMsWorst <= 0.5, name, "the main thread <= 0.5 ms a frame");
            kase.now  = now;
            kase.hash = carveobs::view().relight.hash();
        }
        else
        {
            t.check(za::abs(sum(now) - sum(kase.now)) <= 1.f, name, "the same light after the load");
            t.check(carveobs::view().relight.hash() == kase.hash, name, "the same relight (hash)");
        }
        kase.tries = 0;
    }
    else if (!strcmp(phase, "blastall"))
    {
        // (a bench: every fixture blasted, one at a time: a map carved all over)
        if (blastcarve::pending() == 0 && host_framecount - kase.lastBlastFrame > 2)
        {
            glm::dvec3 c, n;
            while (kase.tries < carveobs::view().lightCount() && carveobs::view().lighting.fixtureOf(kase.tries, c, n) == 0)
            {
                kase.tries++;
            }
            if (kase.tries < carveobs::view().lightCount())
            {
                kase.fixture       = c;
                kase.fixtureNormal = n;
                blastFixture();
                kase.tries++;
            }
        }
        if (kase.tries < carveobs::view().lightCount() || blastcarve::pending() > 0)
        {
            Cbuf_InsertText("wait\nvr_lightfixtures_test blastall\n");
            return;
        }
        Con_Printf("lightfixtures: blastall -- %d blasts, %d boxes\n", kase.blasts, geomod::boxCount());
        t.check(geomod::boxCount() > 0, name, "carved");
        kase.tries = 0;
    }
    else if (!strcmp(phase, "again") || !strcmp(phase, "againwait"))
    {
        // (a bench: every cell changed, the relight round every box made again: its time; the argument a label)
        const char* cull = Cmd_Argc() > 2 ? Cmd_Argv(2) : "1";
        if (!strcmp(phase, "again"))
        {
            carveobs::view().relight.sync();
            carveobs::view().setOutsideSkip(strcmp(cull, "noskip") != 0); // (geomodlights2's A/B)
            carveobs::view().relight.resetStats();
            carveobs::view().lighting.gridRelightResetStats();
            cells::changedAll();
            kase.tries      = 0;
            kase.wallStart  = Sys_DoubleTime();
            kase.frameStart = host_framecount;
            Cbuf_InsertText(va("wait\nvr_lightfixtures_test againwait %s\n", cull));
            return;
        }
        name = va("lightfixtures_again_%s", cull);
        if (!settle(va("againwait %s", cull)))
        {
            return;
        }
        report(name);
        Con_Printf("lightfixtures: %s -- hash %016llx\n",
                   name,
                   static_cast<unsigned long long>(carveobs::view().relight.hash()));
        t.check(true, name, "relit");
        kase.tries = 0;
        carveobs::view().relight.sync();
        carveobs::view().setOutsideSkip(true);
    }
    else if (!strcmp(phase, "minlight") || !strcmp(phase, "minlightwait"))
    {
        // geomodlights2: a map minimum between the surface's light now and its compiled light: the relit surface held
        // at it (never under the map's minimum), the compiled light not raised.
        if (!strcmp(phase, "minlight"))
        {
            glm::vec3 now, compiled, shown;
            (void)carveobs::view().relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr);
            carveobs::view().relight.sync();
            kase.minimum     = (now + compiled) * 0.5f;
            kase.mapMinlight = carveobs::view().minlightBytes() * 2.0;
            kase.mapMinlight = carveobs::view().minlightBytes() * 2.0;
            carveobs::view().setMinlight(glm::dvec3{kase.minimum} * 2.0); // (lightmap bytes to light units: rangeScale)
            carveobs::view().relight.resetStats();
            carveobs::view().lighting.gridRelightResetStats();
            cells::changedAll();
            kase.tries = 0;
            Cbuf_InsertText("wait\nvr_lightfixtures_test minlightwait\n");
            return;
        }
        name = "lightfixtures_minlight";
        if (!settle(phase))
        {
            return;
        }
        glm::vec3 now, compiled, shown;
        (void)carveobs::view().relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr);
        Con_Printf(
            "lightfixtures: minlight -- minimum %.0f %.0f %.0f: surface %.0f %.0f %.0f (compiled %.0f %.0f %.0f, "
            "before %.0f %.0f %.0f)\n",
            static_cast<double>(kase.minimum.x),
            static_cast<double>(kase.minimum.y),
            static_cast<double>(kase.minimum.z),
            static_cast<double>(now.x),
            static_cast<double>(now.y),
            static_cast<double>(now.z),
            static_cast<double>(compiled.x),
            static_cast<double>(compiled.y),
            static_cast<double>(compiled.z),
            static_cast<double>(kase.now.x),
            static_cast<double>(kase.now.y),
            static_cast<double>(kase.now.z));
        const glm::vec3 least = glm::min(kase.minimum, compiled);
        t.check(now.x >= least.x - 1.5f && now.y >= least.y - 1.5f && now.z >= least.z - 1.5f,
                name,
                "the surface at the map's minimum at least");
        t.check(sum(now) <= sum(compiled) + 3.f, name, "not over its compiled light");
        t.check(sum(now) > sum(kase.now) + 3.f, name, "brighter than without the minimum");
        carveobs::view().relight.sync();
        carveobs::view().setMinlight(kase.mapMinlight);
        kase.tries = 0;
    }
    else if (!strcmp(phase, "models"))
    {
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "before"))
        {
            name = "lightfixtures_models_before";
        }
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "verify"))
        {
            name = "lightfixtures_models_verify";
        }
        if (!modelsPhase(t, name))
        {
            return;
        }
    }
    else if (!strcmp(phase, "stress") || !strcmp(phase, "stresswait"))
    {
        // modellight2: the lights round the surface forced out, then (again each frame) until the light grid's probe
        // jobs are on the pool; the script loads a save or a map at once after it, while they run
        name = "lightfixtures_stress";
        if (!strcmp(phase, "stress"))
        {
            kase.tries = 0;
            Cbuf_InsertText(va("vr_light_fixtures off near %.0f %.0f %.0f 384\nwait\nvr_lightfixtures_test stresswait\n",
                               kase.at.x,
                               kase.at.y,
                               kase.at.z));
            return;
        }
        if (!carveobs::view().lighting.gridRelightJobsRunning() && ++kase.tries < 900)
        {
            Cbuf_InsertText("wait\nvr_lightfixtures_test stresswait\n");
            return;
        }
        Con_Printf("lightfixtures: stress -- probe jobs %s after %d frames\n",
                   carveobs::view().lighting.gridRelightJobsRunning() ? "running" : "never running",
                   kase.tries);
        t.check(carveobs::view().lighting.gridRelightJobsRunning(),
                name,
                "the light grid's probe jobs running as the world changes");
        kase.tries = 0;
    }
    else if (!strcmp(phase, "perf") || !strcmp(phase, "perfwait"))
    {
        const char* what = Cmd_Argc() > 2 ? Cmd_Argv(2) : "room";
        if (!strcmp(phase, "perf"))
        {
            carveobs::view().relight.resetStats();
            carveobs::view().lighting.gridRelightResetStats();
            kase.tries      = 0;
            kase.wallStart  = Sys_DoubleTime();
            kase.frameStart = host_framecount;
            Cbuf_InsertText(
                !strcmp(what, "map")
                    ? "vr_light_fixtures off all\nwait\nvr_lightfixtures_test perfwait map\n"
                    : va("vr_light_fixtures off near %.0f %.0f %.0f 384\nwait\nvr_lightfixtures_test perfwait %s\n",
                         kase.at.x,
                         kase.at.y,
                         kase.at.z,
                         what));
            return;
        }
        name = va("lightfixtures_perf_%s", what);
        if (!settle(va("perfwait %s", what)))
        {
            return;
        }
        report(name);
        glm::vec3 now, compiled, shown;
        (void)carveobs::view().relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr);
        t.check(sum(now) < sum(compiled), name, "the surface darker");
        kase.tries = 0;
    }
    else
    {
        Con_Printf("vr_lightfixtures_test: no phase %s\n", phase);
        return;
    }
    t.verdict(name);
}

} // namespace

void registerTestCommands()
{
    Cmd_AddCommand("vr_lightfixtures_test", test_f);
}

} // namespace qvr::lightfixtures
