// vr_flatkick.cpp -- flatscreen play's front kick (vr_flatkick.hpp; flatkick, his words 2026-12-01; FLATPLAY.md, "The
// front kick"). The drawn kick (the leg, the hands, the trunk, the view) on the kick's own clock, the game told as the
// leg reaches out (impulse 19: vr_melee_bash.cpp VR_FlatKick, the two-handed shove's blow with the kick's numbers), the
// torso-height aim both share, and vr_flat_kick_test.

#include "vr_flatkick.hpp"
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
#include "progs.h"
#include "server.h"
#include "world.h"
#include "console.h"
#include "client.h"
#include "q_sound.h"
#include "render.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_bodyaction.hpp"
#include "vr_box3d.hpp"
#include "vr_decals.hpp"
#include "vr_flatlegsweep.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_engine_server.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_geom.hpp"
#include "vr_main.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_srvrandom.hpp"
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
namespace
{

constexpr glm::vec3 kickUp{0.f, 0.f, 1.f};
// The kick's reach in height (the foot's aim, units over the kicker's box bottom): a leg reaches no higher, no lower.
// (The highest: vr_flat_kick_aim_max, aimMax.)
constexpr float aimLowest = 10.f;
// kickaim: looking down, the kick reaches lower: down to this over the box bottom (a body on the floor).
constexpr float aimFloor = 2.f;
// The kick's foot path as the game estimates it (footPath: a remote client's; torsoAim's tilt): his hip a little under
// his origin, the leg about 1.4 thigh-and-shin lengths of a man's 28 units out, as the drawn kick's.
constexpr float pathHipUnder = 4.f;
constexpr float pathReach    = 40.f;

// The kicking leg's chain is solved this share short of straight (its length times its stretch): the knee keeps a
// little bend, on its own side, and never pops through.
constexpr float straightShare = 0.985f;

// The kick's parts' times (seconds), vr_flat_kick_anim_speed times faster. Two chained motions (flatkick2, his words
// 2026-12-01: "knee gets raised up to the torso, and then I extend the leg and kick"): the chamber, then the extension,
// which starts `handoff` of the chamber's time before the chamber ends (a combo: one flows into the other); then the
// hold, the retraction (back to the chamber) and the recovery (the foot down).
// stomp2 (his words 2026-12-01, words_1201flat4 item 2: "The knee should be raised up, and then it should hold there for a
// split second, and then it should stomp down forcefully"): a stomp's parts on the same clock: the raise (chamber), the
// hold at its top (`top`: the extension starts that long after the chamber's end; 0 for a kick), the stomp down
// (extend; the contact at impact()), the foot planted (hold: the settle), no retraction, the recovery (the foot back up).
struct Times
{
    float               chamber, extend, hold, retract, recover, handoff;
    float               top{0.f};
    [[nodiscard]] float extendStart() const
    {
        return chamber * (1.f - handoff) + top;
    }
    [[nodiscard]] float impact() const
    {
        return extendStart() + extend;
    }
    [[nodiscard]] float retractStart() const
    {
        return impact() + hold;
    }
    [[nodiscard]] float recoverStart() const
    {
        return za::max(chamber, retractStart() + retract);
    }
    [[nodiscard]] float total() const
    {
        return recoverStart() + recover;
    }
};

[[nodiscard]] Times times(float speed, bool stomp = false)
{
    const float k = 1.f / (za::clamp(vr_flat_kick_anim_speed.value, 0.25f, 4.f) * za::clamp(speed, 0.1f, 1.f));
    if (stomp)
    {
        return {za::clamp(vr_flat_kick_stomp_raise_time.value, 0.02f, 1.f) * k,
                za::clamp(vr_flat_kick_stomp_time.value, 0.02f, 1.f) * k,
                za::clamp(vr_flat_kick_stomp_settle.value, 0.f, 1.f) * k,
                0.f,
                za::clamp(vr_flat_kick_stomp_recover_time.value, 0.02f, 1.f) * k,
                0.f,
                za::clamp(vr_flat_kick_stomp_hold_time.value, 0.f, 1.f) * k};
    }
    return {za::clamp(vr_flat_kick_chamber_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_extend_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_hold_time.value, 0.f, 1.f) * k,
            za::clamp(vr_flat_kick_retract_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_recover_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_handoff.value, 0.f, 0.8f)};
}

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

// A seat's kick (seat::Part::FlatKick).
// NOLINTNEXTLINE(clang-analyzer-optin.performance.Padding): fields kept in their reading order (a few per game)
struct Kick
{
    bool   running{false};
    bool   sent{false}; // the game told (impulse 19)
    double at{-1e9};    // its start (vr_gametime)
    double ready{-1e9}; // the key kicks again from here
    int    side{1};     // the kicking leg (0 the body's left, 1 its right)
    bool   aimFound{false};
    float  aimZ{0.f}; // the torso height it goes for (world), with aimFound
    int    kicks{0};
    int    blocked{0}; // presses refused by flatplay::blowBlocked (crouching, lying down, ...)
    // The drawn leg as posed through this kick (legPosed; the report and vr_flat_kick_test):
    float kneeRise{0.f}; // the knee's highest over the hip in the chamber, a share of the thigh
    float bendMin{1e9f}; // the knee's least way off the hip-to-foot line to its bend's side (units; over 0: the right way)
    float stretchMax{0.f};        // the longest of the thigh and the shin over its own length
    bool  footSeen{false};        // the foot at full extension (the first frame from the impact) on the view:
    float footX{0.f}, footY{0.f}; // ... -1..1 from the centre to the edges (y up)
    float footZ{0.f};             // ... its height (the world)
    bool  extended{false}; // the leg at full extension (the first frame from the impact, whatever the camera; kick2h):
    float footYaw{0.f};    // ... the hip-to-foot line's level yaw off the view's (degrees, + to his left)
    float footPitch{0.f};  // ... its pitch (degrees, down +; kickaim)
    float bodyYaw{0.f};    // ... the body's yaw off the view then (the long gun's stance turn, flatsight::stanceYaw)
    float speed{1.f};      // its animation's speed, set at the press (kickhit: flatplay::tiredSpeed, low stamina's)
    // kickhit: the foot's path as drawn (leg, its last frame; footPath, the game's): the hip and the full extension off
    // the player's origin; and the foot stopped at a wall or a prop (contact) through this kick.
    bool      pathSeen{false};
    glm::vec3 hipOff{0.f}, extOff{0.f};
    bool      stopped{false};
    float     stopGap{0.f}; // ... the foot's centre from the surface met at full extension (units)
    int       stopEnt{-1};  // ... what it met (0 the world)
    // jumpkick (his words 2026-12-01: kicking while jumping "the kicking leg doesn't look correct (it seems to move
    // unpredictably as you jump). The kicking leg should ignore the jumping animation"): pressed in the air; the aim's height
    // kept off the drawn origin (the leg's way holds to the body as it rises and falls, not to the world's height at the press).
    bool  jump{false};
    float aimRel{0.f};
    // kicks (his words 2026-12-03: in a jump kick "my leg should be extended for the duration that I'm in the air ... it
    // should get retracted as I'm touching the ground and if I hit an enemy during any moment where the leg is extended,
    // that should count as a jump kick and at that point it should retract automatically"; vr_flat_kick_jump_hold): the
    // jumping kick's leg held at full extension (its clock stopped at the impact: `at` moved on each frame) until the foot
    // meets something (the game's blow sent then), the ground within Jumping Retract Height, or the cap.
    JumpHold hold;
    int      cancels{0}; // vrkick2: kicks stopped before their blow (cancelPress: the menu's both sticks)
    bool vr{false}; // vrkick: pressed with a headset on (vr_kick: the right stick's click; vr_stick_up): the view's angles the head's
    bool stomp{false}; // kickstomp: looking down past vr_flat_kick_stomp_pitch at the press: the foot down, not out
                       // (aimRel then the stomp's height off his origin: his floor, or the body stomped)
    // Each leg's pose on the ground (off the hip, on the view's level frame: forward, left, up; the knee's way
    // likewise), what the kicking leg starts from and goes back to in the air instead of the jump's tucked legs.
    glm::vec3 restOff[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 restKnee[2]{glm::vec3{1.f, 0.f, 0.f}, glm::vec3{1.f, 0.f, 0.f}};
    bool      restSeen[2]{false, false};
    // The kicking leg as last posed (posed(); vr_flat_kick_jump_test).
    bool  posedSeen{false};
    Posed posedLeg;
    // stomp2: the ground's normal under the stomp's spot (at the press) and the stomping foot as drawn (stompFoot()).
    glm::vec3 groundN{0.f, 0.f, 1.f};
    StompFoot foot;
};

[[nodiscard]] Kick& seatKick()
{
    return seat::part<Kick>(seat::current(), seat::Part::FlatKick);
}

// flatanimsync: another player's kick as posed now (avatar::poseOther: bodyaction::posingOther), from his body action; the
// rest the kick's code keeps of a body (the legs' pose on the ground, what was drawn) kept here for the bodies posed so.
Kick seenKick; // seat-shared: filled afresh from each other body's action as it is posed

// The kick of the body posed now: another player's (seenKick, from his body action) or the seat's own.
[[nodiscard]] Kick& st()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    if (!o)
    {
        return seatKick();
    }
    const bodyaction::State& a = o->action;
    Kick&                    k = seenKick;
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
    return {cl.viewangles[PITCH], cl.viewangles[YAW], cl.viewangles[ROLL]};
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
    return times(st().speed, st().stomp);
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

[[nodiscard]] glm::vec3 levelFwdOf(float yawDeg)
{
    const float y = glm::radians(yawDeg);
    return {za::cos(y), za::sin(y), 0.f};
}

// The player's origin as drawn (the avatar's legs are posed off it).
[[nodiscard]] glm::vec3 drawnOrigin()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    return o ? o->origin : geom::vec(cl_entities[cl.viewentity].origin);
}

// The drawn kick's aim, as the press finds it: the local game's (torsoAim on the server's VM); a client of another
// server (mpgame: his MP notes 2026-12-07, client 2 "saw the kick target much higher than normal": it drew it at
// vr_flat_kick_height, no aim of its own) draws it at the server's rule from its own box and camera (ownAim).
void aimAtPress(Kick& k)
{
    k.aimFound    = false;
    k.aimRel      = k.stomp ? -24.f : 0.f; // (kickstomp, a client of another server: the standing hull's bottom)
    k.groundN     = kickUp;
    k.foot.ahead0 = za::clamp(vr_flat_kick_stomp_ahead.value, -16.f, 48.f); // (stomp3: no server here: Ahead alone)
    if (!sv.active)
    {
        if (!k.stomp)
        {
            const float oz = drawnOrigin().z;
            k.aimFound     = true;
            k.aimZ         = ownAim(oz, ownView().x);
            k.aimRel       = k.aimZ - oz;
        }
        return;
    }
    const progs::ServerVm vm;
    if (const edict_t* p = progs::localPlayer(); p && k.stomp)
    {
        // (kickstomp: the foot comes down on the body stomped, else on his floor.)
        const Stomp s = stompAim(p, viewYaw(), ownView().x);
        k.foot.ahead0 = stompAhead(p, ownView().x); // (stomp3: the crosshair's share in)
        k.foot.body   = s.found;
        k.aimFound    = s.found;
        k.aimZ        = s.at.z;
        k.aimRel      = s.at.z - p->v.origin[2];
        // (stomp2: the ground's normal under the spot, the world's: the sole lands flat on it.)
        vec3_t        a  = {s.at.x, s.at.y, s.at.z + 8.f};
        vec3_t        b  = {s.at.x, s.at.y, s.at.z - 40.f};
        const trace_t tr = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, const_cast<edict_t*>(p));
        if (!tr.allsolid && tr.fraction < 1.f && tr.plane.normal[2] > 0.7f)
        {
            k.groundN = geom::vec(tr.plane.normal);
        }
    }
    else if (p)
    {
        const Aim a = torsoAim(p, viewYaw(), ownView().x);
        k.aimFound  = true;
        k.aimZ      = a.z;
        k.aimRel = a.z -
                   p->v.origin[2]; // (off his origin on the server: the drawn one trails it by a frame's rise in a jump)
    }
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
    return static_cast<float>(vr_gametime - k.at) >= times(k.speed, k.stomp).impact();
}

