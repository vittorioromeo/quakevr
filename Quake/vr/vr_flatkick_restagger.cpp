// vr_flatkick_restagger.cpp -- vr_flat_restagger_test (stagger2; his words 2026-12-01, words_1201flat5 item 8:
// "Shoving/kicking an enemy while they're playing the stagger animation after an initial shove/kick should impart more
// velocity and likely cause them to topple. At the moment it seems that shoving/kicking an enemy a second time while
// they're backpedaling doesn't have any effect on them"; QC VR_Knockdown_Restagger, box3d::ragdollRestagger).
//
// Flat-screen, vrtesthall, god, notarget; a grunt put fresh 44 units ahead for every trial (vr_test_spawn), his stamina
// held full, the server's random numbers seeded alike for each trial's number:
// 1) travel: shoved once (steady: vr_knockdown_chance travelChance, its stagger never goes over) against shoved and shoved
//    again while it staggers (him moved againGap behind it once it is staggerFrames into its stagger;
//    vr_knockdown_restagger_topple 0: it staggers on): each second shove counted a restagger (the game's), and the
//    shoved-twice grunts' farthest over travelFrames more than moreTravel times the shoved-once ones';
// 2) topple: shoved (steady, as above: a grunt the first shove beat falls on its own within a few steps), then shoved
//    again mid-stagger at the game's knockdown chance and Shove Again: Topple Boost as they are, toppleTrials times: each
//    counted a restagger, at least toppleRate of them over at once.
// Each wait is a condition (the grunt there, the shove counted, its stagger seen); a wait past giveUp frames is a FAIL
// "timed out". Ends "flat_restagger_test: N passed, M failed". `vr_flat_restagger_test shots`: the first grunt shoved
// twice, a screenshot every shotEvery frames (vr_flat_orbit 90 130 first: from the side).

#include "vr_flatkick_pose.hpp"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_knockdown.hpp"
#include <glm/vec2.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::flatkick
{
namespace
{

constexpr const char* testName      = "flat_restagger_test";
constexpr int         giveUp        = 600;  // frames any one wait may take
constexpr int         staggerFrames = 10;   // the second shove asked this many frames into its stagger (mid-backpedal)
constexpr float       againGap      = 40.f; // units from him to the staggering grunt's middle for the second shove
constexpr int         travelFrames  = 216;  // the travel series' farthest read over 3 s from the first shove
constexpr int         toppleFrames  = 24;   // the topple series watched after the second shove
constexpr float       travelChance = 0.0001f; // the first shove's knockdown chance: a steady stagger, whatever its roll
constexpr float       moreTravel   = 1.25f;   // shoved twice, its farthest more than this times shoved once
constexpr float       toppleRate   = 0.6f;    // shoved again at the game's chance: at least this share over at once
constexpr int         onceTrials   = 3;
constexpr int         twiceTrials  = 3;
constexpr int         toppleTrials = 8;
constexpr int         trials       = onceTrials + twiceTrials + toppleTrials;
constexpr za::U64     seedBase     = 1202u;
constexpr int         shotEvery    = 3; // `shots`: frames

enum class Stage
{
    Wait,    // the map, him there
    Spawn,   // the last grunt removed, a fresh one asked for
    Settle,  // it is there; his shove free
    Blow,    // the first shove asked until the game counts it
    Stagger, // its stagger watched until staggerFrames in, his shove free: him moved behind it
    Again,   // the second shove asked until the game counts it
    Watch,   // what it did
    Done
};

struct RestaggerTest
{
    int            seat{-1};
    bool           on{false};
    bool           shots{false};
    Stage          stage{Stage::Wait};
    int            trial{0};
    int            frames{0};
    int            total{0};
    int            blowFrames{0};
    int            ent{0};
    bool           spawned{false};
    int            countWas{0};
    int            restaggersWas{0}, topplesWas{0};
    glm::vec3      home{0.f}, from{0.f};
    float          travelMax{0.f};
    float          onceSum{0.f}, twiceSum{0.f};
    int            counted{0}, toppled{0}; // the topple series' restaggers and topples
    float          chanceWas{0.6f}, surpriseWas{1.f}, toppleWas{2.5f};
    testkit::Tally tally;
};

RestaggerTest rt; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool twice(int trial)
{
    return trial >= onceTrials;
}

[[nodiscard]] bool toppleSeries(int trial)
{
    return trial >= onceTrials + twiceTrials;
}

void check(bool ok, const char* what)
{
    if (rt.tally.check(ok, testName, what))
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
}

[[nodiscard]] float fieldOf(const edict_t* e, const char* name)
{
    const eval_t* v = e ? GetEdictFieldValueByName(const_cast<edict_t*>(e), name) : nullptr;
    return v ? v->_float : 0.f;
}

// The test's grunt: the nearest living monster within 200 units of him.
[[nodiscard]] int gruntNear(const edict_t* p)
{
    int   best  = 0;
    float bestD = 200.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f)
        {
            continue;
        }
        const float d = glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin));
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return best;
}

