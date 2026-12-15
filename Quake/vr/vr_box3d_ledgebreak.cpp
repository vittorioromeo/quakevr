#include "q_types.h"
#include "cvar_type.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
// vr_box3d_ledgebreak.cpp -- ledgebreak (his ask, 2026-12-04; archive/ROUND26.md "ledgebreak"): a hand holding a ledge's lip
// (the active ragdolls' Ledge grip: a living hanger's, vr_ragdoll_active_pullup, or a dying one's) knocked off by a
// hit. Shots and blows reach it through box3d::push (VR_ShotPush's hitscan and projectiles, the melee's ragdoll push:
// ragactive::struck by where they land); explosions weaken the body (blastRagdoll: every hold lets go); here a player's
// feet on such a hand (stomping, landing or stepping on it, in VR or flat) knock it off, and vr_ledgebreak_test.
// Split from vr_box3d.cpp (see its comment for the whole); the shared declarations are in vr_box3d_internal.hpp.

#include "vr_box3d_internal.hpp"
#include "vr_geom.hpp"
#include "vr_ragactive.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_melee.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace box3d::detail
{

void ledgeStompFrame()
{
    if (vr_ragdoll_active_ledge_hit.value == 0.f)
    {
        return;
    }
    const float radius = za::max(vr_ragdoll_active_ledge_hit_radius.value, 0.f);
    for (RagdollBodies& r : world->ragdolls)
    {
        if (r.num <= 0 || !r.active.on || !r.rig)
        {
            continue;
        }
        const ragactive::Parts parts = activeParts(r);
        for (int arm = 0; arm < 2; arm++)
        {
            glm::vec3 handM{0.f};
            if (!ragactive::ledgeHand(r.active, parts, arm, handM))
            {
                continue;
            }
            const glm::vec3 hand = handM * world->m2u;
            for (int player = 1; player <= svs.maxclients; player++)
            {
                const edict_t* e = EDICT_NUM(player);
                if (e->free || e->v.health <= 0.f || static_cast<int>(e->v.movetype) == MOVETYPE_NOCLIP)
                {
                    continue;
                }
                // (His feet: the bottom of his box (SV_LinkEdict's absmin is a unit under it), over the hand within the
                // radius, not going up off it.)
                const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax);
                const float     feet = lo.z + 1.f;
                if (hand.x < lo.x - radius || hand.x > hi.x + radius || hand.y < lo.y - radius ||
                    hand.y > hi.y + radius || feet < hand.z - radius || feet > hand.z + radius || e->v.velocity[2] > 50.f)
                {
                    continue;
                }
                // (Down onto it, and out from under his feet.)
                const glm::vec3 mid = 0.5f * (lo + hi);
                glm::vec3       way{hand.x - mid.x, hand.y - mid.y, 0.f};
                way = glm::length(way) > 1.f ? glm::normalize(way) * 0.5f : glm::vec3{0.f};
                way = glm::normalize(way + glm::vec3{0.f, 0.f, -1.f});
                ragactive::struck(r.active, parts, b3_nullBodyId, handM, way, -1.f);
                if (vr_debug_ragdoll.value)
                {
                    Con_Printf("ragenv: %d %s hand on the ledge stepped on by player %d (his feet %.0f units over it)\n",
                               r.num,
                               arm == 0 ? "left" : "right",
                               player,
                               feet - hand.z);
                }
                break;
            }
        }
    }
}

// ---- vr_ledgebreak_test ----
// vr_ledgebreak_test <a|b|c> (Misc/quakevr/ragdoll/ledgebreak_test.sh sets it up: a monster knocked or shot off
// vrtesthall's lip, hanging by both hands): the first ragdoll seen holding a ledge's lip with both hands is hit, as the
// game's hits reach it (box3d::push as VR_ShotPush's pellet and nail and the melee's ragdoll push; the player moved onto
// the lip over a hand; box3d::blast), and what its hands did is checked a few frames later:
//   a  a pellet in its body: both hold; a pellet on its left hand: that one lets go, the right holds (and the left grabs
//      no lip again for most of its cooldown); the player's feet on the right hand: none hold, it falls
//   b  a blow (an axe's) on its right hand: the right lets go, the left holds; a nail on the left: none hold, it falls
//   c  a blast beside its hands: none hold, it falls
//   d  hanging by one hand at least (a dying body's): a pellet in its body: that hand holds; a pellet on it: it lets go,
//      it falls
// Prints one PASS/FAIL line per check, then `vr_ledgebreak_test: N passed, M failed` (a give-up: FAIL "timed out").

