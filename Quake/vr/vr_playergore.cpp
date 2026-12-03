// vr_playergore.cpp -- see vr_playergore.hpp.

#include "vr_playergore.hpp"

#include "vr_avatar.hpp"
#include "vr_bloodstream.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "tunables/vr_tunables_drips.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "vr_decals.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_flatplay.hpp"
#include "vr_geom_closest.hpp"
#include "vr_gore.hpp"
#include "vr_mpavatar.hpp"
#include "vr_particles.hpp"
#include "vr_progs.hpp"
#include "vr_random.hpp"
#include "vr_seat.hpp"
#include "vr_selfshot.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::playergore
{
namespace
{

// Your capsules as drawn this frame (selfshot::build: the wounds' own), built once a frame.
struct Pose
{
    int                frame{-1};
    selfshot::Capsules caps;
};

// Another player's copy's capsules (selfshot::buildCopy), built once a frame for the last one asked.
struct CopyPose
{
    int                frame{-1};
    int                ent{0};
    float              yaw{0.f};
    bool               drawn{false};
    selfshot::Capsules caps;
};
// seat-shared: scratch for other players' copies
CopyPose copyPose;

// Your last four wounds' spots (the drips').
constexpr int maxWounds = 4;
// sysseat (part A top 9): each seat's own player's: his capsules this frame, his wounds' spots, the drops owed, when
// his drips last stepped (each splitscreen seat's player bleeds from his own body, as seat 1's does).
struct You
{
    Pose   pose;
    Spot   wounds[maxWounds];
    int    woundCount{0}, woundNext{0};
    float  pending{0.f}; // drops owed
    double lastTime{-1.0};
};
[[nodiscard]] You& you()
{
    return seat::part<You>(seat::current(), seat::Part::PlayerGore);
}

// Another player's (mpopen): his last four wounds' spots on his copy, dripping until `until` (cl.time) at the rate of
// half his health lost; his health is not known here.
constexpr float otherDripSeconds = 12.f;
struct Other
{
    Spot   wounds[maxWounds];
    int    count{0}, next{0};
    double until{0.0};
    float  pending{0.f};
};
// seat-shared: other players' copies, by player (the effects: phase 7)
Other others[MAX_SCOREBOARD + 1];

struct Counters
{
    int   wounds{0};       // bound to a part
    int   streams{0};      // opened
    int   splashDrops{0};  // thrown
    int   drips{0};        // fallen
    int   eyeSkips{0};     // splashes and drips not made, too close to the eyes
    int   onSkin{0};       // wounds bound to the drawn body's skin (bindSkin)
    float skinGap{0.f};    // the last one's: units from its capsule spot to the skin (how far the capsule's floated)
    int   otherWounds{0};  // other players' wounds bound to their copies (mpopen)
    int   otherStreams{0}; // ... their streams opened
    int   otherDrips{0};   // ... their drops fallen
};
Counters counters;

za::FastNonCryptoRng rng{static_cast<za::U64>(za::Clock::nowNanoseconds()) ^ 0x9e3779b97f4a7c15ull};
const qmodel_t*      lastWorld  = nullptr;
float                testChance = 0.f; // the test's stream chance (0: the tunable's)

[[nodiscard]] float mToU()
{
    return units::metresToUnits();
}

[[nodiscard]] const selfshot::Capsules& capsules()
{
    if (you().pose.frame != host_framecount)
    {
        you().pose.frame = host_framecount;
        entity_t* own[3]{};
        view::woundTargets(own);
        you().pose.caps = selfshot::build(own);
    }
    return you().pose.caps;
}

[[nodiscard]] bool isOther(int ent)
{
    return ent > 0 && ent <= MAX_SCOREBOARD && ent != cl.viewentity;
}

// Another player's copy's capsules as drawn this frame (none: his copy not drawn).
[[nodiscard]] const CopyPose& copyCapsules(int ent)
{
    if (copyPose.frame != host_framecount || copyPose.ent != ent)
    {
        copyPose.frame = host_framecount;
        copyPose.ent   = ent;
        entity_t* copy[3]{};
        bool      doll = false;
        copyPose.drawn = mpavatar::woundTargets(ent, copy, doll) && (copy[0] || copy[1] || copy[2]);
        copyPose.caps  = copyPose.drawn ? selfshot::buildCopy(copy) : selfshot::Capsules{};
        copyPose.yaw   = copy[0] ? copy[0]->angles[YAW] : cl_entities[ent].angles[YAW];
    }
    return copyPose;
}

// The drawn body's mesh as posed (avatar::posedMesh), walked once a wound to bind its spot to the skin (kept: no
// allocations once grown).
struct SkinScratch
{
    za::Vector<glm::vec3>     verts;
    za::Vector<unsigned>      tris;
    za::Vector<unsigned char> parts;
};
SkinScratch skinScratch;

// `out` (your capsule `part`'s spot of `at`, radius `r`) bound also to the drawn body's skin nearest `at`: a triangle
// of the part's own (the torso and legs, or an arm and hand; not the head) within the capsule's radius and a little.
void bindSkin(const glm::vec3& at, int part, float r, Spot& out)
{
    out.onSkin = false;
    if (!avatar::posedMesh(skinScratch.verts, skinScratch.tris, skinScratch.parts))
    {
        return;
    }
    const unsigned char want = part == selfshot::PartTorso || part == selfshot::PartLegs ? 0 : 2;
    float               best = (r + 3.f) * (r + 3.f);
    for (za::SizeT t = 0; t < skinScratch.parts.size(); t++)
    {
        if (skinScratch.parts[t] != want)
        {
            continue;
        }
        const unsigned* i = &skinScratch.tris[t * 3];
        glm::vec3       bary;
        const glm::vec3
            p = geom::closestOnTriangle(at, skinScratch.verts[i[0]], skinScratch.verts[i[1]], skinScratch.verts[i[2]], &bary);
        const glm::vec3 d  = p - at;
        const float     dd = glm::dot(d, d);
        if (dd < best)
        {
            best        = dd;
            out.onSkin  = true;
            out.vert[0] = i[0];
            out.vert[1] = i[1];
            out.vert[2] = i[2];
            out.bary    = bary;
        }
    }
    if (out.onSkin)
    {
        counters.onSkin++;
        counters.skinGap = glm::sqrt(best);
    }
}

[[nodiscard]] const selfshot::Capsule* capsuleOf(int part, int ent = 0)
{
    for (const selfshot::Capsule& c : isOther(ent) ? copyCapsules(ent).caps : capsules())
    {
        if (c.part == part)
        {
            return &c;
        }
    }
    return nullptr;
}

// A capsule's frame: along its axis, and two across it (one level with the body's yaw: yours your view's).
void frameOf(const selfshot::Capsule& c, float yawDeg, glm::vec3& axis, glm::vec3& side, glm::vec3& across)
{
    axis                = geom::safeNormalize(c.b - c.a, glm::vec3{0.f, 0.f, 1.f}, 1e-4f);
    const float     yaw = glm::radians(yawDeg);
    const glm::vec3 look{za::cos(yaw), za::sin(yaw), 0.f};
    side = glm::cross(axis, look);
    if (glm::length(side) < 0.2f)
    {
        side = glm::cross(axis, glm::vec3{-look.y, look.x, 0.f});
    }
    side   = geom::safeNormalize(side, glm::vec3{1.f, 0.f, 0.f}, 1e-4f);
    across = glm::cross(side, axis);
}

[[nodiscard]] int stochastic(float n)
{
    const int whole = static_cast<int>(n);
    return whole + (vrand::range(rng, 0.f, 1.f) < n - static_cast<float>(whole) ? 1 : 0);
}

// A splash of drops out of the wound at `at` (vr_player_gore_splash); none close to the eyes.
void splash(const glm::vec3& at, const glm::vec3& n, const glm::vec3& way, int amount)
{
    if (nearEyes(at))
    {
        counters.eyeSkips++;
        return;
    }
    const float k     = za::clamp(vr_player_gore_splash_amount.value, 0.f, 10.f) *
                        za::clamp(static_cast<float>(amount) / 10.f, 0.5f, 2.f);
    const int   count = za::min(32, stochastic(6.f * k));
    if (count <= 0)
    {
        return;
    }
    glm::vec3 floor, fn;
    float     f = 1.f;
    const float floorZ = decals::trace(at, at - glm::vec3{0.f, 0.f, 256.f}, floor, fn, f) ? floor.z + 0.2f : at.z - 256.f;
    const glm::vec3 color = gore::bloodColorAt(at);
    const glm::vec3 back  = glm::length(way) > 0.01f ? -glm::normalize(way) : n;
    for (int i = 0; i < count; i++)
    {
        const glm::vec3 jitter{vrand::range(rng, -0.5f, 0.5f), vrand::range(rng, -0.5f, 0.5f), vrand::range(rng, -0.2f, 0.5f)};
        const glm::vec3 d = geom::safeNormalize(n * 0.8f + back * 0.4f + jitter, n, 1e-4f);
        particles::bloodDroplet(at + n * 0.5f,
                                d * vrand::range(rng, 50.f, 140.f),
                                vrand::range(rng, 0.35f, 0.7f),
                                vrand::range(rng, 0.5f, 1.1f),
                                color,
                                floorZ);
    }
    counters.splashDrops += count;
}

// Your wounds' drips (vr_player_gore_drips), as a wounded enemy's: the rate by the health lost.
void drip(float dt)
{
    const int health = cl.stats[STAT_HEALTH];
    if (health <= 0 || health >= 100 || dt <= 0.f)
    {
        if (health <= 0 || health >= 100)
        {
            you().woundCount = you().woundNext = 0; // (healed, or dead: a new life starts clean)
        }
        you().pending = 0.f;
        return;
    }
    if (you().woundCount == 0 || !on(Effect::Drips))
    {
        you().pending = 0.f;
        return;
    }
    const float lost  = za::clamp(1.f - static_cast<float>(health) / 100.f, 0.f, 1.f);
    const float least = za::clamp(vr_drips_blood_min.value, 0.f, 1.f);
    const float rate  = za::clamp(vr_drips_blood_rate.value, 0.f, 20.f) *
                        za::clamp(vr_player_gore_drip_rate.value, 0.f, 10.f) * (least + (1.f - least) * lost);
    you().pending     = za::min(you().pending + rate * dt * vrand::range(rng, 0.5f, 1.5f), 3.f);
    while (you().pending >= 1.f)
    {
        you().pending -= 1.f;
        const int i = za::min(you().woundCount - 1,
                              static_cast<int>(vrand::range(rng, 0.f, static_cast<float>(you().woundCount))));
        glm::vec3 at, n;
        if (!where(you().wounds[i], at, n))
        {
            continue;
        }
        if (nearEyes(at))
        {
            counters.eyeSkips++;
            continue;
        }
        at += glm::vec3{vrand::range(rng, -0.6f, 0.6f), vrand::range(rng, -0.6f, 0.6f), -1.f};
        const float size = vrand::range(rng, 0.5f, 0.75f) * za::clamp(vr_drips_blood_size.value, 0.1f, 5.f);
        if (gore::dropFrom(0, at, size, glm::vec4{gore::bloodColorAt(at), 1.f}, za::clamp(vr_drips_blood_marks.value, 0.f, 1.f)))
        {
            counters.drips++;
        }
    }
}

// Other players' wounds' drips (mpopen), as yours at half the health lost, until otherDripSeconds after the last.
void dripOthers(float dt)
{
    const float least = za::clamp(vr_drips_blood_min.value, 0.f, 1.f);
    const float rate  = za::clamp(vr_drips_blood_rate.value, 0.f, 20.f) *
                        za::clamp(vr_player_gore_drip_rate.value, 0.f, 10.f) * (least + (1.f - least) * 0.5f);
    const bool  drips = on(Effect::Drips);
    for (int p = 1; p <= MAX_SCOREBOARD; p++)
    {
        Other& o = others[p];
        if (o.count == 0)
        {
            continue;
        }
        if (!drips || cl.time > o.until || dt <= 0.f || !isOther(p))
        {
            o.pending = 0.f;
            o.count   = cl.time > o.until || !isOther(p) ? 0 : o.count;
            continue;
        }
        o.pending = za::min(o.pending + rate * dt * vrand::range(rng, 0.5f, 1.5f), 3.f);
        while (o.pending >= 1.f)
        {
            o.pending -= 1.f;
            const int i = za::min(o.count - 1, static_cast<int>(vrand::range(rng, 0.f, static_cast<float>(o.count))));
            glm::vec3 at, n;
            if (!where(o.wounds[i], at, n))
            {
                continue;
            }
            at += glm::vec3{vrand::range(rng, -0.6f, 0.6f), vrand::range(rng, -0.6f, 0.6f), -1.f};
            const float size = vrand::range(rng, 0.5f, 0.75f) * za::clamp(vr_drips_blood_size.value, 0.1f, 5.f);
            if (gore::dropFrom(0, at, size, glm::vec4{gore::bloodColorAt(at), 1.f}, za::clamp(vr_drips_blood_marks.value, 0.f, 1.f)))
            {
                counters.otherDrips++;
            }
        }
    }
}

// ---- The test (vr_player_gore_test) -------------------------------------------------------------------------

struct PlayergoreTest
{
    int            phase{0}; // 0 off
    double         t0{0.0}, deadline{0.0};
    testkit::Tally tally;
    Counters       at0;
    int            streamsAt{0};
    bool           shot{false};
};
PlayergoreTest        test;
constexpr const char* testName = "player_gore_test";

void check(bool ok, const char* what)
{
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
    test.tally.check(ok, testName, what);
}

void testEnd()
{
    testChance = 0.f;
    test.tally.verdict(testName);
    test.phase = 0;
}

void testStep()
{
    char         line[192];
    const double now = cl.time;
    if (test.deadline > 1e8 && cl.worldmodel && cls.signon == SIGNONS)
    {
        test.deadline = now + 90.0;
    }
    if (now > test.deadline)
    {
        check(false, "timed out");
        testEnd();
        return;
    }
    switch (test.phase)
    {
        case 1: // in a map, alive: shoot yourself (vr_selfshot_test 1: a pellet at the palm, the forearm, the thigh; nails)
        {
            if (cls.signon != SIGNONS || !cl.worldmodel || cl.viewentity <= 0 || cl.stats[STAT_HEALTH] <= 0)
            {
                return;
            }
            test.at0   = counters;
            testChance = 1.f;
            if (!flatplay::active())
            {
                Cbuf_AddText("vr_selfshot_test 1\n");
            }
            else
            {
                // Flat-screen play shoots nothing into you: a nail's wound on each hand, forearm and the body drawn,
                // from ahead (as the wounds would paint them: their capsules' front).
                int n = 0;
                for (const selfshot::Capsule& c : capsules())
                {
                    glm::vec3 axis, side, across;
                    frameOf(c, r_refdef.viewangles[YAW], axis, side, across);
                    const float     yaw = glm::radians(r_refdef.viewangles[YAW]);
                    const glm::vec3 look{za::cos(yaw), za::sin(yaw), 0.f};
                    const glm::vec3 face = geom::safeNormalize(-look - axis * glm::dot(-look, axis), across, 1e-3f);
                    onWound(0.5f * (c.a + c.b) + face * c.r, face, -face, c.part, 2, 9);
                    n++;
                    const glm::vec3 mid = 0.5f * (c.a + c.b);
                    Con_Printf("%s: capsule part %d: middle %.0f units under the eyes, %.0f out, radius %.1f\n",
                               testName,
                               c.part,
                               static_cast<double>(r_refdef.vieworg[2] - mid.z),
                               static_cast<double>(
                                   glm::length(glm::vec2{mid.x - r_refdef.vieworg[0], mid.y - r_refdef.vieworg[1]})),
                               static_cast<double>(c.r));
                }
                Con_Printf("%s: flat-screen play: %d wounds made on your capsules\n", testName, n);
            }
            test.phase = 2;
            return;
        }
        case 2: // three wounds of yours bound to their parts
        {
            if (counters.wounds - test.at0.wounds < 3)
            {
                return;
            }
            test.streamsAt = bloodstream::ownStreams();
            test.t0        = now;
            test.phase     = 3;
            return;
        }
        case 3: // a picture after 1 s (the streams pouring); the self-shot test over (it heals you before each shot)
        {
            if (!test.shot && now - test.t0 >= 1.0)
            {
                test.shot = true;
                Cbuf_AddText("screenshot\n");
            }
            if (!test.shot || vr_selfshot_test.value != 0.f)
            {
                return;
            }
            // Hurt to 40 (the server's health): your wounds drip, as a wounded enemy's.
            if (sv.active)
            {
                const progs::ServerVm vm;
                if (edict_t* me = progs::playerEdict())
                {
                    me->v.health = 40.f;
                }
            }
            test.phase = 5;
            return;
        }
        case 5: // the client hurt too (its stats a frame later)
        {
            if (cl.stats[STAT_HEALTH] >= 100)
            {
                return;
            }
            // (its heals before each shot washed those wounds off: one more on the forearm, as a nail's)
            for (const int part : {selfshot::PartLegs, selfshot::PartTorso, selfshot::PartMainForearm})
            {
                if (const selfshot::Capsule* c = capsuleOf(part))
                {
                    glm::vec3 axis, side, across;
                    frameOf(*c, r_refdef.viewangles[YAW], axis, side, across);
                    onWound(0.5f * (c->a + c->b) - across * c->r, -across, across, part, 2, 9);
                    break;
                }
            }
            test.at0.drips = counters.drips;
            test.t0        = now;
            test.phase     = 4;
            return;
        }
        case 4: // 3 s of drips; then the rest
        {
            if (now - test.t0 < 3.0)
            {
                return;
            }
            q_snprintf(line, sizeof(line), "your wounds bound to your capsules as drawn: %d", counters.wounds - test.at0.wounds);
            check(counters.wounds - test.at0.wounds >= 3, line);
            // (His 2026-11-10: the streams floated off the body. Bound to the drawn skin, they pour from it.)
            q_snprintf(line,
                       sizeof(line),
                       "their blood on your drawn skin: %d of %d (the last %.1f units off its capsule's surface)",
                       counters.onSkin - test.at0.onSkin,
                       counters.wounds - test.at0.wounds,
                       static_cast<double>(counters.skinGap));
            check(counters.onSkin - test.at0.onSkin >= 3, line);
            q_snprintf(line,
                       sizeof(line),
                       "blood streams from them (chance 1): %d opened, %d pouring after the third",
                       counters.streams - test.at0.streams,
                       test.streamsAt);
            check(counters.streams - test.at0.streams >= 2 && test.streamsAt >= 1, line);
            q_snprintf(line, sizeof(line), "splashes: %d drops", counters.splashDrops - test.at0.splashDrops);
            check(counters.splashDrops - test.at0.splashDrops >= 6, line);
            q_snprintf(line,
                       sizeof(line),
                       "drips while hurt (health %d): %d drops in 3 s (%d spots, %d skipped by the eyes)",
                       cl.stats[STAT_HEALTH],
                       counters.drips - test.at0.drips,
                       you().woundCount,
                       counters.eyeSkips);
            check(cl.stats[STAT_HEALTH] < 100 && counters.drips - test.at0.drips >= 2, line);
            // By the default (Eye Clearance 0, his 2026-11-10): a splash right at the eyes still makes drops. With a
            // clearance set: nothing at the eyes or over them; a hand low in front does.
            const glm::vec3 eyes{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
            const float     yaw = glm::radians(r_refdef.viewangles[YAW]);
            const glm::vec3 look{za::cos(yaw), za::sin(yaw), 0.f};
            const int       dropsAt = counters.splashDrops;
            splash(eyes + look * (0.15f * mToU()), -look, look, 20);
            q_snprintf(line,
                       sizeof(line),
                       "Eye Clearance %.2f: a splash at the eyes makes drops (%d)",
                       static_cast<double>(vr_player_gore_eye_clear.value),
                       counters.splashDrops - dropsAt);
            check(vr_player_gore_eye_clear.value > 0.f || (counters.splashDrops > dropsAt && !nearEyes(eyes)), line);
            check(nearEyesBy(eyes, 0.35f) &&
                      nearEyesBy(eyes + look * (0.3f * mToU()) + glm::vec3{0.f, 0.f, 0.2f * mToU()}, 0.35f) &&
                      !nearEyesBy(eyes + look * (0.3f * mToU()) - glm::vec3{0.f, 0.f, 0.6f * mToU()}, 0.35f),
                  "Eye Clearance 0.35: kept back at the eyes and over them, not a hand low in front");
            // Off: nothing more.
            char saved[32];
            q_strlcpy(saved, vr_player_gore.string, sizeof(saved));
            Cvar_Set("vr_player_gore", "0");
            const Counters c0 = counters;
            if (you().woundCount > 0)
            {
                glm::vec3 at, n;
                if (where(you().wounds[0], at, n))
                {
                    onWound(at, n, -n, you().wounds[0].part, 1, 20);
                }
            }
            check(counters.wounds == c0.wounds && counters.streams == c0.streams && counters.splashDrops == c0.splashDrops,
                  "with vr_player_gore 0: no stream, no splash, nothing bound");
            Cvar_Set("vr_player_gore", saved);
            testEnd();
            return;
        }
        default:
            return;
    }
}

void playergoreTest_f()
{
    test          = PlayergoreTest{};
    test.phase    = 1;
    test.deadline = 1e9; // (set once the map is in)
    Con_Printf("%s: started\n", testName);
}

void info_f()
{
    Con_Printf(
        "player gore (vr_player_gore %d: streams %d, drips %d, splash %d): %d you().wounds bound, %d streams opened (%d "
        "pouring), %d splash drops, %d drips, %d near the eyes skipped; %d spots kept\n",
        static_cast<int>(vr_player_gore.value),
        on(Effect::Streams),
        on(Effect::Drips),
        on(Effect::Splash),
        counters.wounds,
        counters.streams,
        bloodstream::ownStreams(),
        counters.splashDrops,
        counters.drips,
        counters.eyeSkips,
        you().woundCount);
    for (int i = 0; i < you().woundCount; i++)
    {
        glm::vec3  at, n;
        const bool drawn = where(you().wounds[i], at, n);
        Con_Printf("  spot %d: part %d, along %.2f, offset %.2f %.2f%s\n",
                   i,
                   you().wounds[i].part,
                   static_cast<double>(you().wounds[i].along),
                   static_cast<double>(you().wounds[i].offset.x),
                   static_cast<double>(you().wounds[i].offset.y),
                   drawn ? "" : " (not drawn)");
    }
    // (mpopen) other players' gore on their copies; one line, the multiplayer checks read it
    Con_Printf("player gore others: %d you().wounds bound, %d streams opened (%d pouring), %d drips, %d bleeding\n",
               counters.otherWounds,
               counters.otherStreams,
               bloodstream::otherStreams(),
               counters.otherDrips,
               othersBleeding());
}

} // namespace

bool on(Effect effect)
{
    if (vr_player_gore.value == 0.f || gore::level() <= 0)
    {
        return false;
    }
    switch (effect)
    {
        case Effect::Streams:
            return vr_player_gore_streams.value != 0.f && vr_gore_streams.value != 0.f;
        case Effect::Drips:
            return vr_player_gore_drips.value != 0.f;
        case Effect::Splash:
            return vr_player_gore_splash.value != 0.f;
    }
    return false;
}

bool copyDrawn(int ent)
{
    return isOther(ent) && copyCapsules(ent).drawn;
}

int entOf(const Spot& spot)
{
    return isOther(spot.ent) ? spot.ent : cl.viewentity;
}

float bodyYaw(const Spot& spot)
{
    return isOther(spot.ent) ? copyCapsules(spot.ent).yaw : r_refdef.viewangles[YAW];
}

bool bind(const glm::vec3& at, int part, Spot& out, int ent)
{
    const int                other = isOther(ent) ? ent : 0;
    const selfshot::Capsule* c     = capsuleOf(part, other);
    if (!c || c->r <= 0.f)
    {
        return false;
    }
    out.ent = other;
    glm::vec3 axis, side, across;
    frameOf(*c, bodyYaw(out), axis, side, across);
    const float     len   = glm::length(c->b - c->a);
    const float     along = len > 1e-3f ? za::clamp(glm::dot(at - c->a, axis) / len, 0.f, 1.f) : 0.f;
    const glm::vec3 d     = at - (c->a + (c->b - c->a) * along);
    glm::vec2       o{glm::dot(d, side), glm::dot(d, across)};
    const float     l = glm::length(o);
    o          = l > 1e-3f ? o / za::max(l, c->r)
                           : glm::vec2{0.f, 1.f}; // (on the surface at most: the capsules are round, the body flatter)
    out.part   = part;
    out.along  = along;
    out.offset = glm::vec3{o.x, o.y, 0.f};
    out.onSkin = false;
    if (!other)
    {
        bindSkin(at, part, c->r, out); // (his copy's posed skin is not walked: his spot stays on his capsule)
    }
    return true;
}

bool where(const Spot& spot, glm::vec3& at, glm::vec3& normal)
{
    const int other = isOther(spot.ent) ? spot.ent : 0;
    if (spot.ent && !other)
    {
        return false; // (his place now yours: a listen host's view taken over, or out of the scoreboard)
    }
    const selfshot::Capsule* c = capsuleOf(spot.part, other);
    if (!c)
    {
        return false;
    }
    glm::vec3 axis, side, across;
    frameOf(*c, bodyYaw(spot), axis, side, across);
    const glm::vec3 d = side * spot.offset.x + across * spot.offset.y;
    at                = c->a + (c->b - c->a) * spot.along + d * c->r;
    normal            = geom::safeNormalize(d, across, 1e-4f);
    glm::vec3 skin;
    if (!other && spot.onSkin && avatar::posedPoint(spot.vert, spot.bary, skin))
    {
        at = skin; // (on the drawn skin, moving with it; its way out the capsule's)
    }
    return true;
}

bool nearEyes(const glm::vec3& p)
{
    return nearEyesBy(p, vr_player_gore_eye_clear.value);
}

bool nearEyesBy(const glm::vec3& p, float clearM)
{
    const glm::vec3 eyes{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float     clear = za::clamp(clearM, 0.f, 3.f) * mToU();
    if (clear <= 0.f)
    {
        return false; // (0, the default: none kept back, a hand at the face pours and splashes there too; his 2026-11-10)
    }
    const float flat = glm::length(glm::vec2{p.x - eyes.x, p.y - eyes.y});
    // Close in front (a hand at the face), or over the eyes within arm's reach (a hand raised: its blood would rain past them).
    return (flat < clear && p.z > eyes.z - clear) || (flat < 0.6f * mToU() && p.z > eyes.z);
}

void onWound(const glm::vec3& at, const glm::vec3& n, const glm::vec3& way, int part, int kind, int amount, int ent, unsigned effects)
{
    const auto wanted  = [&](const Effect e) { return (effects & (1u << static_cast<int>(e))) != 0u && on(e); };
    const bool streams = wanted(Effect::Streams), drips = wanted(Effect::Drips), splashes = wanted(Effect::Splash);
    if (!streams && !drips && !splashes)
    {
        return;
    }
    const int other = isOther(ent) ? ent : 0;
    if (ent && !other)
    {
        return;
    }
    Spot spot;
    if (!bind(at, part, spot, other))
    {
        return;
    }
    (other ? counters.otherWounds : counters.wounds)++;
    // Blood: a shot, a nail, a blow, a blast (not a burn, a zap, a liquid: QVR_WOUND_*).
    const bool bleeds = kind >= 1 && kind <= 4;
    if (drips && bleeds)
    {
        if (other)
        {
            Other& o         = others[other];
            o.wounds[o.next] = spot;
            o.next           = (o.next + 1) % maxWounds;
            o.count          = za::min(o.count + 1, maxWounds);
            o.until          = cl.time + otherDripSeconds;
        }
        else
        {
            You& y                = you();
            y.wounds[y.woundNext] = spot;
            y.woundNext           = (y.woundNext + 1) % maxWounds;
            y.woundCount          = za::min(y.woundCount + 1, maxWounds);
        }
    }
    if (splashes && bleeds)
    {
        splash(at, n, way, amount);
    }
    const float chance = testChance > 0.f ? testChance : za::clamp(vr_player_gore_stream_chance.value, 0.f, 1.f);
    if (streams && kind >= 1 && kind <= 3 && vrand::range(rng, 0.f, 1.f) < chance &&
        bloodstream::startOwn(spot, n, way, amount))
    {
        (other ? counters.otherStreams : counters.streams)++;
    }
}

void forgetOther(int ent)
{
    if (ent > 0 && ent <= MAX_SCOREBOARD)
    {
        others[ent] = Other{};
    }
}

int othersBleeding()
{
    int n = 0;
    for (int p = 1; p <= MAX_SCOREBOARD; p++)
    {
        n += others[p].count > 0 && cl.time <= others[p].until ? 1 : 0;
    }
    return n;
}

namespace
{
// The current seat's own player's drips stepped by the time since his last (s, 0 the first or after a gap).
float stepOwn()
{
    You&   y   = you();
    double dtd = y.lastTime < 0.0 ? 0.0 : cl.time - y.lastTime;
    y.lastTime = cl.time;
    if (dtd < 0.0 || dtd > 0.25)
    {
        dtd = 0.0;
    }
    drip(static_cast<float>(dtd));
    return static_cast<float>(dtd);
}
} // namespace

void frame()
{
    if (cl.worldmodel != lastWorld)
    {
        clear();
        lastWorld = cl.worldmodel;
    }
    if (test.phase > 0)
    {
        testStep();
    }
    if (!cl.worldmodel || cls.signon != SIGNONS || cl.viewentity <= 0)
    {
        return;
    }
    const float dt = stepOwn();
    dripOthers(dt);
    // sysseat (part A top 9): every other drawn seat's own player's drips, in his seat (his wounds, his health, his
    // body as drawn there); the drops are the shared particles every tile draws.
    const int here = seat::current().index;
    for (int s = 0; s < seat::maxSeats; s++)
    {
        const clientseat_t* c = s != here && seat::plays(s) ? seat::netIfMade(s) : nullptr;
        if (c && c->cstatic.signon == SIGNONS && c->cstate.worldmodel && c->cstate.viewentity > 0)
        {
            const seat::Scope in(seat::at(s));
            static_cast<void>(stepOwn());
        }
    }
}

int ownWounds()
{
    return you().woundCount;
}

void clear()
{
    for (int s = 0; s < seat::maxSeats; s++)
    {
        if (seat::at(s).parts[static_cast<int>(seat::Part::PlayerGore)]) // (every seat's made: a new map)
        {
            seat::part<You>(seat::at(s), seat::Part::PlayerGore) = You{};
        }
    }
    copyPose.frame = -1;
    for (Other& o : others)
    {
        o = Other{};
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_player_gore_info", info_f);
    Cmd_AddCommand("vr_player_gore_test", playergoreTest_f);
}

} // namespace qvr::playergore
