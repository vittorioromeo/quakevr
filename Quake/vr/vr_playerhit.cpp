// vr_playerhit.cpp -- shots meet the other players' bodies as they are drawn: see vr_playerhit.hpp.

#include "vr_playerhit_geometry.hpp"
#include "vr_playerhit.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "world.h"

#include "vr_avatar.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "vr_hitmodel.hpp"
#include "vr_hull.hpp"
#include "vr_mpavatar.hpp"
#include "vr_region_shared.h"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_testkit.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


namespace qvr::playerhit
{

bool serverShape(edict_t* ent, Shape& out)
{
    if (vr_hit_player_shape.value == 0.f || !sv.active || !ent || ent->free || ent->v.health <= 0.f ||
        static_cast<int>(ent->v.solid) == SOLID_NOT)
    {
        return false;
    }
    const progs::ServerVm vm; // (the view's Show Hit Zones too: its edicts numbered by the server's VM)
    const int             slot = NUM_FOR_EDICT(ent) - 1;
    Pose                  p;
    if (slot < 0 || slot >= svs.maxclients || !server::avatarPose(slot, p))
    {
        return false;
    }
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    build(p, origin, out);
    avatar::Skeleton k;
    glm::vec3        shift{0.f};
    if (drawnBody(slot + 1, p, origin, k, shift))
        onSkeleton(k, shift, out);
    // (the leniency, vr_hit_player_fatten: every part a little thicker for what shoots at him)
    const float fatten = za::max(0.f, vr_hit_player_fatten.value);
    for (int i = 0; i < out.n; i++)
    {
        out.c[i].r += fatten;
    }
    return true;
}

namespace
{

// vr_hitzones_aim [frames]: the test (mp_dm_hitzones, a listen host with a passive armed bot drawn): shots from round
// the bot at what is drawn of it, judged by the server as a shot is (SV_Move, a gun's precise trace; the zone QC would
// take). The head (its middle and the helmet's top) hits the head from every side; the main forearm hits an arm; a shot
// beside it (its radius, the tolerance and 3 units out) and one at the weapon's muzzle from the side miss the bot. Also
// how far the shape's joints are from the drawn skeleton's. Waits for the bot drawn (a frame a try, `frames` at most:
// "timed out"). `hitzones_aim: N passed, M failed`.
testkit::Tally aimTally;

// The tests' shooting range round a bot `ent` (facing f, its left l) whose shape is `s`: shots from `eye`'s height.
struct Range
{
    edict_t*     ent{nullptr};
    edict_t*     shooter{nullptr};
    const Shape* s{nullptr};
    glm::vec3    eye{0.f}, f{0.f}, l{0.f};

    // How far out from the eyes at `deg` round it (0 its front, 90 its left) the map lets a shooter stand: 80 units,
    // else 64, 48 or 32 (a wall nearer).
    [[nodiscard]] float reach(float deg) const
    {
        const float a = deg * (3.14159265f / 180.f);
        for (const float d : {80.f, 64.f, 48.f, 32.f})
        {
            const glm::vec3 p = eye + (f * za::cos(a) + l * za::sin(a)) * (d + 8.f);
            vec3_t          st{p.x, p.y, p.z}, en{eye.x, eye.y, eye.z}; // (as the shots go: from there, by the shooter)
            const trace_t   tr = SV_Move(st, vec3_origin, vec3_origin, en, MOVE_NOMONSTERS, shooter);
            if (tr.fraction >= 1.f && !tr.startsolid)
            {
                return d;
            }
        }
        return 24.f;
    }

    // Shoot from `deg` round the bot, reach(deg) out at the eyes' height, at `target`: whether it met the bot, and
    // `zone` what of it. (`level`: from the target's own height, square to the bot: a shot beside its arm passes on
    // beside its legs.)
    [[nodiscard]] glm::vec3 from(float deg, const glm::vec3& target, bool level = false) const
    {
        const float a = deg * (3.14159265f / 180.f);
        return eye + (f * za::cos(a) + l * za::sin(a)) * reach(deg) + glm::vec3{0.f, 0.f, level ? target.z - eye.z : 0.f};
    }

    bool shoot(float deg, const glm::vec3& target, int& zone, bool level = false) const
    {
        return shootFrom(from(deg, target, level), target, zone, deg);
    }

