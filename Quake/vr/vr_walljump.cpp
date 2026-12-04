// vr_walljump.cpp -- wall jumps (vr_walljump.hpp): the numbers, the bounce, the server's side of one (stamina, sounds,
// his client told), the drawn foot's kick, and vr_walljump_test.

#include "vr_walljump.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "q_defs.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_walljump.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "server.h"
#include "world.h"
#include "progs.h"
#include "vr_bodyaction.hpp"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include <Zancle/Base/Strcmp.hpp>
#include "vr_tunables_api.hpp"
#include "vr_climb.hpp"
#include "vr_hull.hpp"
#include "vr_particles.hpp"
#include "vr_physsound.hpp"
#include "render.h"
#include "vr_seat.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_scenario.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::walljump
{
namespace
{

constexpr int chanBody = 4; // QC's CHAN_BODY (the jump's grunt's channel)

// The last wall jumps the server made and the client saw (the tests, vr_walljump_debug).
struct Report
{
    int         kicks{0}; // wall jumps on the server since the map began
    Kick        last;     // the last one
    float       staminaBefore{-1.f}, staminaAfter{-1.f}, paid{0.f};
    int         grunts{0};      // grunts sent
    int         knocks{0};      // the foot's knock's sounds sent (the last one's)
    const char* material{""};   // the last knock's material
    int         clientKicks{0}; // QVR_SVC_WALLKICK read by the client
    int         offEntity{0};   // (sysprefs2, A Loco 11) the last one's entity kicked off (kicksOff; 0: a wall)
    int         shoved{0};      // (impacts) ... the live monster it shoved (0: none)
    int         reaction{0};    // (wallreact) ... its reaction (gameShove's React bits)
    bool        byBox{false};   // (wallreact) ... found by his box (the waist line passed it)
    int         propPushed{0};  // (wallreact) ... the prop it pushed (0: none)
    glm::vec3   propAt{0.f};    // (wallreact) ... where
    // (walljumpdust) The puffs of dust: the server's last point sent, the client's puffs made.
    glm::vec3 dustSent{0.f};
    int       dusts{0};      // puffs made (the client's)
    glm::vec3 dustAt{0.f};   // the last one's origin
    glm::vec3 dustFoot{0.f}; // ... the drawn foot's planted point (dustFromFoot)
    bool      dustFromFoot{false};
    glm::vec3 dustN{0.f};     // ... the wall's facing
    float     dustWall{-1.f}; // ... its distance to the wall's face (a trace's; -1: none found)
};
Report report; // seat-shared: the server's wall jumps (and the client's count of its kicks): the tests read it

// (walljumpdust) A puff of dust come from the server, waiting for its kicker's drawn foot to meet the wall (footPosed)
// or, none drawn, for the time the foot would (dustFrame): then made there (makeDust).
constexpr int dustEntShift  = 6; // WallDust's count: the motes in the low 6 bits, the kicker's entity over them
constexpr int dustMotesMask = (1 << dustEntShift) - 1;
struct Dust
{
    int       ent{-1};  // the kicker (-1: a free slot)
    double    at{0.0};  // cl.time it came
    glm::vec3 org{0.f}; // the server's point (on the wall's face at his foot's height, about)
    glm::vec3 n{0.f};   // the wall's facing
    int       motes{0};
    bool      drawn{false};   // a drawn foot seen kicking for it
    bool      planted{false}; // ... at the wall now: make it there
    glm::vec3 foot{0.f};      // ... the drawn foot (the sole's joint) as it met the wall
};
constexpr int maxDusts = 8;
Dust          dusts[maxDusts]; // seat-shared: the puffs waiting (any kicker's)
// vr_walljump_debug 3: a screenshot this long after each puff is made (its look, for the tests' pictures).
constexpr double dustShotDelay = 0.15;
double           dustShotAt    = -1.0; // seat-shared: cl.time of the next (-1: none)

// The drawn foot's kick (the client's: parseKick, leg()).
struct LegKick
{
    double    at{-1e9};    // cl.time of the kick
    glm::vec3 normal{0.f}; // the wall's facing
    int       side{-1};    // the leg (0 the body's left, 1 its right)
};
// The seat's own (QVR_SVC_WALLKICK to its player; flatanimsync: it was one for every seat, the last seat's kick drawn
// on every seat's body).
[[nodiscard]] LegKick& seatKick()
{
    return seat::part<LegKick>(seat::current(), seat::Part::WallKick);
}

// flatanimsync: another player's wall kick as posed now (avatar::poseOther: bodyaction::posingOther), from his action.
LegKick seenKick; // seat-shared: filled afresh from each other body's action as it is posed

// The kick of the body posed now: another player's (seenKick) or the seat's own.
[[nodiscard]] LegKick& lk()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    if (!o)
    {
        return seatKick();
    }
    const bool on   = o->action.kind == bodyaction::WallKick;
    seenKick.at     = cl.time - static_cast<double>(o->action.since);
    seenKick.normal = o->action.normal;
    seenKick.side   = on ? o->action.side() : -1;
    return seenKick;
}

[[nodiscard]] float smooth(float x)
{
    x = za::clamp(x, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

// The kick's share now (0 none), out and back over vr_walljump_leg_time.
[[nodiscard]] float legShare()
{
    const LegKick& legKick = lk();
    if (legKick.side < 0)
    {
        return 0.f;
    }
    const float total = za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f);
    const float since = static_cast<float>(cl.time - legKick.at);
    if (since < 0.f || since > total)
    {
        return 0.f;
    }
    const float out = za::clamp(vr_walljump_leg_out.value, 0.05f, 0.95f);
    const float u   = since / total;
    return u < out ? smooth(u / out) : 1.f - smooth((u - out) / (1.f - out));
}

// ---- vr_walljump_test --------------------------------------------------------------------------------------------
//
// vrtesthall (god, notarget), the player on the floor. A wall is found round him (the nearest upright one with room to
// run at it), then each case puts him in the air near it (the server's edict: his place and velocity; the game's own
// moves do the rest) and presses jump (+jump, -jump) when the case says:
//   1) 45 deg: run at the wall at 45 degrees (320 u/s), jump pressed just before he reaches it: a wall jump; its way out
//      the bank shot's (expected() below: the incidence and reflection angles worked out again from the angles), its
//      speed, its lift; the edict's velocity after it the same; the stamina paid (vr_walljump_stamina); the grunt and
//      the knock sent (its material); his client's kick read;
//   2) 80 deg: the same, nearly head on;
//   3) just after leaving it: against the wall, pushed off it (away), jump pressed 0.12 s after: a wall jump;
//   4) too late: the same, pressed 0.5 s after: none;
//   5) vr_walljump 0: case 1's run: none;
//   6) out of stamina (vr_stamina_set 0, when the pool is on): case 1's run: none;
//   7) like a player (walljump2: his flatscreen game never wall jumped, the test's placed flights did): on the floor,
//      facing the wall at 45 degrees, +forward runs him at it, +jump jumps him off the floor (the game's own jump),
//      -jump, and +jump again just before he meets the wall (-forward then, his way kept): a wall jump.
//      Flatscreen (-flatscreenmode: sv_phys.c's walk, VR_ClassicWallJump) and headset (his moves) alike.
//   8) upright (walljump3): against the wall facing it, just jumped straight up, +forward into it, jump pressed: a wall
//      jump at least vr_walljump_out_speed straight off it; the drawn kicking foot (walljump::leg) on the wall's face,
//      vr_walljump_leg_gap off it, never behind it;
//   9) mantling: at vrtesthall's highest mantle block, +forward +jump held (flatscreen: looking up, the flat mantle onto
//      it), let go, pressed again in the air by it: none (a ledge, and mantling);
//  10) out of the water: in the pool at its edge, +forward, jump mashed until he stands on the floor round it: none.
//  11) mantle after a wall jump (mantlewj, his words 2026-12-03: "It doesn't seem to be possible to mantle after a
//      walljump"): in the air between the highest mantle block and the platform's west face, drifting back into the
//      platform, facing the block looking up at it: jump pressed and held: a wall jump off the platform, +forward, and
//      (flatscreen) the flat mantle onto the block (a headset's body: no hands on it, the wall jump only).
// At the end, the kick's recordings by material (physsound::wallKickSets): a boot planted hard and a heavy knock.
// Each wait is a condition (on the ground, the wall jump counted, landed or the case's frames out); a wait past giveUp
// frames is a FAIL "timed out". Ends "walljump_test: N passed, M failed".

constexpr int   giveUp       = 600; // frames any one wait may take
constexpr int   settleFrames = 8;   // on the ground this long before a case
constexpr float runSpeed     = 320.f;
constexpr float startAway    = 90.f;  // units along his way from the start to the wall
constexpr float playerAway   = 170.f; // (Player) his run's start this far from the wall (along it, 45 degrees)
constexpr float playerJumpAt = 120.f; // (Player) his own jump off the floor this near the wall (along his run)
// (walljump3) vrtesthall's places (Misc/quakevr/make_vrtesthall_map.py): before its highest mantle block (x 128..192,
// its face at y 352, its top 72), and in the pool by its east edge (the water x 224..544, its top -8; the floor z 0).
constexpr float mantleSpot[3] = {160.f, 322.f, 25.f};
constexpr float waterSpot[3]  = {527.f, -256.f, -20.f};
constexpr float mantleTop     = 72.f;
// (MantleAfter) between that block's east face (x 192) and the platform's west face (x 288), 4 units off the platform,
// in the air, drifting back into it.
constexpr float afterSpot[3] = {268.f, 384.f, 40.f};
constexpr float afterVel[3]  = {120.f, 0.f, 100.f};
constexpr int   climbFrames  = 432; // (Mantle, Water) frames to get up and out at most (6 s)

enum class Stage
{
    Find,
    Settle,
    Fly,
    Drain, // (walljumpdust) after the last case: its puff of dust awaited
    Done
};

enum class Case
{
    Angle45,
    Angle80,
    After,
    Late,
    Off,
    Tired,
    Player,
    Upright, // (walljump3)
    Mantle,
    Water,
    MantleAfter, // (mantlewj)
    Count
};

struct WalljumpTest
{
    bool           on{false};
    Stage          stage{Stage::Find};
    int            frames{0};
    int            total{0};
    int            caseNum{0};
    testkit::Tally tally;
    glm::vec3      contact{0.f}; // his box's origin touching the wall (the floor's height)
    glm::vec3      n{0.f};       // the wall's facing
    glm::vec3      t{0.f};       // along it
    glm::vec3      spawn{0.f};   // (Player) his run's start (on the floor)
    glm::vec3      run{0.f};     // (Player) his run from there to the wall (unit, level: 45 degrees to it)
    int            kicksWas{0};
    int            clientKicksWas{0};
    int            pushFrame{-1}; // (After, Late) the frame he is pushed off the wall
    int            pressFrame{-1};
    float          wallWas{1.f}; // vr_walljump before the test
    bool           tired{false};
    bool           kicked{false};
    int            phase{0};        // (Player) 0 running, 1 jump held, 2 in the air, 3 pressed again, 4 waiting
    int            phaseFrame{0};   // (Player) the frame the phase began
    bool           jumped{false};   // (Player) off the floor by his own jump
    bool           airPress{false}; // (Mantle, Water) a press of jump sent with him in the air
    bool           out{false};      // (Mantle, Water) landed on top (the block, the pool's floor round it)
    bool           wasClimbing{false};
    int            dustsWas{0};    // (walljumpdust) the client's puffs made before the case
    bool           dustDue{false}; // ... the case ended with a wall jump: its puff to judge
    int            dustCase{0};    // ... that case
};
WalljumpTest test; // seat-shared: vr_walljump_test's state (one test, the host's player)

bool check(bool ok, const char* what)
{
    test.tally.check(ok, "walljump_test", what);
    if (ok)
    {
        Con_Printf("walljump_test: PASS %s\n", what);
    }
    return ok;
}

// The bank shot worked out again by angles (the test's own: not bankShot's vectors): the way in's angle off the wall,
// the bounce's angle off it (tan out = restitution x tan in), that way mixed with the stick's and the look's, kept the
// least share off the wall; its speed.
[[nodiscard]] glm::vec2 expected(const Tuning& tu, glm::vec2 in, glm::vec2 n, glm::vec2 wish, glm::vec2 look)
{
    const float     into        = za::max(0.f, -glm::dot(in, n));
    glm::vec2       along       = in + n * into; // (his way's part along the wall)
    const float     alongLen    = glm::length(along);
    const float     incidence   = za::atan2(into, alongLen);
    const float     bounceAngle = za::atan2(tu.restitution * za::sin(incidence), za::cos(incidence));
    const glm::vec2 a           = alongLen > 1e-3f ? along / alongLen : glm::vec2{0.f};
    glm::vec2       d = alongLen > 1e-3f || into > 1e-3f ? a * za::cos(bounceAngle) + n * za::sin(bounceAngle) : n;
    d                 = d * tu.bank + wish * tu.wish + look * tu.look;
    d                 = glm::length(d) > 1e-4f ? glm::normalize(d) : n;
    const float least = za::asin(za::clamp(tu.minOut, 0.f, 1.f));
    if (za::atan2(glm::dot(d, n), glm::length(d - n * glm::dot(d, n))) < least)
    {
        // (turned out to the least angle, along the wall the same way)
        const glm::vec2 side = glm::dot(d, glm::vec2{n.y, -n.x}) >= 0.f ? glm::vec2{n.y, -n.x} : glm::vec2{-n.y, n.x};
        d                    = side * za::cos(least) + n * za::sin(least);
    }
    const float speed = za::clamp(glm::length(in) * tu.keep, tu.minSpeed, za::max(tu.minSpeed, tu.maxSpeed));
    glm::vec2   v     = d * speed;
    // (walljump3) Straight off the wall at least outSpeed: the part off it raised to that, the part along it no longer
    // than leaves the whole within the most (the larger of the top speed and outSpeed).
    if (glm::dot(v, n) < tu.outSpeed)
    {
        glm::vec2   along = v - n * glm::dot(v, n);
        const float most  = za::max(za::max(tu.minSpeed, tu.maxSpeed), tu.outSpeed);
        const float room  = za::sqrt(za::max(0.f, most * most - tu.outSpeed * tu.outSpeed));
        if (glm::length(along) > room)
        {
            along = glm::normalize(along) * room;
        }
        v = n * tu.outSpeed + along;
    }
    return v;
}

[[nodiscard]] edict_t* testPlayer()
{
    return progs::localPlayer();
}

// A brush entity (a button, a door) within `radius` of `at` along the floor: a wall spot to keep away from
// (flatscreen's body presses a button it touches: vrtesthall's change the map).
[[nodiscard]] bool brushNear(const glm::vec3& at, float radius)
{
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || static_cast<int>(e->v.solid) != SOLID_BSP)
        {
            continue;
        }
        const float dx = za::max(0.f, za::max(e->v.absmin[0] - at.x, at.x - e->v.absmax[0]));
        const float dy = za::max(0.f, za::max(e->v.absmin[1] - at.y, at.y - e->v.absmax[1]));
        if (dx * dx + dy * dy < radius * radius)
        {
            return true;
        }
    }
    return false;
}