[[nodiscard]] float levelGap(const glm::vec3& a, const glm::vec3& b)
{
    return glm::length(glm::vec2{a.x - b.x, a.y - b.y});
}

[[nodiscard]] bool shoveFree(const TestView& input)
{
    return !input.kick.running && !input.view.shoving();
}

// The shove asked once, again only if it did not take; true once the game counted it.
[[nodiscard]] bool shoveLanded(const TestView& input, RestaggerTest& t)
{
    t.blowFrames++;
    if (gameReport().shoves != t.countWas)
    {
        return true;
    }
    if (t.blowFrames == 1 || !input.view.shoving())
    {
        Cbuf_AddText("vr_flat_shove_now\n");
        t.blowFrames = 1;
    }
    return false;
}

void endTest()
{
    RestaggerTest& t     = rt;
    const float    once  = t.onceSum / static_cast<float>(onceTrials);
    const float    twice = t.twiceSum / static_cast<float>(twiceTrials);
    Con_Printf("%s: farthest shoved once %.1f, shoved again mid-stagger %.1f units (x%.2f; vr_knockdown_restagger_push %g)\n",
               testName,
               once,
               twice,
               once > 0.f ? twice / once : 0.f,
               vr_knockdown_restagger_push.value);
    Con_Printf("%s: shoved again at the game's chance: %d of %d restaggers, %d over at once (boost %g)\n",
               testName,
               t.counted,
               toppleTrials,
               t.toppled,
               t.toppleWas);
    if (t.stage == Stage::Done)
    {
        check(twice > once * moreTravel, "shoved again mid-stagger it goes farther than shoved once");
        check(t.counted == toppleTrials, "every second shove at the game's chance reached the staggering grunt");
        check(static_cast<float>(t.toppled) >= toppleRate * static_cast<float>(toppleTrials),
              "shoved again mid-stagger it mostly topples at once");
    }
    if (t.ent > 0)
    {
        Cbuf_AddText(va("vr_test_remove %d\n", t.ent));
    }
    Cbuf_AddText(
        va("vr_knockdown_chance %g; vr_knockdown_surprise %g; tune vr_knockdown_restagger_topple %g; "
           "vr_debug_stamina_hold 0; vr_stamina_set 1\n",
           t.chanceWas,
           t.surpriseWas,
           t.toppleWas));
    t.tally.verdict(testName);
    t.on = false;
}

void next(RestaggerTest& t)
{
    t.trial++;
    t.stage  = t.trial >= trials ? Stage::Done : Stage::Spawn;
    t.frames = 0;
}

