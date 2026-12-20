// vr_avatar_situp.cpp -- vr_prone_situp_test (liedown2, his VR note 2026-12-04 17:28: "when I'm laying down on the
// ground, belly up, then I can see my torso is a little bit tilted towards the ceiling and my legs are also up ... And if
// I bend over like I'm doing a sit-up in real life, it doesn't really match my torso position in the game"; archive/ROUND26.md,
// "liedown2"). A headset game (the mock, any open floor: e1m1's start), his own poses from his Pose Data Recorder take
// (quakevr/poserec/2026-12-04_00-34-24.txt: standing, belly up, belly up with the torso raised; the median sample of each
// held pose, the hands relative to the head) and a mock sit-up made from the drawn body's own lengths (the hips held on
// the floor, the trunk raised 0 .. 50 degrees about them, the head nodding towards the chest as it rises). Each pose is
// held until the body settles, then measured: the drawn trunk's angle over the floor (its long axis, + the head's end
// up), the pelvis over the floor and where it lies, the knees and the feet over the floor, the legs' slope. Flat on the
// back the trunk and the legs lie flat on the floor; through the sit-up the trunk rises from the hips by the sit-up's
// angle, the hips staying where they lie; never a crouch. Prints "prone_situp_test: N passed, M failed".
// (The run sets his scale and floor first: vr_world_scale 1.2, vr_height_calibration 1.5558, vr_floor_offset -24.448.)
// `vr_prone_situp_test tracked`: the same with the mock's tracked body under the head (liedown4: his body tracking lying
// down stood the trunk up off the head). `vr_prone_situp_test watch [every] [frames]`: no checks, the drawn trunk's
// joints a line every few frames while a take plays (vr_motion_play), then "situp_watch: done".

#include "vr_local_motion.hpp"
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_bodytrack.hpp"
#include "vr_proneroll.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_bodytrack.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr_avatar_probe.hpp"
#include "vr_seat.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Clamp.hpp"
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
// liedown3: his take of 2026-12-04 20:06 (quakevr/poserec/2026-12-04_20-06-54.txt, the median sample; liedown3_mock.py),
// turned 180 degrees about the vertical (the yaw + 180, the hands' x and z the other way) to lie as the take above does,
// the feet towards +z: one body on one floor through the whole run (unturned, his sit-ups after the mock's had the head
// turn round in a frame, which the drawn roll read as rolling onto the belly).
constexpr Recorded handsChest = {"his face up, hands on the chest",    0.233f, 80.9f,    5.1f, -176.1f, {-0.047f, 0.273f,  0.219f}, { 0.074f, 0.279f,  0.209f}};
constexpr Recorded situpLook  = {"his sit-up: head up, chin to chest", 0.400f, 18.5f, -176.3f,    1.6f, {-0.076f, 0.328f,  0.082f}, { 0.065f, 0.332f,  0.070f}};
constexpr Recorded situpHalf  = {"his sit-up: halfway",                0.533f, 14.7f, -175.9f,   -0.1f, {-0.029f, 0.278f,  0.605f}, { 0.086f, 0.279f,  0.595f}};
constexpr Recorded situpHigh  = {"his sit-up: nearly up",              0.556f, -9.4f, -177.2f,   -1.3f, {-0.050f, 0.239f,  0.533f}, { 0.093f, 0.239f,  0.527f}};
// clang-format on

// The mock's real neck and upper back that bend with a nod (body metres; the C7 to the skull's base is ~0.12, the upper
// back's curl adds to it): the mock poses' anatomy, kept apart from vr_prone_back_neck (the body's model of it) so a
// run with that at 0 shows the straight trunk's reading of the same poses.
constexpr float MOCK_BEND = 0.2f;