// The nearest upright wall round `p` (16 ways at his waist) with room for a run at it: false if none.
[[nodiscard]] bool findWall(edict_t* p)
{
    float best = 1e9f;
    for (int i = 0; i < 16; i++)
    {
        const float     a = glm::radians(22.5f * static_cast<float>(i));
        const glm::vec3 dir{za::cos(a), za::sin(a), 0.f};
        vec3_t          start{p->v.origin[0], p->v.origin[1], p->v.origin[2] + 1.f};
        vec3_t          end{start[0] + dir.x * 1200.f, start[1] + dir.y * 1200.f, start[2]};
        const trace_t   tr = SV_Move(start, p->v.mins, p->v.maxs, end, MOVE_NOMONSTERS, p);
        if (tr.startsolid || tr.fraction >= 1.f || za::fabs(tr.plane.normal[2]) > 0.02f)
        {
            continue;
        }
        const float dist = tr.fraction * 1200.f;
        // Tall: the same wall where the cases fly (a riser or a ledge is no wall to run at).
        vec3_t        high{start[0], start[1], start[2] + 64.f};
        vec3_t        highEnd{end[0], end[1], end[2] + 64.f};
        const trace_t up = SV_Move(high, p->v.mins, p->v.maxs, highEnd, MOVE_NOMONSTERS, p);
        if (up.startsolid || za::fabs(up.fraction * 1200.f - dist) > 2.f)
        {
            continue;
        }
        if (dist < 140.f || dist > best || brushNear(glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]}, 160.f))
        {
            continue;
        }
        const glm::vec3 n = glm::normalize(glm::vec3{tr.plane.normal[0], tr.plane.normal[1], 0.f});
        const glm::vec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        // Room for both runs (45 and 80 degrees) on one side along the wall, the box clear all the way.
        constexpr float sideSigns[2]  = {1.f, -1.f};
        constexpr float runDegrees[2] = {45.f, 80.f};
        for (const float sideSign : sideSigns)
        {
            const glm::vec3 t{-n.y * sideSign, n.x * sideSign, 0.f};
            bool            clear = true;
            for (const float deg : runDegrees)
            {
                const float     r = glm::radians(deg);
                const glm::vec3 s = at + n * (startAway * za::sin(r) + 1.f) - t * (startAway * za::cos(r)) +
                                    glm::vec3{0.f, 0.f, 24.f};
                vec3_t          from{at.x + n.x * 1.f, at.y + n.y * 1.f, at.z + 24.f};
                vec3_t          to{s.x, s.y, s.z};
                const trace_t   room = SV_Move(from, p->v.mins, p->v.maxs, to, MOVE_NOMONSTERS, p);
                clear                = clear && !room.startsolid && room.fraction >= 1.f;
            }
            const glm::vec3 run = -n * za::sin(glm::radians(45.f)) + t * za::cos(glm::radians(45.f));
            {
                // ... for his own run (Player): on the floor, from playerAway out to the wall
                vec3_t        from{at.x + n.x * 1.f, at.y + n.y * 1.f, at.z + 24.f};
                vec3_t        to{from[0] - run.x * playerAway, from[1] - run.y * playerAway, from[2]};
                const trace_t room = SV_Move(from, p->v.mins, p->v.maxs, to, MOVE_NOMONSTERS, p);
                vec3_t        low{to[0], to[1], at.z};
                const trace_t floor = SV_Move(to, p->v.mins, p->v.maxs, low, MOVE_NOMONSTERS, p);
                clear = clear && !room.startsolid && room.fraction >= 1.f && !floor.startsolid && floor.fraction >= 1.f;
            }
            {
                // ... and for the pushes off it (along it and away: half a second's way, no corner met)
                vec3_t        from{at.x + n.x * 2.f, at.y + n.y * 2.f, at.z + 24.f};
                vec3_t        to{from[0] + n.x * 80.f + t.x * 130.f, from[1] + n.y * 80.f + t.y * 130.f, from[2]};
                const trace_t room = SV_Move(from, p->v.mins, p->v.maxs, to, MOVE_NOMONSTERS, p);
                clear              = clear && !room.startsolid && room.fraction >= 1.f;
            }
            if (clear)
            {
                best         = dist;
                test.contact = at;
                test.n       = n;
                test.t       = t;
                test.run     = run;
                test.spawn   = at + n * 1.f - run * playerAway;
                break;
            }
        }
    }
    return best < 1e9f;
}

// The case's start: him in the air near the wall (the server's edict), rising.
void walljumpPlace(edict_t* p, Case c)
{
    const bool  pushed = c == Case::After || c == Case::Late;
    const float deg    = c == Case::Angle80 ? 80.f : 45.f;
    const float r      = glm::radians(deg);
    glm::vec3   org, vel;
    float       yaw = -1000.f; // (facing: a teleporter's turn; -1000 none)
    if (c == Case::Player)
    {
        // On the floor (findWall's room for it), playerAway from the wall along his run, still.
        org = test.spawn;
        vel = glm::vec3{0.f};
        yaw = glm::degrees(za::atan2(test.run.y, test.run.x));
    }
    else if (c == Case::Upright)
    {
        // Against the wall facing it, just jumped straight up (no way along the floor).
        org = test.contact + test.n * 1.f + glm::vec3{0.f, 0.f, 24.f};
        vel = glm::vec3{0.f, 0.f, 200.f};
        yaw = glm::degrees(za::atan2(-test.n.y, -test.n.x));
    }
    else if (c == Case::Mantle)
    {
        // On the floor before the hall's highest mantle block (its face 14 units ahead of his box), facing it.
        org = glm::vec3{mantleSpot[0], mantleSpot[1], mantleSpot[2]};
        vel = glm::vec3{0.f};
        yaw = 90.f;
    }
    else if (c == Case::Water)
    {
        // In the pool against its east edge (the floor's lip 8 over the water), facing it.
        org = glm::vec3{waterSpot[0], waterSpot[1], waterSpot[2]};
        vel = glm::vec3{0.f};
        yaw = 0.f;
    }
    else if (c == Case::MantleAfter)
    {
        // In the air off the platform's face, facing the block behind him (west).
        org = glm::vec3{afterSpot[0], afterSpot[1], afterSpot[2]};
        vel = glm::vec3{afterVel[0], afterVel[1], afterVel[2]};
        yaw = 180.f;
    }
    else if (pushed)
    {
        // Against the wall, running into it a little (the contact taken), then pushed off it (pushFrame).
        org = test.contact + test.n * 2.f + glm::vec3{0.f, 0.f, 24.f};
        vel = -test.n * 100.f + test.t * 200.f + glm::vec3{0.f, 0.f, 300.f};
    }
    else
    {
        const glm::vec3 way = -test.n * za::sin(r) + test.t * za::cos(r);
        org                 = test.contact - way * startAway + test.n * 1.f + glm::vec3{0.f, 0.f, 24.f};
        vel                 = way * runSpeed + glm::vec3{0.f, 0.f, 200.f};
    }
    for (int i = 0; i < 3; i++)
    {
        p->v.origin[i]   = org[i];
        p->v.velocity[i] = vel[i];
    }
    p->v.flags        = static_cast<float>(static_cast<int>(p->v.flags) & ~FL_ONGROUND);
    p->v.groundentity = 0;
    VectorCopy(p->v.origin, p->v.oldorigin); // (SV_CheckStuck's way back: here, not where he was)
    if (yaw > -999.f)
    {
        // Facing his run (as a teleporter turns him: flatscreen's view, a headset's turn); at the mantle block looking
        // up at it (vr_flat_mantle_look).
        p->v.angles[PITCH] = c == Case::Mantle || c == Case::MantleAfter ? -35.f : 0.f;
        p->v.angles[ROLL]  = 0.f;
        p->v.angles[YAW]   = yaw;
        p->v.fixangle      = 1.f;
    }
    SV_LinkEdict(p, false);
    if (vr_walljump_debug.value != 0.f)
    {
        edict_t* stuck = SV_TestEntityPosition(p);
        Con_Printf("walljump_test: case %d: placed at %.1f %.1f %.1f (box %.0f %.0f %.0f .. %.0f %.0f %.0f; %s)\n",
                   static_cast<int>(c) + 1,
                   p->v.origin[0],
                   p->v.origin[1],
                   p->v.origin[2],
                   p->v.mins[0],
                   p->v.mins[1],
                   p->v.mins[2],
                   p->v.maxs[0],
                   p->v.maxs[1],
                   p->v.maxs[2],
                   stuck ? PR_GetString(stuck->v.classname) : "clear");
    }
}

[[nodiscard]] const char* caseName(int c)
{
    constexpr const char* names[] =
        {"45 deg",
         "80 deg",
         "just after leaving",
         "too late",
         "wall jumps off",
         "out of stamina",
         "like a player",
         "upright",
         "mantling",
         "out of the water",
         "mantle after a wall jump"};
    return names[za::clamp(c, 0, static_cast<int>(Case::Count) - 1)];
}

// The case's verdicts, once it ended (`kicked`: a wall jump was counted).
void judge(edict_t* p, Case c, bool kicked)
{
    const bool wanted = c == Case::Angle45 || c == Case::Angle80 || c == Case::After || c == Case::Player ||
                        c == Case::Upright;
    if (c == Case::Player)
    {
        check(test.jumped, "like a player: off the floor by his own jump (+jump)");
    }
    if (c == Case::Mantle)
    {
        // (flatscreen: the flat mantle onto the block; a headset's body jumps at its face, no hands on it)
        check(test.airPress, "mantling: jump pressed again in the air by the block");
        if (hull::isFlat(p))
        {
            check(test.wasClimbing && test.out, "mantling: mantled onto the block (flatscreen)");
        }
    }
    if (c == Case::Water)
    {
        // (flatscreen: the water jump out over the edge; a headset's body climbs out with its hands, the keys alone
        // bob it at the surface against the edge, pressing jump there)
        if (hull::isFlat(p))
        {
            check(test.out, "out of the water: on the floor round the pool (flatscreen)");
        }
        else
        {
            Con_Printf("walljump_test: out of the water: headset: %s\n", test.out ? "out" : "at the surface by the edge");
        }
        check(test.airPress, "out of the water: jump pressed in the air out of the swim");
    }
    if (c == Case::MantleAfter)
    {
        check(kicked, "mantle after a wall jump: a wall jump off the platform");
        if (hull::isFlat(p))
        {
            check(test.wasClimbing && test.out, "mantle after a wall jump: mantled onto the block (flatscreen)");
        }
        else
        {
            Con_Printf("walljump_test: mantle after a wall jump: headset: %s\n",
                       test.out ? "on the block" : "no hands on it");
        }
        return;
    }
    if (!wanted)
    {
        check(!kicked, va("%s: no wall jump", caseName(static_cast<int>(c))));
        return;
    }
    if (!check(kicked, va("%s: a wall jump", caseName(static_cast<int>(c)))))
    {
        return;
    }
    const Kick&     k  = report.last;
    const Tuning    tu = tuning();
    const glm::vec2 in{k.inVel.x, k.inVel.y}, n{k.normal.x, k.normal.y};
    const glm::vec2 want = expected(tu, in, n, glm::vec2{k.wish.x, k.wish.y}, glm::vec2{k.look.x, k.look.y});
    const glm::vec2 got{k.out.x, k.out.y};
    const float     inAngle = glm::degrees(
        za::atan2(za::max(0.f, -glm::dot(in, n)), glm::length(in + n * za::max(0.f, -glm::dot(in, n)))));
    const float outAngle  = glm::degrees(za::atan2(glm::dot(got, n), glm::length(got - n * glm::dot(got, n))));
    const float wantAngle = glm::degrees(za::atan2(glm::dot(want, n), glm::length(want - n * glm::dot(want, n))));
    Con_Printf(
        "walljump_test: %s: in %.1f %.1f (|%.1f|, %.1f deg off the wall) wall %.3f %.3f; out %.1f %.1f %.1f (|%.1f|, "
        "%.1f deg off it); expected %.1f %.1f (|%.1f|, %.1f deg); stamina %.1f -> %.1f (paid %.2f); grunts %d, knock %d "
        "sounds on %s\n",
        caseName(static_cast<int>(c)),
        in.x,
        in.y,
        glm::length(in),
        inAngle,
        n.x,
        n.y,
        got.x,
        got.y,
        k.out.z,
        glm::length(got),
        outAngle,
        want.x,
        want.y,
        glm::length(want),
        wantAngle,
        report.staminaBefore,
        report.staminaAfter,
        report.paid,
        report.grunts,
        report.knocks,
        report.material);
    if (c == Case::Upright)
    {
        check(glm::dot(n, glm::vec2{test.n.x, test.n.y}) > 0.99f, "upright: the wall met is the wall at him");
        check(glm::dot(got, n) >= tu.outSpeed - 1.f,
              va("upright: pushed off the wall (%.1f u/s off it, %.0f at least)", glm::dot(got, n), tu.outSpeed));
    }
    else if (c != Case::After)
    {
        check(glm::dot(n, glm::vec2{test.n.x, test.n.y}) > 0.99f,
              va("%s: the wall met is the wall run at", caseName(static_cast<int>(c))));
        const float runIn = glm::degrees(za::asin(za::clamp(-glm::dot(test.run, test.n), 0.f, 1.f))); // (Player's)
        const float deg   = c == Case::Player ? runIn : c == Case::Angle80 ? 80.f : 45.f;
        check(za::fabs(inAngle - deg) < (c == Case::Player ? 10.f : 2.f), // (his own run: the air control's turn)
              va("%s: his way in is the run's (%.1f deg)", caseName(static_cast<int>(c)), inAngle));
    }
    check(glm::length(got - want) < 1.f, va("%s: the way out is the bank shot's", caseName(static_cast<int>(c))));
    check(glm::dot(got, n) > 0.f, va("%s: the way out is off the wall", caseName(static_cast<int>(c))));
    check(k.out.z >= tu.up - 0.5f && k.out.z <= za::max(tu.up, k.out.z) + 0.5f,
          va("%s: lifted (%.1f u/s up)", caseName(static_cast<int>(c)), k.out.z));
    const glm::vec2 now{p->v.velocity[0], p->v.velocity[1]};
    check(glm::length(now - got) < 2.f || static_cast<int>(p->v.flags) & FL_ONGROUND,
          va("%s: his velocity after it is the jump's (%.1f %.1f)", caseName(static_cast<int>(c)), now.x, now.y));
    if (progs::staminaOn() && tu.stamina > 0.f)
    {
        check(report.paid > 0.99f && report.staminaBefore - report.staminaAfter > tu.stamina * 0.9f,
              va("%s: stamina paid (%.1f)", caseName(static_cast<int>(c)), report.staminaBefore - report.staminaAfter));
    }
    check(report.grunts > 0 && report.knocks >= 1 && report.material[0],
          va("%s: the grunt and the knock sent (the dull impact on %s, %d sounds)",
             caseName(static_cast<int>(c)),
             report.material,
             report.knocks));
    check(report.clientKicks > test.clientKicksWas, va("%s: his client's kick read", caseName(static_cast<int>(c))));
}

