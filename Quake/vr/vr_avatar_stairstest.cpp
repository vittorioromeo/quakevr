// vr_avatar_stairstest.cpp -- vr_body_stairs_test (vrbody, his VR note start_2026-12-12_17-11-15: "standing right in
// between two steps on the stairs, my IK body will go down a lot and my head will stay up ... my shoulders go much
// lower than they're supposed to be and it doesn't match the position of the camera"): the local body stood, still,
// at spots a few units apart along lines that cross stair steps, ledges and holes, facing along the line, across it
// and back at each. Once settled at a spot, the drawn body against the eye that sees it (a headset's: the tracked
// head; flat-screen: the view, lowered with the body): the head bone under the eye (the neck's gap), the shoulders
// under the eye, the wrists off the hands they reach for, the trunk's own length -- each held to the same body
// standing on level ground (the map's control line). The feet may hang over a lower step, never sink into one.
// `vr_body_stairs_test [verbose] [line <x0> <y0> <x1> <y1> <top z>]`: the map's own lines (start), or one given (with
// the first line of the table as the control); `vr_body_stairs_test watch <frames>`: no spots, the body as it is
// played for that many frames (a take's replay: vr_motion_play), the head never off the neck. Prints "bodystairs: N
// passed, M failed".
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_hand.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "vr_testkit.hpp"
#include "vr_hands.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_body.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/Optional.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

struct Line
{
    const char* map; // (a part of the world model's name)
    const char* name;
    float       x0, y0, x1, y1;
    float       topZ;    // the highest floor along it (the box is swept down onto what holds it from over this)
    bool        control; // level ground: what the others are held to
};
// clang-format off
constexpr Line lines[] = {
    // start: the hall's level floor by where his take begins; the stairs of his note, through where he stood (543 484
    // on a step, 556 455 at the top's edge) and on down them; the same stairs taken at a slant.
    {"start", "level floor (control)",        625.f, 403.f, 637.f, 403.f,  0.f, true},
    {"start", "his note's stairs",            565.f, 435.f, 520.f, 535.f,  0.f, false},
    {"start", "his note's stairs, slantwise", 590.f, 440.f, 530.f, 480.f,  0.f, false},
    {"start", "the way down he took",         660.f, 468.f, 722.f, 580.f,  0.f, false},
};
// clang-format on
constexpr int   lineCount     = static_cast<int>(sizeof(lines) / sizeof(lines[0]));
constexpr float spotStep      = 4.f; // units between spots (a step's tread: 16 and more)
constexpr int   yawCount      = 3;   // at each spot: facing along the line, across it, back
constexpr int   settleFrames  = 90; // after each setpos (the feet square up under the body, then the gait's drop eases)
constexpr int   measureFrames = 12;

struct Worst
{
    float eyeOverHead{-1e9f};   // the eye over the head bone, units, most (the neck's gap: the control's + this)
    float eyeOverShould{-1e9f}; // the eye over the shoulders' middle, units, most
    float handOff{0.f};         // a wrist off the hand it reaches for, units, most
    float trunk{0.f};           // the pelvis to the head bone, units, most (the trunk and neck pulled long)
    float arm{0.f};   // a drawn arm, shoulder to elbow to wrist, units, longest (pulled long to reach its hand)
    float hover{0.f}; // a foot over its own ground, units, most (hanging over a lower step)
    float sink{0.f};  // a foot under its own ground, units, most
    float drop{0.f};  // the lowest terrainDropZ (the flat view's ride down), units
    float pelvisLo{1e9f}, pelvisHi{-1e9f}; // the pelvis under the eye at one spot, units (standing still: no bob)
    float bob{0.f};                        // the widest of those ranges, units
    float floorLo{1e9f}, floorHi{-1e9f};   // the box's floor along the line
};

struct StairsTest
{
    int   line{-1}; // -1 off
    int   spot{0}, spots{0};
    int   yaw{0};
    int   frame{0};
    int   hostFrame{-1};
    bool  verbose{false};
    bool  flat{false};
    int   watch{0};      // `watch <frames>`: no spots, the body as it is played (a take's replay) for this many frames
    float watchLo{1e9f}; // ... the least the eye was over the head bone
    Line  run[lineCount + 1]{};
    int   runCount{0};
    Worst worst[lineCount + 1]{};
    Worst here{};
    testkit::Tally tally;
};
StairsTest st; // seat-shared: a test's own (one at a time, the local body)

void stCheck(bool ok, const char* fmt, ...)
{
    char    line[360];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("bodystairs: PASS %s\n", line);
    }
    st.tally.check(ok, "bodystairs", line);
}

