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
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_progs.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragbody.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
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
constexpr const char* spawnNames[] = {"grunt", "ogre", "knight", "zombie"};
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
            spawnNames[k],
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
                   spawnNames[k],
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
            if (const RagdollBodies* down = ragdollOf(rb.ent[k]); down && down->bodyDown) // (mostly down: let through)
            {
                s.downFrames++;
                rb.wasDown = rb.wasDown || k == 0;
            }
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
                   spawnNames[rbKind()],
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

// ---- vr_ragbody_soak [tries] [case...] ---------------------------------------------------------------------------------
// Never stuck, never launched (flatshove): vrtesthall, flat, god, notarget; the grunt, ogre, knight and zombie in turn,
// `tries` a case (20). corner: it staggers into the hall's corner, he presses in after it, then backs out. backed: his
// own back in the corner, it staggers onto him. wall: against a wall. up, down: on the stairs. both: one staggering onto
// him from each side. dies: killed as he presses it. rises: gets up under him. door: a doorway of the map
// (e1m1: found by its walls), the only case for another map. step, lean (VR, the mock): at one shoved against the wall,
// his head goes 45 cm into it, or 40 cm over it and 25 down, and back (the motion: "play <file>"). Every frame:
// which of the 8 level ways the world leaves him, and which of those its body does; how fast he goes and rises. Ends "ragbody_soak: N passed, M failed".
namespace
{

constexpr const char* soakName = "ragbody_soak";
enum class SoakCase
{
    Corner,
    Backed,
    Wall,
    Up,
    Down,
    Both,
    Dies,
    Rises,
    Door,
    Step,
    Lean,
    Count
};
constexpr const char* soakCases[] = {"corner", "backed", "wall", "up", "down", "both", "dies", "rises", "door", "step", "lean"};
constexpr int   soakCount = static_cast<int>(SoakCase::Count);
constexpr float soakPress = 1.5f; // s pressed on
constexpr float soakOut   = 1.2f; // s to get out in
constexpr float soakGone  = 24.f; // units: out
constexpr float soakSlow  = 0.3f; // units a frame: a key held to no effect
constexpr float soakProbe = 4.f;  // units

enum class SoakStage
{
    Off,
    Spawn,
    Settle,
    Act,
    Press,
    Out,
    Head
};

struct SoakSums
{
    int       tries{0}, touched{0}, shut{0}, shutMost{0}, held{0}, late{0}, jumps{0};
    int       heads{0}, boxed{0};
    float     view{0.f}, viewSide{0.f}, viewFar{0.f}, viewStill{0.f}, viewBack{0.f}, boxFar{0.f}, leanMost{0.f};
    float     outMost{0.f}, deep{0.f}, speed{0.f}, rise{0.f}, drift{0.f};
    glm::vec3 where{0.f};
};

struct Soak
{
    SoakStage      stage{SoakStage::Off};
    int            player{0}, tries{20}, which{0}, trial{0}, frames{0}, act{0};
    bool           on[soakCount]{};
    int            ent[2]{0, 0}, asked{0};
    glm::vec3      head0{0.f}, headLast{0.f}, trackLast{0.f};
    glm::vec3      foe[2]{}, him{0.f}, from{0.f}, last{0.f}, start{0.f}, doorAt{0.f}, doorWay{0.f};
    float          yaw{0.f}, out{0.f};
    int            shutNow{0}, stillNow{0};
    char           play[MAX_OSPATH]{};
    bool           touching{false}, killed{false};
    const char*    key{"back"};
    SoakSums       sums[soakCount];
    testkit::Tally tally;
};
Soak soak; // seat-shared: a test's own (one at a time)

void soakStage(SoakStage s)
{
    soak.stage  = s;
    soak.frames = 0;
}

void soakFace(edict_t* p, float yaw)
{
    p->v.angles[0] = p->v.angles[2] = 0.f;
    p->v.angles[1]                  = yaw;
    p->v.fixangle                   = 1.f;
}

[[nodiscard]] glm::vec3 wayOf(float yaw)
{
    return glm::vec3{za::cos(glm::radians(yaw)), za::sin(glm::radians(yaw)), 0.f};
}

// His own box's move `far` along `way`: how much of it he gets (world: the level alone).
[[nodiscard]] bool soakBarred(edict_t* p, const glm::vec3& way, float far) // by one on its feet (its box, as any monster's)
{
    vec3_t to;
    geom::store(geom::vec(p->v.origin) + way * far, to);
    const trace_t t = SV_Move(p->v.origin, p->v.mins, p->v.maxs, to, MOVE_NORMAL, p);
    return t.fraction < 1.f && t.ent && NUM_FOR_EDICT(t.ent) > svs.maxclients && !ragBodyBump(NUM_FOR_EDICT(t.ent));
}
[[nodiscard]] float soakFree(edict_t* p, const glm::vec3& way, float far, bool world)
{
    vec3_t to;
    geom::store(geom::vec(p->v.origin) + way * far, to);
    return SV_Move(p->v.origin, p->v.mins, p->v.maxs, to, world ? MOVE_NOMONSTERS : MOVE_NORMAL, p).fraction;
}

// A doorway: level walls close on both sides of a place, wide open before and behind it (the nearest to him).
[[nodiscard]] bool findDoor(edict_t* p, glm::vec3& at, glm::vec3& way)
{
    float      best  = 1e30f;
    const auto width = [&](const glm::vec3& c, const glm::vec3& side)
    {
        const trace_t l = worldtrace::serverLine(c, c + side * 200.f, p),
                      r = worldtrace::serverLine(c, c - side * 200.f, p);
        return l.startsolid || r.startsolid ? 0.f : (l.fraction + r.fraction) * 200.f;
    };
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        const glm::vec3 c = geom::vec(e->v.origin);
        if (glm::length(c) < 1.f)
        {
            return;
        }
        for (int k = 0; k < 4; k++)
        {
            const glm::vec3 d   = wayOf(90.f * static_cast<float>(k)), side{-d.y, d.x, 0.f};
            const float     far = worldtrace::serverLine(c, c + d * 600.f, p).fraction * 600.f;
            for (float s = 64.f; s + 110.f < far; s += 16.f)
            {
                glm::vec3   q = c + d * s;
                const float w = width(q, side);
                if (w < 56.f || w > 112.f || width(q - d * 40.f, side) < w + 60.f || width(q + d * 40.f, side) < w + 60.f)
                {
                    continue;
                }
                // (its middle, on its floor, level before and behind)
                q += side * (0.5f * 200.f *
                             (worldtrace::serverLine(q, q + side * 200.f, p).fraction -
                              worldtrace::serverLine(q, q - side * 200.f, p).fraction));
                const auto floorAt = [&](const glm::vec3& a)
                { return worldtrace::serverLine(a, a - glm::vec3{0.f, 0.f, 200.f}, p).endpos[2]; };
                const float f = floorAt(q);
                if (za::abs(floorAt(q - d * 90.f) - f) > 2.f || za::abs(floorAt(q + d * 40.f) - f) > 2.f || q.z - f > 90.f)
                {
                    continue;
                }
                const float off = glm::length(c - geom::vec(p->v.origin));
                if (off < best)
                {
                    best = off;
                    at   = glm::vec3{q.x, q.y, f + 24.f};
                    way  = d;
                }
            }
        }
    });
    return best < 1e29f;
}