void finish()
{
    // (walljump3, his words 2026-12-02: "a weird generic sound that sounds like a bouncing ball or trampoline ... The
    // sound should always feel solid") The kick's recordings by material, no soft. (impacts, his words 2026-12-04:
    // "sounds like a heavy step ... of a shambler or an ogre ... a generic [...] concrete impact sound that is short")
    // The sole's short dull impact, no heavy step, and on wood or metal a medium knock.
    constexpr const char* materials[] = {"wood", "metal", "stone"};
    for (const char* m : materials)
    {
        const char* plant = "";
        const char* knock = "";
        const bool  ok    = physsound::wallKickSets(m, plant, knock);
        check(ok && q_strcasestr(plant, "wallkick") && !q_strcasestr(knock, "soft") && !q_strcasestr(knock, "step_") &&
                  (q_strcasestr(knock, "_m1") || q_strcasestr(knock, "wallkick")),
              va("the kick's sound on %s: a short dull impact (%s) and a medium knock (%s)", m, plant, knock));
    }
    Cbuf_AddText(va("-jump\n-forward\nvr_walljump %g\nvr_stamina_set 1\n", test.wallWas));
    test.tally.verdict("walljump_test");
    test.on = false;
}

// (Player) One frame of the run like a player's: his keys through the console (+forward, +jump), his view at the run;
// true: the case ended (a wall jump and his client's kick, or landed without one).
[[nodiscard]] bool playerFly(edict_t* p)
{
    WalljumpTest&   t   = test;
    const glm::vec3 way = t.run; // (he faces it: place's fixangle)
    const glm::vec3 org{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
    const float     off    = glm::dot(org - t.contact, t.n); // (his box's origin off the wall's contact)
    const bool      ground = (static_cast<int>(p->v.flags) & FL_ONGROUND) != 0;
    const int       since  = t.frames - t.phaseFrame;
    t.kicked               = t.kicked || report.kicks != t.kicksWas;
    if (vr_walljump_debug.value != 0.f)
    {
        Con_Printf("walljump_test: like a player: frame %d phase %d at %.1f %.1f %.1f (%.1f off) vel %.0f %.0f %.0f%s%s\n",
                   t.frames,
                   t.phase,
                   org.x,
                   org.y,
                   org.z,
                   off,
                   p->v.velocity[0],
                   p->v.velocity[1],
                   p->v.velocity[2],
                   ground ? " ground" : "",
                   p->v.button2 != 0.f ? " jump" : "");
    }
    switch (t.phase)
    {
        case 0: // running at it; his jump off the floor near enough
            if (t.frames == 1)
            {
                Cbuf_AddText("+forward\n");
            }
            if (ground && glm::dot(t.contact - org, way) <= playerJumpAt && t.frames > settleFrames)
            {
                Cbuf_AddText("+jump\n");
                t.phase      = 1;
                t.phaseFrame = t.frames;
            }
            break;
        case 1: // the jump key held a little, then let go
            t.jumped = t.jumped || !ground;
            if (since >= 4)
            {
                Cbuf_AddText("-jump\n");
                t.phase      = 2;
                t.phaseFrame = t.frames;
            }
            break;
        case 2: // in the air: pressed again just before he meets the wall
            t.jumped = t.jumped || !ground;
            if (!ground && off <= tuning().reach + 6.f)
            {
                Cbuf_AddText("+jump\n-forward\n");
                t.phase      = 3;
                t.phaseFrame = t.frames;
            }
            else if (ground && t.jumped && since > 4)
            {
                Cbuf_AddText("-forward\n");
                Con_Printf("walljump_test: like a player: landed %.1f off the wall before pressing again\n", off);
                return true;
            }
            break;
        case 3:
            if (since >= 4)
            {
                Cbuf_AddText("-jump\n");
                t.phase      = 4;
                t.phaseFrame = t.frames;
            }
            break;
        default:
            if (t.kicked ? report.clientKicks != t.clientKicksWas : ground)
            {
                return true;
            }
            break;
    }
    return false;
}

// (Mantle, Water; walljump3, his words 2026-12-02: "it seems to get unintentionally triggered when mantling or trying
// to get out of the water") One frame of a climb up and out, his keys through the console: at the mantle block,
// +forward and +jump held (flatscreen: looking up at it, the flat mantle), let go, and pressed again in the air by it;
// in the pool, +forward into its edge and jump mashed (6 frames down, 6 up). True: the case ended (standing on top, or
// the frames out).
[[nodiscard]] bool climbOutFly(edict_t* p, Case c)
{
    WalljumpTest& t        = test;
    const bool    ground   = (static_cast<int>(p->v.flags) & FL_ONGROUND) != 0;
    const int     since    = t.frames - t.phaseFrame;
    const bool    climbing = climb::climbing(p);
    t.wasClimbing          = t.wasClimbing || climbing;
    t.kicked               = t.kicked || report.kicks != t.kicksWas;
    if (vr_walljump_debug.value != 0.f)
    {
        Con_Printf("walljump_test: %s: frame %d phase %d at %.1f %.1f %.1f vel %.0f %.0f %.0f water %d%s%s%s\n",
                   caseName(static_cast<int>(c)),
                   t.frames,
                   t.phase,
                   p->v.origin[0],
                   p->v.origin[1],
                   p->v.origin[2],
                   p->v.velocity[0],
                   p->v.velocity[1],
                   p->v.velocity[2],
                   static_cast<int>(p->v.waterlevel),
                   ground ? " ground" : "",
                   climbing ? " climbing" : "",
                   p->v.button2 != 0.f ? " jump" : "");
    }
    // (a headset's body in the pool: 10 presses at the surface by the edge; it climbs out with its hands)
    if (since > (c == Case::Water && t.phase > 0 && !hull::isFlat(p) ? 120 : climbFrames))
    {
        Cbuf_AddText("-forward\n-jump\n");
        return true;
    }
    if (c == Case::Water)
    {
        if (t.phase == 0)
        {
            Cbuf_AddText("+forward\n+jump\n");
            t.phase      = 1;
            t.phaseFrame = t.frames;
            return false;
        }
        if (ground && p->v.origin[2] > 0.f)
        {
            t.out = true;
            Cbuf_AddText("-forward\n-jump\n");
            return true;
        }
        if (since % 12 == 6)
        {
            Cbuf_AddText("-jump\n");
        }
        else if (since % 12 == 0)
        {
            Cbuf_AddText("+jump\n");
            t.airPress = t.airPress || (!ground && p->v.waterlevel < 2.f);
        }
        return false;
    }
    switch (t.phase)
    {
        case 0: // on the floor: at the block, the jump key held
            if (ground && t.frames > settleFrames)
            {
                Cbuf_AddText("+forward\n+jump\n");
                t.phase      = 1;
                t.phaseFrame = t.frames;
            }
            break;
        case 1: // off the floor; let go
            t.jumped = t.jumped || !ground;
            if (t.jumped && since >= 10)
            {
                Cbuf_AddText("-jump\n");
                t.phase      = 2;
                t.phaseFrame = t.frames;
            }
            break;
        case 2: // pressed again by the block (mantling, or in the air at its face)
            if (since >= 3)
            {
                t.airPress = !ground;
                Cbuf_AddText("+jump\n");
                t.phase      = 3;
                t.phaseFrame = t.frames;
            }
            break;
        case 3:
            if (since >= 4)
            {
                Cbuf_AddText("-jump\n");
                t.phase      = 4;
                t.phaseFrame = t.frames;
            }
            break;
        default: // standing again (on the block, or back on the floor)
            if (ground && !climbing && since > 4)
            {
                t.out = p->v.origin[2] > mantleTop;
                Cbuf_AddText("-forward\n");
                return true;
            }
            break;
    }
    return false;
}

// (MantleAfter; mantlewj) One frame of the wall jump toward the block: jump pressed and held (the flat mantle's jump
// key), +forward once he kicked off, until he stands again (on the block, or back on the floor). True: the case ended.
[[nodiscard]] bool afterFly(edict_t* p)
{
    WalljumpTest& t        = test;
    const bool    ground   = (static_cast<int>(p->v.flags) & FL_ONGROUND) != 0;
    const int     since    = t.frames - t.phaseFrame;
    const bool    climbing = climb::climbing(p);
    t.wasClimbing          = t.wasClimbing || climbing;
    t.kicked               = t.kicked || report.kicks != t.kicksWas;
    if (vr_walljump_debug.value != 0.f)
    {
        Con_Printf("walljump_test: mantle after: frame %d phase %d at %.1f %.1f %.1f vel %.0f %.0f %.0f%s%s\n",
                   t.frames,
                   t.phase,
                   p->v.origin[0],
                   p->v.origin[1],
                   p->v.origin[2],
                   p->v.velocity[0],
                   p->v.velocity[1],
                   p->v.velocity[2],
                   ground ? " ground" : "",
                   climbing ? " climbing" : "");
    }
    if (since > climbFrames || (t.phase == 1 && since > 36)) // (no kick in half a second: the case is over)
    {
        Cbuf_AddText("-forward\n-jump\n");
        return true;
    }
    switch (t.phase)
    {
        case 0: // in the air by the platform: jump pressed (and held)
            if (t.frames >= 2)
            {
                Cbuf_AddText("+jump\n");
                t.phase      = 1;
                t.phaseFrame = t.frames;
            }
            break;
        case 1: // kicked off: on toward the block
            if (t.kicked)
            {
                Cbuf_AddText("+forward\n");
                t.phase      = 2;
                t.phaseFrame = t.frames;
            }
            break;
        default: // standing again
            if (ground && !climbing && since > 4)
            {
                t.out = p->v.origin[2] > mantleTop;
                Cbuf_AddText("-forward\n-jump\n");
                return true;
            }
            break;
    }
    return false;
}

// (Upright; walljump3) The drawn kicking foot at the kick's height out (the leg's own solve, walljump::leg, from his
// waist where he kicked off): on the wall's face, vr_walljump_leg_gap off it (a little more for the kick's ease), never
// behind it.
void footCheck()
{
    const Kick&     k     = report.last;
    const glm::vec3 hip   = k.at;
    constexpr float thigh = 18.f, shin = 18.f; // (a body's legs, about)
    glm::vec3       target{0.f};
    int             side = -1;
    for (int s = 0; s < 2 && side < 0; s++)
    {
        target            = hip - glm::vec3{0.f, 0.f, thigh + shin};
        glm::vec3 kneeDir = -k.normal;
        float     stretch = 1.f;
        if (leg(s, hip, thigh, shin, target, kneeDir, stretch))
        {
            side = s;
        }
    }
    if (!check(side >= 0, va("upright: the kicking leg drawn (%.2f of the kick)", legShare())))
    {
        return;
    }
    const trace_t tr = worldtrace::world(hip, hip - k.normal * 64.f);
    if (!check(tr.fraction < 1.f, "upright: the wall behind the foot"))
    {
        return;
    }
    const float off = glm::dot(target - worldtrace::endPos(tr), worldtrace::normal(tr));
    const float gap = za::clamp(vr_walljump_leg_gap.value, 0.f, 16.f);
    check(off >= -0.01f && off <= gap + 2.f,
          va("upright: the foot planted on the wall (%.2f off it; %.1f allowed, never behind)", off, gap + 2.f));
}

// (walljumpdust) The last case's puff of dust (when it ended with a wall jump): exactly one made, on the wall's face
// (under 2 units off it) and at the drawn kicking foot's sole (within 6 units of it).
constexpr int dustWait = 72; // frames the last case's puff may take to come (it is made within the kick's 0.4 s)
void          dustJudge()
{
    WalljumpTest& t    = test;
    const int     made = report.dusts - t.dustsWas;
    t.dustsWas         = report.dusts;
    if (!t.dustDue)
    {
        return;
    }
    t.dustDue        = false;
    const char* name = caseName(t.dustCase);
    if (vr_walljump_dust_count.value < 1.f)
    {
        Con_Printf("walljump_test: %s: vr_walljump_dust_count 0: no puff to check\n", name);
        return;
    }
    if (!check(made == 1, va("%s: a puff of dust where the foot hit the wall (%d made)", name, made)))
    {
        return;
    }
    check(report.dustWall >= 0.f && report.dustWall < 2.f,
          va("%s: the puff on the wall's face (%.2f u off it)", name, report.dustWall));
    // (just after leaving: he is past even the stretched leg's reach of the wall, the foot kicks at the air: the puff
    // is the sole's nearest point on the wall, within 6 units of it along the wall)
    const glm::vec3 apart    = report.dustAt - report.dustFoot;
    const float     off      = za::fabs(glm::dot(apart, report.dustN));
    const float     along    = glm::length(apart - report.dustN * glm::dot(apart, report.dustN));
    const bool      outReach = static_cast<Case>(t.dustCase) == Case::After;
    const float     fromFoot = glm::length(apart);
    check(report.dustFromFoot && (outReach ? along < 6.f : fromFoot < 6.f),
          va("%s: the puff at the drawn foot's sole (%s, %.1f u from it: %.1f along the wall, %.1f off it%s)",
             name,
             report.dustFromFoot ? "its foot drawn" : "no foot drawn",
             report.dustFromFoot ? fromFoot : -1.f,
             along,
             off,
             outReach ? "; out of the leg's reach: along it only" : ""));
}

// One case over: judged (its puff of dust once made: dustJudge), on to the next; after the last, Stage::Drain.
void caseOver(edict_t* p, Case c)
{
    WalljumpTest& t = test;
    judge(p, c, t.kicked);
    t.dustDue  = t.kicked;
    t.dustCase = t.caseNum;
    t.caseNum++;
    t.stage  = t.caseNum >= static_cast<int>(Case::Count) ? Stage::Drain : Stage::Settle;
    t.frames = 0;
}

// One frame of the test; true: done.
[[nodiscard]] bool stepTest(edict_t* p)
{
    WalljumpTest& t = test;
    t.frames++;
    const Case c = static_cast<Case>(t.caseNum);
    switch (t.stage)
    {
        case Stage::Find:
            if (!(static_cast<int>(p->v.flags) & FL_ONGROUND) || t.frames < 3)
            {
                break;
            }
            if (!findWall(p))
            {
                check(false, "a wall with room to run at it near the start");
                return true;
            }
            Con_Printf("walljump_test: the wall at %.1f %.1f %.1f facing %.3f %.3f (from %.1f %.1f %.1f)\n",
                       t.contact.x,
                       t.contact.y,
                       t.contact.z,
                       t.n.x,
                       t.n.y,
                       t.spawn.x,
                       t.spawn.y,
                       t.spawn.z);
            t.stage  = Stage::Settle;
            t.frames = 0;
            break;
        case Stage::Settle:
            if (t.frames == 1)
            {
                Cbuf_AddText(va("-jump\n-forward\nvr_walljump %d\nvr_stamina_set %d\n",
                                c == Case::Off ? 0 : 1,
                                c == Case::Tired ? 0 : 1));
                if (c == Case::MantleAfter)
                {
                    // (a headset's body is still in the pool from the last case, each frame there a wall jump's grace:
                    // on the floor by the block first, out of it, until that grace is over)
                    walljumpPlace(p, Case::Mantle);
                }
            }
            if (!(static_cast<int>(p->v.flags) & FL_ONGROUND) || cl.time - seatKick().at < 1.0)
            {
                t.frames = 2; // (still landing: wait on)
            }
            else if (t.frames >= settleFrames + (c == Case::MantleAfter ? static_cast<int>(tuning().grace * 72.f) + 2 : 0))
            {
                if (c == Case::Tired && !progs::staminaOn())
                {
                    Con_Printf("walljump_test: the stamina pool is off: no out-of-stamina case\n");
                    t.caseNum++;
                    t.frames = 0;
                    return t.caseNum >= static_cast<int>(Case::Count);
                }
                dustJudge(); // (walljumpdust: the last case's puff, made by now: a second at least since its kick)
                t.kicksWas       = report.kicks;
                t.clientKicksWas = report.clientKicks;
                walljumpPlace(p, c);
                const bool pushed = c == Case::After || c == Case::Late;
                t.pushFrame       = pushed ? 4 : -1;
                // (a run: pressed 0.11 s before he meets the wall; pushed off it: 0.12 s or 0.5 s after the push)
                const float meet = (startAway - tuning().reach) / runSpeed;
                t.pressFrame = pushed ? t.pushFrame + (c == Case::After ? 9 : 36) : static_cast<int>((meet - 0.11f) * 72.f);
                t.kicked      = false;
                t.phase       = 0;
                t.phaseFrame  = 0;
                t.jumped      = false;
                t.airPress    = false;
                t.out         = false;
                t.wasClimbing = false;
                if (c == Case::Player || c == Case::Mantle || c == Case::Water || c == Case::MantleAfter)
                {
                    t.pressFrame = t.pushFrame = -1000; // (his own keys: playerFly's, climbOutFly's)
                }
                if (c == Case::Upright)
                {
                    t.pressFrame = 6; // (+forward into the wall from the first frame: upright, at it)
                }
                t.stage  = Stage::Fly;
                t.frames = 0;
            }
            break;
        case Stage::Fly:
            if (c == Case::Player)
            {
                if (playerFly(p))
                {
                    caseOver(p, c);
                }
                break;
            }
            if (c == Case::Mantle || c == Case::Water || c == Case::MantleAfter)
            {
                if (c == Case::MantleAfter ? afterFly(p) : climbOutFly(p, c))
                {
                    caseOver(p, c);
                }
                break;
            }
            if (c == Case::Upright && t.frames == 1)
            {
                Cbuf_AddText("+forward\n");
            }
            if (t.frames == t.pushFrame)
            {
                // Pushed off the wall (away from it, along it), still rising.
                const glm::vec3 v = t.n * 150.f + t.t * 200.f + glm::vec3{0.f, 0.f, p->v.velocity[2]};
                p->v.velocity[0]  = v.x;
                p->v.velocity[1]  = v.y;
                p->v.velocity[2]  = v.z;
            }
            if (t.frames == t.pressFrame)
            {
                Cbuf_AddText("+jump\n");
            }
            if (t.frames == t.pressFrame + 4)
            {
                Cbuf_AddText("-jump\n");
            }
            if (report.kicks != t.kicksWas && !t.kicked)
            {
                t.kicked = true;
                t.frames = za::max(t.frames, t.pressFrame + 4); // (the -jump sent)
            }
            // (Upright: on, to the kick's foot out at the wall: footCheck)
            if ((t.kicked && report.clientKicks != t.clientKicksWas && t.frames > t.pressFrame + 6 &&
                 (c != Case::Upright || legShare() >= 0.98f ||
                  cl.time - seatKick().at > static_cast<double>(vr_walljump_leg_time.value))) ||
                (!t.kicked && t.frames > t.pressFrame + 6 && (static_cast<int>(p->v.flags) & FL_ONGROUND)))
            {
                if (c == Case::Upright && t.kicked)
                {
                    footCheck();
                }
                caseOver(p, c);
            }
            break;
        case Stage::Drain: // (walljumpdust) the last case's puff of dust: made, or never coming
            if (!t.dustDue || report.dusts != t.dustsWas || t.frames > dustWait)
            {
                dustJudge();
                return true;
            }
            break;
        case Stage::Done:
            return true;
    }
    if (t.frames > giveUp)
    {
        check(false, va("%s: timed out", caseName(t.caseNum)));
        return true;
    }
    return false;
}

QVR_DEBUG_CMD void walljumpTest_f()
{
    test         = WalljumpTest{};
    test.on      = true;
    test.wallWas = vr_walljump.value;
    Con_Printf("walljump_test: started\n");
}

} // namespace