// The seat whose player is `player` (the local one's: seat 0 with one seat), null if none draws him (a client's).
[[nodiscard]] const Kick* kickOf(const edict_t* player)
{
    if (!player)
    {
        return nullptr;
    }
    int s = seat::seatOfPlayer(NUM_FOR_EDICT(const_cast<edict_t*>(player)));
    if (s < 0 && player == progs::localPlayer())
    {
        s = 0;
    }
    return s >= 0 ? &seat::part<Kick>(seat::at(s), seat::Part::FlatKick) : nullptr;
}

GameReport report;           // seat-shared: the game's last kick (the server's; the tests read it)
bool       kicking  = false; // seat-shared: while the game's VR_FlatKick runs (one call, on the server)
bool       gameJump = false; // seat-shared: ... and it is a jumping kick (jumpkick: its Jumping multipliers)
bool       flatBlow = false; // seat-shared: while a flat blow lands (VR_FlatShove's VR_Bash_Land, on the server)
FootBlow   foot; // seat-shared: kickmelee: the kick's foot while VR_FlatKick_Weapons asks the weapons (on the server)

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
    const GameReport& r = report;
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

// ---- vr_flat_kick_test ----------------------------------------------------------------------------------------------
// A grunt put fresh ahead of him (vrtesthall, god, notarget) for every blow: kicks against two-handed shoves (both hands
// empty). 1) the push: vr_knockdown 0, KT_PUSH of each, the grunt's speed just after it (the kick's faster); 2) the
// stamina the game asks of each (the kick's vr_flat_kick_stamina times the shove's) and the kick's aim (the grunt's
// torso height, at it); 3) the knockdowns: vr_knockdown 1, the server's random numbers seeded alike, KT_ROLLS of each
// (the kick's more); 4) a kick with nothing in front (its aim at his own torso height); 5) the first kick as drawn
// (flatkick2): the knee high at the chamber's peak, bending the right way, no bone past the stretch limit, the foot near
// the middle of his view at full extension; 6) the blow states (gateStep); 7) quadkick: a kick with Quad Damage on (series
// 5): its damage and push asked vr_flat_kick_quad_damage / _push times the first plain kick's, the health lost quad's x4 on
// top. `vr_flat_kick_test shots`: six screenshots through the second kick seen from
// his side (vr_flat_orbit) and six through the third in his own eyes (testShots; his review). Each wait is a condition
// (the monster there, the game's blow counted, its frames watched); a blow that never lands in testGiveUp frames is a
// FAIL "timed out". Ends "flat_kick_test: N passed, M failed".

constexpr int     pushTrials  = 3;
constexpr int     rollTrials  = 16;
constexpr int     watchFrames = 24; // the grunt watched after the blow (a knockdown starts within it)
constexpr int     speedFrames = 4;  // its speed read over the first of them
constexpr int     testGiveUp  = 900;
constexpr za::U64 rollSeed    = 1201u;

enum class Stage
{
    Wait,   // the map
    Spawn,  // a fresh grunt asked for
    Settle, // it is there: stamina full, a few frames
    Blow,   // the blow asked until the game counts it
    Watch,  // the grunt watched
    Gate,   // the states that stop a blow (gateStep)
    Done
};

struct KickTest
{
    bool  on{false};
    bool  shots{false};
    Stage stage{Stage::Wait};
    int   series{0}; // 0 push (kicks), 1 push (shoves), 2 rolls (kicks), 3 rolls (shoves), 4 the empty kick
    int   trial{0};
    int   frames{0};
    int   total{0};
    int   grunt{0};       // its edict number
    bool  spawned{false}; // the next grunt asked for
    int   countWas{0};
    float speed{0.f};
    bool  down{false}; // fell (its vr_knockdown 1) while watched
    int   downsWas{0}; // the game's knockdown rolls before the blow
    float speedSum[2]{0.f, 0.f};
    int   downs[2]{0, 0};
    float chanceSum[2]{0.f, 0.f}; // the knockdown rolls' chances (VR_Knockdown_Try's), summed
    int   rolls[2]{0, 0}; // ... the blows that rolled (a grunt the blow's own stagger toppled first never rolls)
    // quadkick: the first plain kick's (series 0) and the quad kick's (series 5): damage and push asked, health lost.
    float healthWas{0.f};
    float damage[2]{0.f, 0.f}, quadPush{0.f}, lost[2]{0.f, 0.f}, quadSpeed{0.f};
    float stamina[2]{0.f, 0.f};
    float push[2]{0.f, 0.f};
    float aimZ{0.f}, torsoZ{0.f}, wantZ{0.f};
    int   aimTarget{0};
    Kick  drawn;   // the first kick as drawn (its legPosed measures, his own view: no orbit)
    int   gate{0}; // gateStep's step
    int   kicksWas{0}, blockedWas{0};
    int   shot{0};
    float knockdownWas{1.f}; // vr_knockdown and vr_knockdown_chance before the test (put back at its end)
    float chanceWas{0.6f};
    float surpriseWas{1.f}; // vr_knockdown_surprise (off for the rolls: an unaware grunt, notarget's, always falls)
    float damageWas{0.f};   // vr_knockdown_damage (off for the rolls: the kick's harder blow's health lost raised its
                            // chance besides vr_flat_kick_knockdown, kickhit)
    testkit::Tally tally;
};

// The knockdowns' odds for the rolls: every monster's chance this much (the default 0.6 knocks a grunt down at almost
// every shove: both would always fall, the kick's extra chance unseen).
constexpr float rollChance = 0.3f;

KickTest kt; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool kickSeries(int s)
{
    return s == 0 || s == 2 || s == 4 || s == 5;
}

// quadkick: his Quad Damage on (30 s, quad's own field: no item, no sound) or off, on the server's player.
void setQuad(bool on)
{
    if (!sv.active)
    {
        return;
    }
    // (On the server's VM, whichever is active here: the test's end may come with none.)
    qcvm_t* const was = qcvm;
    if (was != &sv.qcvm)
    {
        if (was)
        {
            PR_SwitchQCVM(nullptr);
        }
        PR_SwitchQCVM(&sv.qcvm);
    }
    const edict_t* p = progs::localPlayer();
    if (eval_t* q = p ? GetEdictFieldValueByName(const_cast<edict_t*>(p), "super_damage_finished") : nullptr)
    {
        q->_float = on ? static_cast<float>(qcvm->time) + 30.f : 0.f;
    }
    if (was != &sv.qcvm)
    {
        PR_SwitchQCVM(nullptr);
        if (was)
        {
            PR_SwitchQCVM(was);
        }
    }
}

[[nodiscard]] int trialsOf(int s)
{
    return s <= 1 ? pushTrials : s <= 3 ? rollTrials : 1;
}

