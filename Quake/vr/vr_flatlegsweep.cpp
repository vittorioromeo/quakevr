// vr_flatlegsweep.cpp -- flatscreen play's crouched leg sweep (vr_flatlegsweep.hpp; sweepkick, his words 2026-12-01;
// FLATPLAY.md, "The leg sweep"). The drawn sweep (the leg, the other leg, the trunk, the hands, the view) on its own
// clock; the game told as the sweep starts (impulse 113: gameStart) and the same arc swept on the server's clock
// (serverFrame: what it meets knocked down by its tier, foegrab::sweepDown); vr_flat_legsweep_test.

#include "vr_flatlegsweep.hpp"
#include "vr_api_host.h"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_l.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "render.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_bodyaction.hpp"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatswim.hpp"
#include "vr_foegrab.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_mgroups.hpp"
#include "vr_progs.hpp"
#include "vr_seat.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"

namespace qvr::flatlegsweep
{
namespace
{

constexpr glm::vec3 up{0.f, 0.f, 1.f};
constexpr int       impulse       = 113;    // the game's (weapons.cpp): the sweep starts
constexpr float     straightShare = 0.985f; // the leg's chain solved this share short of straight (as the front kick's)
constexpr float     legShare      = 0.4f;   // a monster's legs: the lowest share of its height (as the headset sweep's)
constexpr float     maxFeet       = 100.f;  // units/s: a swept one's feet slide no faster (as the headset sweep's)
constexpr float     arcStep       = 3.f;    // degrees: the game's sweep tests the leg every this much of the arc
constexpr int       legPoints     = 5;      // ... at this many points from near his middle out to the foot
constexpr int       maxPlayers    = 16;     // the server's sweepers, by edict number - 1
constexpr int       maxMet        = 8;      // the monsters one sweep meets (each once)

// The sweep's parts' times (seconds), vr_flat_legsweep_anim_speed times faster: out to the arc's start, across it,
// held, back under the body. The game's sweep runs the same clock from its start (the drawn one's end of `out`).
struct Times
{
    float               out, sweep, hold, back;
    [[nodiscard]] float sweepEnd() const
    {
        return out + sweep;
    }
    [[nodiscard]] float backStart() const
    {
        return sweepEnd() + hold;
    }
    [[nodiscard]] float total() const
    {
        return backStart() + back;
    }
};

[[nodiscard]] Times times()
{
    const float k = 1.f / za::clamp(vr_flat_legsweep_anim_speed.value, 0.25f, 4.f);
    return {za::clamp(vr_flat_legsweep_out_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_legsweep_sweep_time.value, 0.05f, 1.5f) * k,
            za::clamp(vr_flat_legsweep_hold_time.value, 0.f, 1.f) * k,
            za::clamp(vr_flat_legsweep_back_time.value, 0.02f, 1.f) * k};
}

[[nodiscard]] float easeOut(float u, float p)
{
    return 1.f - za::pow(1.f - za::clamp(u, 0.f, 1.f), za::clamp(p, 1.f, 8.f));
}

[[nodiscard]] float easeInOut(float u, float p)
{
    u = za::clamp(u, 0.f, 1.f);
    p = za::clamp(p, 1.f, 8.f);
    return u < 0.5f ? 0.5f * za::pow(2.f * u, p) : 1.f - 0.5f * za::pow(2.f * (1.f - u), p);
}

// The arc for leg `side` (0 the body's left, 1 its right): its start and end, degrees from the facing (left positive).
// A leg starts out to its own side and sweeps across to the other.
void arc(int side, float& from, float& to)
{
    const float s = za::clamp(vr_flat_legsweep_arc_start.value, -45.f, 90.f);
    const float e = za::clamp(vr_flat_legsweep_arc_end.value, -45.f, 120.f);
    from          = side == 1 ? -s : s;
    to            = side == 1 ? e : -e;
}

// How far across the arc the foot is `t` s into the sweep (0..1).
[[nodiscard]] float across(float t, const Times& w)
{
    return t <= w.out ? 0.f : easeInOut((t - w.out) / w.sweep, vr_flat_legsweep_sweep_ease.value);
}

[[nodiscard]] glm::vec3 levelDir(float yawDeg)
{
    const float y = glm::radians(yawDeg);
    return {za::cos(y), za::sin(y), 0.f};
}

// Where the sweep is: the leg's share out (w), the foot's angle (theta, degrees from the facing, left positive), the
// body's share (body), the sweep's way (sign: +1 to the left).
struct Phase
{
    float w{0.f}, theta{0.f}, body{0.f}, sign{1.f}, mid{0.f};
};

// A seat's sweep (seat::Part::FlatLegSweep).
struct Sweep
{
    bool   running{false};
    bool   sent{false};
    double at{-1e9};
    double ready{-1e9};
    int    side{1};
    int    sweeps{0};
    int    refused{0}; // presses a state stopped (lying down, sliding, swimming, ...)
    // The sweeping leg as drawn through this sweep (legPosed):
    float footLow{1e9f}; // the foot's lowest and highest over his feet through the sweep (units)
    float footHigh{-1e9f};
    float angMin{1e9f}; // the foot's angles from his facing through the sweep (degrees, left positive)
    float angMax{-1e9f};
    float reach{0.f}; // the foot's farthest from his middle (level, units): the game's Hit Radius should match it
    float stretchMax{0.f};
    bool  footSeen{false}; // the foot on his view halfway through the sweep, -1..1 (y up)
    float footX{0.f}, footY{0.f};
    float viewPitch{0.f}, fovY{0.f}, eyeUp{0.f}; // (that frame's view: its pitch, its vertical fov, the eye over the foot)
};

[[nodiscard]] Sweep& seatSweep()
{
    return seat::part<Sweep>(seat::current(), seat::Part::FlatLegSweep);
}

// flatanimsync: another player's sweep as posed now (avatar::poseOther: bodyaction::posingOther), from his body action.
Sweep seenSweep; // seat-shared: filled afresh from each other body's action as it is posed

// The sweep of the body posed now: another player's (seenSweep) or the seat's own.
[[nodiscard]] Sweep& st()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    if (!o)
    {
        return seatSweep();
    }
    seenSweep.running = o->action.kind == bodyaction::Sweep;
    seenSweep.at      = vr_gametime - static_cast<double>(o->action.since);
    seenSweep.side    = o->action.side();
    return seenSweep;
}

[[nodiscard]] Phase phase()
{
    Phase        p;
    const Sweep& s = st();
    if (!s.running)
    {
        return p;
    }
    const Times w        = times();
    const float t        = static_cast<float>(vr_gametime - s.at);
    const auto  outShare = [&w, t](float ease)
    {
        if (t < w.out)
        {
            return easeOut(t / w.out, ease);
        }
        return t < w.backStart() ? 1.f : 1.f - easeInOut((t - w.backStart()) / w.back, vr_flat_legsweep_back_ease.value);
    };
    p.w    = outShare(vr_flat_legsweep_out_ease.value);
    p.body = outShare(vr_flat_legsweep_body_ease.value);
    float from, to;
    arc(s.side, from, to);
    const float u = across(t, w);
    p.theta       = glm::mix(from, to, u);
    p.sign        = to >= from ? 1.f : -1.f;
    // (Through the middle of the sweep: 0 at its ends, 1 halfway; the view's roll.)
    p.mid = t > w.out && t < w.sweepEnd() ? za::sin(3.14159265f * (t - w.out) / w.sweep) : 0.f;
    return p;
}

// Why a sweep can't start now (null: it can).
[[nodiscard]] const char* blocked()
{
    if (const char* why = flatplay::blowBlocked(false))
    {
        return why;
    }
    if (flatmove::sliding())
    {
        return "sliding";
    }
    if (flatswim::swimming())
    {
        return "swimming";
    }
    return climb::mantling() ? "mantling" : nullptr;
}

GameReport report; // seat-shared: the server's sweeps (the tests read it)

// ---- the game's sweep (the server's) --------------------------------------------------------------------------------

struct ServerSweep
{
    bool   on{false};
    double start{0.0};
    float  u{0.f}; // how far across the arc the last frame left it
    float  paid{1.f};
    float  rest{0.f}; // the stamina still owed once a monster is met (the miss share is paid at the start)
    int    frames{0}; // server frames it ran (the test's log)
    int    met[maxMet]{};
    int    metCount{0};
};
ServerSweep sweepers[maxPlayers]; // seat-shared: the server's, one per player slot

[[nodiscard]] bool metAlready(const ServerSweep& s, int e)
{
    for (int i = 0; i < s.metCount; i++)
    {
        if (s.met[i] == e)
        {
            return true;
        }
    }
    return false;
}

// T_Damage(m, player, player, damage) on the server's VM: a blunt hit that draws no blood (kicks, his words 2026-12-03:
// the leg sweep "should be considered like blunt hits that don't cause bleeding": QC VR_Hit_BeginBloodless around it).
void hurt(edict_t* player, edict_t* m, float damage)
{
    const func_t fn = progs::findFunction("T_Damage");
    if (!fn || damage <= 0.f || m->free)
    {
        return;
    }
    const func_t bloodless = progs::findFunction("VR_Hit_BeginBloodless");
    const func_t hitEnd    = progs::findFunction("VR_Hit_End");
    const int    oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(player);
    if (bloodless && hitEnd)
    {
        progs::setVecParm(OFS_PARM0, geom::vec(m->v.origin));
        progs::setVecParm(OFS_PARM1, glm::vec3{0.f, 0.f, 0.f});
        PR_ExecuteProgram(bloodless);
    }
    G_INT(OFS_PARM0)   = EDICT_TO_PROG(m);
    G_INT(OFS_PARM1)   = EDICT_TO_PROG(player);
    G_INT(OFS_PARM2)   = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM3) = damage;
    PR_ExecuteProgram(fn);
    if (bloodless && hitEnd)
    {
        PR_ExecuteProgram(hitEnd);
    }
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
}