// Where he and they stand for a case (he a run-up from the first).
void soakPlaces()
{
    const auto c  = static_cast<SoakCase>(soak.which);
    soak.foe[1]   = glm::vec3{0.f};
    const float z = 24.f;
    switch (c)
    {
        case SoakCase::Corner:
        case SoakCase::Backed:
            soak.foe[0] = {-640.f + 60.f, -512.f + 60.f, z}; // (the other corners have a crate, the stairs, the pool)
            soak.yaw    = 225.f;
            break;
        case SoakCase::Wall:
        case SoakCase::Dies:
        case SoakCase::Step:
        case SoakCase::Lean:
            soak.foe[0] = {-450.f, 640.f - 60.f, z};
            soak.yaw    = 90.f;
            break;
        case SoakCase::Up: // (the stairs: 16 up each 16 units from x 96, y 544..640)
            soak.foe[0] = {150.f, 592.f, 120.f};
            soak.yaw    = 0.f;
            break;
        case SoakCase::Down:
            soak.foe[0] = {230.f, 592.f, 200.f};
            soak.yaw    = 180.f;
            break;
        case SoakCase::Both:
            soak.foe[0] = {0.f, -240.f, z};
            soak.foe[1] = {0.f, -360.f, z};
            soak.yaw    = 90.f;
            break;
        case SoakCase::Door:
            soak.foe[0] = soak.doorAt;
            soak.yaw    = glm::degrees(za::atan2(soak.doorWay.y, soak.doorWay.x));
            break;
        default:
            soak.foe[0] = {0.f, -200.f, z};
            soak.yaw    = 90.f;
            break;
    }
    soak.him   = soak.foe[0] - wayOf(soak.yaw) * 80.f;
    soak.him.z = c == SoakCase::Up ? z : c == SoakCase::Down ? 216.f : soak.foe[0].z;
}

void soakEnd()
{
    Cbuf_AddText("-forward; -back; -moveleft; -moveright; vr_debug_stamina_hold 0\n");
    for (int k = 0; k < soakCount; k++)
    {
        const SoakSums& s = soak.sums[k];
        if (!soak.on[k])
        {
            continue;
        }
        Con_Printf(
            "%s: %s: %d tries, %d touching; shut in by a body %d frames (%d together); key held to no effect %.2f s "
            "at most; out in %.2f s at most, %d not out (%d more with it on its feet before him); most %.0f u/s level, %.1f units up a frame, %.1f units drift with "
            "no key; deepest in one up %.1f; jumps %d\n",
            soakName,
            soakCases[k],
            s.tries,
            s.touched,
            s.shut,
            s.shutMost,
            s.held / 72.f,
            s.outMost,
            s.late,
            s.boxed,
            s.speed,
            s.rise,
            s.drift,
            s.deep,
            s.jumps);
        if (k >= static_cast<int>(SoakCase::Step))
        {
            Con_Printf(
                "%s: %s: the view, %d frames: %.1f units on, back to %.2f; %.2f in a frame at most, %.2f with the head held still, %.2f to "
                "a side; his box %.1f on, %.1f from under the head at most\n",
                soakName,
                soakCases[k],
                s.heads,
                s.viewFar,
                s.viewBack,
                s.view,
                s.viewStill,
                s.viewSide,
                s.boxFar,
                s.leanMost);
        }
        const auto check = [&](bool ok, const char* what)
        {
            if (soak.tally.check(ok, soakName, va("%s: %s", soakCases[k], what)))
            {
                Con_Printf("%s: PASS %s: %s\n", soakName, soakCases[k], what);
            }
        };
        check(s.tries == soak.tries && s.touched * 2 >= s.tries, "the tries were made, most of them touching");
        check(s.shutMost <= 3, "a body never shuts every way the level leaves (over 3 frames)");
        check(s.late == 0, "he walks out at once");
        check(s.jumps == 0, "nothing throws him");
    }
    soak.tally.verdict(soakName);
    soak.stage = SoakStage::Off;
}