    // (`deg`: for the report)
    bool shootFrom(const glm::vec3& from, const glm::vec3& target, int& zone, float deg) const
    {
        const glm::vec3 dir = glm::normalize(target - from);
        vec3_t st{from.x, from.y, from.z}, en{target.x + dir.x * 64.f, target.y + dir.y * 64.f, target.z + dir.z * 64.f};
        const trace_t tr = SV_Move(st, vec3_origin, vec3_origin, en, MOVE_NORMAL | MOVE_HITMODEL, shooter);
        // (not the bot: -1 nothing met, else -(10 + the edict met) -- 10 the world -- for the report)
        zone = tr.fraction >= 1.f ? -1 : -(10 + (tr.ent ? NUM_FOR_EDICT(tr.ent) : 0));
        if (tr.ent == ent)
        {
            float           t = 1.f;
            glm::vec3       point, normal;
            const glm::vec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
            zone = segment(*s,
                           at - dir * 16.f,
                           at + dir * 48.f,
                           hitmodel::tolerance(hitmodel::Class::Guns) + 0.5f,
                           1.f,
                           t,
                           point,
                           normal,
                           zone)
                       ? zone
                       : -2;
        }
        else
        {
            // (what the shape alone says of the same line, and where the shot stopped)
            float      t = 1.f;
            glm::vec3  point, normal;
            int        z   = -1;
            const bool own = segment(*s,
                                     from,
                                     glm::vec3{en[0], en[1], en[2]},
                                     hitmodel::tolerance(hitmodel::Class::Guns),
                                     1.f,
                                     t,
                                     point,
                                     normal,
                                     z);
            Con_Printf("(from %.0f: the shape alone %d at %.2f zone %d; the shot stopped at %.2f)\n",
                       deg,
                       own ? 1 : 0,
                       t,
                       z,
                       tr.fraction);
        }
        return tr.ent == ent;
    }
};

void aimCheck(bool ok, const char* what)
{
    aimTally.check(ok);
    Con_Printf("hitzones_aim: %s %s\n", ok ? "PASS" : "FAIL", what);
}

void aim_f()
{
    const int frames = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 600;
    if (!sv.active && frames > 0)
    {
        Cbuf_AddText(va("wait;vr_hitzones_aim %d\n", frames - 1)); // (the scene's map still loading)
        return;
    }
    const progs::ServerVm vm;
    int                   bot = 0;
    for (int e = 1; sv.active && e <= svs.maxclients && !bot; e++)
    {
        avatar::Skeleton k;
        glm::vec3        butt, muzzle, hand;
        bot = server::isBot(e - 1) && mpavatar::drawnSkeleton(e, k) &&
                      mpavatar::drawnWeapon(e, HAND_MAIN, butt, muzzle, hand)
                  ? e
                  : 0;
    }
    if (!bot)
    {
        if (frames <= 0)
        {
            aimTally.reset();
            aimCheck(false, "timed out (no armed bot drawn)");
            aimTally.verdict("hitzones_aim");
            return;
        }
        Cbuf_AddText(va("wait;vr_hitzones_aim %d\n", frames - 1));
        return;
    }
    aimTally.reset();
    edict_t* const   ent     = EDICT_NUM(bot);
    edict_t* const   shooter = progs::placementPlayer(Cmd_LocalSeat());
    avatar::Skeleton k;
    glm::vec3        butt, muzzle, hand;
    Shape            s;
    if (!mpavatar::drawnSkeleton(bot, k) || !mpavatar::drawnWeapon(bot, HAND_MAIN, butt, muzzle, hand) ||
        !serverShape(ent, s))
    {
        aimCheck(false, "the bot's shape");
        aimTally.verdict("hitzones_aim");
        return;
    }
    const float     m = k.m2w;
    const glm::vec3 up{0.f, 0.f, 1.f};
    // The shape's joints against the drawn ones (units).
    {
        const auto      dist    = [](const glm::vec3& a, const glm::vec3& b) { return glm::length(a - b); };
        const float     sh      = za::max(dist(s.c[2].a, k.shoulder[HAND_OFF]), dist(s.c[6].a, k.shoulder[HAND_MAIN]));
        const float     el      = za::max(dist(s.c[2].b, k.elbow[HAND_OFF]), dist(s.c[6].b, k.elbow[HAND_MAIN]));
        const float     wr      = za::max(dist(s.c[3].b, k.wrist[HAND_OFF]), dist(s.c[7].b, k.wrist[HAND_MAIN]));
        const float     an      = za::max(dist(s.c[5].b, k.ankle[0]), dist(s.c[9].b, k.ankle[1]));
        const float     pe      = dist(s.c[1].b, k.pelvis);
        const glm::vec3 headMid = 0.5f * (k.headJoint + k.headEye) + up * (0.03f * m);
        const float     hd      = dist(s.c[0].a, headMid);
        Con_Printf(
            "hitzones_aim: joints off the drawn: head %.1f shoulders %.1f elbows %.1f wrists %.1f pelvis %.1f ankles "
            "%.1f (m2w %.1f)\n",
            hd,
            sh,
            el,
            wr,
            pe,
            an,
            m);
        // (the main arm in its frame from its drawn eyes: forward, left, up)
        const float     y = ent->v.v_angle[YAW] * (3.14159265f / 180.f);
        const glm::vec3 fw{za::cos(y), za::sin(y), 0.f}, lf{-fw.y, fw.x, 0.f};
        const auto      loc = [&](const glm::vec3& p)
        {
            const glm::vec3 d = p - k.headEye;
            return va("%.1f %.1f %.1f", glm::dot(d, fw), glm::dot(d, lf), d.z);
        };
        Con_Printf("hitzones_aim: main arm drawn: shoulder %s", loc(k.shoulder[HAND_MAIN]));
        Con_Printf(" elbow %s", loc(k.elbow[HAND_MAIN]));
        Con_Printf(" wrist %s; shape:", loc(k.wrist[HAND_MAIN]));
        Con_Printf(" elbow %s", loc(s.c[6].b));
        Con_Printf(" hand %s\n", loc(s.c[7].b));
        aimCheck(hd < 3.f && sh < 3.f && pe < 4.f && an < 5.f && el < 6.f && wr < 6.f, "the shape on the drawn skeleton");
    }
    const float     yaw = ent->v.v_angle[YAW] * (3.14159265f / 180.f);
    const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f}, l{-f.y, f.x, 0.f};
    const glm::vec3 centre{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const glm::vec3 eye        = centre + glm::vec3{0.f, 0.f, k.headEye.z - centre.z};
    const glm::vec3 headMid    = 0.5f * (k.headJoint + k.headEye) + up * (0.03f * m);
    const glm::vec3 helmet     = headMid + up * (0.08f * m);
    const glm::vec3 forearm    = 0.5f * (k.elbow[HAND_MAIN] + k.wrist[HAND_MAIN]);
    const glm::vec3 nearMuzzle = butt + (muzzle - butt) * 0.9f;
    const Range     range{ent, shooter, &s, eye, f, l};
    const auto      reach = [&](float deg) { return range.reach(deg); };
    const auto      shoot = [&](float deg, const glm::vec3& target, int& zone, bool level = false)
    { return range.shoot(deg, target, zone, level); };
    int zone = 0;
    for (const float deg : {0.f, 45.f, 90.f, -90.f, -45.f, 150.f})
    {
        const bool hitMid = shoot(deg, headMid, zone);
        aimCheck(hitMid && zone == VR_REGION_HEAD,
                 va("head's middle from %.0f: met %d zone %d", deg, hitMid ? 1 : 0, zone));
        const bool hitTop = shoot(deg, helmet, zone);
        aimCheck(hitTop && zone == VR_REGION_HEAD, va("helmet's top from %.0f: met %d zone %d", deg, hitTop ? 1 : 0, zone));
    }
    for (const float deg : {0.f, -45.f, -90.f})
    {
        const bool hit = shoot(deg, forearm, zone);
        aimCheck(hit && zone == VR_REGION_ARM, va("main forearm from %.0f: met %d zone %d", deg, hit ? 1 : 0, zone));
    }
    for (const float deg : {0.f, -45.f})
    {
        // (out from the forearm, away from the body, square to the shot and the forearm)
        const float     a    = deg * (3.14159265f / 180.f);
        const glm::vec3 from = eye + (f * za::cos(a) + l * za::sin(a)) * reach(deg);
        const glm::vec3 axis = glm::normalize(k.wrist[HAND_MAIN] - k.elbow[HAND_MAIN]);
        glm::vec3       out  = glm::cross(glm::normalize(forearm - from), axis);
        out                  = glm::normalize(out) * (glm::dot(out, -l) >= 0.f ? 1.f : -1.f);
        const float gap = armRadius * m + hitmodel::tolerance(hitmodel::Class::Guns) + vr_hit_player_fatten.value + 3.f;
        const bool  hit = shoot(deg, forearm + out * gap, zone, true);
        // (from its front nothing is behind it; from across its corner the shot goes on into the thigh drawn behind the
        // hanging hand: a leg hit, not the arm's)
        aimCheck(deg == 0.f ? !hit : zone != VR_REGION_ARM,
                 va("%.1f units beside the main forearm from %.0f: met %d zone %d", gap, deg, hit ? 1 : 0, zone));
    }
    for (const float deg : {90.f, -90.f})
    {
        const bool hit = shoot(deg, nearMuzzle, zone);
        aimCheck(!hit, va("the weapon's muzzle from %.0f: met %d zone %d", deg, hit ? 1 : 0, zone));
    }
    aimTally.verdict("hitzones_aim");
}

// vr_hitpose_test [shots] (playerhitpose; scene mp_dm_hitzones: a listen host with a passive armed bot drawn): the bot put
// standing, leaning (its head 10 units to its left), crouched (16 down) and lying (prone, its eyes vr_flat_prone_eye over
// its feet), each held until its drawn body keeps still (18 frames; 900 at most: "timed out"). In each pose: (a) every
// zone capsule's ends on the drawn bones (within 1 unit; the head sphere round the drawn head) and the pose really drawn;
// (b) shots judged by the server (Range, as vr_hitzones_aim's) at the drawn head, torso, thigh and forearm meet that zone;
// shots just outside the head and the shin (their radius, the guns' tolerance, the fattening and 2 units) miss the bot.
// Lying, also (botliearms): its arms in the lying body (no joint over its eyes by more than lieArmOverEye, none under the
// floor, the wrists ahead of the shoulders).
// `shots`: a screenshot in each pose (Show Hit Zones on, the scene's); `top`: the same, seen from over the bot (you
// noclipped there, looking down). `hitpose: N passed, M failed`.
constexpr const char* poseNames[]   = {"standing", "leaning", "crouched", "lying"};
constexpr int         poseCount     = 4;
constexpr float       lieArmOverEye = 4.f;  // units a lying body's elbow or wrist may be over its drawn eyes
constexpr float       topViewHeight = 72.f; // `top`: your eyes over the bot's origin, units

struct PoseTest
{
    int            phase{-1}; // 0 finding the bot, 1 settling, 2 its screenshot taken; -1 off
    int            pose{0};
    int            bot{0};
    int            frames{0}; // in this phase
    int            still{0};  // frames the drawn body kept still
    glm::vec3      last[6]{};
    glm::vec3      viewOfs{0.f};     // the bot's own, put back after
    float          standPelvis{0.f}; // its drawn pelvis over its origin standing
    bool           shots{false};
    bool           top{false}; // the shots from over the bot
    testkit::Tally tally;
};
PoseTest poseTest; // seat-shared: a test of the server's bot, run once from the console

void poseCheck(bool ok, const char* what)
{
    poseTest.tally.check(ok);
    Con_Printf("hitpose: %s %s: %s\n", ok ? "PASS" : "FAIL", poseNames[poseTest.pose], what);
}

// The bot in pose `pose` (the server's VM): its eyes moved, its box crouched or lying as a client's head would have it.
void poseApply(int pose)
{
    edict_t* const ent = EDICT_NUM(poseTest.bot);
    Pose           p;
    glm::vec3      ofs = poseTest.viewOfs;
    const float    yaw = ent->v.v_angle[YAW] * (3.14159265f / 180.f);
    // (leaning: its head out and a little down, its body sent as a lean held, as a leaning player's client sends his)
    server::testBotLean(pose == 1 ? poseTest.bot - 1 : -1, 1.f);
    if (pose == 1)
    {
        ofs += glm::vec3{-za::sin(yaw), za::cos(yaw), 0.f} * 10.f - glm::vec3{0.f, 0.f, 3.f};
    }
    else if (pose == 2)
    {
        ofs.z -= 16.f;
    }
    else if (pose == 3 && server::avatarPose(poseTest.bot - 1, p))
    {
        // (its avatar's eyes are its view_ofs raised to the default player's height: under that raise, the lying eyes)
        const float raise = p.head.z - ent->v.view_ofs[2];
        ofs.z             = ent->v.mins[2] + za::clamp(vr_flat_prone_eye.value, 6.f, 16.f) - raise;
    }
    for (int i = 0; i < 3; i++)
    {
        ent->v.view_ofs[i] = ofs[i];
    }
    if (server::avatarPose(poseTest.bot - 1, p))
    {
        hull::updateCrouch(ent, glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]} + p.head, true);
    }
}