// The leg met `m`'s legs at `theta` (degrees from his facing `yaw`), sweeping `sign`: by its tier, swept down (its feet
// along the sweep, its top over the other way: the headset sweep's) or not, and the sweep's small damage either way.
void meet(edict_t* player, edict_t* m, float yaw, float theta, float sign, float paid)
{
    GameReport& r    = report;
    const float mass = foegrab::monsterMass(player, m);
    // The tiers (his words: "effective against normal humanoids, less effective against bigger enemies such as death
    // knights and ogres, useless against enemies like the shambler"): what the ragdoll triggers take (Monster Groups >
    // Ragdoll Triggers: the humanoids, ogres among them), by its mass (the grapple's and the throw's, QC
    // VR_Grapple_MonsterMass): normal up to Big From (grunts 80, zombies 70, knights 90, enforcers 100), big up to None
    // From (mummies 140, death knights 150, ogres 250), none past it or without humanoid legs (shamblers, fiends, dogs).
    const float bigMass = za::max(vr_flat_legsweep_big_mass.value, 0.f);
    const float maxMass = za::max(vr_flat_legsweep_max_mass.value, 0.f);
    const bool  legs    = mgroups::value(m, mgroups::Param::KdTrig) > 0.f;
    const int   tier    = !legs || mass > maxMass ? 0 : mass > bigMass ? 2 : 1;
    float       chance  = 0.f;
    if (tier > 0)
    {
        chance = za::clamp(vr_flat_legsweep_chance.value, 0.f, 1.f) *
                 (tier == 2 ? za::clamp(vr_flat_legsweep_big_chance.value, 0.f, 1.f) : 1.f) *
                 za::min(1.f, mgroups::value(m, mgroups::Param::KdScale)) * za::clamp(paid, 0.f, 1.f);
    }
    const float     phi       = glm::radians(yaw + theta);
    const glm::vec3 along     = glm::vec3{-za::sin(phi), za::cos(phi), 0.f} * sign;
    const float     damage    = za::clamp(vr_flat_legsweep_damage.value, 0.f, 50.f);
    float           result    = 0.f;
    const int       woundsWas = progs::woundEventsOn(NUM_FOR_EDICT(m));
    if (chance > 0.f && (chance >= 1.f || srvrandom::draw01(srvrandom::Stream::FlatLegsweep) < chance))
    {
        const Times w = times();
        float       from, to;
        arc(vr_flat_legsweep_leg.value != 0.f ? 1 : 0, from, to);
        // (The foot's speed: the arc's length at the hit radius over the sweep's time.)
        const float speed = za::clamp(vr_flat_legsweep_hit_radius.value, 8.f, 96.f) * glm::radians(za::abs(to - from)) /
                            w.sweep;
        const float strength = tier == 2 ? za::clamp(vr_flat_legsweep_big_strength.value, 0.f, 2.f) : 1.f;
        const float feet     = za::clamp(speed * za::max(vr_legsweep_feet.value, 0.f) *
                                             za::clamp(vr_flat_legsweep_feet.value, 0.f, 4.f) * strength,
                                         0.f,
                                         maxFeet);
        const float topple   = glm::radians(
            za::clamp(vr_legsweep_topple.value * za::clamp(vr_flat_legsweep_topple.value, 0.f, 4.f) * strength, 0.f, 2000.f));
        result = foegrab::sweepDown(player, m, along, topple, feet, damage);
    }
    if (result >= 2.f)
    {
        // (An anchored training dummy: it stands, "swept", and the game gave it the sweep's damage itself.)
    }
    else if (result >= 1.f)
    {
        r.downs++;
    }
    else
    {
        hurt(player, m, damage); // (kept its feet, or it can't be knocked down now: the kick to its shins all the same)
    }
    r.contacts++;
    r.wounds = progs::woundEventsOn(NUM_FOR_EDICT(m)) - woundsWas;
    r.last   = NUM_FOR_EDICT(m);
    r.tier   = tier;
    r.mass   = mass;
    r.chance = chance;
    r.damage = damage;
    r.result = result;
    r.along  = along;
    r.angle  = theta;
    if (vr_flatplay_debug.value || vr_knockdown_debug.value)
    {
        Con_Printf("flatlegsweep: %s (%d), %.0f kg, tier %s, chance %.2f: %s (the foot at %.0f deg, sweeping %s)\n",
                   PR_GetString(m->v.classname),
                   NUM_FOR_EDICT(m),
                   mass,
                   tier == 2   ? "big"
                   : tier == 1 ? "normal"
                               : "none",
                   chance,
                   result >= 2.f   ? "the dummy"
                   : result >= 1.f ? "SWEPT DOWN"
                   : result < 0.f  ? "can't be knocked down now"
                                   : "kept its feet",
                   theta,
                   sign > 0.f ? "to his left" : "to his right");
    }
}

// The leg of `player`'s sweep from `u0` to `u1` of the arc, against the living monsters' lower legs.
void sweepLeg(edict_t* player, ServerSweep& s, float u0, float u1)
{
    float from, to;
    arc(vr_flat_legsweep_leg.value != 0.f ? 1 : 0, from, to);
    const float     sign = to >= from ? 1.f : -1.f;
    const float     t0 = glm::mix(from, to, u0), t1 = glm::mix(from, to, u1);
    const int       steps  = za::max(1, static_cast<int>(za::ceil(za::abs(t1 - t0) / arcStep)));
    const float     radius = za::clamp(vr_flat_legsweep_hit_radius.value, 8.f, 96.f);
    const float     width  = za::clamp(vr_flat_legsweep_hit_width.value, 1.f, 24.f);
    const float     yaw    = player->v.v_angle[1];
    const glm::vec3 org    = geom::vec(player->v.origin);
    const float     z      = player->v.absmin[2] + za::clamp(vr_flat_legsweep_hit_height.value, -8.f, 32.f);
    for (int e = 1; e < qcvm->num_edicts; e++) // (every edict: a sweep is short)
    {
        edict_t*  m     = EDICT_NUM(e);
        const int solid = static_cast<int>(m->v.solid);
        if (m->free || !(static_cast<int>(m->v.flags) & FL_MONSTER) || m->v.health <= 0.f ||
            (solid != SOLID_SLIDEBOX && solid != SOLID_BBOX) || metAlready(s, e))
        {
            continue;
        }
        const glm::vec3 lo = geom::vec(m->v.absmin) - glm::vec3{width}, hi = geom::vec(m->v.absmax) + glm::vec3{width};
        if (z < lo.z || z > m->v.absmin[2] + legShare * (m->v.absmax[2] - m->v.absmin[2]) + width)
        {
            continue;
        }
        for (int k = 0; k <= steps; k++)
        {
            const float     theta = glm::mix(t0, t1, static_cast<float>(k) / steps);
            const glm::vec3 dir   = levelDir(yaw + theta);
            bool            met   = false;
            for (int j = 0; j < legPoints && !met; j++)
            {
                const glm::vec3 p = org + dir * (radius * (0.35f + 0.65f * j / (legPoints - 1)));
                met               = p.x >= lo.x && p.x <= hi.x && p.y >= lo.y && p.y <= hi.y;
            }
            if (met)
            {
                if (s.metCount < maxMet)
                {
                    s.met[s.metCount++] = e;
                }
                if (s.rest > 0.f)
                {
                    // (A leg that meets something costs the rest of the full sweep: the start paid the miss share only.)
                    report.stamina += s.rest;
                    s.paid = progs::staminaEffort(player, s.rest, "a leg sweep");
                    s.rest = 0.f;
                }
                meet(player, m, yaw, theta, sign, s.paid);
                break;
            }
        }
    }
}