[[nodiscard]] bool step(const TestView& input, RestaggerTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(input.seat);
    if (!p)
    {
        return false;
    }
    t.frames++;
    edict_t* g = t.ent > 0 && !EDICT_NUM(t.ent)->free ? EDICT_NUM(t.ent) : nullptr;
    if (g && t.stage >= Stage::Blow && t.stage <= Stage::Watch)
    {
        t.travelMax = za::max(t.travelMax, levelGap(geom::vec(g->v.origin), t.from));
        if (t.shots && t.trial == onceTrials && t.total % shotEvery == 0)
        {
            Cbuf_AddText("screenshot\n");
        }
    }
    switch (t.stage)
    {
        case Stage::Wait:
            Cbuf_AddText("vr_knockdown 1; vr_knockdown_surprise 0\n");
            t.home   = geom::vec(p->v.origin);
            t.stage  = Stage::Spawn;
            t.frames = 0;
            break;
        case Stage::Spawn:
            if (t.frames == 1)
            {
                t.spawned = false;
                if (t.ent > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.ent));
                    t.ent = 0;
                }
                geom::store(t.home, p->v.origin); // (back where he began: the last trial moved him)
                SV_LinkEdict(p, false);
                // (The first shove steady in both series: a grunt it beat falls on its own within a few steps, often
                // before a second shove's windup lands; the topple series' second at the game's chance, set below.)
                Cbuf_AddText(va("vr_knockdown_chance %g; tune vr_knockdown_restagger_topple %g\n",
                                travelChance,
                                toppleSeries(t.trial) ? t.toppleWas : 0.f));
                Cbuf_AddText("vr_debug_stamina_hold 0; vr_stamina_set 1; vr_debug_stamina_hold 1\n");
                return false;
            }
            if (!t.spawned && t.frames % 30 == 15 && gruntNear(p) != 0)
            {
                Cbuf_AddText("vr_test_kill 1\n"); // (another still near: killed, every 30 frames while one is)
            }
            else if (!t.spawned && t.frames > 2 && gruntNear(p) == 0)
            {
                t.spawned = true;
                Cbuf_AddText("vr_test_spawn 0; vr_test_spawn_dist 44; impulse 241\n");
            }
            else if (t.spawned && (t.ent = gruntNear(p)) > 0)
            {
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            if (t.frames > giveUp)
            {
                check(false, va("timed out (trial %d: no grunt)", t.trial));
                t.stage = Stage::Done;
            }
            break;
        case Stage::Settle:
            if (g && t.frames >= 10 && shoveFree(input))
            {
                t.from      = geom::vec(g->v.origin);
                t.travelMax = 0.f;
                if (t.trial == 0)
                {
                    // (The room behind it: a wall there stops its stagger, the travels' cap.)
                    const float y = glm::radians(input.yaw);
                    vec3_t      a, b;
                    geom::store(t.from, a);
                    geom::store(t.from + glm::vec3{za::cos(y), za::sin(y), 0.f} * 1000.f, b);
                    const trace_t tr = SV_Move(a, g->v.mins, g->v.maxs, b, MOVE_NOMONSTERS, g);
                    Con_Printf("%s: %.0f units of room behind the grunt\n", testName, tr.fraction * 1000.f);
                }
                t.countWas   = gameReport().shoves;
                t.blowFrames = 0;
                srvrandom::seedNow(seedBase + static_cast<za::U64>(t.trial));
                t.stage  = Stage::Blow;
                t.frames = 0;
            }
            else if (t.frames > giveUp)
            {
                check(false, va("timed out (trial %d: the grunt never settled)", t.trial));
                t.stage = Stage::Done;
            }
            break;
        case Stage::Blow:
            if (shoveLanded(input, t))
            {
                t.stage  = twice(t.trial) ? Stage::Stagger : Stage::Watch;
                t.frames = 0;
            }
            else if (t.frames > giveUp)
            {
                check(false, va("timed out (trial %d: the first shove never landed)", t.trial));
                t.stage = Stage::Done;
            }
            break;
        case Stage::Stagger:
        {
            const bool staggering = g && fieldOf(g, "vr_knockdown") == 1.f && fieldOf(g, "vr_kd_stagger") != 0.f;
            if (staggering && t.frames >= staggerFrames && shoveFree(input))
            {
                // (Him moved behind it along his look, againGap from its middle: the shove's sweep reaches it.)
                const float     y = glm::radians(input.yaw);
                const glm::vec3 fwd{za::cos(y), za::sin(y), 0.f};
                const glm::vec3 at = geom::vec(g->v.origin) - fwd * againGap;
                p->v.origin[0]     = at.x;
                p->v.origin[1]     = at.y;
                SV_LinkEdict(p, false);
                Con_Printf(
                    "%s: trial %d: staggering %d frames in, %.0f units on (its box %.0f..%.0f high over its origin, "
                    "solid %g, takedamage %g; his origin %.0f under it); shoved again\n",
                    testName,
                    t.trial,
                    t.frames,
                    levelGap(geom::vec(g->v.origin), t.from),
                    g->v.mins[2],
                    g->v.maxs[2],
                    g->v.solid,
                    g->v.takedamage,
                    g->v.origin[2] - p->v.origin[2]);
                t.countWas      = gameReport().shoves;
                t.restaggersWas = gameReport().restaggers;
                t.topplesWas    = gameReport().restaggerTopples;
                t.blowFrames    = 0;
                if (toppleSeries(t.trial))
                {
                    Cbuf_AddText(va("vr_knockdown_chance %g\n", t.chanceWas)); // (before the shove: Cbuf's order)
                }
                t.stage  = Stage::Again;
                t.frames = 0;
            }
            else if (t.frames > staggerFrames && !staggering)
            {
                check(false, va("trial %d: the grunt was no longer staggering for the second shove", t.trial));
                t.stage = Stage::Done;
            }
            else if (t.frames > giveUp)
            {
                check(false, va("timed out (trial %d: never staggering)", t.trial));
                t.stage = Stage::Done;
            }
            break;
        }
        case Stage::Again:
            if (shoveLanded(input, t))
            {
                const bool restaggered = gameReport().restaggers != t.restaggersWas;
                const bool over        = gameReport().restaggerTopples != t.topplesWas;
                Con_Printf("%s: trial %d: second shove: %s (topple chance %.2f)\n",
                           testName,
                           t.trial,
                           !restaggered ? "no restagger"
                           : over       ? "over at once"
                                        : "staggering on",
                           gameReport().restaggerChance);
                if (toppleSeries(t.trial))
                {
                    t.counted += restaggered ? 1 : 0;
                    t.toppled += over ? 1 : 0;
                }
                else
                {
                    check(restaggered && !over,
                          va("trial %d: the second shove reached the staggering grunt and it staggered on", t.trial));
                }
                t.stage  = Stage::Watch;
                t.frames = 0;
            }
            else if (t.frames > giveUp)
            {
                check(false, va("timed out (trial %d: the second shove never landed)", t.trial));
                t.stage = Stage::Done;
            }
            break;
        case Stage::Watch:
            if (toppleSeries(t.trial) ? t.frames >= toppleFrames
                                      : t.frames + (twice(t.trial) ? staggerFrames : 0) >= travelFrames)
            {
                if (!toppleSeries(t.trial))
                {
                    Con_Printf("%s: trial %d: farthest %.1f units (%s)\n",
                               testName,
                               t.trial,
                               t.travelMax,
                               twice(t.trial) ? "shoved twice" : "shoved once");
                    (twice(t.trial) ? t.twiceSum : t.onceSum) += t.travelMax;
                }
                next(t);
            }
            break;
        case Stage::Done:
            break;
    }
    return t.stage == Stage::Done;
}

void restaggerTest_f()
{
    rt      = RestaggerTest{};
    rt.seat = Cmd_LocalSeat();
    if (rt.seat < 0)
        return;
    rt.on          = true;
    rt.shots       = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots");
    rt.chanceWas   = vr_knockdown_chance.value;
    rt.surpriseWas = vr_knockdown_surprise.value;
    rt.toppleWas   = vr_knockdown_restagger_topple.value;
    Con_Printf("%s: started\n", testName);
}

} // namespace

void restaggerTestInit()
{
    Cmd_AddCommand("vr_flat_restagger_test", restaggerTest_f); // Debug > Tests (stagger2)
}

void restaggerTestFrame(const TestView& input)
{
    RestaggerTest& t = rt;
    if (!t.on || t.seat != input.seat)
    {
        return;
    }
    if (++t.total > giveUp * (trials + 4))
    {
        check(false, "timed out (the whole test)");
        endTest();
        return;
    }
    if (sv.active && input.signedOn && step(input, t))
    {
        endTest();
    }
}

} // namespace qvr::flatkick
