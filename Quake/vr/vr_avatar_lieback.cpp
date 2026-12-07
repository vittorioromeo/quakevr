// vr_avatar_lieback.cpp -- vr_prone_back_test (lieback, his note vrtesthall_2026-12-02_17-27-29: "If I'm laying down
// and I raise my head up a little bit and my torso up a little bit so that I can see my legs and my pouch, the system
// thinks I am crouching ... I also found it difficult to reach my holsters in that position ... they should stay near
// my hips"; archive/ROUND26.md, "lieback"; vr_hull.cpp proneBackRiseEye). A headset game (the mock, any open floor:
// e1m1's start): the mock's head standing, then crouched looking down (a real crouch: the crouched box, not lying),
// then down on the floor face up (lying, on the back), then the head and shoulders raised to look at the legs (twice: a
// little, looking along the body; more, looking down at the pouch) -- each held: still lying all along, and the hips'
// holsters and the ammo pouch near the hips (on the floor, along the body towards the feet from the head, by the drawn
// pelvis), not under the head; then standing up (up, not lying nor crouched); then lying on the belly and rising onto
// all fours (the usual rise: the back's height is the back's alone). Prints "prone_back_test: N passed, M failed".

#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_body.hpp"
#include "vr_proneroll.hpp"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "progs.h"
#include "server.h"
#include "vr_hands.hpp"
#include "vr_hull.hpp"
#include "vr_main.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_units.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <stdio.h>

