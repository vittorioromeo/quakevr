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
// vr_shootlights_test pose lamp|band|glass: a lamp broken (the band's, or one only hit) and the view on it
// (screenshots). shootlights5 (Misc/quakevr/shootlights5_test.sh):
//   vr_shootlights_test s5_detect <texture>=<1|0>...: the map's textures shot out (1: lamps, shootable) or not (0);
//     ends on "shootlights5_detect: N passed, M failed".
//   (a "{" texture's name as "%name": the console takes "{" for a token of its own)
//   vr_shootlights_test s5_paint [texture]: lamps painted on it (a 4 x 4 block): kept in lamp_paint.txt and read back,
//     one lamp a tile, shootable, the server's world's lamps of it; the paint cleared: as found again.
//     "shootlights5_paint: ...".
//   vr_shootlights_test verdicts <file>: his lamp review (lampverdicts; Misc/quakevr/lamp_verdicts_test.py makes the
//     file): map after map, every light a lamp with the mask he saw, every "wrong" none. "lamp_verdicts: ...".
//   vr_shootlights_test screens <list>, screens_shot [texture]: the computer screens (screens.txt;
//     Misc/quakevr/screen_verdicts_test.py): every screen one region, exactly its area, met by shots all over its glass
//     and by none beside it; one shot in a corner broken whole, kept by a save. "screens: ...", "screens_shot: ...".
//     vr_texstudio test screens [texture]: a screen made in the Texture Tweaks window, then screens_shot on it.
//   vr_shootlights_test s5_strength: a tlight02 lamp's light (e1m1) at Light Strength 2 relights the floor under it
//     brighter, back at 1 as before. "shootlights5_strength: ...".
//   vr_shootlights_test blast: lightsroom -- a rocket's blast by one lamp of the map (the one with the most other
//     lights' lamps in its sight and radius): the lamps by it broken, its light dimmed; every lamp further off whole,
//     their lights as they were. "shootlights_blast: ...".

//   vr_shootlights_test s7_torch <texture>: one of that texture's lamps shot: its light dimmed by its share; the
//     light's other lamps shot: it is out; every lamp of the texture near a torch or a flame shot: its own light as it
//     was (vrstart: the hut's tubes). "shootlights7_torch: ...".

#include "vr_carve_observations.hpp"
#include "vr_shootlights.hpp"
#include "vr_shootlights_internal.hpp"

#include "q_types.h"
#include <stdlib.h>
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
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_progs.h"
#include "vr_box3d.hpp"
#include "vr_brushlight.hpp"
#include "vr_carvesupport.hpp"
#include "vr_geomod.hpp"
#include "vr_geomodtex.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_diskcache.hpp"
#include "vr_files.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_shared_world.hpp"
#include "vr_testkit.hpp"
#include "tunables/vr_tunables_shootlights.hpp"
#include "vr_trace_server.hpp"