namespace
{
enum class LbPhase : int
{
    Off,
    Wait,  // for a ragdoll holding the lip with both hands
    Hit,   // the step's hit to do now
    Check, // its result looked at after `frames` frames
    Done
};

struct LedgeBreakTest
{
    LbPhase phase{LbPhase::Off};
    char    seq{'a'};
    int     step{0};   // the sequence's step (its hit)
    int     num{0};    // the hanging ragdoll's entity
    int     frames{0}; // frames left before the check
    double  giveUp{0.0};
    double  hitAt{0.0};
    float   pelvisZ{0.f}; // units: its pelvis at the hit
    bool    regrabbed{false};
    int     held{0}; // d: the hand it hangs by
    int     passed{0}, failed{0};
};
LedgeBreakTest lbTest; // seat-shared: the server's test, one a game

constexpr int    lbSettle   = 12; // frames: a hit's let-go looked at after this (its hold let go in the next drive)
constexpr int    lbFall     = 40; // frames: none holding, its pelvis this many frames later at least lbDrop lower
constexpr float  lbDrop     = 8.f;
constexpr double lbWaitMost = 20.0; // s: no two-hand hang by then: FAIL "timed out"

[[nodiscard]] RagdollBodies* lbRagdoll()
{
    for (RagdollBodies& r : world->ragdolls)
    {
        if (r.num > 0 && r.num == lbTest.num)
        {
            return &r;
        }
    }
    return nullptr;
}

void lbCheck(bool ok, const char* what)
{
    (ok ? lbTest.passed : lbTest.failed)++;
    Con_Printf("vr_ledgebreak_test: %s %s\n", ok ? "PASS" : "FAIL", what);
}

void lbEnd()
{
    testkit::verdict("vr_ledgebreak_test", lbTest.passed, lbTest.failed);
    lbTest.phase = LbPhase::Off;
}

// Where the hand of `arm` is (units), held or not.
[[nodiscard]] glm::vec3 lbHand(const RagdollBodies& r, int arm)
{
    const int lo = r.active.chain[static_cast<za::SizeT>(arm)][1];
    if (lo < 0)
    {
        return glm::vec3{0.f};
    }
    return glmv(b3Body_GetWorldPoint(r.body[static_cast<za::SizeT>(lo)],
                                     b3v(r.rig->bones[lo].end * (r.scale / world->m2u)))) *
           world->m2u;
}

[[nodiscard]] bool lbHolds(const RagdollBodies& r, int arm)
{
    glm::vec3 at{0.f};
    return ragactive::ledgeHand(r.active, activeParts(r), arm, at);
}

// The middle of its part farthest from both hands (units): its body, not a hand (a leg, hanging below).
[[nodiscard]] glm::vec3 lbAwayFromHands(const RagdollBodies& r)
{
    const glm::vec3 left = lbHand(r, 0), right = lbHand(r, 1);
    glm::vec3       best = world->toU(b3Body_GetWorldCenter(r.body[0]));
    float           most = -1.f;
    for (int b = 0; b < r.count; b++)
    {
        if (r.rig->bones[b].joint == ragdoll::Joint::Loose || partCut(r, b)) // (not a gun lying apart, not a cut limb)
        {
            continue;
        }
        const glm::vec3 c = world->toU(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(b)]));
        const float     d = za::min(glm::distance(c, left), glm::distance(c, right));
        if (d > most)
        {
            most = d;
            best = c;
        }
    }
    return best;
}

// The way from the player's eye to `at`.
[[nodiscard]] glm::vec3 lbFromEye(const glm::vec3& at)
{
    const edict_t*  pl  = progs::placementPlayer(Cmd_LocalSeat());
    const glm::vec3 eye = pl ? geom::vec(pl->v.origin) + geom::vec(pl->v.view_ofs) : at - glm::vec3{64.f, 0.f, 0.f};
    return glm::length(at - eye) > 1e-3f ? glm::normalize(at - eye) : glm::vec3{1.f, 0.f, 0.f};
}

// A shot's push at `at` from the player's eye: VR_ShotPush's (its momentum by kind: pellet `nail` false, else a nail's).
void lbShot(const RagdollBodies& r, const glm::vec3& at, bool nail)
{
    const glm::vec3 dir   = lbFromEye(at);
    const float     speed = vr_shot_push_speed.value > 0.f ? vr_shot_push_speed.value : 10.f;
    float           push  = vr_shot_push.value * (nail ? vr_shot_push_nail.value : vr_shot_push_pellet.value);
    push                  = push > 0.f ? push : 0.5f;
    qvr::box3d::push(EDICT_NUM(r.num), at, dir * (speed * world->m2u), push / speed, 0.f, 0.f);
}

// A blow's push at `at`: the melee's ragdoll push (an axe swung at 5 m/s: its mass and the arm's).
void lbBlow(const RagdollBodies& r, const glm::vec3& at)
{
    const glm::vec3 dir = lbFromEye(at);
    const float     arm = za::max(vr_box3d_weapon_arm_mass.value, 0.f);
    qvr::box3d::push(EDICT_NUM(r.num),
                     at,
                     dir * (5.f * world->m2u),
                     1.5f + arm,
                     za::clamp(vr_melee_ragdoll_bounce.value, 0.f, 1.f),
                     za::max(vr_melee_ragdoll_most.value, 0.f));
}