namespace qvr::avatar::detail
{

namespace
{

constexpr const char* NAME = "prone_back_test";

testkit::Tally tally;     // seat-shared: a test's own (one at a time, the local body)
char           what[400]; // seat-shared: a test's own

template <typename... A>
void check(bool ok, const char* fmt, A... args)
{
    snprintf(what, sizeof(what), fmt, args...);
    if (tally.check(ok, NAME, what))
    {
        Con_Printf("%s: PASS %s\n", NAME, what);
    }
}

// The stances, in order (the mock's head: metres over the play space's floor; pitch up +, yaw left).
struct Stance
{
    const char* name;
    float       eye, pitch, yaw;
    float       main[3], offh[3]; // the mock's hands (tracking space, metres: +x right, +y up, -z forward)
};

// clang-format off
constexpr Stance stances[] = {
    {"standing",                  1.70f,   0.f,   0.f, { 0.20f, 1.00f, -0.20f}, {-0.20f, 1.00f, -0.20f}},
    {"crouched, looking down",    0.70f, -35.f,   0.f, { 0.20f, 0.45f, -0.25f}, {-0.20f, 0.45f, -0.25f}},
    {"on the back, face up",      0.20f,  85.f, 180.f, { 0.12f, 0.55f,  0.20f}, {-0.12f, 0.55f,  0.20f}},
    {"back, head raised a little",0.42f,  10.f, 180.f, { 0.18f, 0.35f,  0.35f}, {-0.18f, 0.35f,  0.35f}},
    {"back, raised to the pouch", 0.60f, -30.f, 180.f, { 0.18f, 0.30f,  0.40f}, {-0.18f, 0.30f,  0.40f}},
    {"standing up",               1.70f,   0.f, 180.f, { 0.20f, 1.00f,  0.20f}, {-0.20f, 1.00f,  0.20f}},
    {"on the belly",              0.25f,   0.f,   0.f, { 0.15f, 0.10f, -0.35f}, {-0.15f, 0.10f, -0.35f}},
    {"belly, up on all fours",    0.70f, -20.f,   0.f, { 0.15f, 0.10f, -0.30f}, {-0.15f, 0.10f, -0.30f}},
};
// clang-format on
constexpr int STANCES = sizeof(stances) / sizeof(stances[0]);
enum : int
{
    Standing,
    Crouched,
    BackFlat,
    BackRaised,
    BackPouch,
    StandUp,
    Belly,
    AllFours,
};

struct Game
{
    bool  on{false};
    int   stance{0};
    int   frames{0};
    int   total{0};
    bool  posed{false};
    bool  roseWhileLying{false}; // a raised stance: any frame not lying
    float standNear[3]{};        // standing: the hips' gear off the drawn pelvis (metres; gearAt's order)
};

Game game; // seat-shared: a test's own (one at a time, the local body)

struct Hull
{
    bool prone{false}, crouched{false}, back{false};
};

[[nodiscard]] Hull hullNow()
{
    Hull h;
    if (edict_t* pl = progs::localPlayer())
    {
        progs::ServerVm vm;
        h.prone    = hull::isProne(pl);
        h.crouched = hull::isCrouched(pl);
        h.back     = hull::proneOnBack(pl);
    }
    return h;
}

void mockStance(const Stance& p)
{
    Cbuf_InsertText(
        va("vr_mock_hand head 0 %g 0 %g %g 0\nvr_mock_hand main %g %g %g\nvr_mock_hand off %g %g %g\n",
           p.eye,
           p.pitch,
           p.yaw,
           p.main[0],
           p.main[1],
           p.main[2],
           p.offh[0],
           p.offh[1],
           p.offh[2]));
}

void finish(const char* why)
{
    if (why)
    {
        check(false, "%s", why);
    }
    Cbuf_InsertText("vr_mock_hand head\nvr_mock_hand main\nvr_mock_hand off\n");
    game.on = false;
    tally.verdict(NAME);
}

// The gear carried at the hips: the hips' holsters and the ammo pouch.
constexpr int         GEAR            = 3;
constexpr const char* gearNames[GEAR] = {"the left hip's holster", "the right hip's holster", "the ammo pouch"};

void gearAt(const hands::State& s, glm::vec3* out)
{
    const body::HolsterPositions h = body::holsterPositions(s);
    out[0]                         = h[body::LeftHip];
    out[1]                         = h[body::RightHip];
    out[2]                         = body::ammoPouchPosition(s);
}

// Raised on the back: the hips' holsters and the ammo pouch near the hips -- on the floor, along the body towards the
// feet from the head (the way the face looks, raised to see the legs), by the drawn pelvis -- not under the head.
void gearChecks(const Body& b, const hands::State& s, const char* name)
{
    const float     m2u   = units::metresToUnits();
    const glm::vec3 org   = s.playerOrigin;
    const float     floor = worldtrace::world(org, org - glm::vec3{0.f, 0.f, 256.f}, true).endpos[2];
    const float     yaw   = glm::radians(s.headAngles.y);
    const glm::vec3 feet{za::cos(yaw), za::sin(yaw), 0.f};
    const glm::vec3 pelvis      = b.bones[Pelvis].pos;
    const float     pelvisAlong = glm::dot(pelvis - s.head, feet) / m2u;
    // (> 0.15 since liedown2: the pitch now hangs the trunk from the neck as drawn under a nodded head, so the mock's
    // 0.60 m raise looking 30 down sits the trunk up about 60 degrees from the hips, the pelvis 0.23 m along; 0.30 before.)
    check(pelvisAlong > 0.15f && (pelvis.z - floor) / m2u < 0.35f,
          "%s: the drawn pelvis %.2f m along the body from the head towards the feet (> 0.15), %.2f m over the floor (< 0.35)",
          name,
          pelvisAlong,
          (pelvis.z - floor) / m2u);
    glm::vec3 items[GEAR];
    gearAt(s, items);
    for (int i = 0; i < GEAR; i++)
    {
        const float along = glm::dot(items[i] - s.head, feet) / m2u;
        const float over  = (items[i].z - floor) / m2u;
        const float near  = glm::distance(items[i], pelvis) / m2u;
        check(along > 0.25f && along < 1.1f && over < 0.45f && near < game.standNear[i] + 0.12f,
              "%s: %s %.2f m along the body from the head (0.25 .. 1.1), %.2f m over the floor (< 0.45), %.2f m from the "
              "drawn pelvis (standing's %.2f, + 0.12 at most)",
              name,
              gearNames[i],
              along,
              over,
              near,
              game.standNear[i]);
    }
}

void frame(const Body& b, const hands::State& s)
{
    Game& g = game;
    g.frames++;
    if (++g.total > 72 * 80)
    {
        finish("timed out");
        return;
    }
    const Stance& p = stances[g.stance];
    if (!g.posed)
    {
        mockStance(p);
        g.posed          = true;
        g.frames         = 0;
        g.roseWhileLying = false;
        return;
    }
    const Hull h = hullNow();
    if (g.stance == BackRaised || g.stance == BackPouch)
    {
        g.roseWhileLying = g.roseWhileLying || !h.prone;
    }
    bool settled = false;
    switch (g.stance)
    {
        case Standing:
            settled = g.frames >= 36 && !h.prone && !h.crouched;
            break;
        case Crouched:
            settled = g.frames >= 72 && h.crouched;
            break;
        case BackFlat:
        case Belly:
            settled = g.frames >= 108 && h.prone && bodyPitch.lying > 0.99f && za::abs(bodyPitch.rate) < 0.5f;
            break;
        case BackRaised:
        case BackPouch:
            settled = g.frames >= 144 && za::abs(bodyPitch.rate) < 0.5f;
            break;
        case StandUp:
            settled = g.frames >= 18 && !h.prone && !h.crouched;
            break;
        case AllFours:
            settled = g.frames >= 18 && !h.prone;
            break;
        default:
            break;
    }
    if (!settled && g.frames <= 72 * 8)
    {
        return;
    }
    if (!settled)
    {
        check(false,
              "%s: never settled in 8 s (lying %d, crouched %d, on the back %d, the body's lying share %.2f)",
              p.name,
              h.prone ? 1 : 0,
              h.crouched ? 1 : 0,
              h.back ? 1 : 0,
              bodyPitch.lying);
    }
    else
    {
        switch (g.stance)
        {
            case Standing:
            {
                check(!h.prone && !h.crouched, "%s: standing (not lying, not crouched)", p.name);
                glm::vec3 items[3];
                gearAt(s, items);
                for (int i = 0; i < 3; i++)
                {
                    g.standNear[i] = glm::distance(items[i], b.bones[Pelvis].pos) / units::metresToUnits();
                }
                Con_Printf("%s: standing, off the pelvis: hips' holsters %.2f %.2f m, the ammo pouch %.2f m\n",
                           NAME,
                           g.standNear[0],
                           g.standNear[1],
                           g.standNear[2]);
                break;
            }
            case Crouched:
                check(h.crouched && !h.prone, "%s: crouched, not lying (a real crouch still crouches)", p.name);
                break;
            case BackFlat:
                check(h.prone && h.back && proneroll::onBack() && proneroll::now().side == proneroll::Side::Back,
                      "%s: lying, on the back (the server %d, the drawn body %d); the drawn roll's side %s",
                      p.name,
                      h.back ? 1 : 0,
                      proneroll::onBack() ? 1 : 0,
                      proneroll::sideName(proneroll::now().side));
                break;
            case BackRaised:
            case BackPouch:
                check(h.prone && h.back && !g.roseWhileLying,
                      "%s: still lying all along (now %d, got up on some frame %d), on the back %d",
                      p.name,
                      h.prone ? 1 : 0,
                      g.roseWhileLying ? 1 : 0,
                      h.back ? 1 : 0);
                gearChecks(b, s, p.name);
                break;
            case StandUp:
                check(!h.prone && !h.crouched, "%s: up from the back in %d frames, standing", p.name, g.frames);
                break;
            case Belly:
                check(h.prone && !h.back, "%s: lying, not on the back (%d)", p.name, h.back ? 1 : 0);
                break;
            case AllFours:
                check(!h.prone && h.crouched,
                      "%s: up from the belly at the usual height in %d frames, crouched (%d)",
                      p.name,
                      g.frames,
                      h.crouched ? 1 : 0);
                break;
            default:
                break;
        }
    }
    if (++g.stance >= STANCES)
    {
        finish(nullptr);
        return;
    }
    g.posed = false;
}

// vr_prone_back_test: a headset game (vrActive: the mock) on a map.
void liebackTest_f()
{
    tally.reset();
    if (!vrActive() || cls.state != ca_connected || !sv.active)
    {
        finish("no headset game here (the mock, a map)");
        return;
    }
    proneroll::reset();
    game    = Game{};
    game.on = true;
}

} // namespace

void liebackTestFrame(const Body& b, const hands::State& s)
{
    if (game.on)
    {
        frame(b, s);
    }
}

void initLieback()
{
    Cmd_AddCommand("vr_prone_back_test", liebackTest_f);
}

} // namespace qvr::avatar::detail
