// vr_flatkick_disarm.cpp -- vr_flat_kick_disarm_test (kickmelee; his words 2026-12-01: "can you make the kick and
// jump-kick disarm enemies if the kick hits their weapon? In general, they should share the same code paths and
// interactions as other melee attacks such as punches, but with the added effect of shoving enemies as they do now";
// vr_flatkick.hpp FootBlow).
//
// vrtesthall, god, notarget, flat-screen. An armed grunt (vr_physics_spawn monster_army: a map's, armed; 44 units
// ahead, facing him, idle: its parry not raised) kicked on its weapon: first a kick to learn the foot's path off him
// (the game's footPath at the blow, in his level frame), then `runs` kicks each at a fresh grunt moved sideways so its
// weapon's middle lies on that path; the same for jumping kicks (pressed airFrames into a jump). Each kick: 1) the game
// asked its weapon (VR_AG_BlowOnWeapon with the foot) and it was disarmed (one weapon fewer in its hands); 2) the kick
// still shoved it (its travel); 3) a jumping kick's strike speed vr_flat_kick_strike_speed times
// vr_flat_kick_jump_push, a ground one's the tunable's; 4) (kickmelee2) the foot on its body a punch's melee hit
// (VR_FlatKick_Melee: a blow landed, its hit zone, damage). Each grunt is held still from its spawn till the blow (its
// yaw kept, its think put off: no idle turn or frames moving its gun). Seeded (rollSeed) before each kick. Each wait is
// a condition; a wait past giveUp frames is a FAIL "timed out". Ends "flat_kick_disarm_test: N passed, M failed".
// kickdisarm2 (his words 2026-12-01: "only disarm if the kick ends up hitting the weapon almost exactly"): a weapon
// kick aims where its weapon sticks out farthest from its torso (a grunt holding it wholly on its torso spawned again);
// each kind ends with a kick on its torso, which must not strike its weapon off. `vr_flat_kick_disarm_test sweep`:
// ground kicks with the grunt's middle -16..16 units off the foot's path (every 2), the disarm rate printed; its middle
// must not disarm (kickdisarm3: unless its spot is seen on its gun). kickdisarm3 (his words 2026-12-01: "with the debug
// visualization clearly showing that the kick target is the enemy's gun disarm volume, the kick fails to disarm the
// enemy"): last, two ground kicks at a grunt held aiming at him (aimFrame), moved sideways (spotScanOffset) until the
// kick's spot (spot(), Show Front Kick Spot's marker) is seen on its gun: disarmed by the spot's own strike; then seen
// on its body clear of the gun: not. `vr_flat_kick_disarm_test spot`: only those two.

