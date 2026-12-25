#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "sys.h"
#include "console.h"
#include "world.h"
// vr_box3d_ragbodytest.cpp -- vr_ragbody_test [rounds] [still] [wall] [pair] (flatshove; his note 2026-12-25: "If the
// player shoves an enemy while keeping the forward key pressed and running into them, the player sometimes phases
// through the enemy"). Flat or VR (the mock), god, notarget, an open floor ahead. A grunt, an ogre, a knight and a
// zombie, `rounds` times each (4), the server's random numbers seeded by the round: put `spawnAhead` units ahead, you
// run at it (+forward) and shove it with both hands (the game's shove: vr_knockdown_test 22) once `shoveAt` near, and
// run on for watchFor s. Every frame: how deep your body is in its torso, hips, head and legs, while it is up (its
// hips and chest over `upShare` of their standing height), on its way down, and down; whether you came out behind it;
// how far you moved. `still`: forward let go of as you shove (how often a shove takes it down, to compare). `wall`: a
// wall `wallAt` behind it. `pair`: another of them behind it. Ends "ragbody_test: N passed, M failed".

#include "vr_box3d_internal.hpp"
#include "vr_box3d_ragbody.hpp"
#include "vr_api_phys.h"
#include "vr_api_progs.h"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragbody.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace box3d::detail
{
namespace
{

constexpr const char* rbName       = "ragbody_test";
constexpr int         kinds        = 4;
constexpr int         spawnKinds[] = {0, 1, 5, 2}; // (vr_test_spawn's)
constexpr const char* kindName[]   = {"grunt", "ogre", "knight", "zombie"};
constexpr const char* kindClass[]  = {"monster_army", "monster_ogre", "monster_knight", "monster_zombie"};
constexpr float       spawnAhead   = 110.f;
constexpr float       shoveAt      = 46.f; // units between the two middles
constexpr float       watchFor     = 3.f;  // s
constexpr float       wallAt       = 50.f; // units
constexpr float       pairApart    = 70.f; // units
constexpr float       upShare      = 0.4f;
constexpr float       downShare    = 0.26f;
constexpr float       deepUnits    = 3.f; // in its body, seen as in it
constexpr float       wedgedUnits = 7.f; // ... between you and a wall (nothing to give but you, and nothing pushes you)
constexpr float       hopMost     = 9.f; // units a frame at most (a run's is 4.5)
constexpr float       riseMost    = 4.f; // units up a frame at most on a flat floor
constexpr int         giveUp      = 900; // frames any one wait may take

enum class RbStage
{
    Off,
    Spawn,
    Settle,
    Run,
    Watch
};

struct RbSums // a kind's
{
    int   rounds{0}, through{0}, fell{0}, recovered{0};
    int   upFrames{0}, upDeep{0}, fallFrames{0}, fallDeep{0}, downFrames{0}, contact{0};
    float upMost{0.f}, fallMost{0.f}, travel{0.f};
    int   hops{0}, stuck{0};
    float hopMost{0.f}, backMost{0.f}, riseMost{0.f};
};

struct RbTest
{
    RbStage        stage{RbStage::Off};
    int            player{0}, rounds{4}, trial{0}, frames{0};
    bool           still{false}, wall{false}, pair{false};
    bool           asked{false};
    int            ent[2]{0, 0}, stageOf{0};
    glm::vec3      home{0.f}, fwd{1.f, 0.f, 0.f}, last{0.f}, from{0.f};
    float          gone{0.f}, lateSpeed{0.f};
    int            lateFrames{0};
    bool           ahead{false}, passed{false}, wasDown{false}, stood{false}, ragged{false}, inIt{false};
    float          lowest{1e30f};
    RbSums         sums[kinds];
    testkit::Tally tally;
    double         placeCost{0.0}, clipCost{0.0};
    int            costed{0};
};
RbTest rb; // seat-shared: a test's own (one at a time)

[[nodiscard]] int rbKind()
{
    return rb.trial / rb.rounds;
}

void rbStage(RbStage s)
{
    rb.stage  = s;
    rb.frames = 0;
}

void rbCheck(bool ok, const char* what)
{
    if (rb.tally.check(ok, rbName, what))
    {
        Con_Printf("%s: PASS %s\n", rbName, what);
    }
}

// `text` run by the player's own client; a remote one's keys are its scenario's to hold (mp_test.py ragbody: a client
// takes no such command from a server).
void rbTell(const edict_t* p, const char* text)
{
    if (progs::loopbackSeat(p) >= 0)
    {
        Cbuf_AddText(text);
    }
}

void rbPlace(edict_t* p, const glm::vec3& at)
{
    geom::store(at, p->v.origin);
    p->v.velocity[0] = p->v.velocity[1] = p->v.velocity[2] = 0.f;
    SV_LinkEdict(p, false);
}

[[nodiscard]] int rbFind(const edict_t* p, int not_)
{
    edict_t* m = progs::nearestBy(svs.maxclients + 1,
                                  260.f,
                                  [&](edict_t* e)
    {
        return (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f && NUM_FOR_EDICT(e) != not_
                   ? glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin))
                   : 260.f;
    });
    return m ? NUM_FOR_EDICT(m) : 0;
}

// The cost of a ragdoll's shape and of a move against it (us), on the one there now.
void rbCost(int num, edict_t* p)
{
    RagdollBodies* r = ragdollOf(num);
    if (!r || !ragBodyShape(num) || rb.costed >= 200)
    {
        return;
    }
    constexpr int n  = 50;
    const double  t0 = Sys_DoubleTime();
    for (int k = 0; k < n; k++)
    {
        r->bodyStep = -1;
        (void)ragBodyShape(num);
    }
    const double t1 = Sys_DoubleTime();
    vec3_t       end;
    geom::store(geom::vec(p->v.origin) + rb.fwd * 4.f, end);
    for (int k = 0; k < n; k++)
    {
        trace_t tr{};
        tr.fraction = 1.f;
        VR_RagBodiesClip(p, p->v.origin, p->v.mins, p->v.maxs, end, &tr);
    }
    const double t2 = Sys_DoubleTime();
    rb.placeCost += (t1 - t0) / n;
    rb.clipCost += (t2 - t1) / n;
    rb.costed++;
}

void rbEnd()
{
    Cbuf_AddText("vr_debug_stamina_hold 0\n");
    if (const edict_t* p = progs::edictAt(rb.player))
    {
        rbTell(p, "-forward\n");
    }
    int   through = 0, upFrames = 0, upDeep = 0, hops = 0, stuck = 0, rounds = 0, fell = 0, contact = 0;
    float upMost = 0.f, rise = 0.f;
    for (int k = 0; k < kinds; k++)
    {
        const RbSums& s = rb.sums[k];
        Con_Printf(
            "%s: %s: %d shoved, %d down, %d back up; came out behind it %d; in it while up %d of %d frames (at most "
            "%.1f units), falling %d of %d (%.1f), down %d frames; it went %.0f units\n",
            rbName,
            kindName[k],
            s.rounds,
            s.fell,
            s.recovered,
            s.through,
            s.upDeep,
            s.upFrames,
            s.upMost,
            s.fallDeep,
            s.fallFrames,
            s.fallMost,
            s.downFrames,
            s.travel / static_cast<float>(za::max(s.rounds, 1)));
        Con_Printf("%s: %s: %d frames against it; your farthest frame %.1f units, back %.2f, up %.2f; hops %d, stuck %d\n",
                   rbName,
                   kindName[k],
                   s.contact,
                   s.hopMost,
                   s.backMost,
                   s.riseMost,
                   s.hops,
                   s.stuck);
        through += s.through;
        upFrames += s.upFrames;
        upDeep += s.upDeep;
        hops += s.hops;
        stuck += s.stuck;
        rounds += s.rounds;
        fell += s.fell;
        contact += s.contact;
        upMost = za::max(upMost, s.upMost);
        rise   = za::max(rise, s.riseMost);
    }
    const double per = 1e6 / za::max(rb.costed, 1);
    Con_Printf("%s: all: %d of %d down, %d frames against them; a ragdoll's shape %.2f us a step, a move against it %.2f us\n",
               rbName,
               fell,
               rounds,
               contact,
               rb.placeCost * per,
               rb.clipCost * per);
    rbCheck(rounds == kinds * rb.rounds, "every one was shoved into a ragdoll");
    if (!rb.still)
    {
        rbCheck(contact > 0, "you met their bodies");
    }
    rbCheck(through == 0, "you never came out behind one still up");
    rbCheck(upDeep * 50 <= upFrames,
            va("you are in one still up for at most 2%% of the frames (%d of %d)", upDeep, upFrames));
    rbCheck(hops == 0 && rise < riseMost, "nothing threw you");
    rbCheck(rb.lowest > rb.home.z - 6.f, "the floor was level (else the test's place is wrong)");
    rbCheck(stuck == 0, "nothing held you once they were down");
    rb.tally.verdict(rbName);
    rb.stage = RbStage::Off;
}

// One frame of a shoved one, your moves done, its step to come.
void rbWatch(edict_t* p, float dt)
{
    RbSums&         s  = rb.sums[rbKind()];
    const glm::vec3 at = geom::vec(p->v.origin);
    if (rb.frames > 1)
    {
        const glm::vec3 moved = at - rb.last;
        const float     far   = glm::length(glm::vec2{moved});
        s.hopMost             = za::max(s.hopMost, far);
        s.backMost            = za::max(s.backMost, -glm::dot(moved, rb.fwd));
        s.riseMost            = za::max(s.riseMost, moved.z);
        // (a remote one's moves come by the packet)
        s.hops += far > (progs::loopbackSeat(p) < 0 ? 3.f * hopMost : hopMost) ? 1 : 0;
        rb.gone += far;
        if (static_cast<float>(rb.frames) * dt > watchFor - 0.5f)
        {
            rb.lateSpeed += far / za::max(dt, 1e-4f);
            rb.lateFrames++;
        }
    }
    rb.last   = at;
    rb.lowest = za::min(rb.lowest, at.z);
    vec3_t                     m, M;
    const bool                 narrow = VR_HullEntBox(p, p->v.mins, p->v.maxs, m, M) != 0;
    const qvr::ragbody::Column c = qvr::ragbody::column(p->v.origin, narrow ? m : p->v.mins, narrow ? M : p->v.maxs);
    for (int k = 0; k < (rb.pair ? 2 : 1); k++)
    {
        edict_t* e = progs::edictAt(rb.ent[k]);
        if (!e || e->v.health <= 0.f)
        {
            continue;
        }
        const qvr::ragbody::Shape* body = ragBodyShape(rb.ent[k]);
        if (!body)
        {
            rb.stood = rb.stood || (rb.ragged && k == 0);
            continue;
        }
        rb.ragged = rb.ragged || k == 0;
        if (!ragBodyMeets(NUM_FOR_EDICT(p), rb.ent[k]))
        {
            rb.inIt = rb.inIt && k != 0; // (climbing off, over the wall: not in the way)
            continue;
        }
        rbCost(rb.ent[k], p);
        glm::vec2   out{0.f};
        const float deep = qvr::ragbody::depth(*body, c, out);
        glm::vec3   mid{0.f};
        int         n = 0, deepest = 0;
        for (int b = 0; b < body->count; b++)
        {
            const qvr::ragbody::Part& part = body->part[static_cast<za::SizeT>(b)];
            glm::vec2                 way{0.f};
            if (qvr::ragbody::overlap(part, c, way) >= deep)
            {
                deepest = part.bone;
            }
            if (part.body)
            {
                mid += 0.5f * (part.a + part.b);
                n++;
            }
        }
        const glm::vec3      off   = mid / static_cast<float>(za::max(n, 1)) - at;
        const float          along = glm::dot(off, rb.fwd);
        const float          side  = za::abs(off.x * rb.fwd.y - off.y * rb.fwd.x);
        const RagdollBodies* rag   = ragdollOf(rb.ent[k]);
        if (vr_debug_box3d.value && rag)
        {
            const ragactive::Stagger& g = rag->active.stagger;
            Con_Printf("rbt %d %d %d m=%s h=%.2f deep=%.1f along=%.0f side=%.0f steps=%d-%d led=%.0f z=%.1f in=%s speed=%.0f,%.0f\n",
                       rb.trial,
                       k,
                       rb.frames,
                       rag->active.on ? ragactive::modeName(rag->active.mode) : "off",
                       body->height,
                       deep,
                       along,
                       side,
                       g.steps,
                       g.stepsBack,
                       glm::length(g.led) * world->m2u,
                       at.z,
                       rag->rig->bones[deepest].name,
                       glm::dot(geom::vec(p->v.velocity), rb.fwd),
                       glm::dot(world->toU(b3Body_GetLinearVelocity(rag->body[0])), rb.fwd));
        }
        if (body->height >= upShare)
        {
            s.upFrames++;
            s.upDeep += deep > (rb.wall ? wedgedUnits : deepUnits) ? 1 : 0;
            s.upMost = za::max(s.upMost, deep);
            s.contact += deep > -4.f ? 1 : 0;
            if (k == 0)
            {
                rb.inIt = rb.inIt || (along > 0.f && deep > deepUnits && !rb.wasDown); // (one getting up under you: not)
                rb.passed = rb.passed || (rb.inIt && rb.ahead && along < 0.f);         // (through it, not round it)
                rb.ahead  = along > 0.f;
            }
        }
        else if (body->height > downShare)
        {
            s.fallFrames++;
            s.fallDeep += deep > deepUnits ? 1 : 0;
            s.fallMost = za::max(s.fallMost, deep);
        }
        else
        {
            s.downFrames++;
            rb.wasDown = rb.wasDown || k == 0;
        }
    }
    // (Up again: done with it before it fights back, an ogre's grenade digging a crater in the next one's floor.)
    if (static_cast<float>(rb.frames) * dt >= watchFor || (rb.stood && !rb.wasDown))
    {
        const edict_t* e = progs::edictAt(rb.ent[0]);
        s.rounds += rb.ragged ? 1 : 0;
        s.through += rb.passed ? 1 : 0;
        s.fell += rb.wasDown ? 1 : 0;
        s.recovered += rb.stood && !rb.wasDown ? 1 : 0;
        s.travel += e ? glm::length(glm::vec2{geom::vec(e->v.origin) - rb.from}) : 0.f;
        // (Down behind you, forward held: you run. A wall ahead stops you all the same.)
        const float speed = rb.lateSpeed / static_cast<float>(za::max(rb.lateFrames, 1));
        const bool  held  = !rb.still && !rb.wall && rb.wasDown && speed < 40.f;
        s.stuck += held ? 1 : 0;
        Con_Printf("%s: trial %d %s: %s%s, you went %.0f units, %.0f u/s at the end\n",
                   rbName,
                   rb.trial,
                   kindName[rbKind()],
                   !rb.ragged   ? "no ragdoll"
                   : rb.wasDown ? "down"
                   : rb.stood   ? "back up"
                                : "still at it",
                   rb.passed ? ", CAME OUT BEHIND IT" : "",
                   rb.gone,
                   speed);
        rb.trial++;
        rbStage(RbStage::Spawn);
    }
}

} // namespace