Tuning tuning()
{
    Tuning t;
    t.on          = vr_walljump.value != 0.f;
    t.window      = za::clamp(vr_walljump_window.value, 0.f, 1.f);
    t.reach       = za::clamp(vr_walljump_reach.value, 0.f, 64.f);
    t.cooldown    = za::clamp(vr_walljump_cooldown.value, 0.f, 5.f);
    t.most        = static_cast<int>(za::clamp(vr_walljump_max.value, 0.f, 20.f));
    t.sameWall    = za::clamp(vr_walljump_same_wall.value, 0.f, 180.f);
    t.restitution = za::clamp(vr_walljump_restitution.value, 0.f, 2.f);
    t.keep        = za::clamp(vr_walljump_keep.value, 0.f, 2.f);
    t.minSpeed    = za::clamp(vr_walljump_min_speed.value, 0.f, 1000.f);
    t.maxSpeed    = za::clamp(vr_walljump_max_speed.value, 0.f, 2000.f);
    t.bank        = za::clamp(vr_walljump_bank.value, 0.f, 4.f);
    t.wish        = za::clamp(vr_walljump_wish.value, 0.f, 4.f);
    t.look        = za::clamp(vr_walljump_look.value, 0.f, 4.f);
    t.minOut      = za::clamp(vr_walljump_min_out.value, 0.f, 1.f);
    t.outSpeed    = za::clamp(vr_walljump_out_speed.value, 0.f, 1000.f);
    t.ledge       = za::clamp(vr_walljump_ledge.value, 0.f, 128.f);
    t.propLedge   = za::clamp(vr_walljump_prop_ledge.value, 0.f, 128.f);
    t.grace       = za::clamp(vr_walljump_grace.value, 0.f, 5.f);
    t.up          = za::clamp(vr_walljump_up.value, 0.f, 1000.f);
    t.stamina     = za::clamp(vr_walljump_stamina.value, 0.f, 200.f);
    return t;
}

void bankShot(const Tuning& t, const float* inVel, const float* n, const float* wish, const float* look, float* out)
{
    const glm::vec2 v{inVel[0], inVel[1]}, nn{n[0], n[1]};
    // The bounce: the part into the wall turned out times the restitution, the part along it kept.
    const float     into    = za::min(glm::dot(v, nn), 0.f);
    const glm::vec2 bounced = v - (1.f + t.restitution) * into * nn;
    const float     len     = glm::length(bounced);
    glm::vec2       d       = (len > 1.f ? bounced / len : nn) * t.bank + glm::vec2{wish[0], wish[1]} * t.wish +
                              glm::vec2{look[0], look[1]} * t.look;
    const float     dl      = glm::length(d);
    d                       = dl > 1e-4f ? d / dl : nn;
    // At least minOut of it off the wall.
    const float least = za::clamp(t.minOut, 0.f, 1.f);
    const float off   = glm::dot(d, nn);
    if (off < least)
    {
        const glm::vec2 along = d - off * nn;
        const float     al    = glm::length(along);
        d                     = al > 1e-4f ? nn * least + along / al * za::sqrt(1.f - least * least) : nn;
    }
    const float speed = za::clamp(glm::length(v) * t.keep, t.minSpeed, za::max(t.minSpeed, t.maxSpeed));
    glm::vec2   o     = d * speed;
    // (walljump3) At least outSpeed straight off the wall (a jump straight up into it, or a slow drift along it, still
    // pushes him off: never a second jump straight up), the part along it cut back to keep within the most.
    const float outSpeed = za::max(0.f, t.outSpeed);
    const float offNow   = glm::dot(o, nn);
    if (offNow < outSpeed)
    {
        const glm::vec2 along = o - offNow * nn;
        const float     most  = za::max(za::max(t.minSpeed, t.maxSpeed), outSpeed);
        const float     al    = glm::length(along);
        const float     room  = za::sqrt(za::max(0.f, most * most - outSpeed * outSpeed));
        o                     = nn * outSpeed + (al > room && al > 1e-4f ? along * (room / al) : along);
    }
    out[0] = o.x;
    out[1] = o.y;
}

void hold(State& w, bool jump, const Tuning& t)
{
    w.jumpWas  = jump;
    w.used     = 0;
    w.pressAgo = w.wallAgo = never;
    w.cooldown             = za::max(w.cooldown, za::max(0.f, t.grace));
}

void keepOff(const State& w, float* wishvel)
{
    if (w.used <= 0 || w.cooldown <= 0.f) // (hold() gives the count back: its grace is no wall jump's)
    {
        return;
    }
    const float into = wishvel[0] * w.lastNormal[0] + wishvel[1] * w.lastNormal[1];
    if (into < 0.f)
    {
        wishvel[0] -= into * w.lastNormal[0];
        wishvel[1] -= into * w.lastNormal[1];
    }
}

bool kicksOff(edict_t* e)
{
    if (!e || e->free || vr_walljump_entities.value == 0.f)
    {
        return false;
    }
    const int solid = static_cast<int>(e->v.solid);
    if (solid != SOLID_BBOX && solid != SOLID_SLIDEBOX)
    {
        return false;
    }
    const int num = NUM_FOR_EDICT(e);
    if ((num >= 1 && num <= svs.maxclients) || (static_cast<int>(e->v.flags) & FL_MONSTER))
    {
        return e->v.health > 0.f; // (a live player or monster: a body)
    }
    if (!ZA_STRCMP(PR_GetString(e->v.classname), "vr_pole_solid"))
    {
        return true; // (a solid pole's boxes)
    }
    if (!box3d::isBox3DProp(num))
    {
        return false;
    }
    const float size = za::clamp(vr_walljump_prop_size.value, 0.f, 256.f);
    return box3d::propMass(e) >= za::clamp(vr_walljump_prop_mass.value, 0.f, 1000.f) && e->v.size[2] >= size &&
           za::min(e->v.size[0], e->v.size[1]) >= size;
}

trace_t wallTrace(edict_t* player, const float* start, const float* end, WallMet& met)
{
    met                 = WallMet{};
    float* const  s     = const_cast<float*>(start);
    float* const  e     = const_cast<float*>(end);
    const trace_t world = SV_Move(s, player->v.mins, player->v.maxs, e, MOVE_NOMONSTERS, player);
    if (vr_walljump_entities.value == 0.f)
    {
        return world;
    }
    const trace_t all = SV_Move(s, player->v.mins, player->v.maxs, e, MOVE_NORMAL, player);
    if (all.startsolid || all.allsolid || all.fraction >= world.fraction || !all.ent ||
        static_cast<int>(all.ent->v.solid) == SOLID_BSP || !kicksOff(all.ent))
    {
        return world;
    }
    const int num = NUM_FOR_EDICT(all.ent);
    met.entity    = true;
    met.body      = (num >= 1 && num <= svs.maxclients) || (static_cast<int>(all.ent->v.flags) & FL_MONSTER);
    met.top       = all.ent->v.absmax[2];
    return all;
}

namespace
{
// (walljumpdust) The server's guess at the drawn kicking foot on the wall (it knows no body; leg() is the drawn one's):
// a body's hip a leg's length over his box's feet, off his middle to the side nearer the wall, the foot
// vr_walljump_leg_height of the leg under it; a line from there into the wall finds its face (the kicked entity's when
// it was one). No face there (a wall that ends above his feet): the knock's point at the foot's height.
constexpr float bodyLeg = 36.f; // units: a body's leg, thigh and shin (footCheck's)
constexpr float hipSide = 4.f;  // units: a hip off the body's middle

[[nodiscard]] glm::vec3 footOnWall(edict_t* ent, const glm::vec3& n, bool offEnt, const glm::vec3& at, edict_t** met = nullptr)
{
    if (met)
    {
        *met = nullptr;
    }
    const float     yaw = glm::radians(ent->v.angles[YAW]);
    const glm::vec3 left{-za::sin(yaw), za::cos(yaw), 0.f};
    const glm::vec3 side  = glm::dot(-n, left) >= 0.f ? left : -left; // (parseKick's leg: the one nearer the wall)
    const float     hipZ  = ent->v.origin[2] + ent->v.mins[2] + bodyLeg;
    const float     footZ = hipZ - za::clamp(vr_walljump_leg_height.value, 0.f, 1.f) * bodyLeg;
    const glm::vec3 from  = glm::vec3{ent->v.origin[0], ent->v.origin[1], footZ} + side * hipSide;
    const glm::vec3 to    = from - n * 64.f;
    vec3_t          s{from.x, from.y, from.z}, e{to.x, to.y, to.z};
    const trace_t   tr = SV_Move(s, vec3_origin, vec3_origin, e, offEnt ? MOVE_NORMAL : MOVE_NOMONSTERS, ent);
    if (!tr.startsolid && !tr.allsolid && tr.fraction < 1.f)
    {
        if (met)
        {
            *met = tr.ent;
        }
        return glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    }
    return glm::vec3{at.x, at.y, footZ};
}

constexpr float kickerMass    = 80.f;  // kg: his weight against a prop's (vr_ragdoll_mass's body)
constexpr float propKickLeast = 150.f; // units/s: a kick's speed into a prop at least (a press against it)
constexpr float propKickShare = 1.75f; // of his speed into it: the foot's point on the prop (vr_walljump_prop_push 1)

// (wallreact) What a wall jump kicked off, when the line at his waist met no entity it kicks off: his box along the
// kick (the wall test's own: a dog, a crate's top or a fiend's head met by his box's lower part only, under the waist
// line). The contact on its face at his waist's height, or the nearest height it has; null when none.
[[nodiscard]] edict_t* kickedByBox(edict_t* ent, const glm::vec3& n, glm::vec3& at)
{
    const float   reach = za::clamp(vr_walljump_reach.value, 0.f, 64.f) + 32.f; // (the window's drift off it)
    vec3_t        start{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    vec3_t        end{start[0] - n.x * reach, start[1] - n.y * reach, start[2]};
    const trace_t tr = SV_Move(start, ent->v.mins, ent->v.maxs, end, MOVE_NORMAL, ent);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f || !tr.ent || NUM_FOR_EDICT(tr.ent) == 0 ||
        static_cast<int>(tr.ent->v.solid) == SOLID_BSP || !kicksOff(tr.ent))
    {
        return nullptr;
    }
    const float z = za::clamp(start[2], tr.ent->v.absmin[2] + 1.f, tr.ent->v.absmax[2] - 1.f);
    at            = glm::vec3{tr.endpos[0], tr.endpos[1], z} - n * ent->v.maxs[0];
    return tr.ent;
}
} // namespace

