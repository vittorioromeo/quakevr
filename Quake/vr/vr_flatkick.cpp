#include "vr_game_values.hpp"
#include "vr_pose_hosts.hpp"
// vr_flatkick.cpp -- flatscreen play's front kick (vr_flatkick.hpp; flatkick, his words 2026-12-01; FLATPLAY.md, "The
// front kick"). The drawn kick (the leg, the hands, the trunk, the view) on the kick's own clock, the game told as the
// leg reaches out (impulse 19: vr_melee_bash.cpp VR_FlatKick, the two-handed shove's blow with the kick's numbers), the
// torso-height aim both share, and vr_flat_kick_test.

#include "vr_svstatus.hpp"
#include "vr_slimelegs.hpp"
#include "keys.h"
#include "keys_seat.h"
#include "cvars/vr_cvars_bodytrack.hpp"
#include "vr_trace_client.hpp"
#include "vr_flatkick_pose.hpp"
#include "vr_move.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatkick_marker.hpp"
#include "vr_api_host.h"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_knockdown.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include "common.h"
#include "cmd.h"
#include "host.h"
#include "edict.h"
#include "world.h"
#include "console.h"
#include "client.h"
#include "q_sound.h"
#include "render.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_bodyaction_view.hpp"
#include "vr_box3d.hpp"
#include "vr_decals.hpp"
#include "vr_flatlegsweep.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_geom.hpp"
#include "vr_main.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_weapon_ids.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"

namespace qvr::flatkick
{
using namespace pose;
namespace
{
const Kick& drawn(int seatNo)
{
    return seat::part<Kick>(seat::at(seatNo), seat::Part::FlatKick);
}

// The kicking leg's chain is solved this share short of straight (its length times its stretch): the knee keeps a
// little bend, on its own side, and never pops through.
constexpr float straightShare = 0.985f;


// 0..1 eased out (fast first: the snap) by power `p` (1 linear).
[[nodiscard]] float easeOut(float u, float p)
{
    return 1.f - za::pow(1.f - za::clamp(u, 0.f, 1.f), za::clamp(p, 1.f, 8.f));
}
// 0..1 eased in and out by power `p`.
[[nodiscard]] float easeInOut(float u, float p)
{
    u = za::clamp(u, 0.f, 1.f);
    p = za::clamp(p, 1.f, 8.f);
    return u < 0.5f ? 0.5f * za::pow(2.f * u, p) : 1.f - 0.5f * za::pow(2.f * (1.f - u), p);
}
// 0..1 eased in (slow first, fastest at the end: stomp2's forceful landing) by power `p` (1 linear).
[[nodiscard]] float easeIn(float u, float p)
{
    return za::pow(za::clamp(u, 0.f, 1.f), za::clamp(p, 1.f, 8.f));
}

// Where the kick is: the leg's way from standing to the chamber (c) and from the chamber to out (e); the body's (the
// trunk, the hands, the view) on their own curves: into the chamber (bc) and into the extension (be); and the impact's
// jolt (j, 0..1, after the leg reaches out). A body amount is mix(bc * its chamber value, its extension value, be).
struct Phase
{
    float               c{0.f}, e{0.f}, bc{0.f}, be{0.f}, j{0.f};
    float               o{0.f}; // stomp2: the foot's overshoot past its target after the contact (0..1, back to 0)
    [[nodiscard]] float body(float chamberValue, float extendValue) const
    {
        return glm::mix(bc * chamberValue, extendValue, be);
    }
};


[[nodiscard]] Kick& seatKick()
{
    return seat::part<Kick>(seat::current(), seat::Part::FlatKick);
}

// flatanimsync: another player's kick as posed now (avatar::poseOther: bodyaction::posingOther), from his body action;
// the rest the kick's code keeps of a body (the legs' pose on the ground, what was drawn) kept here for the bodies
// posed so. One for each player (his entity): two kicking at once don't mix their legs' rest poses and contacts.
Kick seenKick[MAX_SCOREBOARD + 1]; // seat-shared: filled afresh from each other body's action as it is posed

// The kick of the body posed now: another player's (his seenKick, from his body action) or the seat's own.
[[nodiscard]] Kick& st()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    if (!o)
    {
        return seatKick();
    }
    const bodyaction::State& a = o->action;
    Kick&                    k = seenKick[o->player > 0 && o->player <= MAX_SCOREBOARD ? o->player : 0];
    k.running                  = a.kind == bodyaction::Kick;
    k.at                       = vr_gametime - static_cast<double>(a.since);
    k.side                     = a.side();
    k.speed                    = a.speed > 0.05f ? a.speed : 1.f;
    k.jump                     = (a.flags & bodyaction::flagJump) != 0;
    k.stomp                    = (a.flags & bodyaction::flagStomp) != 0;
    k.aimFound                 = (a.flags & bodyaction::flagAim) != 0;
    k.aimRel                   = a.aimRel;
    k.groundN                  = a.normal;
    k.foot.ahead0              = a.ahead;
    k.foot.body                = (a.flags & bodyaction::flagBody) != 0;
    return k;
}

// vrkick: his own view's angles (pitch down +, yaw): the headset's head in VR (cl.viewangles is the main hand's aim
// there, vr_hands.cpp; the server's .v_viewangle is the head's too), the camera's on the desktop screen.
[[nodiscard]] glm::vec3 ownView()
{
    if (vrActive())
    {
        if (const hands::State& hs = hands::current(); hs.valid)
        {
            return hs.headAngles;
        }
    }
    return geom::vec(cl.viewangles);
}

// What the kick reads of the body posed: its view's yaw, on the ground or not (another player's from his avatar).
[[nodiscard]] float viewYaw()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    return o ? o->viewYaw : ownView().y;
}
[[nodiscard]] bool onGround()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    return o ? o->onGround : cl.onground != 0;
}

// The kick's parts as it plays (its own speed, low stamina's).
[[nodiscard]] Times times()
{
    return timing(st().speed, st().stomp);
}

[[nodiscard]] Phase phase()
{
    Phase       p;
    const Kick& k = st();
    if (!k.running)
    {
        return p;
    }
    const Times w = times();
    const float t = static_cast<float>(vr_gametime - k.at);
    // The chamber's share (`ease` into it): up over the chamber, held through the extension, down over the recovery.
    // (stomp3: a stomp's recovery on its own curve, Stomp: Recover Ease.)
    const float recoverEase = k.stomp ? vr_flat_kick_stomp_recover_ease.value : vr_flat_kick_recover_ease.value;
    const auto  chambered   = [&w, t, recoverEase](float ease)
    {
        if (t < w.chamber)
        {
            return easeOut(t / w.chamber, ease);
        }
        return t < w.recoverStart() ? 1.f : 1.f - easeInOut((t - w.recoverStart()) / w.recover, recoverEase);
    };
    // The extension's: out from its start (the hand-off), held, back over the retraction.
    const auto extended = [&w, t](float ease)
    {
        if (t < w.extendStart())
        {
            return 0.f;
        }
        if (t < w.impact())
        {
            return easeOut((t - w.extendStart()) / w.extend, ease);
        }
        return t < w.retractStart()
                   ? 1.f
                   : 1.f - easeInOut((t - w.retractStart()) / w.retract, vr_flat_kick_retract_ease.value);
    };
    if (k.stomp)
    {
        // stomp2: the knee up (eased out), held at the top, the foot down eased in (fastest at the contact), planted
        // through the settle (its overshoot: down past the target over the settle's first 30%, back over the rest),
        // then straight back to standing with the recovery (the chamber's share down, the stomp's held).
        p.c  = chambered(vr_flat_kick_stomp_raise_ease.value);
        p.e  = t < w.extendStart() ? 0.f : easeIn((t - w.extendStart()) / w.extend, vr_flat_kick_stomp_accel.value);
        p.bc = p.c;
        // stomp3 (his words 2026-12-01: "the recovery animation is very abrupt, especially for the hands (which seem to
        // jump back to the previous place without any smooth transition)"): the body's stomp share eased back with the
        // recovery (the chamber's share, 1 until then), not held to the end and dropped.
        p.be              = p.e * p.c;
        const float after = t - w.impact();
        if (k.foot.body && after >= 0.f)
        {
            // stomp3 ("I would prefer the foot to sort of push the ragdoll downwards ... instead of stopping early as
            // if it hit a rock"): on a body the foot follows it down over the settle's first half and stays there into
            // the recovery (Push Depth).
            const float x = w.hold > 1e-4f ? after / w.hold : 1.f;
            p.o           = x < 0.5f ? za::sin(glm::half_pi<float>() * x / 0.5f) : 1.f;
        }
        else if (w.hold > 1e-4f && after >= 0.f && after < w.hold)
        {
            const float x = after / w.hold;
            p.o           = x < 0.3f ? za::sin(glm::half_pi<float>() * x / 0.3f)
                                     : 0.5f + 0.5f * za::cos(glm::pi<float>() * (x - 0.3f) / 0.7f);
        }
    }
    else
    {
        p.c  = chambered(vr_flat_kick_chamber_ease.value);
        p.e  = extended(vr_flat_kick_extend_ease.value);
        p.bc = chambered(vr_flat_kick_body_chamber_ease.value);
        p.be = extended(vr_flat_kick_body_extend_ease.value);
    }
    // The impact's jolt: in over its first fifth, settled (squared) by vr_flat_kick_cam_settle.
    const float since  = static_cast<float>(vr_gametime - k.at) - w.impact();
    const float settle = za::clamp(vr_flat_kick_cam_settle.value, 0.02f, 1.f);
    if (since >= 0.f && since < settle)
    {
        const float x = since / settle;
        p.j           = za::min(1.f, x / 0.2f) * (1.f - x) * (1.f - x);
    }
    return p;
}