// Pose `poseTest.pose` held: its checks.
void poseChecks()
{
    edict_t* const   ent     = EDICT_NUM(poseTest.bot);
    edict_t* const   shooter = progs::placementPlayer(Cmd_LocalSeat());
    avatar::Skeleton k;
    glm::vec3        placed;
    Shape            s;
    if (!mpavatar::drawnBodyAnySeat(poseTest.bot, k, placed) || !serverShape(ent, s) || s.n < 10)
    {
        poseCheck(false, va("the bot's drawn body and shape (%d capsules)", s.n));
        return;
    }
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const glm::vec3 shift = origin - placed;
    const float     m = k.m2w, fatten = za::max(0.f, vr_hit_player_fatten.value);
    // (the drawn joints where the server has him)
    const auto at         = [&](const glm::vec3& v) { return v + shift; };
    const auto dist       = [](const glm::vec3& a, const glm::vec3& b) { return glm::length(a - b); };
    const auto offSegment = [](const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
    {
        const glm::vec3 ba = b - a;
        const float u = glm::dot(ba, ba) > 1e-6f ? za::clamp(glm::dot(p - a, ba) / glm::dot(ba, ba), 0.f, 1.f) : 0.f;
        return glm::length(p - (a + ba * u));
    };
    // (a) The capsules' ends on the drawn bones.
    float       worst     = 0.f;
    const char* worstName = "";
    const auto  bone      = [&](float d, const char* name)
    {
        worstName = d > worst ? name : worstName;
        worst     = za::max(worst, d);
    };
    bone(dist(s.c[1].a, at(0.5f * (k.shoulder[0] + k.shoulder[1]))), "torso top");
    bone(dist(s.c[1].b, at(k.pelvis)), "pelvis");
    for (int h = 0; h < 2; h++)
    {
        const int hand = h == 0 ? HAND_OFF : HAND_MAIN;
        bone(dist(s.c[2 + 4 * h].a, at(k.shoulder[hand])), "shoulder");
        bone(dist(s.c[2 + 4 * h].b, at(k.elbow[hand])), "elbow");
        bone(dist(s.c[3 + 4 * h].a, at(k.elbow[hand])), "elbow");
        bone(offSegment(at(k.wrist[hand]), s.c[3 + 4 * h].a, s.c[3 + 4 * h].b), "wrist");
        bone(dist(s.c[4 + 4 * h].a, at(k.hip[h])), "hip");
        bone(dist(s.c[4 + 4 * h].b, at(k.knee[h])), "knee");
        bone(dist(s.c[5 + 4 * h].a, at(k.knee[h])), "knee");
        bone(dist(s.c[5 + 4 * h].b, at(k.ankle[h])), "ankle");
        if (s.n >= 12)
        {
            bone(dist(s.c[10 + h].a, at(k.ankle[h])), "ankle");
            bone(dist(s.c[10 + h].b, at(k.toe[h])), "toe");
        }
    }
    const float headR = s.c[0].r - fatten;
    const float eyeIn = dist(s.c[0].a, at(k.headEye)), baseIn = dist(s.c[0].a, at(k.headJoint));
    poseCheck(worst < 1.f && eyeIn < headR && baseIn < headR + 1.f,
              va("zones on the drawn bones: worst %.2f (%s); the head sphere (r %.1f) %.1f from the drawn eyes, %.1f from the "
                 "skull's base",
                 worst,
                 worstName,
                 headR,
                 eyeIn,
                 baseIn));
    // The pose really drawn: leaning, the head out to the side of the pelvis; crouched, the pelvis lower; lying, the
    // trunk laid along the floor.
    const glm::vec3 trunk    = k.headJoint - k.pelvis;
    const float     pelvisUp = k.pelvis.z - placed.z, side = glm::length(glm::vec2{trunk});
    poseTest.standPelvis = poseTest.pose == 0 ? pelvisUp : poseTest.standPelvis;
    const bool drawn     = poseTest.pose == 0   ? side < 0.25f * glm::length(trunk)
                           : poseTest.pose == 1 ? side > 0.2f * glm::length(trunk)
                           : poseTest.pose == 2 ? pelvisUp < poseTest.standPelvis - 6.f
                                                : za::abs(trunk.z) < 0.5f * glm::length(trunk);
    poseCheck(drawn,
              va("drawn so: trunk %.1f long, %.1f to the side, %.1f up; pelvis %.1f over the origin (standing %.1f)",
                 glm::length(trunk),
                 side,
                 trunk.z,
                 pelvisUp,
                 poseTest.standPelvis));
    // (where its feet are drawn: the floor under its origin, its box's bottom, the drawn ankles and knees)
    vec3_t      floorFrom{origin.x, origin.y, origin.z}, floorTo{origin.x, origin.y, origin.z - 128.f};
    const float floorUp = SV_Move(floorFrom, vec3_origin, vec3_origin, floorTo, MOVE_NOMONSTERS, shooter).endpos[2] -
                          origin.z;
    Con_Printf(
        "hitpose: %s: over the origin: floor %.1f, box bottom %.1f, ankles %.1f %.1f, knees %.1f %.1f, toes %.1f "
        "%.1f, eyes %.1f (sole %.1f)\n",
        poseNames[poseTest.pose],
        floorUp,
        ent->v.mins[2],
        k.ankle[0].z - placed.z,
        k.ankle[1].z - placed.z,
        k.knee[0].z - placed.z,
        k.knee[1].z - placed.z,
        k.toe[0].z - placed.z,
        k.toe[1].z - placed.z,
        k.headEye.z - placed.z,
        k.sole[0]);
    if (poseTest.pose == 3)
    {
        // (botliearms) Lying, its arms in the lying body's envelope: no elbow or wrist over the drawn eyes by more than
        // lieArmOverEye (a gun aimed lying is held at the eyes' height, the arms propped under it; before, the arms
        // reached up to its hands at standing height, 30 over its eyes), none under the floor, and the hands in front
        // of the shoulders (along the body to its head: held out ahead, or along and under it -- not raised off it).
        const float     yawR = ent->v.v_angle[YAW] * (3.14159265f / 180.f);
        const glm::vec3 bf{za::cos(yawR), za::sin(yawR), 0.f}, bl{-bf.y, bf.x, 0.f};
        const glm::vec3 shoulders = 0.5f * (k.shoulder[0] + k.shoulder[1]);
        float           over = -1e9f, under = 1e9f;
        for (int h = 0; h < 2; h++)
        {
            for (const glm::vec3& j : {k.elbow[h], k.wrist[h]})
            {
                over  = za::max(over, j.z - k.headEye.z);
                under = za::min(under, j.z - placed.z - floorUp);
            }
            const glm::vec3 w = k.wrist[h] - k.headEye, sh = k.shoulder[h] - k.headEye;
            Con_Printf(
                "hitpose: lying arm %d (from the drawn eyes: ahead, left, up): shoulder %.1f %.1f %.1f, elbow %.1f "
                "%.1f %.1f, wrist %.1f %.1f %.1f\n",
                h,
                glm::dot(sh, bf),
                glm::dot(sh, bl),
                sh.z,
                glm::dot(k.elbow[h] - k.headEye, bf),
                glm::dot(k.elbow[h] - k.headEye, bl),
                k.elbow[h].z - k.headEye.z,
                glm::dot(w, bf),
                glm::dot(w, bl),
                w.z);
        }
        const glm::vec3 p = k.pelvis - k.headEye;
        Con_Printf("hitpose: lying pelvis from the drawn eyes: %.1f %.1f %.1f; eyes %.1f over the floor\n",
                   glm::dot(p, bf),
                   glm::dot(p, bl),
                   p.z,
                   k.headEye.z - placed.z - floorUp);
        const float wristsAhead = za::min(glm::dot(k.wrist[0] - shoulders, bf), glm::dot(k.wrist[1] - shoulders, bf));
        poseCheck(over <= lieArmOverEye && under >= -1.f && wristsAhead >= 0.f,
                  va("the arms in the lying body: highest joint %.1f over the drawn eyes (at most %.0f), lowest %.1f over the "
                     "floor, the wrists %.1f ahead of the shoulders at least",
                     over,
                     lieArmOverEye,
                     under,
                     wristsAhead));
    }
    // (b) Shots at the drawn body, judged by the server (SV_Move, a gun's precise trace). Each from the first of 16 places
    // round it (8 ways, from a standing player's eyes over its origin and from 40 units over them) with a clear line: the
    // world out of its way and, of the shape, the part aimed at met first -- the drawn body's other parts can hide one (a
    // crouched bot's arm beside its head, a lying bot's arms reaching up to its hands). Just outside a part: a line the shape
    // says passes it by, the server missing the bot too. None found: a failure (the part not where it is drawn).
    const float     yaw = ent->v.v_angle[YAW] * (3.14159265f / 180.f);
    const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f}, l{-f.y, f.x, 0.f}, up{0.f, 0.f, 1.f};
    const Range     low{ent, shooter, &s, origin + up * 22.f, f, l};
    const Range     high{ent, shooter, &s, origin + up * 62.f, f, l};
    const float     tol = hitmodel::tolerance(hitmodel::Class::Guns);
    // (a clear place to shoot at `target` from, for zone `want`, -1 a miss)
    int        walled = 0; // (places the world hid it from)
    const auto place  = [&](const glm::vec3& target, int want, glm::vec3& from, float& deg)
    {
        walled = 0;
        for (const Range* r : {&low, &high})
        {
            for (int i = 0; i < 8; i++)
            {
                deg  = static_cast<float>(i) * 45.f;
                from = r->from(deg, target);
                vec3_t        st{from.x, from.y, from.z}, en{target.x, target.y, target.z};
                const trace_t tr = SV_Move(st, vec3_origin, vec3_origin, en, MOVE_NOMONSTERS, shooter);
                if (tr.fraction < 1.f || tr.startsolid)
                {
                    walled++;
                    continue;
                }
                float     t = 1.f;
                glm::vec3 point, normal;
                int       z = -1;
                // (as the server judges: a hit's zone with the half unit more the shot's zone takes, Range::shootFrom)
                const bool met = segment(s,
                                         from,
                                         target + glm::normalize(target - from) * 64.f,
                                         want < 0 ? tol : tol + 0.5f,
                                         1.f,
                                         t,
                                         point,
                                         normal,
                                         z);
                if (want < 0 ? !met : (met && z == want))
                {
                    return true;
                }
            }
        }
        return false;
    };
    const auto expect = [&](const glm::vec3& target, int want, const char* what)
    {
        glm::vec3 from{0.f};
        float     deg = 0.f;
        if (!place(target, want, from, deg))
        {
            // (and how far over the floor under it the target is)
            vec3_t        st{target.x, target.y, origin.z}, en{target.x, target.y, origin.z - 128.f};
            const trace_t down = SV_Move(st, vec3_origin, vec3_origin, en, MOVE_NOMONSTERS, shooter);
            poseCheck(false,
                      va("%s: no clear line from 16 places (%d walled; %.1f over the floor)",
                         what,
                         walled,
                         target.z - down.endpos[2]));
            return;
        }
        int        zone = 0;
        const bool hit  = low.shootFrom(from, target, zone, deg);
        poseCheck(want < 0 ? !hit : hit && zone == want,
                  va("%s from %.0f%s: met %d zone %d", what, deg, from.z > origin.z + 40.f ? " (high)" : "", hit ? 1 : 0, zone));
    };
    const bool      lying = poseTest.pose == 3;
    const glm::vec3 head  = at(headCentre(k));
    const glm::vec3 shin  = at(0.5f * (k.knee[0] + k.ankle[0]));
    expect(head, VR_REGION_HEAD, "the drawn head");
    expect(at(0.25f * (k.shoulder[0] + k.shoulder[1]) + 0.5f * k.pelvis), VR_REGION_BODY, "the drawn torso");
    expect(at(0.5f * (k.elbow[HAND_MAIN] + k.wrist[HAND_MAIN])), VR_REGION_ARM, "the drawn main forearm");
    expect(at(0.5f * (k.shoulder[HAND_OFF] + k.elbow[HAND_OFF])), VR_REGION_ARM, "the drawn off upper arm");
    // (the legs at their tops: lying, a drawn leg's bone can be at the floor, half of it under it)
    const glm::vec3 legTop = up * (0.6f * legRadius * m);
    expect(at(0.5f * (k.hip[0] + k.knee[0])) + legTop, VR_REGION_LEG, "the drawn left thigh");
    expect(shin + legTop, VR_REGION_LEG, "the drawn left shin");
    const float headGap = headR + tol + fatten + 2.f, legGap = legRadius * m + tol + fatten + 2.f;
    expect(head + up * headGap, -1, va("%.1f units over the drawn head", headGap));
    {
        // (beside it: to its left, else its right, behind it, in front of it -- an arm raised beside it can hide a side)
        const glm::vec3 sides[4] = {l, -l, -f, f};
        const char*     names[4] = {"left of", "right of", "behind", "in front of"};
        int             pick     = 0;
        for (glm::vec3 from{0.f}; pick < 3; pick++)
        {
            float deg = 0.f;
            if (place(head + sides[pick] * headGap, -1, from, deg))
            {
                break;
            }
        }
        expect(head + sides[pick] * headGap, -1, va("%.1f units %s the drawn head", headGap, names[pick]));
    }
    // (out to its left; lying, over it)
    expect(shin + (lying ? up : l) * legGap, -1, va("%.1f units %s the drawn left shin", legGap, lying ? "over" : "left of"));
}