void ragBodyTestFrame(float dt)
{
    if (rb.stage == RbStage::Off)
    {
        return;
    }
    edict_t* p = progs::edictAt(rb.player);
    if (!p || dt <= 0.f)
    {
        return;
    }
    rb.frames++;
    if (rb.frames > giveUp)
    {
        rbCheck(false, va("timed out (trial %d, stage %d)", rb.trial, static_cast<int>(rb.stage)));
        rbEnd();
        return;
    }
    switch (rb.stage)
    {
        case RbStage::Spawn:
        {
            if (rb.frames == 1)
            {
                rbTell(p, "-forward\n");
                Cbuf_AddText("vr_debug_stamina_hold 0; vr_stamina_set 1; vr_debug_stamina_hold 1\n");
                for (int& e : rb.ent)
                {
                    if (e > 0 && progs::edictAt(e))
                    {
                        Cbuf_AddText(va("vr_test_remove %d\n", e));
                    }
                    e = 0;
                }
                if (rb.trial >= kinds * rb.rounds)
                {
                    rbEnd();
                    return;
                }
                rb.asked = false;
            }
            rbPlace(p, rb.home);
            if (!rb.asked && rb.frames > 6)
            {
                if (const int e = rbFind(p, 0))
                {
                    if (rb.frames % 20 == 0)
                    {
                        Cbuf_AddText(va("vr_test_remove %d\n", e)); // (another still near)
                    }
                }
                else
                {
                    rb.asked = true;
                    Cbuf_AddText(va("vr_test_spawn %d; vr_test_spawn_dist %g\n",
                                    spawnKinds[rbKind()],
                                    static_cast<double>(spawnAhead)));
                    rbTell(p, "impulse 241\n");
                    if (progs::loopbackSeat(p) < 0)
                    {
                        Cbuf_AddText(va("vr_physics_spawn %s %g 0\n", kindClass[rbKind()], static_cast<double>(spawnAhead)));
                    }
                }
            }
            else if (rb.asked && !rb.ent[0])
            {
                rb.ent[0] = rbFind(p, 0);
                if (rb.ent[0] && rb.pair)
                {
                    Cbuf_AddText("vr_test_spawn_dist 180\n");
                    rbTell(p, "impulse 241\n");
                }
            }
            else if (rb.asked && rb.pair && !rb.ent[1])
            {
                rb.ent[1] = rbFind(p, rb.ent[0]);
            }
            if (rb.ent[0] && (!rb.pair || rb.ent[1]))
            {
                rbStage(RbStage::Settle);
            }
            break;
        }
        case RbStage::Settle:
        {
            edict_t* e = progs::edictAt(rb.ent[0]);
            rbPlace(p, rb.home);
            if (!e || rb.frames < 45)
            {
                break;
            }
            glm::vec3 way = geom::vec(e->v.origin) - geom::vec(p->v.origin);
            way.z         = 0.f;
            rb.fwd        = glm::normalize(way);
            if (rb.pair)
            {
                edict_t*        f   = progs::edictAt(rb.ent[1]);
                const glm::vec3 mid = geom::vec(e->v.origin);
                if (f)
                {
                    rbPlace(f, mid + rb.fwd * pairApart); // (behind it: it is shoved into that one)
                }
            }
            srvrandom::seedNow(5200u + static_cast<za::U64>(rb.trial % rb.rounds));
            rbTell(p, "+forward\n");
            Con_Printf("%s: run %d\n", rbName, rb.trial);
            rb.ragged = rb.wasDown = rb.stood = rb.passed = rb.inIt = false;
            rb.ahead                                                = true;
            rb.gone = rb.lateSpeed = 0.f;
            rb.lateFrames          = 0;
            rbStage(RbStage::Run);
            break;
        }
        case RbStage::Run:
        {
            const edict_t* e = progs::edictAt(rb.ent[0]);
            if (e && glm::length(glm::vec2{geom::vec(e->v.origin) - geom::vec(p->v.origin)}) <= shoveAt)
            {
                rb.from = geom::vec(e->v.origin);
                Cbuf_AddText("vr_knockdown_test 22\n");
                if (rb.still)
                {
                    rbTell(p, "-forward\n");
                }
                rb.last = geom::vec(p->v.origin);
                rbStage(RbStage::Watch);
            }
            break;
        }
        case RbStage::Watch:
            rbWatch(p, dt);
            break;
        case RbStage::Off:
            break;
    }
}