// ---- vr_flat_legsweep_test ------------------------------------------------------------------------------------------
// In vrtesthall (god, notarget), crouched (+flatcrouch) the whole time, each sweep asked with the kick key's own command
// (vr_flat_kick_now: the crouched branch): a monster put fresh ahead for every sweep (vr_test_spawn), the sweep's
// contact read from the game's report and the monster watched (knocked down: its vr_knockdown 1; how it fell: its
// ragdoll's head against its feet, box3d::ragdollStance). Series: 1) grunts (the right leg): each swept down, the sweep
// going to his left through their legs and each falling the other way; the damage and the stamina; 2) a grunt with the
// left leg: the sweep to his right; 3) death knights and 4) ogres, seeded (srvrandom): big, each met, some swept down
// and some not (Big Chance); 5) shamblers: met, never down; 6) standing, the kick key kicks (the front kick, no sweep).
// The first sweep as drawn (his own view): the foot near the floor, across the arc, on his view. `shots`: six
// screenshots through the second sweep from his side (vr_flat_orbit), six through the third in his eyes. Each wait is a
// condition; one that never comes in testGiveUp frames is a FAIL "timed out". Ends "flat_legsweep_test: N passed, M failed".

constexpr int testGiveUp  = 900;
constexpr int watchFrames = 90; // the monster watched after its sweep ends (down and fallen within it)
constexpr int bigTries    = 12;
constexpr int settleFrames = 30; // the fresh monster left to come in (its spawn, its drop to the floor) before the sweep
constexpr za::U64 rollSeed = 1201u;

struct Series
{
    int         spawn; // vr_test_spawn's
    float       dist;  // vr_test_spawn_dist
    int         tries;
    int         leg; // vr_flat_legsweep_leg
    const char* name;
};
constexpr Series series[] = {
    {0, 40.f, 3, 1, "grunt"},
    {0, 40.f, 1, 0, "grunt (left leg)"},
    {6, 40.f, bigTries, 1, "death knight"},
    {1, 56.f, bigTries, 1, "ogre"},
    {3, 56.f, 3, 1, "shambler"},
};
constexpr int seriesCount = static_cast<int>(sizeof(series) / sizeof(series[0]));

enum class Stage
{
    Wait,
    Spawn,
    Settle,
    Sweep,
    Watch,
    Miss,
    Dummy,
    Gate,
    Done
};

struct SeriesResult
{
    int contacts{0}, downs{0}, tierOk{0}, alongOk{0}, fellOk{0}, chanceOk{0};
    int wounds{0}; // kicks: the wound events the sweeps' hits sent (a blunt hit: none)
};

struct SweepTest
{
    bool  on{false};
    bool  shots{false};
    Stage stage{Stage::Wait};
    int   series{0};
    int   trial{0};
    int   frames{0};
    int   total{0};
    int   monster{0};
    bool  spawned{false};
    int   sweepsWas{0}, contactsWas{0};
    bool  down{false};
    bool  frontKicked{false}; // the front kick started by a crouched press (it shouldn't)
    float healthWas{0.f};
    float healthLost{-1.f};   // the first grunt's (the sweep's damage and its fall's)
    float shamblerLost{-1.f}; // the first shambler's (the sweep's damage alone: it stands)
    float stamina{0.f};       // the first grunt's sweep, all of it (met)
    float kickStamina{0.f};
    int   swooshWas{0}; // the game's swooshes before the sweep asked
    int   swooshHit{0}; // ... the first grunt's sweep's
    // The sweep at nothing (Stage::Miss): its swooshes, its stamina, the view through it.
    int   missStep{0};
    int   missSweepsWas{0}, missSwooshWas{0}, missMissedWas{0}, missContactsWas{0};
    int   missSwooshes{0}, missMissed{0}, missContacts{0};
    float missCost{-1.f};
    float yawLead{0.f}, rollLead{0.f}; // the view's yaw and roll through it, times the sweep's way (the most with it)
    float rollMost{0.f};               // ... the roll, the most with it (negative: the way the foot sweeps)
    float afterAngle{1e9f};            // the view's angles once it is over (all 0)
    Sweep drawn;
    // The training dummy (Stage::Dummy): swept free, then anchored.
    int            dummyStep{0};
    int            dummy{0};
    float          anchoredWas{0.f};
    glm::vec3      dummyAt{0.f};
    float          dummyHpWas{0.f};
    bool           dummyMet[2]{}, dummyDown[2]{}, dummyUp{false};
    float          dummyResult[2]{0.f, 0.f}, dummyLost[2]{-1.f, -1.f};
    int            gate{0};
    bool           gateKick{false}, gateSweep{false};
    int            shot{0};
    float          knockdownWas{1.f};
    SeriesResult   results[seriesCount];
    testkit::Tally tally;
};
SweepTest test; // seat-shared: a test's own (one at a time)

void testCheck(bool ok, const char* what)
{
    if (test.tally.check(ok, "flat_legsweep_test", what))
    {
        Con_Printf("flat_legsweep_test: PASS %s\n", what);
    }
}

[[nodiscard]] edict_t* liveMonster(int n)
{
    if (n <= 0 || n >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(n);
    return !e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f ? e : nullptr;
}

[[nodiscard]] int findMonster(const edict_t* p)
{
    int   best  = 0;
    float bestD = 160.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        if (const edict_t* e = liveMonster(i))
        {
            if (const float d = glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin)); d < bestD)
            {
                bestD = d;
                best  = i;
            }
        }
    }
    return best;
}