// vr_hitpose_test lie / stand (Debug > Lay Bots Down, Stand Bots Up; botliearms): every bot laid down as the test's
// lying pose lays it (its eyes vr_flat_prone_eye over its feet, its box a lying one) and left so, or stood up again: a
// test aid, to look at a lying bot's body, arms and hit zones.
void layBots(bool lie)
{
    if (!sv.active)
    {
        Con_Printf("vr_hitpose_test %s: no game\n", lie ? "lie" : "stand");
        return;
    }
    const progs::ServerVm vm;
    int                   n = 0;
    for (int e = 1; e <= svs.maxclients; e++)
    {
        edict_t* const ent = EDICT_NUM(e);
        if (Pose p; server::isBot(e - 1) && server::avatarPose(e - 1, p))
        {
            const float raise  = p.head.z - ent->v.view_ofs[2];
            ent->v.view_ofs[2] = lie ? ent->v.mins[2] + za::clamp(vr_flat_prone_eye.value, 6.f, 16.f) - raise
                                     : static_cast<float>(DEFAULT_VIEWHEIGHT);
            if (server::avatarPose(e - 1, p))
            {
                hull::updateCrouch(ent, glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]} + p.head, true);
                n++;
            }
        }
    }
    Con_Printf("vr_hitpose_test %s: %d bots\n", lie ? "lie" : "stand", n);
}

