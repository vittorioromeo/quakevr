#include "vr_pose_hosts.hpp"
// vr_flatlegsweep.cpp -- flatscreen play's crouched leg sweep (vr_flatlegsweep.hpp; sweepkick, his words 2026-12-01;
// FLATPLAY.md, "The leg sweep"). The drawn sweep (the leg, the other leg, the trunk, the hands, the view) on its own
// clock; the game told as the sweep starts (impulse 113: gameStart) and the same arc swept on the server's clock
// (serverFrame: what it meets knocked down by its tier, foegrab::sweepDown); vr_flat_legsweep_test.

#include "vr_seat_observations.hpp"
#include "vr_flatlegsweep_internal.hpp"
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
#include "console.h"
#include "client.h"
#include "render.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_bodyaction_view.hpp"
#include "vr_climb.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatswim.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_seated.hpp"
#include "vr_slide.hpp"
#include "vr_units.hpp"
#include "vr_seat.hpp"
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

// Where the sweep is: the leg's share out (w), the foot's angle (theta, degrees from the facing, left positive), the
// body's share (body), the sweep's way (sign: +1 to the left).
struct Phase
{
    float w{0.f}, theta{0.f}, body{0.f}, sign{1.f}, mid{0.f};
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
    const GameReport r = localpose::host().sweep.reportFor(CL_SeatIndex());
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
    Cmd_AddCommand("vr_flat_legsweep_test", [] { localpose::host().sweep.startTest(CL_SeatIndex()); }); // Debug > Tests
}

bool wanted()
{
    if (vrActive())
    {
        const auto& h = hands::current();
        // A slide lowers the view too. Only count the player's own crouch or the toggle.
        const float height = h.headHeight + slide::viewDropNow() / units::metresToUnits();
        return st().running || (cl.onground && h.valid && (seated::toggled() || seated::realCrouch(height)));
    }
    return vr_flat_legsweep_enable.value != 0.f &&
           (flatplay::crouchHeld() || flatplay::crouchRatio() > 0.5f || st().running);
}

bool busy()
{
    return seatSweep().running;
}

void cancelPress(double seconds)
{
    Sweep& s = seatSweep();
    if (s.running && !s.sent && vr_gametime - s.at <= seconds)
    {
        s.running = false;
        s.ready   = vr_gametime;
        s.sweeps--;
    }
}

void press(const char* from)
{
    Sweep& s = st();
    if (vr_flat_legsweep_enable.value == 0.f || !(flatplay::active() || vrActive()))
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
    Sweep&     s          = st();
    const bool activeTest = localpose::host().sweep.testing(CL_SeatIndex());
    if (activeTest)
        localpose::host().sweep.testFrame(cls.signon == SIGNONS, {s, flatkick::busy(), flatplay::crouchRatio()});
    if (!on)
    {
        s.running = false;
        return;
    }
    if (activeTest)
        localpose::host().sweep.testShots(s);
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

void viewImpl(float yaw, glm::vec3& angles, glm::vec3& shift)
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

} // namespace qvr::flatlegsweep
