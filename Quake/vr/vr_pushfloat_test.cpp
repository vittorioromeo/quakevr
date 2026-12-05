// vr_pushfloat_test.cpp -- vr_push_float_test (vr_pushfloat_test.hpp): e1m4's start, his flat note e1m4 15-32-40: the
// two panels shot (here: their trigger_once touched), the train under the armour goes down; the armour, floating at
// Item Float Height over it (VR_PickupObj_Place: MOVETYPE_NONE), comes down with it as in Quake (sv_phys.c,
// SV_PushMove's floating riders). One verdict line; ROUND26 "ambfix3".

#include "vr_pushfloat_test.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "server.h"
#include "progs.h"
#include "gl_model.h"
#include "host.h"

#include "vr_testkit.hpp"

#include "Zancle/Math/Fabs.hpp"

#include <string.h>

namespace qvr::pushfloat
{
namespace
{

constexpr const char* TEST    = "vr_push_float_test";
constexpr int         GIVE_UP = 72 * 20; // frames a step may wait (a safety net: "timed out")

enum class Step
{
    Idle,
    Load,
    Touch1,
    Touch2,
    Ride,
};

struct Test
{
    Step           step{Step::Idle};
    int            frames{0};
    int            waited{0};
    int            armour{-1};
    int            train{-1};
    float          z0{0.f};
    float          trainZ0{0.f};
    float          gap{0.f};
    testkit::Tally tally;
};
Test test; // seat-shared: one test at a time, the local game's (it loads the map)

void check(const bool ok, const char* what)
{
    test.tally.check(ok, TEST, what);
    if (ok)
    {
        Con_Printf("%s: ok %s\n", TEST, what);
    }
}

void go(const Step s)
{
    test.step   = s;
    test.frames = 0;
    test.waited = 0;
}

void finish()
{
    test.tally.verdict(TEST);
    test.step = Step::Idle;
}

void test_f()
{
    test = Test{};
    Cbuf_AddText("map e1m4\n");
    go(Step::Load);
}

// The armour over the train at e1m4's start (-280 1560), and what it stands over; false if not there.
[[nodiscard]] bool findArmour()
{
    for (int i = 1; i < sv.qcvm.num_edicts; ++i)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || strcmp(PR_GetString(e->v.classname), "item_armor2") != 0)
        {
            continue;
        }
        if (za::fabs(e->v.origin[0] + 280.f) < 8.f && za::fabs(e->v.origin[1] - 1560.f) < 8.f)
        {
            test.armour = i;
            test.train  = e->v.groundentity;
            return true;
        }
    }
    return false;
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_push_float_test", test_f);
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
        check(false, "timed out");
        finish();
        return;
    }
    if (!sv.active || cls.signon != SIGNONS || !cl.worldmodel || q_strcasecmp(cl.worldmodel->name, "maps/e1m4.bsp"))
    {
        return;
    }
    PR_SwitchQCVM(&sv.qcvm);
    switch (test.step)
    {
        case Step::Load:
            // (a second: PlaceItem dropped it, VR_PickupObj_Place floated it)
            if (test.frames < 72)
            {
                break;
            }
            check(findArmour(), "the armour over e1m4's train found");
            if (test.armour < 0)
            {
                finish();
                break;
            }
            {
                edict_t* a = EDICT_NUM(test.armour);
                edict_t* t = PROG_TO_EDICT(test.train);
                Con_Printf("%s: armour #%d at z %.1f, movetype %d, solid %d, on #%d %s (top z %.1f)\n",
                           TEST,
                           test.armour,
                           a->v.origin[2],
                           static_cast<int>(a->v.movetype),
                           static_cast<int>(a->v.solid),
                           NUM_FOR_EDICT(t),
                           PR_GetString(t->v.classname),
                           t->v.absmax[2]);
                check(!strcmp(PR_GetString(t->v.classname), "train"), "the armour stands over the train");
                test.z0      = a->v.origin[2];
                test.trainZ0 = t->v.origin[2];
                test.gap     = a->v.origin[2] - t->v.absmax[2];
            }
            Cbuf_AddText("god; notarget; setpos -436 1508 1240 0 90 0\n"); // (the left panel's trigger_once, t2)
            go(Step::Touch1);
            break;
        case Step::Touch1:
            if (test.frames >= 3)
            {
                Cbuf_AddText("setpos -28 1644 1240 0 90 0\n"); // (the right one's, t4: the counter's second)
                go(Step::Touch2);
            }
            break;
        case Step::Touch2:
            if (test.frames >= 3)
            {
                Cbuf_AddText("setpos -256 2272 1240 0 270 0\n"); // (back at the start, looking at it)
                go(Step::Ride);
            }
            break;
        case Step::Ride:
        {
            const edict_t* t = PROG_TO_EDICT(test.train);
            const edict_t* a = EDICT_NUM(test.armour);
            // (until the train has stopped at its lower corner: 436 units down at 200 a second)
            const bool down = test.trainZ0 - t->v.origin[2] > 400.f && t->v.velocity[2] == 0.f;
            if (!down)
            {
                break;
            }
            const float drop = test.z0 - a->v.origin[2];
            const float gap  = a->v.origin[2] - t->v.absmax[2];
            Con_Printf("%s: the train went down %.1f; the armour %.1f (over its top %.1f, was %.1f), in %.1f s\n",
                       TEST,
                       test.trainZ0 - t->v.origin[2],
                       drop,
                       gap,
                       test.gap,
                       static_cast<double>(test.frames) / 72.0);
            check(!a->free, "the armour still there");
            check(za::fabs(drop - (test.trainZ0 - t->v.origin[2])) < 2.f, "the armour came down with the train (vanilla)");
            check(za::fabs(gap - test.gap) < 2.f, "it floats as high over the train as before");
            finish();
            break;
        }
        default:
            break;
    }
    PR_SwitchQCVM(nullptr);
}

} // namespace qvr::pushfloat
