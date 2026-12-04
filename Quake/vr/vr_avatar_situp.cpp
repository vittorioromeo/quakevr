// vr_avatar_situp.cpp -- vr_prone_situp_test (liedown2, his VR note 2026-12-04 17:28: "when I'm laying down on the
// ground, belly up, then I can see my torso is a little bit tilted towards the ceiling and my legs are also up ... And if
// I bend over like I'm doing a sit-up in real life, it doesn't really match my torso position in the game"; ROUND26.md,
// "liedown2"). A headset game (the mock, any open floor: e1m1's start), his own poses from his Pose Data Recorder take
// (quakevr/poserec/2026-12-04_00-34-24.txt: standing, belly up, belly up with the torso raised; the median sample of each
// held pose, the hands relative to the head) and a mock sit-up made from the drawn body's own lengths (the hips held on
// the floor, the trunk raised 0 .. 50 degrees about them, the head nodding towards the chest as it rises). Each pose is
// held until the body settles, then measured: the drawn trunk's angle over the floor (its long axis, + the head's end
// up), the pelvis over the floor and where it lies, the knees and the feet over the floor, the legs' slope. Flat on the
// back the trunk and the legs lie flat on the floor; through the sit-up the trunk rises from the hips by the sit-up's
// angle, the hips staying where they lie; never a crouch. Prints "prone_situp_test: N passed, M failed".
// (The run sets his scale and floor first: vr_world_scale 1.2, vr_height_calibration 1.5558, vr_floor_offset -24.448.)

#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_proneroll.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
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
#include "Zancle/Math/Asin.hpp"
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

constexpr const char* NAME = "prone_situp_test";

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

// His recorded poses (the mock's head: tracking metres over the play space's floor, degrees pitch up, yaw left, roll
// right side up; the hands off the head, metres: +x right, +y up, -z forward). From his take (liedown2_mock.py).
struct Recorded
{
    const char* name;
    float       eye, pitch, yaw, roll;
    float       main[3], offh[3];
};

// clang-format off
constexpr Recorded standing  = {"his standing",                  1.551f,  4.3f,  -2.6f,    -0.2f, { 0.162f, 0.696f, -0.113f}, {-0.127f, 0.697f, -0.081f}};
constexpr Recorded bellyUp   = {"his belly up (face up)",        0.240f, 79.5f,  16.2f,  -158.1f, {-0.518f, 0.153f,  0.710f}, { 0.356f, 0.134f,  0.834f}};
constexpr Recorded upRaised  = {"his belly up, torso raised",    0.515f, 12.2f, 178.5f,    -0.6f, {-0.117f, 0.475f,  0.457f}, { 0.063f, 0.458f,  0.496f}};
// clang-format on

// The steps, in order.
enum Step : int
{
    Standing,
    FaceUp,
    Sit0, // the mock sit-up: SIT_STEPS angles from 0 by SIT_STEP
    Raised = Sit0 + 6,
    FaceUpAgain,
    StandUp,
    STEPS
};
constexpr int   SIT_STEPS = 6;
constexpr float SIT_STEP  = 10.f;

struct Measure
{
    float     trunk{0.f};    // the drawn trunk's long axis over the floor, degrees (+: the head's end up)
    float     pelvisZ{0.f};  // the pelvis over the floor, units
    float     chestZ{0.f};   // the chest
    float     kneeZ{0.f};    // the higher knee
    float     footZ{0.f};    // the higher foot
    float     thighZ{0.f};   // the higher hip joint (the thigh's top)
    float     legSlope{0.f}; // the steepest thigh or shin, degrees off the floor
    glm::vec3 pelvis{0.f};   // world
};

struct Game
{
    bool  on{false};
    int   step{0};
    int   frames{0};
    int   total{0};
    bool  posed{false};
    bool  roseWhileLying{false}; // a lying step: any frame not lying once it was (lying down from standing takes some)
    bool  lain{false};
    float eyeLift{0.f}; // units: the eye over the box's floor less the head's tracked height (vr_floor_offset)
    glm::vec3 sitPelvis{0.f};
    Measure   flat;
};

Game game; // seat-shared: a test's own (one at a time, the local body)

[[nodiscard]] float floorUnder(const glm::vec3& p)
{
    return worldtrace::world(p, p - glm::vec3{0.f, 0.f, 256.f}, true).endpos[2];
}

[[nodiscard]] float elevation(const glm::vec3& v)
{
    const float len = glm::length(v);
    return len > 1e-4f ? glm::degrees(za::asin(glm::clamp(v.z / len, -1.f, 1.f))) : 0.f;
}

