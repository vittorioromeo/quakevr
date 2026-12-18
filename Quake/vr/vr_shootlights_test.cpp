// vr_shootlights_test.cpp -- vr_shootlights_test (shootlights, vr_shootlights.hpp), on start or e1m1:
//   map e1m1; wait15; god; vr_shootlights_test start
// - a tlight02 lamp with a light of its own hit once (no break: a hit, a glass sound, its glow flickering), then again
//   (broken: the glass's burst, dark, its own lights out once the relight is done, the floor under its light darker);
//   the other lamps of its tile whole;
// - a tlight11 pillar: a shot on its frame next to the band is no hit, one on the band breaks it, the band's every
//   touching lamp (the pillar's faces) with it;
// - a blast by another tlight02 lamp breaks it;
// - a save and its load: the same lamps broken (sent quietly), the light still dimmed.
// Ends on "shootlights: N passed, M failed".
// vr_shootlights_test pose lamp|band|glass: a lamp broken (the band's, or one only hit) and the view on it (screenshots).

#include "vr_shootlights.hpp"
#include "vr_shootlights_internal.hpp"

#include "q_types.h"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "gl_model.h"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_progs.h"
#include "vr_brushlight.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_worldrelight.hpp"

namespace qvr::shootlights
{
namespace
{

constexpr const char* name = "shootlights";
constexpr const char* save = "shootlights_test";

struct Test
{
    testkit::Tally t;
    int            lamp{-1}, sibling{-1}, band{-1}, blasted{-1}, missile{-1};
    double         posePitch{0.0}; // (pose: the head's pitch to the lamp, for pose lookat)
    int            light{-1};      // a light of `lamp`'s alone
    int            siblingLight{-1};
    glm::vec3      probeAt{0.f}, probeNormal{0.f, 0.f, 1.f};
    float          before{0.f};
    Counts         was;
    int            tries{0};
};
Test test; // seat-shared: the self-test's (kept across the save's load)

[[nodiscard]] float sum(const glm::vec3& v)
{
    return v.x + v.y + v.z;
}

// Light `light` out or dimmed (shootlights2: a broken lamp takes its share of the light's lamp area).
[[nodiscard]] bool off(int light)
{
    brushlight::LightView l;
    return light >= 0 && brushlight::lightView(light, l) && (l.off || l.dim > 0.0);
}

// A light of lamp `i` (or -1).
[[nodiscard]] int ownLight(int i)
{
    int lights[16], n = 0;
    lightsOfLamp(i, lights, 16, n);
    return n > 0 ? lights[0] : -1;
}

void shoot(int i, float damage)
{
    LampView v;
    if (serverLamp(i, v))
    {
        bullet(glm::vec3{v.centre}, glm::vec3{-v.normal}, damage);
    }
}

void next(const char* phase, int waits = 2)
{
    za::String s;
    for (int k = 0; k < waits; k++)
    {
        s += "wait\n";
    }
    s += va("vr_shootlights_test %s\n", phase);
    Cbuf_InsertText(s.cStr());
}

// Again next frame (false) until the relight is idle.
[[nodiscard]] bool settled(const char* phase)
{
    if (!worldrelight::idle() && ++test.tries < 2000)
    {
        next(phase, 1);
        return false;
    }
    test.tries = 0;
    return true;
}

// The first lamp of texture `tex` (and with a light of its own; and far from `away`), not broken.
[[nodiscard]] int findLamp(const char* tex, bool ownLightToo, const glm::dvec3* away)
{
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        if (!serverLamp(i, v) || q_strcasecmp(v.texture, tex) || serverBroken(i) ||
            (away && glm::length(v.centre - *away) < 384.0) || (ownLightToo && ownLight(i) < 0))
        {
            continue;
        }
        return i;
    }
    return -1;
}

void view(int i, double back)
{
    LampView v;
    edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player || !serverLamp(i, v))
    {
        return;
    }
    // (the floor under the lamp, then `back` units along the lamp's facing or the free side, the player standing
    // there; the mock head turned to the lamp)
    const glm::vec3  centre{v.centre + v.normal * 4.0};
    const trace_t    down  = worldtrace::serverLine(centre, centre - glm::vec3{0.f, 0.f, 1024.f});
    const glm::vec3  floor = glm::vec3{down.endpos[0], down.endpos[1], down.endpos[2]} + glm::vec3{0.f, 0.f, 26.f};
    glm::vec3        best  = floor;
    float            far   = -1.f;
    const glm::dvec3 side  = glm::length(glm::dvec2{v.normal.x, v.normal.y}) > 0.3
                                 ? glm::normalize(glm::dvec3{v.normal.x, v.normal.y, 0.0})
                                 : glm::dvec3{1.0, 0.0, 0.0};
    for (int k = 0; k < 8; k++)
    {
        const double    yaw = glm::atan(side.y, side.x) + k * glm::radians(45.0);
        const glm::vec3 to  = floor + glm::vec3{glm::cos(yaw), glm::sin(yaw), 0.0} * static_cast<float>(back);
        const trace_t   tr  = worldtrace::serverLine(floor, to);
        if (tr.fraction * static_cast<float>(back) > far + 8.f)
        {
            far  = tr.fraction * static_cast<float>(back);
            best = floor + (glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]} - floor) * 0.85f;
        }
    }
    const glm::dvec3 to    = v.centre - glm::dvec3{best + glm::vec3{0.f, 0.f, 22.f}};
    const double     pitch = -glm::degrees(glm::atan(to.z, glm::length(glm::dvec2{to.x, to.y})));
    const double     yaw   = glm::degrees(glm::atan(to.y, to.x));
    test.posePitch         = pitch;
    Con_Printf(
        "shootlights: pose: lamp %d at %.0f %.0f %.0f (normal %.1f %.1f %.1f), the player at %.0f %.0f %.0f, "
        "pitch %.0f yaw %.0f\n",
        i,
        v.centre.x,
        v.centre.y,
        v.centre.z,
        v.normal.x,
        v.normal.y,
        v.normal.z,
        static_cast<double>(best.x),
        static_cast<double>(best.y),
        static_cast<double>(best.z),
        pitch,
        yaw);
    Cbuf_InsertText(va("setpos %.0f %.0f %.0f\nvr_mock_turn_to %.0f\n",
                       static_cast<double>(best.x),
                       static_cast<double>(best.y),
                       static_cast<double>(best.z),
                       yaw));
}