// The server's edict `n` when it is a living monster, else null (on the server's VM).
[[nodiscard]] edict_t* liveMonster(int n)
{
    if (n <= 0 || n >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(n);
    return !e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f ? e : nullptr;
}

// The test's grunt: the nearest living monster within 120 units of him.
[[nodiscard]] int findGrunt(const edict_t* p)
{
    int   best  = 0;
    float bestD = 120.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = liveMonster(i);
        if (!e)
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

void testCheck(bool ok, const char* what)
{
    if (kt.tally.check(ok, "flat_kick_test", what))
    {
        Con_Printf("flat_kick_test: PASS %s\n", what);
    }
}

void testEnd()
{
    KickTest&   t     = kt;
    const float sp[2] = {t.speedSum[0] / pushTrials, t.speedSum[1] / pushTrials};
    Con_Printf(
        "flat_kick_test: push speed kick %.1f shove %.1f u/s; push asked kick %.2f shove %.2f; stamina kick %.1f shove %.1f; "
        "knockdowns kick %d/%d shove %d/%d\n",
        sp[0],
        sp[1],
        t.push[0],
        t.push[1],
        t.stamina[0],
        t.stamina[1],
        t.downs[0],
        rollTrials,
        t.downs[1],
        rollTrials);
    testCheck(sp[0] > sp[1] && sp[1] > 1.f, "the kick pushes the grunt faster than the two-handed shove");
    testCheck(t.push[0] > t.push[1], "the kick's push asked is over the shove's");
    const float want = t.stamina[1] * za::clamp(vr_flat_kick_stamina.value, 0.f, 10.f);
    testCheck(t.stamina[1] > 0.f && za::abs(t.stamina[0] - want) < 0.01f,
              "the kick costs vr_flat_kick_stamina (1.5) times the two-handed shove's stamina");
    // (The chance itself, not the falls counted: the seeded draws are not the same ones for both series once anything else
    // on the server draws in between: 8/16 against 9/16 was seen at 0.70 against 0.40, flatkick2.)
    // (Over the blows that rolled: a grunt the kick's own stagger toppled before the roll has none, the chance not asked.
    // Seen since vr_flat_shove_push 0.6, kickpush3: the first seeded kick, 15 of 16 rolled; the average over all 16 was
    // 0.388 against 0.413.)
    const float kickChance  = t.rolls[0] > 0 ? t.chanceSum[0] / static_cast<float>(t.rolls[0]) : 0.f;
    const float shoveChance = t.rolls[1] > 0 ? t.chanceSum[1] / static_cast<float>(t.rolls[1]) : 0.f;
    const float wantChance  = za::min(1.f, shoveChance * za::clamp(vr_flat_kick_knockdown.value, 0.f, 20.f));
    Con_Printf("flat_kick_test: knockdown chance kick %.3f (%d rolled) shove %.3f (%d rolled) (want %.3f)\n",
               kickChance,
               t.rolls[0],
               shoveChance,
               t.rolls[1],
               wantChance);
    testCheck(t.rolls[0] >= rollTrials / 2 && t.rolls[1] >= rollTrials / 2 && shoveChance > 0.f &&
                  kickChance > shoveChance && za::abs(kickChance - wantChance) < 0.01f,
              "the kick's knockdown chance is vr_flat_kick_knockdown (1.75) times the shove's");
    // quadkick (his words 2026-12-01): with Quad Damage on, the kick's damage vr_flat_kick_quad_damage (1.5) times more
    // on top of quad's own x4 (T_Damage), its push vr_flat_kick_quad_push (1.5) times more.
    const float quadDmg  = za::max(0.f, vr_flat_kick_quad_damage.value);
    const float quadPush = za::max(0.f, vr_flat_kick_quad_push.value);
    Con_Printf(
        "flat_kick_test: quad kick: damage asked %.2f (plain %.2f, want %.2f), push asked %.2f (plain %.2f, want %.2f), "
        "health lost %.1f (plain %.1f), speed %.1f (plain %.1f)\n",
        t.damage[1],
        t.damage[0],
        t.damage[0] * quadDmg,
        t.quadPush,
        t.push[0],
        t.push[0] * quadPush,
        t.lost[1],
        t.lost[0],
        t.quadSpeed,
        sp[0]);
    testCheck(t.damage[0] > 0.f && za::abs(t.damage[1] - t.damage[0] * quadDmg) < 0.01f,
              "with quad the kick's damage is vr_flat_kick_quad_damage (1.5) times the plain kick's");
    testCheck(t.push[0] > 0.f && za::abs(t.quadPush - t.push[0] * quadPush) < 0.01f,
              "with quad the kick's push is vr_flat_kick_quad_push (1.5) times the plain kick's");
    testCheck(t.lost[0] > 0.f && t.lost[1] >= za::min(t.healthWas, t.lost[0] * 4.f * quadDmg) - 1.f,
              "with quad the grunt loses quad's x4 times the kick's 1.5 (or all its health)");
    setQuad(false);
    Con_Printf("flat_kick_test: aim z %.1f, the grunt's torso %.1f (want %.1f), target %d\n", t.aimZ, t.torsoZ, t.wantZ, t.aimTarget);
    testCheck(t.aimTarget > 0 && za::abs(t.aimZ - t.wantZ) < 0.5f && za::abs(t.torsoZ - t.wantZ) < 0.5f,
              "the kick aims at the grunt's torso height");
    // The drawn leg (flatkick2): the chamber high, the knee bending its way, the stretch within its limit, the foot
    // near the middle of his view at full extension.
    const Kick& d     = t.drawn;
    const float limit = za::clamp(vr_flat_kick_stretch.value, 1.f, 1.5f);
    Con_Printf(
        "flat_kick_test: drawn leg: knee rise %.2f of the thigh at the chamber, bend side min %.1f, longest bone x%.3f "
        "(limit x%.2f), foot on screen %s %.2f %.2f (z %.1f, aim %.1f)\n",
        d.kneeRise,
        d.bendMin < 1e8f ? d.bendMin : 0.f,
        d.stretchMax,
        limit,
        d.footSeen ? "at" : "unseen",
        d.footX,
        d.footY,
        d.footZ,
        t.aimZ);
    testCheck(d.kneeRise >= 0.6f,
              "the knee rises high at the chamber's peak (over 0.6 of the thigh above the hip: up to the chest)");
    testCheck(d.stretchMax > 0.f && d.bendMin < 1e8f && d.bendMin > 0.f,
              "the knee bends the right way (above the hip-to-foot line) through the chamber and the extension");
    testCheck(d.stretchMax > 0.f && d.stretchMax <= limit + 0.005f, "no leg bone longer than the stretch limit");
    // (kickhit: the foot's height follows the tunables, not a fixed share of the screen: his promoted reach 1.5, stretch
    // 1.5 and aim up 6 put it at -0.42 of the half-height, under the old 0.3. It goes to the torso aim plus
    // vr_flat_kick_aim_up; on the screen.)
    const float footWant = t.aimZ + za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f);
    testCheck(d.footSeen && za::abs(d.footZ - footWant) < 1.5f && za::abs(d.footY) < 0.9f && za::abs(d.footX) < 0.6f,
              "at full extension the foot is on the screen at the torso aim plus vr_flat_kick_aim_up");
    Cbuf_AddText(
        va("vr_knockdown %g; vr_knockdown_chance %g; vr_knockdown_surprise %g; tune vr_knockdown_damage %g; vr_flat_orbit\n",
           t.knockdownWas,
           t.chanceWas,
           t.surpriseWas,
           t.damageWas));
    t.tally.verdict("flat_kick_test");
    t.on = false;
}

// The empty kick's check (series 4): nothing ahead, its aim at his own torso height.
void checkEmpty(const edict_t* p)
{
    const GameReport& r = report;
    const float own = p->v.absmin[2] + (p->v.absmax[2] - p->v.absmin[2]) * za::clamp(vr_flat_kick_aim_own.value, 0.f, 1.f);
    Con_Printf("flat_kick_test: nothing ahead: aim z %.1f, his torso %.1f, target %d\n", r.aimZ, own, r.target);
    testCheck(r.target == 0 && za::abs(r.aimZ - za::clamp(own, p->v.absmin[2] + aimLowest, p->v.absmin[2] + aimMax())) < 0.5f,
              "with nothing ahead the kick goes at his own torso height");
}

// The pictures (`shots`): six through the second kick from his side (vr_flat_orbit), six through the third in his own
// eyes (the first-person view he plays in): halfway up, the chamber's peak (the hand-off), halfway out, full extension,
// halfway back, halfway down.
void testShots()
{
    KickTest& t = kt;
    // (Not the first kick's: the console is still going up through it.)
    if (!t.shots || t.series != 0 || (t.trial != 1 && t.trial != 2) || !st().running)
    {
        return;
    }
    const float since = static_cast<float>(vr_gametime - st().at);
    while (t.shot < shotCount && since >= shotTime(t.shot))
    {
        Cbuf_AddText("screenshot\n");
        t.shot++;
    }
}

// 6) The states that stop a blow (flatplay::blowBlocked; his words 2026-12-01): crouched (+flatcrouch), the kick
// refused and the shove not; lying down (vr_prone_toggle), both refused. Each step waits on its state (eased in), then
// presses both and looks 3 frames later; then lets go and waits for him to stand.
void gateStep(KickTest& t)
{
    const Kick& k      = st();
    const bool  shoves = flatplay::shoving(HAND_OFF) || flatplay::shoving(HAND_MAIN);
    const auto  press  = [&t, &k]
    {
        t.kicksWas   = k.kicks;
        t.blockedWas = k.blocked;
        Cbuf_AddText("vr_flat_kick_now; vr_flat_shove_now\n");
        t.gate++;
        t.frames = 0;
    };
    const auto next = [&t](const char* text)
    {
        Cbuf_AddText(text);
        t.gate++;
        t.frames = 0;
    };
    switch (t.gate)
    {
        case 0:
            next("+flatcrouch\n");
            return;
        case 1:
            if (t.frames >= 3 && flatplay::crouchHeld() && flatplay::crouchRatio() > 0.5f && !shoves && !busy())
            {
                press();
                return;
            }
            break;
        case 2:
            if (t.frames >= 3)
            {
                testCheck(k.kicks == t.kicksWas && k.blocked > t.blockedWas, "no kick while crouching");
                testCheck(shoves, "the shove still works while crouching");
                next("-flatcrouch\n");
            }
            return;
        case 3:
            if (!shoves && flatplay::crouchRatio() < 0.05f)
            {
                next("vr_prone_toggle\n");
                return;
            }
            break;
        case 4:
            if (flatplay::proneRatio() > 0.95f)
            {
                press();
                return;
            }
            break;
        case 5:
            if (t.frames >= 3)
            {
                testCheck(k.kicks == t.kicksWas && k.blocked > t.blockedWas, "no kick while lying down");
                testCheck(!shoves && flatplay::blowBlocked(false) != nullptr, "no shove while lying down");
                next("vr_prone_toggle\n");
            }
            return;
        case 6:
            if (flatplay::proneRatio() < 0.01f)
            {
                // (quadkick: on to the quad kick, series 5.)
                t.series = 5;
                t.trial  = 0;
                t.stage  = Stage::Spawn;
                t.frames = 0;
                return;
            }
            break;
        default:
            t.stage = Stage::Done;
            return;
    }
    if (t.frames > testGiveUp)
    {
        testCheck(false, va("timed out (the blow states' step %d)", t.gate));
        t.stage = Stage::Done;
    }
}

// One frame of the test, on the server's VM; true when it is over.
[[nodiscard]] bool testStep(KickTest& t)
{
    const progs::ServerVm vm;
    const edict_t*        p = progs::localPlayer();
    t.frames++;
    switch (t.stage)
    {
        case Stage::Wait:
            if (p)
            {
                Cbuf_AddText("vr_knockdown 0\n");
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        case Stage::Spawn:
            // (The last grunt killed first, then the next asked for once none is near: a kill asked with the spawn
            // could take the new one, the nearest.)
            // (Removed, not killed: its body left there tripped the next one, a knockdown of its own.)
            if (t.frames == 1)
            {
                t.spawned = false;
                if (t.grunt > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                    t.grunt = 0;
                }
            }
            if (!t.spawned && t.frames % 30 == 15)
            {
                Cbuf_AddText("vr_test_kill 1\n"); // (another still near: killed, every 30 frames while one is)
            }
            else if (!t.spawned && t.frames > 2 && findGrunt(p) == 0 && t.series != 4)
            {
                t.spawned = true;
                Cbuf_AddText("vr_test_spawn 0; vr_test_spawn_dist 44; impulse 241\n");
            }
            else if (t.series == 4 ? t.frames > 2 && findGrunt(p) == 0 : t.spawned && (t.grunt = findGrunt(p)) > 0)
            {
                Cbuf_AddText("vr_stamina_set 1\n");
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (no grunt ahead)");
                t.stage = Stage::Done;
            }
            break;
        case Stage::Settle:
            if (t.frames >= 3 && !busy() && !flatplay::shoving(0) && !flatplay::shoving(1))
            {
                // (The grunt's torso as it stands, before the blow moves it: what the kick should go for.)
                if (const edict_t* g = liveMonster(t.grunt); g && t.series == 0 && t.trial == 0)
                {
                    t.wantZ = g->v.absmin[2] +
                              (g->v.absmax[2] - g->v.absmin[2]) * za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
                }
                t.countWas       = kickSeries(t.series) ? report.kicks : report.shoves;
                t.downsWas       = report.downs;
                report.chance    = -1.f; // (a blow that never rolls shows it: kept out of the chance's average)
                const edict_t* g = liveMonster(t.grunt);
                t.healthWas      = g ? g->v.health : 0.f;
                setQuad(t.series == 5);
                // (`shots`: the second kick seen from his side, the third in his eyes; testShots.)
                if (t.shots && t.series == 0 && t.trial >= 1)
                {
                    Cbuf_AddText(t.trial == 1 ? "vr_flat_orbit 90 80 6\n" : "vr_flat_orbit\n");
                    t.shot = 0;
                }
                t.stage  = Stage::Blow;
                t.frames = 0;
            }
            break;
        case Stage::Blow:
        {
            const int now = kickSeries(t.series) ? report.kicks : report.shoves;
            if (now != t.countWas)
            {
                t.stage     = Stage::Watch;
                t.frames    = 0;
                t.speed     = 0.f;
                t.down      = false;
                const int i = kickSeries(t.series) ? 0 : 1;
                if (t.series < 4) // (the empty kick lands on nothing: no stamina paid, no push)
                {
                    t.stamina[i] = report.stamina;
                    t.push[i]    = report.push;
                }
                if ((t.series == 0 && t.trial == 0) || t.series == 5) // (quadkick: the blow lands this frame)
                {
                    const int q = t.series == 5 ? 1 : 0;
                    t.damage[q] = report.damage;
                    t.lost[q] = t.healthWas -
                                (t.grunt > 0 && t.grunt < qcvm->num_edicts ? EDICT_NUM(t.grunt)->v.health : t.healthWas);
                    if (q)
                    {
                        t.quadPush = report.push;
                    }
                }
                if (t.series == 0 && t.trial == 0)
                {
                    t.aimZ      = report.aimZ;
                    t.torsoZ    = report.torsoZ;
                    t.aimTarget = report.target == t.grunt ? report.target : 0;
                }
                if (t.series == 4)
                {
                    checkEmpty(p);
                    t.stage  = Stage::Gate;
                    t.frames = 0;
                    t.gate   = 0;
                }
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (the blow never landed)");
                t.stage = Stage::Done;
            }
            else
            {
                // (Asked again each frame until it takes: a press while the last blow cools down does nothing.)
                Cbuf_AddText(kickSeries(t.series) ? "vr_flat_kick_now\n" : "vr_flat_shove_now\n");
            }
            break;
        }
        case Stage::Watch:
        {
            const edict_t* g = t.grunt > 0 && t.grunt < qcvm->num_edicts ? EDICT_NUM(t.grunt) : nullptr;
            if (g && !g->free)
            {
                if (t.frames <= speedFrames)
                {
                    t.speed = za::max(t.speed, glm::length(glm::vec2{g->v.velocity[0], g->v.velocity[1]}));
                }
                if (const eval_t* kd = GetEdictFieldValueByName(const_cast<edict_t*>(g), "vr_knockdown");
                    kd && kd->_float == 1.f) // (1 down; 2 getting up)
                {
                    t.down = true;
                }
            }
            if (t.frames >= watchFrames)
            {
                const int i = kickSeries(t.series) ? 0 : 1;
                if (t.series <= 1)
                {
                    t.speedSum[i] += t.speed;
                }
                // (The roll's own verdict: a grunt thrown into the hall's wall or a body falls whatever the roll said.)
                const bool rolled = report.downs != t.downsWas;
                if (t.series == 0 && t.trial == 0)
                {
                    t.drawn = st(); // (the first kick as drawn, in his own view: the measures legPosed kept)
                }
                if (t.series > 1 && rolled)
                {
                    t.downs[i]++;
                }
                if ((t.series == 2 || t.series == 3) && report.chance >= 0.f)
                {
                    t.chanceSum[i] += report.chance;
                    t.rolls[i]++;
                }
                Con_Printf("flat_kick_test: %s %d: speed %.1f, chance %s, roll %s, %s\n",
                           t.series == 5          ? "quad kick"
                           : kickSeries(t.series) ? "kick"
                                                  : "shove",
                           t.trial,
                           t.speed,
                           report.chance >= 0.f ? va("%.3f", report.chance) : "none (no roll)",
                           rolled ? "down" : "stagger",
                           t.down ? "knocked down" : "standing");
                if (t.series == 5)
                {
                    t.quadSpeed = t.speed;
                }
                if (++t.trial >= trialsOf(t.series))
                {
                    t.trial = 0;
                    t.series++;
                    if (t.series == 1 && t.shots)
                    {
                        Cbuf_AddText("vr_flat_orbit\n");
                    }
                    if (t.series == 2 || t.series == 3)
                    {
                        Cbuf_AddText(
                            va("vr_knockdown 1; vr_knockdown_chance %g; vr_knockdown_surprise 0; tune vr_knockdown_damage 0\n",
                               rollChance));
                        srvrandom::seedNow(rollSeed); // (the same draws for both series)
                    }
                    if (t.series == 4)
                    {
                        Cbuf_AddText("vr_knockdown 0\n");
                    }
                    if (t.series > 5)
                    {
                        setQuad(false);
                        t.stage = Stage::Done;
                        break;
                    }
                }
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        }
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
    KickTest& t = kt;
    if (!t.on)
    {
        return;
    }
    if (++t.total > testGiveUp * 12)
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

void kickTest_f()
{
    kt              = KickTest{};
    kt.on           = true;
    kt.shots        = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    kt.knockdownWas = vr_knockdown.value;
    kt.chanceWas    = vr_knockdown_chance.value;
    kt.surpriseWas  = vr_knockdown_surprise.value;
    kt.damageWas    = vr_knockdown_damage.value;
    Con_Printf("flat_kick_test: started\n");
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
            if (sv.active && cls.signon == SIGNONS && progs::localPlayer())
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

// ---- vr_flat_kick_hit_test (kickhit) --------------------------------------------------------------------------------
// The blows' contact (his words 2026-12-01; archive/ROUND26.md "kickhit"), flat-screen, vrtesthall, god, notarget:
// 1) a grunt 44 ahead kicked rested, then out of stamina (vr_stamina_set 0, held): its travel over 2 s no farther
//    than rested (within hitTravelTol; the exhausted slide matched to the stagger's, VR_Knockdown_Try);
// 2) a crate and a barrel (vr_physics_spawn 36 ahead, vr_crate_health 9999: not broken) each kicked and shoved: each faster
//    than vr_flat_blow_prop_least after it; the kick on the crate stops the drawn foot at its mesh (within a few units)
//    and is a melee hit on it (its sound, its damage);
// 3) a kick and a shove at nothing: vr_flat_blow_miss_stamina of their stamina;
// 4) low stamina: the speed at none vr_flat_blow_tired_slow, between at half the threshold, 1 rested; the slowed kick's
//    blow lands as the slowed leg reaches out (its frames from the press);
// 5) a wall 30 units ahead (him moved there): the foot stops at it, a melee hit there (its sound, a dent);
// 6) the launch (kickpush3, his words 2026-12-01: "if I kick a dog it can fly for over 7-8 meters"): back where he
//    began, a dog and a grunt each kicked and shoved at the game's knockdown chance (seeded): each one's farthest over
//    3 s under hitLaunchMost metres (vr_flat_shove_push 0.6, the kick's times vr_flat_kick_push);
// 7) the running launch (kickmomentum, his words 2026-12-01: "add a cvar/tunable for the momentum transfer to ragdolls
//    when I kick/shove them, and make it 0.35x of what it is now by default"): the four again, each knocked down
//    (hitDown: every blow a ragdoll launch, no roll), standing at the default vr_flat_blow_momentum and at 1 (the same
//    launch speed, within hitStandTol, nothing carried), then running at hitRunSpeed at 1 (as before kickmomentum) and at
//    its default (the run's carry that share of the one at 1, a slower launch; each one's farthest under the one at 1
//    where the run at 1 threw it farther than standing: a kicked grunt's fall goes about as far at any launch).
// `shots`: a screenshot at the crate's and the wall's kicks (his review). Each wait a condition; FAIL "timed out" at
// hitGiveUp frames. Ends "flat_kick_hit_test: N passed, M failed".

constexpr int   hitGiveUp       = 600;
constexpr int   hitTravelFrames = 144;   // the grunt's travel read 2 s after the kick
constexpr int   hitPropFrames   = 36;    // a prop's speed watched over half a second
constexpr float hitTravelTol    = 0.6f;  // the exhausted kick's measured travel within this share of the rested one's
constexpr float hitCarryTol     = 0.1f;  // ... its stagger's planned carry within this share
constexpr float hitWallAhead    = 30.f;  // units from his origin to the wall
constexpr float hitSteady       = 0.01f; // the grunts' knockdown chance: a steady stagger (its whole carry, no fall)
constexpr int   hitLaunchFrames = 216;   // the launch series' farthest read over 3 s
constexpr float hitLaunchMost = 9.f; // metres: the farthest at most (a standing dog kicked: 18 m at Shove Strength 1, 8 at 0.6)
const char* const hitLaunchNames[4] = {"dog kicked", "dog shoved", "grunt kicked", "grunt shoved"};
// The launch series 10-29, by hitLaunchNames each: standing at the game's chance; then knocked down: standing, standing
// at momentum 1, running at 1, running at the default (HitLaunch).
constexpr int   hitLaunchLast  = 29;
constexpr float hitRunSpeed    = 320.f;  // units/s: the running blows' run at the enemy (his run's)
constexpr float hitStandTol    = 0.005f; // standing, the launch speed at momentum 1 within this share of the default's
constexpr float hitDown        = 100.f;  // vr_knockdown_chance for the momentum series: every blow knocks down
constexpr float hitTravelNoise = 0.15f;  // a ragdoll's farthest varies about 10% between like blows (seen)
const char* const hitLaunchKinds[5] = {"", " (down)", " (down, momentum 1)", " running (down, momentum 1)", " running (down)"};
const char* const hitProps[2] = {"vr_crate", "vr_barrel"};

enum class HitStage
{
    Wait,
    Spawn,  // the grunt or the prop asked for (by `series`)
    Settle, // there and still
    Blow,   // the blow asked until the game counts it
    Watch,  // what it did
    Done
};

struct HitTest
{
    bool     on{false};
    bool     shots{false};
    HitStage stage{HitStage::Wait};
    int series{0}; // 0 grunt rested, 1 grunt out of stamina, 2-5 props (crate kick, crate shove, barrel kick, barrel
                   // shove), 6 miss kick, 7 miss shove, 8 low stamina, 9 the wall, 10-25 the launch (hitLaunchLast)
    int            frames{0};
    int            total{0};
    int            ent{0};
    bool           spawned{false};
    glm::vec3      from{0.f}, last{0.f};
    double         lastAt{0.0};
    int            still{0};
    float          speedMax{0.f};
    int            countWas{0};
    long long      decalsWas{0}; // (decals::laidCount: the ring drops its oldest and faded marks, so its size can fall)
    int            missedWas{0};
    float          healthWas{0.f};
    int            blowFrames{0};
    float          travel[2]{0.f, 0.f};
    float          carry[2]{0.f, 0.f};
    float          propSpeed[4]{0.f, 0.f, 0.f, 0.f};
    float          launch[20]{}; // the launch series' farthest, units (by series - 10)
    float          launchSpeed[20]{}, launchCarried[20]{}, launchRun[20]{}; // ... the game's (GameReport's), u/s
    float          run{0.f}; // the blow's run at the enemy, units/s (testRunSpeed)
    float          momentumWas{0.35f};
    glm::vec3      home{0.f}; // where he began (the launch series start there, the wall's move undone)
    float          crateHealthWas{0.f}, surpriseWas{1.f}, chanceWas{0.6f};
    float          travelMax{0.f}; // the grunt's farthest from where it stood (before it walks back)
    testkit::Tally tally;
};

HitTest ht; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool hitLaunch(int series)
{
    return series >= 10 && series <= hitLaunchLast;
}

[[nodiscard]] bool hitKicks(int series)
{
    return hitLaunch(series) ? (series - 10) % 2 == 0 : series != 3 && series != 5 && series != 7;
}

void hitCheck(bool ok, const char* what)
{
    if (ht.tally.check(ok, "flat_kick_hit_test", what))
    {
        Con_Printf("flat_kick_hit_test: PASS %s\n", what);
    }
}

[[nodiscard]] glm::vec2 level2(const glm::vec3& v)
{
    return {v.x, v.y};
}

// The loose prop (a Box3D body's mass) nearest 36 units ahead of him, within 24 (vr_physics_spawn's; on the server's VM).
[[nodiscard]] int propAhead(const edict_t* p)
{
    const glm::vec3 at    = geom::vec(p->v.origin) + levelFwdOf(viewYaw()) * 36.f;
    int             best  = 0;
    float           bestD = 24.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e == p || (static_cast<int>(e->v.flags) & FL_MONSTER) || box3d::propMass(e) <= 0.f)
        {
            continue;
        }
        const float d = glm::length(level2(geom::vec(e->v.origin) - at));
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return best;
}

// Him `ahead` units short of the wall along his look (his origin moved; the client follows).
void hitToWall(edict_t* p)
{
    const glm::vec3 org = geom::vec(p->v.origin);
    const glm::vec3 fwd = levelFwdOf(viewYaw());
    vec3_t          a, b;
    geom::store(org, a);
    geom::store(org + fwd * 2000.f, b);
    const trace_t tr = SV_Move(a, p->v.mins, p->v.maxs, b, MOVE_NOMONSTERS, p);
    const float free = tr.fraction * 2000.f + p->v.maxs[0]; // (the box's front at the wall: his origin its half-width short)
    geom::store(org + fwd * za::max(0.f, free - hitWallAhead), p->v.origin);
    SV_LinkEdict(p, false);
    Con_Printf("flat_kick_hit_test: the wall %.0f units ahead, moved %.0f to %.0f from it\n",
               free,
               free - hitWallAhead,
               hitWallAhead);
}

void hitEnd()
{
    HitTest& t = ht;
    Con_Printf(
        "flat_kick_hit_test: grunt travel rested %.1f, out of stamina %.1f; props kicked/shoved: crate %.1f/%.1f, barrel "
        "%.1f/%.1f u/s (least %.0f)\n",
        t.travel[0],
        t.travel[1],
        t.propSpeed[0],
        t.propSpeed[1],
        t.propSpeed[2],
        t.propSpeed[3],
        vr_flat_blow_prop_least.value);
    const float m2u = units::metresToUnits();
    Con_Printf(
        "flat_kick_hit_test: launch (farthest, m): dog kicked %.2f, shoved %.2f; grunt kicked %.2f, shoved %.2f "
        "(vr_flat_shove_push %g, vr_flat_kick_push %g)\n",
        t.launch[0] / m2u,
        t.launch[1] / m2u,
        t.launch[2] / m2u,
        t.launch[3] / m2u,
        vr_flat_shove_push.value,
        vr_flat_kick_push.value);
    for (int i = 0; i < 4; i++)
    {
        Con_Printf(
            "flat_kick_hit_test: %s knocked down (farthest, m): standing %.2f (momentum 1: %.2f); running at %.0f u/s "
            "%.2f at momentum 1, %.2f at %g (launch %.0f -> %.0f u/s)\n",
            hitLaunchNames[i],
            t.launch[4 + i] / m2u,
            t.launch[8 + i] / m2u,
            hitRunSpeed,
            t.launch[12 + i] / m2u,
            t.launch[16 + i] / m2u,
            t.momentumWas,
            t.launchSpeed[12 + i],
            t.launchSpeed[16 + i]);
    }
    t.run = 0.f;
    Cbuf_AddText(
        va("vr_crate_health %g; vr_knockdown_surprise %g; vr_knockdown_chance %g; vr_debug_stamina_hold 0; vr_stamina_set 1; "
           "tune vr_flat_blow_momentum %g\n",
           t.crateHealthWas,
           t.surpriseWas,
           t.chanceWas,
           t.momentumWas));
    t.tally.verdict("flat_kick_hit_test");
    t.on = false;
}

// What the blow did, checked once watched (or at once).
void hitChecks(HitTest& t)
{
    const GameReport& r      = report;
    const Kick&       k      = st();
    const float       radius = za::clamp(vr_flat_kick_foot_radius.value, 0.f, 16.f);
    switch (t.series)
    {
        case 0:
        case 1:
        {
            t.travel[t.series] = t.travelMax;
            t.carry[t.series]  = r.staggerCarry;
            Con_Printf("flat_kick_hit_test: grunt %s: travel %.1f, its stagger's carry %.1f (staggers out of stamina %d)\n",
                       t.series ? "out of stamina" : "rested",
                       t.travel[t.series],
                       t.carry[t.series],
                       r.tiredStaggers);
            if (t.series == 1)
            {
                hitCheck(r.tiredStaggers >= 1, "out of stamina the kick still staggers the grunt as an active ragdoll");
                // (The same stagger's carry for both, within hitCarryTol; the travel measured besides, within hitTravelTol:
                // a stagger's grunt topples somewhere along its carry, 67-104 units seen rested.)
                // (kickpush3: no farther than rested, not alike: the carry goes by the push's square and the rested one's
                // is held at its limit; since vr_flat_shove_push 0.6 the exhausted one's (its push times
                // vr_bash_exhaust_push) is under it: 69 against 197.5, 193 at 1.)
                hitCheck(t.carry[0] > 1.f && t.carry[1] > 1.f && t.carry[1] <= (1.f + hitCarryTol) * t.carry[0],
                         "the stagger carries the grunt kicked out of stamina no farther than one kicked rested");
                hitCheck(t.travel[0] > 1.f && t.travel[1] > 1.f && t.travel[1] <= (1.f + hitTravelTol) * t.travel[0],
                         "the grunt kicked out of stamina goes no farther than one kicked rested");
            }
            return;
        }
        case 2:
        case 3:
        case 4:
        case 5:
        {
            const int i         = t.series - 2;
            t.propSpeed[i]      = t.speedMax;
            const edict_t* e    = t.ent > 0 && t.ent < qcvm->num_edicts ? EDICT_NUM(t.ent) : nullptr;
            const float    mass = e && !e->free ? box3d::propMass(const_cast<edict_t*>(e)) : 0.f;
            Con_Printf("flat_kick_hit_test: %s %s: %.1f u/s (%.1f kg), props pushed %d (first %d)\n",
                       hitProps[i / 2],
                       hitKicks(t.series) ? "kicked" : "shoved",
                       t.speedMax,
                       mass,
                       r.props,
                       r.propNum);
            hitCheck(r.props >= 1 && r.propNum == t.ent && t.speedMax > vr_flat_blow_prop_least.value,
                     va("the %s %s moves faster than vr_flat_blow_prop_least",
                        hitProps[i / 2],
                        hitKicks(t.series) ? "kicked" : "shoved"));
            if (t.series == 2)
            {
                const float health = e && !e->free ? e->v.health : 0.f;
                Con_Printf(
                    "flat_kick_hit_test: the crate's kick: struck %d (ent %d), hits played %d, damage %.1f, health %.0f -> %.0f; "
                    "the foot stopped %d at %d, %.1f units off its surface\n",
                    r.struck,
                    r.struckEnt,
                    r.struckSound,
                    r.struckDamage,
                    t.healthWas,
                    health,
                    k.stopped ? 1 : 0,
                    k.stopEnt,
                    k.stopGap);
                hitCheck(k.stopped && k.stopEnt == t.ent && k.stopGap > -1.f && k.stopGap < radius + 3.f,
                         "the kicking foot stops at the crate's mesh");
                hitCheck(r.struck == 2 && r.struckEnt == t.ent && r.struckSound > 0 && r.struckDamage > 0.f &&
                             health < t.healthWas,
                         "the kick on the crate is a melee hit (its sound, its damage)");
            }
            return;
        }
        case 6:
        case 7:
        {
            const float cost = vr_shove_stamina_cost_2h.value *
                               (t.series == 6 ? za::max(0.f, vr_flat_kick_stamina.value) : 1.f);
            const float want = cost * za::max(0.f, vr_flat_blow_miss_stamina.value);
            Con_Printf("flat_kick_hit_test: %s at nothing: missed %d, stamina asked %.2f (want %.2f)\n",
                       t.series == 6 ? "kick" : "shove",
                       r.missed - t.missedWas,
                       r.missPaid,
                       want);
            hitCheck(r.missed == t.missedWas + 1 && want > 0.f && za::abs(r.missPaid - want) < 0.01f,
                     t.series == 6 ? "a missed kick costs vr_flat_blow_miss_stamina of its stamina"
                                   : "a missed shove costs vr_flat_blow_miss_stamina of its stamina");
            return;
        }
        case 8:
        {
            const float want = times(k.speed).impact() * 72.f;
            Con_Printf("flat_kick_hit_test: out of stamina: speed %.2f, the blow %d frames from the press (want %.0f)\n",
                       k.speed,
                       t.blowFrames,
                       want);
            hitCheck(za::abs(k.speed - za::clamp(vr_flat_blow_tired_slow.value, 0.1f, 1.f)) < 0.02f &&
                         za::abs(t.blowFrames - want) <= 4.f,
                     "out of stamina the kick plays at vr_flat_blow_tired_slow, its blow landing as the slowed leg reaches out");
            return;
        }
        case 9:
        {
            const long long decals = decals::laidCount();
            Con_Printf(
                "flat_kick_hit_test: the wall: struck %d (ent %d) at %.1f, hits played %d, decals laid %lld -> %lld; the foot "
                "stopped %d at %d, %.1f units off it\n",
                r.struck,
                r.struckEnt,
                r.struckDist,
                r.struckSound,
                t.decalsWas,
                decals,
                k.stopped ? 1 : 0,
                k.stopEnt,
                k.stopGap);
            hitCheck(k.stopped && k.stopEnt == 0 && k.stopGap > -1.f && k.stopGap < radius + 3.f,
                     "the kicking foot stops at the wall");
            hitCheck(r.struck == 1 && r.struckSound > 0 && decals > t.decalsWas,
                     "the kick on the wall is a melee hit (its sound, a dent)");
            return;
        }
        default:
        {
            if (!hitLaunch(t.series))
            {
                return;
            }
            const int   j      = t.series - 10;
            const int   i      = j % 4;
            const int   kind   = j / 4; // hitLaunchKinds
            const float m2u    = units::metresToUnits();
            t.launch[j]        = t.travelMax;
            t.launchSpeed[j]   = r.launch;
            t.launchCarried[j] = r.carried;
            t.launchRun[j]     = r.run;
            Con_Printf(
                "flat_kick_hit_test: launch: %s%s: farthest %.1f units (%.2f m), launch %.0f u/s (carried %.0f), its roll's "
                "chance %.2f, downs so far %d (run %.0f u/s, vr_flat_blow_momentum %g)\n",
                hitLaunchNames[i],
                hitLaunchKinds[kind],
                t.travelMax,
                t.travelMax / m2u,
                r.launch,
                r.carried,
                r.chance,
                r.downs,
                t.run,
                vr_flat_blow_momentum.value);
            if (kind == 0)
            {
                hitCheck(t.travelMax > 1.f && t.travelMax < hitLaunchMost * m2u,
                         va("the %s goes somewhere but under %.0f m", hitLaunchNames[i], hitLaunchMost));
            }
            else if (kind == 2)
            {
                // (Standing, nothing carried: the same launch at either momentum.)
                const float was = t.launchSpeed[4 + i];
                hitCheck(was > 1.f && t.launchCarried[4 + i] == 0.f && r.carried == 0.f &&
                             za::abs(r.launch - was) <= hitStandTol * was,
                         va("standing, the %s's launch is the same at vr_flat_blow_momentum 1 as at its default",
                            hitLaunchNames[i]));
            }
            else if (kind == 4)
            {
                // (The run carried: vr_flat_blow_momentum of the one at 1. Its launch's share goes by the enemy's mass
                // too, which an armed grunt's weapon changes: carried 159-176 u/s seen at 0.35.)
                const float full = t.launchRun[12 + i];
                const float want = full * za::max(0.f, t.momentumWas);
                hitCheck(full > 1.f && za::abs(r.run - want) <= 0.01f * full + 0.5f && r.launch < t.launchSpeed[12 + i],
                         va("running, the %s's launch carries vr_flat_blow_momentum of the run's carry at 1 (a slower launch)",
                            hitLaunchNames[i]));
                // (The travel: less far where the run at 1 threw it farther than standing. Where it did not (a kicked
                // grunt's fall: 1.8-3.1 m at any launch, seen) only printed.)
                const float atOne = t.launch[12 + i];
                if (atOne > (1.f + hitTravelNoise) * t.launch[4 + i])
                {
                    hitCheck(t.travelMax > 1.f && t.travelMax < atOne,
                             va("running, the %s goes less far at the default vr_flat_blow_momentum than at 1",
                                hitLaunchNames[i]));
                }
                else
                {
                    Con_Printf(
                        "flat_kick_hit_test: running, the %s went no farther than standing at momentum 1: its "
                        "travel not compared\n",
                        hitLaunchNames[i]);
                }
            }
            return;
        }
    }
}

[[nodiscard]] bool hitStep(HitTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::localPlayer();
    t.frames++;
    const bool prop  = t.series >= 2 && t.series <= 5;
    const bool grunt = t.series <= 1 || hitLaunch(t.series); // (a monster: the launch series' dog too)
    const auto next  = [&t]
    {
        t.series++;
        t.stage  = t.series > hitLaunchLast ? HitStage::Done : HitStage::Spawn;
        t.frames = 0;
    };
    switch (t.stage)
    {
        case HitStage::Wait:
            if (p)
            {
                Cbuf_AddText(va("vr_knockdown 1; vr_knockdown_surprise 0; vr_knockdown_chance %g; vr_crate_health 9999\n",
                                hitSteady));
                t.home   = geom::vec(p->v.origin);
                t.stage  = HitStage::Spawn;
                t.frames = 0;
            }
            break;
        case HitStage::Spawn:
            if (t.frames == 1)
            {
                t.spawned = false;
                if (t.ent > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.ent));
                    t.ent = 0;
                }
                // (Stamina: rested and held for all but the exhausted grunt and the low-stamina kick.)
                Cbuf_AddText(t.series == 1 || t.series == 8
                                 ? "vr_stamina_set 0; vr_debug_stamina_hold 1\n"
                                 : "vr_debug_stamina_hold 0; vr_stamina_set 1; vr_debug_stamina_hold 1\n");
                if (t.series == 10 && p)
                {
                    // (The launch: back where he began, the wall's move undone; the game's knockdown chance again.)
                    geom::store(t.home, p->v.origin);
                    SV_LinkEdict(p, false);
                    Cbuf_AddText(va("vr_knockdown_chance %g\n", t.chanceWas));
                }
                if (hitLaunch(t.series))
                {
                    // (kickmomentum: past the first four each knocked down, at hitLaunchKinds' momentum and run.)
                    const int kind = (t.series - 10) / 4;
                    t.run          = kind >= 3 ? hitRunSpeed : 0.f;
                    Cbuf_AddText(va("tune vr_flat_blow_momentum %g; vr_knockdown_chance %g\n",
                                    kind == 2 || kind == 3 ? 1.f : t.momentumWas,
                                    kind == 0 ? t.chanceWas : hitDown));
                }
                return false;
            }
            if (grunt)
            {
                if (!t.spawned && t.frames % 30 == 15 && findGrunt(p) != 0)
                {
                    Cbuf_AddText("vr_test_kill 1\n");
                }
                else if (!t.spawned && t.frames > 2 && findGrunt(p) == 0)
                {
                    t.spawned = true;
                    // (7: the firing range's dog; the launch series' first two of each four.)
                    Cbuf_AddText(va("vr_test_spawn %d; vr_test_spawn_dist 44; impulse 241\n",
                                    hitLaunch(t.series) && (t.series - 10) % 4 < 2 ? 7 : 0));
                }
                else if (t.spawned && (t.ent = findGrunt(p)) > 0)
                {
                    t.stage  = HitStage::Settle;
                    t.frames = 0;
                }
            }
            else if (prop)
            {
                if (!t.spawned && t.frames > 2)
                {
                    t.spawned = true;
                    Cbuf_AddText(va("vr_physics_spawn %s 36\n", hitProps[(t.series - 2) / 2]));
                }
                else if (t.spawned && (t.ent = propAhead(p)) > 0)
                {
                    t.stage  = HitStage::Settle;
                    t.frames = 0;
                    t.still  = 0;
                    t.last   = geom::vec(EDICT_NUM(t.ent)->v.origin);
                }
            }
            else if (t.frames > 2)
            {
                if (t.series == 9)
                {
                    hitToWall(p);
                }
                t.stage  = HitStage::Settle;
                t.frames = 0;
            }
            if (t.frames > hitGiveUp)
            {
                hitCheck(false, va("timed out (series %d: nothing to hit)", t.series));
                t.stage = HitStage::Done;
            }
            break;
        case HitStage::Settle:
        {
            if (t.series == 8 && t.frames <= 30)
            {
                // (The speed's own steps, 10 frames each for his hud's stats: none, half the threshold, rested; then
                // none again for the kick.)
                const float at   = za::clamp(vr_flat_blow_tired_at.value, 0.f, 1.f);
                const float slow = za::clamp(vr_flat_blow_tired_slow.value, 0.1f, 1.f);
                const float fast = za::clamp(vr_flat_blow_tired_fast.value, 0.1f, 1.f);
                const float now  = flatplay::tiredSpeed();
                if (t.frames == 10)
                {
                    Con_Printf("flat_kick_hit_test: speed with no stamina %.2f\n", now);
                    hitCheck(za::abs(now - slow) < 0.02f, "with no stamina the blows' speed is vr_flat_blow_tired_slow");
                    Cbuf_AddText(va("vr_stamina_set %g\n", at * 0.5f));
                }
                else if (t.frames == 20)
                {
                    const float want = slow + (fast - slow) * 0.5f;
                    Con_Printf("flat_kick_hit_test: speed at half the threshold %.2f (want %.2f)\n", now, want);
                    hitCheck(za::abs(now - want) < 0.03f,
                             "at half vr_flat_blow_tired_at the speed is halfway from the tired to the exhausted");
                    Cbuf_AddText("vr_stamina_set 1\n");
                }
                else if (t.frames == 30)
                {
                    hitCheck(now == 1.f, "rested the blows play at full speed");
                    Cbuf_AddText("vr_stamina_set 0\n");
                }
                break;
            }
            if (prop && t.ent > 0)
            {
                const glm::vec3 now = geom::vec(EDICT_NUM(t.ent)->v.origin);
                t.still             = glm::length(now - t.last) < 0.05f ? t.still + 1 : 0;
                t.last              = now;
            }
            // (10 frames: the stamina set reaches his hud's stats; a prop still for 12.)
            if (t.frames >= 10 && !busy() && !flatplay::shoving(0) && !flatplay::shoving(1) &&
                (!prop || t.still >= 12 || t.frames > 300))
            {
                if (t.ent > 0)
                {
                    const edict_t* e = EDICT_NUM(t.ent);
                    t.from = t.last = geom::vec(e->v.origin);
                    t.healthWas     = e->v.health;
                    t.lastAt        = qcvm->time;
                }
                if (grunt)
                {
                    srvrandom::seedNow(rollSeed);
                }
                t.countWas     = hitKicks(t.series) ? report.kicks : report.shoves;
                report.launch  = 0.f; // (the blow's own, not a stale one: kickmomentum)
                report.carried = 0.f;
                report.run     = 0.f;
                t.missedWas    = report.missed;
                t.decalsWas    = decals::laidCount();
                t.blowFrames   = 0;
                t.stage        = HitStage::Blow;
                t.frames       = 0;
            }
            break;
        }
        case HitStage::Blow:
        {
            t.blowFrames++;
            const int now = hitKicks(t.series) ? report.kicks : report.shoves;
            if (now != t.countWas)
            {
                t.stage     = HitStage::Watch;
                t.frames    = 0;
                t.speedMax  = 0.f;
                t.travelMax = 0.f;
                if (t.shots && (t.series == 2 || t.series == 9))
                {
                    Cbuf_AddText("screenshot\n");
                }
                if (t.series >= 6 && !hitLaunch(t.series))
                {
                    t.frames = 1000; // (nothing to watch but the dent, a few frames on)
                }
            }
            else if (t.frames > hitGiveUp)
            {
                hitCheck(false, va("timed out (series %d: the blow never landed)", t.series));
                t.stage = HitStage::Done;
            }
            else if (t.blowFrames == 1 || !(hitKicks(t.series) ? busy() : flatplay::shoving(0) || flatplay::shoving(1)))
            {
                // (Asked once, again only if it did not take: the low-stamina kick's frames are counted from its press.)
                Cbuf_AddText(hitKicks(t.series) ? "vr_flat_kick_now\n" : "vr_flat_shove_now\n");
                if (t.blowFrames > 1)
                {
                    t.blowFrames = 1;
                }
            }
            break;
        }
        case HitStage::Watch:
        {
            if (grunt && t.ent > 0 && !EDICT_NUM(t.ent)->free)
            {
                const edict_t* e = EDICT_NUM(t.ent);
                const float    d = glm::length(level2(geom::vec(e->v.origin) - t.from));
                t.travelMax      = za::max(t.travelMax, d);
                if (hitLaunch(t.series) && t.frames % 18 == 0)
                {
                    // (Its path a quarter second at a time: the throw against its own run or leap after it.)
                    // (mpgame2: by its kind's name, series - 10 mod 4: past the first four it read past the table, a crash.)
                    Con_Printf("flat_kick_hit_test: launch: %s%s at %.2f s: %.0f units, %.0f u/s level, %s\n",
                               hitLaunchNames[(t.series - 10) % 4],
                               hitLaunchKinds[(t.series - 10) / 4],
                               t.frames / 72.f,
                               d,
                               glm::length(level2(geom::vec(e->v.velocity))),
                               static_cast<int>(e->v.flags) & FL_ONGROUND ? "on the ground" : "in the air");
                }
            }
            if (prop && t.ent > 0 && !EDICT_NUM(t.ent)->free)
            {
                const glm::vec3 now = geom::vec(EDICT_NUM(t.ent)->v.origin);
                const double    dt  = qcvm->time - t.lastAt;
                if (dt > 1e-4)
                {
                    t.speedMax = za::max(t.speedMax, glm::length(level2(now - t.last)) / static_cast<float>(dt));
                }
                t.last   = now;
                t.lastAt = qcvm->time;
            }
            const int frames = hitLaunch(t.series) ? hitLaunchFrames
                               : grunt             ? hitTravelFrames
                               : prop              ? hitPropFrames
                               : t.series == 9     ? 1006
                                                   : 1000;
            if (t.frames >= frames)
            {
                hitChecks(t);
                next();
            }
            break;
        }
        case HitStage::Done:
            break;
    }
    return t.stage == HitStage::Done;
}

void hitTestFrame()
{
    HitTest& t = ht;
    if (!t.on)
    {
        return;
    }
    if (++t.total > hitGiveUp * 40) // (30 series; the launch's 20 about 300 frames each)
    {
        hitCheck(false, "timed out (the whole test)");
        hitEnd();
        return;
    }
    if (sv.active && cls.signon == SIGNONS && hitStep(t))
    {
        hitEnd();
    }
}

void hitTest_f()
{
    ht                = HitTest{};
    ht.on             = true;
    ht.shots          = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    ht.crateHealthWas = vr_crate_health.value;
    ht.surpriseWas    = vr_knockdown_surprise.value;
    ht.chanceWas      = vr_knockdown_chance.value;
    ht.momentumWas    = vr_flat_blow_momentum.value;
    Con_Printf("flat_kick_hit_test: started\n");
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_flat_kick_now", kickNow_f);           // the kick key's kick, the console's way (tests)
    Cmd_AddCommand("vr_flat_kick_report", flatkickReport_f); // Debug > Reports
    Cmd_AddCommand("vr_flat_kick_test", kickTest_f);         // Debug > Tests
    Cmd_AddCommand("vr_flat_kick_aim_test", aimTest_f);      // Debug > Tests (kick2h)
    Cmd_AddCommand("vr_flat_kick_hit_test", hitTest_f);      // Debug > Tests (kickhit)
    jumpTestInit();                                          // vr_flat_kick_jump_test (Debug > Tests; jumpkick)
    disarmTestInit();                                        // vr_flat_kick_disarm_test (Debug > Tests; kickmelee)
    tiltTestInit();                                          // vr_flat_kick_tilt_test (Debug > Tests; kickaim)
    stompTestInit();                                         // vr_flat_kick_stomp_test (Debug > Tests; kickstomp)
    stompGunTestInit();                                      // vr_flat_kick_stomp_gun_test (Debug > Tests; stomphold)
    spotTestInit();                                          // vr_flat_kick_spot_test (Debug > Tests; kickspot)
    restaggerTestInit();                                     // vr_flat_restagger_test (Debug > Tests; stagger2)
    vrInit();                                                // vr_kick, vr_kick_test (vr_vrkick.cpp; vrkick)
}

namespace
{

// Units a held jumping kick's foot meets a box past the foot's own radius: across (a gun held out of its box: an
// armed grunt's, its weapon kicked as a punch strikes it) and up or down.
constexpr float holdPad   = 16.f;
constexpr float holdPadUp = 4.f;

// The segment `a`..`b` meets the box `lo`..`hi` (the slabs' test).
[[nodiscard]] bool segmentMeetsBox(const glm::vec3& a, const glm::vec3& b, const glm::vec3& lo, const glm::vec3& hi)
{
    float           t0 = 0.f, t1 = 1.f;
    const glm::vec3 d = b - a;
    for (int i = 0; i < 3; i++)
    {
        if (za::abs(d[i]) < 1e-6f)
        {
            if (a[i] < lo[i] || a[i] > hi[i])
            {
                return false;
            }
            continue;
        }
        float u0 = (lo[i] - a[i]) / d[i];
        float u1 = (hi[i] - a[i]) / d[i];
        if (u0 > u1)
        {
            const float s = u0;
            u0            = u1;
            u1            = s;
        }
        t0 = za::max(t0, u0);
        t1 = za::min(t1, u1);
        if (t0 > t1)
        {
            return false;
        }
    }
    return true;
}

// kicks: what a held jumping kick's foot meets now (the local server's): a living monster or a damageable box on the
// foot's path (footPath: the drawn hip to the full extension), its edict number; 0 none (or no server here).
[[nodiscard]] int holdMeets(const Kick& k)
{
    if (!sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const edict_t*        p = progs::localPlayer();
    if (!p)
    {
        return 0;
    }
    glm::vec3 from, to;
    footPath(p, viewYaw(), p->v.origin[2] + k.aimRel, from, to);
    const float     foot = za::max(0.f, vr_flat_kick_foot_radius.value);
    const glm::vec3 pad{foot + holdPad, foot + holdPad, foot + holdPadUp};
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || e == p)
        {
            continue;
        }
        const int  solid   = static_cast<int>(e->v.solid);
        const bool monster = (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        if ((solid != SOLID_BBOX && solid != SOLID_SLIDEBOX) ||
            (monster ? e->v.health <= 0.f : static_cast<int>(e->v.takedamage) == DAMAGE_NO))
        {
            continue;
        }
        if (segmentMeetsBox(from, to, geom::vec(e->v.absmin) - pad, geom::vec(e->v.absmax) + pad))
        {
            return i;
        }
    }
    return 0;
}

// kicks: the ground under the player, falling, within vr_flat_kick_jump_retract_height units of his feet (the local
// server's hull traced down that far), or he is on it. jumpkick2 (his words 2026-12-04: "it goes back a little bit too
// soon before hitting the ground, so if you could give me a tweakable to configure the ground distance where the leg
// begins retracting"): was the drop of his fall within the retraction's time (vr_flat_kick_retract_time; 20.8 u at a
// standing jump's 186 u/s), now a set height.
[[nodiscard]] bool holdLanding()
{
    if (onGround())
    {
        return true;
    }
    if (!sv.active)
    {
        return false;
    }
    const progs::ServerVm vm;
    edict_t*              p = progs::localPlayer();
    if (!p || p->v.velocity[2] > 0.f)
    {
        return false; // (rising: the ground is not coming)
    }
    const float drop = za::clamp(vr_flat_kick_jump_retract_height.value, 0.f, 256.f);
    if (drop <= 0.f)
    {
        return false; // (0: held till he is on the ground)
    }
    vec3_t        end = {p->v.origin[0], p->v.origin[1], p->v.origin[2] - drop};
    const trace_t tr  = SV_Move(p->v.origin, p->v.mins, p->v.maxs, end, MOVE_NOMONSTERS, p);
    return !tr.allsolid && tr.fraction < 1.f && tr.plane.normal[2] > 0.7f;
}

// jumpkick2: units from the player's feet down to the ground (his hull traced 512 down), -1 none that near (or no
// server here); `fall` his fall's speed (+ down).
[[nodiscard]] float groundBelow(float& fall)
{
    fall = 0.f;
    if (!sv.active)
    {
        return -1.f;
    }
    const progs::ServerVm vm;
    edict_t*              p = progs::localPlayer();
    if (!p)
    {
        return -1.f;
    }
    constexpr float reach = 512.f;
    fall                  = -p->v.velocity[2];
    vec3_t        end     = {p->v.origin[0], p->v.origin[1], p->v.origin[2] - reach};
    const trace_t tr      = SV_Move(p->v.origin, p->v.mins, p->v.maxs, end, MOVE_NOMONSTERS, p);
    return tr.allsolid || tr.fraction >= 1.f ? -1.f : tr.fraction * reach;
}

// The game told of the kick (its VR_FlatKick, a stomp's VR_FlatStomp: weapons.cpp's impulses), `t` into it.
void sendBlow(Kick& k, float t)
{
    k.sent           = true;
    k.foot.sentFrame = host_framecount; // (stomp2: the contact's frame, stompFoot())
    Cbuf_InsertText(k.stomp ? "impulse 114\n" : "impulse 19\n");
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatkick: the game told (impulse %d) at %.3f s\n", k.stomp ? 114 : 19, t);
    }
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
    else if ((met = holdMeets(k)) != 0)
    {
        end = 1;
    }
    else if (holdLanding())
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
        h.endHeight = groundBelow(h.endFall);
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

const JumpHold& jumpHold()
{
    return seatKick().hold;
}

void press(const char* from)
{
    Kick& k = st();
    const bool vr = vrActive(); // (vrkick: the headset's kick, vr_kick or vr_stick_up: the same kick, its body and blow)
    if (vr_flat_kick.value == 0.f || !(flatplay::active() || vr))
    {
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
    k.ready       = vr_gametime + za::max(za::clamp(vr_flat_kick_cooldown.value, 0.f, 5.f), w.total());
    k.side        = vr_flat_kick_leg.value != 0.f ? 1 : 0;
    k.kicks++;
    k.kneeRise           = 0.f;
    k.bendMin            = 1e9f;
    k.stretchMax         = 0.f;
    k.footSeen           = false;
    k.extended           = false;
    k.posedSeen          = false;
    k.posedLeg.ankleSeen = false;
    k.foot               = StompFoot{};
    k.jump               = !onGround();                // (jumpkick: pressed in the air; the whole kick a jumping one)
    k.stomp     = !k.jump && stompWanted(ownView().x); // (kickstomp: looking almost straight down; vrkick: the head)
    k.hold      = JumpHold{};
    k.hold.done = !k.jump; // (kicks: only a jumping kick's leg is held out)
    k.vr        = vr;
    aimAtPress(k);
    k.foot.ground = k.groundN;
    spotPrint(from); // (kickspot: vr_flat_kick_debug)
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

DebugLook debugLook()
{
    return {CL_SeatIndex(), cl.viewangles[YAW], cl.viewangles[PITCH]};
}
void frame(bool on)
{
    testFrame();
    aimTestFrame();
    hitTestFrame();
    TestView testView{CL_SeatIndex(), cls.signon == SIGNONS, cl.onground != 0, cl.viewangles[YAW], cl.viewangles[PITCH]};
    jumpTestFrame(testView);
    disarmTestFrame(testView);
    tiltTestFrame(testView);
    stompTestFrame(testView);
    stompGunTestFrame();
    spotTestFrame(testView);
    restaggerTestFrame(testView);
    vrTestFrame();
    Kick& k = st();
    if (!on)
    {
        k.running = false;
        return;
    }
    testShots();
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
        if (!k.sent && !sv.active)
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
    const float down = times(now.speed > 0.05f ? now.speed : 1.f, true).extendStart();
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
        if (p.e > 0.f && sv.active)
        {
            const progs::ServerVm    vm;
            const bodyaction::Actor* o = bodyaction::posingOther();
            const edict_t* by = o ? (o->player > 0 && o->player < sv.qcvm.num_edicts ? EDICT_NUM(o->player) : nullptr)
                                  : progs::localPlayer();
            const Contact  c  = contact(by, hip, extended, za::clamp(vr_flat_kick_foot_radius.value, 0.f, 16.f));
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
    const Kick& k = st();
    if (!k.running || !k.stomp)
    {
        return 0;
    }
    const Times w = times();
    const float t = static_cast<float>(vr_gametime - k.at);
    return t < w.chamber ? 1 : t < w.extendStart() ? 2 : t < w.impact() ? 3 : t < w.recoverStart() ? 4 : 5;
}

StompTimes stompTimes()
{
    const Kick& k = st();
    const Times w = times(k.speed, true);
    return {w.chamber, w.top, w.extend, w.hold, w.recover};
}

const StompFoot& stompFoot()
{
    return st().foot;
}

float shotTime(int i)
{
    const Times w             = times();
    const float at[shotCount] = {w.chamber * 0.5f,
                                 w.extendStart(),
                                 w.extendStart() + w.extend * 0.5f,
                                 w.impact(),
                                 w.retractStart() + w.retract * 0.5f,
                                 w.recoverStart() + w.recover * 0.5f};
    return at[za::clamp(i, 0, shotCount - 1)];
}

bool stompWanted(float pitch)
{
    return za::clamp(vr_flat_kick_stomp_pitch.value, 0.f, 90.f) < 90.f &&
           geom::yawDelta(pitch, 0.f) >= za::clamp(vr_flat_kick_stomp_pitch.value, 0.f, 90.f);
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
    const Kick& k = st();
    if (!k.running || !k.posedSeen)
    {
        return false;
    }
    out = k.posedLeg;
    return true;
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

Tilt aimTilt(float frontYaw, float camYaw, float camPitch)
{
    const float share = za::clamp(vr_flat_kick_tilt_share.value, 0.f, 1.f);
    const float down  = za::clamp(vr_flat_kick_tilt_down.value, 0.f, 60.f);
    const float up    = za::clamp(vr_flat_kick_tilt_up.value, 0.f, 60.f);
    const float side  = za::clamp(vr_flat_kick_tilt_yaw.value, 0.f, 60.f);
    // (mpgame: looking up, its own share: 1 follows the camera, the height capped by Aim: Highest, tiltedZ.)
    const float pitch   = geom::yawDelta(camPitch, 0.f);
    const float upShare = za::clamp(vr_flat_kick_tilt_up_share.value, 0.f, 1.f);
    Tilt        t;
    t.pitch = za::clamp((pitch < 0.f ? upShare : share) * pitch, -up, down);
    t.yaw   = za::clamp(share * geom::yawDelta(camYaw, frontYaw), -side, side);
    return t;
}

float aimMax()
{
    return za::clamp(vr_flat_kick_aim_max.value, aimLowest, 80.f);
}

float tiltedZ(float levelZ, float originZ, float bottom, float tiltPitch)
{
    if (tiltPitch == 0.f)
    {
        return levelZ;
    }
    // (The foot's line from the hip, pathReach long, to the level aim plus vr_flat_kick_aim_up, turned by the tilt.)
    const float hip    = originZ - pathHipUnder;
    const float up     = za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f);
    const float dz     = za::clamp(levelZ + up - hip, -0.6f * pathReach, 0.9f * pathReach);
    const float turned = pathReach * za::sin(za::asin(dz / pathReach) - glm::radians(tiltPitch));
    return za::clamp(hip + za::clamp(turned, -0.6f * pathReach, 0.9f * pathReach) - up, bottom + aimFloor, bottom + aimMax());
}

float ownAim(float originZ, float pitch)
{
    // (His standing box, -24..26 (client.cpp PutClientInServer), as the server links it: a unit grown each way.)
    const float bottom = originZ - 25.f;
    const float top    = originZ + 27.f;
    const float level  = za::clamp(bottom + (top - bottom) * za::clamp(vr_flat_kick_aim_own.value, 0.f, 1.f),
                                   bottom + aimLowest,
                                   bottom + aimMax());
    return tiltedZ(level, originZ, bottom, aimTilt(0.f, 0.f, pitch).pitch);
}

Aim torsoAim(const edict_s* player, float yaw, float pitch)
{
    Aim a;
    if (!player)
    {
        return a;
    }
    // kickaim: the camera's tilt (the flat kick's front is the view's yaw: no yaw tilt there).
    const Tilt tilt       = aimTilt(yaw, yaw, pitch);
    a.tiltPitch           = tilt.pitch;
    a.tiltYaw             = tilt.yaw;
    const float tiltRad   = glm::radians(tilt.pitch);
    const float torso     = za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
    const float bottom    = player->v.absmin[2];
    const auto  reachable = [bottom](float z) { return za::clamp(z, bottom + aimLowest, bottom + aimMax()); };
    // (Looking down: as low as the tilt brings the foot, a body on the floor in reach.)
    const float lowest = tilt.pitch > 0.f ? za::max(aimFloor, aimLowest - pathReach * za::sin(tiltRad)) : aimLowest;
    // (Nothing there: his own box's vr_flat_kick_aim_own share; kickaim2 raised the targets' share alone.)
    a.z = reachable(bottom + (player->v.absmax[2] - bottom) * za::clamp(vr_flat_kick_aim_own.value, 0.f, 1.f));
    const glm::vec3 org = geom::vec(player->v.origin);
    // (The cone's axis: the level look (kickdisarm2: narrowed to vr_flat_kick_aim_cone 25), turned by the tilt's yaw.)
    const glm::vec3 fwd = levelFwdOf(yaw + tilt.yaw);
    // (kickaim2: range 0 is the sweep's own reach plus the margin: nothing aimed at that the kick cannot meet.)
    const float range   = vr_flat_kick_aim_range.value > 0.f
                              ? za::clamp(vr_flat_kick_aim_range.value, 0.f, 400.f)
                              : sweepFar(player, yaw) + za::clamp(vr_flat_kick_aim_margin.value, 0.f, 64.f);
    const float cosCone = za::cos(glm::radians(za::clamp(vr_flat_kick_aim_cone.value, 0.f, 90.f)));
    float       best    = 1e9f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || e == player)
        {
            continue;
        }
        const int  solid   = static_cast<int>(e->v.solid);
        const bool monster = (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        if ((solid != SOLID_BBOX && solid != SOLID_SLIDEBOX) ||
            (monster ? e->v.health <= 0.f : static_cast<int>(e->v.takedamage) == DAMAGE_NO))
        {
            continue;
        }
        // (Within a leg's reach in height: its box over his feet and under his eyes.)
        if (e->v.absmax[2] < bottom + lowest || e->v.absmin[2] > bottom + aimMax())
        {
            continue;
        }
        glm::vec3 d        = 0.5f * (geom::vec(e->v.absmin) + geom::vec(e->v.absmax)) - org;
        d.z                = 0.f;
        const float centre = glm::length(d);
        const float radius = 0.5f * za::max(e->v.absmax[0] - e->v.absmin[0], e->v.absmax[1] - e->v.absmin[1]);
        const float dist   = za::max(0.f, centre - radius);
        if (dist > range || dist >= best || (centre > 1.f && glm::dot(d / centre, fwd) < cosCone))
        {
            continue;
        }
        best     = dist;
        a.found  = true;
        a.target = i;
        a.dist   = dist;
        a.z      = reachable(e->v.absmin[2] + (e->v.absmax[2] - e->v.absmin[2]) * torso);
    }
    // kickaim: the foot's line from the hip (pathReach long, to the height above plus vr_flat_kick_aim_up) turned by
    // the tilt's pitch; the height it then goes for. (No tilt: the height as it was.)
    // mpgame: looking up it follows the camera (Camera Up Share) up to Aim: Highest.
    a.z = tiltedZ(a.z, org.z, bottom, tilt.pitch);
    return a;
}

bool extension(float& yaw, float& pitch)
{
    const Kick& k = st();
    yaw           = k.footYaw;
    pitch         = k.footPitch;
    return k.extended;
}

GameReport& gameReport()
{
    return report;
}

bool gameKicking()
{
    return kicking;
}

void setGameKicking(bool on, bool jump)
{
    kicking  = on;
    gameJump = on && jump;
    if (on)
    {
        report.jump = gameJump;
    }
}

bool jumpKick(const edict_s* player)
{
    if (const Kick* k = kickOf(player); k && k->running)
    {
        return k->jump;
    }
    return player && !(static_cast<int>(player->v.flags) & FL_ONGROUND);
}

float gameStaminaMul()
{
    return !kicking ? 1.f
                    : za::max(0.f, vr_flat_kick_stamina.value) *
                          (gameJump ? za::max(0.f, vr_flat_kick_jump_stamina.value) : 1.f);
}

float gamePushMul()
{
    return !kicking
               ? 1.f
               : za::max(0.f, vr_flat_kick_push.value) * (gameJump ? za::max(0.f, vr_flat_kick_jump_push.value) : 1.f);
}

float gameDamageMul()
{
    return !kicking
               ? 1.f
               : za::max(0.f, vr_flat_kick_damage.value) * (gameJump ? za::max(0.f, vr_flat_kick_jump_damage.value) : 1.f);
}

bool gameFlatBlow()
{
    return flatBlow;
}

void setGameFlatBlow(bool on)
{
    flatBlow = on;
}

float testRunSpeed()
{
    return ht.on ? ht.run : 0.f;
}

FootBlow& gameFoot()
{
    return foot;
}

float gameStrikeSpeed()
{
    return za::max(0.f, vr_flat_kick_strike_speed.value) * (gameJump ? za::max(0.f, vr_flat_kick_jump_push.value) : 1.f);
}

Contact contact(const edict_s* player, const glm::vec3& from, const glm::vec3& to, float radius)
{
    Contact         c;
    const glm::vec3 d   = to - from;
    const float     len = glm::length(d);
    if (len < 1e-3f || !sv.active)
    {
        return c;
    }
    const glm::vec3 dir = d / len;
    const glm::vec3 end = to + dir * radius; // (the foot's front: its centre goes to `to`)
    // The world and the brush entities (a door, a breakable): the line's own trace (Quake's boxes of the rest left out:
    // a prop's is its pickup box, not its shape).
    vec3_t a, b;
    geom::store(from, a);
    geom::store(end, b);
    const trace_t tr   = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, const_cast<edict_t*>(player));
    float         best = 1e30f;
    if (!tr.allsolid && tr.fraction < 1.f)
    {
        best     = tr.fraction * (len + radius);
        c.hit    = true;
        c.ent    = tr.ent ? NUM_FOR_EDICT(tr.ent) : 0;
        c.point  = geom::vec(tr.endpos);
        c.normal = geom::vec(tr.plane.normal);
    }
    // A loose prop's mesh (box3d's hull), when nearer.
    box3d::PropHit ph;
    if (box3d::castProps(from, end, player ? NUM_FOR_EDICT(const_cast<edict_t*>(player)) : 0, ph) && ph.num > 0 &&
        ph.fraction * (len + radius) < best)
    {
        best     = ph.fraction * (len + radius);
        c.hit    = true;
        c.prop   = true;
        c.ent    = ph.num;
        c.point  = ph.point;
        c.normal = glm::length(ph.normal) > 1e-3f ? glm::normalize(ph.normal) : -dir;
    }
    if (c.hit)
    {
        c.dist = best;
        c.stop = za::clamp((best - radius) / len, 0.f, 1.f);
    }
    return c;
}

void footPath(const edict_s* player, float yaw, float aimZ, glm::vec3& from, glm::vec3& to)
{
    const glm::vec3 org = geom::vec(player->v.origin);
    if (const Kick* k = kickOf(player); k && k->pathSeen)
    {
        from = org + k->hipOff;
        to   = org + k->extOff;
        return;
    }
    footPathEstimate(player, yaw, aimZ, from, to); // (not drawn here, a remote client's)
}

void footPathEstimate(const edict_s* player, float yaw, float aimZ, glm::vec3& from, glm::vec3& to)
{
    // (pathHipUnder, pathReach.)
    const glm::vec3 org   = geom::vec(player->v.origin);
    constexpr float reach = pathReach;
    from                  = org - kickUp * pathHipUnder;
    const float dz = za::clamp(aimZ + za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f) - from.z, -0.6f * reach, 0.9f * reach);
    to = from + levelFwdOf(yaw) * za::sqrt(za::max(0.f, reach * reach - dz * dz)) + kickUp * dz;
}

int pushProps(const glm::vec3& from, const glm::vec3& to, const glm::vec3& across, float speed, float mass, int& first)
{
    first             = 0;
    const glm::vec3 d = to - from;
    if (glm::length(d) < 1e-3f || speed <= 0.f)
    {
        return 0;
    }
    const glm::vec3 dir = glm::normalize(d);
    int             pushed[3]{0, 0, 0};
    int             count = 0;
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 side = across * static_cast<float>(i - 1);
        if (i != 1 && glm::length(across) < 1e-3f)
        {
            continue;
        }
        box3d::PropHit ph;
        if (!box3d::castProps(from + side, to + side, 0, ph) || ph.num <= 0 || ph.num == pushed[0] ||
            ph.num == pushed[1] || ph.num == pushed[2])
        {
            continue;
        }
        // (A monster's ragdoll, down or staggering, is the blow's own to push: VR_Bash_Hit.)
        if (static_cast<int>(EDICT_NUM(ph.num)->v.flags) & (FL_MONSTER | FL_CLIENT))
        {
            continue;
        }
        if (box3d::push(EDICT_NUM(ph.num), ph.point, dir * speed, za::max(0.f, mass)))
        {
            pushed[i] = ph.num;
            first     = first ? first : ph.num;
            count++;
            if (vr_flatplay_debug.value)
            {
                Con_Printf("flat blow: prop %d (%s, %.1f kg) pushed at %.0f u/s by %.0f kg\n",
                           ph.num,
                           PR_GetString(EDICT_NUM(ph.num)->v.classname),
                           box3d::propMass(EDICT_NUM(ph.num)),
                           speed,
                           mass);
            }
        }
    }
    return count;
}

} // namespace qvr::flatkick