void testEnd()
{
    SweepTest& t = test;
    for (int i = 0; i < seriesCount; i++)
    {
        const SeriesResult& r = t.results[i];
        Con_Printf(
            "flat_legsweep_test: %s: %d tries, met %d, down %d, tier right %d, sweep's way right %d, fell against it %d, "
            "chance right %d\n",
            series[i].name,
            series[i].tries,
            r.contacts,
            r.downs,
            r.tierOk,
            r.alongOk,
            r.fellOk,
            r.chanceOk);
    }
    const SeriesResult& g  = t.results[0];
    const int           gn = series[0].tries;
    testCheck(g.contacts == gn && g.downs == gn && g.tierOk == gn, "every grunt swept is knocked down (a normal humanoid)");
    testCheck(g.alongOk == gn, "the right leg's sweep goes through the grunts' legs to his left");
    testCheck(g.fellOk == gn, "each grunt falls the other way from the sweep (its feet along it, its top against it)");
    const SeriesResult& l = t.results[1];
    testCheck(l.contacts == 1 && l.downs == 1 && l.alongOk == 1 && l.fellOk == 1,
              "the left leg's sweep goes to his right and the grunt falls the other way");
    const float damage = za::clamp(vr_flat_legsweep_damage.value, 0.f, 50.f);
    Con_Printf("flat_legsweep_test: damage %.1f (the shambler lost %.1f, the grunt %.1f with its fall); stamina sweep %.1f, front kick %.1f\n",
               damage,
               t.shamblerLost,
               t.healthLost,
               t.stamina,
               t.kickStamina);
    testCheck(t.shamblerLost > 0.f && t.shamblerLost <= 2.f * damage + 0.01f && damage <= 5.f && t.healthLost > 0.f &&
                  t.healthLost < 15.f,
              "the sweep deals its small damage (Game: Damage; a grunt's fall adds its own)");
    testCheck(vr_shove_stamina.value == 0.f ||
                  (t.stamina > t.kickStamina && za::abs(t.stamina - t.kickStamina * vr_flat_legsweep_stamina.value) < 0.01f),
              "the sweep costs Game: Stamina (1.5) times the front kick's stamina");
    for (int i : {2, 3})
    {
        const SeriesResult& b = t.results[i];
        testCheck(b.contacts == bigTries && b.tierOk == bigTries && b.chanceOk == bigTries,
                  va("every %s met is big, at the big chance (%.2f)",
                     series[i].name,
                     vr_flat_legsweep_chance.value * vr_flat_legsweep_big_chance.value));
        testCheck(b.downs >= 1 && b.downs < bigTries,
                  va("%s: some swept down, some keep their feet (%d of %d)", series[i].name, b.downs, bigTries));
    }
    const SeriesResult& s = t.results[4];
    testCheck(s.contacts == series[4].tries && s.downs == 0 && s.tierOk == series[4].tries,
              "shamblers are met and never swept down");
    // kicks (his words 2026-12-03: the leg sweep "should be considered like blunt hits that don't cause bleeding").
    int wounds = 0, contacts = 0;
    for (int i = 0; i < seriesCount; i++)
    {
        wounds += t.results[i].wounds;
        contacts += t.results[i].contacts;
    }
    Con_Printf("flat_legsweep_test: %d sweeps met their monsters, %d wound events sent by their hits\n", contacts, wounds);
    testCheck(contacts > 0 && wounds == 0, "the sweep is a blunt hit: no wound, no bleeding on what it meets");
    Con_Printf(
        "flat_legsweep_test: the training dummy: free: %s, %s (result %.0f), lost %.1f, %s; anchored: %s, %s (result %.0f), "
        "lost %.1f\n",
        t.dummyMet[0] ? "met" : "MISSED",
        t.dummyDown[0] ? "knocked down" : "standing",
        t.dummyResult[0],
        t.dummyLost[0],
        t.dummyUp ? "got back up" : "NOT back up",
        t.dummyMet[1] ? "met" : "MISSED",
        t.dummyDown[1] ? "knocked down" : "standing",
        t.dummyResult[1],
        t.dummyLost[1]);
    testCheck(t.dummyMet[0] && t.dummyDown[0] && t.dummyResult[0] == 1.f && t.dummyLost[0] > 0.f,
              "the training dummy is swept down and hurt like a grunt (vr_dummy_anchored 0)");
    testCheck(t.dummyUp, "the swept dummy gets back up, still the training dummy");
    testCheck(t.dummyMet[1] && !t.dummyDown[1] && t.dummyResult[1] == 2.f && t.dummyLost[1] > 0.f,
              "anchored (vr_dummy_anchored 1), the dummy stands, \"swept\", and takes the sweep's damage (its flinch)");
    testCheck(!t.frontKicked, "crouched, the kick key never starts the front kick");
    testCheck(t.gateKick && !t.gateSweep, "standing, the kick key kicks (the front kick, no sweep)");
    // The first sweep as drawn (his own view).
    const Sweep& d = t.drawn;
    float        from, to;
    arc(1, from, to);
    Con_Printf(
        "flat_legsweep_test: drawn: foot %.1f..%.1f over his feet, angles %.0f..%.0f (arc %.0f..%.0f), reach %.1f (Hit Radius %.0f), "
        "longest bone x%.3f, foot on screen %s %.2f %.2f (view pitch %.1f, fov_y %.1f, eye %.1f over the foot)\n",
        d.footLow,
        d.footHigh,
        d.angMin,
        d.angMax,
        from,
        to,
        d.reach,
        vr_flat_legsweep_hit_radius.value,
        d.stretchMax,
        d.footSeen ? "at" : "unseen",
        d.footX,
        d.footY,
        d.viewPitch,
        d.fovY,
        d.eyeUp);
    testCheck(d.footHigh > -1e8f && d.footHigh < 14.f,
              "the sweeping foot stays near the floor (under 14 units over his feet)");
    testCheck(d.angMin <= from + 6.f && d.angMax >= to - 6.f, "the drawn foot sweeps across the whole arc");
    testCheck(za::abs(d.reach - vr_flat_legsweep_hit_radius.value) < 10.f,
              "the game's Hit Radius matches the drawn foot's reach (within 10)");
    testCheck(d.stretchMax > 0.f && d.stretchMax <= za::clamp(vr_flat_legsweep_stretch.value, 1.f, 1.5f) + 0.005f,
              "no leg bone longer than the stretch limit");
    // (kickmelee2: on screen only with the view following the body down, Camera: Follow 1 as first tuned; his promoted 0.25
    // pitches and drops the view less, the foot then just under the screen's edge, -1.33 seen: in front and low is the check.)
    const bool onScreen = vr_flat_legsweep_cam_follow.value < 1.f || d.footY > -1.1f;
    testCheck(d.footSeen && d.footY < 0.f && onScreen && za::abs(d.footX) < 1.f,
              "halfway through, the foot is ahead of his view, low in front of him");
    Cbuf_AddText(va("-flatcrouch; vr_knockdown %g; vr_flat_legsweep_leg 1; vr_flat_orbit\n", t.knockdownWas));
    t.tally.verdict("flat_legsweep_test");
    t.on = false;
}

void testShots()
{
    SweepTest&   t = test;
    const Sweep& s = st();
    if (!t.shots || t.series != 0 || (t.trial != 1 && t.trial != 2) || !s.running)
    {
        return;
    }
    const Times w = times();
    const float at[] =
        {w.out * 0.5f, w.out, w.out + w.sweep / 3.f, w.out + w.sweep * 2.f / 3.f, w.sweepEnd(), w.backStart() + w.back * 0.5f};
    const float since = static_cast<float>(vr_gametime - s.at);
    while (t.shot < static_cast<int>(sizeof(at) / sizeof(at[0])) && since >= at[t.shot])
    {
        Cbuf_AddText("screenshot\n");
        t.shot++;
    }
}

// 6) Standing, the kick key kicks.
void gateStep(SweepTest& t)
{
    switch (t.gate)
    {
        case 0:
            Cbuf_AddText("-flatcrouch\n");
            t.gate++;
            t.frames = 0;
            return;
        case 1:
            if (flatplay::crouchRatio() < 0.05f && !busy() && !flatkick::busy())
            {
                t.sweepsWas = st().sweeps;
                Cbuf_AddText("vr_flat_kick_now\n");
                t.gate++;
                t.frames = 0;
                return;
            }
            break;
        case 2:
            if (t.frames >= 3)
            {
                t.gateKick  = flatkick::busy();
                t.gateSweep = st().sweeps != t.sweepsWas || busy();
                t.gate++;
                t.frames = 0;
            }
            return;
        case 3:
            if (!flatkick::busy())
            {
                t.stage = Stage::Done;
                return;
            }
            break;
        default:
            t.stage = Stage::Done;
            return;
    }
    if (t.frames > testGiveUp)
    {
        testCheck(false, va("timed out (the standing kick's step %d)", t.gate));
        t.stage = Stage::Done;
    }
}