// The player's origin as drawn (the avatar's legs are posed off it).
[[nodiscard]] glm::vec3 drawnOrigin()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    return o ? o->origin : geom::vec(cl_entities[cl.viewentity].origin);
}

// Hosting also tests the physical prop meshes. A remote avatar can still
// stop at the BSP and moving brush surfaces available in this snapshot.
[[nodiscard]] Contact footContact(int actor, const glm::vec3& from, const glm::vec3& to, float radius)
{
    if (svstatus::local().active)
        return localpose::host().kick.contact(CL_SeatIndex(), actor, from, to, radius);
    Contact     c;
    const auto  d   = to - from;
    const float len = glm::length(d);
    if (len < 1e-3f)
        return c;
    const auto tr = worldtrace::move(from, {}, {}, to + d * (radius / len), MOVE_NOMONSTERS);
    if (tr && !tr->allsolid && tr->fraction < 1.f)
    {
        c.hit    = true;
        c.dist   = tr->fraction * (len + radius);
        c.stop   = za::clamp((c.dist - radius) / len, 0.f, 1.f);
        c.point  = geom::vec(tr->endpos);
        c.normal = geom::vec(tr->plane.normal);
    }
    return c;
}

// The drawn kick's aim, as the press finds it: the local game's (torsoAim on the server's VM); a client of another
// server (mpgame: his MP notes 2026-12-07, client 2 "saw the kick target much higher than normal": it drew it at
// vr_flat_kick_height, no aim of its own) draws it at the server's rule from its own box and camera (ownAim).
void aimAtPress(Kick& k)
{
    k.aimFound    = false;
    k.aimRel      = k.stomp ? -24.f : 0.f;
    k.groundN     = kickUp;
    k.foot.ahead0 = za::clamp(vr_flat_kick_stomp_ahead.value, -16.f, 48.f);
    if (!svstatus::local().active)
    {
        const auto  origin = drawnOrigin();
        const float pitch  = ownView().x;
        if (!k.stomp)
        {
            k.aimFound = true;
            k.aimZ     = ownAim(origin.z, pitch);
            k.aimRel   = k.aimZ - origin.z;
        }
        else
        {
            // The linked player hull grows one unit below the feet (stompAim).
            const auto& hs  = hands::current();
            k.aimRel        = -25.f;
            const float eye = hs.valid ? hs.head.z - hs.playerOrigin.z : cl.viewheight;
            k.foot.ahead0   = stompFromEye(eye - k.aimRel, pitch);
            const auto at   = origin + levelFwdOf(viewYaw()) * k.foot.ahead0 + kickUp * k.aimRel;
            const auto tr   = worldtrace::move(at + kickUp * 8.f, {}, {}, at - kickUp * 40.f, MOVE_NOMONSTERS);
            if (tr && !tr->allsolid && tr->fraction < 1.f && tr->plane.normal[2] > 0.7f)
                k.groundN = geom::vec(tr->plane.normal);
        }
        return;
    }
    localpose::host().kick.sampleAim(CL_SeatIndex(), viewYaw(), ownView().x, k);
}

// kickstomp: the share of the kick's trunk lean and view move the running kick makes (a stomp's vr_flat_kick_stomp_body).
[[nodiscard]] float bodyShare()
{
    return st().stomp ? za::clamp(vr_flat_kick_stomp_body.value, 0.f, 1.f) : 1.f;
}

// stomp3: a stomp's swoosh (the leg sweep's, the shove's sound) from player `ent`'s body at `at`, `volume` loud (0:
// none). His own client's (the stomp's parts are drawn there, the game told only at the contact); the other clients
// play his from his body action (otherSounds: flatanimsync).
void swooshAt(int ent, vec3_t at, float volume)
{
    if (volume <= 0.f || ent <= 0)
    {
        return;
    }
    if (sfx_t* sfx = S_PrecacheSound("vr/shove.wav"))
    {
        S_StartSound(ent, 0, sfx, at, volume, 1.f); // (any channel, ATTN_NORM)
    }
}
void swoosh(float volume)
{
    swooshAt(cl.viewentity, cl_entities[cl.viewentity].origin, volume);
}

// The kick at or past its full extension (its impact's time).
[[nodiscard]] bool t0Impact(const Kick& k)
{
    return static_cast<float>(vr_gametime - k.at) >= timing(k.speed, k.stomp).impact();
}


// vr_flat_kick_now: the kick key's kick, from the console (the tests' button).
void kickNow_f()
{
    press("vr_flat_kick_now");
}

// vr_flat_kick_report: the kick as drawn and the game's last one.
void flatkickReport_f()
{
    const Kick& k = st();
    const Phase p = phase();
    Con_Printf("flatkick: running %d sent %d kicks %d leg %d aim %s %.1f; phase c %.2f e %.2f body %.2f %.2f j %.2f\n",
               k.running ? 1 : 0,
               k.sent ? 1 : 0,
               k.kicks,
               k.side,
               k.aimFound ? "found" : "none",
               k.aimZ,
               p.c,
               p.e,
               p.bc,
               p.be,
               p.j);
    Con_Printf(
        "flatkick: drawn leg: knee rise %.2f of the thigh, bend side min %.1f, longest bone x%.3f, foot on screen %s %.2f %.2f "
        "(z %.1f)\n",
        k.kneeRise,
        k.bendMin < 1e8f ? k.bendMin : 0.f,
        k.stretchMax,
        k.footSeen ? "at" : "unseen",
        k.footX,
        k.footY,
        k.footZ);
    Con_Printf("flatkick: the hip-to-foot line at full extension %.1f deg off the view (the body %.1f off it), %.1f deg down\n",
               k.footYaw,
               k.bodyYaw,
               k.footPitch);
    const GameReport& r = localpose::host().kick.lastKick();
    Con_Printf("flatkick: game kicks %d shoves %d aim z %.1f torso %.1f target %d hits %d push %.2f stamina %.1f chance %.3f\n",
               r.kicks,
               r.shoves,
               r.aimZ,
               r.torsoZ,
               r.target,
               r.hits,
               r.push,
               r.stamina,
               r.chance);
    Con_Printf("flatkick: game tilt %.1f down %.1f left (view pitch %.1f)\n", r.tiltPitch, r.tiltYaw, r.viewPitch);
}


// ---- vr_flat_kick_aim_test (kick2h) ---------------------------------------------------------------------------------
// The kick straight ahead whatever the hands hold (his words 2026-12-01: in the two-handed stance "it goes too far
// outwards to the right"). vrtesthall, nothing ahead; a kick each with both hands empty (impulse 81: both drop), the axe in
// the main hand (impulse 152: one-handed, no stance) and the super shotgun in it (impulse 155: the two-handed stance, the
// body turned off the view). Each waits on its hands (the weapon there, the stance fully in or out), kicks, and checks the
// hip-to-foot line at full extension within aimYawMost degrees of the view's forward (and, in the stance, the body turned:
// the case it is for). `shots`: a screenshot from above at each full extension (vr_flat_orbit). Ends
// "flat_kick_aim_test: N passed, M failed"; a wait that never ends in testGiveUp frames is a FAIL "timed out".

struct AimCase
{
    const char* name;
    const char* setup;
    int         wid;    // the main hand's weapon (STAT_QVR_WEAPON); -1: both hands empty
    bool        stance; // the two-handed stance turns the body
};

constexpr AimCase aimCases[] = {
    {"no weapon", "impulse 81\n", -1, false},
    {"one-handed (axe)", "impulse 152\n", WID_AXE, false},
    {"two-handed stance (super shotgun)", "impulse 155\n", WID_SUPER_SHOTGUN, true},
};
constexpr int   aimCaseCount = static_cast<int>(sizeof(aimCases) / sizeof(aimCases[0]));
constexpr float aimYawMost = 4.f; // degrees off the view's forward at most (the foot's own vr_flat_kick_foot_out ~1.5)
constexpr float aimStanceLeast = 5.f; // degrees the stance turns the body at least (its case's own check)