// The steps, in order: what each poses and what it checks.
enum class Kind : int
{
    Standing, // his standing (the first: measures the eye's lift over the tracked height)
    StandUp,  // his standing again: up from the back
    Flat,     // a recorded face-up pose: the trunk and the legs flat
    Tuck,     // his face up, the head nodded about the drawn neck to a forward `a` degrees over the floor (towards the
              // feet), the eye `b` metres higher: looking along the body at the torso, lying flat: the trunk flat
    Sit,      // the mock sit-up at `a` degrees
    HisSitup, // a recorded sit-up: the trunk `a` .. `b` degrees up from the hips on the floor
    Raised,   // his on the elbows (liedown2): 18 .. 35
};

struct StepDef
{
    Kind            kind;
    const Recorded* rec;
    float           a, b;
};

// (His sit-up bounds, liedown3: his head and shoulders up, chin to chest (eyes 0.40 m, the skull's base 0.30) is the
// neck and the upper back bending (vr_prone_back_neck), the trunk nearly flat (the straight trunk read 11 deg); halfway
// (0.53 m) and nearly up (0.56 m, looking down past the level) rise from the hips (the straight trunk read 26 and 32,
// the nod's share in them; the bent one 21 and 26 at 0.15).)
// clang-format off
constexpr StepDef steps[] = {
    {Kind::Standing, &standing,   0.f,   0.f},
    {Kind::Flat,     &bellyUp,    0.f,   0.f},
    {Kind::Flat,     &handsChest, 0.f,   0.f},
    {Kind::Tuck,     &handsChest, 60.f,  0.f},
    {Kind::Tuck,     &handsChest, 40.f,  0.f},
    {Kind::Tuck,     &handsChest, 25.f,  0.f},
    {Kind::Tuck,     &handsChest, 40.f,  0.04f},
    {Kind::Tuck,     &handsChest, 25.f,  0.06f},
    {Kind::HisSitup, &situpLook,  -3.f,  8.f},
    {Kind::HisSitup, &situpHalf,  14.f,  32.f},
    {Kind::HisSitup, &situpHigh,  18.f,  38.f},
    {Kind::Flat,     &handsChest, 0.f,   0.f},
    {Kind::Sit,      nullptr,     0.f,   0.f},
    {Kind::Sit,      nullptr,     10.f,  0.f},
    {Kind::Sit,      nullptr,     20.f,  0.f},
    {Kind::Sit,      nullptr,     30.f,  0.f},
    {Kind::Sit,      nullptr,     40.f,  0.f},
    {Kind::Sit,      nullptr,     50.f,  0.f},
    {Kind::Raised,   &upRaised,   18.f,  35.f},
    {Kind::Flat,     &bellyUp,    0.f,   0.f},
    {Kind::StandUp,  &standing,   0.f,   0.f},
};
// clang-format on
constexpr int STEPS = static_cast<int>(sizeof(steps) / sizeof(steps[0]));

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
    int   hold{-1}; // vr_prone_situp_test <step>: the step to stop at, the pose held (-1: the whole run)
    bool  posed{false};
    bool  roseWhileLying{false}; // a lying step: any frame not lying once it was (lying down from standing takes some)
    bool  lain{false};
    int   watchEvery{0}; // vr_prone_situp_test watch [every] [frames]: a line every this many frames (0: the test)
    int   watchLeft{0};
    bool  tracked{false}; // vr_prone_situp_test tracked: the mock's tracked body under the head (vr_bodytrack_synth 2)
    float synthWas{0.f};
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
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    Con_Printf(
        "%s: %s: trunk %.1f deg over the floor; over the floor (units): pelvis %.1f chest %.1f hips %.1f knees %.1f "
        "feet %.1f; legs' steepest %.1f deg; head pitch %.1f, eye %.1f over the floor; body pitch %.1f, roll %.1f; neck "
        "bend %.1f up, %.1f along\n",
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
        proneroll::drawnRoll(),
        bodyPitch.neckShift.z,
        glm::length(glm::vec2{bodyPitch.neckShift.x, bodyPitch.neckShift.y}));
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
// as his take), its hips at z = the trunk's length. (liedown3: the nod bends the top vr_prone_back_neck of the trunk,
// spread over it: the skull's base off the straight trunk's top by the chord at half the nod, backNeckShift's model.)
void mockSitUp(float angle)
{
    const float     m2u  = units::metresToUnits();
    const float     body = detail::bodyScale(); // tracking metres per body metre
    const float     len  = glm::distance(bind().pos[Pelvis], bind().pos[Head]) * body;
    const float     back = vr_body_torso_back.value * body;
    const float     bend = MOCK_BEND * body;
    const float     hip  = (vr_prone_back_hip_floor.value - game.eyeLift) / m2u;
    const float     t    = glm::radians(angle);
    const float     nod = glm::radians(10.f + angle); // (at 40 the face looks along the body at the feet, past it down)
    const glm::vec3 d{0.f, za::sin(t), -za::cos(t)};  // the hips to the neck
    const glm::vec3 n{0.f, za::cos(t), za::sin(t)};   // the belly's side
    const glm::vec3 hips{0.f, hip, len};
    const glm::vec3 chord = d * za::cos(0.5f * nod) + n * za::sin(0.5f * nod);
    const glm::vec3 neck  = hips + d * (len - bend) + chord * bend + n * back;
    const glm::vec3 hf    = n * za::cos(nod) - d * za::sin(nod);
    const glm::vec3 hu    = d * za::cos(nod) + n * za::sin(nod);
    const glm::vec3 eye   = neck + (hf * vr_body_eye_forward.value + hu * vr_body_eye_up.value) * body;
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

// His face-up pose with the head nodded towards the feet (the skull's base: the eye vr_body_eye_forward and
// vr_body_eye_up off it along the head's own axes; the neck bending under it, MOCK_BEND) to a forward `pitch` degrees
// over the floor, the eye `lift` metres higher, the hands on the chest as his (the body along +z as mockSitUp's).
void mockTuck(const Recorded& p, float pitch, float lift)
{
    const float     body = detail::bodyScale();
    const auto      fwd  = [](float a) { return glm::vec3{0.f, za::sin(a), za::cos(a)}; };
    const auto      up   = [](float a) { return glm::vec3{0.f, za::cos(a), -za::sin(a)}; };
    const float     p0   = glm::radians(180.f - p.pitch); // his: the head tipped back past the vertical
    const float     p1   = glm::radians(pitch);
    const glm::vec3 eye0{0.f, p.eye, 0.f};
    const glm::vec3 neck0 = eye0 - (fwd(p0) * vr_body_eye_forward.value + up(p0) * vr_body_eye_up.value) * body;
    // (the nod bends a real neck and upper back, MOCK_BEND long, from the flat trunk's top: the skull's base comes up
    // and towards the feet along the chord at half the nod)
    const float     bend = MOCK_BEND * body;
    const float     half = 0.5f * glm::radians(za::max(0.f, 90.f - pitch));
    const glm::vec3 neck = neck0 + glm::vec3{0.f, 0.f, bend} + glm::vec3{0.f, za::sin(half), -za::cos(half)} * bend;
    const glm::vec3 hf = fwd(p1), hu = up(p1);
    const glm::vec3 eye = neck + (hf * vr_body_eye_forward.value + hu * vr_body_eye_up.value) * body +
                          glm::vec3{0.f, lift, 0.f};
    float           mp = 0.f, my = 0.f, mr = 0.f;
    mockAngles(hf, glm::cross(hf, hu), mp, my, mr);
    Cbuf_InsertText(
        va("vr_mock_hand head %g %g %g %g %g %g\nvr_mock_hand main %g %g %g\nvr_mock_hand off %g %g %g\n",
           eye.x,
           eye.y,
           eye.z,
           mp,
           my,
           mr,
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
    if (game.tracked)
    {
        Cvar_SetValueQuick(&vr_bodytrack_synth, game.synthWas);
    }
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
    // (liedown4: the chest down with the hips, not bridged up off the floor between the head and the hips)
    check(m.chestZ > 0.f && m.chestZ < m.pelvisZ + 2.f,
          "%s: the chest %.1f units over the floor (0 .. the pelvis's + 2)",
          name,
          m.chestZ);
    check(m.kneeZ < m.pelvisZ + 0.5f && m.footZ < m.pelvisZ + 0.5f && m.legSlope < 6.f,
          "%s: the legs flat: knees %.1f, feet %.1f units over the floor (at most the pelvis's %.1f + 0.5), steepest %.1f "
          "deg (< 6)",
          name,
          m.kneeZ,
          m.footZ,
          m.pelvisZ,
          m.legSlope);
}

void pose(const StepDef& d)
{
    switch (d.kind)
    {
        case Kind::Sit:
            mockSitUp(d.a);
            break;
        case Kind::Tuck:
            mockTuck(*d.rec, d.a, d.b);
            break;
        default:
            mockRecorded(*d.rec);
            break;
    }
}

void stepName(const StepDef& d, char* name, size_t size)
{
    if (d.kind == Kind::Sit)
    {
        snprintf(name, size, "sit-up at %.0f deg", d.a);
    }
    else if (d.kind == Kind::Tuck)
    {
        snprintf(name, size, "his face up, looking %.0f deg over the floor at the torso, the eye %.2f m higher", d.a, d.b);
    }
    else if (d.kind == Kind::StandUp)
    {
        snprintf(name, size, "standing up");
    }
    else
    {
        snprintf(name, size, "%s", d.rec->name);
    }
}

void lyingChecks(const Hull& h, const char* name)
{
    check(h.prone && h.back && !game.roseWhileLying,
          "%s: lying on the back all along (lying %d, on the back %d, up or crouched on some frame %d)",
          name,
          h.prone ? 1 : 0,
          h.back ? 1 : 0,
          game.roseWhileLying ? 1 : 0);
    check(backShare() > 0.9f,
          "%s: drawn on the back (the drawn roll %.1f, the back's share %.2f > 0.9)",
          name,
          proneroll::drawnRoll(),
          backShare());
}

void legsChecks(const Measure& m, const char* name)
{
    check(m.kneeZ < m.pelvisZ + 0.5f && m.legSlope < 6.f,
          "%s: the legs flat (knees %.1f over the floor, the pelvis %.1f; steepest %.1f deg)",
          name,
          m.kneeZ,
          m.pelvisZ,
          m.legSlope);
}

void frame(const Body& b, const hands::State& s)
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    Game& g         = game;
    g.frames++;
    if (++g.total > 72 * 200)
    {
        finish("timed out");
        return;
    }
    const StepDef& d = steps[g.step];
    if (!g.posed)
    {
        pose(d);
        g.posed          = true;
        g.frames         = 0;
        g.roseWhileLying = false;
        return;
    }
    const Hull h       = probeSlotHull(qvr::localmotion::host().serverSlot(CL_SeatIndex()));
    const bool upright = d.kind == Kind::Standing || d.kind == Kind::StandUp;
    if (!upright)
    {
        g.lain           = g.lain || h.prone;
        g.roseWhileLying = g.roseWhileLying || (g.lain && !h.prone);
    }
    bool settled = false;
    switch (d.kind)
    {
        case Kind::Standing:
            settled = g.frames >= 36 && !h.prone;
            break;
        case Kind::StandUp:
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
    char name[160];
    stepName(d, name, sizeof(name));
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
        switch (d.kind)
        {
            case Kind::Standing:
                g.eyeLift = (s.head.z - floorUnder(s.playerOrigin)) - s.headHeight * units::metresToUnits();
                Con_Printf("%s: standing: the eye %.2f units over the box's floor less the tracked height\n", NAME, g.eyeLift);
                check(!h.prone, "%s: not lying (crouched %d)", name, h.crouched ? 1 : 0);
                break;
            case Kind::StandUp:
                check(!h.prone, "%s: up from the back in %d frames", name, g.frames);
                break;
            case Kind::Flat:
            case Kind::Tuck:
                lyingChecks(h, name);
                if (d.b > 0.f)
                {
                    // (the head a little higher than the nod alone takes it: the shoulders just leaving the floor)
                    check(m.trunk > -3.f && m.trunk < 9.f,
                          "%s: the trunk %.1f deg over the floor (a little: -3 .. 9)",
                          name,
                          m.trunk);
                    legsChecks(m, name);
                }
                else
                {
                    flatChecks(m, name);
                }
                break;
            case Kind::Raised:
            case Kind::HisSitup:
                lyingChecks(h, name);
                // (His on the elbows: eyes 0.515 m, the head nearly upright looking over the feet. The skull's base
                // (the drawn neck) 0.42 m up, 0.6 m from the hip joints at 0.1: that line 32 degrees up, the back 7
                // under it -- about 25 degrees.)
                check(m.trunk > d.a && m.trunk < d.b && m.pelvisZ < vr_prone_back_hip_floor.value + 1.f,
                      "%s: the trunk %.1f deg up from the hips (%.0f .. %.0f), the pelvis %.1f over the floor (< %.1f)",
                      name,
                      m.trunk,
                      d.a,
                      d.b,
                      m.pelvisZ,
                      vr_prone_back_hip_floor.value + 1.f);
                legsChecks(m, name);
                break;
            case Kind::Sit:
            {
                if (d.a == 0.f)
                {
                    g.sitPelvis = m.pelvis;
                }
                const glm::vec2 moved{m.pelvis.x - g.sitPelvis.x, m.pelvis.y - g.sitPelvis.y};
                lyingChecks(h, name);
                check(za::abs(m.trunk - d.a) < 5.f,
                      "%s: the drawn trunk %.1f deg up (the sit-up's %.0f, within 5); head pitch %.1f",
                      name,
                      m.trunk,
                      d.a,
                      s.headAngles.x);
                check(m.pelvisZ < vr_prone_back_hip_floor.value + 1.f && glm::length(moved) < 2.f,
                      "%s: the hips on the floor where they lay: the pelvis %.1f over the floor (< %.1f), %.1f units off "
                      "the flat sit-up's (< 2)",
                      name,
                      m.pelvisZ,
                      vr_prone_back_hip_floor.value + 1.f,
                      glm::length(moved));
                legsChecks(m, name);
                break;
            }
        }
    }
    if (g.step == g.hold)
    {
        // (vr_prone_situp_test <step>: held there, the pose kept, for a look from his eyes; the shot, then the line)
        g.on = false;
        Cbuf_AddText(va("screenshot\necho %s: held at step %d\n", NAME, g.hold));
        return;
    }
    if (++g.step >= STEPS)
    {
        finish(nullptr);
        return;
    }
    g.posed = false;
}

// vr_prone_situp_test watch: a line every watchEvery frames of the drawn trunk's joints over the floor (the pelvis, the
// spine, the chest, the neck, the head), each one's axis over the floor, the legs, and what placed them (lying, the
// body's pitch and its target, the drawn roll and the back's share, the neck's bend); "watch: done" after watchLeft.
void watchFrame(const Body& b, const hands::State& s)
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    Game& g         = game;
    if (g.total++ % g.watchEvery == 0)
    {
        const float floor = floorUnder(s.playerOrigin);
        const Hull  h     = probeSlotHull(qvr::localmotion::host().serverSlot(CL_SeatIndex()));
        const auto  z     = [&](int bone) { return b.bones[bone].pos.z - floor; };
        const auto  el    = [&](int bone) { return elevation(b.bones[bone].rot[0]); };
        // (Three short lines: the console wraps a long one, and run.sh's filter keeps whole lines.)
        Con_Printf("situp_watch: f %d eye %.1f hp %.0f hr %.0f prone %d back %d lying %.2f ang %.1f tgt %.1f roll %.0f bs %.2f\n",
                   g.total - 1,
                   s.head.z - floor,
                   s.headAngles.x,
                   s.headAngles.z,
                   h.prone ? 1 : 0,
                   h.back ? 1 : 0,
                   bodyPitch.lying,
                   bodyPitch.angle,
                   bodyPitch.target,
                   proneroll::drawnRoll(),
                   backShare());
        Con_Printf(
            "situp_watchz: f %d nz %.1f z pel %.1f spn %.1f chs %.1f nck %.1f hd %.1f thi %.1f %.1f kne %.1f %.1f "
            "ft %.1f %.1f\n",
            g.total - 1,
            bodyPitch.neckShift.z,
            z(Pelvis),
            z(Spine),
            z(Chest),
            z(Neck),
            z(Head),
            z(ThighL),
            z(ThighR),
            z(CalfL),
            z(CalfR),
            z(FootL),
            z(FootR));
        const bodytrack::Trunk tr = bodytrack::trunk();
        Con_Printf("situp_watche: f %d el pel %.0f spn %.0f chs %.0f nck %.0f thi %.0f %.0f | tracked %.2f tilt %.0f\n",
                   g.total - 1,
                   el(Pelvis),
                   el(Spine),
                   el(Chest),
                   el(Neck),
                   el(ThighL),
                   el(ThighR),
                   tr.weight,
                   glm::degrees(tr.tilt));
    }
    if (g.total >= g.watchLeft)
    {
        g = Game{};
        Con_Printf("situp_watch: done\n");
    }
}

// vr_prone_situp_test [<step>]: a headset game (vrActive: the mock) on a map; with a step (0 .. the steps' count - 1),
// it stops there with the pose held and takes a screenshot (the view from his eyes: liedown3's shots).
void situpTest_f()
{
    tally.reset();
    if (!vrActive() || cls.state != ca_connected ||
        !probeSlotHull(qvr::localmotion::host().serverSlot(CL_SeatIndex())).active)
    {
        finish("no headset game here (the mock, a map)");
        return;
    }
    game = Game{};
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "watch"))
    {
        // (liedown4: a take played meanwhile, his replay -- vr_motion_play <take>; no checks, the drawn trunk's joints)
        game.on         = true;
        game.watchEvery = Cmd_Argc() > 2 ? za::max(1, Q_atoi(Cmd_Argv(2))) : 6;
        game.watchLeft  = Cmd_Argc() > 3 ? za::max(1, Q_atoi(Cmd_Argv(3))) : 72 * 60;
        return;
    }
    // tracked (liedown4): the same steps with the mock's tracked body hung under the head (vr_bodytrack_synth 2, as a
    // headset's body tracking that reads the lying body right: Quest 3's through Virtual Desktop); put back at the end.
    int arg = 1;
    if (Cmd_Argc() > arg && !q_strcasecmp(Cmd_Argv(arg), "tracked"))
    {
        game.tracked  = true;
        game.synthWas = vr_bodytrack_synth.value;
        Cvar_SetValueQuick(&vr_bodytrack_synth, 2.f);
        arg++;
    }
    proneroll::reset();
    game.on   = true;
    game.hold = Cmd_Argc() > arg ? za::clamp(Q_atoi(Cmd_Argv(arg)), 0, STEPS - 1) : -1;
}

} // namespace

void situpTestFrame(const Body& b, const hands::State& s)
{
    if (game.on && game.watchEvery > 0)
    {
        watchFrame(b, s);
    }
    else if (game.on)
    {
        frame(b, s);
    }
}

void initSitup()
{
    Cmd_AddCommand("vr_prone_situp_test", situpTest_f);
}

} // namespace qvr::avatar::detail