// A frame of the pressing or the walk out.
void soakWatch(edict_t* p, float dt, bool keyHeld)
{
    SoakSums&       s     = soak.sums[soak.which];
    const glm::vec3 at    = geom::vec(p->v.origin);
    const glm::vec3 moved = at - soak.last;
    const float     far   = glm::length(glm::vec2{moved});
    const auto      c     = static_cast<SoakCase>(soak.which);
    const bool      steps = c == SoakCase::Up || c == SoakCase::Down;
    soak.last             = at;
    if (soak.frames > 1)
    {
        s.speed = za::max(s.speed, far / dt);
        s.rise  = za::max(s.rise, moved.z);
        if (far / dt > 420.f || moved.z > (steps ? 18.5f : 4.f) || p->v.velocity[2] > 40.f)
        {
            s.jumps++;
            if (vr_debug_box3d.value)
            {
                Con_Printf("%s: %s trial %d JUMP frame %d: %.0f %.0f %.0f to %.0f %.0f %.0f, velocity %.0f %.0f %.0f, it %s\n",
                           soakName,
                           soakCases[soak.which],
                           soak.trial,
                           soak.frames,
                           at.x - moved.x,
                           at.y - moved.y,
                           at.z - moved.z,
                           at.x,
                           at.y,
                           at.z,
                           p->v.velocity[0],
                           p->v.velocity[1],
                           p->v.velocity[2],
                           ragBodyBump(soak.ent[0]) ? "a ragdoll" : "on its feet");
            }
        }
        if (!keyHeld)
        {
            soak.out += far;
            s.drift = za::max(s.drift, soak.out);
        }
        soak.stillNow = keyHeld && far < soakSlow ? soak.stillNow + 1 : 0;
    }
    vec3_t                     m, M;
    const bool                 narrow = VR_HullEntBox(p, p->v.mins, p->v.maxs, m, M) != 0;
    const qvr::ragbody::Column col  = qvr::ragbody::column(p->v.origin, narrow ? m : p->v.mins, narrow ? M : p->v.maxs);
    bool                       body = false;
    for (const int e : soak.ent)
    {
        const qvr::ragbody::Shape* b = e > 0 ? ragBodyShape(e) : nullptr;
        if (!b || b->height < upShare)
        {
            continue;
        }
        glm::vec2   out{0.f};
        const float deep = qvr::ragbody::depth(*b, col, out);
        soak.touching    = soak.touching || deep > -6.f;
        if (!ragBodyMeets(soak.player, e))
        {
            continue; // (let through)
        }
        s.deep = za::max(s.deep, deep);
        body   = body || deep > -6.f;
    }
    soak.touching = soak.touching || body;
    int open = 0, left = 0;
    for (int k = 0; body && k < 8; k++)
    {
        const glm::vec3 way = wayOf(45.f * static_cast<float>(k));
        if (soakFree(p, way, soakProbe, true) > 0.95f && !soakBarred(p, way, soakProbe))
        {
            open++;
            left += soakFree(p, way, soakProbe, false) > 0.5f ? 1 : 0;
        }
    }
    const bool shut = open > 0 && left == 0;
    soak.shutNow    = shut ? soak.shutNow + 1 : 0;
    s.shut += shut ? 1 : 0;
    if (soak.shutNow > s.shutMost)
    {
        s.shutMost = soak.shutNow;
    }
    if (vr_debug_box3d.value && shut)
    {
        Con_Printf("%s: %s trial %d shut in at %.0f %.0f %.0f, %d ways open but for it\n",
                   soakName,
                   soakCases[soak.which],
                   soak.trial,
                   at.x,
                   at.y,
                   at.z,
                   open);
    }
}

void soakNext()
{
    soak.sums[soak.which].tries++;
    soak.sums[soak.which].touched += soak.touching ? 1 : 0;
    soak.trial++;
    if (soak.trial >= soak.tries)
    {
        soak.trial = 0;
        do
        {
            soak.which++;
        } while (soak.which < soakCount && !soak.on[soak.which]);
    }
    soakStage(SoakStage::Spawn);
}

} // namespace