// The try's verdict (the monster watched through its sweep).
void judge(SweepTest& t, const edict_t* p)
{
    const GameReport& r        = report;
    const Series&     sp       = series[t.series];
    SeriesResult&     res      = t.results[t.series];
    const bool        met      = r.contacts > t.contactsWas && r.last == t.monster;
    const int         wantTier = t.series <= 1 ? 1 : t.series <= 3 ? 2 : 0;
    const float wantChance = wantTier == 0
                                 ? 0.f
                                 : za::clamp(vr_flat_legsweep_chance.value, 0.f, 1.f) *
                                       (wantTier == 2 ? za::clamp(vr_flat_legsweep_big_chance.value, 0.f, 1.f) : 1.f);
    const float yaw        = glm::radians(p->v.v_angle[1]);
    const glm::vec3 left{-za::sin(yaw), za::cos(yaw), 0.f};
    const float     way   = glm::dot(r.along, left);
    bool            fell  = false;
    float           lying = 0.f;
    glm::vec3       pelvis, head, feet;
    if (t.down && box3d::ragdollStance(t.monster, pelvis, head, feet))
    {
        const glm::vec3 d = head - feet;
        lying             = glm::dot(glm::vec3{d.x, d.y, 0.f}, r.along);
        fell              = lying < -4.f;
    }
    if (met)
    {
        res.contacts++;
        res.tierOk += r.tier == wantTier ? 1 : 0;
        res.chanceOk += za::abs(r.chance - wantChance) < 0.001f ? 1 : 0;
        res.alongOk += (sp.leg == 1 ? way > 0.5f : way < -0.5f) ? 1 : 0;
        res.wounds += r.wounds;
    }
    res.downs += t.down ? 1 : 0;
    res.fellOk += fell ? 1 : 0;
    Con_Printf("flat_legsweep_test: %s %d: %s, tier %d, chance %.2f, foot at %.0f deg, sweep's way %.2f to his left, %s%s\n",
               sp.name,
               t.trial,
               met ? "met" : "MISSED",
               r.tier,
               r.chance,
               r.angle,
               way,
               t.down ? "knocked down" : "standing",
               t.down ? va(", fell %.1f along the sweep (head from feet)", lying) : "");
    if (!met)
    {
        const edict_t*  m = t.monster > 0 && t.monster < qcvm->num_edicts ? EDICT_NUM(t.monster) : nullptr;
        const glm::vec3 d = m ? geom::vec(m->v.origin) - geom::vec(p->v.origin) : glm::vec3{0.f};
        Con_Printf("flat_legsweep_test: missed: the test's %d at %.1f ahead, %.1f left, %.1f up (solid %d); the last met %d, %d met in all\n",
                   t.monster,
                   glm::dot(d, glm::vec3{za::cos(yaw), za::sin(yaw), 0.f}),
                   glm::dot(d, left),
                   d.z,
                   m ? static_cast<int>(m->v.solid) : -1,
                   r.last,
                   r.contacts - t.contactsWas);
    }
}

// 7) A sweep at nothing (his words 2026-12-01: "a swoosh sound even if not hit; stamina lower if nothing is hit"; "some camera
// movement in the same direction as the sweep"): the game's swoosh played, the stamina the miss share (Blows: Miss Stamina)
// of the full sweep's, no monster met, and the view's yaw and roll going the sweep's way through it and back to rest.
void missStep(SweepTest& t, const edict_t* p)
{
    switch (t.missStep)
    {
        case 0:
            if (t.frames == 1)
            {
                Cbuf_AddText("vr_test_kill 1; vr_stamina_set 1; vr_flat_legsweep_leg 1\n");
            }
            else if (t.frames % 30 == 15)
            {
                Cbuf_AddText("vr_test_kill 1\n");
            }
            if (t.frames > settleFrames && findMonster(p) == 0 && flatplay::crouchRatio() > 0.5f && !busy() &&
                !flatkick::busy())
            {
                t.missSweepsWas   = report.sweeps;
                t.missSwooshWas   = report.swooshes;
                t.missMissedWas   = report.missed;
                t.missContactsWas = report.contacts;
                t.missStep        = 1;
                t.frames          = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (nothing to clear for the miss)");
                t.stage = Stage::Done;
            }
            break;
        case 1:
        case 2:
        {
            glm::vec3 angles{0.f}, shift{0.f};
            view(p->v.v_angle[1], angles, shift);
            // (The leg 1 sweep goes to his left: sign +1; yaw is left positive, Quake's roll positive to the right.)
            t.yawLead  = za::max(t.yawLead, angles.y);
            t.rollMost = za::min(t.rollMost, angles.z);
            if (t.missStep == 1)
            {
                if (report.sweeps != t.missSweepsWas)
                {
                    t.missCost = report.stamina;
                    t.missStep = 2;
                    t.frames   = 0;
                }
                else if (t.frames > testGiveUp)
                {
                    testCheck(false, "timed out (the miss sweep never started)");
                    t.stage = Stage::Done;
                }
                else
                {
                    Cbuf_AddText("vr_flat_kick_now\n");
                }
                break;
            }
            if (t.frames >= watchFrames && !busy())
            {
                t.missSwooshes = report.swooshes - t.missSwooshWas;
                t.missMissed   = report.missed - t.missMissedWas;
                t.missContacts = report.contacts - t.missContactsWas;
                glm::vec3 a{0.f}, s{0.f};
                view(p->v.v_angle[1], a, s);
                t.afterAngle     = za::max(za::abs(a.x), za::max(za::abs(a.y), za::abs(a.z)));
                const float full = vr_shove_stamina_cost_2h.value * za::max(0.f, vr_flat_kick_stamina.value) *
                                   za::clamp(vr_flat_legsweep_stamina.value, 0.f, 5.f);
                const float want = full * za::clamp(vr_flat_blow_miss_stamina.value, 0.f, 1.f);
                Con_Printf(
                    "flat_legsweep_test: a sweep at nothing: swooshes %d (a hit's %d), met %d, missed %d, stamina %.2f (want %.2f of the full %.2f), "
                    "view yaw most to his left %.2f, roll most %.2f, at rest after %.3f\n",
                    t.missSwooshes,
                    t.swooshHit,
                    t.missContacts,
                    t.missMissed,
                    t.missCost,
                    want,
                    full,
                    t.yawLead,
                    t.rollMost,
                    t.afterAngle);
                testCheck(t.missSwooshes == 1 && t.swooshHit == 1, "a sweep makes its swoosh whether it hits or misses");
                testCheck(t.missContacts == 0 && t.missMissed == 1, "the sweep at nothing met nothing");
                testCheck(vr_shove_stamina.value == 0.f ||
                              (t.missCost > 0.f && za::abs(t.missCost - want) < 0.01f && t.missCost < t.stamina),
                          "a miss costs Blows: Miss Stamina of the full sweep's stamina, less than a hit");
                testCheck(vr_flat_legsweep_cam_follow.value <= 0.f || vr_flat_legsweep_cam_yaw.value <= 0.f ||
                              (t.yawLead > 1.f && (vr_flat_legsweep_cam_roll.value <= 0.f || t.rollMost < -0.5f)),
                          "the view turns and rolls the sweep's way (to his left for the right leg) through it");
                testCheck(t.afterAngle < 0.01f, "the view settles back to rest once the sweep is over");
                t.stage     = Stage::Dummy;
                t.dummyStep = 0;
                t.frames    = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (the miss sweep never ended)");
                t.stage = Stage::Done;
            }
            break;
        }
        default:
            break;
    }
}

[[nodiscard]] float edictField(const edict_t* m, const char* name, float none)
{
    const eval_t* v = m && !m->free ? GetEdictFieldValueByName(const_cast<edict_t*>(m), name) : nullptr;
    return v ? v->_float : none;
}

