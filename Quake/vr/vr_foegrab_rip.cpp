// vr_foegrab_rip.cpp -- a held enemy's arm, leg or head torn off by the hands (vr_foegrab_rip; docs/vr-port/ROUND29.md
// "limbrip"): the pull measured, and which joint gives. What may be torn and what comes of it is the game's
// (vr_foegrab_throw.cpp VR_FoeGrab_LimbRip).

#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_box3d.hpp"
#include "vr_foegrab.hpp"
#include "vr_geom.hpp"
#include "vr_hull.hpp"
#include "vr_foegrab_internal.hpp"
#include "vr_move.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "cvars/vr_cvars_foegrab.hpp"
#include "tunables/vr_tunables_foegrab.hpp"

namespace foegrab::detail
{
namespace
{
constexpr float ripRetry = 0.5f; // s, real: a pull that tore nothing is not judged again for this long
constexpr int   noJoint  = -2;   // (ripJoint: nothing gives; -1 the neck)

// The joint of `m` that gives as a hand pulls at its part `part`, the other hand holding its part `other` (-1: not on
// this body): the neck (-1), the shoulder or hip of the limb held, or its elbow or knee when the other hand holds that
// same limb above it. noJoint: its torso, or both hands on one piece (a head held in both is the neck snap's).
[[nodiscard]] int ripJoint(edict_t* m, int part, int other)
{
    const auto on = [](za::U32 bones, int b) { return b >= 0 && b < 32 && (bones & (1u << b)) != 0u; };
    if (const za::U32 bones = box3d::limbInfo(m, 1, 0); on(bones, part))
    {
        return on(bones, other) ? noJoint : -1;
    }
    for (int limb = 0; limb < 8; limb++) // (the whole limbs, then the forearms and shins)
    {
        const int joint = static_cast<int>(box3d::limbInfo(m, 6, limb));
        if (joint <= 0)
        {
            continue;
        }
        const za::U32 bones = box3d::limbInfo(m, 4, joint);
        if (on(bones, part) && !on(bones, other))
        {
            return joint;
        }
    }
    return noJoint;
}

// A hand on a held enemy's ragdoll this frame.
struct Grip
{
    int       num{0}; // 0: none
    int       part{-1};
    int       joint{noJoint};
    glm::vec3 palm{0.f};
    glm::vec3 way{0.f}; // from where it holds the limb to where the hand pulls that point: how far the limb is behind
};

// The mean of a sample's `of` over the last vr_foegrab_rip_time s (a shorter pull counts as still before it).
template <typename Of>
[[nodiscard]] float ripMean(const RipState& s, Of&& of)
{
    const float window = za::max(vr_foegrab_rip_time.value, 0.01f);
    float       sum = 0.f, left = window;
    for (int i = 1; i <= s.count && left > 0.f; i++)
    {
        const RipSample& p  = s.ring[(s.head - i + ripSamples) % ripSamples];
        const float      dt = za::min(p.dt, left);
        sum += of(p) * dt;
        left -= dt;
    }
    return sum / window;
}

// Hand `h` of player `c` tears the limb it holds off `m`; `how` and `speed` (the pull's mean) for the log.
void limbRip(int c, edict_t* m, const Grip& g, int h, const char* how, float speed, float stretch)
{
    Holder&     hd     = holders[c];
    edict_t*    player = EDICT_NUM(c + 1);
    const bool  live   = m->v.health > 0.f;
    const float result = foegrabCallQc(bindings().foegrab.LimbRip,
                                       player,
                                       m,
                                       static_cast<float>(h),
                                       static_cast<float>(g.joint),
                                       0.f,
                                       &g.way);
    hd.rip.count       = 0;
    if (debug())
    {
        Con_Printf("foegrab: player %d's %s hand pulls at %s (%d)'s part %d, %s %.1f m/s over %.2f s, %.0f cm ahead of it: %s; %.0f kills\n",
                   c + 1,
                   handName(h),
                   PR_GetString(m->v.classname),
                   g.num,
                   g.part,
                   how,
                   speed,
                   vr_foegrab_rip_time.value,
                   stretch,
                   result >= 1.f    ? (live ? "torn off, it dies" : "torn off")
                   : result <= -1.f ? "it holds (no Quad Damage, no Berserk)"
                                    : "it holds (its kind or the settings)",
                   pr_global_struct->killed_monsters);
    }
    if (result < 1.f)
    {
        hd.rip.wait = ripRetry;
        return;
    }
    hd.rip.ent[h] = 0;
}
} // namespace

// Each frame, for player `c`: the hands holding a part of an enemy's ragdoll that lived when they took it (a limb
// grab's, a knocked-down or lifted one's). One hand alone on it: its own motion (the controller's: walking, turning by
// the stick and being carried are not in it, turning on the spot is taken out) away from the limb's joint, at
// vr_foegrab_rip_yank m/s on average over vr_foegrab_rip_time s. Both hands on it, on
// different parts: how fast they part, at vr_foegrab_rip_apart, the hand pulling harder tears its limb; two hands
// moving together (a throw, a lift, a drag) or across each other (the neck's twist) never do. And the limb must be
// taut: the hands vr_foegrab_rip_stretch cm ahead of what they hold.
void limbRipCheck(int c, float dt)
{
    RipState&     s      = holders[c].rip;
    edict_t*      player = EDICT_NUM(c + 1);
    const VrMove* move   = server::clientMove(player);
    const float   real   = realFrame(dt);
    if (vr_foegrab_rip.value <= 0.f || !move || real <= 0.f)
    {
        s.count = s.ent[0] = s.ent[1] = 0;
        return;
    }
    Grip grips[2];
    for (int h = 0; h < 2; h++)
    {
        box3d::RagdollHold rh;
        glm::vec3          held{0.f};
        if (box3d::ragdollHeld(player, h) == 1 && box3d::ragdollHold(c + 1, h, rh) && !rh.tug &&
            box3d::ragdollHoldPoint(c + 1, h, held))
        {
            grips[h].num  = rh.num;
            grips[h].part = rh.part;
            grips[h].palm = trackedPalmOf(player, *move, h);
            grips[h].way  = rh.target - held;
        }
    }
    for (int h = 0; h < 2; h++)
    {
        const int num = grips[h].num;
        if (num != s.ent[h])
        {
            s.ent[h]  = num;
            s.live[h] = num != 0 && (EDICT_NUM(num)->v.health > 0.f || (grips[1 - h].num == num && s.live[1 - h]));
            s.count   = 0;
        }
    }
    const float yaw  = move->headAngles.y - move->vrYaw;
    const float turn = s.count > 0 ? glm::radians(geom::yawDelta(yaw, s.yaw)) / real : 0.f;
    s.yaw            = yaw;
    const int punch  = hull::isFlat(player) ? (move->handSynth >> 2) & 3 : 0; // (.handsynth 4 the off hand, 8 the main)
    const int struck = punch & ~s.punch & ((grips[0].num ? 1 : 0) | (grips[1].num ? 2 : 0));
    s.punch          = punch;
    if (!grips[0].num && !grips[1].num)
    {
        return;
    }
    const float metre = cm() * 100.f;
    const bool  both  = grips[0].num != 0 && grips[0].num == grips[1].num;
    RipSample   now;
    now.dt = real;
    for (int h = 0; h < 2; h++)
    {
        Grip&     g = grips[h];
        edict_t*  m = EDICT_NUM(g.num);
        glm::vec3 joint{0.f};
        if (!g.num || !s.live[h])
        {
            continue;
        }
        g.joint        = ripJoint(m, g.part, both ? grips[1 - h].part : -1);
        const int bone = g.joint == -1 ? static_cast<int>(box3d::limbInfo(m, 3, 0)) : g.joint;
        if (g.joint == noJoint || !box3d::ragdollPieceJoint(g.num, bone, joint))
        {
            g.joint = noJoint;
            continue;
        }
        const glm::vec3 d = g.palm - joint;
        if (glm::length(d) < 0.5f)
        {
            continue;
        }
        const glm::vec3 away = glm::normalize(d);
        const glm::vec3 own  = gestureVel(*move, h);
        const glm::vec3 spin = glm::cross(glm::vec3{0.f, 0.f, turn}, (g.palm - move->headPos) / metre);
        now.own[h]           = za::min(glm::dot(own, away), glm::dot(own - spin, away));
    }
    if (both)
    {
        const glm::vec3 line = grips[0].palm - grips[1].palm;
        now.apart            = glm::length(line) < 0.5f
                                   ? 0.f
                                   : glm::dot(gestureVel(*move, 0) - gestureVel(*move, 1), glm::normalize(line));
    }
    s.ring[s.head] = now;
    s.head         = (s.head + 1) % ripSamples;
    s.count        = za::min(s.count + 1, ripSamples);
    s.wait         = za::max(s.wait - real, 0.f);
    if (s.wait > 0.f)
    {
        return;
    }
    const float stretch[2] = {glm::length(grips[0].way) / cm(), glm::length(grips[1].way) / cm()};
    const float own[2]     = {ripMean(s, [](const RipSample& p) { return p.own[0]; }),
                              ripMean(s, [](const RipSample& p) { return p.own[1]; })};
    if (debug(2))
    {
        Con_Printf("foegrab: limb pull: off hand %.2f m/s (part %d), main %.2f (part %d), apart %.2f; stretched %.0f and %.0f cm\n",
                   own[0],
                   grips[0].part,
                   own[1],
                   grips[1].part,
                   ripMean(s, [](const RipSample& p) { return p.apart; }),
                   stretch[0],
                   stretch[1]);
    }
    // (Flat-screen play has no hand of its own to yank with: the punch key, a hand that holds it told to strike, is the
    // hard yank.)
    if (const int held = (grips[0].joint != noJoint ? 1 : 0) | (grips[1].joint != noJoint ? 2 : 0); struck != 0 && held != 0)
    {
        const int h = (held & 2) != 0 ? 1 : 0;
        limbRip(c,
                EDICT_NUM(grips[h].num),
                grips[h],
                h,
                "the punch key's yank, taken as",
                za::max(vr_foegrab_rip_yank.value, 0.1f),
                stretch[h]);
        return;
    }
    if (both)
    {
        const float apart  = ripMean(s, [](const RipSample& p) { return p.apart; });
        const float off    = stretch[0] + stretch[1];
        const bool  can[2] = {grips[0].joint != noJoint, grips[1].joint != noJoint};
        if ((can[0] || can[1]) && apart >= za::max(vr_foegrab_rip_apart.value, 0.1f) && off >= vr_foegrab_rip_stretch.value)
        {
            const int h = !can[0] || (can[1] && own[1] > own[0]) ? 1 : 0;
            limbRip(c, EDICT_NUM(grips[h].num), grips[h], h, "both hands apart at", apart, off);
        }
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        if (grips[h].joint != noJoint && own[h] >= za::max(vr_foegrab_rip_yank.value, 0.1f) &&
            stretch[h] >= vr_foegrab_rip_stretch.value)
        {
            limbRip(c, EDICT_NUM(grips[h].num), grips[h], h, "one hand's yank at", own[h], stretch[h]);
            return;
        }
    }
}
} // namespace foegrab::detail