void hitpose_f()
{
    PoseTest& t = poseTest;
    if (Cmd_Argc() > 1 && (!q_strcasecmp(Cmd_Argv(1), "lie") || !q_strcasecmp(Cmd_Argv(1), "stand")))
    {
        layBots(!q_strcasecmp(Cmd_Argv(1), "lie"));
        return;
    }
    const bool step = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "step");
    if (!step)
    {
        t       = PoseTest{};
        t.phase = 0;
        t.top   = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "top");
        t.shots = t.top || (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots"));
        Cbuf_AddText("wait;vr_hitpose_test step\n");
        return;
    }
    if (t.phase < 0)
    {
        return;
    }
    t.frames++;
    const auto again  = [] { Cbuf_AddText("wait;vr_hitpose_test step\n"); };
    const auto finish = [&]
    {
        // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): analyzer: a [&] capture/reference seen as unset
        if (t.bot && sv.active)
        {
            const progs::ServerVm vm;
            t.pose = 0;
            poseApply(0); // (standing again)
        }
        t.phase = -1;
        t.tally.verdict("hitpose");
    };
    if (!sv.active)
    {
        if (t.frames > 900)
        {
            poseCheck(false, "timed out (no game)");
            finish();
            return;
        }
        again();
        return;
    }
    const progs::ServerVm vm;
    if (t.phase == 0)
    {
        for (int e = 1; e <= svs.maxclients && !t.bot; e++)
        {
            avatar::Skeleton k;
            glm::vec3        placed;
            t.bot = server::isBot(e - 1) && mpavatar::drawnBodyAnySeat(e, k, placed) ? e : 0;
        }
        if (!t.bot)
        {
            if (t.frames > 900)
            {
                poseCheck(false, "timed out (no bot drawn)");
                finish();
                return;
            }
            again();
            return;
        }
        edict_t* const ent = EDICT_NUM(t.bot);
        t.viewOfs          = glm::vec3{ent->v.view_ofs[0], ent->v.view_ofs[1], ent->v.view_ofs[2]};
        if (t.shots)
        {
            // (its left side to you, for the pictures: a lean and a lying body seen across)
            ent->v.angles[YAW] = ent->v.v_angle[YAW] = anglemod(ent->v.v_angle[YAW] + 90.f);
        }
        if (edict_t* const you = progs::placementPlayer(Cmd_LocalSeat()); t.top && you)
        {
            // (you over it, noclipped, looking straight down: setpos's way, which a deathmatch refuses)
            you->v.movetype = MOVETYPE_NOCLIP;
            for (int i = 0; i < 3; i++)
            {
                you->v.velocity[i] = 0.f;
            }
            you->v.origin[0]     = ent->v.origin[0];
            you->v.origin[1]     = ent->v.origin[1];
            you->v.origin[2]     = ent->v.origin[2] + topViewHeight - you->v.view_ofs[2];
            you->v.angles[PITCH] = 89.f;
            you->v.angles[YAW]   = ent->v.v_angle[YAW];
            you->v.angles[ROLL]  = 0.f;
            you->v.fixangle      = 1;
            SV_LinkEdict(you, false);
        }
        t.phase  = 1;
        t.frames = t.still = 0;
        poseApply(t.pose);
        again();
        return;
    }
    if (t.phase == 2)
    {
        t.pose++;
        if (t.pose >= poseCount)
        {
            finish();
            return;
        }
        t.phase  = 1;
        t.frames = t.still = 0;
        poseApply(t.pose);
        again();
        return;
    }
    // Settling: the drawn body's head, pelvis, ankles and wrists still (under 0.05 units a frame) for 18 frames, 36 at least.
    avatar::Skeleton k;
    glm::vec3        placed;
    if (mpavatar::drawnBodyAnySeat(t.bot, k, placed))
    {
        // (and its wrists: its hands ease into the lying pose as its body does, botliearms)
        const glm::vec3 now[6] = {k.headEye - placed,
                                  k.pelvis - placed,
                                  k.ankle[0] - placed,
                                  k.ankle[1] - placed,
                                  k.wrist[0] - placed,
                                  k.wrist[1] - placed};
        float           moved  = 0.f;
        for (int i = 0; i < 6; i++)
        {
            moved     = za::max(moved, glm::length(now[i] - t.last[i]));
            t.last[i] = now[i];
        }
        t.still = moved < 0.05f ? t.still + 1 : 0;
    }
    if (t.frames > 900 || (t.frames >= 36 && t.still >= 18))
    {
        if (t.frames > 900)
        {
            poseCheck(false, "timed out settling");
        }
        poseChecks();
        t.phase = 2;
        Cbuf_AddText(t.shots ? "wait;screenshot;vr_hitpose_test step\n" : "wait;vr_hitpose_test step\n");
        return;
    }
    again();
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_hitzones_aim", aim_f);
    Cmd_AddCommand("vr_hitpose_test", hitpose_f);
}

} // namespace qvr::playerhit