// The player moved onto the lip over the hand of `arm`, his feet 4 units over it.
void lbStomp(const RagdollBodies& r, int arm)
{
    // (Moved here and now: a `setpos` would wait behind the script's wait, and leaves him noclipping, his feet felt
    // nowhere. Walking: the script's own setpos turned noclip on.)
    edict_t* pl = progs::placementPlayer(Cmd_LocalSeat());
    if (!pl)
    {
        return;
    }
    const glm::vec3 h = lbHand(r, arm);
    pl->v.movetype    = MOVETYPE_WALK;
    store(glm::vec3{h.x, h.y, h.z + 4.f - pl->v.mins[2]}, pl->v.origin);
    store(glm::vec3{0.f}, pl->v.velocity);
    SV_LinkEdict(pl, false);
}

// The step's hit, and what its check wants: [both, left, right] holding after it, and whether it falls.
struct LbStep
{
    const char* what;
    bool        left, right, falls;
};

[[nodiscard]] LbStep lbStepOf(char seq, int step)
{
    if (seq == 'a')
    {
        switch (step)
        {
            case 0:
                return {"a pellet in its body: both hands hold", true, true, false};
            case 1:
                return {"a pellet on its left hand: the left lets go, the right holds", false, true, false};
            case 2:
                return {"the left grabs no lip again within its cooldown", false, true, false};
            case 3:
                return {"your feet on its right hand: the right lets go, none hold, it falls", false, false, true};
            default:
                break;
        }
    }
    else if (seq == 'b')
    {
        switch (step)
        {
            case 0:
                return {"an axe's blow on its right hand: the right lets go, the left holds", true, false, false};
            case 1:
                return {"a nail on its left hand: the left lets go, none hold, it falls", false, false, true};
            default:
                break;
        }
    }
    else if (seq == 'd')
    {
        // (One hand, `held`: its expectations in `left`.)
        switch (step)
        {
            case 0:
                return {"a pellet in its body: the hand it hangs by holds", true, false, false};
            case 1:
                return {"a pellet on that hand: it lets go, it falls", false, false, true};
            default:
                break;
        }
    }
    else if (seq == 'c' && step == 0)
    {
        return {"a blast beside its hands: none hold, it falls", false, false, true};
    }
    return {nullptr, false, false, false};
}

void lbHit(RagdollBodies& r)
{
    const glm::vec3 left = lbHand(r, 0), right = lbHand(r, 1);
    lbTest.pelvisZ   = world->toU(b3Body_GetWorldCenter(r.body[0])).z;
    lbTest.hitAt     = sv.qcvm.time;
    lbTest.frames    = lbSettle;
    lbTest.regrabbed = false;
    if (lbTest.seq == 'a')
    {
        switch (lbTest.step)
        {
            case 0:
                lbShot(r, lbAwayFromHands(r), false);
                break;
            case 1:
                lbShot(r, left, false);
                break;
            case 2:
                lbTest.frames = static_cast<int>(0.8f * za::max(vr_ragdoll_active_ledge_hit_cooldown.value, 0.f) * 72.f);
                break;
            case 3:
                lbStomp(r, 1);
                lbTest.frames = lbFall;
                break;
            default:
                break;
        }
    }
    else if (lbTest.seq == 'b')
    {
        switch (lbTest.step)
        {
            case 0:
                lbBlow(r, right);
                break;
            case 1:
                lbShot(r, left, true);
                lbTest.frames = lbFall;
                break;
            default:
                break;
        }
    }
    else if (lbTest.seq == 'd')
    {
        lbShot(r, lbTest.step == 0 ? lbAwayFromHands(r) : lbHand(r, lbTest.held), false);
        lbTest.frames = lbTest.step == 0 ? lbSettle : lbFall;
    }
    else if (lbTest.seq == 'c')
    {
        // (Beside the hands, out over the drop: 24 units off the line between them, away from its pelvis.)
        const glm::vec3 mid    = 0.5f * (left + right);
        const glm::vec3 pelvis = world->toU(b3Body_GetWorldCenter(r.body[0]));
        glm::vec3       out{mid.x - pelvis.x, mid.y - pelvis.y, 0.f};
        out = glm::length(out) > 1.f ? glm::normalize(out) : glm::vec3{0.f};
        qvr::box3d::blast(mid - out * 24.f - glm::vec3{0.f, 0.f, 16.f}, 60.f);
        lbTest.frames = lbFall;
    }
    lbTest.phase = LbPhase::Check;
}