[[nodiscard]] Measure measure(const Body& b, const hands::State& s)
{
    Measure     m;
    const float floor = floorUnder(s.playerOrigin);
    m.trunk           = elevation(b.bones[Chest].rot[0]);
    m.pelvis          = b.bones[Pelvis].pos;
    m.pelvisZ         = m.pelvis.z - floor;
    m.chestZ          = b.bones[Chest].pos.z - floor;
    m.kneeZ = m.footZ = m.thighZ = -1e9f;
    for (const int thigh : {ThighL, ThighR})
    {
        const glm::vec3 hip = b.bones[thigh].pos, knee = b.bones[thigh + 1].pos, foot = b.bones[thigh + 2].pos;
        m.thighZ   = za::max(m.thighZ, hip.z - floor);
        m.kneeZ    = za::max(m.kneeZ, knee.z - floor);
        m.footZ    = za::max(m.footZ, foot.z - floor);
        m.legSlope = za::max(m.legSlope, za::abs(elevation(knee - hip)), za::abs(elevation(foot - knee)));
    }
    return m;
}

void print(const char* name, const Measure& m, const hands::State& s)
{
    Con_Printf(
        "%s: %s: trunk %.1f deg over the floor; over the floor (units): pelvis %.1f chest %.1f hips %.1f knees %.1f "
        "feet %.1f; legs' steepest %.1f deg; head pitch %.1f, eye %.1f over the floor; body pitch %.1f, roll %.1f\n",
        NAME,
        name,
        m.trunk,
        m.pelvisZ,
        m.chestZ,
        m.thighZ,
        m.kneeZ,
        m.footZ,
        m.legSlope,
        s.headAngles.x,
        s.head.z - floorUnder(s.playerOrigin),
        bodyPitch.angle,
        proneroll::drawnRoll());
}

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

// The mock's head and hands (the take's head heights are the game's own, headHeight: the play space's, as they are).
void mockRecorded(const Recorded& p)
{
    Cbuf_InsertText(
        va("vr_mock_hand head 0 %g 0 %g %g %g\nvr_mock_hand main %g %g %g\nvr_mock_hand off %g %g %g\n",
           p.eye,
           p.pitch,
           p.yaw,
           p.roll,
           p.main[0],
           p.main[1],
           p.main[2],
           p.offh[0],
           p.offh[1],
           p.offh[2]));
}

// The mock's head angles (vr_backend_mock.cpp mockRotation: Ry(yaw) Rx(pitch) Rz(roll)) for a forward and a right
// (tracking space: +x right, +y up, -z forward).
void mockAngles(const glm::vec3& f, const glm::vec3& r, float& pitch, float& yaw, float& roll)
{
    pitch = za::asin(glm::clamp(f.y, -1.f, 1.f));
    yaw   = za::abs(f.y) < 0.999f ? glm::atan(-f.x, -f.z) : 0.f;
    // (undo the yaw: the right is then Rx(pitch) (cos roll, sin roll, 0))
    const float x = r.x * za::cos(yaw) - r.z * za::sin(yaw);
    const float z = r.x * za::sin(yaw) + r.z * za::cos(yaw);
    roll          = glm::atan(r.y * za::cos(pitch) + z * za::sin(pitch), x);
    pitch         = glm::degrees(pitch);
    yaw           = glm::degrees(yaw);
    roll          = glm::degrees(roll);
}