enum class AimStage
{
    Wait,   // the map
    Setup,  // the case's hands asked for
    Ready,  // ... until they are so, the stance in or out
    Kick,   // the kick asked until it starts
    Extend, // ... until full extension
    Back,   // ... until it is over
    Done
};

struct AimTest
{
    bool           on{false};
    bool           shots{false};
    AimStage       stage{AimStage::Wait};
    int            which{0};
    int            frames{0};
    int            total{0};
    int            kicksWas{0};
    testkit::Tally tally;
};

AimTest aimTst; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool aimHandsReady(const AimCase& c)
{
    const bool hands = c.wid < 0 ? flatsight::handEmpty(HAND_MAIN) && flatsight::handEmpty(HAND_OFF)
                                 : cl.stats[protocol::STAT_QVR_WEAPON] == c.wid && !flatsight::handEmpty(HAND_MAIN) &&
                                       flatsight::handEmpty(HAND_OFF);
    return hands && (c.stance ? flatsight::stanceRaw() >= 1.f : flatsight::stanceRaw() <= 0.f);
}

void aimTestStep(AimTest& t)
{
    const AimCase& c = aimCases[t.which];
    const Kick&    k = st();
    t.frames++;
    switch (t.stage)
    {
        case AimStage::Wait:
            if (svstatus::local().active && cls.signon == SIGNONS && localpose::host().kick.ready(CL_SeatIndex()))
            {
                t.stage  = AimStage::Setup;
                t.frames = 0;
            }
            return;
        case AimStage::Setup:
            Cbuf_AddText(c.setup);
            t.stage  = AimStage::Ready;
            t.frames = 0;
            return;
        case AimStage::Ready:
            // (A few frames for the hands' own ease after the weapon and the stance are there.)
            if (t.frames >= 3 && aimHandsReady(c) && !busy() && !flatplay::shoving(HAND_OFF) &&
                !flatplay::shoving(HAND_MAIN))
            {
                if (t.shots)
                {
                    Cbuf_AddText("vr_flat_orbit 180 50 -90 65\n");
                }
                t.kicksWas = k.kicks;
                t.stage    = AimStage::Kick;
                t.frames   = 0;
                return;
            }
            break;
        case AimStage::Kick:
            if (k.kicks != t.kicksWas)
            {
                t.stage  = AimStage::Extend;
                t.frames = 0;
                return;
            }
            Cbuf_AddText("vr_flat_kick_now\n"); // (asked each frame until it takes)
            break;
        case AimStage::Extend:
            if (k.extended)
            {
                Con_Printf(
                    "flat_kick_aim_test: %s: the foot %.1f deg off the view's forward at full extension (the body %.1f off it, "
                    "main hand weapon %d)\n",
                    c.name,
                    k.footYaw,
                    k.bodyYaw,
                    cl.stats[protocol::STAT_QVR_WEAPON]);
                const bool ok = za::abs(k.footYaw) <= aimYawMost;
                if (t.tally.check(ok,
                                  "flat_kick_aim_test",
                                  va("%s: the kick goes straight ahead (within %g deg)", c.name, aimYawMost)))
                {
                    Con_Printf("flat_kick_aim_test: PASS %s: the kick goes straight ahead\n", c.name);
                }
                if (c.stance && t.tally.check(za::abs(k.bodyYaw) >= aimStanceLeast,
                                              "flat_kick_aim_test",
                                              va("%s: the stance turns the body", c.name)))
                {
                    Con_Printf("flat_kick_aim_test: PASS %s: the stance turns the body\n", c.name);
                }
                if (t.shots)
                {
                    Cbuf_AddText("screenshot\n");
                }
                t.stage  = AimStage::Back;
                t.frames = 0;
                return;
            }
            break;
        case AimStage::Back:
            if (!busy())
            {
                if (t.shots)
                {
                    Cbuf_AddText("vr_flat_orbit\n");
                }
                t.which++;
                t.stage  = t.which < aimCaseCount ? AimStage::Setup : AimStage::Done;
                t.frames = 0;
                return;
            }
            break;
        case AimStage::Done:
            return;
    }
    if (t.frames > testGiveUp)
    {
        t.tally.check(false, "flat_kick_aim_test", va("%s: timed out (stage %d)", c.name, static_cast<int>(t.stage)));
        t.stage = AimStage::Done;
    }
}

void aimTestFrame()
{
    AimTest& t = aimTst;
    if (!t.on)
    {
        return;
    }
    if (++t.total <= testGiveUp * 6)
    {
        aimTestStep(t);
    }
    else
    {
        t.tally.check(false, "flat_kick_aim_test", "timed out (the whole test)");
        t.stage = AimStage::Done;
    }
    if (t.stage == AimStage::Done)
    {
        if (t.shots)
        {
            Cbuf_AddText("vr_flat_orbit\n");
        }
        t.tally.verdict("flat_kick_aim_test");
        t.on = false;
    }
}

void aimTest_f()
{
    aimTst       = AimTest{};
    aimTst.on    = true;
    aimTst.shots = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    Con_Printf("flat_kick_aim_test: started\n");
}


DebugLook debugLook()
{
    return {CL_SeatIndex(), cl.viewangles[YAW], cl.viewangles[PITCH]};
}
} // namespace

void init()
{
    Cmd_AddCommand("vr_flat_kick_now", kickNow_f);           // the kick key's kick, the console's way (tests)
    Cmd_AddCommand("vr_flat_kick_report", flatkickReport_f); // Debug > Reports
    Cmd_AddCommand("vr_flat_kick_test", []() { localpose::host().kick.startKickTest(CL_SeatIndex()); }); // Debug > Tests
    Cmd_AddCommand("vr_flat_kick_aim_test", aimTest_f); // Debug > Tests (kick2h)
    Cmd_AddCommand("vr_flat_kick_hit_test",
                   []() { localpose::host().kick.startHitTest(CL_SeatIndex()); }); // Debug > Tests (kickhit)
    stompGunTestInit(); // vr_flat_kick_stomp_gun_test (Debug > Tests; stomphold)
    Cmd_AddCommand("vr_flat_kick_aim_heights", [] { localpose::host().kick.aimHeights(debugLook()); });
    vrInit(); // vr_kick, vr_kick_test (vr_vrkick.cpp; vrkick)
}

namespace
{


// The game told of the kick (its VR_FlatKick, a stomp's VR_FlatStomp: weapons.cpp's impulses), `t` into it.
void sendBlow(Kick& k, float t)
{
    k.sent            = true;
    k.foot.sentFrame  = host_framecount; // (stomp2: the contact's frame, stompFoot())
    const int impulse = static_cast<int>(k.stomp ? qvr::StrikeImpulse::stomp : qvr::StrikeImpulse::kick);
    Cbuf_InsertText(va("impulse %d\n", impulse));
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatkick: the game told (impulse %d) at %.3f s\n", impulse, t);
    }
}

[[nodiscard]] VrKick kickInput(const Kick& k)
{
    if (!k.running || k.stomp)
        return {};
    VrKick out;
    out.flags = VrKick::active | (k.jump ? VrKick::jump : 0);
    if (k.pathSeen)
    {
        out.flags |= VrKick::posed;
        out.hip  = k.hipOff;
        out.foot = k.extOff;
    }
    return out;
}

// A remote player's feet retract at the same configured height, using the
// standing player hull against the local copies of the world and moving brushes.
[[nodiscard]] bool nearLanding()
{
    if (svstatus::local().active)
        return localpose::host().kick.holdLanding(CL_SeatIndex());
    const float drop = za::clamp(vr_flat_kick_jump_retract_height.value, 0.f, 256.f);
    if (drop <= 0.f || cl.velocity[2] > 0.f)
        return false;
    const auto at = drawnOrigin();
    const auto tr = worldtrace::move(at, {-16.f, -16.f, -24.f}, {16.f, 16.f, 26.f}, at - kickUp * drop, MOVE_NOMONSTERS);
    return tr && !tr->allsolid && tr->fraction < 1.f && tr->plane.normal[2] > 0.7f;
}