void ragBodySoakFrame(float dt)
{
    if (soak.stage == SoakStage::Off || dt <= 0.f)
    {
        return;
    }
    edict_t* p = progs::edictAt(soak.player);
    if (!p)
    {
        return;
    }
    soak.frames++;
    if (soak.frames > giveUp)
    {
        (void)soak.tally.check(false,
                               soakName,
                               va("%s: timed out in stage %d", soakCases[soak.which], static_cast<int>(soak.stage)));
        soakEnd();
        return;
    }
    const auto c   = static_cast<SoakCase>(soak.which);
    const int  all = c == SoakCase::Both ? 2 : 1;
    switch (soak.stage)
    {
        case SoakStage::Spawn:
        {
            if (soak.frames == 1)
            {
                Cbuf_AddText(
                    "-forward; -back; -moveleft; -moveright; vr_debug_stamina_hold 0; vr_stamina_set 1; vr_debug_stamina_hold 1\n");
                for (int& e : soak.ent)
                {
                    if (e > 0 && progs::edictAt(e))
                    {
                        Cbuf_AddText(va("vr_test_remove %d\n", e));
                    }
                    e = 0;
                }
                if (soak.which >= soakCount)
                {
                    soakEnd();
                    return;
                }
                soakPlaces();
                soak.asked = 0;
            }
            // (Spawned one at a time on the way's open side of him, then put where the case has it.)
            rbPlace(p,
                    c == SoakCase::Door || c == SoakCase::Up || c == SoakCase::Down
                        ? soak.him
                        : glm::vec3{-300.f, -100.f, 24.f});
            soakFace(p, c == SoakCase::Door || c == SoakCase::Up || c == SoakCase::Down ? soak.yaw + 180.f : 180.f);
            if (soak.frames < 8)
            {
                break;
            }
            const int have = soak.ent[0] ? 1 : 0;
            if (soak.asked == have)
            {
                soak.asked++;
                const int kind = spawnKinds[(soak.trial + have) % kinds];
                Cbuf_AddText(va("vr_test_spawn %d; vr_test_spawn_dist 100; impulse 241\n", kind));
            }
            else if (const int e = rbFind(p, soak.ent[0]))
            {
                soak.ent[have] = e;
                rbPlace(progs::edictAt(e), soak.foe[have]);
            }
            if (soak.ent[all - 1])
            {
                soakStage(SoakStage::Settle);
            }
            break;
        }
        case SoakStage::Settle:
            rbPlace(p, soak.him);
            soakFace(p, soak.yaw);
            for (int k = 0; k < all; k++)
            {
                if (edict_t* e = progs::edictAt(soak.ent[k]))
                {
                    rbPlace(e, soak.foe[k]);
                }
            }
            if (soak.frames >= 20)
            {
                srvrandom::seedNow(7700u + static_cast<za::U64>(soak.trial));
                soak.act      = 0;
                soak.touching = false;
                soak.killed   = false;
                soak.shutNow = soak.stillNow = 0;
                soak.out                     = 0.f;
                soakStage(SoakStage::Act);
            }
            break;
        case SoakStage::Act:
        {
            const glm::vec3 way = wayOf(soak.yaw);
            if (c == SoakCase::Rises) // (knocked down, he on it, told to get up)
            {
                edict_t* e = progs::edictAt(soak.ent[0]);
                if (soak.frames == 1)
                {
                    rbPlace(p, soak.foe[0] - way * 46.f);
                    Cbuf_AddText("vr_knockdown_test 0\n");
                }
                else if (e && soak.frames == 90)
                {
                    const RagdollBodies* r = ragdollOf(soak.ent[0]);
                    glm::vec3 on = r && r->count > 0 ? world->toU(b3Body_GetPosition(r->body[0])) : geom::vec(e->v.origin);
                    on.z = 25.f;
                    rbPlace(p, on);
                    Cbuf_AddText("vr_knockdown_test 1\n");
                    soak.last = geom::vec(p->v.origin);
                    soakStage(SoakStage::Press);
                }
                break;
            }
            if (c == SoakCase::Backed) // (shoved into the corner from without, then he stands in it)
            {
                if (soak.frames == 1)
                {
                    rbPlace(p, soak.foe[0] - way * 46.f);
                    Cbuf_AddText("vr_knockdown_test 22\n");
                }
                else if (soak.frames >= 4)
                {
                    rbPlace(p, glm::vec3{-640.f + 18.f, -512.f + 18.f, 24.f});
                    soakFace(p, soak.yaw + 180.f);
                    soak.last = geom::vec(p->v.origin);
                    soakStage(SoakStage::Press);
                }
                break;
            }
            if (c == SoakCase::Step || c == SoakCase::Lean)
            {
                if (soak.frames == 1)
                {
                    rbPlace(p, soak.foe[0] - way * 46.f);
                    Cbuf_AddText("vr_knockdown_test 22\n");
                }
                else if (soak.frames >= 8) // (put at its body: as far to it as he goes)
                {
                    const glm::vec3 from = geom::vec(p->v.origin);
                    rbPlace(p, from + way * (60.f * soakFree(p, way, 60.f, false)));
                    soak.start = soak.last = geom::vec(p->v.origin);
                    soak.head0 = soak.headLast = soak.trackLast = glm::vec3{0.f};
                    Cbuf_AddText(va("vr_mock_play %s\n", Cmd_Quote(soak.play)));
                    soakStage(SoakStage::Head);
                }
                break;
            }
            if (c == SoakCase::Down) // (shoved up the stairs from below, then met from above)
            {
                if (soak.frames == 1)
                {
                    rbPlace(p, glm::vec3{soak.foe[0].x - 46.f, soak.foe[0].y, soak.foe[0].z - 48.f});
                    soakFace(p, 0.f);
                    Cbuf_AddText("vr_knockdown_test 22\n");
                }
                else if (soak.frames >= 4)
                {
                    rbPlace(p, soak.him);
                    soakFace(p, soak.yaw);
                    soak.last = geom::vec(p->v.origin);
                    Cbuf_AddText("+forward\n");
                    soakStage(SoakStage::Press);
                }
                break;
            }
            if (c == SoakCase::Both)
            {
                if (soak.frames == 1 || soak.frames == 5) // (each shoved in from its far side)
                {
                    rbPlace(p, soak.frames == 1 ? glm::vec3{0.f, -240.f + 46.f, 24.f} : glm::vec3{0.f, -360.f - 46.f, 24.f});
                    Cbuf_AddText("vr_knockdown_test 22\n");
                }
                else if (soak.frames >= 8)
                {
                    rbPlace(p, glm::vec3{0.f, -300.f, 24.f});
                    soak.last = geom::vec(p->v.origin);
                    Cbuf_AddText("+forward\n");
                    soakStage(SoakStage::Press);
                }
                break;
            }
            if (soak.frames == 1)
            {
                Cbuf_AddText("+forward\n");
            }
            const edict_t* e = progs::edictAt(soak.ent[0]);
            if (e &&
                (glm::length(glm::vec2{geom::vec(e->v.origin) - geom::vec(p->v.origin)}) <= shoveAt || soak.frames > 60))
            {
                Cbuf_AddText("vr_knockdown_test 22\n");
                soak.last = geom::vec(p->v.origin);
                soakStage(SoakStage::Press);
            }
            break;
        }
        case SoakStage::Press:
        {
            const bool still = c == SoakCase::Backed || c == SoakCase::Rises;
            soakWatch(p, dt, !still);
            soak.stillNow = 0; // (pressed against it: to be expected)
            if (c == SoakCase::Dies && !soak.killed && (soak.touching || soak.frames == 90))
            {
                soak.killed = true;
                soak.frames = za::max(soak.frames, 60); // (pressed on a while longer)
                Cbuf_AddText("vr_test_kill 1\n");
            }
            if (static_cast<float>(soak.frames) * dt >= (c == SoakCase::Rises ? 2.5f : soakPress))
            {
                // Out by a key whose way the level leaves him, back first.
                constexpr const char* keys[] = {"back", "moveleft", "moveright", "forward"};
                constexpr float       turn[] = {180.f, 90.f, -90.f, 0.f};
                const float           yaw    = p->v.v_angle[1];
                soak.key                     = keys[0];
                for (int k = 0; k < 4; k++)
                {
                    if (soakFree(p, wayOf(yaw + turn[k]), 40.f, true) > 0.95f && !soakBarred(p, wayOf(yaw + turn[k]), 40.f))
                    {
                        soak.key = keys[k];
                        break;
                    }
                }
                Cbuf_AddText(va("-forward; +%s\n", soak.key));
                soak.start = geom::vec(p->v.origin);
                soakStage(SoakStage::Out);
            }
            break;
        }
        case SoakStage::Out:
        {
            soakWatch(p, dt, soak.frames > 6); // (his speed the other way spent first)
            SoakSums&   s    = soak.sums[soak.which];
            const float gone = glm::length(glm::vec2{geom::vec(p->v.origin) - soak.start});
            const float took = static_cast<float>(soak.frames) * dt;
            s.held           = za::max(s.held, soak.stillNow);
            if (gone >= soakGone || took >= soakOut)
            {
                s.outMost = za::max(s.outMost, took);
                if (gone < soakGone)
                {
                    const bool feet = !ragBodyBump(soak.ent[0]); // (a monster before him: its box, as ever)
                    (feet ? s.boxed : s.late)++;
                    const RagdollBodies* r = ragdollOf(soak.ent[0]);
                    Con_Printf("%s: %s trial %d (%s): NOT OUT by +%s, %.1f units in %.1f s, at %.0f %.0f %.0f, it %s\n",
                               soakName,
                               soakCases[soak.which],
                               soak.trial,
                               spawnNames[soak.trial % kinds],
                               soak.key,
                               gone,
                               took,
                               p->v.origin[0],
                               p->v.origin[1],
                               p->v.origin[2],
                               !r             ? "on its feet"
                               : r->active.on ? ragactive::modeName(r->active.mode)
                                              : "a ragdoll at rest");
                }
                soakNext();
            }
            break;
        }
        case SoakStage::Head:
        {
            soak.killed = soak.killed || !ragBodyBump(soak.ent[0]);
            if (soak.killed) // (on its feet again, it hits him: its knock, not its body's; the motion seen out)
            {
                if (static_cast<float>(soak.frames) * dt >= 3.4f)
                {
                    soakNext();
                }
                break;
            }
            soak.sums[soak.which].heads++;
            soakWatch(p, dt, true);
            soak.stillNow   = 0;
            const VrMove* m = server::clientMove(p);
            if (!m)
            {
                (void)soak.tally.check(false, soakName, "a headset (the mock)");
                soakEnd();
                return;
            }
            const struct
            {
                glm::vec3 head;
            } h{m->headPos};
            const glm::vec3 box  = geom::vec(p->v.origin);
            const glm::vec3 lean = h.head - box;
            if (soak.frames <= 2)
            {
                soak.head0 = soak.headLast = h.head;
            }
            SoakSums&       s    = soak.sums[soak.which];
            const glm::vec3 step = h.head - soak.headLast;
            const float     time = static_cast<float>(soak.frames) * dt;
            s.view               = za::max(s.view, glm::length(glm::vec2{step}));
            s.viewSide           = za::max(s.viewSide, za::abs(h.head.x - soak.head0.x)); // (the way is along y)
            s.viewFar            = za::max(s.viewFar, h.head.y - soak.head0.y);
            s.boxFar             = za::max(s.boxFar, box.y - soak.start.y);
            s.leanMost           = za::max(s.leanMost, glm::length(glm::vec2{lean}));
            if ((time > 1.f && time < 2.1f) || time < 0.2f) // (the head held still)
            {
                s.viewStill = za::max(s.viewStill, glm::length(step));
            }
            if (vr_debug_box3d.value && soak.frames % 6 == 1)
            {
                Con_Printf("%s: %s trial %d frame %d: head %.2f %.2f, box %.2f %.2f, velocity %.1f %.1f %.1f, it %s\n",
                           soakName,
                           soakCases[soak.which],
                           soak.trial,
                           soak.frames,
                           h.head.x - soak.head0.x,
                           h.head.y - soak.head0.y,
                           box.x - soak.start.x,
                           box.y - soak.start.y,
                           p->v.velocity[0],
                           p->v.velocity[1],
                           p->v.velocity[2],
                           ragBodyBump(soak.ent[0]) ? "a ragdoll" : "on its feet");
            }
            soak.headLast = h.head;
            if (time >= 3.2f)
            {
                s.viewBack = za::max(s.viewBack, glm::length(glm::vec2{h.head - soak.head0}));
                soakNext();
            }
            break;
        }
        case SoakStage::Off:
            break;
    }
}