float serverKicked(edict_t* ent, const Kick& k)
{
    // The stamina (the melee's pool, QuakeC's).
    const bool pool      = progs::staminaOn() && k.cost > 0.f;
    report.staminaBefore = pool ? progs::staminaLeft(ent) : -1.f;
    report.paid          = pool ? progs::staminaEffort(ent, k.cost, "a wall jump") : 1.f;
    report.staminaAfter  = pool ? progs::staminaLeft(ent) : -1.f;
    // The jump's grunt again.
    const float grunt = za::clamp(vr_walljump_grunt.value, 0.f, 1.f);
    if (grunt > 0.f)
    {
        SV_StartSound(ent, chanBody, "player/plyrjmp8.wav", static_cast<int>(grunt * 255.f), 1.f);
        report.grunts++;
    }
    // The foot's knock: on the wall's face in front of his waist.
    vec3_t start{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    vec3_t end{start[0] - k.normal.x * 48.f, start[1] - k.normal.y * 48.f, start[2]};
    // (sysprefs2, A Loco 11) Off a big solid entity (kicksOff): a body's flesh, a prop's own material (the stomp's).
    const bool    react = vr_walljump_enemy_react.value != 0.f;
    const trace_t any   = SV_Move(start, vec3_origin, vec3_origin, end, MOVE_NORMAL, ent);
    edict_t* kicked = any.fraction < 1.f && any.ent && static_cast<int>(any.ent->v.solid) != SOLID_BSP && kicksOff(any.ent)
                          ? any.ent
                          : nullptr;
    glm::vec3 boxAt{0.f};
    report.byBox         = false;
    const float propPush = za::clamp(vr_walljump_prop_push.value, 0.f, 4.f);
    if (!kicked && (react || propPush > 0.f))
    {
        // (wallreact: his "some wall jumps of enemies absolutely do nothing": the waist line passed over a dog's or a
        // grunt's head when he kicked high, so no shove, no body thud.) A low prop (a crate's top under the waist line)
        // is found so too with vr_walljump_enemy_react 0, for vr_walljump_prop_push (rvrag L2); a monster only with it.
        edict_t* const box = kickedByBox(ent, k.normal, boxAt);
        if (box && (react || box3d::isBox3DProp(NUM_FOR_EDICT(box))))
        {
            kicked       = box;
            report.byBox = true;
        }
    }
    const bool      offEnt  = kicked != nullptr;
    const trace_t   tr      = offEnt ? any : SV_Move(start, vec3_origin, vec3_origin, end, MOVE_NOMONSTERS, ent);
    const glm::vec3 at      = report.byBox        ? boxAt
                              : tr.fraction < 1.f ? glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]}
                                                  : glm::vec3{start[0], start[1], start[2]} - k.normal * 16.f;
    edict_t*        wallEnt = tr.fraction < 1.f && tr.ent && NUM_FOR_EDICT(tr.ent) != 0 ? tr.ent : nullptr;
    const float     volume  = za::clamp(vr_walljump_volume.value, 0.f, 1.f);
    report.knocks           = 0;
    report.offEntity        = offEnt ? NUM_FOR_EDICT(kicked) : 0;
    report.material         = offEnt ? physsound::wallKickOff(ent, at, kicked, volume, report.knocks)
                                     : physsound::wallKick(ent, at, k.normal, wallEnt, volume, report.knocks);
    // (impacts) Off a live monster: a one-handed shove on it (the game's, VR_Bash_Hit: a stagger, rarely a fall).
    // (wallreact) Always a reaction with vr_walljump_enemy_react: gameShove's fallbacks.
    report.shoved          = 0;
    report.reaction        = 0;
    const float enemyShove = za::clamp(vr_walljump_enemy_shove.value, 0.f, 4.f);
    if (offEnt && enemyShove > 0.f && (static_cast<int>(kicked->v.flags) & FL_MONSTER) && kicked->v.health > 0.f)
    {
        report.reaction = gameShove(EDICT_TO_PROG(ent), EDICT_TO_PROG(kicked), at, -k.normal, enemyShove, react);
        report.shoved   = NUM_FOR_EDICT(kicked);
    }
    // (walljumpdust) A small puff of dust where his foot meets the wall, for everyone (QVR_SVC_PARTICLE2's WallDust,
    // unreliable like any puff; a client drawing his kicking foot moves it to that foot's sole: dustMessage).
    edict_t*        footEnt = nullptr;
    const glm::vec3 dust    = footOnWall(ent, k.normal, offEnt, at, &footEnt);
    // (wallreact, his words: "Wall jumping of props like crates should also impart some force on the crates ... a few
    // wall jumps should result in them toppling"): the prop his foot meets (else the one kicked) pushed at the foot's
    // point along the kick: its point given propKickShare of his speed into it (propKickLeast at least), times
    // vr_walljump_prop_push, against his weight (box3d::push: a heavy prop takes little; never into what holds it).
    report.propPushed = 0;
    edict_t* prop     = footEnt && NUM_FOR_EDICT(footEnt) > 0 && box3d::isBox3DProp(NUM_FOR_EDICT(footEnt)) ? footEnt
                        : offEnt && box3d::isBox3DProp(NUM_FOR_EDICT(kicked))
                            ? kicked
                            : nullptr;
    if (prop && propPush > 0.f)
    {
        const glm::vec3 point = prop == footEnt ? dust : at;
        const float     into  = za::max(propKickLeast, -glm::dot(k.inVel, k.normal));
        if (box3d::push(prop, point, -k.normal * (into * propKickShare * propPush), kickerMass))
        {
            report.propPushed = NUM_FOR_EDICT(prop);
            report.propAt     = point;
        }
    }
    const int dustCount = static_cast<int>(za::clamp(vr_walljump_dust_count.value, 0.f, 63.f));
    if (dustCount > 0)
    {
        const float org[3] = {dust.x, dust.y, dust.z};
        const float dir[3] = {k.normal.x, k.normal.y, 0.f};
        progs::sendParticle2(org,
                             dir,
                             static_cast<int>(particles::Preset::WallDust),
                             dustCount | (NUM_FOR_EDICT(ent) << dustEntShift));
        report.dustSent = dust;
    }
    // His client's drawn foot.
    const int slot = progs::clientSlot(ent);
    if (slot >= 0 && slot < svs.maxclients && svs.clients[slot].active && svs.clients[slot].netconnection)
    {
        sizebuf_t* msg = &svs.clients[slot].message;
        MSG_WriteByte(msg, protocol::svc_quakevr);
        MSG_WriteByte(msg, protocol::QVR_SVC_WALLKICK);
        MSG_WriteChar(msg, static_cast<int>(za::clamp(k.normal.x, -1.f, 1.f) * 127.f));
        MSG_WriteChar(msg, static_cast<int>(za::clamp(k.normal.y, -1.f, 1.f) * 127.f));
    }
    climb::wallJumped(ent); // (mantlewj: a ledge reached off it mantles, the flat mantle's jump)
    report.kicks++;
    report.last = k;
    if (vr_walljump_debug.value != 0.f)
    {
        Con_Printf(
            "walljump: %.2f %d off a wall facing %.2f %.2f: in %.0f %.0f, out %.0f %.0f %.0f; stamina %.1f -> %.1f "
            "(paid %.2f), knock on %s (%d sounds)\n",
            qcvm->time,
            NUM_FOR_EDICT(ent),
            k.normal.x,
            k.normal.y,
            k.inVel.x,
            k.inVel.y,
            k.out.x,
            k.out.y,
            k.out.z,
            report.staminaBefore,
            report.staminaAfter,
            report.paid,
            report.material[0] ? report.material : "nothing",
            report.knocks);
        if (report.offEntity > 0)
        {
            Con_Printf(
                "walljump: off entity %d%s: shoved %d (reaction %d: 1 pain, 2 knockdown, 4 pain again, 8 stagger, "
                "16 shove back), prop pushed %d\n",
                report.offEntity,
                report.byBox ? " (by his box)" : "",
                report.shoved,
                report.reaction,
                report.propPushed);
        }
    }
    return report.paid;
}

void parseKick()
{
    const float     x = static_cast<float>(MSG_ReadChar()) / 127.f;
    const float     y = static_cast<float>(MSG_ReadChar()) / 127.f;
    const glm::vec3 n{x, y, 0.f};
    if (glm::length(n) < 0.1f)
    {
        return;
    }
    LegKick& legKick = seatKick();
    legKick.at       = cl.time;
    legKick.normal   = glm::normalize(n);
    // The leg nearer the wall: the body's left is the view's yaw's left.
    const float     yaw = glm::radians(cl.viewangles[YAW]);
    const glm::vec3 left{-za::sin(yaw), za::cos(yaw), 0.f};
    legKick.side = glm::dot(-legKick.normal, left) >= 0.f ? 0 : 1;
    report.clientKicks++;
}

bool leg(int side, const glm::vec3& hip, float thigh, float shin, glm::vec3& target, glm::vec3& kneeDir, float& stretch)
{
    const LegKick& legKick = lk();
    if (side != legKick.side)
    {
        return false;
    }
    const float w = legShare();
    if (w <= 1e-3f)
    {
        return false;
    }
    // The foot out at the wall: below the hip by vr_walljump_leg_height of the leg, out to it as far as the leg reaches.
    const float len   = thigh + shin;
    const float down  = za::clamp(vr_walljump_leg_height.value, 0.f, 1.f) * len;
    const float reach = za::clamp(vr_walljump_leg_reach.value, 0.5f, 1.5f) * len;
    const float out   = za::sqrt(za::max(0.f, reach * reach - down * down));
    glm::vec3   foot  = hip - legKick.normal * out - glm::vec3{0.f, 0.f, down};
    // (walljump3, his words 2026-12-02: "The animated leg often penetrates the wall") A line from the hip out past the
    // foot finds the wall's face: the foot plants on it, vr_walljump_leg_gap off it, never through it (a wall short of
    // the foot, or just past it, alike).
    // (walljumpdust) A wall past the reach (a kick pressed just after leaving it, or he is already flying off it) is
    // still met: the line goes on to vr_walljump_leg_stretch of the way, the leg lengthening to plant the foot there.
    const float     gap      = za::clamp(vr_walljump_leg_gap.value, 0.f, 16.f);
    const float     most     = za::clamp(vr_walljump_leg_stretch.value, 1.f, 2.f);
    const glm::vec3 way      = foot - hip;
    const float     wayLen   = glm::length(way);
    float           lengthen = 1.f;
    if (wayLen > 1e-3f)
    {
        const trace_t tr = worldtrace::world(hip, hip + way * ((wayLen * most + gap + 2.f) / wayLen));
        if (!tr.startsolid && !tr.allsolid && tr.fraction < 1.f)
        {
            foot     = worldtrace::endPos(tr) + worldtrace::normal(tr) * gap;
            lengthen = za::clamp(glm::length(foot - hip) / za::max(len, 1e-3f), 1.f, most);
        }
    }
    target                = target + (foot - target) * w;
    const glm::vec3 knee  = glm::normalize(-legKick.normal * 0.6f + glm::vec3{0.f, 0.f, 0.8f});
    const glm::vec3 mixed = kneeDir + (knee - kneeDir) * w;
    kneeDir               = glm::length(mixed) > 1e-4f ? glm::normalize(mixed) : knee;
    stretch               = za::max(stretch, 1.f + (lengthen - 1.f) * w);
    return true;
}

float footToes(int side, glm::vec3& toes)
{
    if (side != lk().side)
    {
        return 0.f;
    }
    toes = glm::vec3{0.f, 0.f, 1.f}; // (the sole flat on the wall, the toes up)
    return legShare();
}

namespace
{
// (walljumpdust) The kick's moment the drawn foot is out at the wall (leg(): its share at its peak), in s after the kick.
[[nodiscard]] float footMeetsWall()
{
    return za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f) * za::clamp(vr_walljump_leg_out.value, 0.05f, 0.95f);
}

// The puff made: at the drawn foot's sole on the wall's face (a short line from the foot into the wall; else the foot
// put on the server's plane), or at the server's point.
void makeDust(Dust& d)
{
    glm::vec3 org = d.org;
    if (d.planted)
    {
        const float   gap = za::clamp(vr_walljump_leg_gap.value, 0.f, 16.f);
        const trace_t tr  = worldtrace::world(d.foot + d.n * 4.f, d.foot - d.n * (gap + 12.f));
        const bool    hit = !tr.startsolid && !tr.allsolid && tr.fraction < 1.f &&
                            za::fabs(glm::dot(worldtrace::endPos(tr) - d.org, d.n)) < 8.f;
        org               = hit ? worldtrace::endPos(tr) : d.foot - d.n * glm::dot(d.foot - d.org, d.n);
    }
    const trace_t face = worldtrace::world(org + d.n * 4.f, org - d.n * 8.f);
    report.dustWall = !face.startsolid && face.fraction < 1.f ? za::fabs(glm::dot(org - worldtrace::endPos(face), d.n)) : -1.f;
    report.dustAt       = org;
    report.dustFoot     = d.foot;
    report.dustFromFoot = d.planted;
    report.dustN        = d.n;
    report.dusts++;
    if (!particles::spawn(org, d.n, particles::Preset::WallDust, d.motes))
    {
        vec3_t o{org.x, org.y, org.z}, dir{d.n.x, d.n.y, d.n.z};
        R_RunParticleEffect(o, dir, 16 + (report.dusts & 3), d.motes); // (Quake's dots: the palette's browns)
    }
    if (vr_walljump_debug.value != 0.f)
    {
        Con_Printf("walljump: dust (%d motes) at %.1f %.1f %.1f, %.2f off the wall; %s %.1f %.1f %.1f, %.1f u from it\n",
                   d.motes,
                   org.x,
                   org.y,
                   org.z,
                   report.dustWall,
                   d.planted ? "the drawn foot planted at" : "no drawn foot: the server's point, the foot's guess",
                   d.planted ? d.foot.x : d.org.x,
                   d.planted ? d.foot.y : d.org.y,
                   d.planted ? d.foot.z : d.org.z,
                   glm::length(org - (d.planted ? d.foot : d.org)));
    }
    d = Dust{};
}

// Once a frame (the client's): the puffs whose foot met the wall made; one drawn foot never planting by the kick's end,
// or none drawn by the moment it would meet the wall, made at the server's point.
void dustFrame()
{
    const float meet  = footMeetsWall();
    const float total = za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f);
    for (Dust& d : dusts)
    {
        if (d.ent < 0)
        {
            continue;
        }
        const float since = static_cast<float>(cl.time - d.at);
        if (since < 0.f) // (a new map's clock)
        {
            d = Dust{};
            continue;
        }
        if (d.planted || since > (d.drawn ? total : meet + 2.f / 72.f))
        {
            makeDust(d);
            dustShotAt = vr_walljump_debug.value >= 3.f ? cl.time + dustShotDelay : -1.0;
        }
    }
    if (dustShotAt >= 0.0 && cl.time >= dustShotAt) // (vr_walljump_debug 3: the puff's look, a screenshot)
    {
        dustShotAt = -1.0;
        Cbuf_AddText("screenshot\n");
    }
}
} // namespace

void dustMessage(const glm::vec3& org, const glm::vec3& dir, int packed)
{
    const int motes = packed & dustMotesMask;
    if (motes <= 0 || glm::length(dir) < 0.1f)
    {
        return;
    }
    // A slot: the kicker's own (a kick before not made yet: made now), else a free one, else the oldest.
    const int ent  = packed >> dustEntShift;
    Dust*     slot = nullptr;
    for (Dust& d : dusts)
    {
        if (d.ent == ent)
        {
            makeDust(d);
            slot = &d;
            break;
        }
    }
    for (Dust& d : dusts)
    {
        slot = slot ? slot : (d.ent < 0 ? &d : nullptr);
    }
    if (!slot)
    {
        slot = &dusts[0];
        for (Dust& d : dusts)
        {
            slot = d.at < slot->at ? &d : slot;
        }
        makeDust(*slot);
    }
    slot->ent   = ent;
    slot->at    = cl.time;
    slot->org   = org;
    slot->n     = glm::normalize(glm::vec3{dir.x, dir.y, dir.z});
    slot->motes = motes;
}