// kicks: a jumping kick at or past its full extension, its leg held out (vr_flat_kick_jump_hold): true while it holds
// (its clock kept at the impact). Ends on the foot meeting something (the blow sent then), the ground within the
// retract height (vr_flat_kick_jump_retract_height), the hold's cap; the kick then plays on from its retraction (then the recovery).
[[nodiscard]] bool holdJump(Kick& k, const Times& w)
{
    JumpHold& h   = k.hold;
    int       end = 0;
    int       met = 0;
    if (vr_flat_kick_jump_hold.value == 0.f)
    {
        end = 4;
    }
    else if (svstatus::local().active &&
             (met = localpose::host().kick.holdMeets(CL_SeatIndex(), viewYaw(), k.aimRel, kickInput(k))) != 0)
    {
        end = 1;
    }
    else if (onGround() || nearLanding())
    {
        end = 2;
    }
    else if (h.holding && h.heldFor >= za::clamp(vr_flat_kick_jump_hold_max.value, 0.f, 10.f))
    {
        end = 3;
    }
    const double rest = static_cast<double>(w.total() - w.impact()); // (the kick's time left after the impact)
    if (end != 0)
    {
        h.holding   = false;
        h.done      = true;
        h.end       = end;
        h.met       = met;
        h.endAir    = !onGround();
        h.endFrame  = host_framecount;
        h.endHeight = svstatus::local().active ? localpose::host().kick.groundBelow(CL_SeatIndex(), h.endFall) : -1.f;
        if (end != 4)
        {
            // (Let go: the leg comes back at once, the ground kick's hold after its impact skipped.)
            k.at = vr_gametime - static_cast<double>(w.retractStart());
        }
        k.ready = za::max(k.ready, vr_gametime + rest);
        if (vr_flatplay_debug.value)
        {
            Con_Printf(
                "flatkick: the jumping kick's leg held %.2f s (%d frames), %.1f u over the ground falling %.0f u/s, "
                "let go: %s\n",
                h.heldFor,
                h.frames,
                h.endHeight,
                h.endFall,
                end == 1   ? "it met something"
                : end == 2 ? "the ground near"
                : end == 3 ? "held its longest"
                           : "off");
        }
        return false;
    }
    if (!h.holding)
    {
        h.holding = true;
        h.from    = vr_gametime;
    }
    h.frames++;
    h.heldFor = static_cast<float>(vr_gametime - h.from);
    k.at      = vr_gametime - static_cast<double>(w.impact()); // (the clock held at the full extension)
    k.ready   = za::max(k.ready, vr_gametime + rest);
    return true;
}

} // namespace

extern "C" int VR_PendingFootImpulse()
{
    return vr_bodytrack_slime.value > 0.f && vrActive() ? slimelegs::pendingImpulse() : 0;
}
VrKick sampleKick(int seat)
{
    if (seat == 0 && vr_bodytrack_slime.value > 0.f && vrActive())
    {
        VrKick hit{};
        if (!drawn(seat).running)
        {
            const int tag = slimelegs::sample(hit.hip, hit.foot);
            hit.flags     = static_cast<za::U8>(tag);
            return hit;
        }
    }
    return kickInput(drawn(seat));
}

void press(const char* from)
{
    Kick& k = st();
    const bool vr = vrActive(); // (vrkick: the headset's kick, vr_kick or vr_stick_up: the same kick, its body and blow)
    if (vr_flat_kick.ofThisSeat() == 0.f || !(flatplay::active() || vr))
    {
        return;
    }
    if (vr && vr_bodytrack_slime_no_button.value != 0.f && slimelegs::kicking())
    {
        k.blocked++; // (Disable Kick Button: the player's own legs kick)
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatkick (%s): not while the tracked legs kick\n", from);
        }
        return;
    }
    if (!vr &&
        flatlegsweep::wanted()) // (sweepkick: crouched, the kick key sweeps instead; the front kick refused: vr_flatlegsweep.cpp)
    {
        k.blocked++;
        flatlegsweep::press(from);
        return;
    }
    if (const char* why = flatplay::blowBlocked(true))
    {
        k.blocked++;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatkick (%s): not while %s\n", from, why);
        }
        return;
    }
    if (k.running || vr_gametime < k.ready)
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatkick (%s): %s\n", from, k.running ? "one runs" : "cooling down");
        }
        return;
    }
    k.speed = flatplay::tiredSpeed(); // (kickhit: slower on low stamina; the blow lands as the slowed leg reaches out)
    const Times w = times();
    k.running     = true;
    k.sent        = false;
    k.at          = vr_gametime;
    k.stopped     = false;
    k.stopEnt     = -1;
    k.ready       = vr_gametime +
                    za::max(za::clamp(vr_flat_kick_cooldown.value * (vr ? 1.f : 0.85f / 0.7f), 0.f, 5.f), w.total());
    k.side        = vr_flat_kick_leg.value != 0.f ? 1 : 0;
    k.kicks++;
    k.kneeRise           = 0.f;
    k.bendMin            = 1e9f;
    k.stretchMax         = 0.f;
    k.pathSeen           = false;
    k.footSeen           = false;
    k.extended           = false;
    k.posedSeen          = false;
    k.posedLeg.ankleSeen = false;
    k.foot               = StompFoot{};
    k.jump               = !onGround();                // (jumpkick: pressed in the air; the whole kick a jumping one)
    k.stomp     = !k.jump && stompWanted(ownView().x); // (kickstomp: looking almost straight down; vrkick: the head)
    k.hold      = JumpHold{};
    k.hold.done = !k.jump; // (kicks: only a jumping kick's leg is held out)
    aimAtPress(k);
    k.foot.ground = k.groundN;
    if (vr_flat_kick_debug.value != 0.f)
        localpose::host().kick.spotPrint(from, debugLook()); // (kickspot: vr_flat_kick_debug)
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatkick (%s): the %s leg, aim %s %.1f%s\n",
                   from,
                   k.side ? "right" : "left",
                   k.aimFound ? "at" : "none",
                   k.aimZ,
                   k.jump    ? ", jumping"
                   : k.stomp ? ", a stomp"
                             : "");
    }
}

bool spotShown()
{
    return vr_flat_kick_debug.value != 0.f && svstatus::local().active && flatplay::active();
}
void spotDraw()
{
    if (!spotShown())
        return;
    Marker marker;
    seatKick().markerLines = localpose::host().kick.sampleMarker(debugLook(), marker) ? drawMarker(marker) : 0;
}
void frame(bool on)
{
    Kick& k = seatKick();

    static constexpr TestProbes probes{[] { return flatplay::shoving(HAND_MAIN) || flatplay::shoving(HAND_OFF); },
                                       flatplay::crouchHeld,
                                       flatplay::crouchRatio,
                                       flatplay::proneRatio,
                                       [] { return flatplay::blowBlocked(false) != nullptr; },
                                       flatplay::tiredSpeed,
                                       torsoTwist,
                                       handsShift,
                                       aimTestFrame,
                                       stompGunTestFrame};

    auto&          clientState = cl;
    const TestView testView{probes,
                            k,
                            CL_SeatIndex(),
                            cls.signon == SIGNONS,
                            clientState.onground != 0,
                            clientState.viewangles[YAW],
                            clientState.viewangles[PITCH],
                            k.markerLines};
    localpose::host().kick.testFrame(testView);
    vrTestFrame();
    if (testView.seat == 0 && vrActive())
    {
        const auto& hs          = hands::current();
        const bool  interactive = on && hs.valid && !k.running && key_dest == key_game && !clientState.paused &&
                                  clientState.stats[STAT_HEALTH] > 0;
        const bool  allowed     = interactive && vr_bodytrack_slime_kicks.value != 0.f && vr_gametime >= k.ready &&
                                  !flatplay::blowBlocked(true);
        const int hit = slimelegs::frame(interactive, allowed, hs.headAngles.y, hs.turnYaw, hs.standingHeight - hs.headHeight);
        if (hit)
        {
            // CL_SendMove takes the pending impulse and its pose together.
            const float cooldown = hit == static_cast<int>(qvr::StrikeImpulse::sweep) ? vr_flat_legsweep_cooldown.value
                                                                                      : vr_flat_kick_cooldown.value;
            k.ready              = vr_gametime + za::clamp(cooldown, 0.35f, 5.f);
        }
    }
    if (!on)
    {
        k.running = false;
        return;
    }
    localpose::host().kick.testShots(testView);
    if (!k.running)
    {
        return;
    }
    const Times w = times();
    const float t = static_cast<float>(vr_gametime - k.at);
    // stomp3 (his words 2026-12-01: "Both phases of the animation should make a "swoosh" sound, with the "knee up"
    // phase being much less loud"): the knee up's as it starts, the stomp's as the foot starts down.
    if (k.stomp && k.foot.swooshUpFrame < 0)
    {
        k.foot.swooshUpFrame  = host_framecount;
        k.foot.swooshUpVolume = za::clamp(vr_flat_kick_stomp_swoosh_up.value, 0.f, 1.f);
        swoosh(k.foot.swooshUpVolume);
    }
    if (k.stomp && k.foot.swooshDownFrame < 0 && t >= w.extendStart())
    {
        k.foot.swooshDownFrame  = host_framecount;
        k.foot.swooshDownVolume = za::clamp(vr_flat_kick_stomp_swoosh_down.value, 0.f, 1.f);
        swoosh(k.foot.swooshDownVolume);
    }
    // kicks: a jumping kick's leg held out through the air; the game told when it lets go (a client of another server,
    // which cannot ask what the foot meets: at the impact, as a ground kick).
    if (!k.stomp && !k.hold.done && t >= w.impact() && holdJump(k, w))
    {
        if (!k.sent && !svstatus::local().active)
        {
            sendBlow(k, t);
        }
        return;
    }
    if (!k.sent && t >= w.impact())
    {
        sendBlow(k, static_cast<float>(vr_gametime - k.at));
    }
    if (t >= za::max(w.total(), w.impact() + za::clamp(vr_flat_kick_cam_settle.value, 0.02f, 1.f)))
    {
        k.running = false;
    }
}