// 8) The training dummy (sweepdummy, his words 2026-12-01: "Leg sweep (crouch+kick) doesn't seem to work on the training
// dummy"): vrtesthall's dummy, him put 40 ahead of it and facing it, crouched. Free (vr_dummy_anchored 0) it is met, swept
// down (the game's 1) and hurt (its board's health), and gets back up still the training dummy; anchored (1) it is met and
// stands ("swept", the game's 2), hurt all the same (its flinch, its hit sound). vr_dummy_anchored is put back after.
void dummyStep(SweepTest& t, const edict_t* p)
{
    if (!p) // (no local player: the map changed under the test)
    {
        return;
    }
    const edict_t* m    = t.dummy > 0 && t.dummy < qcvm->num_edicts ? EDICT_NUM(t.dummy) : nullptr;
    const int      pass = t.dummyStep >= 5 ? 1 : 0;
    const auto     next = [&t](int step)
    {
        t.dummyStep = step;
        t.frames    = 0;
    };
    const auto place = [&t, p](const edict_t* d, float anchored)
    {
        const float     yaw = d->v.angles[1];
        const glm::vec3 fwd = levelDir(yaw);
        t.dummyAt           = geom::vec(d->v.origin) + fwd * 40.f;
        t.dummyAt.z         = p->v.origin[2];
        Cbuf_AddText(va("vr_dummy_anchored %g; vr_stamina_set 1; vr_flat_legsweep_leg 1; setpos %g %g %g 0 %g 0\n",
                        anchored,
                        t.dummyAt.x,
                        t.dummyAt.y,
                        t.dummyAt.z,
                        yaw + 180.f));
    };
    const auto end = [&t](const char* failed)
    {
        if (failed)
        {
            testCheck(false, failed);
        }
        Cbuf_AddText(va("vr_dummy_anchored %g\n", t.anchoredWas));
        t.stage  = Stage::Gate;
        t.gate   = 0;
        t.frames = 0;
    };
    switch (t.dummyStep)
    {
        case 0:
            for (int i = 1; i < qcvm->num_edicts && !t.dummy; i++)
            {
                if (const edict_t* e = liveMonster(i); e && edictField(e, "vr_dummy_kind", 0.f) > 0.f)
                {
                    t.dummy = i;
                }
            }
            if (!t.dummy)
            {
                end("the map has a training dummy (vrtesthall's)");
                return;
            }
            t.anchoredWas = vr_dummy_anchored.value;
            place(EDICT_NUM(t.dummy), 0.f);
            next(1);
            return;
        case 1:
        case 5:
        {
            const glm::vec3 d = geom::vec(p->v.origin) - t.dummyAt;
            if (m && t.frames >= settleFrames && glm::length(glm::vec2{d.x, d.y}) < 2.f &&
                flatplay::crouchRatio() > 0.5f && !busy() && !flatkick::busy())
            {
                t.dummyHpWas  = edictField(m, "vr_dummy_hp", m->v.health);
                t.sweepsWas   = report.sweeps;
                t.contactsWas = report.contacts;
                next(t.dummyStep + 1);
                return;
            }
            break;
        }
        case 2:
        case 6:
            if (report.sweeps != t.sweepsWas)
            {
                next(t.dummyStep + 1);
                return;
            }
            Cbuf_AddText("vr_flat_kick_now\n"); // (asked again each frame until it takes)
            break;
        case 3:
        case 7:
            t.dummyDown[pass] = t.dummyDown[pass] || edictField(m, "vr_knockdown", 0.f) == 1.f;
            if (t.frames >= watchFrames && !busy())
            {
                t.dummyMet[pass]    = report.contacts > t.contactsWas && report.last == t.dummy;
                t.dummyResult[pass] = report.result;
                t.dummyLost[pass]   = m && !m->free ? t.dummyHpWas - edictField(m, "vr_dummy_hp", m->v.health) : -1.f;
                if (pass == 0)
                {
                    next(4);
                }
                else
                {
                    end(nullptr);
                }
                return;
            }
            break;
        case 4:
            // (Its get-up: back on its feet, still the training dummy; then anchored, him put before it again.)
            if (m && !m->free && edictField(m, "vr_knockdown", 1.f) == 0.f && edictField(m, "vr_dummy_kind", 0.f) > 0.f)
            {
                t.dummyUp = true;
                place(m, 1.f);
                next(5);
                return;
            }
            if (t.frames > 2 * testGiveUp)
            {
                end("timed out (the swept dummy never got up)");
            }
            return;
        default:
            end(nullptr);
            return;
    }
    if (t.frames > testGiveUp)
    {
        end(va("timed out (the training dummy's step %d)", t.dummyStep));
    }
}

[[nodiscard]] bool testStep(SweepTest& t)
{
    const progs::ServerVm vm;
    const edict_t*        p = progs::localPlayer();
    t.frames++;
    switch (t.stage)
    {
        case Stage::Wait:
            if (p)
            {
                Cbuf_AddText("vr_knockdown 1; +flatcrouch\n");
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        case Stage::Spawn:
        {
            const Series& sp = series[t.series];
            if (t.frames == 1)
            {
                t.spawned = false;
                if (t.monster > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.monster));
                    t.monster = 0;
                }
            }
            if (!t.spawned && t.frames % 30 == 15)
            {
                Cbuf_AddText("vr_test_kill 1\n");
            }
            else if (!t.spawned && t.frames > 2 && findMonster(p) == 0)
            {
                t.spawned = true;
                Cbuf_AddText(va("vr_test_spawn %d; vr_test_spawn_dist %g; impulse 241\n", sp.spawn, sp.dist));
            }
            else if (t.spawned && (t.monster = findMonster(p)) > 0)
            {
                Cbuf_AddText(va("vr_stamina_set 1; vr_flat_legsweep_leg %d\n", sp.leg));
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, va("timed out (no %s ahead)", sp.name));
                t.stage = Stage::Done;
            }
            break;
        }
        case Stage::Settle:
            if (const edict_t* m = liveMonster(t.monster);
                t.frames == settleFrames && m &&
                glm::length(geom::vec(m->v.origin) - geom::vec(p->v.origin)) > series[t.series].dist + 2.f)
            {
                // (Put farther than asked: the spawn found its place taken. Another one, where it was asked for.)
                Con_Printf("flat_legsweep_test: %s %d put %.0f away (asked %.0f): another\n",
                           series[t.series].name,
                           t.trial,
                           glm::length(geom::vec(m->v.origin) - geom::vec(p->v.origin)),
                           series[t.series].dist);
                t.stage  = Stage::Spawn;
                t.frames = 0;
                break;
            }
            if (t.frames >= settleFrames && flatplay::crouchRatio() > 0.5f && !busy() && !flatkick::busy())
            {
                if (const edict_t* m = liveMonster(t.monster))
                {
                    t.healthWas = m->v.health;
                }
                t.sweepsWas   = report.sweeps;
                t.swooshWas   = report.swooshes;
                t.contactsWas = report.contacts;
                t.down        = false;
                if (t.shots && t.series == 0 && t.trial >= 1)
                {
                    Cbuf_AddText(t.trial == 1 ? "vr_flat_orbit 90 80 6\n" : "vr_flat_orbit\n");
                    t.shot = 0;
                }
                if (t.series == 2 && t.trial == 0)
                {
                    srvrandom::seedNow(rollSeed); // (the big ones' draws the same every run)
                }
                t.stage  = Stage::Sweep;
                t.frames = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (crouching, settling)");
                t.stage = Stage::Done;
            }
            break;
        case Stage::Sweep:
            t.frontKicked = t.frontKicked || flatkick::busy();
            if (report.sweeps != t.sweepsWas)
            {
                if (t.series == 0 && t.trial == 0)
                {
                    t.swooshHit = report.swooshes - t.swooshWas;
                }
                if (const edict_t* m = liveMonster(t.monster); m && vr_flatplay_debug.value)
                {
                    Con_Printf("flat_legsweep_test: the sweep starts: the %s %.1f away, his yaw %.0f, its origin %.0f %.0f\n",
                               series[t.series].name,
                               glm::length(geom::vec(m->v.origin) - geom::vec(p->v.origin)),
                               p->v.v_angle[1],
                               m->v.origin[0],
                               m->v.origin[1]);
                }
                t.stage  = Stage::Watch;
                t.frames = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (the sweep never started)");
                t.stage = Stage::Done;
            }
            else
            {
                Cbuf_AddText("vr_flat_kick_now\n"); // (asked again each frame until it takes)
            }
            break;
        case Stage::Watch:
        {
            const edict_t* m = t.monster > 0 && t.monster < qcvm->num_edicts ? EDICT_NUM(t.monster) : nullptr;
            if (m && !m->free)
            {
                if (const eval_t* kd = GetEdictFieldValueByName(const_cast<edict_t*>(m), "vr_knockdown");
                    kd && kd->_float == 1.f)
                {
                    t.down = true;
                }
            }
            if (t.frames >= watchFrames && !busy())
            {
                if (t.series == 0 && t.trial == 0)
                {
                    t.drawn = st();
                    t.stamina = report.stamina; // (the full sweep: the miss share at its start, the rest at its contact)
                    t.healthLost = m && !m->free ? t.healthWas - m->v.health : -1.f;
                }
                if (t.series == 4 && t.trial == 0)
                {
                    t.shamblerLost = m && !m->free ? t.healthWas - m->v.health : -1.f;
                }
                judge(t, p);
                if (++t.trial >= series[t.series].tries)
                {
                    t.trial = 0;
                    if (t.series == 0 && t.shots)
                    {
                        Cbuf_AddText("vr_flat_orbit\n");
                    }
                    if (++t.series >= seriesCount)
                    {
                        Cbuf_AddText(va("vr_test_remove %d\n", t.monster));
                        t.monster = 0;
                        t.stage   = Stage::Miss;
                        t.frames  = 0;
                        break;
                    }
                }
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (the sweep never ended)");
                t.stage = Stage::Done;
            }
            break;
        }
        case Stage::Miss:
            missStep(t, p);
            break;
        case Stage::Dummy:
            dummyStep(t, p);
            break;
        case Stage::Gate:
            gateStep(t);
            break;
        case Stage::Done:
            break;
    }
    return t.stage == Stage::Done;
}