void footPosed(int side, const glm::vec3& foot)
{
    const LegKick& legKick = lk();
    if (side != legKick.side)
    {
        return;
    }
    const bodyaction::Actor* o   = bodyaction::posingOther();
    const int                ent = o ? o->player : cl.viewentity;
    for (Dust& d : dusts)
    {
        // (this puff's kick: begun at most a moment before the puff came, or after it)
        if (d.ent != ent || d.planted || legKick.at < d.at - 0.25)
        {
            continue;
        }
        d.drawn = true;
        if (static_cast<float>(cl.time - legKick.at) >= footMeetsWall() - 0.5f / 72.f)
        {
            d.planted = true;
            d.foot    = foot;
        }
    }
}

// ---- vr_walljump_ent_test (sysprefs2, A Loco 11) ---------------------------------------------------------------
//
// vrtesthall (god, notarget), the player on the floor. A vr_crate is put 96 units ahead of him and left to settle
// (settleFrames still, at most giveUp frames). Checks: kicksOff says yes to it at the defaults, no with
// vr_walljump_prop_mass 1000 and with vr_walljump_entities 0; yes to a live player (the body rule), no at health 0.
// Then flights at its near face (his box 4 units off it, its middle's height, 300 u/s into it and along it, jump
// pressed): 1) vr_walljump_ledge 0: a wall jump off the crate (the report's entity the crate, his way out off its
// face); 2) (impacts) the defaults: a wall jump off it too (its top over his feet: before, a crate lower than the wall
// over his head was a ledge, his "never works"); 3) vr_walljump_prop_ledge 128: none; 4) a live grunt made behind him,
// the same flight at it: a wall jump off it that shoves it (report.shoved), and 0.5 s on it moved 4 units or more or
// went into a knockdown's stagger (a one-handed shove's push and roll). Each
// flight ends on the kick counted or on the ground again. Ends "walljump_ent_test: N passed, M failed".
struct EntTest
{
    bool on{false};
    int  stage{0}; // 0 settle the player, 1 settle the crate, 2 fly, 3 wait for the end of the flight, 4 the
                   // grunt's reaction
    int            flight{0};
    int            frames{0};
    int            still{0};
    int            crate{0};
    int            grunt{0}; // (impacts) the last flight's live grunt
    glm::vec3      gruntAt{0.f};
    int            kicksWas{0};
    float          ledgeWas{16.f};
    float          propLedgeWas{8.f};
    float          propPushWas{1.f}; // (wallreact: its crate kept still, its kicks' push the prop test's)
    testkit::Tally tally;
};
constexpr int entFlights  = 4;  // ledge 0, the defaults, prop ledge 128 (the crate's); the grunt's
constexpr int reactFrames = 36; // (impacts) frames after the kick before the grunt's reaction is judged
EntTest       entTest;          // seat-shared: vr_walljump_ent_test's state (the host's player)

// A tuning constant set live (a development build's stand-in; the tests run on one).
void setTunable(const char* name, float v)
{
    if (cvar_t* c = settingByName(name))
    {
        Cvar_SetValueQuick(c, v);
    }
}

bool entCheck(bool ok, const char* what)
{
    entTest.tally.check(ok, "walljump_ent_test", what);
    if (ok)
    {
        Con_Printf("walljump_ent_test: PASS %s\n", what);
    }
    return ok;
}

void entFinish()
{
    setTunable("vr_walljump_ledge", entTest.ledgeWas);
    setTunable("vr_walljump_prop_ledge", entTest.propLedgeWas);
    setTunable("vr_walljump_prop_push", entTest.propPushWas);
    Cbuf_AddText("-jump\nvr_stamina_set 1\n");
    entTest.tally.verdict("walljump_ent_test");
    entTest.on = false;
}

// One frame; true: the test ended.
[[nodiscard]] bool entStep(edict_t* p)
{
    EntTest&   t      = entTest;
    const bool ground = (static_cast<int>(p->v.flags) & FL_ONGROUND) != 0;
    t.frames++;
    if (t.frames > giveUp)
    {
        entCheck(false, va("timed out (stage %d, flight %d)", t.stage, t.flight));
        return true;
    }
    edict_t* c = t.crate > 0 && t.crate < sv.qcvm.num_edicts ? EDICT_NUM(t.crate) : nullptr;
    switch (t.stage)
    {
        case 0:
            t.still = ground ? t.still + 1 : 0;
            if (t.still >= settleFrames)
            {
                const float     yaw = glm::radians(p->v.angles[1]);
                const glm::vec3 at  = geom::vec(p->v.origin) + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * 96.f;
                c = box3d::spawnClass("vr_crate", glm::vec3{at.x, at.y, p->v.origin[2] + p->v.mins[2] + 17.f}, glm::vec3{0.f});
                if (!entCheck(c != nullptr, "a vr_crate spawned ahead of him"))
                {
                    return true;
                }
                t.crate = NUM_FOR_EDICT(c);
                t.stage = 1;
                t.still = 0;
            }
            return false;
        case 1:
            if (!c || c->free)
            {
                entCheck(false, "the crate is gone");
                return true;
            }
            t.still = glm::length(geom::vec(c->v.velocity)) < 1.f ? t.still + 1 : 0;
            if (t.still < settleFrames)
            {
                return false;
            }
            Con_Printf("walljump_ent_test: the crate %d: %.1f kg, %.0f x %.0f x %.0f\n",
                       t.crate,
                       box3d::propMass(c),
                       c->v.size[0],
                       c->v.size[1],
                       c->v.size[2]);
            {
                entCheck(kicksOff(c), "kicksOff: the crate at the defaults (a heavy, big prop)");
                const float massWas = vr_walljump_prop_mass.value;
                setTunable("vr_walljump_prop_mass", 1000.f);
                entCheck(!kicksOff(c), "kicksOff: not the crate at vr_walljump_prop_mass 1000");
                setTunable("vr_walljump_prop_mass", massWas);
                setTunable("vr_walljump_entities", 0.f);
                entCheck(!kicksOff(c), "kicksOff: not the crate at vr_walljump_entities 0");
                setTunable("vr_walljump_entities", 1.f);
                entCheck(kicksOff(p), "kicksOff: a live player (a body)");
                const float healthWas = p->v.health;
                p->v.health           = 0.f;
                entCheck(!kicksOff(p), "kicksOff: not a dead one");
                p->v.health = healthWas;
            }
            t.stage = 2;
            return false;
        case 2:
        {
            if (!c || c->free)
            {
                entCheck(false, "the crate is gone");
                return true;
            }
            t.still = ground ? t.still + 1 : 0;
            if (t.still < settleFrames)
            {
                return false;
            }
            // (impacts) The last flight's at a live grunt behind him (made now, left to land), not the crate.
            if (t.flight == entFlights - 1)
            {
                edict_t* g = t.grunt > 0 && t.grunt < sv.qcvm.num_edicts ? EDICT_NUM(t.grunt) : nullptr;
                if (!g)
                {
                    const float     yaw = glm::radians(p->v.angles[1]);
                    const glm::vec3 at  = geom::vec(p->v.origin) - glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * 96.f;
                    g                   = box3d::spawnClass("monster_army",
                                                            glm::vec3{at.x, at.y, p->v.origin[2] + 1.f},
                                                            glm::vec3{0.f, yaw, 0.f});
                    if (!entCheck(g != nullptr, "a grunt spawned behind him"))
                    {
                        return true;
                    }
                    t.grunt = NUM_FOR_EDICT(g);
                    t.still = 0;
                    return false;
                }
                if (g->free || g->v.health <= 0.f)
                {
                    entCheck(false, "the grunt is gone");
                    return true;
                }
                if (!(static_cast<int>(g->v.flags) & FL_MONSTER) || !(static_cast<int>(g->v.flags) & FL_ONGROUND))
                {
                    return false; // (its walkmonster_start_go not run yet: no monster to kick off; giveUp's the limit)
                }
                c = g;
            }
            // His box 4 units off the crate's face toward him (the crate's x or y side, whichever faces him more).
            const glm::vec3 mid  = (geom::vec(c->v.absmin) + geom::vec(c->v.absmax)) * 0.5f;
            const glm::vec3 away = geom::vec(p->v.origin) - mid;
            const bool      onX  = za::fabs(away.x) >= za::fabs(away.y);
            glm::vec3       n{0.f};
            n[onX ? 0 : 1]       = (onX ? away.x : away.y) >= 0.f ? 1.f : -1.f;
            const float     half = c->v.size[onX ? 0 : 1] * 0.5f + p->v.maxs[0] + 4.f;
            const glm::vec3 o    = glm::vec3{mid.x, mid.y, mid.z} + n * half;
            const glm::vec3 along{-n.y, n.x, 0.f};
            setTunable("vr_walljump_ledge", t.flight == 0 ? 0.f : t.ledgeWas);
            setTunable("vr_walljump_prop_ledge", t.flight == 2 ? 128.f : t.propLedgeWas);
            Cbuf_AddText("vr_stamina_set 1\n");
            p->v.origin[0] = o.x;
            p->v.origin[1] = o.y;
            p->v.origin[2] = za::max(o.z, c->v.absmin[2] - p->v.mins[2] + 6.f);
            // (The grunt: less along its face, which is narrower to his moves: vr_body_monster_inset.)
            const glm::vec3 v = -n * 212.f + along * (t.flight == entFlights - 1 ? 60.f : 212.f);
            p->v.velocity[0]  = v.x;
            p->v.velocity[1]  = v.y;
            p->v.velocity[2]  = 60.f;
            p->v.flags        = static_cast<float>(static_cast<int>(p->v.flags) & ~FL_ONGROUND);
            SV_LinkEdict(p, false);
            {
                // (What his wall trace meets from there, straight at it: the flight's line.)
                WallMet         wm;
                const glm::vec3 to = geom::vec(p->v.origin) - n * 24.f;
                const float     toF[3]{to.x, to.y, to.z};
                const trace_t   tr = wallTrace(p, p->v.origin, toF, wm);
                Con_Printf("walljump_ent_test: flight %d at %s %d: his trace at it %.2f of 24 units, %s (entity %d)\n",
                           t.flight + 1,
                           PR_GetString(c->v.classname),
                           NUM_FOR_EDICT(c),
                           tr.fraction,
                           wm.entity ? (wm.body ? "a body" : "a prop") : "no entity",
                           tr.ent ? NUM_FOR_EDICT(tr.ent) : -1);
            }
            Cbuf_AddText("+jump\n");
            t.kicksWas = report.kicks;
            t.stage    = 3;
            t.still    = 0;
            t.frames   = 0;
            return false;
        }
        case 4:
        {
            // (impacts) The grunt kicked off: shoved as a one-handed shove shoves (pushed back or staggering).
            edict_t* g = EDICT_NUM(t.grunt);
            if (t.frames < reactFrames && !g->free)
            {
                return false;
            }
            const float moved = g->free ? 0.f : glm::length(geom::vec(g->v.origin) - t.gruntAt);
            const float kd    = g->free ? 0.f : progs::fieldFloatOr(g, progs::fields().vr_knockdown, 0.f);
            entCheck(!g->free && (moved >= 4.f || kd != 0.f),
                     va("the grunt reacts to the wall jump off it: moved %.1f units, knockdown %.0f (a one-handed shove's)",
                        moved,
                        kd));
            return true;
        }
        default:
            if (t.frames == 4)
            {
                Cbuf_AddText("-jump\n");
            }
            if (t.flight == entFlights - 1 && t.frames <= 24 && vr_walljump_debug.value != 0.f)
            {
                Con_Printf("walljump_ent_test: frame %d: him at %.1f %.1f %.1f, moving %.0f %.0f %.0f, flags %d\n",
                           t.frames,
                           p->v.origin[0],
                           p->v.origin[1],
                           p->v.origin[2],
                           p->v.velocity[0],
                           p->v.velocity[1],
                           p->v.velocity[2],
                           static_cast<int>(p->v.flags));
            }
            if (report.kicks != t.kicksWas || (ground && t.frames > 8))
            {
                const bool kicked = report.kicks != t.kicksWas;
                if (t.flight == 0)
                {
                    entCheck(kicked && report.offEntity == t.crate,
                             va("vr_walljump_ledge 0: a wall jump off the crate (kicked %d, off entity %d, crate %d)",
                                kicked ? 1 : 0,
                                report.offEntity,
                                t.crate));
                }
                else if (t.flight == 1)
                {
                    // (impacts: before, none: every crate lower than the wall over his head was a ledge)
                    entCheck(kicked && report.offEntity == t.crate,
                             va("the defaults: a wall jump off the crate, its top over his feet (kicked %d, off %d)",
                                kicked ? 1 : 0,
                                report.offEntity));
                }
                else if (t.flight == 2)
                {
                    entCheck(!kicked, "vr_walljump_prop_ledge 128: none off a crate lower than that over his feet");
                }
                else
                {
                    const edict_t* g = EDICT_NUM(t.grunt);
                    Con_Printf(
                        "walljump_ent_test: the grunt %d at %.0f %.0f %.0f (solid %d, health %.0f), him at %.0f "
                        "%.0f %.0f\n",
                        t.grunt,
                        g->v.origin[0],
                        g->v.origin[1],
                        g->v.origin[2],
                        static_cast<int>(g->v.solid),
                        g->v.health,
                        p->v.origin[0],
                        p->v.origin[1],
                        p->v.origin[2]);
                    entCheck(kicked && report.offEntity == t.grunt && report.shoved == t.grunt,
                             va("a wall jump off the live grunt, a shove on it (kicked %d, off %d, shoved %d, grunt %d)",
                                kicked ? 1 : 0,
                                report.offEntity,
                                report.shoved,
                                t.grunt));
                    if (!kicked)
                    {
                        return true;
                    }
                    t.gruntAt = geom::vec(EDICT_NUM(t.grunt)->v.origin);
                    t.stage   = 4;
                    t.frames  = 0;
                    Cbuf_AddText("-jump\n");
                    return false;
                }
                if (++t.flight >= entFlights)
                {
                    return true;
                }
                Cbuf_AddText("-jump\n");
                t.stage = 2;
                t.still = 0;
            }
            return false;
    }
}

void walljumpEntTest_f()
{
    if (!sv.active || !testPlayer())
    {
        Con_Printf("walljump_ent_test: FAIL no game (map vrtesthall; god; notarget; vr_walljump_ent_test)\n");
        return;
    }
    entTest              = EntTest{};
    entTest.on           = true;
    entTest.ledgeWas     = vr_walljump_ledge.value;
    entTest.propLedgeWas = vr_walljump_prop_ledge.value;
    entTest.propPushWas  = vr_walljump_prop_push.value;
    setTunable("vr_walljump_prop_push", 0.f);
    Con_Printf("walljump_ent_test: started\n");
}