void place()
{
    const Line&     l = st.run[st.line];
    const glm::vec3 a{l.x0, l.y0, 0.f}, b{l.x1, l.y1, 0.f};
    const float     len = glm::distance(a, b);
    st.spots            = 1 + static_cast<int>(len / spotStep);
    const glm::vec3 dir = len > 0.f ? (b - a) / len : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 at  = a + dir * (spotStep * static_cast<float>(st.spot));
    // Where the player's box rests (swept down onto what holds it: over a step's edge, the upper step).
    const glm::vec3 from{at.x, at.y, l.topZ + 64.f};
    float           z = l.topZ + 24.f;
    if (const za::Optional<trace_t>
            tr = worldtrace::move(from, {-16.f, -16.f, -24.f}, {16.f, 16.f, 32.f}, from - glm::vec3{0.f, 0.f, 400.f}, MOVE_NORMAL);
        tr && !tr->startsolid && tr->fraction < 1.f)
    {
        z = tr->endpos[2];
    }
    const float yaw = glm::degrees(za::atan2(dir.y, dir.x)) + 90.f * static_cast<float>(st.yaw);
    Cbuf_InsertText(va("setpos %g %g %g 10 %g 0\n",
                       static_cast<double>(at.x),
                       static_cast<double>(at.y),
                       static_cast<double>(z),
                       static_cast<double>(yaw)));
    st.frame = 0;
}

void measure(const Body& b, const hands::State& s, const HandPose handPoses[2], Worst& w)
{
    auto&       gait = qvr::avatar::detail::activeMotion().gait;
    const Bind& bd   = bind();
    const float drop = terrainDropZ();
    // The eye the body is seen from: a headset's is the tracked head; the flat view rides down with the body.
    const float eyeZ = s.head.z + (st.flat ? b.groundDrop : 0.f);
    w.drop           = za::min(w.drop, drop);
    w.pelvisLo       = za::min(w.pelvisLo, eyeZ - b.bones[Pelvis].pos.z);
    w.pelvisHi       = za::max(w.pelvisHi, eyeZ - b.bones[Pelvis].pos.z);
    w.bob            = w.pelvisHi - w.pelvisLo;
    w.eyeOverHead    = za::max(w.eyeOverHead, eyeZ - b.bones[Head].pos.z);
    w.eyeOverShould  = za::max(w.eyeOverShould, eyeZ - 0.5f * (b.bones[UpperArmL].pos.z + b.bones[UpperArmR].pos.z));
    w.trunk          = za::max(w.trunk, glm::distance(b.bones[Pelvis].pos, b.bones[Head].pos));
    for (const int upper : {UpperArmL, UpperArmR})
    {
        w.arm = za::max(w.arm,
                        glm::distance(b.bones[upper].pos, b.bones[upper + 1].pos) +
                            glm::distance(b.bones[upper + 1].pos, b.bones[upper + 2].pos));
    }
    w.handOff          = za::max(w.handOff,
                                 glm::distance(b.bones[HandL].pos, handPoses[HAND_OFF].wrist),
                                 glm::distance(b.bones[HandR].pos, handPoses[HAND_MAIN].wrist));
    w.floorLo          = za::min(w.floorLo, b.footFloorZ);
    w.floorHi          = za::max(w.floorHi, b.footFloorZ);
    const float ankleH = bd.pos[FootL].z * b.m2w;
    for (int side = 0; side < 2; side++)
    {
        if (!gait.feet[side].groundValid)
        {
            continue;
        }
        const float over = b.bones[side == 0 ? FootL : FootR].pos.z - ankleH - gait.feet[side].groundZ;
        w.hover          = za::max(w.hover, over);
        w.sink           = za::max(w.sink, -over);
    }
}

void merge(Worst& into, const Worst& w)
{
    into.eyeOverHead   = za::max(into.eyeOverHead, w.eyeOverHead);
    into.eyeOverShould = za::max(into.eyeOverShould, w.eyeOverShould);
    into.handOff       = za::max(into.handOff, w.handOff);
    into.trunk         = za::max(into.trunk, w.trunk);
    into.arm           = za::max(into.arm, w.arm);
    into.hover         = za::max(into.hover, w.hover);
    into.sink          = za::max(into.sink, w.sink);
    into.drop          = za::min(into.drop, w.drop);
    into.bob           = za::max(into.bob, w.bob);
    into.floorLo       = za::min(into.floorLo, w.floorLo);
    into.floorHi       = za::max(into.floorHi, w.floorHi);
}