using namespace qvr;

extern "C" int VR_PlayerShotClip(
    edict_t*     touch,
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    int          hittype,
    float        hitmodel,
    int          hitgibs,
    trace_t*     trace)
{
    // (a shot's or a thrown thing's precise trace, a missile, what meets gibs: not melee's, nor the grappling hook's)
    const int  hitClass = (hittype >> MOVE_HITMODEL_CLASS_SHIFT) & 3;
    const bool shot = hitmodel >= 0.f ? (hitClass == static_cast<int>(hitmodel::Class::Guns) ||
                                         hitClass == static_cast<int>(hitmodel::Class::Thrown))
                                      : (hitgibs != 0 || (hittype & ~(MOVE_HITGIBS | MOVE_HITPASS)) == MOVE_MISSILE);
    if (!shot || !(static_cast<int>(touch->v.flags) & FL_CLIENT))
    {
        return -1;
    }
    playerhit::Shape s;
    if (!playerhit::serverShape(touch, s))
    {
        return -1;
    }
    // (the mover's own size: the largest sphere in its box; and the guns' tolerance, as a monster's model is grown)
    float radius = 0.f;
    for (int i = 0; i < 3; i++)
    {
        radius = i == 0 ? za::min(-mins[i], maxs[i]) : za::min(radius, za::min(-mins[i], maxs[i]));
    }
    radius      = za::max(0.f, radius) + hitmodel::tolerance(hitmodel::Class::Guns);
    float     t = 1.f;
    glm::vec3 point, normal;
    int       zone = 0;
    if (!playerhit::segment(s, glm::vec3{start[0], start[1], start[2]}, glm::vec3{end[0], end[1], end[2]}, radius, 1.f, t, point, normal, zone))
    {
        return 0;
    }
    ZA_MEMSET(trace, 0, sizeof(*trace));
    trace->fraction   = t;
    trace->allsolid   = false;
    trace->startsolid = t <= 0.f;
    trace->inopen     = true;
    for (int i = 0; i < 3; i++)
    {
        trace->endpos[i]       = point[i];
        trace->plane.normal[i] = normal[i];
    }
    trace->plane.dist = glm::dot(normal, point);
    trace->ent        = touch;
    return 1;
}