void ragBodyTest_f()
{
    if (!world)
    {
        Con_Printf("%s: no game\n", rbName);
        return;
    }
    const progs::ServerVm vm;
    rb         = RbTest{};
    edict_t* p = progs::placementPlayer(Cmd_LocalSeat()); // (a dedicated server's: its first player)
    if (!p)
    {
        return;
    }
    rb.player = NUM_FOR_EDICT(p);
    for (int k = 1; k < Cmd_Argc(); k++)
    {
        const char* a = Cmd_Argv(k);
        rb.still      = rb.still || !q_strcasecmp(a, "still");
        rb.wall       = rb.wall || !q_strcasecmp(a, "wall");
        rb.pair       = rb.pair || !q_strcasecmp(a, "pair");
        if (Q_atoi(a) > 0)
        {
            rb.rounds = za::min(Q_atoi(a), 40);
        }
    }
    rb.home = geom::vec(p->v.origin);
    if (rb.wall)
    {
        // (Up to where a wall is wallAt behind where they stand.)
        const float     yaw = glm::radians(p->v.v_angle[1]);
        const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f};
        const trace_t   tr = qvr::worldtrace::serverLine(rb.home, rb.home + f * 4096.f, p);
        rb.home += f * za::max(tr.fraction * 4096.f - spawnAhead - wallAt, 0.f);
    }
    Cbuf_AddText("vr_knockdown 1\n");
    Con_Printf("%s: started (%d rounds%s%s%s)\n",
               rbName,
               rb.rounds,
               rb.still ? ", still" : "",
               rb.wall ? ", a wall behind them" : "",
               rb.pair ? ", two" : "");
    rbStage(RbStage::Spawn);
}

} // namespace box3d::detail