void testFrame()
{
    SweepTest& t = test;
    if (!t.on)
    {
        return;
    }
    if (++t.total > testGiveUp * 20)
    {
        testCheck(false, "timed out (the whole test)");
        testEnd();
        return;
    }
    if (sv.active && cls.signon == SIGNONS && testStep(t))
    {
        testEnd();
    }
}

void flatlegsweepTest_f()
{
    test              = SweepTest{};
    test.on           = true;
    test.shots        = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    test.knockdownWas = vr_knockdown.value;
    // (The front kick's stamina, as the game asks it: the two-handed shove's times Front Kick: Game: Stamina.)
    test.kickStamina = vr_shove_stamina_cost_2h.value * za::max(0.f, vr_flat_kick_stamina.value);
    Con_Printf("flat_legsweep_test: started\n");
}

void now_f()
{
    press("vr_flat_legsweep_now");
}

void flatlegsweepReport_f()
{
    const Sweep& s = st();
    const Phase  p = phase();
    Con_Printf("flatlegsweep: running %d sent %d sweeps %d refused %d leg %d; phase leg %.2f foot %.0f deg body %.2f\n",
               s.running ? 1 : 0,
               s.sent ? 1 : 0,
               s.sweeps,
               s.refused,
               s.side,
               p.w,
               p.theta,
               p.body);
    Con_Printf(
        "flatlegsweep: drawn: foot %.1f..%.1f over his feet, angles %.0f..%.0f, reach %.1f, longest bone x%.3f, foot on screen %s "
        "%.2f %.2f\n",
        s.footLow < 1e8f ? s.footLow : 0.f,
        s.footHigh > -1e8f ? s.footHigh : 0.f,
        s.angMin < 1e8f ? s.angMin : 0.f,
        s.angMax > -1e8f ? s.angMax : 0.f,
        s.reach,
        s.stretchMax,
        s.footSeen ? "at" : "unseen",
        s.footX,
        s.footY);
    const GameReport& r = report;
    Con_Printf(
        "flatlegsweep: game sweeps %d stamina %.1f (paid %.2f) met %d down %d; last %d: tier %d, %.0f kg, chance %.2f, damage %.1f, "
        "result %g, foot at %.0f deg\n",
        r.sweeps,
        r.stamina,
        r.paid,
        r.contacts,
        r.downs,
        r.last,
        r.tier,
        r.mass,
        r.chance,
        r.damage,
        r.result,
        r.angle);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_flat_legsweep_now", now_f);                   // a sweep, the console's way (crouched or not)
    Cmd_AddCommand("vr_flat_legsweep_report", flatlegsweepReport_f); // Debug > Reports
    Cmd_AddCommand("vr_flat_legsweep_test", flatlegsweepTest_f);     // Debug > Tests
}

bool wanted()
{
    return vr_flat_legsweep_enable.value != 0.f &&
           (flatplay::crouchHeld() || flatplay::crouchRatio() > 0.5f || st().running);
}

void press(const char* from)
{
    Sweep& s = st();
    if (vr_flat_legsweep_enable.value == 0.f || !flatplay::active())
    {
        return;
    }
    if (const char* why = blocked())
    {
        s.refused++;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatlegsweep (%s): not while %s\n", from, why);
        }
        return;
    }
    if (s.running || flatkick::busy() || vr_gametime < s.ready)
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatlegsweep (%s): %s\n",
                       from,
                       s.running          ? "one runs"
                       : flatkick::busy() ? "a front kick runs"
                                          : "cooling down");
        }
        return;
    }
    const Times w = times();
    s.running     = true;
    s.sent        = false;
    s.at          = vr_gametime;
    s.ready       = vr_gametime + za::max(za::clamp(vr_flat_legsweep_cooldown.value, 0.f, 5.f), w.total());
    s.side        = vr_flat_legsweep_leg.value != 0.f ? 1 : 0;
    s.sweeps++;
    s.footLow    = 1e9f;
    s.footHigh   = -1e9f;
    s.angMin     = 1e9f;
    s.angMax     = -1e9f;
    s.reach      = 0.f;
    s.stretchMax = 0.f;
    s.footSeen   = false;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatlegsweep (%s): the %s leg\n", from, s.side ? "right" : "left");
    }
}

void frame(bool on)
{
    testFrame();
    Sweep& s = st();
    if (!on)
    {
        s.running = false;
        return;
    }
    testShots();
    if (!s.running)
    {
        return;
    }
    const Times w = times();
    const float t = static_cast<float>(vr_gametime - s.at);
    if (!s.sent && t >= w.out)
    {
        s.sent = true;
        Cbuf_InsertText(va("impulse %d\n", impulse)); // (the game's gameStart: weapons.cpp's impulses)
    }
    if (t >= w.total())
    {
        s.running = false;
    }
}

bool busy()
{
    return st().running;
}

bool action(bodyaction::State& out)
{
    const Sweep& s = seatSweep();
    if (!s.running)
    {
        return false;
    }
    out.kind  = bodyaction::Sweep;
    out.flags = s.side ? bodyaction::flagRight : 0;
    out.since = static_cast<float>(vr_gametime - s.at);
    return true;
}

void apply(hands::State& s)
{
    const Phase p = phase();
    if (p.body <= 0.f)
    {
        return;
    }
    const glm::vec3 fwd = levelDir(cl.viewangles[YAW]);
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    // (Down towards the floor and a little forward, for balance; swung to the side away from the foot.)
    const float down  = p.body * za::clamp(vr_flat_legsweep_hands_down.value, -24.f, 24.f);
    const float ahead = p.body * za::clamp(vr_flat_legsweep_hands_fwd.value, -24.f, 24.f);
    const float swing = -p.body * za::sin(glm::radians(p.theta)) *
                        za::clamp(vr_flat_legsweep_hands_swing.value, -24.f, 24.f);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        s.pos[h] += fwd * ahead - up * down + left * swing;
    }
}

bool leg(int              side,
         const glm::vec3& hip,
         float            thigh,
         float            shin,
         const glm::vec3& fwd,
         const glm::vec3& left,
         glm::vec3&       target,
         glm::vec3&       kneeDir,
         float&           stretch)
{
    const Sweep& s      = st();
    const Phase  p      = phase();
    const float  length = thigh + shin;
    if (!s.running || p.w <= 0.f || length < 1.f)
    {
        return false;
    }
    if (side != s.side)
    {
        // The other leg takes the weight: its foot back under the body and out to its own side.
        target += (-fwd * za::clamp(vr_flat_legsweep_support_back.value, -16.f, 16.f) +
                   (side == 0 ? left : -left) * za::clamp(vr_flat_legsweep_support_out.value, -16.f, 16.f)) *
                  p.body;
        return false;
    }
    // Out on the arc: the foot vr_flat_legsweep_height over the floor (the planted foot's height: crouched, on it), the leg
    // reaching vr_flat_legsweep_reach of its length (stretched within vr_flat_legsweep_stretch), at the foot's angle.
    const float most = za::clamp(vr_flat_legsweep_stretch.value, 1.f, 1.5f);
    const float r    = length * za::min(za::clamp(vr_flat_legsweep_reach.value, 0.5f, 1.5f), most * straightShare);
    const float dz = za::clamp(target.z + za::clamp(vr_flat_legsweep_height.value, -4.f, 24.f) - hip.z, -0.95f * r, 0.5f * r);
    const float     th  = glm::radians(p.theta);
    const glm::vec3 dir = fwd * za::cos(th) + left * za::sin(th);
    const glm::vec3 out = hip + dir * za::sqrt(za::max(0.f, r * r - dz * dz)) + up * dz;
    target              = glm::mix(target, out, p.w);
    const float kneeUp  = za::clamp(vr_flat_legsweep_knee_up.value, 0.f, 1.f);
    kneeDir = glm::normalize(glm::mix(kneeDir, glm::normalize(up * kneeUp + dir * (1.f - kneeUp) + up * 1e-3f), p.w));
    stretch = za::clamp(glm::length(target - hip) / (length * straightShare), 1.f, most);
    return true;
}