void printWorst(const char* name, const Worst& w)
{
    Con_Printf(
        "bodystairs: %s: eye over the head %.2f, over the shoulders %.2f, wrist off its hand %.2f, pelvis to head %.2f, arm %.2f, a "
        "foot hanging %.2f, sunk %.2f, view drop %.2f, bob %.2f, floors %.1f..%.1f\n",
        name,
        static_cast<double>(w.eyeOverHead),
        static_cast<double>(w.eyeOverShould),
        static_cast<double>(w.handOff),
        static_cast<double>(w.trunk),
        static_cast<double>(w.arm),
        static_cast<double>(w.hover),
        static_cast<double>(w.sink),
        static_cast<double>(w.drop),
        static_cast<double>(w.bob),
        static_cast<double>(w.floorLo),
        static_cast<double>(w.floorHi));
}

void verdicts()
{
    const char*  mode = st.flat ? "flat" : "headset";
    const Worst& c    = st.worst[0];
    printWorst(st.run[0].name, c);
    stCheck(c.floorHi - c.floorLo < 2.f && c.eyeOverHead < 12.f && c.sink < 2.5f,
            "%s, %s: level ground (floors within %.2f < 2, the eye %.2f over the head < 12, feet sunk %.2f < 2.5)",
            mode,
            st.run[0].name,
            c.floorHi - c.floorLo,
            c.eyeOverHead,
            c.sink);
    for (int i = 1; i < st.runCount; i++)
    {
        const char*  name = st.run[i].name;
        const Worst& w    = st.worst[i];
        printWorst(name, w);
        stCheck(w.floorHi - w.floorLo > 12.f,
                "%s, %s: the line crosses steps (the box's floor %.1f..%.1f: over 12 apart)",
                mode,
                name,
                w.floorLo,
                w.floorHi);
        // (before the fix, a headset over a step's edge: the head 12-17 units under the eye, the shoulders with it,
        // the wrists short of the hands)
        stCheck(w.eyeOverHead < c.eyeOverHead + 1.f,
                "%s, %s: the head on the neck under the eye (%.2f units under it; level ground's %.2f + 1)",
                mode,
                name,
                w.eyeOverHead,
                c.eyeOverHead);
        stCheck(w.eyeOverShould < c.eyeOverShould + 1.f,
                "%s, %s: the shoulders at their height under the eye (%.2f units; level ground's %.2f + 1)",
                mode,
                name,
                w.eyeOverShould,
                c.eyeOverShould);
        stCheck(w.handOff < c.handOff + 1.f,
                "%s, %s: the wrists at the hands (%.2f units off; level ground's %.2f + 1)",
                mode,
                name,
                w.handOff,
                c.handOff);
        stCheck(w.arm < c.arm + 0.5f,
                "%s, %s: the arms their own length (shoulder to wrist along the arm %.2f units; level ground's %.2f + 0.5)",
                mode,
                name,
                w.arm,
                c.arm);
        stCheck(w.trunk < c.trunk + 1.f,
                "%s, %s: the trunk and neck their own length (pelvis to head %.2f units; level ground's %.2f + 1)",
                mode,
                name,
                w.trunk,
                c.trunk);
        stCheck(w.bob < c.bob + 0.5f,
                "%s, %s: standing still, the body still (the pelvis under the eye within %.2f units at a spot; level "
                "ground's %.2f + 0.5)",
                mode,
                name,
                w.bob,
                c.bob);
        stCheck(w.sink < c.sink + 2.f,
                "%s, %s: no foot sunk into a step (%.2f units; level ground's %.2f + 2)",
                mode,
                name,
                w.sink,
                c.sink);
    }
    st.line = -1;
    st.tally.verdict("bodystairs");
}

