// vr_flatpress.cpp -- see vr_flatpress.hpp.
//
// Each frame (apply, seat 1's pose): the buttons a hand presses read off the server's edicts; the one looked at (its
// middle nearest the view's middle, inside the cone and the distance, seen from the eye) kept while it stays inside the
// wider keep cone and distance and pressable. The hand from flathand::available (kept while the reach is on: a grip's
// hand that let go stays the one); the share eased up or down on the game clock. The pose: off the shoulder towards the
// face's point nearest it, as far as the arm reaches it (or the face and vr_flat_press_push past it), the palm turned
// into the face and the fingers up.

#include "vr_hand_seat_test.hpp"
#include "vr_svstatus.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_seat_observations.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_flatpress.hpp"
#include "vr_flatpress_internal.hpp"
#include "vr_hand.hpp"

#include "vr_api_host.h"
#include "vr_api_core.h" // (flatpressmp) PRFL_QUAKEVR: the server's protocol flag (serverFrame, VR_WriteFlatPress)
#include "common.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "cvar.h"
#include "cmd.h"
#include "host.h"
#include "console.h"
#include "client.h"
#include "vr_flatfgrab.hpp"
#include "vr_flathand.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatswim.hpp"
#include "vr_geom.hpp"
#include "vr_grasp.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"
#include "vr_worldtext.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

using namespace qvr;

namespace qvr::flatpress::detail
{


seat::PerSeat<Reach, seat::Lifetime::Client, seat::Replication::Local> reaches{"button reach"};
Reach&                                                                 reach()
{
    return reaches.get(seat::currentCtx({}));
}
ArmSample sampleArmImpl(int h, bool reset)
{
    ArmSample        sample;
    avatar::Skeleton sk;
    if ((sample.valid = avatar::skeleton(sk)))
    {
        sample.elbow = sk.elbow[h] - sk.head;
        sample.span  = glm::distance(sk.wrist[h], sk.shoulder[h]);
    }
    glm::vec3 way;
    sample.pole = flatsight::elbowPole(h, way);
    if (reset)
        avatar::elbowStepsReset();
    return sample;
}
avatar::ElbowSteps stepsOfImpl(int hand)
{
    return avatar::elbowSteps(hand);
}
bool running()
{
    return flatplay::active();
}
bool localClaimImpl(int player, int button)
{
    bool claim = false;
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        const auto& rs = reaches.get(ctx);
        claim |= rs.player == player && rs.ent == button && rs.hand >= 0 && rs.want;
    });
    return claim;
}
bool localWatchImpl(int button)
{
    bool watched = false;
    seat::forEachLocalSeat([&](const SeatCtx& ctx) { watched |= reaches.get(ctx).ent == button; });
    return watched;
}
void localFiredImpl(int buttonNum, int hand)
{
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        auto& rs = reaches.get(ctx);
        if (buttonNum == rs.ent)
        {
            rs.presses++;
            rs.pressHand = hand;
        }
    });
}
} // namespace qvr::flatpress::detail

using namespace qvr::flatpress::detail;