namespace
{

// playerbodypoint's last shape: points 0..6 make it, 16..22 read it again for the same player (QC VR_Lean_Scan's seven
// points with tracelines between them: one shape made, not seven; questopt2).
struct BodyPointKept
{
    const edict_t*        ent{nullptr};
    bool                  ok{false};
    qvr::playerhit::Shape shape;
};
BodyPointKept bodyPointKept; // seat-shared: the server's hit memo (by entity)

} // namespace

void PF_playerbodypoint()
{
    edict_t* e   = G_EDICT(OFS_PARM0);
    int      i   = static_cast<int>(G_FLOAT(OFS_PARM1));
    float*   out = G_VECTOR(OFS_RETURN);
    out[0] = out[1] = out[2] = 0.f;
    const bool again         = i >= 16 && bodyPointKept.ent == e;
    i                        = i >= 16 ? i - 16 : i;
    if (!again)
    {
        bodyPointKept.ent = e;
        bodyPointKept.ok  = playerhit::serverShape(e, bodyPointKept.shape) && bodyPointKept.shape.n >= 8;
    }
    if (!bodyPointKept.ok)
    {
        return;
    }
    const playerhit::Shape& s = bodyPointKept.shape;
    // (build's order: 0 the head, 1 the torso neck..pelvis, then each side h its upper arm 2+4h, forearm 3+4h, legs)
    glm::vec3 p;
    switch (i)
    {
        case 0:
            p = s.c[0].a;
            break;
        case 1:
            p = s.c[1].a;
            break;
        case 2:
            p = (s.c[1].a + s.c[1].b) * 0.5f;
            break;
        case 3:
            p = s.c[2].a;
            break;
        case 4:
            p = s.c[6].a;
            break;
        case 5:
            p = s.c[3].b;
            break;
        case 6:
            p = s.c[7].b;
            break;
        default:
            return;
    }
    out[0] = p.x;
    out[1] = p.y;
    out[2] = p.z;
}

void PF_playerhitzone()
{
    edict_t*     e      = G_EDICT(OFS_PARM0);
    const float* p      = G_VECTOR(OFS_PARM1);
    const float* d      = G_VECTOR(OFS_PARM2);
    G_FLOAT(OFS_RETURN) = static_cast<float>(VR_REGION_NONE);
    playerhit::Shape s;
    const glm::vec3  dir{d[0], d[1], d[2]};
    if (glm::length(dir) < 1e-4f || !playerhit::serverShape(e, s))
    {
        return;
    }
    // (the shot's line through where it met him, from a little before it: the capsule it met first; none, his shape
    // missed -- a melee point on his box: his box decides)
    const glm::vec3 u    = glm::normalize(dir), at{p[0], p[1], p[2]};
    const float     back = 16.f;
    float           t    = 1.f;
    glm::vec3       point, normal;
    int             zone = 0;
    if (playerhit::segment(s, at - u * back, at + u * 48.f, hitmodel::tolerance(hitmodel::Class::Guns) + 0.5f, 1.f, t, point, normal, zone))
    {
        G_FLOAT(OFS_RETURN) = static_cast<float>(zone);
    }
}