void stFrame(const Body& b, const hands::State& s, const HandPose handPoses[2])
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    if (st.line < 0 || st.hostFrame == host_framecount)
    {
        return;
    }
    st.hostFrame = host_framecount;
    if (st.watch > 0)
    {
        measure(b, s, handPoses, st.here);
        st.watchLo = za::min(st.watchLo, s.head.z + (localFlat() ? b.groundDrop : 0.f) - b.bones[Head].pos.z);
        if (++st.frame >= st.watch)
        {
            printWorst("watched", st.here);
            // (the head bone's place under the eye moves with the look's pitch and a crouch: a few units; off the neck,
            // the step's 12-16 more)
            stCheck(st.here.eyeOverHead < st.watchLo + 6.f,
                    "%s, watched %d frames: the head stays on the neck under the eye (%.2f..%.2f units under it, within 6)",
                    st.flat ? "flat" : "headset",
                    st.watch,
                    st.watchLo,
                    st.here.eyeOverHead);
            st.line = -1;
            st.tally.verdict("bodystairs");
        }
        return;
    }
    if (++st.frame > settleFrames)
    {
        measure(b, s, handPoses, st.here);
    }
    if (st.frame < settleFrames + measureFrames)
    {
        return;
    }
    if (st.verbose)
    {
        Con_Printf(
            "bodystairs:   %s spot %d yaw %d: box floor %.1f middle %.1f feet %.1f %.1f | eye over head %.2f shoulders "
            "%.2f wrist off %.2f hang %.2f sunk %.2f drop %.2f (gait %.2f) bob %.2f\n",
            st.run[st.line].name,
            st.spot,
            st.yaw,
            static_cast<double>(b.footFloorZ),
            static_cast<double>(gait.centerGroundValid ? gait.centerGroundZ : -9999.f),
            static_cast<double>(gait.feet[0].groundValid ? gait.feet[0].groundZ : -9999.f),
            static_cast<double>(gait.feet[1].groundValid ? gait.feet[1].groundZ : -9999.f),
            static_cast<double>(st.here.eyeOverHead),
            static_cast<double>(st.here.eyeOverShould),
            static_cast<double>(st.here.handOff),
            static_cast<double>(st.here.hover),
            static_cast<double>(st.here.sink),
            static_cast<double>(st.here.drop),
            static_cast<double>(gait.terrainDrop),
            static_cast<double>(st.here.bob));
    }
    merge(st.worst[st.line], st.here);
    st.here = Worst{};
    if (++st.yaw >= yawCount)
    {
        st.yaw = 0;
        if (++st.spot >= st.spots)
        {
            st.spot = 0;
            if (++st.line >= st.runCount)
            {
                verdicts();
                return;
            }
        }
    }
    place();
}

void test_f()
{
    st = StairsTest{};
    if (!cl.worldmodel || vr_body_mode.value < 1.f)
    {
        Con_Printf("bodystairs: FAIL needs a map and a body (vr_body_mode 1 or more)\n");
        testkit::verdict("bodystairs", 0, 1);
        return;
    }
    int arg = 1;
    if (Cmd_Argc() > arg && !q_strcasecmp(Cmd_Argv(arg), "verbose"))
    {
        st.verbose = true;
        arg++;
    }
    if (Cmd_Argc() >= arg + 2 && !q_strcasecmp(Cmd_Argv(arg), "watch"))
    {
        st.watch = za::max(1, Q_atoi(Cmd_Argv(arg + 1)));
        st.flat  = localFlat();
        st.line  = 0;
        return;
    }
    for (const Line& l : lines)
    {
        if (q_strcasestr(cl.worldmodel->name, va("/%s.", l.map)))
        {
            st.run[st.runCount++] = l;
        }
    }
    if (Cmd_Argc() >= arg + 6 && !q_strcasecmp(Cmd_Argv(arg), "line"))
    {
        // One line given: the map's control line (its first), then this one.
        st.runCount           = za::min(st.runCount, 1);
        st.run[st.runCount++] = Line{"",
                                     "the line given",
                                     static_cast<float>(Q_atof(Cmd_Argv(arg + 1))),
                                     static_cast<float>(Q_atof(Cmd_Argv(arg + 2))),
                                     static_cast<float>(Q_atof(Cmd_Argv(arg + 3))),
                                     static_cast<float>(Q_atof(Cmd_Argv(arg + 4))),
                                     static_cast<float>(Q_atof(Cmd_Argv(arg + 5))),
                                     false};
    }
    if (st.runCount < 2 || !st.run[0].control)
    {
        Con_Printf("bodystairs: FAIL no lines for this map (start; or `line <x0> <y0> <x1> <y1> <top z>` on one of them)\n");
        testkit::verdict("bodystairs", 0, 1);
        return;
    }
    st.flat = localFlat();
    Cbuf_InsertText("-forward\n-back\n-moveleft\n-moveright\n-jump\n");
    st.line = 0;
    place();
}

} // namespace

void stairsTestFrame(const Body& b, const hands::State& s, const HandPose handPoses[2])
{
    if (!posingOther())
    {
        stFrame(b, s, handPoses);
    }
}

void initStairsTest()
{
    Cmd_AddCommand("vr_body_stairs_test", test_f);
}

} // namespace qvr::avatar::detail