void lbLook(RagdollBodies& r)
{
    const bool left = lbHolds(r, 0), right = lbHolds(r, 1);
    if (lbTest.step == 2 && left)
    {
        lbTest.regrabbed = true; // (seen holding again at any frame of its wait)
    }
    if (--lbTest.frames > 0)
    {
        return;
    }
    const LbStep s     = lbStepOf(lbTest.seq, lbTest.step);
    const float  z     = world->toU(b3Body_GetWorldCenter(r.body[0])).z;
    const bool   falls = lbTest.pelvisZ - z >= lbDrop;
    const bool hands = lbTest.seq == 'd' ? (lbTest.held == 0 ? left : right) == s.left : left == s.left && right == s.right;
    const bool ok = hands && (!s.falls || falls) && !lbTest.regrabbed;
    if (!ok)
    {
        Con_Printf("vr_ledgebreak_test: (left %s, right %s, its pelvis %.0f units down%s; %d hands knocked off)\n",
                   left ? "holds" : "let go",
                   right ? "holds" : "let go",
                   lbTest.pelvisZ - z,
                   lbTest.regrabbed ? ", the left grabbed again" : "",
                   r.active.env.knocked);
        const glm::vec3 h  = lbHand(r, 1);
        const edict_t*  pl = progs::placementPlayer(Cmd_LocalSeat());
        if (pl)
        {
            Con_Printf("vr_ledgebreak_test: (its right hand at %.0f %.0f %.0f; your box %.0f %.0f %.0f to %.0f %.0f %.0f)\n",
                       h.x,
                       h.y,
                       h.z,
                       pl->v.absmin[0],
                       pl->v.absmin[1],
                       pl->v.absmin[2],
                       pl->v.absmax[0],
                       pl->v.absmax[1],
                       pl->v.absmax[2]);
        }
    }
    lbCheck(ok, s.what);
    lbTest.step++;
    if (!lbStepOf(lbTest.seq, lbTest.step).what || !ok)
    {
        lbEnd();
        return;
    }
    lbTest.phase = LbPhase::Hit;
}
} // namespace

void ledgeBreakTestFrame()
{
    if (lbTest.phase == LbPhase::Off)
    {
        return;
    }
    if (lbTest.phase == LbPhase::Wait)
    {
        for (RagdollBodies& r : world->ragdolls)
        {
            // (Both held a moment: a hand just grabbing is still pulled in from where it was, beside its pelvis.)
            const auto settled = [&](int arm)
            {
                const ragactive::EnvHand& h = r.active.env.hand[static_cast<za::SizeT>(arm)];
                return lbHolds(r, arm) && h.touched >= 0.0 && sv.qcvm.time - h.touched > 0.3;
            };
            // (d: one hand is enough: a dying body seldom gets both onto the lip.)
            const bool one = lbTest.seq == 'd' && (settled(0) || settled(1));
            if (r.num > 0 && r.active.on && r.rig && ((settled(0) && settled(1)) || one))
            {
                lbTest.num   = r.num;
                lbTest.held  = settled(0) ? 0 : 1;
                lbTest.phase = LbPhase::Hit;
                Con_Printf("vr_ledgebreak_test: %d hangs by %s (%s)\n",
                           r.num,
                           settled(0) && settled(1) ? "both hands"
                           : settled(0)             ? "its left hand"
                                                    : "its right hand",
                           r.active.env.living ? "alive" : "dying");
                break;
            }
        }
        if (lbTest.phase == LbPhase::Wait && sv.qcvm.time > lbTest.giveUp)
        {
            lbCheck(false, "timed out: nothing hung by both hands");
            lbEnd();
        }
        return;
    }
    RagdollBodies* r = lbRagdoll();
    if (!r || !r->rig)
    {
        lbCheck(false, "its ragdoll gone");
        lbEnd();
        return;
    }
    if (lbTest.phase == LbPhase::Hit)
    {
        lbHit(*r);
    }
    else if (lbTest.phase == LbPhase::Check)
    {
        lbLook(*r);
    }
}

void ledgeBreakTest_f()
{
    if (!sv.active || !world)
    {
        Con_Printf("vr_ledgebreak_test: FAIL no Box3D world\n");
        testkit::verdict("vr_ledgebreak_test", 0, 1);
        return;
    }
    const char* a = Cmd_Argc() > 1 ? Cmd_Argv(1) : "a";
    lbTest        = LedgeBreakTest{};
    lbTest.seq    = a[0] == 'b' || a[0] == 'c' || a[0] == 'd' ? a[0] : 'a';
    lbTest.phase  = LbPhase::Wait;
    lbTest.giveUp = sv.qcvm.time + lbWaitMost;
    Con_Printf("vr_ledgebreak_test: sequence %c: waiting for a body hanging from a ledge by both hands\n", lbTest.seq);
}

} // namespace box3d::detail