void ragBodySoak_f()
{
    if (!world)
    {
        Con_Printf("%s: no game\n", soakName);
        return;
    }
    const progs::ServerVm vm;
    soak       = Soak{};
    edict_t* p = progs::placementPlayer(Cmd_LocalSeat());
    if (!p)
    {
        return;
    }
    soak.player = NUM_FOR_EDICT(p);
    bool any    = false;
    for (int k = 1; k < Cmd_Argc(); k++)
    {
        soak.tries = Q_atoi(Cmd_Argv(k)) > 0 ? za::min(Q_atoi(Cmd_Argv(k)), 100) : soak.tries;
        if (!q_strcasecmp(Cmd_Argv(k), "play") && k + 1 < Cmd_Argc())
        {
            q_strlcpy(soak.play, Cmd_Argv(++k), sizeof(soak.play));
            continue;
        }
        for (int i = 0; i < soakCount; i++)
        {
            soak.on[i] = soak.on[i] || !q_strcasecmp(Cmd_Argv(k), soakCases[i]);
            any        = any || soak.on[i];
        }
    }
    for (int i = 0; !any && i < static_cast<int>(SoakCase::Door); i++)
    {
        soak.on[i] = true;
    }
    if (soak.on[static_cast<int>(SoakCase::Door)] && !findDoor(p, soak.doorAt, soak.doorWay))
    {
        Con_Printf("%s: FAIL no doorway found\n%s: 0 passed, 1 failed\n", soakName, soakName);
        return;
    }
    while (!soak.on[soak.which])
    {
        soak.which++;
    }
    Con_Printf("%s: started (%d tries a case; a doorway at %.0f %.0f %.0f)\n",
               soakName,
               soak.tries,
               soak.doorAt.x,
               soak.doorAt.y,
               soak.doorAt.z);
    Cbuf_AddText("vr_knockdown 1\n");
    soakStage(SoakStage::Spawn);
}