namespace
{

// The reach forgotten (its counts kept for vr_flatpress_report) and its hand given back.
void forgetReach(Reach& rs)
{
    rs.remoteReachUntil = 0.0;
    rs = Reach{.reaches = rs.reaches, .presses = rs.presses, .pressHand = rs.pressHand, .why0 = rs.why0};
    flathand::hold(flathand::User::Button, -1);
}

// The face of the box lo..hi turned to `eye` (of those facing it, the one it faces most squarely): the button's front,
// its middle and outward normal (flathandpress2: the palm's aim).
void frontFace(const glm::vec3& lo, const glm::vec3& hi, const glm::vec3& eye, glm::vec3& centre, glm::vec3& normal)
{
    const glm::vec3 mid = (lo + hi) * 0.5f, half = (hi - lo) * 0.5f;
    float           best = -2.f;
    centre               = mid;
    normal               = glm::vec3{0.f};
    for (int axis = 0; axis < 3; axis++)
    {
        for (const float sign : {-1.f, 1.f})
        {
            glm::vec3 n{0.f};
            n[axis]             = sign;
            const glm::vec3 c   = mid + n * half[axis];
            const glm::vec3 d   = eye - c;
            const float     len = glm::length(d);
            const float     cos = len > 1e-3f ? glm::dot(d, n) / len : 0.f;
            if (cos > best)
            {
                best   = cos;
                centre = c;
                normal = n;
            }
        }
    }
}

// The pose's turn: the palm's normal along `palm`, the fingers along `fingers` (unit, at right angles).
[[nodiscard]] glm::mat3 palmTurn(int h, glm::vec3 palm, glm::vec3 fingers, float side)
{
    // Fingers forward (towards the button) by vr_flat_press_pitch, about the hand's side.
    const float     pitch = glm::radians(za::clamp(vr_flat_press_pitch.value, -90.f, 90.f));
    const glm::vec3 f2    = glm::normalize(fingers * za::cos(pitch) + palm * za::sin(pitch));
    palm                  = glm::normalize(palm * za::cos(pitch) - fingers * za::sin(pitch));
    fingers               = f2;
    // The palm turned out (about the fingers) and the fingers leaned out (about the palm), mirrored for the left hand.
    const float yaw  = glm::radians(za::clamp(vr_flat_press_yaw.value, -90.f, 90.f)) * side;
    const float roll = glm::radians(za::clamp(vr_flat_press_roll.value, -90.f, 90.f)) * side;
    palm             = glm::normalize(glm::angleAxis(yaw, fingers) * palm);
    fingers          = glm::normalize(glm::angleAxis(-roll, palm) * fingers);
    return flatfgrab::palmAxes(h, palm, fingers);
}

void pose(Reach& rs, hands::State& s, const glm::vec3& aim, float k)
{
    const int   h    = rs.hand;
    const float side = h == HAND_OFF ? -1.f : 1.f;
    glm::vec3   fwd, right, up;
    hands::angleVectors(aim, fwd, right, up);
    const glm::vec3 shoulder = flatplay::shoulderOf(s, h) + flatplay::eyeNudge(aim);
    const glm::vec3 manual   = fwd * za::clamp(vr_flat_press_fwd.value, -30.f, 30.f) +
                               right * (side * za::clamp(vr_flat_press_right.value, -30.f, 30.f)) +
                               up * za::clamp(vr_flat_press_up.value, -30.f, 30.f);
    const float     reach    = flatplay::armReach() * za::clamp(vr_flat_press_reach.value, 0.1f, 1.5f);
    const float     push     = za::clamp(vr_flat_press_push.value, -16.f, 16.f);
    glm::vec3       face, normal;
    if (vr_flat_press_center.value != 0.f)
    {
        frontFace(rs.lo, rs.hi, rs.eye, face, normal);
    }
    else
    {
        nearestFace(rs.lo, rs.hi, shoulder, face, normal);
    }
    glm::vec3   toward = face - shoulder;
    const float far    = glm::length(toward);
    toward             = far > 1e-3f ? toward / far : fwd;
    if (glm::length(normal) < 0.5f)
    {
        normal = -toward;
    }
    // The palm into the face, the fingers up (the world's up off it; a floor or ceiling button: the view's forward).
    const glm::vec3 palm    = -normal;
    glm::vec3       fingers = glm::vec3{0.f, 0.f, 1.f} - palm * palm.z;
    if (glm::length(fingers) < 0.2f)
    {
        fingers = fwd - palm * glm::dot(fwd, palm);
        // (gemrev: the view straight down or up at it, the forward along the palm: the yaw's way across the floor. The
        // forward's own sideways part there is the rounding of cos 90 degrees: the wrong way, and 0 a NaN.)
        if (glm::length(fingers) < 1e-3f)
        {
            const float yaw = glm::radians(aim.y);
            fingers         = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
            fingers -= palm * glm::dot(fingers, palm);
        }
    }
    fingers        = glm::normalize(fingers);
    glm::mat3 axes = palmTurn(h, palm, fingers, side);
    rs.limited     = 0;
    rs.sideBlend   = 0.f;
    rs.corr        = 0.f;
    // The palm's middle off the hand's point, turned as the pose has it.
    const glm::vec3 palmOff = s.palmValid[h]
                                  ? axes[0] * s.palmLocal[h].x - axes[1] * s.palmLocal[h].y + axes[2] * s.palmLocal[h].z
                                  : glm::vec3{0.f};
    glm::vec3       pos;
    if (vr_flat_press_center.value != 0.f)
    {
        // flathandpress2 (his flat note 2026-12-05: "automatically figure out the center of the button and point the
        // hand there (automatically adjusting left/right/up/down offsets up to a maximum and without screwing up the
        // player IK), then apply the manual tuned offsets on top"): from the face's point nearest the shoulder, moved
        // along the face towards its middle (at most vr_flat_press_center_max), the palm's middle put there, the hand's
        // point the given push past the face; then the arm's limits: its reach, not past the body's middle by more than
        // vr_flat_press_cross, ahead of the shoulder; then the manual offsets.
        rs.centre      = face;
        rs.normal      = normal;
        glm::vec3 near = glm::clamp(shoulder, rs.lo, rs.hi);
        near += normal * glm::dot(face - near, normal);
        glm::vec3   corr = face - near;
        const float most = za::clamp(vr_flat_press_center_max.value, 0.f, 64.f);
        rs.corr          = glm::length(corr);
        if (rs.corr > most)
        {
            corr *= most / rs.corr;
            rs.corr = most;
            rs.limited |= 1;
        }
        // (Along the face the palm's middle on the aim; its depth the hand's point's, as before: the server's hand
        // touch is at the hand's point, and the palm lies a little deeper than it.)
        pos                      = near + corr - normal * push - (palmOff - normal * glm::dot(palmOff, normal));
        const glm::vec3 nearPose = near - normal * push; // (the old aim: the hand's point on the face's nearest point)
        // The middle out of the arm's reach but the face's nearest point in it: as far towards the middle as it reaches
        // (pressing comes first: the hand still touches the face as the body walks in).
        if (glm::length(pos - shoulder) > reach && glm::length(nearPose - shoulder) <= reach)
        {
            float lo = 0.f, hi = 1.f;
            for (int i = 0; i < 12; i++)
            {
                const float mid                                                                = (lo + hi) * 0.5f;
                (glm::length(nearPose + (pos - nearPose) * mid - shoulder) <= reach ? lo : hi) = mid;
            }
            pos = nearPose + (pos - nearPose) * lo;
            rs.limited |= 2;
        }
        // Out of the arm's reach: back out along the face's normal (the palm still on the line through its aim, walking
        // in brings the face to it), else (that line never in reach) towards the shoulder.
        if (glm::vec3 from = pos - shoulder; glm::length(from) > reach + 1e-3f)
        {
            const float     b    = glm::dot(from, normal);
            const float     c    = glm::dot(from, from) - reach * reach;
            const float     disc = b * b - c;
            const float     back = disc >= 0.f ? -b - za::sqrt(disc) : -1.f; // the nearest t >= 0: |from + n t| = reach
            const glm::vec3 toAim = shoulder + from * (reach / glm::length(from)); // the arm out towards the aim
            // flathand3: backing along the normal, the hand's depth off the shoulder into the face is sqrt(disc); with the
            // aim off to the side by nearly the reach that goes to 0 (the hand folded back to the chest, then a jump out
            // to toAim once the line misses the reach: his "very close to the player's chest" strafing along a row).
            // Under vr_flat_press_depth of the reach the hand turns towards the aim instead, on the reach's sphere.
            const float depthLeast = za::clamp(vr_flat_press_depth.value, 0.f, 1.f);
            rs.sideBlend           = 1.f;
            if (disc >= 0.f && back >= 0.f)
            {
                const glm::vec3 alongNormal = pos + normal * back;
                const float     depth       = za::sqrt(disc) / za::max(reach, 1e-3f);
                rs.sideBlend = depthLeast > 0.f ? 1.f - geom::smooth01(za::clamp(depth / depthLeast, 0.f, 1.f)) : 0.f;
                const glm::vec3 d = glm::mix(alongNormal - shoulder, toAim - shoulder, rs.sideBlend);
                pos = rs.sideBlend > 0.f && glm::length(d) > 1e-3f ? shoulder + d * (reach / glm::length(d)) : alongNormal;
            }
            else
            {
                pos = toAim;
            }
            rs.limited |= 2;
        }
        const glm::vec3 middle = (flatplay::shoulderOf(s, HAND_MAIN) + flatplay::shoulderOf(s, HAND_OFF)) * 0.5f +
                                 flatplay::eyeNudge(aim);
        const float     cross  = za::clamp(vr_flat_press_cross.value, 0.f, 32.f);
        if (const float out = side * glm::dot(pos - middle, right); out < -cross)
        {
            pos += right * (side * (-cross - out));
            rs.limited |= 4;
        }
        constexpr float aheadLeast = 4.f; // units ahead of the shoulder at least (the elbow never folds back)
        if (const float ahead = glm::dot(pos - shoulder, fwd); ahead < aheadLeast)
        {
            pos += fwd * (aheadLeast - ahead);
            rs.limited |= 8;
        }
        const auto along = [&](const glm::vec3& p)
        {
            const glm::vec3 d = p - face;
            return glm::length(d - normal * glm::dot(d, normal));
        };
        rs.autoErr = along(pos + palmOff);
        pos += manual;
        rs.finalErr = along(pos + palmOff);
    }
    else
    {
        // Out to the face (and a little past it, so that it touches), no further than the arm reaches.
        const float go = za::min(reach, za::max(0.f, far + push * za::max(0.f, -glm::dot(toward, normal))));
        pos            = shoulder + toward * go + manual;
        glm::vec3 c, n;
        frontFace(rs.lo, rs.hi, rs.eye, c, n);
        rs.centre         = c;
        rs.normal         = n;
        const glm::vec3 d = pos + palmOff - c;
        rs.autoErr = rs.finalErr = glm::length(d - n * glm::dot(d, n));
    }
    // flathandpress2: from the last button's pose to this one's, blended (his flat note 2026-12-05: "the hand position
    // snaps from one button to the other abruptly without transition").
    glm::vec3       rel = pos - shoulder;
    const glm::mat3 view{fwd, -right, up}; // (fwd, left, up: a turn)
    const glm::mat3 toView = glm::transpose(view);
    if (rs.graceNow && rs.lastValid)
    {
        // flathand3: the button kept by the grace (not looked at): the pose held where it was in front of the view,
        // not following the button off to the side, until the next one is looked at (the switch's blend from here).
        rel  = view * rs.viewRel;
        axes = view * rs.viewRot;
    }
    else if (rs.switchT < 1.f && rs.lastValid)
    {
        const float b = geom::smooth01(rs.switchT);
        rel           = rs.fromRel + (rel - rs.fromRel) * b;
        axes          = glm::mat3_cast(glm::slerp(glm::quat_cast(rs.fromRot), glm::quat_cast(axes), b));
    }
    rs.lastRel   = rel;
    rs.lastRot   = axes;
    rs.viewRel   = toView * rel;
    rs.viewRot   = toView * axes;
    rs.lastValid = true;
    rs.target    = shoulder + rel;
    // flathand3: the hand's place off the shoulder and its turn follow the pose critically damped over
    // vr_flat_press_glide (in the view's axes: turning the view carries the hand at once, only the pose's own changes
    // glide: a switch, the grace's end, a limit taking hold).
    if (const float glide = za::clamp(vr_flat_press_glide.value, 0.f, 1.f); glide > 0.f)
    {
        const glm::vec3 want  = toView * rel;
        const glm::quat wantR = glm::quat_cast(toView * axes);
        if (!rs.glideValid)
        {
            rs.glideRel   = want;
            rs.glideVel   = glm::vec3{0.f};
            rs.glideRot   = wantR;
            rs.glideValid = true;
        }
        else if (rs.dt > 0.f)
        {
            // (A critically damped spring, its time constant glide / 2: Game Programming Gems 4's SmoothCD.)
            const float     omega = 2.f / glide, x = omega * rs.dt;
            const float     decay = 1.f / (1.f + x + 0.48f * x * x + 0.235f * x * x * x);
            const glm::vec3 diff  = rs.glideRel - want;
            const glm::vec3 temp  = (rs.glideVel + diff * omega) * rs.dt;
            rs.glideVel           = (rs.glideVel - temp * omega) * decay;
            rs.glideRel           = want + (diff + temp) * decay;
            rs.glideRot           = glm::slerp(rs.glideRot, wantR, 1.f - decay);
        }
        rel  = view * rs.glideRel;
        axes = view * glm::mat3_cast(rs.glideRot);
    }
    else
    {
        rs.glideValid = false;
    }
    pos = shoulder + rel;
    // btnhand5 (his note vrstart 15-52-17: "the hand button pose can end up penetrating the button if I move forward
    // ... always get pushed back and avoid penetrating the button just by basically sitting on its model ... take into
    // account the depth change of the button as they animate"): the palm (as the hand is turned now, the glide's turn)
    // never past the button's face as it is this frame (its box read each frame: it moves in as it is pressed), while
    // it is over the face. Walking in, the glide's lag, the push and the manual offsets had it up to 3.5 units in.
    {
        const glm::vec3 palmNow  = s.palmValid[h] ? axes[0] * s.palmLocal[h].x - axes[1] * s.palmLocal[h].y +
                                                        axes[2] * s.palmLocal[h].z
                                                  : glm::vec3{0.f};
        const glm::vec3 palm     = pos + palmNow;
        constexpr float over     = 3.f;   // units off the face's edge the palm still counts as over it
        constexpr float sinkMost = 0.25f; // units the palm may go past the face (its skin on the button's)
        bool            onFace   = true;
        for (int a = 0; a < 3; a++)
        {
            onFace = onFace && (za::fabs(normal[a]) > 0.5f || (palm[a] >= rs.lo[a] - over && palm[a] <= rs.hi[a] + over));
        }
        const float gap = glm::dot(palm - face, normal);
        rs.pushedBack   = onFace && gap < -sinkMost ? -sinkMost - gap : 0.f;
        pos += normal * rs.pushedBack;
        rs.pushedMost = za::max(rs.pushedMost, rs.pushedBack);
        rs.faceGap    = glm::dot(pos + palmNow - face, normal);
    }
    flatfgrab::blendHand(s, h, pos, axes, k);
}


void report_f()
{
    auto& rs = reach();
    for (const worldtext::WorldText& wt : worldtext::clientTexts())
    {
        if (wt.greyed)
        {
            za::String line = wt.text;
            for (char& c : line)
            {
                c = c == '\n' ? ' ' : c;
            }
            Con_Printf("flatpress: greyed label: %s\n", line.cStr());
        }
    }
    Con_Printf("flatpress: %s, hand %d (%s), share %.2f, button %d, %.0f units, %.0f deg off, the hand %.1f off its face\n",
               vr_flat_press.value != 0.f ? "on" : "off",
               rs.hand,
               flathand::whyName(rs.why),
               rs.share,
               rs.ent,
               rs.dist,
               rs.angle,
               rs.faceGap);
    Con_Printf("flatpress: %d reaches, %d presses (the last by touching hand %d), the last reach's hand %s\n",
               rs.reaches,
               rs.presses,
               rs.pressHand,
               rs.why0);
    Con_Printf(
        "flatpress: auto centre %s: correction %.1f (most %g), the palm off the face's middle %.1f before the "
        "manual offsets, %.1f with them, the drawn palm %.1f; limits held %d; %d switches (%.0f%% there); the "
        "last return waited %.2f s for the grip\n",
        vr_flat_press_center.value != 0.f ? "on" : "off",
        rs.corr,
        vr_flat_press_center_max.value,
        rs.autoErr,
        rs.finalErr,
        flatpress::palmError(),
        rs.limited,
        rs.switches,
        100.f * rs.switchT,
        rs.waited);
    Con_Printf(
        "flatpress: along a row: grace %g s (%d frames kept, unseen %.2f s, last lost by %d: 1 distance, 2 cone, "
        "4 pressed, 8 hidden), wide switch %g, side depth %g (turned %.0f%% to the button), glide %g s\n",
        vr_flat_press_grace.value,
        rs.graced,
        rs.lostFor,
        rs.lostWhy,
        vr_flat_press_switch_wide.value,
        vr_flat_press_depth.value,
        100.f * rs.sideBlend,
        vr_flat_press_glide.value);
    Con_Printf(
        "flatpress: the palm %.2f off the face, pushed back out of it %.2f now (%.2f the most); the aim took the "
        "hand back %d frames (aiming now %d)\n",
        rs.faceGap,
        rs.pushedBack,
        rs.pushedMost,
        rs.aimYields,
        flathand::aimTakesBack() ? 1 : 0);
    Con_Printf("flathand: panel %d, button %d; free main %d off %d; on a grip main %d off %d\n",
               flathand::heldBy(flathand::User::Panel),
               flathand::heldBy(flathand::User::Button),
               flathand::free(HAND_MAIN) ? 1 : 0,
               flathand::free(HAND_OFF) ? 1 : 0,
               flathand::onGrip(HAND_MAIN) ? 1 : 0,
               flathand::onGrip(HAND_OFF) ? 1 : 0);

    qvr::localpose::host().press.reportMap();
}
} // namespace
namespace qvr::flatpress
{

void init()
{
    Cmd_AddCommand("vr_flatpress_report", report_f);
}

void frame()
{
    const int seat = CL_SeatIndex();
    if (!localpose::host().press.testing(seat))
        return;
    bool       wanted = false;
    float      share = 0.f, target = 0.f;
    const bool coming = flatsight::regrip(HAND_OFF, wanted, share, target) && share < target - 0.001f;
    const auto thumb  = [](int h)
    {
        view::DrawnGrip g;
        return view::drawnGrip(h, g) ? (g.curl[0][0] + g.curl[0][1] + g.curl[0][2]) / 3.f : -1.f;
    };
    static_assert(HAND_OFF == 0 && HAND_MAIN == 1);
    localpose::host().press.testFrame(
        {seat,
         reach(),
         hands::current(),
         cl.time,
         cl.viewangles[PITCH],
         flatplay::active(),
         flatplay::heldIn(HAND_MAIN),
         flathand::free(HAND_MAIN),
         flathand::free(HAND_OFF),
         flathand::onGrip(HAND_OFF),
         flathand::busy(HAND_MAIN),
         flathand::busy(HAND_OFF),
         twohand::helping(HAND_OFF),
         flatsight::adsWanted(),
         coming,
         flatsight::adsShare(),
         palmError(),
         flathand::takes(flathand::User::Button, HAND_OFF, {}),
         {thumb(HAND_OFF), thumb(HAND_MAIN)}});
}

void apply(hands::State& s, const glm::vec3& aim)
{
    auto& rs = reach();
    if (!running())
    {
        if (rs.hand >= 0 || rs.share > 0.f)
        {
            forgetReach(rs);
        }
        return;
    }
    const double dt = rs.last >= 0.0 ? za::clamp(cl.time - rs.last, 0.0, 0.1) : 0.0;
    rs.last         = cl.time;
    rs.dt           = static_cast<float>(dt);

    // The button looked at (the server's: single player and the host).
    int       ent = 0;
    Seen      seenNow;
    glm::vec3 eye, dir;
    flatplay::crosshairRay(s, aim, eye, dir);
    rs.eye      = eye;
    rs.seen     = 0;
    rs.graceNow = false;
    if (vr_flat_press.value != 0.f && svstatus::local().active && cls.signon == SIGNONS && !flatswim::swimming())
    {

        const auto result = localpose::host().press.detect(CL_SeatIndex(),
                                                           eye,
                                                           dir,
                                                           {rs.ent, rs.lostFor, rs.dt, rs.share > 0.f, rs.want});
        rs.lostFor        = result.lostFor;
        rs.player         = result.player;
        rs.seen = ent = result.ent;
        seenNow       = result.candidate;
        if (result.tracked)
        {
            rs.lo = result.lo;
            rs.hi = result.hi;
        }
        rs.lostWhy = result.lostWhy;
        if (result.graceNow)
        {
            ent     = rs.ent;
            seenNow = Seen{.lo = rs.lo, .hi = rs.hi, .dist = rs.dist, .angle = rs.angle};
            rs.graced++;
            rs.graceNow = true;
        }
    }
    else if (vr_flat_press.value != 0.f && !svstatus::local().active && cls.signon == SIGNONS &&
             !flatswim::swimming() && rs.remoteEnt > 0 && cl.mtime[0] <= rs.remoteReachUntil)
    {
        // flatpressmp: a joining client's button is the server's detection (QVR_SVC_FLATPRESS, parseReach). A
        // func_button is a brush: the server never replicates it to the client (only edicts with a modelindex go
        // over), so there is no entity state here to read a box off -- the message carries the button's box
        // (rs.remoteLo/Hi), and the hand is posed towards it as towards any button. The grace is the server's (it
        // keeps sending the button, and 0 for the reach's end, while it lasts); here the hand only eases in.
        ent                = rs.remoteEnt;
        rs.seen            = rs.remoteEnt;
        const glm::vec3 lo = rs.remoteLo;
        const glm::vec3 hi = rs.remoteHi;
        glm::vec3       point, normal;
        nearestFace(lo, hi, eye, point, normal);
        seenNow = Seen{.lo    = lo,
                       .hi    = hi,
                       .dist  = glm::distance(eye, point),
                       .angle = degreesBetween(dir, (lo + hi) * 0.5f - eye)};
    }

    // The hand: kept while the reach is on, else the one free now.
    const flathand::Rules rules{.offHand = vr_flat_press_off.value != 0.f, .twoHand = vr_flat_press_2h.value != 0.f};
    const flathand::Pick  pick = flathand::available(flathand::User::Button, rules, rs.share > 0.f ? rs.hand : -1);
    bool                  want = ent > 0 && pick.hand >= 0;
    // btnhand5 (his note vrfiringrange 15-54-03: "when aiming down sights or zooming with a weapon, the hand ... should
    // go back to holding the weapon, even if it's close to a button"): the aim takes the hand back.
    if (want && flathand::aimTakesBack())
    {
        want = false;
        rs.aimYields++;
    }
    if (want && rs.share > 0.f && pick.hand != rs.hand)
    {
        want = false; // (its hand was taken from it: back first, then the other)
    }
    if (want && (rs.share <= 0.f || rs.hand < 0))
    {
        if (rs.hand != pick.hand || rs.ent != ent)
        {
            rs.reaches++;
            rs.why0 = flathand::whyName(pick.why);
        }
        rs.hand = pick.hand;
        rs.why  = pick.why;
    }
    if (want)
    {
        // Another button while reaching: the hand goes from where its pose is to the new one's (flathandpress2).
        if (rs.share > 0.f && rs.ent > 0 && ent != rs.ent && rs.lastValid)
        {
            rs.fromRel = rs.lastRel;
            rs.fromRot = rs.lastRot;
            rs.switchT = 0.f;
            rs.switches++;
        }
        rs.ent   = ent;
        rs.lo    = seenNow.lo;
        rs.hi    = seenNow.hi;
        rs.dist  = seenNow.dist;
        rs.angle = seenNow.angle;
    }
    rs.switchT = za::min(1.f, rs.switchT + static_cast<float>(dt) / za::clamp(vr_flat_press_switch_time.value, 0.02f, 2.f));
    // Going back, the hand on a two-handed grip again: the pose held while the grip takes the hand under it, then the
    // hand straight from the button to the grip (flathandpress2; flathand::gripTakesBack).
    const bool returning = !want && rs.share > 0.f && rs.hand >= 0;
    const bool waits     = returning && flathand::gripTakesBack(rs.hand, rs.want);
    if (returning && rs.want)
    {
        rs.waited = 0.f;
    }
    rs.waited += waits ? static_cast<float>(dt) : 0.f;
    rs.want         = want;
    const float in  = za::clamp(vr_flat_press_in_time.value, 0.02f, 2.f);
    const float out = za::clamp(vr_flat_press_out_time.value, 0.02f, 2.f);
    if (!waits)
    {
        rs.share = za::clamp(rs.share + static_cast<float>(dt) * (want ? 1.f / in : -1.f / out), 0.f, 1.f);
    }
    if (rs.share <= 0.f && !want)
    {
        rs.hand       = -1;
        rs.ent        = 0;
        rs.why        = flathand::Why::None;
        rs.lastValid  = false;
        rs.glideValid = false;
        rs.switchT    = 1.f;
    }
    flathand::hold(flathand::User::Button, rs.hand, !want);
    const float k = geom::smooth01(rs.share);
    if (k > 0.f && rs.hand >= 0)
    {
        pose(rs, s, aim, k);
    }
}

void parseReach()
{
    auto& rs = reach();
    // (flatpressmp) QVR_SVC_FLATPRESS, read whole (vr_client.cpp): the button the server's detection has this player's
    // hand reaching for (0: none) and its box, written for him alone. A func_button is a brush: the server never
    // replicates it to the client, so the message carries the box. His apply reads it from here (rs.remoteEnt,
    // rs.remoteLo/Hi) and poses the hand towards it as towards any button.
    const int player    = MSG_ReadShort();
    rs.remoteEnt        = MSG_ReadShort();
    const auto& owner   = cl;
    rs.remoteReachUntil = owner.mtime[0] + 0.5;
    // (the box, one float apiece in the order VR_WriteFlatPress wrote them, lo then hi: a constructor of three
    //  MSG_ReadFloat() calls would leave their order to the compiler)
    rs.remoteLo.x = MSG_ReadFloat();
    rs.remoteLo.y = MSG_ReadFloat();
    rs.remoteLo.z = MSG_ReadFloat();
    rs.remoteHi.x = MSG_ReadFloat();
    rs.remoteHi.y = MSG_ReadFloat();
    rs.remoteHi.z = MSG_ReadFloat();
    if (msg_badread || player != owner.viewentity || rs.remoteEnt <= 0 || rs.remoteEnt >= cl_max_edicts)
        rs.remoteEnt = 0;
    for (int i = 0; i < 3 && rs.remoteEnt; ++i)
        if (!(rs.remoteLo[i] <= rs.remoteHi[i] && rs.remoteLo[i] >= -1e6f && rs.remoteHi[i] <= 1e6f))
            rs.remoteEnt = 0;
}

int reachedButton()
{
    auto& rs = reach();
    return rs.want && rs.hand >= 0 && vr_flat_press_hand_only.value != 0.f ? rs.ent : 0;
}

int reachedHand()
{
    auto& rs = reach();
    return rs.want && rs.hand >= 0 && vr_flat_press_hand_only.value != 0.f ? rs.hand : -1;
}

float palmError()
{
    auto&               rs = reach();
    const hands::State& hs = hands::current();
    if (rs.hand < 0 || !hs.valid || glm::length(rs.normal) < 0.5f)
    {
        return -1.f;
    }
    const glm::vec3 d = hands::palmPoint(hs, rs.hand) - rs.centre;
    return glm::length(d - rs.normal * glm::dot(d, rs.normal));
}

float openShare(int h)
{
    auto& rs = reach();
    return h >= 0 && h == rs.hand && running()
               ? geom::smooth01(rs.share) * za::clamp(vr_flat_press_open.value, 0.f, 1.f)
               : 0.f;
}

float thumbShare(int h)
{
    return openShare(h) * za::clamp(vr_flat_press_thumb.value, 0.f, 1.f);
}

glm::quat thumbSpread()
{
    // (The solver's swing is positive towards the little finger: out is the other way.)
    return grasp::thumbTurn(0.f, -za::clamp(vr_flat_press_thumb_out.value, -60.f, 60.f), 0.f);
}


} // namespace qvr::flatpress

#ifndef QVR_NO_TESTS
bool qvr::flatpress::checkReaches(const SeatCtx& a, const SeatCtx& b)
{
    auto&        x     = detail::reaches.get(a);
    auto&        y     = detail::reaches.get(b);
    const auto   saved = x;
    const int    ent   = y.ent;
    const double until = y.remoteReachUntil;
    x.ent              = ent + 1;
    x.remoteReachUntil = until + 1.;
    const bool ok      = y.ent == ent && y.remoteReachUntil == until;
    x                  = saved;
    return ok;
}
#endif