void start()
{
    test      = Test{};
    test.was  = counts();
    test.lamp = findLamp("tlight02", true, nullptr);
    test.t.check(test.lamp >= 0, name, "a tlight02 lamp with a light of its own");
    if (test.lamp < 0)
    {
        Con_Printf("shootlights: %d lamps, %d lights\n", serverLamps(), brushlight::lightCount());
        for (int i = 0, shown = 0; i < serverLamps() && shown < 12; i++)
        {
            LampView v;
            int      lights[16], n = 0;
            if (serverLamp(i, v) && !q_strcasecmp(v.texture, "tlight02"))
            {
                lightsOfLamp(i, lights, 16, n);
                Con_Printf("shootlights: lamp %d at %.0f %.0f %.0f: %d lights (first %d)\n",
                           i,
                           v.centre.x,
                           v.centre.y,
                           v.centre.z,
                           n,
                           n ? lights[0] : -1);
                shown++;
            }
        }
        test.t.verdict(name);
        return;
    }
    test.light = ownLight(test.lamp);
    LampView v;
    (void)serverLamp(test.lamp, v);
    // (another lamp of its tile; and another tlight02 lamp's light, not one of this lamp's: on after the break)
    int mine[16], mineN = 0;
    lightsOfLamp(test.lamp, mine, 16, mineN);
    for (int i = 0; i < serverLamps() && (test.sibling < 0 || test.siblingLight < 0); i++)
    {
        LampView s;
        if (i == test.lamp || !serverLamp(i, s))
        {
            continue;
        }
        if (test.sibling < 0 && s.surface == v.surface && s.ti == v.ti && s.tj == v.tj)
        {
            test.sibling = i;
        }
        const int other  = ownLight(i);
        bool      shared = false;
        for (int k = 0; k < mineN; k++)
        {
            shared = shared || mine[k] == other;
        }
        if (test.siblingLight < 0 && other >= 0 && !shared && !q_strcasecmp(s.texture, "tlight02"))
        {
            test.siblingLight = other;
        }
    }
    brushlight::LightView l;
    (void)brushlight::lightView(test.light, l);
    const trace_t tr = worldtrace::serverLine(glm::vec3{l.origin}, glm::vec3{l.origin} - glm::vec3{0.f, 0.f, 512.f});
    test.probeAt     = glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    test.probeNormal = glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    glm::vec3  now, compiled, shown;
    const bool probed = worldrelight::probe(test.probeAt, test.probeNormal, now, compiled, shown);
    test.before       = sum(now);
    Con_Printf(
        "shootlights: lamp %d (%s surface %d region %d tile %d %d) at %.0f %.0f %.0f, its light %d at %.0f %.0f %.0f; "
        "sibling %d (light %d); the floor under it %.0f %.0f %.0f lit %.0f\n",
        test.lamp,
        v.texture,
        v.surface,
        v.region,
        v.ti,
        v.tj,
        v.centre.x,
        v.centre.y,
        v.centre.z,
        test.light,
        l.origin.x,
        l.origin.y,
        l.origin.z,
        test.sibling,
        test.siblingLight,
        static_cast<double>(test.probeAt.x),
        static_cast<double>(test.probeAt.y),
        static_cast<double>(test.probeAt.z),
        static_cast<double>(test.before));
    test.t.check(probed && test.before > 30.f, name, "the floor under its light probed, lit");
    test.t.check(test.sibling >= 0 && test.siblingLight >= 0, name, "another lamp of its tile; another lamp's light");
    shoot(test.lamp, 12.f);
    next("hit1");
}