bool busy()
{
    return st().running;
}

void cancelPress(double seconds)
{
    Kick& k = seatKick();
    if (!k.running || k.sent || vr_gametime - k.at > seconds)
    {
        return;
    }
    k.running = false;
    k.ready   = vr_gametime;
    k.kicks--;
    k.cancels++;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatkick: cancelled (the menu's both sticks)\n");
    }
}

int cancels()
{
    return seatKick().cancels;
}

void otherSounds(int ent, const glm::vec3& at, const bodyaction::State& was, const bodyaction::State& now)
{
    if (now.kind != bodyaction::Kick || !(now.flags & bodyaction::flagStomp))
    {
        return;
    }
    const bool  same = was.kind == now.kind && was.flags == now.flags && was.since <= now.since;
    const float down = timing(now.speed > 0.05f ? now.speed : 1.f, true).extendStart();
    vec3_t      from = {at.x, at.y, at.z};
    if (!same)
    {
        swooshAt(ent, from, za::clamp(vr_flat_kick_stomp_swoosh_up.value, 0.f, 1.f)); // (the knee up's)
    }
    if ((!same || was.since < down) && now.since >= down)
    {
        swooshAt(ent, from, za::clamp(vr_flat_kick_stomp_swoosh_down.value, 0.f, 1.f)); // (the foot down's)
    }
}

bool action(bodyaction::State& out)
{
    const Kick& k = seatKick();
    if (!k.running)
    {
        return false;
    }
    out.kind   = bodyaction::Kick;
    out.flags  = static_cast<za::U8>((k.side ? bodyaction::flagRight : 0) | (k.jump ? bodyaction::flagJump : 0) |
                                     (k.stomp ? bodyaction::flagStomp : 0) | (k.aimFound ? bodyaction::flagAim : 0) |
                                     (k.foot.body ? bodyaction::flagBody : 0));
    out.since  = static_cast<float>(vr_gametime - k.at);
    out.speed  = k.speed;
    out.aimRel = k.aimRel;
    out.normal = k.groundN;
    out.ahead  = k.foot.ahead0;
    return true;
}

glm::vec3 handsShift(int hand)
{
    const Phase p = phase();
    if (p.bc <= 0.f && p.be <= 0.f)
    {
        return glm::vec3{0.f};
    }
    const glm::vec3 fwd = levelFwdOf(viewYaw());
    const glm::vec3 right{fwd.y, -fwd.x, 0.f};
    if (st().stomp)
    {
        // stomphold (his words 2026-12-03, words_1203flat2 item 6: "Stomping should raise the held weapon up a bit
        // (smoothly and quickly), otherwise the knee can intersect with the gun"): a stomp's own offsets, the raise's
        // (up with the knee, held at the top) blended into the stamp's on the body's curves, eased back with the
        // recovery (Phase::body: continuous, no snap in or out).
        const auto mixed = [&p](const Tunable& raise, const Tunable& stamp)
        { return p.body(za::clamp(raise.value, -24.f, 24.f), za::clamp(stamp.value, -24.f, 24.f)); };
        // (The Right rows mirrored to the left for a left-hand weapon: stompSide.)
        const glm::vec3 shift = fwd * mixed(vr_flat_kick_stomp_gun_fwd_raise, vr_flat_kick_stomp_gun_fwd_stamp) +
                                right * (stompSide(hand) *
                                         mixed(vr_flat_kick_stomp_gun_side_raise, vr_flat_kick_stomp_gun_side_stamp)) +
                                kickUp * mixed(vr_flat_kick_stomp_gun_up_raise, vr_flat_kick_stomp_gun_up_stamp);
        return shift;
    }
    // (His words: in the chamber "pull my hands backwards a little bit", on the extension "pull my hands down even further".)
    const float back  = p.body(za::clamp(vr_flat_kick_hands_back_chamber.value, -24.f, 24.f),
                               za::clamp(vr_flat_kick_hands_back.value, -24.f, 24.f));
    const float down  = p.body(za::clamp(vr_flat_kick_hands_down_chamber.value, -24.f, 24.f),
                               za::clamp(vr_flat_kick_hands_down.value, -24.f, 24.f));
    const float apart = p.bc * za::clamp(vr_flat_kick_hands_apart.value, -12.f, 12.f);
    return -fwd * back - kickUp * down + right * (hand == HAND_MAIN ? apart : -apart);
}

float stompSide(int hand)
{
    // stompside (his words 2026-12-03, words_1203flat3 item 2: "The "stomp_gun_side" variables should be mirrored for
    // the left hand when dual wielding ... If 2H holding the same weapon, both hands should move in the same direction,
    // but if the main hand is the left hand, the direction should be left rather than right"). Flat play's main hand is
    // the right one (the swap moves the weapons, not the hands): a weapon in the left hand is the off hand's.
    const auto sideOf = [](int h) { return h == HAND_OFF ? -1.f : 1.f; };
    if (!flatsight::handEmpty(hand))
    {
        return sideOf(hand);
    }
    const int other = hand == HAND_MAIN ? HAND_OFF : HAND_MAIN;
    return flatsight::handEmpty(other) ? 1.f : sideOf(other);
}

glm::vec3 handsTurn(int hand)
{
    if (!st().stomp)
    {
        return glm::vec3{0.f};
    }
    const Phase p = phase();
    if (p.bc <= 0.f && p.be <= 0.f)
    {
        return glm::vec3{0.f};
    }
    const auto mixed = [&p](const Tunable& raise, const Tunable& stamp)
    { return p.body(za::clamp(raise.value, -60.f, 60.f), za::clamp(stamp.value, -60.f, 60.f)); };
    // (The yaw and the roll are sideways: mirrored with the Right rows, stompSide.)
    const float side = stompSide(hand);
    return {mixed(vr_flat_kick_stomp_gun_pitch_raise, vr_flat_kick_stomp_gun_pitch_stamp),
            side * mixed(vr_flat_kick_stomp_gun_yaw_raise, vr_flat_kick_stomp_gun_yaw_stamp),
            side * mixed(vr_flat_kick_stomp_gun_roll_raise, vr_flat_kick_stomp_gun_roll_stamp)};
}

glm::vec3 turnedAngles(const glm::vec3& angles, const glm::vec3& turn)
{
    if (turn == glm::vec3{0.f})
    {
        return angles;
    }
    // The hand's own axes (forward, left, up): muzzle up about its left, then to the left about the world's up, then
    // rolled about the new forward (clockwise seen from behind: its left side up).
    const glm::mat3 b    = hands::basisOf(angles);
    const glm::quat tilt = glm::angleAxis(glm::radians(-turn.x), glm::normalize(b[1]));
    const glm::quat yaw  = glm::angleAxis(glm::radians(turn.y), kickUp);
    const glm::vec3 fwd  = glm::normalize(yaw * (tilt * b[0]));
    const glm::quat roll = glm::angleAxis(glm::radians(turn.z), fwd);
    const glm::vec3 up   = roll * (yaw * (tilt * b[2]));
    return hands::anglesFromVectors(fwd, up);
}

void apply(hands::State& s)
{
    for (int h = 0; h < HAND_COUNT; h++)
    {
        s.pos[h] += handsShift(h);
        s.rot[h] = turnedAngles(s.rot[h], handsTurn(h));
    }
}

float torsoTwist()
{
    const Kick& k = st();
    if (!k.running || !k.stomp)
    {
        return 0.f;
    }
    // stomp3 (his words 2026-12-01: "There should also be a slight torsion of the torso towards the left"): up with the
    // raise, held through the stomp, eased back with the recovery (the body's curves).
    const float twist = za::clamp(vr_flat_kick_stomp_twist.value, -45.f, 45.f);
    return phase().body(twist, twist);
}