#include "vr_flatkick_pose.hpp"
#include "q_limits.h"
#include "tunables/vr_tunables_flat.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include <glm/geometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "world.h"
#include "server.h"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::flatkick
{
namespace
{

constexpr const char* name         = "flat_kick_disarm_test";
constexpr int         giveUp       = 600; // frames any one wait may take
constexpr int         settleFrames = 12;  // frames the fresh grunt stands before it is placed
constexpr int     stillFrames  = 6; // frames its drawn gun stays still before it is placed, and placed, before the kick
constexpr float   stillMove    = 0.25f; // units a frame under which its gun is still (its drawn idle sway: about 0.08)
constexpr float   placedNear   = 2.f;   // units: its gun this near where it was put, else it is placed again
constexpr int     placingsMost = 6;     // ... at most this many times (then kicked as it is)
constexpr int     airFrames    = 3;     // frames off the ground before a jumping kick is pressed
constexpr int     watchFrames  = 72;    // frames its weapon and its travel are watched after the blow
constexpr float   shovedLeast  = 16.f;  // units: the kicked grunt's least travel (the shove's)
constexpr float   pathShare    = 0.85f; // where along the foot's path (hip 0, full extension 1) its weapon is put
constexpr za::U64 seed         = 1201u;
constexpr float   degToRad     = 0.0174532925f;

enum class Stage
{
    Spawn,  // a fresh grunt asked for
    Settle, // standing; then placed on the foot's path
    Placed, // placed: then the kick (or the jump)
    Rise,   // jumped: waiting to be airFrames in the air
    Kick,   // the kick asked until it runs
    Run,    // until the game's blow is counted and the kick is over
    Watch,  // its weapon and travel watched
    Done
};

struct Path
{
    bool      known{false};
    glm::vec3 from{0.f}, to{0.f}; // off his origin, in his level frame (x forward, y left, z up)
    float     rise{0.f};          // his origin over where he stood, at the blow (a jump's height then)
};

// kickdisarm2: what each kick aims at (his words 2026-12-01: "only disarm if the kick ends up hitting the weapon almost
// exactly"): its weapon's middle on the foot's path (`offset` units to his left of it), or its body's middle (its torso
// at the weapon's height: a body hit, no disarm).
enum class Aim
{
    Weapon,
    Torso,
    Spot,     // kickdisarm3: the kick's spot (vr_flat_kick_debug's marker) on its weapon, off its torso: disarms
    SpotTorso // ... the spot on its body, seen clear of its weapon: no disarm
};

// kickdisarm3: a spot kick's sideways placings (its middle this many units left of the sweep's), tried in turn until
// the spot lands on its weapon off its torso.
constexpr int spotScanMost = 21;
// ... its grunt held aiming at him (monster_army's $shoot4: army_atk4, the shot's frame).
constexpr float aimFrame = 84.f;

[[nodiscard]] float spotScanOffset(int i)
{
    return static_cast<float>((i + 1) / 2) * 2.f * (i % 2 == 1 ? 1.f : -1.f); // 0, 2, -2, 4, -4 ... 20
}

struct Planned
{
    bool  jump{false};
    bool  calib{false}; // the foot's path learnt (aimed as Weapon, not counted)
    Aim   aim{Aim::Weapon};
    float offset{0.f};
};

constexpr int   planMost     = 48;
constexpr float sweepFar     = 16.f;  // the sweep's offsets of the grunt's middle off the path: -sweepFar .. sweepFar
constexpr float weaponInset  = 4.f;   // units back from the weapon's ends a weapon kick aims within
constexpr float minOut       = 1.25f; // a weapon kick's aim this far out of the torso zone at least (its bounds' share)
constexpr int   respawnsMost = 8;     // grunts spawned again for one weapon kick at most

struct DisarmTest
{
    int     seat{-1};
    bool    on{false};
    Stage   stage{Stage::Spawn};
    int     runs{3};      // counted kicks on the weapon of each kind (then one on the torso)
    bool    sweep{false}; // kickdisarm2: ground kicks over the weapon's offsets off the path instead (the disarm rate)
    bool    spotOnly{false}; // kickdisarm3: only the two spot kicks (`vr_flat_kick_disarm_test spot`)
    int     scan{0};         // kickdisarm3: a spot kick's placing now (spotScanOffset)
    Planned plan[planMost];
    int     planned{0};
    int     sweepKicks{0}, sweepDisarms{0};
    // kickdisarm2: how far its weapon sticks out of the torso zone where a weapon kick aims (over 1: out; placing's), and
    // the grunts spawned again for this kick for a weapon held wholly on its torso (a body hit wherever the foot meets it).
    float     aimOut{0.f};
    int       respawns{0};
    int       kick{0}; // the plan's kick now
    int       frames{0};
    int       total{0};
    int       ent{0};
    bool      spawned{false};
    int       kicksWas{0}, disarmsWas{0}, triesWas{0};
    int       spotWas{0}; // kickdisarm3: the strikes its spot made (GameReport::spotStrikes) before the kick
    int       meleeWas{0}, landedWas{0}; // kickmelee2: the foot's melee hits before the kick
    glm::vec3 from{0.f};
    float     travel{0.f};
    float     standZ{0.f}; // his origin's height where he stood for the kick
    float     aimConeWas{40.f};
    // kickmelee3: one weapon each (disable dual and gun-plus-axe loadouts during the test): a grunt rolled two (some
    // spawns) stands and holds them otherwise, so its placing and the foot's body hit missed; restored at the end.
    float     replDualWas{0.f}, dualChanceWas{0.f}, gunAxeWas{0.f};
    float     jumpHoldWas{1.f}; // kicks: vr_flat_kick_jump_hold before the test
    bool      holding{false};
    glm::vec3 hold{0.f}; // a jumping kick's grunt held here till the blow (its weapon at the foot's height)
    // kickmelee2: still from its spawn (its idle turn moved its gun 36-67 units ahead between spawns): its yaw held and
    // its think put off from the frame it is found till the blow.
    bool      turnHeld{false};
    float     holdYaw{0.f};
    glm::vec3 wantWeapon{0.f}; // where its weapon was put (world)
    glm::vec3 lastWeapon{0.f}; // ... where it was the last frame held
    float     lastMove{0.f};
    int       still{0};    // ... frames it has stayed still (its drawn pose caught up with a move)
    int       placings{0}; // placings of this grunt (again while its gun is off where it was put)
    // kickmelee3: weapons in its hands (vr_ag_prop, vr_ag_prop2) before the kick, and the fewest seen since the blow
    // (once disarmed it may pick one up off the floor). A grunt with two keeps the other (VR_AG_DropHeld's settle into
    // its first hand), so "unarmed" alone read a two-weapon grunt's disarm as none.
    int            heldBefore{0};
    int            heldLeast{0};
    Path           path[2]; // [0] ground, [1] jumping
    int            disarmed[2]{0, 0};
    testkit::Tally tally;
};

DisarmTest dt; // seat-shared: a test's own (one at a time)

[[nodiscard]] const Planned& planned(const DisarmTest& t)
{
    return t.plan[za::clamp(t.kick, 0, planMost - 1)];
}

[[nodiscard]] bool jumpRun(const DisarmTest& t)
{
    return planned(t).jump;
}

[[nodiscard]] bool calibration(const DisarmTest& t)
{
    return planned(t).calib;
}

void addPlan(DisarmTest& t, bool jump, bool calib, Aim aim, float offset)
{
    if (t.planned < planMost)
    {
        t.plan[t.planned++] = {jump, calib, aim, offset};
    }
}

// Each kind: its calibration, `runs` on the weapon, one on the torso; the sweep: the ground's calibration, then the
// weapon at each offset (every 2 units, -sweepFar .. sweepFar).
void makePlan(DisarmTest& t)
{
    t.planned = 0;
    if (t.sweep)
    {
        addPlan(t, false, true, Aim::Weapon, 0.f);
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): a k/16 step: no drift that changes the count
        for (float o = -sweepFar; o <= sweepFar + 0.01f; o += 2.f)
        {
            addPlan(t, false, false, Aim::Torso, o);
        }
        return;
    }
    for (int j = 0; j < 2 && !t.spotOnly; j++)
    {
        addPlan(t, j == 1, true, Aim::Weapon, 0.f);
        for (int i = 0; i < t.runs; i++)
        {
            addPlan(t, j == 1, false, Aim::Weapon, 0.f);
        }
        addPlan(t, j == 1, false, Aim::Torso, 0.f);
    }
    // kickdisarm3 (his words 2026-12-01: "with the debug visualization clearly showing that the kick target is the
    // enemy's gun disarm volume, the kick fails to disarm the enemy"): the spot on its gun disarms; on its torso not.
    addPlan(t, false, false, Aim::Spot, 0.f);
    addPlan(t, false, false, Aim::SpotTorso, 0.f);
}

[[nodiscard]] bool spotKick(const Planned& plan)
{
    return plan.aim == Aim::Spot || plan.aim == Aim::SpotTorso;
}

void check(bool ok, const char* what)
{
    if (dt.tally.check(ok, name, what))
    {
        Con_Printf("%s: PASS %s\n", name, what);
    }
}

[[nodiscard]] glm::vec3 fwdOf(float yaw)
{
    return {za::cos(yaw * degToRad), za::sin(yaw * degToRad), 0.f};
}

[[nodiscard]] glm::vec3 leftOf(float yaw)
{
    return {-za::sin(yaw * degToRad), za::cos(yaw * degToRad), 0.f};
}

// `v` (world) off `org` into his level frame.
[[nodiscard]] glm::vec3 toLevel(const glm::vec3& v, const glm::vec3& org, float yaw)
{
    const glm::vec3 d = v - org;
    return {glm::dot(d, fwdOf(yaw)), glm::dot(d, leftOf(yaw)), d.z};
}

// The living monster nearest him within 120 units.
[[nodiscard]] int nearGrunt(const edict_t* p)
{
    int   best  = 0;
    float bestD = 120.f;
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

// Its weapon in hand (vr_ag_prop), else nullptr.
[[nodiscard]] edict_t* weaponOf(edict_t* g)
{
    const int ofs = progs::fields().vr_ag_prop;
    if (ofs < 0 || progs::fieldFloatOr(g, progs::fields().vr_ag, 0.f) == 0.f)
    {
        return nullptr;
    }
    const int prop = progs::fieldInt(g, ofs);
    return prop != 0 ? PROG_TO_EDICT(prop) : nullptr;
}

// How many weapons it holds (vr_ag_prop, vr_ag_prop2).
[[nodiscard]] int heldOf(edict_t* g)
{
    const int  second = progs::fields().vr_ag_prop2;
    const bool two    = weaponOf(g) && second >= 0 && progs::fieldInt(g, second) != 0;
    return weaponOf(g) ? (two ? 2 : 1) : 0;
}

[[nodiscard]] glm::vec3 middleOf(const edict_t* e)
{
    return geom::vec(e->v.origin); // (a held weapon's: its grip, kept up to date as drawn; its box is not)
}

// kickdisarm3: the kick's spot now (spot(), as vr_flat_kick_debug draws it) on grunt `g`, and the line from his eyes to
// it as the game's exact test asks it (kickWeaponMet, vr_flat_kick_disarm_spot): whether the spot meets `g`; the foot's
// ball's nearest to `g`'s weapon's own shape along that line (less its radius); where the spot is, sideways from its
// middle and in front of it. A placing is taken with some slack (spotSlack) past the margin either way.
constexpr float spotSlack = 0.75f;

struct SpotRead
{
    bool               onIt{false};
    float              gap{999.f};
    float              aside{0.f};
    float              ahead{0.f};
    [[nodiscard]] bool onGun() const
    {
        return onIt && gap <= za::max(0.f, vr_flat_kick_disarm_margin.value) - spotSlack;
    }
    [[nodiscard]] bool offGun() const
    {
        return onIt && gap > za::max(0.f, vr_flat_kick_disarm_margin.value) + spotSlack;
    }
};

[[nodiscard]] SpotRead readSpot(const TestView& input, const edict_t* p, edict_t* g)
{
    SpotRead        r;
    const float     yaw    = input.yaw;
    const Spot      s      = spot(p, yaw, input.pitch);
    const float     radius = za::max(0.f, vr_flat_kick_foot_radius.value);
    const glm::vec3 d      = s.point - s.head;
    const int       steps  = za::clamp(static_cast<int>(glm::length(d)) + 1, 4, 64);
    r.onIt                 = s.kind == 1 && s.target == NUM_FOR_EDICT(g);
    for (int i = 0; i <= steps && r.onIt; i++)
    {
        const glm::vec3 q = s.head + d * (static_cast<float>(i) / static_cast<float>(steps));
        r.gap             = za::min(r.gap, gameWeaponGap(EDICT_TO_PROG(g), q, q) - radius);
    }
    const glm::vec3 off = s.point - geom::vec(g->v.origin);
    r.ahead             = -glm::dot(off, fwdOf(yaw));
    r.aside             = za::abs(glm::dot(off, leftOf(yaw)));
    return r;
}

// kickdisarm3: a spot kick's grunt moved sideways, its middle spotScanOffset(t.scan) units left of the sweep's middle
// (the sweep moved toward the kicking leg: spot()'s grip), as far ahead as it stands.
void placeSpot(const TestView& input, DisarmTest& t, edict_t* p, edict_t* g)
{
    const float     yaw  = input.yaw;
    const glm::vec3 org  = geom::vec(p->v.origin);
    const Spot      s    = spot(p, yaw, input.pitch);
    const glm::vec3 was  = geom::vec(g->v.origin);
    const float     want = toLevel(s.grip, org, yaw).y + spotScanOffset(t.scan);
    const glm::vec3 to   = was + leftOf(yaw) * (want - toLevel(was, org, yaw).y);
    if (const edict_t* w = weaponOf(g))
    {
        t.wantWeapon = middleOf(w) + (to - was);
    }
    geom::store(to, g->v.origin);
    SV_LinkEdict(g, false);
    t.holding = true;
    t.hold    = to;
}

// The grunt moved so its weapon's middle lies on the learnt path, pathShare of the way out (sideways, and along: a
// jumping kick reaches less far forward, its foot coming down at the torso).
void flatkickDisarmPlace(const TestView& input, DisarmTest& t, edict_t* p, edict_t* g)
{
    if (spotKick(planned(t)))
    {
        placeSpot(input, t, p, g);
        return;
    }
    if (calibration(t) && jumpRun(t))
    {
        // Even a zero-degree aim cone includes a grunt exactly on axis.
        // Keep it off axis while learning the untargeted jumping path.
        t.hold    = geom::vec(g->v.origin) + leftOf(input.yaw) * 12.f;
        t.holding = true;
        geom::store(t.hold, g->v.origin);
        SV_LinkEdict(g, false);
        return;
    }
    const Path& path = t.path[jumpRun(t) ? 1 : 0];
    edict_t*    w    = weaponOf(g);
    if (!w || !path.known)
    {
        return;
    }
    const float     yaw = input.yaw;
    const glm::vec3 org = geom::vec(p->v.origin);
    const glm::vec3 wl  = toLevel(middleOf(w), org, yaw);
    const glm::vec3 at  = path.from + (path.to - path.from) * pathShare;
    // kickdisarm2: a weapon kick aims at the weapon where it sticks out farthest from the grunt's torso (the game's
    // weapon line: a gun held against its chest is a body hit there); a torso kick at the grunt's own middle, `offset`
    // units to its left (the sweep), at the weapon's height.
    const Planned&  plan = planned(t);
    const glm::vec3 gl   = toLevel(geom::vec(g->v.origin), org, yaw);
    glm::vec3       aim  = wl;
    if (glm::vec3 a, b; plan.aim == Aim::Weapon && gameWeaponLine(EDICT_TO_PROG(g), a, b))
    {
        // (Its point farthest off the torso zone: sideways over vr_flat_kick_disarm_torso, or in front over _front,
        // each as a share of its bound; not within weaponInset of either end.)
        const glm::vec3 la = toLevel(a, org, yaw), lb = toLevel(b, org, yaw);
        const float     len   = glm::length(lb - la);
        const float     end   = len > 0.01f ? za::min(weaponInset / len, 0.5f) : 0.5f;
        const float     side  = za::max(1.f, vr_flat_kick_disarm_torso.value),
                        front = za::max(1.f, vr_flat_kick_disarm_front.value);
        t.aimOut              = -1e9f;
        for (int i = 0; i <= 16; i++)
        {
            const glm::vec3 q   = la + (lb - la) * (end + (1.f - 2.f * end) * (static_cast<float>(i) / 16.f));
            const float     out = za::max(za::abs(q.y - gl.y) / side, (gl.x - q.x) / front);
            if (out > t.aimOut)
            {
                t.aimOut = out;
                aim      = q;
            }
        }
    }
    const float aimY  = plan.aim == Aim::Torso ? gl.y + plan.offset : aim.y;
    const float side  = at.y - aimY;
    const float along = at.x - aim.x;
    // (A jumping kick's foot goes at the height of his jump then, over a standing grunt's gun: the grunt held up there
    // till the blow, as one on a ledge would be.)
    const float     up   = at.z + path.rise - aim.z;
    const float     lift = jumpRun(t) ? (t.placings == 0 ? za::max(0.f, up) : up) : 0.f; // (placed again: down too)
    const glm::vec3 to   = geom::vec(g->v.origin) + leftOf(yaw) * side + fwdOf(yaw) * along + glm::vec3(0.f, 0.f, lift);
    t.wantWeapon         = middleOf(w) + (to - geom::vec(g->v.origin));
    geom::store(to, g->v.origin);
    SV_LinkEdict(g, false);
    t.holding = true; // (where it was put, till the blow: no step aside)
    t.hold    = to;
    Con_Printf(
        "%s: kick %d (%s, offset %.0f): its grip %.1f ahead, %.1f left, %.1f up, aimed at %.1f %.1f %.1f (its middle "
        "%.1f left); the path there %.1f ahead, %.1f left, %.1f up (his rise %.1f): moved %.1f left, %.1f ahead, %.1f up\n",
        name,
        t.kick,
        plan.aim == Aim::Torso ? "torso" : "weapon",
        plan.offset,
        wl.x,
        wl.y,
        wl.z,
        aim.x,
        aim.y,
        aim.z,
        gl.y,
        at.x,
        at.y,
        at.z,
        path.rise,
        side,
        along,
        lift);
}

// A held grunt kept where it was put (no fall), till the blow.
void keepHeld(DisarmTest& t)
{
    if (!t.turnHeld || t.ent <= 0)
    {
        return;
    }
    edict_t* g = EDICT_NUM(t.ent);
    if (g->free)
    {
        return;
    }
    // (Its turn and its idle frames stopped: its yaw kept, its think put off, so its gun's pose is the same from
    // placing to the blow; the think back when the blow lands.)
    g->v.angles[YAW] = t.holdYaw;
    g->v.ideal_yaw   = t.holdYaw;
    g->v.nextthink   = static_cast<float>(qcvm->time) + 1.f;
    if (spotKick(planned(t)))
    {
        g->v.frame = aimFrame; // kickdisarm3: aiming at him (his screenshot), held there
    }
    // (Its drawn gun followed frame by frame: still once it moves under stillMove a frame, stillFrames running.)
    if (const edict_t* w = weaponOf(g))
    {
        const glm::vec3 now = middleOf(w);
        t.lastMove          = glm::length(now - t.lastWeapon);
        t.still             = t.lastMove < stillMove ? t.still + 1 : 0;
        t.lastWeapon        = now;
    }
    if (!t.holding)
    {
        return;
    }
    geom::store(t.hold, g->v.origin);
    geom::store(glm::vec3(0.f), g->v.velocity);
    SV_LinkEdict(g, false);
}

void learn(const TestView& input, DisarmTest& t, const edict_t* p)
{
    const GameReport& r   = gameReport();
    const float       yaw = input.yaw;
    const glm::vec3   org = geom::vec(p->v.origin);
    // (Read the frame the blow is counted: a jumping kick's off his origin then; the same jump each time.)
    Path& path = t.path[jumpRun(t) ? 1 : 0];
    path       = {true, toLevel(r.footFrom, org, yaw), toLevel(r.footTo, org, yaw), org.z - t.standZ};
    Con_Printf("%s: %s path: %.1f %.1f %.1f .. %.1f %.1f %.1f (forward, left, up off him; he %.1f up)\n",
               name,
               jumpRun(t) ? "jumping" : "ground",
               path.from.x,
               path.from.y,
               path.from.z,
               path.to.x,
               path.to.y,
               path.to.z,
               path.rise);
}

void watched(const TestView& input, DisarmTest& t, edict_t* g)
{
    const GameReport& r    = gameReport();
    const bool        jump = jumpRun(t);
    const bool armed = t.heldLeast >= t.heldBefore; // (one fewer once after the blow: one picked up later is another matter)
    Con_Printf(
        "%s: kick %d (%s): monsters near %d, weapons asked %d, disarms %d -> %d, parried %d, strike %.1f m/s, weapons held "
        "%d -> %d, travel %.1f\n",
        name,
        t.kick,
        jump ? "jumping" : "ground",
        r.weaponNear,
        r.weaponTries - t.triesWas,
        t.disarmsWas,
        r.disarms,
        r.parried,
        r.strikeSpeed,
        t.heldBefore,
        t.heldLeast,
        t.travel);
    Con_Printf(
        "%s: kick %d: the foot's nearest to its weapon's shape %.1f units, within the margin at %.2f of its path, %.1f "
        "units sideways from its middle, %.1f in front\n",
        name,
        t.kick,
        r.footWeaponGap,
        r.footWeaponAt,
        r.footWeaponAside,
        r.footWeaponAhead);
    if (const edict_t* p = progs::loopbackPlayer(input.seat); p && r.footWeaponGap < 999.f)
    {
        // (In his level frame at the blow's frame: forward, left, up off him; the foot's path, its weapon's line.)
        const float     yaw = input.yaw;
        const glm::vec3 org = geom::vec(p->v.origin);
        const glm::vec3 a = toLevel(r.footWeaponA, org, yaw), b = toLevel(r.footWeaponB, org, yaw);
        const glm::vec3 f0 = toLevel(r.footFrom, org, yaw), f1 = toLevel(r.footTo, org, yaw);
        Con_Printf("%s: kick %d: weapon line %.1f %.1f %.1f .. %.1f %.1f %.1f; foot %.1f %.1f %.1f .. %.1f %.1f %.1f\n",
                   name,
                   t.kick,
                   a.x,
                   a.y,
                   a.z,
                   b.x,
                   b.y,
                   b.z,
                   f0.x,
                   f0.y,
                   f0.z,
                   f1.x,
                   f1.y,
                   f1.z);
    }
    if (calibration(t))
    {
        return;
    }
    const Planned& plan     = planned(t);
    const bool     disarmed = r.disarms == t.disarmsWas + 1 && !armed;
    if (t.sweep)
    {
        // kickdisarm2: the disarm rate over the grunt's middle's offsets off the path; its middle itself is a body hit.
        t.sweepKicks++;
        t.sweepDisarms += disarmed ? 1 : 0;
        Con_Printf("%s: sweep: offset %+.0f: %s\n", name, plan.offset, disarmed ? "DISARMED" : "kept");
        if (plan.offset == 0.f && vr_flat_kick_disarm_exact.value != 0.f)
        {
            // (kickdisarm3: unless its spot is seen on its gun, held across its front there: vr_flat_kick_disarm_spot.)
            check(!disarmed || r.spotStrikes > t.spotWas,
                  "the sweep's kick on the grunt's middle does not disarm it unless its spot is on its gun "
                  "(vr_flat_kick_disarm_exact, _spot)");
        }
        return;
    }
    if (spotKick(plan))
    {
        // kickdisarm3: the game's blow read the same spot (on this grunt), and its strike followed it.
        Con_Printf("%s: kick %d: the blow's spot on edict %d (the grunt %d), %.1f from its weapon's shape; spot strikes %d\n",
                   name,
                   t.kick,
                   r.spotEnt,
                   t.ent,
                   r.spotWeaponGap,
                   r.spotStrikes);
        if (plan.aim == Aim::Spot)
        {
            // (Its spot's own strike: the grunt aiming, its gun in front of its middle, the drawn path meets it in the
            // torso zone, a body hit before kickdisarm3.)
            check(r.spotEnt == t.ent && disarmed && r.spotStrikes > t.spotWas,
                  va("ground kick %d with its spot on the grunt's gun (vr_flat_kick_debug's marker) disarms it", t.kick));
        }
        else
        {
            check(r.spotEnt == t.ent && r.disarms == t.disarmsWas && r.spotStrikes == t.spotWas,
                  va("ground kick %d with its spot on the grunt's torso does not strike its weapon off", t.kick));
        }
    }
    else if (plan.aim == Aim::Torso)
    {
        // kickdisarm2: a kick on the torso is a body hit: no disarm, the shove and the melee hit as before.
        // (Its weapon may still fall from its hands when the blow knocks it down: not the kick's strike on it.)
        // (kickdisarm3: unless its spot is seen on its gun held across its front there: vr_flat_kick_disarm_spot.)
        check(r.disarms == t.disarmsWas || r.spotStrikes > t.spotWas,
              va("%s kick %d on its torso does not strike its weapon off unless its spot is on its gun "
                 "(vr_flat_kick_disarm_exact, _spot)",
                 jump ? "a jumping" : "a ground",
                 t.kick));
    }
    else
    {
        t.disarmed[jump ? 1 : 0] += disarmed ? 1 : 0;
        check(disarmed,
              va("%s kick %d on its weapon disarms the grunt (the punch's strike test)",
                 jump ? "a jumping" : "a ground",
                 t.kick));
    }
    check(t.travel >= shovedLeast,
          va("%s kick %d still shoves the grunt (%.1f units)", jump ? "the jumping" : "the ground", t.kick, t.travel));
    // kickmelee2: the foot on its body is a punch's melee hit (VR_FlatKick_Melee: T_Damage_VRMelee with the foot's blow).
    Con_Printf("%s: kick %d: the foot's melee hits %d, landed %d, zone %.0f, damage %.1f (dealt %.1f; plates type %.0f took %.1f)\n",
               name,
               t.kick,
               r.footMelee - t.meleeWas,
               r.footLanded - t.landedWas,
               r.footZone,
               r.footDamage,
               r.footAsked,
               r.footPlates,
               r.footPlated);
    check(r.footMelee == t.meleeWas + 1 && r.footLanded == t.landedWas + 1 && r.footZone >= 0.f,
          va("%s kick %d on its body is a melee hit (a blow landed, its hit zone read)",
             jump ? "the jumping" : "the ground",
             t.kick));
    // kicks (his words 2026-12-03: "frontal kicks on enemies should not cause bleeding wounds and blood fountains", the jump
    // kick too): the foot's melee hit a blunt one that draws no blood (no wound event: no wound, no stream, no splash).
    check(r.footMelee == t.meleeWas + 1 && r.footWounds == 0,
          va("%s kick %d on its body draws no blood (%d wound events)", jump ? "the jumping" : "the ground", t.kick, r.footWounds));
    // kickmelee3: and it hurt, or its armour plates took it (vr_agarmor: a plated chest takes a jumping kick's 4.5
    // whole, as it takes a punch's: VR_AgArmor_Damage).
    check(r.footLanded == t.landedWas + 1 && (r.footDamage > 0.f || r.footPlated > 0.f),
          va("%s kick %d on its body hurts it, or its armour plates take the blow",
             jump ? "the jumping" : "the ground",
             t.kick));
    const float want = za::max(0.f, vr_flat_kick_strike_speed.value) *
                       (jump ? za::max(0.f, vr_flat_kick_jump_push.value) : 1.f);
    check(r.jump == jump && za::abs(r.strikeSpeed - want) < 0.01f,
          va("%s kick's strike speed is %.2f m/s (vr_flat_kick_strike_speed%s)",
             jump ? "a jumping" : "a ground",
             want,
             jump ? " times vr_flat_kick_jump_push" : ""));
}

// A gun can turn back onto the torso when the held monster is moved.
// Check every placement before the kick, including alignment corrections.
bool replaceCoveredGun(DisarmTest& t)
{
    if (!calibration(t) && planned(t).aim == Aim::Weapon && t.aimOut <= minOut && vr_flat_kick_disarm_exact.value != 0.f)
    {
        // (Its weapon held wholly on its torso: no part to kick off. Another grunt, its weapon rolled again.)
        Con_Printf("%s: kick %d: its weapon is held on its torso (out %.2f): another grunt\n", name, t.kick, t.aimOut);
        if (++t.respawns > respawnsMost)
        {
            check(false, va("kick %d: no grunt holding its weapon off its torso in %d spawns", t.kick, respawnsMost));
            t.stage = Stage::Done;
            return true;
        }
        t.holding  = false;
        t.turnHeld = false;
        t.stage    = Stage::Spawn;
        t.frames   = 0;
        return true;
    }
    return false;
}

[[nodiscard]] bool step(const TestView& input, DisarmTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(input.seat);
    if (!p)
    {
        return false;
    }
    t.frames++;
    keepHeld(t);
    const int lastKick = t.planned - 1;
    // A held gun can oscillate against the player or another prop before
    // or after placement. Never count that as a kick. Only replace the
    // fixture before the attempt, within the usual respawn limit.
    if ((t.stage == Stage::Settle || t.stage == Stage::Placed) && t.frames >= 120 && t.still < stillFrames &&
        !calibration(t) && planned(t).aim == Aim::Weapon && t.respawns < respawnsMost)
    {
        Con_Printf("%s: kick %d: gun did not settle, replacing grunt\n", name, t.kick);
        ++t.respawns;
        t.holding = t.turnHeld = false;
        t.stage                = Stage::Spawn;
        t.frames               = 0;
        return false;
    }
    switch (t.stage)
    {
        case Stage::Spawn:
            if (t.frames == 1)
            {
                Cbuf_AddText("-jump\nvr_debug_stamina_hold 0; vr_stamina_set 1; vr_debug_stamina_hold 1\n");
                if (calibration(t) && jumpRun(t))
                {
                    // (The jumping kicks aim at his own torso height (no target in the cone): the same path with the
                    // grunt held up at it as without, so the learnt path holds.)
                    Cbuf_AddText("vr_flat_kick_aim_cone 0\n");
                }
                else if (spotKick(planned(t)))
                {
                    // (kickdisarm3: the spot kicks as he kicks: the torso aim's own cone, the spot at its height.)
                    Cbuf_AddText(va("vr_flat_kick_aim_cone %g\n", t.aimConeWas));
                }
                t.spawned = false;
                return false;
            }
            if (!t.spawned && t.frames % 30 == 15 && nearGrunt(p) != 0)
            {
                Cbuf_AddText("vr_test_kill 1\n");
            }
            else if (!t.spawned && t.frames > 2 && nearGrunt(p) == 0 && input.grounded)
            {
                t.spawned = true;
                Cbuf_AddText(
                    "vr_test_spawn_facing 1; vr_physics_spawn monster_army 44\n"); // (a map's grunt: armed, vr_agrunt_repl)
            }
            else if (t.spawned && (t.ent = nearGrunt(p)) > 0)
            {
                t.stage      = Stage::Settle;
                t.frames     = 0;
                t.turnHeld   = true; // (facing him as spawned, still: vr_test_spawn_facing)
                t.holdYaw    = EDICT_NUM(t.ent)->v.angles[YAW];
                t.still      = 0;
                t.lastWeapon = {};
                if (t.respawns && planned(t).aim == Aim::Weapon)
                {
                    // Map seeds may deal the same weapon repeatedly. Try
                    // other viewing angles to expose it before the strike.
                    constexpr float angles[] = {-30.f, -60.f, -90.f, 30.f, 60.f, 90.f};
                    t.holdYaw += angles[(t.respawns - 1) % 6];
                }
            }
            break;
        case Stage::Settle:
            if (t.frames >= settleFrames && t.still >= stillFrames && !input.kick.running && input.grounded)
            {
                edict_t* g = EDICT_NUM(t.ent);
                if (!weaponOf(g))
                {
                    check(false, va("kick %d: the spawned grunt holds no weapon (vr_agrunt_repl?)", t.kick));
                    t.stage = Stage::Done;
                    break;
                }
                t.standZ   = p->v.origin[2];
                t.placings = 0;
                t.aimOut   = 2.f;
                t.scan     = 0;
                flatkickDisarmPlace(input, t, p, g);
                if (replaceCoveredGun(t))
                    break;
                t.placings = 1;
                t.still    = 0;
                t.stage    = Stage::Placed;
                t.frames   = 0;
            }
            break;
        case Stage::Placed:
            if (t.still < stillFrames)
            {
                break; // (its drawn gun still catching up with the move)
            }
            if (spotKick(planned(t)))
            {
                // kickdisarm3: the spot as vr_flat_kick_debug draws it now: a spot kick needs it seen on its weapon,
                // the torso kick seen on its body clear of the weapon (else the next sideways placing).
                const SpotRead sr = readSpot(input, p, EDICT_NUM(t.ent));
                Con_Printf(
                    "%s: kick %d (%s, placing %d, %+.0f): the spot %s it, seen %.1f from its weapon's shape, %.1f "
                    "sideways, %.1f in front\n",
                    name,
                    t.kick,
                    planned(t).aim == Aim::Spot ? "spot on its gun" : "spot on its torso",
                    t.scan,
                    spotScanOffset(t.scan),
                    sr.onIt ? "on" : "not on",
                    sr.gap,
                    sr.aside,
                    sr.ahead);
                if (planned(t).aim == Aim::Spot ? !sr.onGun() : !sr.offGun())
                {
                    if (++t.scan >= spotScanMost)
                    {
                        check(false, va("kick %d: no sideways placing put the kick's spot on its gun", t.kick));
                        t.stage = Stage::Done;
                        break;
                    }
                    placeSpot(input, t, p, EDICT_NUM(t.ent));
                    t.still = 0;
                    break;
                }
            }
            else if (!calibration(t) && glm::length(t.lastWeapon - t.wantWeapon) > placedNear && t.placings < placingsMost)
            {
                // (Placed again from where its drawn gun came to rest: it follows a move late, so a placing reads it short.)
                flatkickDisarmPlace(input, t, p, EDICT_NUM(t.ent));
                if (replaceCoveredGun(t))
                    break;
                t.placings++;
                t.still = 0;
                break;
            }
            {
                Con_Printf("%s: kick %d: placed %d times, its gun %.1f from where it was put\n",
                           name,
                           t.kick,
                           t.placings,
                           glm::length(t.lastWeapon - t.wantWeapon));
                const GameReport& r = gameReport();
                t.kicksWas          = r.kicks;
                t.spotWas           = r.spotStrikes;
                t.disarmsWas        = r.disarms;
                t.triesWas          = r.weaponTries;
                t.meleeWas          = r.footMelee;
                t.landedWas         = r.footLanded;
                t.heldBefore        = heldOf(EDICT_NUM(t.ent));
                t.heldLeast         = t.heldBefore;
                t.from              = geom::vec(EDICT_NUM(t.ent)->v.origin);
                t.travel            = 0.f;
                srvrandom::seedNow(seed);
                t.stage  = jumpRun(t) ? Stage::Rise : Stage::Kick;
                t.frames = 0;
                if (jumpRun(t))
                {
                    Cbuf_AddText("+jump\n");
                }
            }
            break;
        case Stage::Rise:
            if (input.grounded)
            {
                t.frames = t.frames > 60 ? giveUp + 1 : t.frames;
            }
            else if (t.frames >= airFrames)
            {
                Cbuf_AddText("-jump\n");
                t.stage  = Stage::Kick;
                t.frames = 0;
            }
            break;
        case Stage::Kick:
            if (input.kick.running)
            {
                t.stage  = Stage::Run;
                t.frames = 0;
            }
            else
            {
                Cbuf_AddText("vr_flat_kick_now\n"); // (asked each frame until it takes)
            }
            break;
        case Stage::Run:
            if (gameReport().kicks != t.kicksWas)
            {
                if (t.holding)
                {
                    const float     yaw  = input.yaw;
                    const glm::vec3 org  = geom::vec(p->v.origin);
                    const glm::vec3 was  = toLevel(t.lastWeapon, org, yaw);
                    const glm::vec3 want = toLevel(t.wantWeapon, org, yaw);
                    Con_Printf(
                        "%s: kick %d: at the blow its weapon %.1f ahead, %.1f left, %.1f up (put at %.1f %.1f %.1f); foot "
                        "%.1f %.1f %.1f .. %.1f %.1f %.1f\n",
                        name,
                        t.kick,
                        was.x,
                        was.y,
                        was.z,
                        want.x,
                        want.y,
                        want.z,
                        toLevel(gameReport().footFrom, org, yaw).x,
                        toLevel(gameReport().footFrom, org, yaw).y,
                        toLevel(gameReport().footFrom, org, yaw).z,
                        toLevel(gameReport().footTo, org, yaw).x,
                        toLevel(gameReport().footTo, org, yaw).y,
                        toLevel(gameReport().footTo, org, yaw).z);
                }
                t.holding   = false;
                t.turnHeld  = false;
                t.heldLeast = za::min(t.heldBefore, heldOf(EDICT_NUM(t.ent)));
                edict_t* g  = EDICT_NUM(t.ent);
                if (!g->free && g->v.nextthink > static_cast<float>(qcvm->time) + 0.5f)
                {
                    g->v.nextthink = static_cast<float>(qcvm->time) +
                                     0.05f; // (its think again: the blow's pain, if it set none)
                }
                if (calibration(t))
                {
                    learn(input, t, p);
                }
                t.stage  = Stage::Watch;
                t.frames = 0;
            }
            break;
        case Stage::Watch:
        {
            edict_t* g = t.ent > 0 ? EDICT_NUM(t.ent) : nullptr;
            if (g && !g->free)
            {
                const glm::vec3 d = geom::vec(g->v.origin) - t.from;
                t.heldLeast       = za::min(t.heldLeast, heldOf(g));
                t.travel          = za::max(t.travel, glm::length(glm::vec3(d.x, d.y, 0.f)));
            }
            if (t.frames >= watchFrames && !input.kick.running && input.grounded)
            {
                watched(input, t, g);
                if (++t.kick > lastKick)
                {
                    t.stage = Stage::Done;
                    return true;
                }
                t.stage    = Stage::Spawn;
                t.respawns = 0;
                t.frames   = 0;
            }
            break;
        }
        case Stage::Done:
            return true;
    }
    if (t.frames > giveUp)
    {
        check(false,
              va("timed out (kick %d, stage %d, its gun moving %.3f a frame, still %d)",
                 t.kick,
                 static_cast<int>(t.stage),
                 t.lastMove,
                 t.still));
        return true;
    }
    return false;
}

void finish()
{
    DisarmTest& t = dt;
    if (t.sweep)
    {
        Con_Printf(
            "%s: sweep: disarmed %d of %d kicks over offsets -%.0f..%.0f (vr_flat_kick_disarm_exact %g, margin %g, "
            "foot radius %g)\n",
            name,
            t.sweepDisarms,
            t.sweepKicks,
            sweepFar,
            sweepFar,
            vr_flat_kick_disarm_exact.value,
            vr_flat_kick_disarm_margin.value,
            vr_flat_kick_foot_radius.value);
    }
    else
    {
        Con_Printf("%s: disarmed: ground %d of %d, jumping %d of %d\n", name, t.disarmed[0], t.runs, t.disarmed[1], t.runs);
    }
    Cbuf_AddText(va("-jump\nvr_debug_stamina_hold 0; vr_stamina_set 1; vr_test_spawn_facing 0; vr_flat_kick_aim_cone %g\n",
                    t.aimConeWas));
    Cbuf_AddText(
        va("vr_agrunt_repl_dual %g; vr_agrunt_dual_chance %g; vr_agrunt_repl_gunaxe %g; vr_flat_kick_jump_hold %g\n",
           t.replDualWas,
           t.dualChanceWas,
           t.gunAxeWas,
           t.jumpHoldWas));
    t.tally.verdict(name);
    t.on = false;
}

void disarmTest_f()
{
    dt      = DisarmTest{};
    dt.seat = Cmd_LocalSeat();
    if (dt.seat < 0)
        return;
    dt.on            = true;
    dt.aimConeWas    = vr_flat_kick_aim_cone.value;
    dt.gunAxeWas     = vr_agrunt_repl_gunaxe.value;
    dt.replDualWas   = vr_agrunt_repl_dual.value;
    dt.dualChanceWas = vr_agrunt_dual_chance.value;
    dt.jumpHoldWas   = vr_flat_kick_jump_hold.value;
    // (kicks: the jumping kicks with a ground kick's timing, their blow at the full extension where the path learnt is:
    // the held leg's own test is vr_flat_kick_jump_test)
    Cbuf_AddText("vr_agrunt_repl_dual 0; vr_agrunt_dual_chance 0; vr_agrunt_repl_gunaxe 0; vr_flat_kick_jump_hold 0\n");
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "sweep"))
    {
        dt.sweep = true; // kickdisarm2: the disarm rate over the weapon's offsets off the foot's path
    }
    else if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "spot"))
    {
        dt.spotOnly = true; // kickdisarm3: only the spot kicks
    }
    else if (Cmd_Argc() >= 2)
    {
        dt.runs = za::clamp(Q_atoi(Cmd_Argv(1)), 1, 20);
    }
    makePlan(dt);
    Con_Printf("%s: started (%s)\n",
               name,
               dt.sweep      ? "the sweep of offsets"
               : dt.spotOnly ? "the spot kicks"
                             : va("%d runs of each kick, then one on the torso; the spot kicks", dt.runs));
}

} // namespace

void disarmTestInit()
{
    Cmd_AddCommand("vr_flat_kick_disarm_test", disarmTest_f);
}

void disarmTestFrame(const TestView& input)
{
    DisarmTest& t = dt;
    if (!t.on || t.seat != input.seat || !sv.active || !input.signedOn)
    {
        return;
    }
    if (++t.total > giveUp * 30 || step(input, t))
    {
        if (t.total > giveUp * 30)
        {
            check(false, "timed out (the whole test)");
        }
        finish();
    }
}

bool kickSpot(const edict_s* player, float yaw, float pitch, int& targetOfs, int& targetNum, glm::vec3& at, glm::vec3& eye)
{
    const Spot s = spot(player, yaw, pitch);
    if (s.stomp || s.kind != 1 || s.target <= 0 || s.target >= qcvm->num_edicts)
    {
        return false;
    }
    targetNum = s.target;
    targetOfs = EDICT_TO_PROG(EDICT_NUM(s.target));
    at        = s.point;
    eye       = s.head;
    return true;
}

} // namespace qvr::flatkick