void hit1()
{
    test.t.check(!serverBroken(test.lamp), name, "one hit: not broken");
    test.t.check(counts().hits == test.was.hits + 1, name, "one hit: the client saw it");
    test.t.check(counts().sounds > test.was.sounds, name, "one hit: a glass sound");
    shoot(test.lamp, 12.f);
    next("hit2");
}

void hit2()
{
    test.t.check(serverBroken(test.lamp), name, "two hits: broken");
    test.t.check(clientBroken(test.lamp), name, "two hits: broken on the client");
    test.t.check(counts().breaks == test.was.breaks + 1, name, "two hits: the client's burst");
    test.t.check(counts().sounds >= test.was.sounds + 2, name, "two hits: a glass break");
    test.t.check(test.sibling >= 0 && !serverBroken(test.sibling), name, "its tile's other lamp whole");
    test.band = findLamp("tlight11", false, nullptr);
    test.t.check(test.band >= 0, name, "a tlight11 band");
    LampView b;
    if (!serverLamp(test.band, b))
    {
        next("splash");
        return;
    }
    // (its frame: along the texture's t from the band's middle to the first texel of no lamp)
    const qmodel_t*   m  = sv.worldmodel;
    const msurface_t& s  = m->surfaces[m->firstmodelsurface + b.surface];
    const float*      vt = s.texinfo->vecs[1];
    glm::dvec3        T{vt[0], vt[1], vt[2]};
    T /= glm::dot(T, T); // (one texel of t)
    const World* w     = serverWorld();
    glm::dvec3   frame = b.centre;
    bool         found = false;
    for (int k = 1; k < 32 && !found && w; k++)
    {
        glm::dvec3 hit{0.0};
        frame = b.centre + T * (static_cast<double>(k) + 1.5);
        found = lampAlong(*w, *m, frame + b.normal * 4.0, frame - b.normal * 4.0, hit) < 0 &&
                glm::length(frame - b.centre) < 24.0;
    }
    test.t.check(found, name, "the pillar's frame beside its band");
    test.was = counts();
    bullet(glm::vec3{frame}, glm::vec3{-b.normal}, 12.f);
    next("frame");
}