bool leg(int side, const glm::vec3& hip, float thigh, float shin, glm::vec3& target, glm::vec3& kneeDir, float& stretch)
{
    Kick&       k      = st();
    const Phase p      = phase();
    const float length = thigh + shin;
    // Straight ahead on the view's level frame, not the body's (kick2h, his words 2026-12-01: in the two-handed stance "it
    // goes too far outwards to the right"): a long gun's stance turns the hips and legs vr_flat_stance_turn (and
    // vr_flat_ads_turn sighted) off the view (flatsight::stanceYaw), and the leg went out along them. The torso aim
    // (torsoAim) is the view's too.
    const glm::vec3 fwd = levelFwdOf(viewYaw());
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    // jumpkick: each leg's pose on the ground, off its hip on the view's level frame (what a kick in the air starts
    // from and goes back to: not the jump's tucked legs).
    const bool air = !onGround();
    if (!air && side >= 0 && side < 2)
    {
        const glm::vec3 d = target - hip;
        k.restOff[side]   = {glm::dot(d, fwd), glm::dot(d, left), d.z};
        k.restKnee[side]  = {glm::dot(kneeDir, fwd), glm::dot(kneeDir, left), kneeDir.z};
        k.restSeen[side]  = true;
    }
    if (!k.running || side != k.side || p.c <= 0.f || length < 1.f)
    {
        return false;
    }
    if (air)
    {
        // (Eased in with the chamber and out with the recovery: from the jump's legs to the ground's as the knee comes up.)
        const glm::vec3 ro = k.restSeen[side] ? k.restOff[side] : glm::vec3{0.f, 0.f, -0.95f * length};
        const glm::vec3 rk = k.restKnee[side];
        target             = glm::mix(target, hip + fwd * ro.x + left * ro.y + kickUp * ro.z, p.c);
        kneeDir            = glm::normalize(
            glm::mix(kneeDir, fwd * rk.x + left * rk.y + kickUp * rk.z, p.c) + glm::vec3{1e-4f, 0.f, 0.f});
    }
    const glm::vec3 outDir = side == 0 ? left : -left;
    const glm::vec3 out    = outDir * za::clamp(vr_flat_kick_foot_out.value, -12.f, 12.f);
    // The chamber (his words: "my knee almost touches my chest"): the thigh up ahead vr_flat_kick_chamber_knee degrees
    // over level, the shin folded back vr_flat_kick_chamber_fold off its line, the foot under the knee.
    const float     rise     = glm::radians(za::clamp(vr_flat_kick_chamber_knee.value, -30.f, 80.f));
    const float     shinAt   = rise - glm::radians(za::clamp(vr_flat_kick_chamber_fold.value, 30.f, 170.f));
    const glm::vec3 thighDir = fwd * za::cos(rise) + kickUp * za::sin(rise);
    const glm::vec3 chamber  = hip + thighDir * thigh + (fwd * za::cos(shinAt) + kickUp * za::sin(shinAt)) * shin + out;
    const float     most     = za::clamp(vr_flat_kick_stretch.value, 1.f, 1.5f);
    if (k.stomp)
    {
        // kickstomp: from the chamber the foot comes down onto the spot vr_flat_kick_stomp_ahead ahead, at the floor or
        // the body stomped (aimRel off the drawn origin) vr_flat_kick_stomp_foot_up over it; the knee stays forward.
        // stomp2: the raise's top on its own Knee Height, Knee Fold and Knee Forward; the target moved by Foot Target
        // Forward/Side; the foot driven Overshoot past it as it settles.
        const glm::vec3 base = drawnOrigin();
        const glm::vec3 spot{base.x, base.y, base.z + k.aimRel + za::clamp(vr_flat_kick_stomp_foot_up.value, -8.f, 32.f)};
        const glm::vec3 down = spot + fwd * (k.foot.ahead0 + za::clamp(vr_flat_kick_stomp_foot_fwd.value, -24.f, 24.f)) +
                               outDir * za::clamp(vr_flat_kick_stomp_foot_side.value, -24.f, 24.f) + out;
        const float     sRise  = glm::radians(za::clamp(vr_flat_kick_stomp_knee.value, -30.f, 85.f));
        const float     sShin  = sRise - glm::radians(za::clamp(vr_flat_kick_stomp_fold.value, 30.f, 170.f));
        const glm::vec3 sThigh = fwd * za::cos(sRise) + kickUp * za::sin(sRise);
        const glm::vec3 top    = hip + sThigh * thigh + (fwd * za::cos(sShin) + kickUp * za::sin(sShin)) * shin + out +
                                 fwd * za::clamp(vr_flat_kick_stomp_raise_fwd.value, -16.f, 16.f);
        // (stomp3: on a body the foot follows it down Push Depth, held into the recovery: phase()'s o.)
        const float     sink   = k.foot.body ? za::clamp(vr_flat_kick_stomp_push_depth.value, 0.f, 24.f)
                                             : za::clamp(vr_flat_kick_stomp_overshoot.value, 0.f, 12.f);
        const glm::vec3 driven = down - k.groundN * (sink * p.o);
        target                 = glm::mix(target, glm::mix(top, driven, p.e), p.c);
        kneeDir                = glm::normalize(glm::mix(kneeDir, glm::normalize(glm::mix(sThigh, fwd, p.e)), p.c));
        stretch                = za::clamp(glm::length(target - hip) / (length * straightShare), 1.f, most);
        k.pathSeen             = true;
        k.hipOff               = hip - base;
        k.extOff               = down - base;
        k.foot.target          = down;
        k.foot.ahead           = glm::dot(down - base, fwd);
        k.foot.side            = glm::dot(down - base, outDir);
        k.foot.over            = down.z - (base.z - 24.f); // (his standing hull's bottom)
        return true;
    }
    // Out: the leg reaching vr_flat_kick_reach of its length (over 1: stretched, within vr_flat_kick_stretch) to the
    // torso height it goes for, vr_flat_kick_aim_up over it.
    const float r = length * za::min(za::clamp(vr_flat_kick_reach.value, 0.5f, 1.5f), most * straightShare);
    // (jumpkick: the aim's height off the drawn origin as at the press: the same on the ground, held to the body in a jump.)
    const float wantZ    = (k.aimFound ? drawnOrigin().z + k.aimRel
                                       : hip.z + length * za::clamp(vr_flat_kick_height.value, -0.5f, 1.f)) +
                           za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f);
    const float dz       = za::clamp(wantZ - hip.z, -0.6f * r, 0.9f * r);
    glm::vec3   extended = hip + fwd * za::sqrt(za::max(0.f, r * r - dz * dz)) + kickUp * dz + out;
    // jumpkick: a jumping kick's own target: its line from the hip turned in and tipped up, then moved.
    const float inSign = side == 0 ? -1.f : 1.f; // (about the up axis, + turns towards the body's left: the right leg's in)
    if (k.jump)
    {
        const glm::mat3
            turn = glm::mat3_cast(
                       glm::angleAxis(glm::radians(inSign * za::clamp(vr_flat_kick_jump_target_yaw.value, -60.f, 60.f)),
                                      kickUp)) *
                   glm::mat3_cast(
                       glm::angleAxis(glm::radians(za::clamp(vr_flat_kick_jump_target_pitch.value, -60.f, 60.f)), -left));
        extended = hip + turn * (extended - hip) + fwd * za::clamp(vr_flat_kick_jump_target_fwd.value, -32.f, 32.f) +
                   outDir * za::clamp(vr_flat_kick_jump_target_out.value, -32.f, 32.f) +
                   kickUp * za::clamp(vr_flat_kick_jump_target_up.value, -32.f, 32.f);
    }
    // kickhit (his words 2026-12-01: "Kicking against geometry makes the foot go through, it should correctly stop at the
    // geometry"; "Kicking a large prop should also ... not go through its mesh"): the foot's way from the hip out stops
    // vr_flat_kick_foot_radius short of a wall or a prop's mesh it meets (the game's blow there is a melee hit: footPath).
    {
        Kick&           km   = st();
        const glm::vec3 base = drawnOrigin();
        km.pathSeen          = true;
        km.hipOff            = hip - base;
        km.extOff            = extended - base;
        if (p.e > 0.f)
        {
            const auto* o = bodyaction::posingOther();
            const auto c = footContact(o ? o->player : -1, hip, extended, za::clamp(vr_flat_kick_foot_radius.value, 0.f, 16.f));
            if (c.hit)
            {
                extended = glm::mix(hip, extended, c.stop);
                if (t0Impact(km))
                {
                    km.stopped = true;
                    km.stopEnt = c.ent;
                    km.stopGap = glm::dot(extended - c.point, c.normal);
                }
            }
        }
    }
    target = glm::mix(target, glm::mix(chamber, extended, p.e), p.c);
    if (k.jump)
    {
        // (jumpkick: a jumping kick's foot moved through the whole kick, eased in and out with the chamber.)
        target += (fwd * za::clamp(vr_flat_kick_jump_foot_fwd.value, -24.f, 24.f) +
                   outDir * za::clamp(vr_flat_kick_jump_foot_out.value, -24.f, 24.f) +
                   kickUp * za::clamp(vr_flat_kick_jump_foot_up.value, -24.f, 24.f)) *
                  p.c;
    }
    // The knee where the thigh points in the chamber, then up over the leg as it goes out (above the hip-to-foot line:
    // a front kick's, whatever the leg's angle).
    kneeDir = glm::normalize(glm::mix(kneeDir, glm::normalize(glm::mix(thighDir, kickUp, p.e)), p.c));
    // The stretch (his words: "some IK stretch ... to ensure that the kick actually reaches forward"): the thigh and
    // the shin lengthen alike as the foot goes past straightShare of the leg, up to vr_flat_kick_stretch.
    stretch = za::clamp(glm::length(target - hip) / (length * straightShare), 1.f, most);
    return true;
}