// ---- vr_walljump_react_test / vr_walljump_prop_test (wallreact) ---------------------------------------------------
//
// His words (2026-12-04): "some wall jumps of enemies absolutely do nothing"; "the stack of crates ... a few wall jumps
// should result in them toppling. At the moment, they are completely static."
//
// vr_walljump_react_test (vrtesthall; god; notarget): each monster of reactClasses in each way of reactWays (standing,
// his waist at its middle; standing, his waist over its top: his box's lower part meets its head; walking; mid-attack)
// is made 128 units ahead of him, left to land and put in that state (gameTestState); then a flight at its face as
// walljump_ent_test's (4 units off it, 212 u/s into it, 60 along, jump pressed). A case passes on a wall jump off it
// with a reaction (gameShove's React bits not none); reactFrames later its move and knockdown are printed on its CASE
// line. The monster is then removed (vr_test_remove) and he goes back to where he began. vr_walljump_enemy_react 0
// shows the old behaviour (FAILs where nothing reacted). Ends "walljump_react_test: N passed, M failed".
//
// vr_walljump_prop_test (vrtesthall; god; notarget): a stack of three vr_crates 96 units ahead of him and a single one
// beside it, left to settle. The stack's top crate is kicked (his waist at its middle, the foot on it) up to
// propKicksMost times, each from the ground again, a second after each its crates' moves and tilts printed (PROPKICK
// lines): the first kick moves it (propMoveLeast units or propTiltLeast degrees) without toppling it, and it is off
// the stack or tipped (propTopple degrees, or propFall units lower) by kick propKicksMost. Then one kick at the single
// crate: it moves propSlideLeast units or more (slides, or tips over: the foot meets it high). vr_walljump_prop_push 0:
// nothing moves (FAILs).
// Ends "walljump_prop_test: N passed, M failed".
constexpr const char* reactClasses[] =
    {"monster_army",
     "monster_enforcer",
     "monster_dog",
     "monster_knight",
     "monster_ogre",
     "monster_demon1",
     "monster_hell_knight",
     "monster_shambler",
     "monster_zombie"};
constexpr const char* reactWays[]   = {"standing", "standing, kicked high", "walking", "attacking"};
constexpr int         reactWayCount = 4;
constexpr int         reactCases    = static_cast<int>(sizeof(reactClasses) / sizeof(reactClasses[0])) * reactWayCount;
constexpr float       reactAhead    = 128.f; // units: the monster made this far ahead of him
constexpr int         flightMost    = 90;    // frames a flight may take
constexpr int         propKicksMost = 4;
constexpr int         propWatchFrames = 72;   // frames after a kick before its crates are measured (1 s)
constexpr float       propMoveLeast   = 1.f;  // units: a kick's crate moved at least ...
constexpr float       propTiltLeast   = 2.f;  // ... or tilted (degrees)
constexpr float       propTopple      = 30.f; // degrees: tipped
constexpr float       propFall        = 16.f; // units lower: off the stack
constexpr float       propSlideLeast  = 4.f;  // units: the single crate's slide

struct ReactTest
{
    bool           on{false};
    bool           props{false}; // vr_walljump_prop_test
    int            stage{0}; // 0 settle him, 1 wait for the monster (the crates), 2 its flight, 3 the reaction (watch)
    int            kase{0};  // the case (prop test: the kick)
    int            frames{0};
    int            still{0};
    int            monster{0};
    int            crates[4]{}; // (prop test) the stack bottom to top, the single one
    glm::vec3      crateWas[4]{};
    float          topBaseZ{0.f}; // (prop test) the top crate's settled height
    bool           homeSet{false};
    glm::vec3      home{0.f};
    float          homeYaw{0.f};
    glm::vec3      monsterAt{0.f};
    int            kicksWas{0};
    int            lastCase{0}; // (react test) the cases run: kase .. lastCase
    int            reaction{0};
    bool           byBox{false};
    int            reacted{0};
    float          reactWas{-1.f}; // (prop test) vr_walljump_enemy_react before the low kick (-1: not changed)
    testkit::Tally tally;
};
ReactTest reactTest; // seat-shared: vr_walljump_react_test's / vr_walljump_prop_test's state (the host's player)

[[nodiscard]] const char* reactName()
{
    return reactTest.props ? "walljump_prop_test" : "walljump_react_test";
}

bool reactCheck(bool ok, const char* what)
{
    reactTest.tally.check(ok, reactName(), what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", reactName(), what);
    }
    return ok;
}

[[nodiscard]] edict_t* liveEdict(int num)
{
    return num > 0 && num < sv.qcvm.num_edicts && !EDICT_NUM(num)->free ? EDICT_NUM(num) : nullptr;
}

// A prop's tilt (degrees): its up axis off the world's.
[[nodiscard]] float tiltOf(const edict_t* e)
{
    vec3_t f, r, u;
    AngleVectors(const_cast<float*>(e->v.angles), f, r, u);
    return glm::degrees(za::acos(za::clamp(u[2], -1.f, 1.f)));
}

// Him back where he began, still.
void reactHome(edict_t* p)
{
    ReactTest& t = reactTest;
    for (int i = 0; i < 3; i++)
    {
        p->v.origin[i]   = t.home[i];
        p->v.velocity[i] = 0.f;
    }
    SV_LinkEdict(p, false);
}

// A flight at `c`'s face nearer him (the x or y side facing him more; `n` out of it): his box 4 units off it, at `z`,
// 212 u/s into it and `along` along it, a little up, jump pressed. `face` (optional): the face's coordinate to use
// along n instead of c's (the stack's outermost).
void reactFly(edict_t* p, const edict_t* c, float z, float alongSpeed, const float* face = nullptr)
{
    const glm::vec3 mid  = (geom::vec(c->v.absmin) + geom::vec(c->v.absmax)) * 0.5f;
    const glm::vec3 away = reactTest.home - mid;
    const bool      onX  = za::fabs(away.x) >= za::fabs(away.y);
    const int       axis = onX ? 0 : 1;
    glm::vec3       n{0.f};
    n[axis]           = away[axis] >= 0.f ? 1.f : -1.f;
    const float outer = face ? *face : (n[axis] > 0.f ? c->v.absmax[axis] : c->v.absmin[axis]);
    glm::vec3   o     = mid;
    o[axis]           = outer + n[axis] * (p->v.maxs[0] + 4.f);
    const glm::vec3 along{-n.y, n.x, 0.f};
    p->v.origin[0]    = o.x;
    p->v.origin[1]    = o.y;
    p->v.origin[2]    = z;
    const glm::vec3 v = -n * 212.f + along * alongSpeed;
    p->v.velocity[0]  = v.x;
    p->v.velocity[1]  = v.y;
    p->v.velocity[2]  = 60.f;
    p->v.flags        = static_cast<float>(static_cast<int>(p->v.flags) & ~FL_ONGROUND);
    SV_LinkEdict(p, false);
    Cbuf_AddText("vr_stamina_set 1\n+jump\n");
    reactTest.kicksWas = report.kicks;
    reactTest.stage    = 2;
    reactTest.frames   = 0;
    reactTest.still    = 0;
}

// vr_walljump_debug: his flight's first frames (the react and prop tests).
void flightDebug(const edict_t* p, const edict_t* m)
{
    if (vr_walljump_debug.value != 0.f && reactTest.frames <= 24)
    {
        Con_Printf(
            "%s: frame %d: him at %.1f %.1f %.1f, moving %.0f %.0f %.0f, flags %d, on %d, climbing %d; "
            "it %.0f..%.0f\n",
            reactName(),
            reactTest.frames,
            p->v.origin[0],
            p->v.origin[1],
            p->v.origin[2],
            p->v.velocity[0],
            p->v.velocity[1],
            p->v.velocity[2],
            static_cast<int>(p->v.flags),
            NUM_FOR_EDICT(PROG_TO_EDICT(p->v.groundentity)),
            climb::climbing(const_cast<edict_t*>(p)) ? 1 : 0,
            m ? m->v.absmin[2] : 0.f,
            m ? m->v.absmax[2] : 0.f);
    }
}

// The monster test's next case; true: the last one ended.
[[nodiscard]] bool reactNext(edict_t* p)
{
    ReactTest& t = reactTest;
    if (t.monster > 0)
    {
        Cbuf_AddText(va("vr_test_remove %d\n", t.monster));
    }
    Cbuf_AddText("-jump\n");
    t.monster = 0;
    reactHome(p);
    t.stage  = 0;
    t.still  = 0;
    t.frames = 0;
    return ++t.kase > t.lastCase;
}

// One frame of vr_walljump_react_test; true: it ended.
[[nodiscard]] bool reactStep(edict_t* p)
{
    ReactTest& t      = reactTest;
    const bool ground = (static_cast<int>(p->v.flags) & FL_ONGROUND) != 0;
    const int  kind   = t.kase / reactWayCount;
    const int  way    = t.kase % reactWayCount;
    char       what[96];
    q_snprintf(what, sizeof(what), "%s %s", reactClasses[kind], reactWays[way]);
    edict_t* m = liveEdict(t.monster);
    if (++t.frames > giveUp)
    {
        reactCheck(false, va("%s: timed out (stage %d)", what, t.stage));
        return reactNext(p);
    }
    switch (t.stage)
    {
        case 0:
        {
            t.still = ground ? t.still + 1 : 0;
            if (t.still < settleFrames)
            {
                return false;
            }
            if (!t.homeSet)
            {
                t.home    = geom::vec(p->v.origin);
                t.homeYaw = p->v.angles[1];
                t.homeSet = true;
            }
            const float     yaw = glm::radians(t.homeYaw);
            const glm::vec3 at  = t.home + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * reactAhead;
            m                   = box3d::spawnClass(reactClasses[kind],
                                                    glm::vec3{at.x, at.y, t.home.z + 1.f},
                                                    glm::vec3{0.f, t.homeYaw + 180.f, 0.f});
            if (!reactCheck(m != nullptr, va("%s: made", what)))
            {
                return reactNext(p);
            }
            t.monster = NUM_FOR_EDICT(m);
            t.stage   = 1;
            t.still   = 0;
            t.frames  = 0;
            return false;
        }
        case 1:
        {
            if (!m || m->v.health <= 0.f)
            {
                reactCheck(false, va("%s: the monster is gone", what));
                return reactNext(p);
            }
            if (!(static_cast<int>(m->v.flags) & FL_MONSTER) || !(static_cast<int>(m->v.flags) & FL_ONGROUND) ||
                ++t.still < settleFrames)
            {
                return false;
            }
            gameTestState(EDICT_TO_PROG(m), EDICT_TO_PROG(p), way == 2 ? 1 : way == 3 ? 2 : 0);
            const float midZ = (m->v.absmin[2] + m->v.absmax[2]) * 0.5f;
            const float z    = way == 1 ? m->v.absmax[2] + 2.f : za::max(midZ, m->v.absmin[2] - p->v.mins[2] + 6.f);
            reactFly(p, m, z, 60.f);
            return false;
        }
        case 2:
        {
            if (t.frames == 4)
            {
                Cbuf_AddText("-jump\n");
            }
            flightDebug(p, m);
            const bool kicked = report.kicks != t.kicksWas;
            if (!kicked && !(ground && t.frames > 8) && t.frames < flightMost)
            {
                return false;
            }
            if (!kicked && way == 1)
            {
                // (No wall jump at all with his waist over a tall monster's top, an ogre's, a death knight's, a
                // shambler's: the move's own, not a reaction's; noted, not judged.)
                Con_Printf("walljump_react_test: CASE %s: SKIP no wall jump at that height\n", what);
                return reactNext(p);
            }
            if (!reactCheck(kicked && report.offEntity == t.monster,
                            va("%s: a wall jump off it (kicked %d, off %d, monster %d)",
                               what,
                               kicked ? 1 : 0,
                               report.offEntity,
                               t.monster)))
            {
                return reactNext(p);
            }
            t.reaction  = report.shoved == t.monster ? report.reaction : 0;
            t.byBox     = report.byBox;
            t.monsterAt = m ? geom::vec(m->v.origin) : glm::vec3{0.f};
            t.stage     = 3;
            t.frames    = 0;
            return false;
        }
        default:
        {
            if (t.frames < reactFrames && m)
            {
                return false;
            }
            const glm::vec3 d     = m ? geom::vec(m->v.origin) - t.monsterAt : glm::vec3{0.f};
            const float     moved = za::sqrt(d.x * d.x + d.y * d.y);
            const float     kd    = m ? progs::fieldFloatOr(m, progs::fields().vr_knockdown, 0.f) : 0.f;
            Con_Printf("walljump_react_test: CASE %s: by box %d, reaction %d (%s%s%s%s%s), moved %.1f, knockdown %.0f\n",
                       what,
                       t.byBox ? 1 : 0,
                       t.reaction,
                       (t.reaction & reactPain) ? "pain " : "",
                       (t.reaction & reactKnock) ? "knockdown " : "",
                       (t.reaction & reactFlinch) ? "pain-again " : "",
                       (t.reaction & reactStagger) ? "stagger " : "",
                       (t.reaction & reactPush) ? "shove-back " : "",
                       moved,
                       kd);
            t.reacted += t.reaction != 0 ? 1 : 0;
            reactCheck(t.reaction != 0, va("%s: it reacts (reaction %d)", what, t.reaction));
            return reactNext(p);
        }
    }
}