void legPosed(int side, const glm::vec3& hip, const glm::vec3& knee, const glm::vec3& foot, float thigh, float shin)
{
    Sweep& s = st();
    if (!s.running || side != s.side || thigh < 1e-3f || shin < 1e-3f)
    {
        return;
    }
    const Times w = times();
    const float t = static_cast<float>(vr_gametime - s.at);
    s.stretchMax  = za::max(s.stretchMax, za::max(glm::distance(hip, knee) / thigh, glm::distance(knee, foot) / shin));
    if (t < w.out || t > w.sweepEnd())
    {
        return;
    }
    // Through the sweep: the foot's height over his feet, its angle from his facing, its reach from his middle.
    const entity_t* me = cl.viewentity > 0 && cl.viewentity < cl_max_edicts ? &cl_entities[cl.viewentity] : nullptr;
    if (!me)
    {
        return;
    }
    const glm::vec3 org   = geom::vec(me->origin);
    const float     feetZ = org.z - 24.f; // (the player's box bottom: Quake's hull)
    s.footLow             = za::min(s.footLow, foot.z - feetZ);
    s.footHigh            = za::max(s.footHigh, foot.z - feetZ);
    const glm::vec3 d{foot.x - org.x, foot.y - org.y, 0.f};
    const glm::vec3 fwd = levelDir(cl.viewangles[YAW]);
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const float     ang = glm::degrees(za::atan2(glm::dot(d, left), glm::dot(d, fwd)));
    s.angMin            = za::min(s.angMin, ang);
    s.angMax            = za::max(s.angMax, ang);
    s.reach             = za::max(s.reach, glm::length(d));
    // On his view halfway across (the frame's own: r_refdef).
    if (!s.footSeen && t >= w.out + 0.5f * w.sweep)
    {
        vec3_t f, rt, u;
        AngleVectors(r_refdef.viewangles, f, rt, u);
        const glm::vec3 to    = foot - geom::vec(r_refdef.vieworg);
        const float     ahead = glm::dot(to, geom::vec(f));
        const float     tx    = za::tan(glm::radians(r_refdef.fov_x * 0.5f));
        const float     ty    = za::tan(glm::radians(r_refdef.fov_y * 0.5f));
        if (ahead > 1.f && tx > 1e-3f && ty > 1e-3f)
        {
            s.footSeen  = true;
            s.footX     = glm::dot(to, geom::vec(rt)) / ahead / tx;
            s.footY     = glm::dot(to, geom::vec(u)) / ahead / ty;
            s.viewPitch = r_refdef.viewangles[PITCH];
            s.fovY      = r_refdef.fov_y;
            s.eyeUp     = -to.z;
        }
    }
}

float footToes(int side, const glm::vec3& shinDir, glm::vec3& toes)
{
    const Sweep& s = st();
    const Phase  p = phase();
    if (!s.running || side != s.side || p.w <= 0.f)
    {
        return 0.f;
    }
    const float upShare = za::clamp(vr_flat_legsweep_toes_up.value, 0.f, 1.f);
    toes                = glm::normalize(shinDir * (1.f - upShare) + up * upShare + glm::vec3{0.f, 0.f, 1e-3f});
    return p.w;
}

bool torso(float& lean, float& twist)
{
    const Phase p = phase();
    if (p.body <= 0.f)
    {
        return false;
    }
    lean  = p.body * za::clamp(vr_flat_legsweep_lean.value, -45.f, 45.f);
    twist = p.body * p.theta * za::clamp(vr_flat_legsweep_twist.value, -1.f, 1.f);
    return true;
}

void view(float yaw, glm::vec3& angles, glm::vec3& shift)
{
    const Phase p = phase();
    if (p.body <= 0.f)
    {
        return;
    }
    const float follow = za::clamp(vr_flat_legsweep_cam_follow.value, 0.f, 2.f);
    angles.x += follow * p.body * za::clamp(vr_flat_legsweep_cam_pitch.value, -20.f, 20.f);
    angles.y += follow * p.body * p.theta * za::clamp(vr_flat_legsweep_cam_yaw.value, -1.f, 1.f);
    // (Quake's roll: positive to the right; the foot sweeping to his left rolls the view left.)
    angles.z -= follow * p.mid * p.sign * za::clamp(vr_flat_legsweep_cam_roll.value, -20.f, 20.f);
    (void)yaw;
    shift -= up * (follow * p.body * za::clamp(vr_flat_legsweep_cam_down.value, -16.f, 16.f));
}

void gameStart(edict_s* player)
{
    if (!player || vr_flat_legsweep_enable.value == 0.f)
    {
        return;
    }
    const int slot = NUM_FOR_EDICT(player) - 1;
    if (slot < 0 || slot >= maxPlayers)
    {
        return;
    }
    GameReport& r = report;
    r.sweeps++;
    // The stamina: the front kick's (the two-handed shove's times its Game: Stamina) times the sweep's own.
    // (A miss costs the share the kick and the shove's misses do, Blows: Miss Stamina; a leg that meets something owes the rest.)
    const float full  = vr_shove_stamina_cost_2h.value * za::max(0.f, vr_flat_kick_stamina.value) *
                        za::clamp(vr_flat_legsweep_stamina.value, 0.f, 5.f);
    const float share = za::clamp(vr_flat_blow_miss_stamina.value, 0.f, 1.f);
    r.stamina         = full * share;
    r.paid            = vr_shove_stamina.value != 0.f ? progs::staminaEffort(player, r.stamina, "a leg sweep") : 1.f;
    ServerSweep& s    = sweepers[slot];
    s                 = ServerSweep{};
    s.rest            = vr_shove_stamina.value != 0.f ? full - r.stamina : 0.f;
    // The swoosh, hit or miss (the shove's sound).
    if (const float volume = za::clamp(vr_flat_legsweep_swoosh_volume.value, 0.f, 1.f); volume > 0.f)
    {
        SV_StartSound(player, 0, "vr/shove.wav", static_cast<int>(255.f * volume + 0.5f), 1.f); // (CHAN_AUTO, ATTN_NORM)
    }
    r.swooshes++;
    s.on    = true;
    s.start = qcvm->time;
    s.paid  = r.paid;
}

void serverFrame(bool worldRan)
{
    if (!worldRan || !sv.active)
    {
        return;
    }
    const Times w = times();
    for (int i = 0; i < maxPlayers && i < svs.maxclients; i++)
    {
        ServerSweep& s = sweepers[i];
        if (!s.on)
        {
            continue;
        }
        edict_t* player = EDICT_NUM(i + 1);
        if (player->free || player->v.health <= 0.f)
        {
            s.on = false;
            continue;
        }
        // (Its clock from the drawn sweep's end of `out`: the arc's start.)
        const float t = static_cast<float>(qcvm->time - s.start) + w.out;
        const float u = t >= w.sweepEnd() ? 1.f : across(t, w);
        sweepLeg(player, s, s.u, u);
        s.frames++;
        s.u  = u;
        s.on = u < 1.f;
        if (!s.on && s.metCount == 0)
        {
            report.missed++;
        }
        if (!s.on && s.metCount == 0 && (test.on || vr_flatplay_debug.value))
        {
            // (Nothing met: what was near, for the test's log.)
            const glm::vec3 org = geom::vec(player->v.origin);
            for (int e = 1; e < qcvm->num_edicts; e++)
            {
                const edict_t* m = EDICT_NUM(e);
                if (!m->free && (static_cast<int>(m->v.flags) & FL_MONSTER) &&
                    glm::length(geom::vec(m->v.origin) - org) < 120.f)
                {
                    Con_Printf(
                        "flatlegsweep: met nothing in %d frames (%.2f s); near: %d %s box %.0f %.0f %.0f .. %.0f %.0f %.0f from him, "
                        "solid %d, health %.0f, his yaw %.0f\n",
                        s.frames,
                        static_cast<float>(qcvm->time - s.start),
                        e,
                        PR_GetString(m->v.classname),
                        m->v.absmin[0] - org.x,
                        m->v.absmin[1] - org.y,
                        m->v.absmin[2] - player->v.absmin[2],
                        m->v.absmax[0] - org.x,
                        m->v.absmax[1] - org.y,
                        m->v.absmax[2] - player->v.absmin[2],
                        static_cast<int>(m->v.solid),
                        m->v.health,
                        player->v.v_angle[1]);
                }
            }
        }
    }
}

GameReport& gameReport()
{
    return report;
}

} // namespace qvr::flatlegsweep