void legPosed(int side, const glm::vec3& hip, const glm::vec3& knee, const glm::vec3& foot, float thigh, float shin)
{
    Kick& k = st();
    if (!k.running || side != k.side || thigh < 1e-3f || shin < 1e-3f)
    {
        return;
    }
    const Times w     = times();
    const float t     = static_cast<float>(vr_gametime - k.at);
    k.posedSeen       = true; // (jumpkick: the test's samples)
    k.posedLeg.knee   = knee - hip;
    k.posedLeg.kneeAt = knee;
    k.posedLeg.foot   = foot - hip;
    k.posedLeg.since  = t;
    k.posedLeg.c      = phase().c;
    k.posedLeg.e      = phase().e;
    k.posedLeg.air    = !onGround();
    k.posedLeg.hipUp  = hip.z - drawnOrigin().z;
    k.stretchMax = za::max(k.stretchMax, za::max(glm::distance(hip, knee) / thigh, glm::distance(knee, foot) / shin));
    if (t <= w.extendStart())
    {
        k.kneeRise = za::max(k.kneeRise, (knee.z - hip.z) / thigh);
    }
    // The knee's side: off the hip-to-foot line, towards that line's up (a front kick's knee is over it throughout).
    const glm::vec3 d = foot - hip;
    if (const float len = glm::length(d); phase().c >= 0.5f && len > 1e-3f)
    {
        const glm::vec3 dir    = d / len;
        const glm::vec3 upSide = kickUp - dir * glm::dot(kickUp, dir);
        if (glm::length(upSide) > 1e-3f)
        {
            const glm::vec3 off = (knee - hip) - dir * glm::dot(knee - hip, dir);
            k.bendMin           = za::min(k.bendMin, glm::dot(off, glm::normalize(upSide)));
        }
    }
    // The foot at full extension on his view (the frame's own: r_refdef), the first frame from the impact.
    if (!k.footSeen && t >= w.impact())
    {
        vec3_t f, r, u;
        AngleVectors(r_refdef.viewangles, f, r, u);
        const glm::vec3 to    = foot - geom::vec(r_refdef.vieworg);
        const float     ahead = glm::dot(to, geom::vec(f));
        const float     tx    = za::tan(glm::radians(r_refdef.fov_x * 0.5f));
        const float     ty    = za::tan(glm::radians(r_refdef.fov_y * 0.5f));
        if (ahead > 1.f && tx > 1e-3f && ty > 1e-3f)
        {
            k.footSeen = true;
            k.footX    = glm::dot(to, geom::vec(r)) / ahead / tx;
            k.footY    = glm::dot(to, geom::vec(u)) / ahead / ty;
            k.footZ    = foot.z;
        }
    }
    // Its way at full extension (kick2h): the hip-to-foot line against the view's forward, whatever the camera.
    if (!k.extended && t >= w.impact())
    {
        k.extended           = true;
        k.footYaw            = geom::yawDelta(geom::yawOf(foot - hip), viewYaw());
        const glm::vec3 line = foot - hip;
        k.footPitch          = glm::degrees(za::atan2(-line.z, glm::length(glm::vec2{line.x, line.y})));
        k.bodyYaw            = flatsight::stanceYaw();
    }
}

float footToes(int side, const glm::vec3& shinDir, glm::vec3& toes)
{
    const Kick& k = st();
    const Phase p = phase();
    if (!k.running || side != k.side || p.c <= 0.f)
    {
        return 0.f;
    }
    // The sole to the target: the toes up off the shin (vr_flat_kick_toes_up: 0 along it, 1 straight up).
    const float up = za::clamp(vr_flat_kick_toes_up.value, 0.f, 1.f);
    toes           = glm::normalize(shinDir * (1.f - up) + kickUp * up + glm::vec3{0.f, 0.f, 1e-3f});
    if (k.stomp)
    {
        // (stomp2: the foot wholly footTurn's, eased in and out with the raise.)
        toes = levelFwdOf(viewYaw());
        return p.c;
    }
    return za::clamp(0.4f * p.c + 0.6f * p.e, 0.f, 1.f);
}

// stomp2: the standing foot's flat basis (the bind's toe off the ankle, `toe`, on the view's level frame), the ground's
// normal `n` its up: the sole flat on it.
[[nodiscard]] glm::mat3 flatFoot(const glm::vec3& toe, const glm::vec3& n)
{
    const glm::vec3 fwd = levelFwdOf(viewYaw());
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    glm::vec3       x = fwd * toe.x + left * toe.y + kickUp * toe.z;
    x                 = glm::length(x) > 1e-4f ? glm::normalize(x) : fwd;
    glm::vec3 z       = kickUp - x * glm::dot(kickUp, x);
    z                 = glm::length(z) > 1e-4f ? glm::normalize(z) : kickUp;
    glm::mat3 m{x, glm::cross(z, x), z};
    // Tipped from the world's up onto the ground's normal.
    const glm::vec3 axis = glm::cross(kickUp, n);
    if (const float s = glm::length(axis); s > 1e-4f)
    {
        m = glm::mat3_cast(glm::angleAxis(za::asin(za::min(1.f, s)), axis / s)) * m;
    }
    return m;
}

// stomp2: the stomp's foot turn: Foot Pitch/Yaw/Roll at Top eased to at Contact by the stomp's share `e` (toes down +,
// toes out +, the outer edge up +; about the view's level frame), on the ground's normal.
[[nodiscard]] glm::mat3 stompFootRot(int side, const glm::vec3& toe, float e)
{
    const Kick&     k   = st();
    const glm::vec3 fwd = levelFwdOf(viewYaw());
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const float outSign = side == 0 ? 1.f : -1.f; // (about the up axis, + turns towards the body's left: the left leg's out)
    const auto mixed = [e](const Tunable& top, const Tunable& land)
    { return glm::radians(za::clamp(glm::mix(top.value, land.value, za::clamp(e, 0.f, 1.f)), -90.f, 90.f)); };
    const float pitch = mixed(vr_flat_kick_stomp_top_pitch, vr_flat_kick_stomp_land_pitch);
    const float yaw   = mixed(vr_flat_kick_stomp_top_yaw, vr_flat_kick_stomp_land_yaw);
    const float roll  = mixed(vr_flat_kick_stomp_top_roll, vr_flat_kick_stomp_land_roll);
    // (+ about the left tips the toes down; + about the forward lifts the left edge: the left foot's outer one.)
    const glm::quat q         = glm::angleAxis(outSign * yaw, kickUp) * glm::angleAxis(pitch, left) *
                                glm::angleAxis(outSign * roll, fwd);
    const glm::mat3 flatLevel = flatFoot(toe, kickUp);
    const glm::mat3 onGround  = flatFoot(toe, k.groundN) *
                                glm::transpose(flatLevel); // (the level frame tipped onto the ground)
    return onGround * glm::mat3_cast(q) * flatLevel;
}

// jumpkick2: the shin's side axis (the shin basis' y, signed to the world's left side of the kick's level frame).
[[nodiscard]] glm::vec3 shinSide(const glm::mat3& shin)
{
    const glm::vec3 fwd = levelFwdOf(viewYaw());
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    return glm::dot(shin[1], left) >= 0.f ? shin[1] : -shin[1];
}