// ---- vr_ragbody_near [rounds] [foe] ------------------------------------------------------------------------------------
// How soon he gets at one going down (fallbody; his VR note 2026-12-27: "when the enemy is mostly on the ground, then the
// player can get close"). vrtesthall, god, notarget. Each foe `rounds` times (4), in turn shoved with both hands and
// knocked down outright, he left standing where he shoved it. Every frame: its state, its hips' and chest's height and
// lean, and how near the hand that holds its weapon his body gets, going straight there. Of one that goes over: from when
// it does (its stagger lost, or its knockdown) to when he can stand at that hand; whether a frame shut him out again
// before it got up; how long it kept him off while mostly down (nearLean from upright, or nearLow of its height). Of one
// staggering: the frames its body let him through. Ends "ragbody_near: N passed, M failed".
namespace
{

constexpr const char* nearName     = "ragbody_near";
constexpr const char* nearFoes[]   = {"monster_vr_grunt 110 0 4",
                                      "monster_vr_enforcer 110 0 4",
                                      "monster_vr_knight 110 0 0",
                                      "monster_ogre 110 0",
                                      "monster_vr_ogre 110 0 4",
                                      "monster_zombie 110 0"};
constexpr const char* nearTitles[] = {"armed grunt", "enforcer", "knight", "ogre", "armed ogre", "zombie"};
constexpr int         nearCount    = 6;
constexpr float       nearWatch    = 5.f;  // s
constexpr float       nearAt       = 2.f;  // units: at its hand
constexpr float       nearLean     = 60.f; // deg
constexpr float       nearLow      = 0.4f;
constexpr float       nearLate     = 0.1f; // s kept off one mostly down, at most

struct NearSums
{
    int   rounds{0}, over{0}, never{0}, shutAgain{0}, staggerFrames{0}, staggerOpen{0};
    float sum{0.f}, most{0.f}, offDown{0.f}, offMost{0.f}, leanMost{0.f}, lowest{1e30f};
};

struct Near
{
    bool           on{false}, watching{false}, asked{false}, in{false}, up{false}, ragged{false};
    int            player{0}, rounds{4}, only{-1}, trial{0}, frames{0}, ent{0};
    float          overAt{-1.f}, inAt{-1.f}, offDown{0.f};
    glm::vec3      home{0.f};
    NearSums       sums[nearCount];
    testkit::Tally tally;
};
Near nearT; // seat-shared: a test's own (one at a time)

[[nodiscard]] int nearFoe()
{
    return nearT.trial / nearT.rounds;
}

void nearEnd()
{
    for (int k = 0; k < nearCount; k++)
    {
        const NearSums& s = nearT.sums[k];
        if (s.rounds == 0)
        {
            continue;
        }
        const int went = za::max(s.over - s.never, 1);
        Con_Printf(
            "%s: %s: %d rounds, %d went over; at its hand %.2f s after (mean), %.2f at most, %d never; kept off it mostly "
            "down %.2f s in all, %.2f at most; shut out again %d; staggering: %d frames, %d open, lean to %.0f, height from "
            "%.2f\n",
            nearName,
            nearTitles[k],
            s.rounds,
            s.over,
            s.sum / static_cast<float>(went),
            s.most,
            s.never,
            s.offDown,
            s.offMost,
            s.shutAgain,
            s.staggerFrames,
            s.staggerOpen,
            s.leanMost,
            s.staggerFrames > 0 ? s.lowest : 0.f);
        const auto check = [&](bool ok, const char* what)
        {
            if (nearT.tally.check(ok, nearName, va("%s: %s", nearTitles[k], what)))
            {
                Con_Printf("%s: PASS %s: %s\n", nearName, nearTitles[k], what);
            }
        };
        check(s.over > 0, "some went over");
        check(s.never == 0 && s.offMost <= nearLate, "mostly down, it lets him at its hand");
        check(s.shutAgain == 0, "once let in, he stays so until it is up");
        check(s.staggerOpen == 0, "staggering on its feet, it stops him");
    }
    nearT.tally.verdict(nearName);
    nearT.on = false;
}

void nearNext()
{
    NearSums& s = nearT.sums[nearFoe()];
    s.rounds += nearT.ragged ? 1 : 0;
    if (nearT.overAt >= 0.f)
    {
        s.over++;
        s.never += nearT.inAt < 0.f ? 1 : 0;
        const float took = nearT.inAt < 0.f ? 0.f : nearT.inAt - nearT.overAt;
        s.sum += took;
        s.most = za::max(s.most, took);
        s.offDown += nearT.offDown;
        s.offMost = za::max(s.offMost, nearT.offDown);
    }
    nearT.trial++;
    nearT.frames   = 0;
    nearT.watching = false;
}

void nearWatchFrame(edict_t* p, float dt)
{
    NearSums&            s    = nearT.sums[nearFoe()];
    const float          time = static_cast<float>(nearT.frames) * dt;
    const RagdollBodies* r    = ragdollOf(nearT.ent);
    const auto*          b    = ragBodyShape(nearT.ent);
    if (time >= nearWatch || (nearT.ragged && !b))
    {
        nearNext();
        return;
    }
    if (!r || !b || r->count <= 0)
    {
        return;
    }
    nearT.ragged        = true;
    const bool staggers = r->active.on && r->active.mode == ragactive::Mode::Stagger;
    const bool rises    = r->active.on && r->active.mode == ragactive::Mode::Rising;
    int        hand     = r->gunPart[0] >= 0 ? r->gunPart[0] : r->active.chain[1][1];
    hand                = hand >= 0 && hand < r->count ? hand : 0;
    const glm::vec3 at  = world->toU(b3Body_GetPosition(r->body[static_cast<za::SizeT>(hand)]));
    // (From where he stands, and from beside it: one way in is enough. The level alone does not count against it.)
    float gap = 1e30f;
    for (int k = 0; k < 2; k++)
    {
        vec3_t to{at.x, at.y, p->v.origin[2]}, from;
        VectorCopy(p->v.origin, from);
        if (k == 1)
        {
            const glm::vec3 mid = world->toU(b3Body_GetPosition(r->body[0]));
            glm::vec2       out = glm::vec2{at} - glm::vec2{mid};
            out                 = glm::length(out) > 1.f ? glm::normalize(out) : glm::vec2{1.f, 0.f};
            from[0]             = at.x + out.x * 60.f;
            from[1]             = at.y + out.y * 60.f;
        }
        // (Whatever is in his way, its body or not.)
        const trace_t t = SV_Move(from, p->v.mins, p->v.maxs, to, MOVE_NORMAL, p);
        gap             = za::min(gap, glm::length(glm::vec2{t.endpos[0] - to[0], t.endpos[1] - to[1]}));
    }
    // (His way straight through its middle: what a stagger must stop.)
    const glm::vec3 mid = world->toU(b3Body_GetPosition(r->body[0]));
    glm::vec2       way = glm::vec2{mid} - glm::vec2{geom::vec(p->v.origin)};
    way                 = glm::length(way) > 1.f ? glm::normalize(way) : glm::vec2{1.f, 0.f};
    vec3_t  past{mid.x + way.x * 60.f, mid.y + way.y * 60.f, p->v.origin[2]};
    trace_t through{};
    through.fraction = 1.f;
    VR_RagBodiesClip(p, p->v.origin, p->v.mins, p->v.maxs, past, &through);
    const bool in = gap <= nearAt;
    if (vr_debug_box3d.value)
    {
        Con_Printf("near %d %s t=%.3f m=%s h=%.2f up=%.2f lean=%.0f gap=%.1f through=%d meets=%d\n",
                   nearT.trial,
                   nearTitles[nearFoe()],
                   time,
                   r->active.on ? ragactive::modeName(r->active.mode) : "off",
                   b->height,
                   b->upright,
                   b->lean,
                   gap,
                   through.fraction >= 1.f ? 1 : 0,
                   ragBodyMeets(nearT.player, nearT.ent) ? 1 : 0);
    }
    if (staggers)
    {
        s.staggerFrames++;
        s.staggerOpen += through.fraction >= 1.f ? 1 : 0;
        s.leanMost = za::max(s.leanMost, b->lean);
        s.lowest   = za::min(s.lowest, b->height);
        return;
    }
    nearT.up = nearT.up || rises;
    if (nearT.up)
    {
        return;
    }
    nearT.overAt = nearT.overAt < 0.f ? time : nearT.overAt;
    if (in && nearT.inAt < 0.f)
    {
        nearT.inAt = time;
    }
    s.shutAgain += nearT.in && !in ? 1 : 0;
    nearT.in = in;
    nearT.offDown += !in && (b->lean > nearLean || b->height < nearLow) ? dt : 0.f;
}

} // namespace