void frame()
{
    test.t.check(counts().hits == test.was.hits, name, "a shot on the pillar's frame: no hit");
    shoot(test.band, 25.f);
    next("band");
}

void band()
{
    LampView b;
    (void)serverLamp(test.band, b);
    int same = 0, broken = 0;
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        if (serverLamp(i, v) && v.cluster == b.cluster)
        {
            same++;
            broken += serverBroken(i) ? 1 : 0;
        }
    }
    Con_Printf("shootlights: band lamp %d: %d lamps of its light, %d broken\n", test.band, same, broken);
    test.t.check(serverBroken(test.band) && clientBroken(test.band), name, "a shot on the band: broken");
    test.t.check(same > 1 && broken == same, name, "the band's touching lamps all broken (the whole light)");
    LampView l;
    (void)serverLamp(test.lamp, l);
    test.blasted = findLamp("tlight02", false, &l.centre);
    test.t.check(test.blasted >= 0, name, "another tlight02 lamp, far from the first");
    LampView v;
    if (serverLamp(test.blasted, v))
    {
        splash(glm::vec3{v.centre + v.normal * 24.0}, 80.f, 120.f);
    }
    next("splash");
}

// A missile (a flying entity) meeting the world on lamp `i`, as SV_Impact calls it.
void missileOn(int i)
{
    LampView m;
    if (!serverLamp(i, m))
    {
        return;
    }
    edict_t* e    = ED_Alloc();
    e->v.movetype = MOVETYPE_FLYMISSILE;
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k]   = static_cast<float>(m.centre[k] + m.normal[k] * 2.0);
        e->v.velocity[k] = static_cast<float>(-m.normal[k] * 1000.0);
    }
    VR_ShootlightsImpact(e, EDICT_NUM(0));
    ED_Free(e);
}

void missile()
{
    test.t.check(test.missile >= 0 && !serverBroken(test.missile), name, "one missile on a lamp: not broken");
    missileOn(test.missile);
    next("missile2");
}

void missile2()
{
    test.t.check(test.missile >= 0 && serverBroken(test.missile), name, "a second missile: broken");
    next("relit");
}

void splashed()
{
    test.t.check(test.blasted >= 0 && serverBroken(test.blasted), name, "a blast by it broke the other lamp");
    // (a missile meeting the world on a third lamp, through the engine's SV_Impact hook: any game's nails and bolts)
    LampView a, b, m;
    (void)serverLamp(test.lamp, a);
    (void)serverLamp(test.blasted, b);
    int missile = -1;
    for (int i = 0; i < serverLamps() && missile < 0; i++)
    {
        if (serverLamp(i, m) && !serverBroken(i) && !q_strcasecmp(m.texture, "tlight02") &&
            glm::length(m.centre - a.centre) > 64.0 && glm::length(m.centre - b.centre) > 64.0)
        {
            missile = i;
        }
    }
    test.t.check(missile >= 0, name, "a third tlight02 lamp");
    test.missile = missile;
    missileOn(missile);
    next("missile");
}

void relit()
{
    if (!settled("relit"))
    {
        return;
    }
    glm::vec3 now, compiled, shown;
    (void)worldrelight::probe(test.probeAt, test.probeNormal, now, compiled, shown);
    Con_Printf("shootlights: the floor under the light lit %.0f, was %.0f; its light %s, the sibling's %s\n",
               static_cast<double>(sum(now)),
               static_cast<double>(test.before),
               off(test.light) ? "out" : "on",
               off(test.siblingLight) ? "out" : "on");
    test.t.check(off(test.light), name, "the broken lamp's light dimmed by its share");
    test.t.check(test.siblingLight >= 0 && !off(test.siblingLight), name, "another tlight02 lamp's light still on");
    test.t.check(sum(now) < test.before * 0.95f, name, "the floor under it darker (relit)");
    test.was = counts();
    Cbuf_InsertText(va("save %s\nload %s\nwait\nwait\nvr_shootlights_test loaded\n", save, save));
}