void footTurn(int side, const glm::vec3& toe, const glm::mat3& shin, glm::mat3& rot)
{
    const Kick& k = st();
    if (k.running && k.stomp && side == k.side)
    {
        rot = stompFootRot(side, toe, phase().e);
        return;
    }
    if (!k.running || !k.jump || side != k.side)
    {
        return;
    }
    // (His words: "I want to rotate the heel a bit inwards". With the toes up and the sole to the target, a roll about
    // the kick's forward swings the heel across: + about the forward turns the toes to the body's right, the right
    // leg's heel in.)
    // jumpkick2 (his words 2026-12-04: "The foot itself should be a little angled towards the center, so the toes
    // pointing slightly towards the left, that's fine. But the ankle itself should not rotate inward, so the foot
    // should not be bent inwards, only rotated"): the turns about the world's forward and left bent the foot sideways
    // off the shin (13 deg with them at 0, 24 deg with his Roll -50: the leg's line not the level forward). Now on the
    // shin's frame: the foot first level with the shin (its side axis the shin's), then turned about the shin (Roll)
    // and tipped about its side (Pitch); the sole stays square to the shin's side.
    const float     inSign = side == 0 ? -1.f : 1.f;
    const glm::vec3 along  = shin[0];
    const glm::vec3 sLeft  = shinSide(shin);                                 // (the turns' axis, signed as before)
    const glm::vec3 sFoot = glm::dot(rot[1], sLeft) >= 0.f ? sLeft : -sLeft; // (the foot's own side kept: sole stays down)
    glm::vec3 toes = rot[0] - sFoot * glm::dot(rot[0], sFoot);
    toes           = glm::length(toes) > 1e-4f ? glm::normalize(toes) : rot[0];
    const glm::mat3 level{toes, sFoot, glm::cross(toes, sFoot)};
    const glm::quat yaw = glm::angleAxis(glm::radians(inSign * za::clamp(vr_flat_kick_jump_foot_yaw.value, -90.f, 90.f)),
                                         kickUp);
    const glm::quat pitch = glm::angleAxis(glm::radians(za::clamp(vr_flat_kick_jump_foot_pitch.value, -90.f, 90.f)), sLeft);
    const glm::quat roll = glm::angleAxis(glm::radians(inSign * za::clamp(vr_flat_kick_jump_foot_roll.value, -90.f, 90.f)),
                                          along);
    rot = glm::mat3_cast(yaw * roll * pitch) * level;
}

void footPosed(int side, const glm::vec3& toe, const glm::mat3& shin, const glm::mat3& rot, const glm::vec3& pos)
{
    Kick& k = st();
    if (k.running && k.jump && side == k.side)
    {
        // jumpkick2: the drawn foot's side axis against the shin: out of the plane square to the shin is a sideways
        // bend at the ankle (the roll he saw, "the foot should not be bent inwards"), about the shin a turn.
        const float inSign = side == 0 ? -1.f : 1.f; // (+ about the kick's forward: the right leg's toes to its left)
        const glm::vec3 along = shin[0];
        const glm::vec3 sSide = shinSide(shin);
        const glm::vec3 fSide = glm::dot(rot[1], sSide) >= 0.f ? rot[1] : -rot[1];
        const glm::vec3 flat  = fSide - along * glm::dot(fSide, along);
        k.posedLeg.ankleSeen  = true;
        // (the sole turned in: the foot's side axis tipped towards the toes' end of the shin... signed so + is the
        // inward bend, the other leg's way)
        k.posedLeg.ankleRoll = -inSign * glm::degrees(za::asin(za::clamp(glm::dot(fSide, along), -1.f, 1.f)));
        k.posedLeg.ankleTurn = glm::length(flat) > 1e-4f
                                   ? -inSign *
                                         glm::degrees(za::atan2(glm::dot(glm::cross(sSide, glm::normalize(flat)), along),
                                                                glm::dot(sSide, glm::normalize(flat))))
                                   : 0.f;
    }
    if (!k.running || !k.stomp || side != k.side)
    {
        return;
    }
    // The sole's normal: the standing foot's world up, turned as the foot is off its flat pose.
    const glm::mat3 flatLevel = flatFoot(toe, kickUp);
    const glm::vec3 sole      = glm::normalize(rot * (glm::transpose(flatLevel) * kickUp));
    StompFoot&      f         = k.foot;
    f.drawn                   = true;
    f.at                      = pos;
    f.axToes                  = rot[0];
    f.axSide                  = rot[1];
    f.axSole                  = sole;
    const Times w             = times();
    if (f.contact || static_cast<float>(vr_gametime - k.at) < w.impact())
    {
        return;
    }
    // The contact (the first frame from it): the sole against the ground, the foot's turn off flat, the target.
    const glm::vec3 fwd = levelFwdOf(viewYaw());
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const glm::vec3 outDir = side == 0 ? left : -left;
    const glm::vec3 n      = k.groundN;
    f.contact              = true;
    f.contactFrame         = host_framecount;
    f.foot                 = pos;
    f.ground               = n;
    f.sole                 = sole;
    f.tilt                 = glm::degrees(za::acos(za::clamp(glm::dot(sole, n), -1.f, 1.f)));
    f.pitch                = glm::degrees(za::atan2(glm::dot(sole, fwd), glm::dot(sole, n)));
    f.roll                 = glm::degrees(za::atan2(-glm::dot(sole, outDir), glm::dot(sole, n)));
    f.yaw                  = geom::yawDelta(geom::yawOf(rot[0]), geom::yawOf(flatLevel[0])) * (side == 0 ? 1.f : -1.f);
    if (vr_flat_kick_debug.value != 0.f)
    {
        Con_Printf(
            "flatkick stomp foot: contact at %.3f s (frame %d, the game told at frame %d); target %.1f u ahead, %.1f "
            "u out to the %s leg's side, %.1f u over his floor (%.1f %.1f %.1f), the ankle %.1f u off it; sole %.1f "
            "deg off the ground's normal (%.2f %.2f %.2f): pitch %.1f (toes down +), roll %.1f (outer edge up +), yaw "
            "%.1f (toes out +); set: top %.0f/%.0f/%.0f, contact %.0f/%.0f/%.0f (pitch/yaw/roll)\n",
            static_cast<float>(vr_gametime - k.at),
            f.contactFrame,
            f.sentFrame,
            f.ahead,
            f.side,
            side ? "right" : "left",
            f.over,
            f.target.x,
            f.target.y,
            f.target.z,
            glm::distance(pos, f.target),
            f.tilt,
            n.x,
            n.y,
            n.z,
            f.pitch,
            f.roll,
            f.yaw,
            vr_flat_kick_stomp_top_pitch.value,
            vr_flat_kick_stomp_top_yaw.value,
            vr_flat_kick_stomp_top_roll.value,
            vr_flat_kick_stomp_land_pitch.value,
            vr_flat_kick_stomp_land_yaw.value,
            vr_flat_kick_stomp_land_roll.value);
    }
}

int stompStage()
{
    return stageAt(st(), vr_gametime);
}

const StompFoot& stompFoot()
{
    return st().foot;
}

bool stomping()
{
    const Kick& k = st();
    return k.running && k.stomp;
}

bool jumping()
{
    const Kick& k = st();
    return k.running && k.jump;
}

bool posed(Posed& out)
{
    return legPose(st(), out);
}

float torsoLean()
{
    // (His words: in the chamber "slightly tilt my torso back", on the extension "tilt my torso back even further".)
    return -bodyShare() * phase().body(za::clamp(vr_flat_kick_lean_chamber.value, -45.f, 45.f),
                                       za::clamp(vr_flat_kick_lean.value, -45.f, 45.f));
}

void view(float yaw, glm::vec3& angles, glm::vec3& shift)
{
    const Phase p = phase();
    if (p.bc <= 0.f && p.be <= 0.f && p.j <= 0.f)
    {
        return;
    }
    // A small move with the chamber, the snap with the extension, the jolt on the impact.
    const float follow = za::clamp(vr_flat_kick_cam_follow.value, 0.f, 2.f) * bodyShare(); // (kickstomp: a stomp's share)
    const float rollSide = st().side == 1 ? 1.f : -1.f;
    const float pitch    = p.body(za::clamp(vr_flat_kick_cam_chamber_pitch.value, -20.f, 20.f),
                                  za::clamp(vr_flat_kick_cam_pitch.value, -20.f, 20.f));
    const float back     = p.body(za::clamp(vr_flat_kick_cam_chamber_back.value, -16.f, 16.f),
                                  za::clamp(vr_flat_kick_cam_back.value, -16.f, 16.f));
    const float down     = p.body(za::clamp(vr_flat_kick_cam_chamber_down.value, -16.f, 16.f),
                                  za::clamp(vr_flat_kick_cam_down.value, -16.f, 16.f));
    angles.x += follow * pitch + p.j * za::clamp(vr_flat_kick_cam_impact_pitch.value, -20.f, 20.f);
    angles.z += follow * p.be * rollSide * za::clamp(vr_flat_kick_cam_roll.value, -20.f, 20.f);
    const glm::vec3 fwd = levelFwdOf(yaw);
    shift += -fwd * (follow * back + p.j * za::clamp(vr_flat_kick_cam_impact_back.value, -16.f, 16.f)) -
             kickUp * (follow * down);
}

} // namespace qvr::flatkick