namespace qvr::shootlights
{
namespace
{

constexpr const char* name = "shootlights";
constexpr const char* save = "shootlights_test";

struct Test
{
    testkit::Tally         t;
    int                    lamp{-1}, sibling{-1}, band{-1}, blasted{-1}, missile{-1};
    double                 posePitch{0.0}; // (pose: the head's pitch to the lamp, for pose lookat)
    double                 poseYaw{0.0};   // ... the turn it asked for (settle waits for it)
    bool                   turned{true};   // ... reached (or none asked)
    int                    light{-1};      // a light of `lamp`'s alone
    int                    siblingLight{-1};
    glm::vec3              probeAt{0.f}, probeNormal{0.f, 0.f, 1.f};
    float                  before{0.f};
    Counts                 was;
    int                    tries{0};
    int                    others{0};   // (screens_shot: lamps broken by the shots on its frame)
    za::Vector<za::String> reviewSteps; // (review: its poses still to take; shootlights4)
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
    return light >= 0 && carveobs::view().lightView(light, l) && (l.off || l.dim > 0.0);
}

// A light of lamp `i` (or -1).
[[nodiscard]] int ownLight(int i)
{
    int lights[16], n = 0;
    carveobs::view().lighting.lightsOfLamp(i, lights, 16, n);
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
    if (!carveobs::view().relight.idle() && ++test.tries < 2000)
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
    test.poseYaw           = yaw;
    test.turned            = false;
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
    test.was  = carveobs::view().lighting.counts();
    test.lamp = findLamp("tlight02", true, nullptr);
    test.t.check(test.lamp >= 0, name, "a tlight02 lamp with a light of its own");
    if (test.lamp < 0)
    {
        Con_Printf("shootlights: %d lamps, %d lights\n", serverLamps(), carveobs::view().lightCount());
        for (int i = 0, shown = 0; i < serverLamps() && shown < 12; i++)
        {
            LampView v;
            int      lights[16], n = 0;
            if (serverLamp(i, v) && !q_strcasecmp(v.texture, "tlight02"))
            {
                carveobs::view().lighting.lightsOfLamp(i, lights, 16, n);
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
    carveobs::view().lighting.lightsOfLamp(test.lamp, mine, 16, mineN);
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
    (void)carveobs::view().lightView(test.light, l);
    const trace_t tr = worldtrace::serverLine(glm::vec3{l.origin}, glm::vec3{l.origin} - glm::vec3{0.f, 0.f, 512.f});
    test.probeAt     = glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    test.probeNormal = glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    glm::vec3  now, compiled, shown;
    const bool probed = carveobs::view().relight.probe(test.probeAt, test.probeNormal, now, compiled, shown, nullptr);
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
    test.t.check(carveobs::view().lighting.counts().hits == test.was.hits + 1, name, "one hit: the client saw it");
    test.t.check(carveobs::view().lighting.counts().sounds > test.was.sounds, name, "one hit: a glass sound");
    shoot(test.lamp, 12.f);
    next("hit2");
}

void hit2()
{
    test.t.check(serverBroken(test.lamp), name, "two hits: broken");
    test.t.check(carveobs::view().lighting.clientBroken(test.lamp), name, "two hits: broken on the client");
    test.t.check(carveobs::view().lighting.counts().breaks == test.was.breaks + 1, name, "two hits: the client's burst");
    test.t.check(carveobs::view().lighting.counts().sounds >= test.was.sounds + 2, name, "two hits: a glass break");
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
    test.was = carveobs::view().lighting.counts();
    bullet(glm::vec3{frame}, glm::vec3{-b.normal}, 12.f);
    next("frame");
}

void frame()
{
    test.t.check(carveobs::view().lighting.counts().hits == test.was.hits, name, "a shot on the pillar's frame: no hit");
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
    test.t.check(serverBroken(test.band) && carveobs::view().lighting.clientBroken(test.band),
                 name,
                 "a shot on the band: broken");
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
    (void)carveobs::view().relight.probe(test.probeAt, test.probeNormal, now, compiled, shown, nullptr);
    Con_Printf("shootlights: the floor under the light lit %.0f, was %.0f; its light %s, the sibling's %s\n",
               static_cast<double>(sum(now)),
               static_cast<double>(test.before),
               off(test.light) ? "out" : "on",
               off(test.siblingLight) ? "out" : "on");
    test.t.check(off(test.light), name, "the broken lamp's light dimmed by its share");
    test.t.check(test.siblingLight >= 0 && !off(test.siblingLight), name, "another tlight02 lamp's light still on");
    test.t.check(sum(now) < test.before * 0.95f, name, "the floor under it darker (relit)");
    test.was = carveobs::view().lighting.counts();
    Cbuf_InsertText(va("save %s\nload %s\nwait\nwait\nvr_shootlights_test loaded\n", Cmd_Quote(save), Cmd_Quote(save)));
}

void loaded()
{
    if (!carveobs::view().lighting.clientBroken(test.lamp) && ++test.tries < 600)
    {
        next("loaded", 1);
        return;
    }
    test.tries = 0;
    test.t.check(serverBroken(test.lamp) && serverBroken(test.band) && serverBroken(test.blasted),
                 name,
                 "loaded: the lamps broken");
    test.t.check(carveobs::view().lighting.clientBroken(test.lamp), name, "loaded: broken on the client");
    test.t.check(carveobs::view().lighting.counts().quiet > test.was.quiet &&
                     carveobs::view().lighting.counts().breaks == test.was.breaks,
                 name,
                 "loaded: sent quietly");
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

// ---- vr_shootlights_test extra (shootlights2's points, shootlights3) ------------------------------------------------
// map e1m1; wait15; god; notarget; vr_shootlights_test extra -- ends on "shootlights2: N passed, M failed":
// - a melee blow (the game's VR_Melee_WallMark, as a fist's or a blade's) on a tlight02 lamp breaks it;
// - a crate thrown at another (QC VR_Carry_Throw: box3d's hit on the world) breaks it;
// - a light of four tlight02 lamps dims 25, 50, 75 % as they break one by one, out at the fourth (the relight too);
// - tlight10 (an animated light texture without fullbrights, E1M1's start) breaks;
// - the wall around the melee's broken lamp promoted to pieces (a carve's box over it): the lamp still all dark;
// - a rising pillar's lamp (a brush model's: *34 in his lightbug2) breaks, rises with its entity and stays dark;
// - a shotgun's pellets breaking a lamp (others hitting its neighbours the same frame): one break sound.
constexpr const char* name2 = "shootlights2";

struct Extra
{
    testkit::Tally  t;
    int             melee{-1}, prop{-1}, crate{0}, t10{-1}, pillar{-1}, pillarEnt{0}, shot{-1};
    int             light{-1}, step{0}, attempts{0};
    za::Vector<int> four;  // (the four lamps of `light`)
    za::Vector<int> tried; // (the lamps crates were thrown at)
    double          area{0.0}, pillarZ{0.0};
    glm::vec3       stood{0.f}; // (where the player was before the pillar's phases)
    float           floor0{0.f}, floorLast{0.f};
    glm::vec3       probeAt{0.f}, probeNormal{0.f, 0.f, 1.f};
    Counts          was;
    int             tries{0};
};
Extra extra; // seat-shared: the self-test's

[[nodiscard]] bool lightHas(int lamp, int light)
{
    int lights[16], n = 0;
    carveobs::view().lighting.lightsOfLamp(lamp, lights, 16, n);
    for (int k = 0; k < n; k++)
    {
        if (lights[k] == light)
        {
            return true;
        }
    }
    return false;
}

// The first whole lamp whose texture's name has `part` (an animated one's "+0tlight10" too), on brush model `sub`
// (-1: any but the world's), far (384) from the lamps given.
[[nodiscard]] int findLike(const char* part, int sub, int awayA = -1, int awayB = -1)
{
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        if (!serverLamp(i, v) || !q_strcasestr(v.texture, part) || serverBroken(i) ||
            (sub >= 0 ? v.sub != sub : v.sub == 0))
        {
            continue;
        }
        LampView   a, b;
        const bool near = (serverLamp(awayA, a) && glm::length(a.centre - v.centre) < 384.0) ||
                          (serverLamp(awayB, b) && glm::length(b.centre - v.centre) < 384.0);
        if (!near)
        {
            return i;
        }
    }
    return -1;
}

// The face of a crate (32 units, spawned up to 17 above the place asked for) thrown straight at the lamp from 64 away
// gets to its wall: not a lamp set back in a recess the crate stops at (lampverdicts2: e1m1's, 27 and 35 units deep).
[[nodiscard]] bool crateReaches(const LampView& v)
{
    const glm::dvec3 up{0.0, 0.0, 1.0};
    if (za::abs(v.normal.z) > 0.1)
    {
        return false;
    }
    const glm::dvec3 side = glm::normalize(glm::cross(up, v.normal));
    for (const double across : {-16.0, 0.0, 16.0})
    {
        for (const double above : {-16.0, 0.0, 16.0, 33.0})
        {
            const glm::dvec3 at = v.centre + side * across + up * above;
            const trace_t tr = worldtrace::serverLine(glm::vec3{at + v.normal * 64.0}, glm::vec3{at + v.normal * 1.0});
            if (tr.fraction < 1.f || tr.startsolid)
            {
                return false;
            }
        }
    }
    return true;
}

// The next whole tlight02 lamp for a crate, far (384) from the one broken by hand; -1 none left.
[[nodiscard]] int findForCrate()
{
    LampView   hand;
    const bool away = serverLamp(extra.melee, hand);
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        if (!serverLamp(i, v) || v.sub != 0 || !q_strcasestr(v.texture, "tlight02") || serverBroken(i) ||
            (away && glm::length(hand.centre - v.centre) < 384.0) ||
            za::anyOf(extra.tried.begin(), extra.tried.end(), [&](int k) { return k == i; }))
        {
            continue;
        }
        if (crateReaches(v))
        {
            return i;
        }
    }
    return -1;
}

// A blow of `damage` by the player's main hand on lamp `i`, through the game's melee (VR_Melee_WallMark: its trace
// on the lamp, the hand's hit sound not yet played this swing).
[[nodiscard]] bool meleeOn(int i, float damage)
{
    LampView     v;
    edict_t*     player = progs::placementPlayer(Cmd_LocalSeat());
    const func_t played = progs::findFunction("VRSetMeleeHitSoundPlayed");
    const func_t mark   = progs::findFunction("VR_Melee_WallMark");
    if (!player || !played || !mark || !serverLamp(i, v))
    {
        return false;
    }
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM0)     = 1.f; // (cVR_MainHand)
    G_FLOAT(OFS_PARM1)     = 0.f;
    PR_ExecuteProgram(played);
    pr_global_struct->self           = EDICT_TO_PROG(player);
    pr_global_struct->trace_fraction = 0.5f;
    pr_global_struct->trace_ent      = EDICT_TO_PROG(EDICT_NUM(0));
    for (int k = 0; k < 3; k++)
    {
        pr_global_struct->trace_endpos[k]       = static_cast<float>(v.centre[k]);
        pr_global_struct->trace_plane_normal[k] = static_cast<float>(v.normal[k]);
    }
    G_FLOAT(OFS_PARM0) = 1.f;
    G_FLOAT(OFS_PARM1) = damage;
    G_FLOAT(OFS_PARM2) = 0.f;
    PR_ExecuteProgram(mark);
    return true;
}

// The entity drawing brush model `sub` (0 none).
[[nodiscard]] int entityOfSub(int sub)
{
    int found = 0;
    progs::forEachEdict(1,
                        [&](edict_t* ed)
    {
        const int mi = static_cast<int>(ed->v.modelindex);
        if (!found && mi > 0 && mi < MAX_MODELS && sv.models[mi] && sv.models[mi]->name[0] == '*' &&
            atoi(sv.models[mi]->name + 1) == sub)
        {
            found = NUM_FOR_EDICT(ed);
        }
    });
    return found;
}

void nextExtra(const char* phase, int waits = 2)
{
    za::String s;
    for (int k = 0; k < waits; k++)
    {
        s += "wait\n";
    }
    s += va("vr_shootlights_test %s\n", phase);
    Cbuf_InsertText(s.cStr());
}

[[nodiscard]] bool settledExtra(const char* phase)
{
    if (!carveobs::view().relight.idle() && ++extra.tries < 2000)
    {
        nextExtra(phase, 1);
        return false;
    }
    if (!carveobs::view().relight.idle())
    {
        Con_Printf("shootlights2: FAIL the relight still busy after %d frames (%s): the checks after it read old light\n",
                   extra.tries,
                   phase);
    }
    extra.tries = 0;
    return true;
}

void extraStart()
{
    extra       = Extra{};
    extra.melee = findLamp("tlight02", true, nullptr);
    extra.t.check(extra.melee >= 0 && meleeOn(extra.melee, 20.f), name2, "a melee blow on a tlight02 lamp");
    nextExtra("x_melee");
}

void extraProp0();

void extraMelee()
{
    if (extra.attempts == 0)
    {
        extra.t.check(serverBroken(extra.melee) && carveobs::view().lighting.clientBroken(extra.melee),
                      name2,
                      "melee: the lamp broken");
    }
    // (a crate before another lamp, then thrown at it)
    extra.prop = findForCrate();
    extra.attempts++;
    extra.tried.pushBack(extra.prop);
    LampView v;
    if (!serverLamp(extra.prop, v))
    {
        nextExtra("x_prop1");
        return;
    }
    const glm::vec3 at{v.centre + v.normal * 64.0};
    edict_t*        e = qvr::box3d::spawnClass("vr_crate", at, glm::vec3{0.f});
    extra.crate       = e ? NUM_FOR_EDICT(e) : 0;
    extra.tries       = 0;
    // (shootlights4: thrown once its Box3D body is made -- a frame or two after its spawn. Thrown the frame it was
    // made, the throw's velocity went to an edict with no body yet; the body made after it took none and fell.)
    extraProp0();
}

void extraProp0()
{
    LampView     v;
    const func_t fn     = progs::findFunction("VR_Carry_Throw");
    edict_t*     player = progs::placementPlayer(Cmd_LocalSeat());
    edict_t*     box    = extra.crate > 0 ? progs::edictAt(extra.crate) : nullptr;
    if (box && qvr::box3d::propBodyMass(extra.crate) <= 0.f && ++extra.tries < 30)
    {
        nextExtra("x_prop0", 1);
        return;
    }
    if (fn && player && box && serverLamp(extra.prop, v))
    {
        pr_global_struct->self = EDICT_TO_PROG(player);
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(box);
        for (int k = 0; k < 3; k++)
        {
            G_VECTOR(OFS_PARM1)[k] = static_cast<float>(-v.normal[k] * 500.0);
        }
        PR_ExecuteProgram(fn);
        // (not carried: its body sent so, as vr_physics_fling does)
        for (int k = 0; k < 3; k++)
        {
            box->v.velocity[k] = static_cast<float>(-v.normal[k] * 500.0);
        }
        box->v.flags    = static_cast<float>(static_cast<int>(box->v.flags) & ~FL_ONGROUND);
        const bool body = qvr::box3d::damp(box, glm::vec3{0.f}, 0.f, 1.f, 0.f, glm::vec3{-v.normal * 500.0});
        Con_Printf("shootlights2: crate %d (a body %d, at %.0f %.0f %.0f) thrown at lamp %d (%.0f %.0f %.0f)\n",
                   extra.crate,
                   body ? 1 : 0,
                   box->v.origin[0],
                   box->v.origin[1],
                   box->v.origin[2],
                   extra.prop,
                   v.centre.x,
                   v.centre.y,
                   v.centre.z);
    }
    extra.tries = 0;
    nextExtra("x_prop1", 1);
}

// A lamp within 40 units of lamp `i` broken (the crate's face meets the wall at its corners: one on a lamp of the
// target's tile); -1 none.
[[nodiscard]] int brokenNear(int i)
{
    LampView v;
    if (!serverLamp(i, v))
    {
        return -1;
    }
    for (int k = 0; k < serverLamps(); k++)
    {
        LampView o;
        if (k != extra.melee && serverBroken(k) && serverLamp(k, o) && glm::length(o.centre - v.centre) < 40.0)
        {
            return k;
        }
    }
    return -1;
}

// A light of four whole tlight02 lamps (brushlight's number; -1 none), its lamps in `four` (`whole` false: broken
// ones too -- the review's strip, broken a lamp at a time).
[[nodiscard]] int fourLampLight(za::Vector<int>& four, bool whole = true)
{
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        int      lights[16], n = 0;
        if (!serverLamp(i, v) || q_strcasecmp(v.texture, "tlight02") || (whole && serverBroken(i)))
        {
            continue;
        }
        carveobs::view().lighting.lightsOfLamp(i, lights, 16, n);
        for (int k = 0; k < n; k++)
        {
            za::Vector<int> of;
            bool            intact = true;
            for (int j = 0; j < serverLamps(); j++)
            {
                if (lightHas(j, lights[k]))
                {
                    of.pushBack(j);
                    intact = intact && !serverBroken(j);
                }
            }
            if (of.size() == 4 && (intact || !whole))
            {
                four = of;
                return lights[k];
            }
        }
    }
    return -1;
}

void extraProp1()
{
    if (brokenNear(extra.prop) < 0 && ++extra.tries < 60)
    {
        nextExtra("x_prop1", 1);
        return;
    }
    extra.tries = 0;
    if (const edict_t* c = extra.crate > 0 ? progs::edictAt(extra.crate) : nullptr)
    {
        Con_Printf("shootlights2: the crate now at %.0f %.0f %.0f, going %.0f %.0f %.0f\n",
                   c->v.origin[0],
                   c->v.origin[1],
                   c->v.origin[2],
                   c->v.velocity[0],
                   c->v.velocity[1],
                   c->v.velocity[2]);
    }
    Con_Printf("shootlights2: the crate broke lamp %d\n", brokenNear(extra.prop));
    if (brokenNear(extra.prop) < 0 && extra.attempts < 6) // (another lamp, another crate)
    {
        extraMelee();
        return;
    }
    // (Box3D's hit event on the world: vr_box3d_step.cpp noteLampHits)
    extra.t.check(brokenNear(extra.prop) >= 0, name2, "a thrown crate broke a lamp of the tile it was thrown at");
    extra.light = fourLampLight(extra.four);
    if (!extra.t.check(extra.light >= 0, name2, "a light of four tlight02 lamps"))
    {
        nextExtra("x_t10");
        return;
    }
    brushlight::LightView l;
    (void)carveobs::view().lightView(extra.light, l);
    // (the surface nearest the light along the axes, not its lamps' own: lit most by it)
    float best = 1e30f;
    for (int k = 0; k < 6; k++)
    {
        glm::vec3 d{0.f};
        d[k / 2]           = k % 2 ? 1.f : -1.f;
        const trace_t   tr = worldtrace::serverLine(glm::vec3{l.origin}, glm::vec3{l.origin} + d * 512.f);
        const glm::vec3 n{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        char            tex[16]{};
        const glm::vec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const bool      lamp = geomod::textureAt(glm::dvec3{at}, glm::dvec3{n}, tex) && q_strcasestr(tex, "light");
        if (tr.fraction < 1.f && !lamp && tr.fraction * 512.f > 2.f && tr.fraction * 512.f < best)
        {
            best              = tr.fraction * 512.f;
            extra.probeAt     = at;
            extra.probeNormal = n;
        }
    }
    glm::vec3 now, compiled, shown;
    (void)carveobs::view().relight.probe(extra.probeAt, extra.probeNormal, now, compiled, shown, nullptr);
    extra.floor0    = sum(now);
    extra.floorLast = extra.floor0;
    extra.step      = 0;
    shoot(extra.four[0], 100.f);
    nextExtra("x_share");
}

void extraShare()
{
    if (!settledExtra("x_share"))
    {
        return;
    }
    extra.step++;
    double total = 0.0, gone = 0.0;
    for (const int i : extra.four)
    {
        LampView v;
        (void)serverLamp(i, v);
        total += v.weight;
        gone += serverBroken(i) ? v.weight : 0.0;
    }
    const double          dim = carveobs::view().lighting.lightDim(extra.light);
    brushlight::LightView l;
    (void)carveobs::view().lightView(extra.light, l);
    glm::vec3 now, compiled, shown;
    (void)carveobs::view().relight.probe(extra.probeAt, extra.probeNormal, now, compiled, shown, nullptr);
    Con_Printf(
        "shootlights2: light %d, %d of 4 lamps broken: dim %.3f (their area's share %.3f), the light %s dim "
        "%.3f, the wall nearest it lit %.1f (was %.1f, at first %.1f)\n",
        extra.light,
        extra.step,
        dim,
        total > 0.0 ? gone / total : 0.0,
        l.off ? "out" : "on",
        l.dim,
        static_cast<double>(sum(now)),
        static_cast<double>(extra.floorLast),
        static_cast<double>(extra.floor0));
    extra.t.check(sum(now) < extra.floorLast - 0.5f, name2, va("%d of 4 broken: the wall by it darker again", extra.step));
    extra.floorLast   = sum(now);
    const double want = extra.step * 0.25;
    extra.t.check(za::abs(dim - want) < 0.05 && za::abs(dim - gone / za::max(total, 1e-9)) < 1e-6,
                  name2,
                  va("%d of 4 broken: the light dims %d%%", extra.step, extra.step * 25));
    extra.t.check(extra.step < 4 ? (!l.off && za::abs(l.dim - dim) < 1e-6) : l.off,
                  name2,
                  va("%d of 4 broken: the relit light %s", extra.step, extra.step < 4 ? "dimmed so" : "out"));
    if (extra.step < 4)
    {
        shoot(extra.four[static_cast<za::SizeT>(extra.step)], 100.f);
        nextExtra("x_share");
        return;
    }
    extra.t.check(sum(now) < extra.floor0 * 0.9f, name2, "the wall by it darker by a tenth at least, the light out");
    extra.t10 = findLike("tlight10", 0);
    extra.t.check(extra.t10 >= 0, name2, "a tlight10 lamp");
    shoot(extra.t10, 100.f);
    nextExtra("x_t10");
}

void extraT10()
{
    LampView v;
    (void)serverLamp(extra.t10, v);
    Con_Printf("shootlights2: tlight10 lamp %d (\"%s\") at %.0f %.0f %.0f\n",
               extra.t10,
               v.texture,
               v.centre.x,
               v.centre.y,
               v.centre.z);
    extra.t.check(extra.t10 >= 0 && serverBroken(extra.t10) && carveobs::view().lighting.clientBroken(extra.t10),
                  name2,
                  "tlight10: broken");
    // (the wall round the melee's broken lamp promoted to pieces, as a carve beside it does)
    extra.area = carveobs::view().lighting.clientDarkArea(extra.melee);
    LampView             m;
    geomod::PromoteStats ps;
    const bool           promoted = serverLamp(extra.melee, m) &&
                                    geomod::promote(m.centre - glm::dvec3{40.0}, m.centre + glm::dvec3{40.0}, ps);
    Con_Printf("shootlights2: the melee's lamp dark over %.1f square units; promoted %d (%d pieces)\n",
               extra.area,
               promoted ? 1 : 0,
               ps.pieces);
    extra.t.check(extra.area > 4.0 && promoted && ps.pieces > 0, name2, "the wall round a broken lamp promoted");
    nextExtra("x_carve", 5);
}

void extraCarve()
{
    const double now = carveobs::view().lighting.clientDarkArea(extra.melee);
    Con_Printf("shootlights2: in the carve's box the lamp is dark over %.1f square units (was %.1f)\n", now, extra.area);
    extra.t.check(now > extra.area * 0.9, name2, "in a carve's box: the broken lamp still all dark");
    // (a rising pillar's lamp on a side of it: brush model *34 in e1m1, else any brush model's light texture)
    for (int pass = 0; pass < 2 && extra.pillar < 0; pass++)
    {
        for (int i = 0; i < serverLamps() && extra.pillar < 0; i++)
        {
            LampView s;
            if (serverLamp(i, s) && (pass ? s.sub > 0 : s.sub == 34) && q_strcasestr(s.texture, "tlight") &&
                za::abs(s.normal.z) < 0.5 && !serverBroken(i))
            {
                extra.pillar = i;
            }
        }
    }
    LampView v;
    if (!extra.t.check(serverLamp(extra.pillar, v), name2, "a brush model's lamp (the rising pillar's)"))
    {
        nextExtra("x_shotgun0");
        return;
    }
    extra.pillarEnt = entityOfSub(v.sub);
    extra.pillarZ   = v.centre.z;
    // (its entity used, as its trigger does: it rises; shot once it is moving)
    edict_t* e      = extra.pillarEnt > 0 ? EDICT_NUM(extra.pillarEnt) : nullptr;
    edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
    if (e && player && e->v.use)
    {
        const World*     w    = serverWorld();
        const Place      p    = placeOf(e->v.origin, e->v.angles);
        const glm::dmat3 back = glm::transpose(p.turn);
        glm::dvec3       hit{0.0};
        const glm::dvec3 a = v.centre + v.normal * 4.0, b = v.centre - v.normal * 4.0;
        const int  r = w ? lampOnSub(*w, *sv.worldmodel, v.sub, back * (a - p.origin), back * (b - p.origin), hit) : -2;
        glm::dvec3 any{0.0};
        const int face = w ? surfaceOn(*w, *sv.worldmodel, v.sub, back * (a - p.origin), back * (b - p.origin), any, false)
                           : -2;
        Con_Printf(
            "shootlights2: pillar lamp %d: the line on its model meets lamp %d, face %d (lowered: origin %.0f %.0f %.0f "
            "angles %.0f %.0f %.0f, normal %.2f %.2f %.2f)\n",
            extra.pillar,
            r,
            face,
            p.origin.x,
            p.origin.y,
            p.origin.z,
            e->v.angles[0],
            e->v.angles[1],
            e->v.angles[2],
            v.normal.x,
            v.normal.y,
            v.normal.z);
        pr_global_struct->self  = EDICT_TO_PROG(e);
        pr_global_struct->other = EDICT_TO_PROG(player);
        PR_ExecuteProgram(e->v.use);
    }
    extra.tries = 0;
    nextExtra("x_pillar", 1);
}

void extraPillar()
{
    // (moving: 2 units up from where it lay, shot then)
    LampView v;
    (void)serverLamp(extra.pillar, v);
    if (za::abs(v.centre.z - extra.pillarZ) < 2.0 && ++extra.tries < 300)
    {
        nextExtra("x_pillar", 1);
        return;
    }
    extra.tries = 0;
    Con_Printf("shootlights2: pillar lamp %d (model %d, entity %d) rising, at %.0f %.0f %.0f: shot\n",
               extra.pillar,
               v.sub,
               extra.pillarEnt,
               v.centre.x,
               v.centre.y,
               v.centre.z);
    extra.t.check(za::abs(v.centre.z - extra.pillarZ) >= 2.0, name2, "the pillar rising");
    extra.pillarZ = v.centre.z;
    bullet(glm::vec3{v.centre}, glm::vec3{-v.normal}, 100.f, extra.pillarEnt > 0 ? EDICT_NUM(extra.pillarEnt) : nullptr);
    nextExtra("x_pillar1", 2);
}

// The player beside the pillar's lamp (shootlights6: its entity is sent and drawn only in his sight), or back.
void standByPillar(bool back)
{
    edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
    LampView v;
    if (!player || !serverLamp(extra.pillar, v))
    {
        return;
    }
    const glm::vec3 c{v.centre}, n{v.normal};
    const trace_t   room = worldtrace::serverLine(c + n * 1.f, c + n * 100.f);
    geom::store(back ? extra.stood : c + n * (1.f + room.fraction * 80.f), player->v.origin);
    geom::store(glm::vec3{0.f}, player->v.velocity);
    SV_LinkEdict(player, false);
}

void extraPillar1()
{
    if (const edict_t* player = progs::placementPlayer(Cmd_LocalSeat()))
    {
        extra.stood = glm::vec3{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    }
    standByPillar(false);
    extra.t.check(serverBroken(extra.pillar) && carveobs::view().lighting.clientBroken(extra.pillar),
                  name2,
                  "the rising pillar's lamp broken");
    extra.was   = carveobs::view().lighting.counts();
    extra.tries = 0;
    nextExtra("x_pillar2", 1);
    // (turning to it: the turning stick, some frames; extraPillar2 waits for it. After nextExtra: the text inserted
    // last runs first)
    LampView v;
    if (serverLamp(extra.pillar, v))
    {
        Cbuf_InsertText(va("vr_mock_turn_to %.0f\n",
                           static_cast<double>(glm::degrees(
                               glm::atan(static_cast<float>(-v.normal.y), static_cast<float>(-v.normal.x))))));
    }
}

void extraPillar2()
{
    // (until it stops, the same place 10 frames, and the player has turned to it: a model out of his view is not drawn)
    standByPillar(false);
    LampView v;
    (void)serverLamp(extra.pillar, v);
    extra.tries++;
    if (za::abs(v.centre.z - extra.area) > 0.01)
    {
        extra.area = v.centre.z;
        extra.step = extra.tries;
    }
    if ((extra.tries - extra.step < 10 || carveobs::view().lighting.clientDarkArea(extra.pillar) <= 0.0) && extra.tries < 600)
    {
        nextExtra("x_pillar2", 1);
        return;
    }
    extra.tries = 0;
    Con_Printf(
        "shootlights2: the pillar's lamp moved from z %.0f (broken) to %.0f; drawn dark %d times since, over %.1f "
        "square units\n",
        extra.pillarZ,
        v.centre.z,
        carveobs::view().lighting.counts().drawn - extra.was.drawn,
        carveobs::view().lighting.clientDarkArea(extra.pillar));
    extra.t.check(za::abs(v.centre.z - extra.pillarZ) >= 4.0, name2, "the pillar went on rising after the break");
    extra.t.check(serverBroken(extra.pillar) && carveobs::view().lighting.clientBroken(extra.pillar) &&
                      carveobs::view().lighting.clientDarkArea(extra.pillar) > 4.0 &&
                      carveobs::view().lighting.counts().drawn > extra.was.drawn,
                  name2,
                  "the pillar's lamp still broken, drawn dark as it moved");
    nextExtra("x_gone", 1);
}

void extraShotgun0()
{
    for (int i = 0; i < serverLamps() && extra.shot < 0; i++)
    {
        LampView s;
        bool     tried = i == extra.melee;
        for (const int k : extra.tried)
        {
            tried = tried || k == i;
        }
        int beside = 0;
        for (int j = 0; j < serverLamps() && !tried && serverLamp(i, s) && !q_strcasecmp(s.texture, "tlight02"); j++)
        {
            LampView o;
            beside += j != i && serverLamp(j, o) && o.surface == s.surface && o.ti == s.ti && o.tj == s.tj &&
                              !serverBroken(j) && !serverBroken(i)
                          ? 1
                          : 0;
        }
        extra.shot = beside >= 2 ? i : -1;
    }
    LampView v;
    if (!extra.t.check(serverLamp(extra.shot, v), name2, "a tlight02 lamp for the shotgun"))
    {
        extra.t.verdict(name2);
        return;
    }
    shoot(extra.shot, 12.f); // (hit before: the blast's pellets finish it)
    nextExtra("x_shotgun1");
}

void extraShotgun1()
{
    LampView v;
    (void)serverLamp(extra.shot, v);
    extra.was = carveobs::view().lighting.counts();
    // (a super shotgun's 14 pellets of 4: 3 on the lamp, the rest on the other lamps of its tile, none broken by them)
    int pellets = 0;
    for (int i = 0; i < serverLamps() && pellets < 11; i++)
    {
        LampView s;
        if (i != extra.shot && serverLamp(i, s) && s.surface == v.surface && s.ti == v.ti && s.tj == v.tj &&
            !serverBroken(i))
        {
            for (int k = 0; k < 3 && pellets < 11; k++, pellets++)
            {
                shoot(i, 4.f);
            }
        }
    }
    for (int k = 0; k < 3; k++)
    {
        shoot(extra.shot, 4.f);
    }
    Con_Printf("shootlights2: shotgun: 3 pellets on lamp %d, %d on its tile's others\n", extra.shot, pellets);
    nextExtra("x_shotgun2");
}

void extraShotgun2()
{
    const Counts& c = carveobs::view().lighting.counts();
    Con_Printf("shootlights2: shotgun: %d breaks, %d break sounds, %d sounds in all\n",
               c.breaks - extra.was.breaks,
               c.breakSounds - extra.was.breakSounds,
               c.sounds - extra.was.sounds);
    extra.t.check(serverBroken(extra.shot) && c.breaks == extra.was.breaks + 1, name2, "shotgun: the lamp broken");
    extra.t.check(c.breakSounds == extra.was.breakSounds + 1,
                  name2,
                  "shotgun: its one break sound, the pellets' hits beside it");
    extra.t.verdict(name2);
}

// vr_shootlights_test aimat <x y z> <pitch yaw>: his save's aim (lightbug0-2.sav: the hand's place and turn): the lamp
// there shot (a bullet on what the line meets: the world or a brush model) -- broken? "shootlights_aim: N passed, M failed"
void aimAt(const glm::vec3& from, float pitch, float yaw)
{
    extra                  = Extra{};
    testkit::Tally& t      = extra.t;
    edict_t*        player = progs::placementPlayer(Cmd_LocalSeat());
    vec3_t          ang{pitch, yaw, 0.f}, fwd, right, up;
    AngleVectors(ang, fwd, right, up);
    const glm::vec3 d{fwd[0], fwd[1], fwd[2]};
    const trace_t   tr = worldtrace::serverLine(from, from + d * 2048.f, player, MOVE_NOMONSTERS);
    const glm::vec3 end{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    edict_t*        hit = tr.ent ? tr.ent : EDICT_NUM(0);
    extra.was           = carveobs::view().lighting.counts();
    extra.step          = 0;
    for (int i = 0; i < serverLamps(); i++)
    {
        extra.step += serverBroken(i) ? 1 : 0;
    }
    Con_Printf("shootlights_aim: from %.0f %.0f %.0f at %.0f %.0f: met %.0f %.0f %.0f, entity %d (%s)\n",
               static_cast<double>(from.x),
               static_cast<double>(from.y),
               static_cast<double>(from.z),
               static_cast<double>(pitch),
               static_cast<double>(yaw),
               static_cast<double>(end.x),
               static_cast<double>(end.y),
               static_cast<double>(end.z),
               NUM_FOR_EDICT(hit),
               PR_GetString(hit->v.classname));
    t.check(tr.fraction < 1.f, "shootlights_aim", "the aim meets something");
    if (player) // (shootlights6: his own shot, from there: the loose lamps on its way)
    {
        const int       self = pr_global_struct->self;
        const glm::vec3 was{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
        geom::store(from, player->v.origin);
        pr_global_struct->self = EDICT_TO_PROG(player);
        bullet(end, d, 100.f, hit);
        geom::store(was, player->v.origin);
        pr_global_struct->self = self;
    }
    Cbuf_InsertText("wait\nwait\nvr_shootlights_test aimed\n");
}

void aimed()
{
    testkit::Tally& t   = extra.t;
    int             now = 0;
    for (int i = 0; i < serverLamps(); i++)
    {
        now += serverBroken(i) ? 1 : 0;
    }
    for (int i = 0; i < serverLamps(); i++) // (the lamps broken now: the first one's texture)
    {
        LampView v;
        if (serverBroken(i) && serverLamp(i, v))
        {
            Con_Printf("shootlights_aim: broken lamp %d \"%s\" model %d at %.0f %.0f %.0f%s\n",
                       i,
                       v.texture,
                       v.sub,
                       v.centre.x,
                       v.centre.y,
                       v.centre.z,
                       carveobs::view().lighting.clientBroken(i) ? " (client: broken)" : "");
        }
    }
    t.check(now > extra.step, "shootlights_aim", "the lamp he aimed at broken");
    t.check(carveobs::view().lighting.counts().breaks > extra.was.breaks, "shootlights_aim", "the client saw it break");
    t.verdict("shootlights_aim");
}

// The lamps of lamp `i`'s face (its surface and texture), `i` first.
[[nodiscard]] za::Vector<int> faceLamps(int i)
{
    za::Vector<int> out;
    LampView        v;
    if (!serverLamp(i, v))
    {
        return out;
    }
    out.pushBack(i);
    for (int j = 0; j < serverLamps(); j++)
    {
        LampView o;
        if (j != i && serverLamp(j, o) && o.surface == v.surface && o.sub == v.sub && !q_strcasecmp(o.texture, v.texture))
        {
            out.pushBack(j);
        }
    }
    return out;
}


// vr_shootlights_test review strip|faces|glass (shootlights4: qvr-kit/review/repo_review/shootlights2's pictures): each pose, its head
// turned to the lamp, the relight idle (settle), a screenshot; "shootlights_review: done" after the last.
void review(const char* what)
{
    test.reviewSteps.clear();
    const auto posed = [](const char* args)
    {
        test.reviewSteps.pushBack(za::String{
            va("vr_shootlights_test pose %s\nwait\nwait\nvr_shootlights_test pose lookat\n"
               "vr_shootlights_test settle\n",
               args)});
    };
    if (!q_strcasecmp(what, "strip"))
    {
        for (int n = 0; n <= 4; n++)
        {
            posed(va("strip %d", n));
        }
    }
    else if (!q_strcasecmp(what, "faces"))
    {
        posed("face tlight02 56");
        posed("face tlight07 56");
        posed("face tlight11 56");
        posed("face tlight10 72");
    }
    else // (glass: the band broken close by, two frames' bursts)
    {
        posed("bandnear"); // (the before, turned to it)
        test.reviewSteps.pushBack(za::String{
            "vr_shootlights_test pose bandbreak\nwait\nwait\nwait\nscreenshot\n"
            "wait\nwait\nwait\nwait\nwait\nwait\nscreenshot\nwait\n"
            "vr_shootlights_test settle\n"});
    }
    test.reviewSteps.pushBack(za::String{"echo shootlights_review: done\n"});
    Cbuf_InsertText(test.reviewSteps[0].cStr());
    test.reviewSteps.erase(test.reviewSteps.begin());
}

// vr_shootlights_test settle: once the relight is idle, a screenshot, then the review's next step.
void settle()
{
    if (Cmd_Argc() >= 3) // (settle <yaw>: a turn the script asked for, vr_mock_turn_to's)
    {
        test.poseYaw = atof(Cmd_Argv(2));
        test.turned  = false;
    }
    double off = test.poseYaw - static_cast<double>(carveobs::view().lighting.playSpaceYaw());
    off -= 360.0 * glm::floor((off + 180.0) / 360.0);
    test.turned = test.turned || glm::abs(off) < 3.0;
    if ((!carveobs::view().relight.idle() || !test.turned) && ++test.tries < 2000)
    {
        Cbuf_InsertText("wait\nvr_shootlights_test settle\n");
        return;
    }
    test.tries = 0;
    za::String s{"wait\nwait\nscreenshot\nwait\n"};
    if (!test.reviewSteps.empty())
    {
        s += test.reviewSteps[0];
        test.reviewSteps.erase(test.reviewSteps.begin());
    }
    Cbuf_InsertText(s.cStr());
}

// vr_shootlights_test pose lamp|band|glass|...; the review's (shootlights4): pose strip <0-4> (light 61's four
// tlight02 lamps, that many broken, the room seen), pose face <texture part> <back> (every lamp of that texture's
// first face broken, seen from `back` units: the leftover rims).
void pose(const char* what)
{
    if (!q_strcasecmp(what, "strip"))
    {
        const int       n = Cmd_Argc() >= 4 ? atoi(Cmd_Argv(3)) : 0;
        za::Vector<int> four;
        (void)fourLampLight(four, false);
        for (int k = 0; k < static_cast<int>(four.size()) && k < n; k++)
        {
            shoot(four[static_cast<za::SizeT>(k)], 100.f);
        }
        if (four.size() >= 2)
        {
            view(four[1], 200.0);
        }
        return;
    }
    if (!q_strcasecmp(what, "face"))
    {
        const int  i   = findLike(Cmd_Argc() >= 4 ? Cmd_Argv(3) : "tlight02", 0);
        const auto all = faceLamps(i);
        for (const int j : all)
        {
            shoot(j, 100.f);
        }
        view(i, Cmd_Argc() >= 5 ? atof(Cmd_Argv(4)) : 64.0);
        return;
    }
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

// ---- shootlights5 --------------------------------------------------------------------------------------------------

struct Five
{
    testkit::Tally t;
    int            lamp{-1}, light{-1}, tries{0};
    glm::vec3      probeAt{0.f}, probeNormal{0.f, 0.f, 1.f};
    float          before{0.f}, strong{0.f};
};
Five five; // seat-shared (the self-test's)

[[nodiscard]] const texture_t* worldTexture(const char* name)
{
    const qmodel_t* m = sv.worldmodel;
    for (int i = 0; m && i < m->numtextures; i++)
    {
        if (m->textures[i] && !q_strcasecmp(m->textures[i]->name, name))
        {
            return m->textures[i];
        }
    }
    return nullptr;
}

// lampverdicts: his lamp review held to the engine, map after map (the list is lamp_verdicts_test.py's, its maps
// together): each line `<map> <texture> <1|0> <lamp texels|-> <the mask's fnv|-> <1: on the map's faces>`.
struct Verdicts
{
    testkit::Tally t;
    char           path[MAX_OSPATH]{};
    int            maps{0};
};
Verdicts verdicts; // seat-shared (the self-test's)

[[nodiscard]] int lampsNamed(const char* name);
void              fiveNext(const char* phase, int waits = 2);


// A list's walk, map after map: each map's lines checked, the next loaded. `what`: its tally's name; `phase`: its command
// (vr_shootlights_test <phase> <file> [map]; no map: the first one's begun); `line`: a line's words after its map.
void walkList(const char* what, const char* phase, void (*line)(const char* what, const char* here, files::Words& words))
{
    if (Cmd_Argc() < 4)
    {
        verdicts = Verdicts{};
        q_strlcpy(verdicts.path, Cmd_Argc() >= 3 ? Cmd_Argv(2) : "", sizeof(verdicts.path));
    }
    const char*      here = Cmd_Argc() >= 4 ? Cmd_Argv(3) : "";
    za::Vector<char> text;
    if (!verdicts.t.check(files::readBytes(verdicts.path, text), what, "the list read"))
    {
        verdicts.t.verdict(what);
        return;
    }
    const bool loaded = !here[0] || !q_strcasecmp(sv.name, here);
    verdicts.t.check(loaded, what, va("map %s loaded (%s)", here, sv.name));
    bool       past = !here[0];
    za::String next;
    files::forLines(za::StringView{text.data(), text.size()},
                    [&](const za::StringView row)
    {
        files::Words words{row};
        za::String   map;
        if (!words.next(map))
        {
            return;
        }
        if (q_strcasecmp(map.cStr(), here))
        {
            if (past && next.empty())
            {
                next = map;
            }
            return;
        }
        past = true;
        if (loaded)
        {
            line(what, here, words);
        }
    });
    verdicts.maps += here[0] ? 1 : 0;
    Con_Printf("%s: %s done, %d maps, %d failed\n", what, here[0] ? here : "-", verdicts.maps, verdicts.t.failed);
    if (next.empty())
    {
        verdicts.t.verdict(what);
        return;
    }
    za::String q = va("map %s\n", Cmd_Quote(next.cStr()));
    for (int k = 0; k < 15; k++)
    {
        q += "wait\n";
    }
    q += va("vr_shootlights_test %s %s %s\n", phase, verdicts.path, next.cStr());
    Cbuf_AddText(q.cStr());
}

// One line of his lamp review: the texture's lamps as it says.
void verdictLine(const char* what, const char* here, files::Words& words)
{
    za::String name, want, texels, hash, faces;
    if (!words.next(name) || !words.next(want) || !words.next(texels) || !words.next(hash) || !words.next(faces))
    {
        return;
    }
    const texture_t* tx = worldTexture(name.cStr());
    if (!verdicts.t.check(tx != nullptr, what, va("%s on %s", name.cStr(), here)))
    {
        return;
    }
    const bool shot = shootable(tx, false); // (a screen it may be: the screens' own review)
    if (want.cStr()[0] == '0')
    {
        verdicts.t.check(!shot, what, va("%s (%s): no lamp", name.cStr(), here));
        return;
    }
    za::Vector<za::U8> mask;
    lampMask(tx, mask);
    int on = 0;
    for (const za::U8 m : mask)
    {
        on += m;
    }
    char fnv[24];
    q_snprintf(fnv, sizeof(fnv), "%016llx", diskcache::fnv(diskcache::fnvStart, mask.data(), mask.size()));
    verdicts.t.check(shot && lampsOf(tx) > 0, what, va("%s (%s): a lamp, shot out", name.cStr(), here));
    verdicts.t
        .check(texels.cStr()[0] == '-' || (on == atoi(texels.cStr()) && !strcmp(fnv, hash.cStr())),
               what,
               va("%s (%s): its lamps as the page showed them (%d texels, %s; %s)", name.cStr(), here, on, texels.cStr(), fnv));
    if (!verdicts.t.check(faces.cStr()[0] != '1' || lampsNamed(name.cStr()) > 0,
                          what,
                          va("%s (%s): lamps on the map's faces", name.cStr(), here)))
    {
        const qmodel_t& m = *sv.worldmodel;
        for (int i = 0, said = 0; i < m.numsurfaces && said < 4; i++)
        {
            const msurface_t& s = m.surfaces[i];
            if (s.texinfo && s.texinfo->texnum >= 0 && m.textures[s.texinfo->texnum] == tx)
            {
                said++;
                Con_Printf("lamp_verdicts:   face %d: flags %x, %d edges, s (%g %g %g %g) t (%g %g %g %g)\n",
                           i,
                           s.flags,
                           s.numedges,
                           static_cast<double>(s.texinfo->vecs[0][0]),
                           static_cast<double>(s.texinfo->vecs[0][1]),
                           static_cast<double>(s.texinfo->vecs[0][2]),
                           static_cast<double>(s.texinfo->vecs[0][3]),
                           static_cast<double>(s.texinfo->vecs[1][0]),
                           static_cast<double>(s.texinfo->vecs[1][1]),
                           static_cast<double>(s.texinfo->vecs[1][2]),
                           static_cast<double>(s.texinfo->vecs[1][3]));
            }
        }
    }
}

void verdictsStep()
{
    walkList("lamp_verdicts", "verdicts", verdictLine);
}

// ---- screens: the computer screens (screens.txt; Misc/quakevr/screen_verdicts_test.py makes the lists) ---------------

// Screen `l`'s place at texel `u`, `v` of its area (on its face's plane, also past its edge).
[[nodiscard]] glm::dvec3 screenPoint(const Lamp& l, const Region& g, double u, double v)
{
    // (its polygon's corners carry both: the plane's map from three of them)
    const glm::dvec2 want{u / g.w, v / g.h};
    for (za::SizeT k = 2; k < l.poly.size(); k++)
    {
        const glm::dvec2 a{l.uv[0]}, b = glm::dvec2{l.uv[k - 1]} - a, c = glm::dvec2{l.uv[k]} - a, d = want - a;
        const double     det = b.x * c.y - b.y * c.x;
        if (za::abs(det) > 1e-3)
        {
            const double     s = (d.x * c.y - d.y * c.x) / det, t = (b.x * d.y - b.y * d.x) / det;
            const glm::dvec3 o{l.poly[0]};
            return o + (glm::dvec3{l.poly[k - 1]} - o) * s + (glm::dvec3{l.poly[k]} - o) * t;
        }
    }
    return l.centre;
}

// One line of the screens' list: `<texture> <screens> <their texels> <the screens' mask's fnv> <1: on the map's
// faces>`: each screen one region, exactly its area (0: none of it a screen); on the faces, shots all over it and round
// it meet that screen on its glass only, its frame and the wall no screen.
void screenLine(const char* what, const char* here, files::Words& words)
{
    za::String name, screens, texels, hash, faces;
    if (!words.next(name) || !words.next(screens) || !words.next(texels) || !words.next(hash) || !words.next(faces))
    {
        return;
    }
    const texture_t* tx = worldTexture(name.cStr());
    if (!verdicts.t.check(tx != nullptr, what, va("%s on %s", name.cStr(), here)))
    {
        return;
    }
    za::Vector<za::U8> mask;
    screenMask(tx, mask);
    int on = 0, count = 0;
    for (const za::U8 m : mask)
    {
        on += m != noRegion ? 1 : 0;
        count = m != noRegion ? za::max(count, m + 1) : count;
    }
    char fnv[24];
    q_snprintf(fnv, sizeof(fnv), "%016llx", diskcache::fnv(diskcache::fnvStart, mask.data(), mask.size()));
    verdicts.t.check(count == atoi(screens.cStr()) && on == atoi(texels.cStr()) &&
                         (hash.cStr()[0] == '-' || !strcmp(fnv, hash.cStr())),
                     what,
                     va("%s (%s): %d screens, %d texels, %s (want %s, %s, %s)",
                        name.cStr(),
                        here,
                        count,
                        on,
                        fnv,
                        screens.cStr(),
                        texels.cStr(),
                        hash.cStr()));
    const World* w    = serverWorld();
    int          seen = 0, shots = 0, wrong = 0, glass = 0;
    for (int i = 0; w && i < serverLamps(); i++)
    {
        const Lamp&     l  = w->lamps[static_cast<za::SizeT>(i)];
        const Region&   g  = w->region(l);
        const TexLamps& tl = w->textures[static_cast<za::SizeT>(l.texture)];
        if (!g.screen || tl.tex != tx || l.poly.size() < 3)
        {
            continue;
        }
        if (++seen > 8)
        {
            continue; // (counted; eight of them shot all over)
        }
        for (int v = -4; v < g.h + 4; v += g.h > 64 ? 3 : 2)
        {
            for (int u = -4; u < g.w + 4; u += g.w > 64 ? 3 : 2)
            {
                const glm::dvec3 p = screenPoint(l, g, u + 0.5, v + 0.5), a = p + l.normal * 1.0, b = p - l.normal * 1.0;
                glm::dvec3 hit{0.0};
                if (surfaceOn(*w, *w->model, l.sub, a, b, hit, false) != l.surface)
                {
                    continue; // (past the face's edge)
                }
                const int    met = l.sub == 0 ? lampAlong(*w, *w->model, a, b, hit)
                                              : lampOnSub(*w, *w->model, l.sub, a, b, hit);
                const int    x = ((g.x0 + u) % tl.W + tl.W) % tl.W, y = ((g.y0 + v) % tl.H + tl.H) % tl.H;
                const za::U8 want = tl.label[static_cast<za::SizeT>(y * tl.W + x)];
                const bool   on   = want != noRegion && tl.regions[want].screen;
                const bool   own  = on && u >= 0 && v >= 0 && u < g.w && v < g.h;
                const Lamp*  got  = met >= 0 ? &w->lamps[static_cast<za::SizeT>(met)] : nullptr;
                shots++;
                glass += own ? 1 : 0;
                wrong += own ? (got && got->cluster == l.cluster ? 0 : 1)
                             : (on ? (got && got->region == want ? 0 : 1) : (got && w->region(*got).screen ? 1 : 0));
            }
        }
    }
    Con_Printf("%s: %s (%s): %d screens on the faces, %d shots, %d on the glass, %d wrong\n",
               what,
               name.cStr(),
               here,
               seen,
               shots,
               glass,
               wrong);
    verdicts.t.check((faces.cStr()[0] != '1' || count == 0 || glass > 0) && wrong == 0,
                     what,
                     va("%s (%s): its glass met all over, nothing beside it (%d of %d wrong)", name.cStr(), here, wrong, shots));
}

void screensStep()
{
    walkList("screens", "screens", screenLine);
}

constexpr const char* shotName = "screens_shot";

// The first whole screen of `want`'s ("*": any) on the world's walls; -1 none.
[[nodiscard]] int wholeScreen(const char* want)
{
    const int    n = serverLamps();
    const World* w = serverWorld();
    for (int i = 0; w && i < n; i++)
    {
        const Lamp&   l = w->lamps[static_cast<za::SizeT>(i)];
        const Region& g = w->region(l);
        if (g.screen && l.sub == 0 && !l.loose && za::abs(l.normal.z) < 0.5 && l.weight > g.texels * 0.98 &&
            !serverBroken(i) &&
            (want[0] == '*' || !q_strcasecmp(w->textures[static_cast<za::SizeT>(l.texture)].tex->name, want)))
        {
            return i;
        }
    }
    return -1;
}

// vr_shootlights_test screens_view <texture> [units]: the view on a whole screen of it; screens_break: that screen shot
// out (pictures).
void screensView()
{
    test.lamp = wholeScreen(Cmd_Argc() >= 3 ? Cmd_Argv(2) : "*");
    view(test.lamp, Cmd_Argc() >= 4 ? atof(Cmd_Argv(3)) : 72.0);
}

void screensBreak()
{
    shoot(test.lamp, 100.f);
}

// (after vr_texstudio test screens, whose screen it shot: the game's own list again)
void shotVerdict()
{
    if (strcmp(geomodtex::screensFileName(), "data/screens.txt") != 0)
    {
        Cbuf_InsertText("vr_texstudio test done\n");
    }
    test.t.verdict(shotName);
}

// vr_shootlights_test screens_shot [texture]: a whole screen of the map shot on its frame (whole), then in a corner of
// its glass: all of it broken and dark, no other; kept by a save.
void screensShot()
{
    test.t           = testkit::Tally{};
    test.tries       = 0;
    const char* want = Cmd_Argc() >= 3 ? Cmd_Argv(2) : "*";
    test.lamp        = wholeScreen(want);
    if (!test.t.check(test.lamp >= 0, shotName, va("a whole screen of \"%s\" on the map", want)))
    {
        shotVerdict();
        return;
    }
    const World*  w = serverWorld();
    const Lamp&   l = w->lamps[static_cast<za::SizeT>(test.lamp)];
    const Region& g = w->region(l);
    Con_Printf("%s: lamp %d \"%s\" at %.0f %.0f %.0f\n",
               shotName,
               test.lamp,
               w->textures[static_cast<za::SizeT>(l.texture)].tex->name,
               l.centre.x,
               l.centre.y,
               l.centre.z);
    for (const double off : {-1.5, g.w + 1.5})
    {
        bullet(glm::vec3{screenPoint(l, g, off, g.h * 0.5)}, glm::vec3{-l.normal}, 1000.f);
    }
    fiveNext("screens_shot1", 3);
}

// The broken lamps of the map that are not `l`'s, listed.
[[nodiscard]] int othersBroken(const World* w, const Lamp& l, const char* when)
{
    int n = 0;
    for (int i = 0; i < serverLamps(); i++)
    {
        const Lamp& o = w->lamps[static_cast<za::SizeT>(i)];
        if (o.cluster == l.cluster || !serverBroken(i))
        {
            continue;
        }
        n++;
        Con_Printf("%s: %s: lamp %d \"%s\" region %d at %.0f %.0f %.0f broken too\n",
                   shotName,
                   when,
                   i,
                   w->textures[static_cast<za::SizeT>(o.texture)].tex->name,
                   o.region,
                   o.centre.x,
                   o.centre.y,
                   o.centre.z);
    }
    return n;
}

void screensShot1()
{
    const World*  w = serverWorld();
    const Lamp&   l = w->lamps[static_cast<za::SizeT>(test.lamp)];
    const Region& g = w->region(l);
    test.t.check(!serverBroken(test.lamp), shotName, "shot on its frame, left and right: whole");
    test.others = othersBroken(w, l, "shot on its frame"); // (a lamp beside it may be hit there)
    test.was    = carveobs::view().lighting.counts();
    int in      = 5; // (texels from its corner: on the glass, not where the corner is cut)
    while (in < za::min(g.w, g.h) / 2 && !g.mask[static_cast<za::SizeT>((g.h - in) * g.w + g.w - in)])
    {
        in++;
    }
    bullet(glm::vec3{screenPoint(l, g, g.w - in + 0.5, g.h - in + 0.5)}, glm::vec3{-l.normal}, 100.f);
    fiveNext("screens_shot2", 3);
}

void screensShot2()
{
    const World* w = serverWorld();
    if (!carveobs::view().lighting.clientBroken(test.lamp) && ++test.tries < 200)
    {
        fiveNext("screens_shot2", 1);
        return;
    }
    test.tries    = 0;
    const Lamp& l = w->lamps[static_cast<za::SizeT>(test.lamp)];
    test.t.check(serverBroken(test.lamp) && carveobs::view().lighting.clientBroken(test.lamp),
                 shotName,
                 "shot in a corner of its glass: broken");
    double all = 0.0, dark = 0.0;
    int    parts = 0;
    for (int i = 0; i < serverLamps(); i++)
    {
        const Lamp& o = w->lamps[static_cast<za::SizeT>(i)];
        if (o.cluster != l.cluster)
        {
            continue;
        }
        parts++;
        dark += carveobs::view().lighting.clientDarkArea(i);
        for (za::SizeT v = 1; v + 1 < o.poly.size(); v++)
        {
            all += 0.5 * static_cast<double>(glm::length(glm::cross(o.poly[v] - o.poly[0], o.poly[v + 1] - o.poly[0])));
        }
    }
    test.t.check(all > 0.0 && za::abs(dark - all) < all * 0.01,
                 shotName,
                 va("all of it dark: %.0f of %.0f square units, %d parts", dark, all, parts));
    const int others = othersBroken(w, l, "shot on its glass") - test.others;
    test.t.check(others == 0, shotName, va("nothing else broken by it (%d)", others));
    const Counts& now = carveobs::view().lighting.counts();
    test.t.check(now.breakSounds == test.was.breakSounds + 1, shotName, "one break sound");
    test.was = now;
    Cbuf_InsertText(
        va("save %s\nload %s\nwait\nwait\nvr_shootlights_test screens_shot3\n", Cmd_Quote(save), Cmd_Quote(save)));
}

void screensShot3()
{
    if (!carveobs::view().lighting.clientBroken(test.lamp) && ++test.tries < 600)
    {
        fiveNext("screens_shot3", 1);
        return;
    }
    test.t.check(serverBroken(test.lamp) && carveobs::view().lighting.clientBroken(test.lamp) &&
                     carveobs::view().lighting.counts().breaks == test.was.breaks,
                 shotName,
                 "saved and loaded: broken, without a sound");
    shotVerdict();
}

[[nodiscard]] int lampsNamed(const char* name)
{
    int n = 0;
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        n += serverLamp(i, v) && !q_strcasecmp(v.texture, name) ? 1 : 0;
    }
    return n;
}

void fiveDetect()
{
    five = Five{};
    for (int a = 2; a < Cmd_Argc(); a++)
    {
        char name[32];
        q_strlcpy(name, Cmd_Argv(a), sizeof(name));
        name[0]       = name[0] == '%' ? '{' : name[0]; // (the console takes a "{" for a token of its own: "%mgrate2")
        char*      eq = strchr(name, '=');
        const bool want = !eq || eq[1] != '0';
        if (eq)
        {
            *eq = 0;
        }
        const texture_t* t     = worldTexture(name);
        const int        lamps = t ? lampsOf(t) : -1;
        const bool       shot  = t && shootable(t);
        const int        onMap = t ? lampsNamed(t->name) : 0;
        Con_Printf("shootlights5_detect: %s: %d lamps a tile, %d on the map, %s (want %s)\n",
                   name,
                   lamps,
                   onMap,
                   shot ? "shot out" : "not shot",
                   want ? "lamps" : "none");
        five.t.check(!t || !want || onMap > 0, "shootlights5_detect", va("%s: lamps on the map's faces", name));
        five.t.check(t != nullptr, "shootlights5_detect", va("%s on this map", name));
        five.t.check(t && (want ? lamps > 0 && shot : !shot),
                     "shootlights5_detect",
                     va("%s %s", name, want ? "a lamp" : "no lamp"));
    }
    five.t.verdict("shootlights5_detect");
}

void fivePaint(const char* name)
{
    five                = Five{};
    testkit::Tally&  t  = five.t;
    const texture_t* tx = worldTexture(name);
    if (!t.check(tx != nullptr, "shootlights5_paint", "the texture on this map"))
    {
        t.verdict("shootlights5_paint");
        return;
    }
    const int          W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    const int          foundLamps = lampsOf(tx);
    int                w = 0, h = 0;
    za::Vector<za::U8> had, mask(static_cast<za::SizeT>(W) * static_cast<za::SizeT>(H), 0), back;
    const bool         hadPaint = geomodtex::paintOf(name, w, h, had);
    for (int y = 2; y < 6; y++)
    {
        for (int x = 2; x < 6; x++)
        {
            mask[static_cast<za::SizeT>(y * W + x)] = 1;
        }
    }
    t.check(geomodtex::setPaint(name, W, H, mask), "shootlights5_paint", "lamp_paint.txt written");
    geomodtex::load(); // (read back from the file)
    const bool kept = geomodtex::paintOf(name, w, h, back) && w == W && h == H && back.size() == mask.size();
    bool       same = kept;
    for (za::SizeT i = 0; kept && i < mask.size(); i++)
    {
        same = same && (back[i] != 0) == (mask[i] != 0);
    }
    t.check(same, "shootlights5_paint", "the painted lamps read back from lamp_paint.txt");
    const int  painted = lampsOf(tx);
    const int  onMap   = lampsNamed(name);
    const bool shot    = shootable(tx);
    Con_Printf("shootlights5_paint: %s %dx%d: found %d lamps a tile, painted %d (%s), the map's lamps of it %d\n",
               name,
               W,
               H,
               foundLamps,
               painted,
               shot ? "shot out" : "not shot",
               onMap);
    t.check(painted == 1, "shootlights5_paint", "one lamp a tile, the painted block");
    t.check(shot, "shootlights5_paint", "shot out (auto)");
    t.check(onMap > 0, "shootlights5_paint", "the server's world has lamps of it");
    (void)geomodtex::setPaint(name, hadPaint ? w : 0, hadPaint ? h : 0, had); // (as it was)
    t.check(lampsOf(tx) == foundLamps, "shootlights5_paint", "the paint cleared: as found again");
    t.verdict("shootlights5_paint");
}

void fiveNext(const char* phase, int waits)
{
    za::String q;
    for (int k = 0; k < waits; k++)
    {
        q += "wait\n";
    }
    q += va("vr_shootlights_test %s\n", phase);
    Cbuf_InsertText(q.cStr());
}

[[nodiscard]] bool fiveSettled(const char* phase)
{
    if ((carveobs::view().lighting.busy() || !carveobs::view().relight.idle()) && ++five.tries < 2000)
    {
        fiveNext(phase, 1);
        return false;
    }
    five.tries = 0;
    return true;
}

[[nodiscard]] float fiveProbe()
{
    glm::vec3 now, compiled, shown;
    (void)carveobs::view().relight.probe(five.probeAt, five.probeNormal, now, compiled, shown, nullptr);
    return sum(now);
}

void fiveStrength()
{
    five       = Five{};
    five.lamp  = findLamp("tlight02", true, nullptr);
    five.light = five.lamp >= 0 ? ownLight(five.lamp) : -1;
    if (!five.t.check(five.light >= 0, "shootlights5_strength", "a tlight02 lamp with a light of its own"))
    {
        five.t.verdict("shootlights5_strength");
        return;
    }
    brushlight::LightView l;
    (void)carveobs::view().lightView(five.light, l);
    const trace_t tr   = worldtrace::serverLine(glm::vec3{l.origin}, glm::vec3{l.origin} - glm::vec3{0.f, 0.f, 512.f});
    five.probeAt       = glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    five.probeNormal   = glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    five.before        = fiveProbe();
    geomodtex::Marks m = geomodtex::marksOf("tlight02");
    m.lightStrength    = 2.f;
    five.t.check(geomodtex::set("tlight02", m), "shootlights5_strength", "Light Strength 2 kept");
    fiveNext("s5_strength1", 4);
}

void fiveStrength1()
{
    if (!fiveSettled("s5_strength1"))
    {
        return;
    }
    five.strong = fiveProbe();
    Con_Printf("shootlights5_strength: light %d (gain %.2f): the floor under it %.0f, at strength 2 %.0f\n",
               five.light,
               carveobs::view().lighting.lightGain(five.light),
               static_cast<double>(five.before),
               static_cast<double>(five.strong));
    five.t.check(za::abs(carveobs::view().lighting.lightGain(five.light) - 2.0) < 0.01,
                 "shootlights5_strength",
                 "its light's gain 2");
    five.t.check(five.strong > five.before * 1.25f, "shootlights5_strength", "the floor under it brighter (relit)");
    geomodtex::Marks m = geomodtex::marksOf("tlight02");
    m.lightStrength    = 1.f;
    (void)geomodtex::set("tlight02", m);
    fiveNext("s5_strength2", 4);
}

void fiveStrength2()
{
    if (!fiveSettled("s5_strength2"))
    {
        return;
    }
    const float now = fiveProbe();
    Con_Printf("shootlights5_strength: back at 1: %.0f\n", static_cast<double>(now));
    five.t.check(za::abs(now - five.before) < five.before * 0.05f, "shootlights5_strength", "back at 1: as compiled");
    five.t.verdict("shootlights5_strength");
}

// lightsroom: one blast among several lights.
struct Blast
{
    testkit::Tally  t;
    int             lamp{-1}, light{-1};
    za::Vector<int> near, far, farLights;
    int             tries{0};
};
Blast blastTest; // seat-shared: the self-test's

constexpr double blastNear = 32.0, blastFar = 64.0; // broken this near a rocket's blast; whole from here on

// The lamps by a blast, those from blastFar on (no band reaching nearer), and of those the ones a blast of radius 160
// has in its sight.
struct BlastSplit
{
    za::Vector<int> near, far, seen;
};

[[nodiscard]] BlastSplit blastSplit(const World& w, const glm::dvec3& o)
{
    BlastSplit      out;
    za::Vector<int> close; // (the clusters with a lamp nearer than blastFar)
    const auto      away = [&](const Lamp& l) { return glm::length(glm::clamp(o, l.lo, l.hi) - o); };
    const auto      sees = [&](const Lamp& l)
    {
        const trace_t tr = worldtrace::serverLine(glm::vec3{o}, glm::vec3{l.centre + l.normal});
        return glm::dot(o - l.centre, l.normal) > 0.0 && tr.fraction >= 0.99f && !tr.startsolid &&
               markedShootable(w.textures[static_cast<za::SizeT>(l.texture)]);
    };
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        const Lamp& l = w.lamps[i];
        if (l.sub == 0 && away(l) < blastFar)
        {
            close.pushBack(l.cluster);
        }
        if (l.sub == 0 && away(l) <= blastNear && sees(l))
        {
            out.near.pushBack(static_cast<int>(i));
        }
    }
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        const Lamp& l = w.lamps[i];
        if (l.sub != 0 || away(l) < blastFar ||
            za::anyOf(close.begin(), close.end(), [&](int c) { return c == l.cluster; }))
        {
            continue;
        }
        out.far.pushBack(static_cast<int>(i));
        if (away(l) < 160.0 && sees(l))
        {
            out.seen.pushBack(static_cast<int>(i));
        }
    }
    return out;
}

// The lights of `lamps` all of whose lamps are in `far` (lightsOf: each lamp's lights).
[[nodiscard]] za::Vector<int> blastLights(const za::Vector<za::Vector<int>>& lightsOf,
                                          const za::Vector<int>&             lamps,
                                          const za::Vector<int>&             far)
{
    za::Vector<za::U8> isFar(lightsOf.size(), 0), mark(static_cast<za::SizeT>(carveobs::view().lightCount()), 0);
    for (const int i : far)
    {
        isFar[static_cast<za::SizeT>(i)] = 1;
    }
    for (za::SizeT i = 0; i < lightsOf.size(); i++)
    {
        for (const int j : lightsOf[i])
        {
            mark[static_cast<za::SizeT>(j)] |= isFar[i] ? 0 : 1; // (1: a nearer lamp's too)
        }
    }
    za::Vector<int> out;
    for (const int i : lamps)
    {
        for (const int j : lightsOf[static_cast<za::SizeT>(i)])
        {
            if (!mark[static_cast<za::SizeT>(j)])
            {
                mark[static_cast<za::SizeT>(j)] = 2; // (taken)
                out.pushBack(j);
            }
        }
    }
    return out;
}

void blastStart()
{
    blastTest                         = Blast{};
    const int                   count = serverLamps();
    const World*                w     = serverWorld();
    za::Vector<za::Vector<int>> lightsOf(static_cast<za::SizeT>(count), za::Vector<int>{});
    for (int i = 0; i < count; i++)
    {
        int lights[16], n = 0;
        carveobs::view().lighting.lightsOfLamp(i, lights, 16, n);
        for (int k = 0; k < n; k++)
        {
            lightsOf[static_cast<za::SizeT>(i)].pushBack(lights[k]);
        }
    }
    za::SizeT  most = 0, seen = 0;
    glm::dvec3 at{0.0};
    for (int i = 0; w && i < count; i++)
    {
        const Lamp& l = w->lamps[static_cast<za::SizeT>(i)];
        if (l.sub != 0 || lightsOf[static_cast<za::SizeT>(i)].empty())
        {
            continue;
        }
        const glm::dvec3 o = l.centre + l.normal * 16.0;
        BlastSplit       b = blastSplit(*w, o);
        const za::SizeT  n = blastLights(lightsOf, b.seen, b.far).size();
        if (n > most && za::anyOf(b.near.begin(), b.near.end(), [&](int k) { return k == i; }))
        {
            most                = n;
            seen                = b.seen.size();
            at                  = o;
            blastTest.lamp      = i;
            blastTest.farLights = blastLights(lightsOf, b.far, b.far);
            blastTest.near      = ZA_MOVE(b.near);
            blastTest.far       = ZA_MOVE(b.far);
        }
    }
    if (!blastTest.t.check(blastTest.lamp >= 0, "shootlights_blast", "a lamp with other lights' lamps in its blast's sight"))
    {
        blastTest.t.verdict("shootlights_blast");
        return;
    }
    blastTest.light = lightsOf[static_cast<za::SizeT>(blastTest.lamp)][0];
    LampView v;
    (void)serverLamp(blastTest.lamp, v);
    Con_Printf(
        "shootlights_blast: lamp %d (%s) at %.0f %.0f %.0f, the blast at %.0f %.0f %.0f: %d lamps by it, %d others "
        "in its sight and radius, of %d other lights\n",
        blastTest.lamp,
        v.texture,
        v.centre.x,
        v.centre.y,
        v.centre.z,
        at.x,
        at.y,
        at.z,
        static_cast<int>(blastTest.near.size()),
        static_cast<int>(seen),
        static_cast<int>(most));
    splash(glm::vec3{at}, 120.f, 160.f); // (a rocket's)
    next("blast1", 4);
}

void blastDone()
{
    if ((carveobs::view().lighting.busy() || !carveobs::view().relight.idle()) && ++blastTest.tries < 2000)
    {
        next("blast1", 1);
        return;
    }
    int nearBroken = 0, farBroken = 0, farOff = 0;
    for (const int i : blastTest.near)
    {
        nearBroken += serverBroken(i) && carveobs::view().lighting.clientBroken(i) ? 1 : 0;
    }
    for (const int i : blastTest.far)
    {
        farBroken += serverBroken(i) || carveobs::view().lighting.clientBroken(i) ? 1 : 0;
    }
    for (const int j : blastTest.farLights)
    {
        farOff += off(j) ? 1 : 0;
    }
    Con_Printf("shootlights_blast: %d of %d lamps by it broken, %d of %d further off broken, %d of their %d lights dimmed\n",
               nearBroken,
               static_cast<int>(blastTest.near.size()),
               farBroken,
               static_cast<int>(blastTest.far.size()),
               farOff,
               static_cast<int>(blastTest.farLights.size()));
    testkit::Tally& t = blastTest.t;
    t.check(nearBroken == static_cast<int>(blastTest.near.size()), "shootlights_blast", "the lamps by the blast broken");
    t.check(off(blastTest.light), "shootlights_blast", "its lamp's light dimmed or out");
    t.check(!blastTest.far.empty() && farBroken == 0, "shootlights_blast", "every lamp further off whole");
    t.check(!blastTest.farLights.empty() && farOff == 0, "shootlights_blast", "the other lamps' lights as they were");
    t.verdict("shootlights_blast");
}

// ---- shootlights6 --------------------------------------------------------------------------------------------------
// vr_shootlights_test s6_loose: lamps with nothing solid behind them (a fixture's shell, a static brush model's), one by a
// player's shot from afar, one by nails, one by a blow, one by a blast on the wall behind it. "shootlights6_loose: ...".
// vr_shootlights_test s6_button: every lamp on a button shot, struck and blasted: all whole. "shootlights6_button: ...".
// vr_shootlights_test s6_many: a lamp of a surface past 65535 broken on the client too. "shootlights6_many: ...".
// vr_shootlights_test s6_blade: an axe thrown blade first into a lamp: stuck, the lamp broken. "shootlights6_blade: ...".

struct Six
{
    testkit::Tally  t;
    za::Vector<int> lamps;
    int             tries{0}, throws{0}, stuck{0};
};
seat::SharedWorld<Six, seat::Replication::Authoritative> sixState{"shootlights6 test"};
[[nodiscard]] Six&                                       six()
{
    return sixState.get();
}

constexpr const char* ways[] = {"a shot from afar", "nails", "a blow", "a blast behind it"};

[[nodiscard]] bool marked(int i)
{
    const World* w = serverWorld();
    return w && markedShootable(w->textures[static_cast<za::SizeT>(w->lamps[static_cast<za::SizeT>(i)].texture)]);
}

void sixLoose()
{
    six()                  = Six{};
    edict_t*        player = progs::placementPlayer(Cmd_LocalSeat());
    const World*    w      = serverWorld();
    za::Vector<int> used; // (their clusters: a way each its own light)
    int             count = 0;
    for (int i = 0; w && player && i < serverLamps(); i++)
    {
        LampView v;
        if (!serverLamp(i, v) || !(v.sub > 0 ? entityOfSub(v.sub) == 0 : w->lamps[static_cast<za::SizeT>(i)].loose) ||
            !marked(i))
        {
            continue;
        }
        count++;
        const za::SizeT way = six().lamps.size();
        if (way >= 4 || serverBroken(i) || za::anyOf(used.begin(), used.end(), [&](int c) { return c == v.cluster; }))
        {
            continue;
        }
        const glm::vec3 c{v.centre}, n{v.normal};
        const trace_t   front = worldtrace::serverLine(c + n * 1.f, c + n * 400.f);
        const trace_t   back  = worldtrace::serverLine(c + n * 1.f, c - n * (way == 0 ? 1000.f : 24.f));
        if (front.startsolid || front.fraction * 400.f < 48.f || back.startsolid || back.fraction >= 1.f)
        {
            continue;
        }
        const glm::vec3 at{back.endpos[0], back.endpos[1], back.endpos[2]};
        edict_t*        hit  = back.ent ? back.ent : EDICT_NUM(0);
        const int       self = pr_global_struct->self;
        if (way == 0)
        {
            const glm::vec3 was{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
            geom::store(c + n * (front.fraction * 360.f), player->v.origin);
            pr_global_struct->self = EDICT_TO_PROG(player);
            bullet(at, -n, 100.f, hit);
            geom::store(was, player->v.origin);
        }
        else if (way == 1)
        {
            edict_t* nail    = ED_Alloc();
            nail->v.movetype = MOVETYPE_FLYMISSILE;
            geom::store(at, nail->v.origin);
            geom::store(n * -1000.f, nail->v.velocity);
            for (int k = 0; k < 4; k++)
            {
                VR_ShootlightsImpact(nail, hit);
            }
            ED_Free(nail);
        }
        else if (way == 2)
        {
            strike(at, -n, 100.f, hit, 2.f);
        }
        else
        {
            splash(at + n * 1.f, 120.f, 160.f);
        }
        pr_global_struct->self = self;
        Con_Printf("shootlights6_loose: lamp %d \"%s\" (model %d) at %.0f %.0f %.0f, the wall %.1f units behind it: %s\n",
                   i,
                   v.texture,
                   v.sub,
                   v.centre.x,
                   v.centre.y,
                   v.centre.z,
                   static_cast<double>(glm::length(c - at)),
                   ways[way]);
        six().lamps.pushBack(i);
        used.pushBack(v.cluster);
    }
    Con_Printf("shootlights6_loose: %d breakable lamps with nothing solid behind them\n", count);
    fiveNext("s6_loose1", 3);
}

void sixLoose1()
{
    six().t.check(six().lamps.size() == 4,
                  "shootlights6_loose",
                  va("a lamp for each of the 4 ways (%d)", static_cast<int>(six().lamps.size())));
    for (za::SizeT k = 0; k < six().lamps.size(); k++)
    {
        six().t.check(serverBroken(six().lamps[k]) && carveobs::view().lighting.clientBroken(six().lamps[k]),
                      "shootlights6_loose",
                      va("broken by %s", ways[k]));
    }
    six().t.verdict("shootlights6_loose");
}

void sixButton()
{
    six() = Six{};
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        if (!serverLamp(i, v) || v.sub <= 0 || !marked(i))
        {
            continue;
        }
        edict_t* ent = EDICT_NUM(entityOfSub(v.sub));
        if (!strstr(PR_GetString(ent->v.classname), "button"))
        {
            continue;
        }
        const glm::vec3 c{v.centre}, n{v.normal};
        bullet(c, -n, 100.f, ent);
        projectile(c, -n, 100.f, ent);
        strike(c, -n, 100.f, ent, 8.f);
        splash(c + n * 16.f, 120.f, 160.f);
        Con_Printf("shootlights6_button: lamp %d \"%s\" on %s (*%d) shot, struck, blasted\n",
                   i,
                   v.texture,
                   PR_GetString(ent->v.classname),
                   v.sub);
        six().lamps.pushBack(i);
    }
    // (a lamp of the same texture elsewhere: still broken by a shot)
    six().tries = -1;
    for (int i = 0; i < serverLamps() && !six().lamps.empty() && six().tries < 0; i++)
    {
        LampView v, b;
        if (serverLamp(i, v) && serverLamp(six().lamps[0], b) && v.sub == 0 && !serverBroken(i) &&
            !q_strcasecmp(v.texture, b.texture))
        {
            six().tries = i;
            shoot(i, 100.f);
        }
    }
    fiveNext("s6_button1", 3);
}

void sixButton1()
{
    six().t.check(!six().lamps.empty(), "shootlights6_button", "the map has lamps on buttons");
    for (const int i : six().lamps)
    {
        six().t.check(!serverBroken(i) && !carveobs::view().lighting.clientBroken(i),
                      "shootlights6_button",
                      va("lamp %d on a button whole", i));
    }
    six().t.check(six().tries >= 0 && serverBroken(six().tries) && carveobs::view().lighting.clientBroken(six().tries),
                  "shootlights6_button",
                  "the same texture on a wall broken");
    six().t.verdict("shootlights6_button");
}

void sixMany()
{
    six() = Six{};
    for (int i = serverLamps() - 1; i >= 0 && six().lamps.empty(); i--)
    {
        LampView v;
        if (serverLamp(i, v) && v.surface > 65535 && v.sub == 0 && marked(i) && !serverBroken(i))
        {
            Con_Printf("shootlights6_many: lamp %d \"%s\" of surface %d shot\n", i, v.texture, v.surface);
            shoot(i, 100.f);
            six().lamps.pushBack(i);
        }
    }
    fiveNext("s6_many1", 3);
}

void sixMany1()
{
    six().t.check(!six().lamps.empty(), "shootlights6_many", "a lamp of a surface past 65535");
    six().t.check(!six().lamps.empty() && serverBroken(six().lamps[0]) &&
                      carveobs::view().lighting.clientBroken(six().lamps[0]) &&
                      carveobs::view().lighting.clientDarkArea(six().lamps[0]) > 1.0,
                  "shootlights6_many",
                  "broken, and dark on the client");
    six().t.verdict("shootlights6_many");
}

void sixBlade1();

// The next lamp on an upright wall with room before it, the axe thrown at it.
void sixBlade()
{
    if (Cmd_Argc() < 3) // (the first: "s6_blade"; the next ones "s6_blade again")
    {
        six() = Six{};
    }
    edict_t*     player = progs::placementPlayer(Cmd_LocalSeat());
    const func_t fn     = progs::findFunction("VR_AxeStick_TestThrow");
    double       best   = 0.0;
    int          lamp   = -1;
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        if (!serverLamp(i, v) || v.sub != 0 || za::abs(v.normal.z) > 0.01 || !marked(i) || serverBroken(i) ||
            v.weight <= best || za::anyOf(six().lamps.begin(), six().lamps.end(), [&](int k) { return k == i; }))
        {
            continue;
        }
        const glm::vec3 c{v.centre}, n{v.normal};
        const trace_t   room = worldtrace::serverLine(c + n * 1.f, c + n * 140.f);
        if (!room.startsolid && room.fraction >= 1.f)
        {
            best = v.weight;
            lamp = i;
        }
    }
    LampView v;
    if (!player || !fn || !serverLamp(lamp, v))
    {
        six().t.check(false, "shootlights6_blade", "a lamp to throw an axe at");
        six().t.verdict("shootlights6_blade");
        return;
    }
    six().lamps.pushBack(lamp);
    for (const char* name0 :
         {"vr_test_axe", "vr_test_axe_at", "vr_test_axe_dist", "vr_test_axe_side", "vr_test_axe_weapon", "vr_test_axe_what"})
    {
        Cvar_Set(name0, "0"); // (an axe, its blade ahead, from where he stands)
    }
    Cvar_Set("vr_test_axe_speed", "15");
    const glm::vec3 was{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const int       ofs   = progs::fields().v_viewangle;
    const glm::vec3 turn  = progs::fieldVec(player, ofs);
    const glm::vec3 stand = glm::vec3{v.centre + v.normal * 120.0} + glm::vec3{0.f, 0.f, 4.f - 22.f};
    geom::store(stand, player->v.origin);
    const float yaw = glm::degrees(glm::atan(static_cast<float>(-v.normal.y), static_cast<float>(-v.normal.x)));
    progs::setFieldVec(player, ofs, glm::vec3{0.f, yaw, 0.f});
    pr_global_struct->self = EDICT_TO_PROG(player);
    PR_ExecuteProgram(fn);
    progs::setFieldVec(player, ofs, turn);
    geom::store(was, player->v.origin);
    six().throws++;
    six().tries = 0;
    Con_Printf("shootlights6_blade: an axe thrown at lamp %d \"%s\" at %.0f %.0f %.0f\n",
               lamp,
               v.texture,
               v.centre.x,
               v.centre.y,
               v.centre.z);
    fiveNext("s6_blade1", 1);
}

void sixBlade1()
{
    LampView v;
    (void)serverLamp(six().lamps.back(), v);
    bool      in  = false;
    const int ofs = progs::fields().vr_stick_kind;
    progs::forEachEdict(1,
                        [&](edict_t* ed)
    {
        const glm::dvec3 o{ed->v.origin[0], ed->v.origin[1], ed->v.origin[2]};
        in = in || (ofs >= 0 && progs::fieldFloat(ed, ofs) == 1.f && glm::length(o - v.centre) < 64.0);
    });
    if (!in && ++six().tries < 90)
    {
        fiveNext("s6_blade1", 1);
        return;
    }
    six().stuck += in ? 1 : 0;
    if (!in && six().throws < 6)
    {
        Con_Printf("shootlights6_blade: it did not stick there: another lamp\n");
        Cbuf_InsertText("vr_shootlights_test s6_blade again\n");
        return;
    }
    fiveNext("s6_blade2", 3);
}

void sixBlade2()
{
    const int lamp = six().lamps.back();
    six().t.check(six().stuck > 0, "shootlights6_blade", "the axe stuck in the wall at the lamp, blade first");
    six().t.check(serverBroken(lamp) && carveobs::view().lighting.clientBroken(lamp),
                  "shootlights6_blade",
                  "the lamp it went into broken");
    six().t.verdict("shootlights6_blade");
}

// (extra's pillar, its lamp dark: its entity gone, the dark quad with it)
// vr_shootlights_test s7_torch <texture>: the lamps by a torch shot out, its own light burning on.
constexpr const char* torchName = "shootlights7_torch";

// The torches' and the flames' own lights: how many, and how many of them out or dimmed.
void torchLights(int& all, int& touched)
{
    all = touched = 0;
    for (int j = 0; j < carveobs::view().lightCount(); j++)
    {
        brushlight::LightView l;
        if (carveobs::view().lightView(j, l) && !l.generated && !l.sky && carvesupport::itemAt(l.origin) >= 0)
        {
            all++;
            touched += l.off || l.dim != 0.0 ? 1 : 0;
        }
    }
}

// The lamps of light `light` of the test's texture shot out.
int shootLampsOf(int light)
{
    int shot = 0;
    for (const int i : six().lamps)
    {
        int lights[16]{}, n = 0;
        carveobs::view().lighting.lightsOfLamp(i, lights, 16, n);
        for (int k = 0; k < n; k++)
        {
            if (lights[k] == light)
            {
                shoot(i, 100.f);
                shot++;
                break;
            }
        }
    }
    return shot;
}

// Whether lamp `i` is near enough to a torch's or a flame's own light to have been its (vr_shootlights_reach).
[[nodiscard]] bool byTorch(int i)
{
    LampView v;
    if (!serverLamp(i, v))
    {
        return false;
    }
    for (int j = 0; j < carveobs::view().lightCount(); j++)
    {
        brushlight::LightView l;
        if (carveobs::view().lightView(j, l) && !l.generated && !l.sky && carvesupport::itemAt(l.origin) >= 0 &&
            glm::distance(l.origin, v.centre) <= static_cast<double>(vr_shootlights_reach.value) &&
            glm::dot(l.origin - v.centre, v.normal) > 0.0)
        {
            return true;
        }
    }
    return false;
}

void torchStart()
{
    five        = Five{};
    six().lamps = {};
    for (int i = 0; i < serverLamps(); i++)
    {
        LampView v;
        if (serverLamp(i, v) && Cmd_Argc() >= 3 && !q_strcasecmp(v.texture, Cmd_Argv(2)))
        {
            six().lamps.pushBack(i);
            int lights[16]{}, n = 0;
            carveobs::view().lighting.lightsOfLamp(i, lights, 16, n);
            if (five.light < 0 && n > 0)
            {
                five.lamp  = i;
                five.light = lights[0];
            }
        }
    }
    int torches = 0, touched = 0;
    torchLights(torches, touched);
    Con_Printf("%s: %d lamps, %d torches' and flames' lights\n", torchName, static_cast<int>(six().lamps.size()), torches);
    five.t.check(torches > 0 && touched == 0, torchName, "the map has torches or flames with a light of their own, all lit");
    if (!five.t.check(five.light >= 0, torchName, "a lamp of that texture with a light"))
    {
        five.t.verdict(torchName);
        return;
    }
    shoot(five.lamp, 100.f);
    fiveNext("s7_torch1", 4);
}

void torchOne()
{
    if (!fiveSettled("s7_torch1"))
    {
        return;
    }
    brushlight::LightView l;
    (void)carveobs::view().lightView(five.light, l);
    Con_Printf("%s: one lamp out: its light (%d, at %.0f %.0f %.0f) dimmed by %.2f\n",
               torchName,
               five.light,
               l.origin.x,
               l.origin.y,
               l.origin.z,
               l.dim);
    five.t.check(carveobs::view().lighting.clientBroken(five.lamp), torchName, "the lamp shot is out");
    five.t.check(!l.off && l.dim > 0.0 && l.dim < 1.0, torchName, "its light dimmed, not out");
    Con_Printf("%s: the %d lamps of that light shot\n", torchName, shootLampsOf(five.light));
    fiveNext("s7_torch2", 4);
}

void torchAll()
{
    if (!fiveSettled("s7_torch2"))
    {
        return;
    }
    brushlight::LightView l;
    (void)carveobs::view().lightView(five.light, l);
    five.t.check(l.off, torchName, "all its lamps shot: the light out");
    za::Vector<int> near;
    for (const int i : six().lamps)
    {
        if (byTorch(i))
        {
            shoot(i, 100.f);
            near.pushBack(i);
        }
    }
    six().lamps = near;
    fiveNext("s7_torch3", 4);
}

void torchDone()
{
    if (!fiveSettled("s7_torch3"))
    {
        return;
    }
    int out = 0;
    for (const int i : six().lamps)
    {
        out += carveobs::view().lighting.clientBroken(i) ? 1 : 0;
    }
    five.t.check(out > 0 && out == static_cast<int>(six().lamps.size()),
                 torchName,
                 va("every lamp by a torch or a flame out (%d of %d)", out, static_cast<int>(six().lamps.size())));
    Con_Printf("%s: %d lamps by a torch or a flame shot out\n", torchName, out);
    int torches = 0, touched = 0;
    torchLights(torches, touched);
    five.t.check(touched == 0,
                 torchName,
                 va("every torch's and flame's own light as it was (%d of %d touched)", touched, torches));
    five.t.verdict(torchName);
}

void sixGone()
{
    if (extra.tries == 0)
    {
        extra.t.check(carveobs::view().lighting.clientDarkArea(extra.pillar) > 1.0, name2, "the pillar's dark lamp drawn");
        edict_t* ed      = EDICT_NUM(extra.pillarEnt);
        ed->v.modelindex = 0.f;
        ed->v.model      = 0;
        ed->v.solid      = SOLID_NOT; // (a solid one with no model is a Host_Error)
        SV_LinkEdict(ed, false);
    }
    if (++extra.tries < 6)
    {
        standByPillar(false);
        nextExtra("x_gone", 1);
        return;
    }
    extra.tries = 0;
    standByPillar(true);
    extra.t.check(carveobs::view().lighting.clientDarkArea(extra.pillar) <= 0.0,
                  name2,
                  "the pillar gone: its dark lamp with it (none left in the air)");
    nextExtra("x_shotgun0");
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
    if (!strcmp(phase, "settle"))
    {
        settle();
    }
    else if (!strcmp(phase, "review"))
    {
        review(Cmd_Argc() >= 3 ? Cmd_Argv(2) : "strip");
    }
    else if (!strcmp(phase, "pose"))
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
    else if (!strcmp(phase, "aimat") && Cmd_Argc() >= 7)
    {
        aimAt(glm::vec3{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))},
              static_cast<float>(Q_atof(Cmd_Argv(5))),
              static_cast<float>(Q_atof(Cmd_Argv(6))));
    }
    else if (!strcmp(phase, "aimed"))
    {
        aimed();
    }
    else if (!strcmp(phase, "s5_paint"))
    {
        // (no name: the map's first plain wall texture without lamps, 16 texels or more a side)
        const char*     pick = Cmd_Argc() >= 3 ? Cmd_Argv(2) : "";
        const qmodel_t* m    = sv.worldmodel;
        for (int i = 0; !pick[0] && m && i < m->numtextures; i++)
        {
            const texture_t* t = m->textures[i];
            if (t && t->width >= 16 && t->height >= 16 && t->name[0] != '*' && t->name[0] != '+' && t->name[0] != '{' &&
                q_strncasecmp(t->name, "sky", 3) && lampsOf(t) == 0)
            {
                pick = t->name;
            }
        }
        fivePaint(pick);
    }
    else
    {
        // (vr_shootlights_test extra: its phases)
        struct Phase
        {
            const char* name;
            void (*run)();
        };
        static constexpr Phase phases[] = {
            {"extra", extraStart},
            {"x_melee", extraMelee},
            {"x_prop0", extraProp0},
            {"x_prop1", extraProp1},
            {"x_share", extraShare},
            {"x_t10", extraT10},
            {"x_carve", extraCarve},
            {"x_pillar", extraPillar},
            {"x_pillar1", extraPillar1},
            {"x_pillar2", extraPillar2},
            {"x_shotgun0", extraShotgun0},
            {"x_shotgun1", extraShotgun1},
            {"x_shotgun2", extraShotgun2},
            {"blast", blastStart},
            {"blast1", blastDone},
            {"s5_detect", fiveDetect},
            {"verdicts", verdictsStep},
            {"screens", screensStep},
            {"screens_view", screensView},
            {"screens_break", screensBreak},
            {"screens_shot", screensShot},
            {"screens_shot1", screensShot1},
            {"screens_shot2", screensShot2},
            {"screens_shot3", screensShot3},
            {"s5_strength", fiveStrength},
            {"s5_strength1", fiveStrength1},
            {"s5_strength2", fiveStrength2},
            {"s6_loose", sixLoose},
            {"s6_loose1", sixLoose1},
            {"s6_button", sixButton},
            {"s6_button1", sixButton1},
            {"s6_many", sixMany},
            {"s6_many1", sixMany1},
            {"s6_blade", sixBlade},
            {"s6_blade1", sixBlade1},
            {"s6_blade2", sixBlade2},
            {"x_gone", sixGone},
            {"s7_torch", torchStart},
            {"s7_torch1", torchOne},
            {"s7_torch2", torchAll},
            {"s7_torch3", torchDone},
        };
        for (const Phase& p : phases)
        {
            if (!strcmp(phase, p.name))
            {
                p.run();
            }
        }
    }
}

} // namespace

void registerTestCommands()
{
    Cmd_AddCommand("vr_shootlights_test", test_f);
}

} // namespace qvr::shootlights