// The mock sit-up at `angle` degrees: the hips on the floor at the back's rest (vr_prone_back_hip_floor), the trunk
// (the drawn body's own length and its torso's offset behind the neck) raised about them, the head on the neck nodding
// towards the chest 10 + the angle, the hands in front of the chest. The body lies along +z (the feet that way,
// as his take), its hips at z = the trunk's length.
void mockSitUp(float angle)
{
    const float     m2u  = units::metresToUnits();
    const float     body = detail::bodyScale(); // tracking metres per body metre
    const float     len  = glm::distance(bind().pos[Pelvis], bind().pos[Head]) * body;
    const float     back = vr_body_torso_back.value * body;
    const float     hip  = (vr_prone_back_hip_floor.value - game.eyeLift) / m2u;
    const float     t    = glm::radians(angle);
    const float     nod = glm::radians(10.f + angle); // (at 40 the face looks along the body at the feet, past it down)
    const glm::vec3 d{0.f, za::sin(t), -za::cos(t)};  // the hips to the neck
    const glm::vec3 n{0.f, za::cos(t), za::sin(t)};   // the belly's side
    const glm::vec3 hips{0.f, hip, len};
    const glm::vec3 neck = hips + d * len + n * back;
    const glm::vec3 hf   = n * za::cos(nod) - d * za::sin(nod);
    const glm::vec3 hu   = d * za::cos(nod) + n * za::sin(nod);
    const glm::vec3 eye  = neck + (hf * vr_body_eye_forward.value + hu * vr_body_eye_up.value) * body;
    const glm::vec3 right{-1.f, 0.f, 0.f}; // face up, the head towards -z: his right is -x
    float           pitch = 0.f, yaw = 0.f, roll = 0.f;
    mockAngles(hf, right, pitch, yaw, roll);
    const glm::vec3 hand = neck + n * 0.3f - d * 0.15f;
    Cbuf_InsertText(
        va("vr_mock_hand head %g %g %g %g %g %g\nvr_mock_hand main %g %g %g\nvr_mock_hand off %g %g %g\n",
           eye.x,
           eye.y,
           eye.z,
           pitch,
           yaw,
           roll,
           hand.x - 0.15f,
           hand.y,
           hand.z,
           hand.x + 0.15f,
           hand.y,
           hand.z));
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

// Flat on the back: the trunk and the legs on the floor.
void flatChecks(const Measure& m, const char* name)
{
    check(za::abs(m.trunk) < 3.f, "%s: the trunk %.1f deg over the floor (flat: within 3)", name, m.trunk);
    check(m.pelvisZ > 1.f && m.pelvisZ < vr_prone_back_hip_floor.value + 1.f,
          "%s: the pelvis %.1f units over the floor (1 .. %.1f)",
          name,
          m.pelvisZ,
          vr_prone_back_hip_floor.value + 1.f);
    check(m.kneeZ < m.pelvisZ + 0.5f && m.footZ < m.pelvisZ + 0.5f && m.legSlope < 6.f,
          "%s: the legs flat: knees %.1f, feet %.1f units over the floor (at most the pelvis's %.1f + 0.5), steepest %.1f "
          "deg (< 6)",
          name,
          m.kneeZ,
          m.footZ,
          m.pelvisZ,
          m.legSlope);
}

void frame(const Body& b, const hands::State& s)
{
    Game& g = game;
    g.frames++;
    if (++g.total > 72 * 120)
    {
        finish("timed out");
        return;
    }
    const int  sit     = g.step - Sit0;
    const bool sitting = sit >= 0 && sit < SIT_STEPS;
    if (!g.posed)
    {
        if (g.step == Standing || g.step == StandUp)
        {
            mockRecorded(standing);
        }
        else if (g.step == FaceUp || g.step == FaceUpAgain)
        {
            mockRecorded(bellyUp);
        }
        else if (g.step == Raised)
        {
            mockRecorded(upRaised);
        }
        else
        {
            mockSitUp(static_cast<float>(sit) * SIT_STEP);
        }
        g.posed          = true;
        g.frames         = 0;
        g.roseWhileLying = false;
        return;
    }
    const Hull h = hullNow();
    if (g.step != Standing && g.step != StandUp)
    {
        g.lain           = g.lain || h.prone;
        g.roseWhileLying = g.roseWhileLying || (g.lain && !h.prone);
    }
    bool settled = false;
    switch (g.step)
    {
        case Standing:
            settled = g.frames >= 36 && !h.prone;
            break;
        case StandUp:
            settled = g.frames >= 18 && !h.prone;
            break;
        default:
            settled = g.frames >= 108 && h.prone && bodyPitch.lying > 0.99f && za::abs(bodyPitch.rate) < 0.2f;
            break;
    }
    if (!settled && g.frames <= 72 * 8)
    {
        return;
    }
    char name[96];
    if (sitting)
    {
        snprintf(name, sizeof(name), "sit-up at %.0f deg", static_cast<float>(sit) * SIT_STEP);
    }
    else
    {
        snprintf(name,
                 sizeof(name),
                 "%s",
                 g.step == Standing      ? standing.name
                 : g.step == FaceUp      ? bellyUp.name
                 : g.step == FaceUpAgain ? "his belly up again"
                 : g.step == Raised      ? upRaised.name
                                         : "standing up");
    }
    if (!settled)
    {
        check(false,
              "%s: never settled in 8 s (lying %d, crouched %d, on the back %d, the body's lying share %.2f)",
              name,
              h.prone ? 1 : 0,
              h.crouched ? 1 : 0,
              h.back ? 1 : 0,
              bodyPitch.lying);
    }
    else
    {
        const Measure m = measure(b, s);
        print(name, m, s);
        switch (g.step)
        {
            case Standing:
                g.eyeLift = (s.head.z - floorUnder(s.playerOrigin)) - s.headHeight * units::metresToUnits();
                Con_Printf("%s: standing: the eye %.2f units over the box's floor less the tracked height\n", NAME, g.eyeLift);
                check(!h.prone, "%s: not lying (crouched %d)", name, h.crouched ? 1 : 0);
                break;
            case FaceUp:
            case FaceUpAgain:
                check(h.prone && h.back && !g.roseWhileLying,
                      "%s: lying on the back all along (lying %d, on the back %d, up or crouched on some frame %d)",
                      name,
                      h.prone ? 1 : 0,
                      h.back ? 1 : 0,
                      g.roseWhileLying ? 1 : 0);
                flatChecks(m, name);
                g.flat = m;
                break;
            case Raised:
                check(h.prone && h.back && !g.roseWhileLying,
                      "%s: still lying on the back (lying %d, on the back %d, up or crouched %d)",
                      name,
                      h.prone ? 1 : 0,
                      h.back ? 1 : 0,
                      g.roseWhileLying ? 1 : 0);
                // (His take: eyes 0.515 m, the head nearly upright looking over the feet. The skull's base (the
                // drawn neck) 0.42 m up, 0.6 m from the hip joints at 0.1: that line 32 degrees up, the back 7 under
                // it -- about 25 degrees.)
                check(m.trunk > 18.f && m.trunk < 35.f && m.pelvisZ < vr_prone_back_hip_floor.value + 1.f,
                      "%s: the trunk %.1f deg up from the hips (18 .. 35), the pelvis %.1f over the floor (< %.1f)",
                      name,
                      m.trunk,
                      m.pelvisZ,
                      vr_prone_back_hip_floor.value + 1.f);
                check(m.kneeZ < m.pelvisZ + 0.5f && m.legSlope < 6.f,
                      "%s: the legs flat (knees %.1f over the floor, steepest %.1f deg)",
                      name,
                      m.kneeZ,
                      m.legSlope);
                break;
            case StandUp:
                check(!h.prone, "%s: up from the back in %d frames", name, g.frames);
                break;
            default:
            {
                const float want = static_cast<float>(sit) * SIT_STEP;
                if (sit == 0)
                {
                    g.sitPelvis = m.pelvis;
                }
                const glm::vec2 moved{m.pelvis.x - g.sitPelvis.x, m.pelvis.y - g.sitPelvis.y};
                check(h.prone && h.back && !g.roseWhileLying,
                      "%s: lying on the back all along (lying %d, on the back %d, up or crouched %d)",
                      name,
                      h.prone ? 1 : 0,
                      h.back ? 1 : 0,
                      g.roseWhileLying ? 1 : 0);
                check(za::abs(m.trunk - want) < 5.f,
                      "%s: the drawn trunk %.1f deg up (the sit-up's %.0f, within 5); head pitch %.1f",
                      name,
                      m.trunk,
                      want,
                      s.headAngles.x);
                check(m.pelvisZ < vr_prone_back_hip_floor.value + 1.f && glm::length(moved) < 2.f,
                      "%s: the hips on the floor where they lay: the pelvis %.1f over the floor (< %.1f), %.1f units off "
                      "the flat sit-up's (< 2)",
                      name,
                      m.pelvisZ,
                      vr_prone_back_hip_floor.value + 1.f,
                      glm::length(moved));
                check(m.kneeZ < m.pelvisZ + 0.5f && m.legSlope < 6.f,
                      "%s: the legs flat (knees %.1f over the floor, steepest %.1f deg)",
                      name,
                      m.kneeZ,
                      m.legSlope);
                break;
            }
        }
    }
    if (++g.step >= STEPS)
    {
        finish(nullptr);
        return;
    }
    g.posed = false;
}

// vr_prone_situp_test: a headset game (vrActive: the mock) on a map.
void situpTest_f()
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

void situpTestFrame(const Body& b, const hands::State& s)
{
    if (game.on)
    {
        frame(b, s);
    }
}

void initSitup()
{
    Cmd_AddCommand("vr_prone_situp_test", situpTest_f);
}

} // namespace qvr::avatar::detail