// One frame of vr_walljump_prop_test; true: it ended.
[[nodiscard]] bool propStep(edict_t* p)
{
    ReactTest& t      = reactTest;
    const bool ground = (static_cast<int>(p->v.flags) & FL_ONGROUND) != 0;
    if (++t.frames > giveUp)
    {
        reactCheck(false, va("timed out (stage %d, kick %d)", t.stage, t.kase));
        return true;
    }
    edict_t* c[4];
    for (int i = 0; i < 4; i++)
    {
        c[i] = liveEdict(t.crates[i]);
    }
    const bool single = t.kase >= propKicksMost; // (the single crate's kick)
    switch (t.stage)
    {
        case 0:
        {
            t.still = ground ? t.still + 1 : 0;
            if (t.still < settleFrames)
            {
                return false;
            }
            if (!t.homeSet)
            {
                t.home              = geom::vec(p->v.origin);
                t.homeYaw           = p->v.angles[1];
                t.homeSet           = true;
                const float     yaw = glm::radians(t.homeYaw);
                const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f};
                const glm::vec3 left{-fwd.y, fwd.x, 0.f};
                const float     feet = t.home.z + p->v.mins[2];
                for (int i = 0; i < 4; i++)
                {
                    const glm::vec3 at = t.home + fwd * 96.f + (i == 3 ? left * 176.f : glm::vec3{0.f});
                    edict_t* e = box3d::spawnClass("vr_crate",
                                                   glm::vec3{at.x,
                                                             at.y,
                                                             feet + 17.f + (i == 3 ? 0.f : 34.f * static_cast<float>(i))},
                                                   glm::vec3{0.f});
                    if (!reactCheck(e != nullptr, va("crate %d made", i)))
                    {
                        return true;
                    }
                    t.crates[i] = NUM_FOR_EDICT(e);
                }
                t.stage  = 1;
                t.still  = 0;
                t.frames = 0;
                return false;
            }
            // (Him on the ground again: the next kick.)
            edict_t* target = single ? c[3] : c[1];
            if (!target)
            {
                reactCheck(false, "the kicked crate is gone");
                return true;
            }
            for (int i = 0; i < 4; i++)
            {
                t.crateWas[i] = c[i] ? geom::vec(c[i]->v.origin) : glm::vec3{0.f};
            }
            const float midZ = (target->v.absmin[2] + target->v.absmax[2]) * 0.5f;
            if (single)
            {
                // (The low kick: his waist over its top, his box's lower part meeting it.)
                const float z = t.kase > propKicksMost ? target->v.absmax[2] + 10.f
                                                       : za::max(midZ, target->v.absmin[2] - p->v.mins[2] + 6.f);
                reactFly(p, target, z, 212.f);
                return false;
            }
            // (The stack's outermost face toward him: his box clear of a crate under the kicked one.)
            const glm::vec3 away = t.home - (geom::vec(target->v.absmin) + geom::vec(target->v.absmax)) * 0.5f;
            const int       axis = za::fabs(away.x) >= za::fabs(away.y) ? 0 : 1;
            const bool      pos  = away[axis] >= 0.f;
            float           face = pos ? -1e9f : 1e9f;
            for (int i = 0; i < 3; i++)
            {
                if (c[i])
                {
                    face = pos ? za::max(face, c[i]->v.absmax[axis]) : za::min(face, c[i]->v.absmin[axis]);
                }
            }
            reactFly(p, target, za::max(midZ, target->v.absmin[2] - p->v.mins[2] + 6.f), 212.f, &face); // (walljump_ent_test's height)
            return false;
        }
        case 1:
        {
            bool settled = true;
            for (int i = 0; i < 4; i++)
            {
                settled = settled && c[i] && glm::length(geom::vec(c[i]->v.velocity)) < 1.f;
            }
            t.still = settled ? t.still + 1 : 0;
            if (t.still < settleFrames * 3)
            {
                return false;
            }
            for (int i = 0; i < 4; i++)
            {
                Con_Printf("walljump_prop_test: crate %d (%d): %.1f kg at %.0f %.0f %.0f, tilt %.1f\n",
                           i,
                           t.crates[i],
                           box3d::propMass(c[i]),
                           c[i]->v.origin[0],
                           c[i]->v.origin[1],
                           c[i]->v.origin[2],
                           tiltOf(c[i]));
            }
            t.topBaseZ = c[2]->v.origin[2];
            t.stage    = 0;
            t.still    = settleFrames; // (he is still)
            return false;
        }
        case 2:
        {
            if (t.frames == 4)
            {
                Cbuf_AddText("-jump\n");
            }
            flightDebug(p, single ? c[3] : c[1]);
            const bool kicked = report.kicks != t.kicksWas;
            if (!kicked && !(ground && t.frames > 8) && t.frames < flightMost)
            {
                return false;
            }
            const int want = single ? t.crates[3] : t.crates[1];
            if (!reactCheck(kicked && report.offEntity > 0,
                            va("kick %d: a wall jump off the %s (kicked %d, off %d, pushed %d, crate %d)",
                               t.kase + 1,
                               single ? "single crate" : "stack",
                               kicked ? 1 : 0,
                               report.offEntity,
                               report.propPushed,
                               want)))
            {
                return true;
            }
            Cbuf_AddText("-jump\n");
            t.reaction = report.propPushed;
            t.stage    = 3;
            t.frames   = 0;
            return false;
        }
        default:
        {
            if (t.frames < propWatchFrames)
            {
                return false;
            }
            float topMoved  = 0.f;
            float topTilt   = 0.f;
            float kickMoved = 0.f; // (the kicked crate's)
            for (int i = 0; i < 4; i++)
            {
                if (!c[i])
                {
                    continue;
                }
                const glm::vec3 d     = geom::vec(c[i]->v.origin) - t.crateWas[i];
                const float     tilt  = tiltOf(c[i]);
                const float     moved = glm::length(d);
                Con_Printf(
                    "walljump_prop_test: PROPKICK %d crate %d: moved %.1f (%.1f %.1f %.1f), tilt %.1f deg, %.0f "
                    "over its first height\n",
                    t.kase + 1,
                    i,
                    moved,
                    d.x,
                    d.y,
                    d.z,
                    tilt,
                    c[i]->v.origin[2] - t.home.z);
                if (i == (single ? 3 : 2))
                {
                    topMoved = moved;
                    topTilt  = tilt;
                }
                if (i == (single ? 3 : 1))
                {
                    kickMoved = moved;
                }
            }
            if (single && t.kase > propKicksMost)
            {
                reactCheck(t.reaction == t.crates[3] && kickMoved >= propMoveLeast,
                           va("enemy react 0: a low kick (his waist over its top) still pushes the single crate (rvrag "
                              "L2; pushed %d, moved %.1f, tilt %.1f)",
                              t.reaction,
                              topMoved,
                              topTilt));
                return true;
            }
            if (single)
            {
                reactCheck(t.reaction == t.crates[3] && kickMoved >= propSlideLeast,
                           va("the single crate pushed by a kick: slides or tips over (pushed %d, moved %.1f, tilt %.1f)",
                              t.reaction,
                              topMoved,
                              topTilt));
                // (Then the low kick at it, vr_walljump_enemy_react 0: the prop found by his box all the same.)
                t.kase++;
                t.reactWas = vr_walljump_enemy_react.value;
                setTunable("vr_walljump_enemy_react", 0.f);
                reactHome(p);
                t.stage  = 0;
                t.still  = 0;
                t.frames = 0;
                return false;
            }
            // (The top crate's whole drop since it was settled: off the stack.)
            const edict_t* top     = c[2];
            const float    fallen  = top ? t.topBaseZ - top->v.origin[2] : 0.f;
            const bool     toppled = top && (topTilt >= propTopple || fallen >= propFall);
            if (t.kase == 0)
            {
                reactCheck(t.reaction > 0 &&
                               (kickMoved >= propMoveLeast || topMoved >= propMoveLeast || topTilt >= propTiltLeast),
                           va("kick 1 moves the stack (pushed %d, the kicked crate moved %.1f, the top %.1f, tilt %.1f)",
                              t.reaction,
                              kickMoved,
                              topMoved,
                              topTilt));
                reactCheck(!toppled, va("kick 1 does not topple it (tilt %.1f, %.1f lower)", topTilt, fallen));
            }
            if (toppled || t.kase + 1 >= propKicksMost)
            {
                reactCheck(toppled,
                           va("the top crate off the stack or tipped by kick %d (tilt %.1f, %.1f lower)",
                              t.kase + 1,
                              topTilt,
                              fallen));
                t.kase = propKicksMost; // (the single crate's kick next)
            }
            else
            {
                t.kase++;
            }
            reactHome(p);
            t.stage  = 0;
            t.still  = 0;
            t.frames = 0;
            return false;
        }
    }
}

void reactTestStart(bool props)
{
    const char* name = props ? "walljump_prop_test" : "walljump_react_test";
    if (!sv.active || !testPlayer())
    {
        Con_Printf("%s: FAIL no game (map vrtesthall; god; notarget; vr_%s)\n", name, name);
        return;
    }
    reactTest       = ReactTest{};
    reactTest.on    = true;
    reactTest.props = props;
    // (vr_walljump_react_test [first case] [last case]: a few cases, 0-based, monster by monster, way by way)
    reactTest.kase     = !props && Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, reactCases - 1) : 0;
    reactTest.lastCase = !props && Cmd_Argc() > 2 ? za::clamp(Q_atoi(Cmd_Argv(2)), reactTest.kase, reactCases - 1)
                                                  : (Cmd_Argc() > 1 && !props ? reactTest.kase : reactCases - 1);
    Con_Printf("%s: started\n", name);
}

void walljumpReactTest_f()
{
    reactTestStart(false);
}

void walljumpPropTest_f()
{
    reactTestStart(true);
}

// ---- vr_walljump_rest_test (impacts, his words 2026-12-04: "some of the crates were floating before settling down,
// so check if there's any issue with the physics at the level load time") --------------------------------------------
//
// Run with a scene (`vr_walljump_rest_test; vr_scenario walljump_ents`): from the scene's first frame (its things
// placed), every box3d prop of the level is watched for restFrames frames: its first height, its lowest and its last. A
// prop that starts restFloat units or more over where it comes to rest, or still moves restMove units in the watch's
// last half second, FAILs (it floated, or it has not settled). Ends "walljump_rest_test: N passed, M failed".
constexpr int   restFrames = 144; // frames watched (2 s)
constexpr float restFloat  = 2.f; // units over its rest at the start: floating
constexpr float restMove   = 1.f; // units moved in the last 36 frames: not settled
constexpr int   restMost   = 64;  // props watched at most

struct RestTest
{
    bool           on{false};
    int            frames{0};
    int            count{0};
    int            waited{0};
    int            num[restMost]{};
    float          first[restMost]{};
    float          lowest[restMost]{};
    float          late[restMost]{};  // its height restFrames - 36 frames in
    float          drawn[restMost]{}; // the client's drawn height at its highest (-1e9: not drawn yet)
    testkit::Tally tally;
};
RestTest restTest; // seat-shared: vr_walljump_rest_test's state (the host's level)

// One frame; true: the test ended.
[[nodiscard]] bool restStep()
{
    RestTest& t = restTest;
    if (!scenario::current()[0] && !scenario::active())
    {
        if (++t.waited > giveUp)
        {
            t.tally.check(false, "walljump_rest_test", "timed out waiting for the scene");
            return true;
        }
        return false;
    }
    // (Its props as they come: the level's own at its load, the scene's as it places them.)
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts && t.count < restMost && t.frames < restFrames - 36; i++)
    {
        edict_t* e     = EDICT_NUM(i);
        bool     known = false;
        for (int k = 0; k < t.count && !known; k++)
        {
            known = t.num[k] == i;
        }
        // (Not a weapon as a prop: his held or holstered one rides his hand or body, off any floor.)
        if (!known && !e->free && box3d::isBox3DProp(i) && ZA_STRCMP(PR_GetString(e->v.classname), "thrown_weapon") != 0)
        {
            t.num[t.count]    = i;
            t.first[t.count]  = e->v.origin[2];
            t.lowest[t.count] = e->v.origin[2];
            t.late[t.count]   = e->v.origin[2];
            t.drawn[t.count]  = -1e9f;
            t.count++;
        }
    }
    t.frames++;
    for (int k = 0; k < t.count; k++)
    {
        const edict_t* e = EDICT_NUM(t.num[k]);
        if (e->free)
        {
            continue;
        }
        t.lowest[k] = za::min(t.lowest[k], e->v.origin[2]);
        t.late[k]   = t.frames == restFrames - 36 ? e->v.origin[2] : t.late[k];
        // (What he saw: the client's drawn place, once it draws it.)
        const entity_t& drawn = cl_entities[t.num[k]];
        if (t.num[k] < cl.num_entities && drawn.model)
        {
            t.drawn[k] = za::max(t.drawn[k], drawn.origin[2]);
        }
    }
    if (t.frames < restFrames)
    {
        return false;
    }
    t.tally.check(t.count > 0, "walljump_rest_test", va("%d props in the level", t.count));
    for (int k = 0; k < t.count; k++)
    {
        const edict_t* e = EDICT_NUM(t.num[k]);
        if (e->free)
        {
            continue;
        }
        const float rest  = e->v.origin[2];
        const float over  = t.first[k] - rest;
        const float shown = t.drawn[k] > -1e8f ? t.drawn[k] - rest : 0.f;
        const float moved = za::fabs(rest - t.late[k]);
        const bool  ok    = over < restFloat && shown < restFloat && moved < restMove;
        t.tally.check(ok,
                      "walljump_rest_test",
                      va("%s %d: starts %.1f units over its rest (drawn %.1f over; z %.1f, lowest %.1f), %.1f in the "
                         "last 0.5 s",
                         PR_GetString(e->v.classname),
                         t.num[k],
                         over,
                         shown,
                         rest,
                         t.lowest[k],
                         moved));
        if (ok)
        {
            Con_Printf("walljump_rest_test: PASS %s %d at rest (z %.1f, %.1f over it at the start, drawn %.1f over)\n",
                       PR_GetString(e->v.classname),
                       t.num[k],
                       rest,
                       over,
                       shown);
        }
    }
    return true;
}

void walljumpRestTest_f()
{
    restTest    = RestTest{};
    restTest.on = true;
    Con_Printf("walljump_rest_test: started (waiting for a scene)\n");
}

void init()
{
    Cmd_AddCommand("vr_walljump_test", walljumpTest_f);            // Debug > Tests
    Cmd_AddCommand("vr_walljump_ent_test", walljumpEntTest_f);     // Debug > Tests
    Cmd_AddCommand("vr_walljump_rest_test", walljumpRestTest_f);   // Debug > Tests
    Cmd_AddCommand("vr_walljump_react_test", walljumpReactTest_f); // Debug > Tests
    Cmd_AddCommand("vr_walljump_prop_test", walljumpPropTest_f);   // Debug > Tests
}

bool action(bodyaction::State& out)
{
    const LegKick& k = seatKick();
    if (k.side < 0)
    {
        return false;
    }
    const float since = static_cast<float>(cl.time - k.at);
    if (since < 0.f || since > za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f))
    {
        return false;
    }
    out.kind   = bodyaction::WallKick;
    out.flags  = k.side ? bodyaction::flagRight : 0;
    out.since  = since;
    out.normal = k.normal;
    return true;
}

void testFrame()
{
    dustFrame(); // (walljumpdust: the puffs waiting for their foot; not a test's, but the frame's hook here)
    if (restTest.on && sv.active && cls.signon == SIGNONS)
    {
        progs::ServerVm serverVm;
        if (restStep())
        {
            restTest.tally.verdict("walljump_rest_test");
            restTest.on = false;
        }
    }
    if (entTest.on && sv.active && cls.signon == SIGNONS)
    {
        progs::ServerVm serverVm;
        if (edict_t* p = testPlayer(); p && entStep(p))
        {
            entFinish();
        }
    }
    if (reactTest.on && sv.active && cls.signon == SIGNONS)
    {
        progs::ServerVm serverVm;
        if (edict_t* p = testPlayer(); p && (reactTest.props ? propStep(p) : reactStep(p)))
        {
            Cbuf_AddText("-jump\nvr_stamina_set 1\n");
            if (reactTest.reactWas >= 0.f)
            {
                setTunable("vr_walljump_enemy_react", reactTest.reactWas);
            }
            if (!reactTest.props)
            {
                Con_Printf("walljump_react_test: %d of %d cases reacted\n", reactTest.reacted, reactCases);
            }
            reactTest.tally.verdict(reactName());
            reactTest.on = false;
        }
    }
    if (!test.on || !sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    progs::ServerVm serverVm;
    edict_t*        p = testPlayer();
    if (!p)
    {
        return;
    }
    if (++test.total > giveUp * 12 || stepTest(p))
    {
        if (test.total > giveUp * 12)
        {
            check(false, "timed out (the whole test)");
        }
        finish();
    }
}

} // namespace qvr::walljump
