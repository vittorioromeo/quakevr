// vr_handreach_test.cpp -- vr_hand_reach_test (vr_handreach_test.hpp): his VR note e1m1 16-21-51 (btnhand7): e1m1's
// secret alcove, its nails on a ledge at chest height (the ledge's top z 64, its front x 272, the alcove's back wall
// past x 280): a headset hand reaching onto the ledge was pushed back out. On the mock headset, standing before it,
// the main hand put (vr_mock_hand_to, absolute) at points over the ledge, then at points inside the ledge, the back
// wall and a side wall (controls: no hand through walls). Each point held 24 frames; the hand as resolved
// (hands::current) checked. One verdict line; ROUND26 "btnhand7".

#include "vr_svstatus.hpp"
#include "vr_trace_client.hpp"
#include "vr_handreach_test.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"

#include "vr_testkit.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_handpose.hpp"
#include "vr_avatar.hpp"
#include "world.h"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

namespace qvr::handreach
{
namespace
{

constexpr const char* TEST    = "vr_hand_reach_test";
constexpr int         GIVE_UP = 72 * 20; // frames a step may wait (a safety net: "timed out")
constexpr int         HOLD    = 48;      // frames each point is held before the hand is read (the body settled)

enum class Want
{
    Reach, // the hand gets there (within 1 unit)
    Out    // the hand is held out of the wall (pushed at least 1 unit, its point in no solid)
};

struct Case
{
    const char* name;
    glm::vec3   target;
    Want        want;
    float       head; // the mock head's height, metres (1.7 standing; lower: a shorter player or a crouch)
};

// The player stands at 248 2352 40 (the box's front 264, before the ledge at 272), facing +x. The ledge's top is at
// about a short player's chest height: a hand reaching low onto it (taking the nails off it) was stopped at its front.
constexpr Case cases[] = {
    {"onto the ledge over the nails", {282.f, 2352.f, 72.f}, Want::Reach, 1.7f},
    {"onto the ledge, low", {280.f, 2348.f, 68.f}, Want::Reach, 1.7f},
    {"onto the ledge, to the side", {278.f, 2334.f, 70.f}, Want::Reach, 1.7f},
    {"over the ledge, high", {280.f, 2356.f, 84.f}, Want::Reach, 1.7f},
    {"on the ledge's top, far", {286.f, 2352.f, 65.5f}, Want::Reach, 1.7f},
    {"on the ledge's top, short player", {284.f, 2352.f, 66.f}, Want::Reach, 1.45f},
    {"over the ledge, short player", {282.f, 2346.f, 70.f}, Want::Reach, 1.45f},
    {"on the ledge's top, crouched", {280.f, 2352.f, 66.f}, Want::Reach, 1.2f},
    {"into the ledge's front (control)", {282.f, 2352.f, 52.f}, Want::Out, 1.7f},
    {"into the ledge's front, short player (control)", {282.f, 2352.f, 56.f}, Want::Out, 1.45f},
    {"through the back wall (control)", {300.f, 2352.f, 80.f}, Want::Out, 1.7f},
    {"through the back wall low, crouched (control)", {300.f, 2352.f, 70.f}, Want::Out, 1.2f},
    {"through the side wall (control)", {276.f, 2306.f, 80.f}, Want::Out, 1.7f},
    {"down through the ledge (control)", {282.f, 2352.f, 58.f}, Want::Out, 1.2f},
};
constexpr int caseCount = static_cast<int>(sizeof(cases) / sizeof(cases[0]));

enum class Step
{
    Idle,
    Load,
    Place,
    Hold,
};

struct Test
{
    Step           step{Step::Idle};
    int            frames{0};
    int            waited{0};
    int            index{0};
    testkit::Tally tally;
};
Test test; // seat-shared: one test at a time, the local game's (it loads the map)

void go(const Step s)
{
    test.step   = s;
    test.frames = 0;
    test.waited = 0;
}

void finish()
{
    Cbuf_AddText("vr_mock_hand_to_absolute 0; vr_mock_hand head\n");
    test.tally.verdict(TEST);
    test.step = Step::Idle;
}

void test_f()
{
    test = Test{};
    Cbuf_AddText("map e1m1\n");
    go(Step::Load);
}

void putHand(const glm::vec3& at)
{
    Cbuf_AddText(va("vr_mock_hand_to main %.2f %.2f %.2f\n", at.x, at.y, at.z));
}

void judge(const Case& c)
{
    const hands::State& s       = hands::current();
    const glm::vec3     at      = s.pos[HAND_MAIN];
    const glm::vec3     push    = handpose::wallPush(HAND_MAIN);
    const bool          inSolid = qvr::worldtrace::clientContents(at) == CONTENTS_SOLID;
    const glm::vec3     chest   = avatar::torso(s).chest.pos;
    const bool ok = c.want == Want::Reach ? glm::distance(at, c.target) <= 1.f : !inSolid && glm::length(push) >= 1.f;
    Con_Printf(
        "%s: %s %s: target %.1f %.1f %.1f, hand %.1f %.1f %.1f (off it %.1f%s), walls pushed it %.1f %.1f %.1f; "
        "chest %.1f %.1f %.1f\n",
        TEST,
        ok ? "ok" : "FAIL",
        c.name,
        c.target.x,
        c.target.y,
        c.target.z,
        at.x,
        at.y,
        at.z,
        glm::distance(at, c.target),
        inSolid ? ", in a wall" : "",
        push.x,
        push.y,
        push.z,
        chest.x,
        chest.y,
        chest.z);
    test.tally.check(ok, TEST, c.name);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_hand_reach_test", test_f);
}

void testFrame()
{
    if (test.step == Step::Idle)
    {
        return;
    }
    ++test.frames;
    if (++test.waited > GIVE_UP)
    {
        test.tally.check(false, TEST, "timed out");
        finish();
        return;
    }
    if (!svstatus::local().active || cls.signon != SIGNONS || !cl.worldmodel ||
        q_strcasecmp(cl.worldmodel->name, "maps/e1m1.bsp"))
    {
        return;
    }
    switch (test.step)
    {
        case Step::Load:
            // (a second: the level settled, the hands known)
            if (test.frames >= 72 && hands::current().valid)
            {
                Cbuf_AddText("god; notarget; vr_mock_hand_to_absolute 1; setpos 248 2352 40 0 0 0\n");
                go(Step::Place);
            }
            break;
        case Step::Place:
            if (test.frames == 1)
            {
                Cbuf_AddText(va("vr_mock_hand head 0 %.2f 0\n", cases[test.index].head));
            }
            if (test.frames >= 3)
            {
                putHand(cases[test.index].target);
                go(Step::Hold);
            }
            break;
        case Step::Hold:
            if (test.frames < HOLD)
            {
                putHand(cases[test.index].target); // (absolute: from the play space, each frame, as he holds it there)
                break;
            }
            judge(cases[test.index]);
            if (++test.index >= caseCount)
            {
                finish();
                break;
            }
            go(Step::Place);
            break;
        case Step::Idle:
            break;
    }
}

} // namespace qvr::handreach