void loaded()
{
    if (!clientBroken(test.lamp) && ++test.tries < 600)
    {
        next("loaded", 1);
        return;
    }
    test.tries = 0;
    test.t.check(serverBroken(test.lamp) && serverBroken(test.band) && serverBroken(test.blasted),
                 name,
                 "loaded: the lamps broken");
    test.t.check(clientBroken(test.lamp), name, "loaded: broken on the client");
    test.t.check(counts().quiet > test.was.quiet && counts().breaks == test.was.breaks, name, "loaded: sent quietly");
    next("loadedlit", 30);
}

void loadedLit()
{
    if (!settled("loadedlit"))
    {
        return;
    }
    test.t.check(off(test.light), name, "loaded: its light still dimmed");
    test.t.verdict(name);
}

// vr_shootlights_test pose lamp|band|glass
void pose(const char* what)
{
    if (!q_strcasecmp(what, "band"))
    {
        const int b = findLamp("tlight11", false, nullptr);
        shoot(b, 100.f);
        view(b, 72.0);
        return;
    }
    const int i = findLamp("tlight02", true, nullptr);
    if (!q_strcasecmp(what, "lookat")) // (after a pose and its turn: the head pitched to the lamp)
    {
        Cbuf_InsertText(va("vr_mock_look %.0f 0\n", test.posePitch));
        return;
    }
    if (!q_strcasecmp(what, "bandlook")) // (the band's view, nothing shot)
    {
        view(findLamp("tlight11", false, nullptr), 72.0);
        return;
    }
    if (!q_strcasecmp(what, "bandnear")) // (the band's view from close by, nothing shot: for its glass)
    {
        view(findLamp("tlight11", false, nullptr), 40.0);
        return;
    }
    if (!q_strcasecmp(what, "bandbreak")) // (the band broken, the view kept: its burst)
    {
        shoot(findLamp("tlight11", false, nullptr), 100.f);
        return;
    }
    if (!q_strcasecmp(what, "bandhit")) // (the band hit once, the view kept: its glass)
    {
        shoot(findLamp("tlight11", false, nullptr), 5.f);
        return;
    }
    if (!q_strcasecmp(what, "hit")) // (the lamp hit once, the view kept: its glass)
    {
        shoot(findLamp("tlight02", true, nullptr), 5.f);
        return;
    }
    if (!q_strcasecmp(what, "look")) // (lamp's view, nothing shot: the before)
    {
        view(i, 160.0);
        return;
    }
    if (!q_strcasecmp(what, "glass"))
    {
        shoot(i, 5.f);
        view(i, 64.0);
        return;
    }
    shoot(i, 100.f);
    view(i, 160.0);
}

void test_f()
{
    const char* phase = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "start";
    if (!sv.active)
    {
        Con_Printf("vr_shootlights_test: no map\n");
        return;
    }
    const progs::ServerVm vm; // (the server's traces and damage)
    if (!strcmp(phase, "pose"))
    {
        pose(Cmd_Argc() >= 3 ? Cmd_Argv(2) : "lamp");
    }
    else if (!strcmp(phase, "start"))
    {
        start();
    }
    else if (!strcmp(phase, "hit1"))
    {
        hit1();
    }
    else if (!strcmp(phase, "missile"))
    {
        missile();
    }
    else if (!strcmp(phase, "missile2"))
    {
        missile2();
    }
    else if (!strcmp(phase, "hit2"))
    {
        hit2();
    }
    else if (!strcmp(phase, "frame"))
    {
        frame();
    }
    else if (!strcmp(phase, "band"))
    {
        band();
    }
    else if (!strcmp(phase, "splash"))
    {
        splashed();
    }
    else if (!strcmp(phase, "relit"))
    {
        relit();
    }
    else if (!strcmp(phase, "loaded"))
    {
        loaded();
    }
    else if (!strcmp(phase, "loadedlit"))
    {
        loadedLit();
    }
}

} // namespace

void registerTestCommands()
{
    Cmd_AddCommand("vr_shootlights_test", test_f);
}

} // namespace qvr::shootlights