void ragBodyNearFrame(float dt)
{
    edict_t* p = nearT.on ? progs::edictAt(nearT.player) : nullptr;
    if (!p || dt <= 0.f)
    {
        return;
    }
    nearT.frames++;
    if (nearT.watching)
    {
        nearWatchFrame(p, dt);
        return;
    }
    rbPlace(p, nearT.home);
    if (nearT.frames == 1)
    {
        if (nearT.ent > 0 && progs::edictAt(nearT.ent))
        {
            Cbuf_AddText(va("vr_test_remove %d\n", nearT.ent));
        }
        nearT.ent   = 0;
        nearT.asked = false;
        if (nearT.only >= 0 && nearFoe() != nearT.only)
        {
            nearT.trial = nearFoe() < nearT.only ? nearT.only * nearT.rounds : nearCount * nearT.rounds;
        }
        if (nearT.trial >= nearCount * nearT.rounds)
        {
            nearEnd();
        }
        return;
    }
    if (nearT.frames > giveUp)
    {
        (void)nearT.tally.check(false, nearName, va("%s: not spawned", nearTitles[nearFoe()]));
        nearNext();
        return;
    }
    if (!nearT.asked && nearT.frames > 8 && !rbFind(p, 0))
    {
        nearT.asked  = true;
        nearT.frames = 10;
        Cbuf_AddText(va("vr_test_spawn_facing 1; vr_physics_spawn %s\n", nearFoes[nearFoe()]));
        return;
    }
    if (!nearT.asked)
    {
        return;
    }
    nearT.ent  = nearT.ent > 0 ? nearT.ent : rbFind(p, 0);
    edict_t* e = nearT.ent > 0 ? progs::edictAt(nearT.ent) : nullptr;
    if (!e || nearT.frames < 70)
    {
        return;
    }
    glm::vec3 way = geom::vec(e->v.origin) - geom::vec(p->v.origin);
    way.z         = 0.f;
    glm::vec3 at  = geom::vec(e->v.origin) - glm::normalize(way) * shoveAt;
    at.z          = nearT.home.z;
    rbPlace(p, at);
    srvrandom::seedNow(6100u + static_cast<za::U64>(nearT.trial % nearT.rounds));
    Cbuf_AddText(nearT.trial % 2 == 0 ? "vr_knockdown_test 22\n" : "vr_knockdown_test 0\n");
    nearT.watching = true;
    nearT.ragged = nearT.in = nearT.up = false;
    nearT.frames                       = 0;
    nearT.overAt = nearT.inAt = -1.f;
    nearT.offDown             = 0.f;
}

void ragBodyNear_f()
{
    if (!world)
    {
        Con_Printf("%s: no game\n", nearName);
        return;
    }
    const progs::ServerVm vm;
    edict_t*              p = progs::placementPlayer(Cmd_LocalSeat());
    if (!p)
    {
        return;
    }
    nearT        = Near{};
    nearT.player = NUM_FOR_EDICT(p);
    nearT.home   = geom::vec(p->v.origin);
    nearT.rounds = Q_atoi(Cmd_Argv(1)) > 0 ? za::min(Q_atoi(Cmd_Argv(1)), 40) : nearT.rounds;
    nearT.only   = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : -1;
    nearT.on     = true;
    Cbuf_AddText("vr_knockdown 1\n");
    Con_Printf("%s: started (%d rounds a foe)\n", nearName, nearT.rounds);
}

} // namespace box3d::detail
