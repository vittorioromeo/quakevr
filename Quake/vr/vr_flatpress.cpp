// vr_flatpress.cpp -- see vr_flatpress.hpp.
//
// Each frame (apply, seat 1's pose): the buttons a hand presses read off the server's edicts; the one looked at (its
// middle nearest the view's middle, inside the cone and the distance, seen from the eye) kept while it stays inside the
// wider keep cone and distance and pressable. The hand from flathand::available (kept while the reach is on: a grip's
// hand that let go stays the one); the share eased up or down on the game clock. The pose: off the shoulder towards the
// face's point nearest it, as far as the arm reaches it (or the face and vr_flat_press_push past it), the palm turned
// into the face and the fingers up.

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
#include "progs.h"
#include "server.h"
#include "world.h"
#include "console.h"
#include "client.h"
#include "vr_flatfgrab.hpp"
#include "vr_flathand.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatswim.hpp"
#include "vr_geom.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_server.hpp"
#include "vr_testkit.hpp"
#include "vr_twohand.hpp"
#include "vr_weapon_ids.h"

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

Reach rs; // seat-shared: flat play's button reach is seat 1's (the keyboard and mouse)

edict_t* hostPlayer()
{
    const int slot = progs::hostSlot();
    return slot >= 0 ? EDICT_NUM(slot + 1) : nullptr;
}

bool running()
{
    return flatplay::active() && !vrActive() && seat::current().index == 0;
}

} // namespace qvr::flatpress::detail

using namespace qvr::flatpress::detail;

namespace
{

// A reach is refreshed in every datagram while active. Expire it on the server's clock
// even if a burst of loss swallowed all the clears or the player changed controls.
double remoteReachUntil{}; // seat-shared, like rs

// The reach forgotten (its counts kept for vr_flatpress_report) and its hand given back.
void forgetReach()
{
    remoteReachUntil = 0.0;
    rs               = Reach{.reaches = rs.reaches, .presses = rs.presses, .pressHand = rs.pressHand, .why0 = rs.why0};
    flathand::hold(flathand::User::Button, -1);
}

// gemrev 8: forgotten when the client's state is cleared (a map change, a disconnect): the button's edict number and
// box are the old map's (on the new one that slot is another edict), and cl.time starts over.
mem::Reset flatpressClientStateReset{"flatpress", mem::ResetEvent::ClientState, mem::ResetPhase::State, &forgetReach}; // seat-shared: a registration

// The face of the box lo..hi nearest `q`: its point and its outward normal (0 0 0 for `q` inside).
void nearestFace(const glm::vec3& lo, const glm::vec3& hi, const glm::vec3& q, glm::vec3& point, glm::vec3& normal)
{
    point             = glm::clamp(q, lo, hi);
    const glm::vec3 d = q - point;
    normal            = glm::vec3{0.f};
    int   axis        = -1;
    float most        = 0.f;
    for (int i = 0; i < 3; i++)
    {
        if (za::fabs(d[i]) > most)
        {
            most = za::fabs(d[i]);
            axis = i;
        }
    }
    if (axis >= 0)
    {
        normal[axis] = d[axis] > 0.f ? 1.f : -1.f;
    }
}

[[nodiscard]] float degreesBetween(const glm::vec3& a, const glm::vec3& b)
{
    if (glm::length(a) < 1e-4f || glm::length(b) < 1e-4f)
    {
        return 180.f;
    }
    return glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(a), glm::normalize(b)), -1.f, 1.f)));
}

// Whether the eye sees `e`'s point `at` (the world and other brushes not in the way).
[[nodiscard]] bool seen(edict_t* e, const glm::vec3& eye, const glm::vec3& at, edict_t* player)
{
    vec3_t        s{eye.x, eye.y, eye.z}, t{at.x, at.y, at.z}, zero{0.f, 0.f, 0.f};
    const trace_t tr = SV_Move(s, zero, zero, t, MOVE_NOMONSTERS, player);
    return tr.fraction >= 0.999f || tr.ent == e;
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

// What lookedAt found of the button it gives.
struct Seen
{
    glm::vec3 lo{0.f}, hi{0.f};
    float     dist{0.f};
    float     angle{0.f};
};

// The button looked at (0: none), on the server's VM. `keep`: the one reached for now (looser limits, and another must
// be vr_flat_press_switch_margin nearer the view's middle to take its place).
[[nodiscard]] int lookedAt(const glm::vec3& eye, const glm::vec3& dir, int keep, edict_t* player, Seen& seenOut)
{
    const float distMost = za::clamp(vr_flat_press_dist.value, 8.f, 256.f);
    const float coneMost = za::clamp(vr_flat_press_cone.value, 1.f, 120.f);
    const float keepDist = za::clamp(vr_flat_press_keep_dist.value, 0.f, 128.f);
    const float keepCone = za::clamp(vr_flat_press_keep_cone.value, 0.f, 90.f);
    const float margin   = za::clamp(vr_flat_press_switch_margin.value, 0.f, 45.f);
    int         best     = 0;
    float       bestOff  = 1e9f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || !progs::handButton(e))
        {
            continue;
        }
        const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax);
        glm::vec3       point, normal;
        nearestFace(lo, hi, eye, point, normal);
        const float d      = glm::distance(eye, point);
        const float off    = degreesBetween(dir, (lo + hi) * 0.5f - eye);
        const bool  had    = i == keep;
        const float ranked = off - (had ? margin : 0.f); // (the one it has, ahead by the margin)
        // flathand3: while the hand is out (keep > 0), another button takes it over within the keep cone too
        // (vr_flat_press_switch_wide): between two buttons of a row the hand goes from one to the next, not back to
        // the chest because the next is not yet inside the narrower cone that starts a reach.
        const bool wide = had || (keep > 0 && vr_flat_press_switch_wide.value != 0.f);
        if (d > distMost + (had ? keepDist : 0.f) || off > coneMost + (wide ? keepCone : 0.f) || ranked >= bestOff)
        {
            continue;
        }
        if (!progs::buttonPressable(e) || !seen(e, eye, (lo + hi) * 0.5f, player))
        {
            continue;
        }
        best    = i;
        bestOff = ranked;
        seenOut = Seen{.lo = lo, .hi = hi, .dist = d, .angle = off};
    }
    return best;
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

void pose(hands::State& s, const glm::vec3& aim, float k)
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
    if (!sv.active)
    {
        return;
    }
    // The map's buttons: those a hand presses (pressable now or not) and those shot.
    const progs::ServerVm vm;
    int                   hand = 0, ready = 0, shot = 0;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), "func_button"))
        {
            continue;
        }
        const bool byHand = progs::handButton(e);
        hand += byHand ? 1 : 0;
        ready += byHand && progs::buttonPressable(e) ? 1 : 0;
        shot += !byHand && e->v.health > 0.f ? 1 : 0;
        if (!byHand && e->v.health > 0.f)
        {
            Con_Printf("flatpress: shot button %d at %.0f %.0f %.0f\n", i, e->v.absmin[0], e->v.absmin[1], e->v.absmin[2]);
        }
    }
    Con_Printf("flatpress: %s: %d hand buttons (%d pressable now), %d shot buttons\n", sv.name, hand, ready, shot);
}

// (flatpressmp) Per client slot: the button the server's detection has this flatscreen player's hand reaching for (its
// edict, 0 none) and how long it has been out of sight (the grace's clock, flathand3's as apply's for the host).
// serverFrame updates it. VR_WriteFlatPress sends active reaches, then a short burst of clears.
// serverReset clears the slot for a new connection.
struct ServerReach
{
    bool      flat{false}; // his move carries the flatscreen bit
    int       sent{0};
    int       clearLeft{0}; // unreliable clears left to send after sr.sent returns to 0
    float     lostFor{0.f};
    glm::vec3 lo{0.f}, hi{0.f}; // the button's box, sent to him with the edict (VR_WriteFlatPress): a func_button is
                                // a brush, never replicated to the client, so the message carries it
};
za::Vector<ServerReach> reachStates; // seat-shared: the server's (one per client slot: serverFrame fills it,
                                     // VR_WriteFlatPress sends it; a client never writes it)

// (flatpressmp) Forgotten with the server's world (a new server, a changelevel): the buttons' edict numbers are the
// old map's (on the new one a slot is another edict), as gemrev 8's for the client's state above.
void flatpressServerWorldReset()
{
    reachStates.clear();
}
mem::Reset flatpressServerWorldReset_{"flatpress-server",
                                      mem::ResetEvent::ServerWorld,
                                      mem::ResetPhase::State,
                                      &flatpressServerWorldReset}; // seat-shared: a registration, not state

} // namespace

namespace qvr::flatpress
{

void init()
{
    Cmd_AddCommand("vr_flatpress_report", report_f);
    detail::testInit();
}

void frame()
{
    detail::testFrame();
}

void apply(hands::State& s, const glm::vec3& aim)
{
    if (!running())
    {
        if (rs.hand >= 0 || rs.share > 0.f)
        {
            forgetReach();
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
    if (vr_flat_press.value != 0.f && sv.active && cls.signon == SIGNONS && !flatswim::swimming())
    {
        const progs::ServerVm vm;
        edict_t* const        player = hostPlayer();
        if (player && progs::bindings().Button_Handtouch)
        {
            ent       = lookedAt(eye, dir, rs.share > 0.f ? rs.ent : 0, player, seenNow);
            rs.seen   = ent;
            rs.player = NUM_FOR_EDICT(player);
        }
        // The box of the button reached for, read each frame (it moves in as it is pressed).
        if (rs.ent > 0 && rs.ent < qcvm->num_edicts && !EDICT_NUM(rs.ent)->free)
        {
            rs.lo = geom::vec(EDICT_NUM(rs.ent)->v.absmin);
            rs.hi = geom::vec(EDICT_NUM(rs.ent)->v.absmax);
        }
        // flathand3 (his flat note 2026-12-05: strafing along vrstart's campaign row, the hand back near the chest
        // between two buttons): the button reached for, no longer looked at and none other instead, keeps the hand out
        // for vr_flat_press_grace while it is still pressable (pressed, it lets go at once as before); another button
        // looked at meanwhile takes over (the switch's blend and the glide carry the hand across).
        rs.lostWhy = 0;
        if (ent == 0 && rs.ent > 0 && rs.share > 0.f && rs.want && rs.ent < qcvm->num_edicts)
        {
            edict_t* const  e = EDICT_NUM(rs.ent);
            const glm::vec3 m = (rs.lo + rs.hi) * 0.5f;
            glm::vec3       point, normal;
            nearestFace(rs.lo, rs.hi, eye, point, normal);
            rs.lostWhy = (glm::distance(eye, point) > vr_flat_press_dist.value + vr_flat_press_keep_dist.value ? 1 : 0) |
                         (degreesBetween(dir, m - eye) > vr_flat_press_cone.value + vr_flat_press_keep_cone.value ? 2 : 0) |
                         (e->free || !progs::buttonPressable(e) ? 4 : 0) |
                         (player && !e->free && !seen(e, eye, m, player) ? 8 : 0);
            rs.lostFor += static_cast<float>(dt);
            if (rs.lostFor <= za::clamp(vr_flat_press_grace.value, 0.f, 2.f) && (rs.lostWhy & 4) == 0)
            {
                ent     = rs.ent;
                seenNow = Seen{.lo = rs.lo, .hi = rs.hi, .dist = rs.dist, .angle = rs.angle};
                rs.graced++;
                rs.graceNow = true;
            }
        }
        else
        {
            rs.lostFor = 0.f;
        }
    }
    else if (vr_flat_press.value != 0.f && !sv.active && cls.signon == SIGNONS && !flatswim::swimming() &&
             rs.remoteEnt > 0 && cl.mtime[0] <= remoteReachUntil)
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
        pose(s, aim, k);
    }
}

void serverReset(int slot)
{
    if (slot >= 0 && slot < static_cast<int>(reachStates.size()))
    {
        reachStates[slot] = {};
    }
}

void parseReach()
{
    // (flatpressmp) QVR_SVC_FLATPRESS, read whole (vr_client.cpp): the button the server's detection has this player's
    // hand reaching for (0: none) and its box, written for him alone. A func_button is a brush: the server never
    // replicates it to the client, so the message carries the box. His apply reads it from here (rs.remoteEnt,
    // rs.remoteLo/Hi) and poses the hand towards it as towards any button.
    MSG_ReadShort(); // (the player's edict: his own, the message written for him alone)
    rs.remoteEnt     = MSG_ReadShort();
    remoteReachUntil = cl.mtime[0] + 0.5;
    // (the box, one float apiece in the order VR_WriteFlatPress wrote them, lo then hi: a constructor of three
    //  MSG_ReadFloat() calls would leave their order to the compiler)
    rs.remoteLo.x = MSG_ReadFloat();
    rs.remoteLo.y = MSG_ReadFloat();
    rs.remoteLo.z = MSG_ReadFloat();
    rs.remoteHi.x = MSG_ReadFloat();
    rs.remoteHi.y = MSG_ReadFloat();
    rs.remoteHi.z = MSG_ReadFloat();
}

int reachedButton()
{
    return rs.want && rs.hand >= 0 && vr_flat_press_hand_only.value != 0.f ? rs.ent : 0;
}

int reachedHand()
{
    return rs.want && rs.hand >= 0 && vr_flat_press_hand_only.value != 0.f ? rs.hand : -1;
}

void serverFrame()
{
    // (flatpressmp) Multiplayer only, and only where someone joins: the host's own reach is found in apply (its client
    // is this machine, the buttons read off its server VM); a joining client has no server VM to read the buttons on,
    // so the server finds his reach here and sends it to him alone (QVR_SVC_FLATPRESS, VR_WriteFlatPress). Unreliable,
    // refreshed every frame until his reach ends. His client also times out a stale reach.
    if (!sv.active || svs.maxclients <= 1 || !(sv.protocolflags & PRFL_QUAKEVR))
    {
        return;
    }
    if (static_cast<int>(reachStates.size()) < svs.maxclients)
    {
        reachStates.resize(svs.maxclients);
    }
    const progs::ServerVm vm;
    const float           dt       = za::clamp(host_frametime, 0.0, 0.1);
    const int             hostSlot = progs::hostSlot();
    for (int i = 0; i < svs.maxclients; i++)
    {
        const client_t&     c  = svs.clients[i];
        ServerReach&        sr = reachStates[i];
        const VrMove* const m  = i == hostSlot || !c.active || !c.spawned || !c.edict || server::isBot(i)
                                     ? nullptr
                                     : server::clientMove(c.edict);
        if (!m || (m->vrBits0 & protocol::moveFlatplayBit) == 0)
        {
            sr = {}; // (the host's own slot, a bot's, or one not in flatscreen play: nothing of his to tell)
            continue;
        }
        sr.flat = true;
        // His eye and his view's direction: the origin the server walks him by and its view offset, the angles his move
        // sent (v_angle, as the avatar draws him). (The host's own detection reads the crosshair ray off the drawn
        // hands: a joining client's hands are not here to read, so the view's direction stands in for it.)
        const glm::vec3 eye = geom::vec(c.edict->v.origin) + geom::vec(c.edict->v.view_ofs);
        glm::vec3       fwd, right, up;
        hands::angleVectors(geom::vec(c.edict->v.v_angle), fwd, right, up);
        Seen      seenNow;
        const int found = lookedAt(eye, fwd, sr.sent, c.edict, seenNow);
        if (found > 0)
        {
            sr.sent    = found;
            sr.lo      = seenNow.lo;
            sr.hi      = seenNow.hi;
            sr.lostFor = 0.f;
            continue;
        }
        // flathand3's grace, as apply's for the host: the button he had, no longer looked at, stays his while it is
        // still pressable and within the keep limits; pressed, hidden or out of reach, it lets go at once.
        if (sr.sent > 0 && sr.sent < qcvm->num_edicts)
        {
            edict_t* const  e  = EDICT_NUM(sr.sent);
            const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax);
            const glm::vec3 m0 = (lo + hi) * 0.5f;
            glm::vec3       point, normal;
            nearestFace(lo, hi, eye, point, normal);
            const int lostWhy = (glm::distance(eye, point) > vr_flat_press_dist.value + vr_flat_press_keep_dist.value ? 1 : 0) |
                                (degreesBetween(fwd, m0 - eye) > vr_flat_press_cone.value + vr_flat_press_keep_cone.value
                                     ? 2
                                     : 0) |
                                (e->free || !progs::buttonPressable(e) ? 4 : 0) | (!seen(e, eye, m0, c.edict) ? 8 : 0);
            sr.lostFor += dt;
            if (sr.lostFor <= za::clamp(vr_flat_press_grace.value, 0.f, 2.f) && (lostWhy & 4) == 0)
            {
                sr.lo = lo; // (kept: the same button again next frame, its box current as it moves in)
                sr.hi = hi;
                continue;
            }
        }
        // (flatpressmp) The reach's end: he keeps the flatscreen bit (he is still in flatscreen play), so the 0 is sent
        // to him too -- his hand eases back off it (a lost message is found again next frame, as the button's is).
        sr.sent    = 0;
        sr.lostFor = 0.f;
        sr.lo      = {};
        sr.hi      = {};
    }
}

float palmError()
{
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
    return h >= 0 && h == rs.hand && running()
               ? geom::smooth01(rs.share) * za::clamp(vr_flat_press_open.value, 0.f, 1.f)
               : 0.f;
}

bool watched(int buttonNum)
{
    if (buttonNum > 0 && (buttonNum == rs.ent || detail::testWatches(buttonNum)))
    {
        return true;
    }
    // (flatpressmp) A joining client's button (the server's detection, reachStates): watched too, so a touch of his
    // hand on it is counted and told of as the host's is (his reach is found on the server's VM, vr_flatpress.cpp
    // serverFrame; this machine's rs holds only this seat's).
    for (const ServerReach& sr : reachStates)
    {
        if (sr.flat && sr.sent == buttonNum)
        {
            return true;
        }
    }
    return false;
}

void fired(int buttonNum, int hand)
{
    if (buttonNum == rs.ent)
    {
        rs.presses++;
        rs.pressHand = hand;
    }
    detail::testFired(buttonNum, hand);
    if (vr_flatplay_debug.value != 0.f)
    {
        Con_Printf("flatpress: button %d fired by %s\n",
                   buttonNum,
                   hand == 3           ? "a weapon's poke"
                   : hand == 2         ? "the body"
                   : hand == HAND_MAIN ? "the main hand"
                                       : "the off hand");
    }
}

} // namespace qvr::flatpress

extern "C" int VR_FlatPressClaims(edict_t* player, edict_t* button)
{
    return player && button && !player->free && !button->free &&
                   qvr::flatpress::claims(NUM_FOR_EDICT(player), NUM_FOR_EDICT(button))
               ? 1
               : 0;
}

namespace qvr::flatpress
{

bool claims(int playerNum, int buttonNum)
{
    if (vr_flat_press_hand_only.value == 0.f || buttonNum <= 0)
    {
        return false;
    }
    // (flatpressmp) This machine's player (the host, a splitscreen seat): the local reach (rs) -- his hands are here,
    // and rs is this seat's (flatpress runs for seat 0 only).
    if (playerNum == rs.player && buttonNum == rs.ent && rs.hand >= 0 && rs.want && flatplay::active() && !vrActive())
    {
        return true;
    }
    // (flatpressmp) A joining client: the reach his own move sent (his client's truth, vr_client.cpp's buildMove:
    // pressButton/pressHand); the server holds no reach of his in rs. The loopback players send no move: they are
    // above (or seat 1's, which flatpress does not run for).
    const VrMove* const m = playerNum > 0 && playerNum < qcvm->num_edicts ? server::clientMove(EDICT_NUM(playerNum)) : nullptr;
    return m && m->pressButton == buttonNum && m->pressHand >= 0;
}

} // namespace qvr::flatpress

extern "C" void VR_WriteFlatPress(sizebuf_t* msg, client_t* client)
{
    // (flatpressmp) QVR_SVC_FLATPRESS, the button this player's hand reaches for, to his own client alone (sv_main.c's
    // SV_SendClientDatagram): unreliable while he reaches and for three clears afterwards.
    // The host's own (loopback: his client is this machine, apply finds his
    // reach) and anyone the server tells nothing of: nothing sent.
    if (!sv.active || !(sv.protocolflags & PRFL_QUAKEVR) || !client)
    {
        return;
    }
    const int slot = static_cast<int>(client - svs.clients);
    if (slot < 0 || slot >= static_cast<int>(reachStates.size()) || !reachStates[slot].flat)
    {
        return;
    }
    ServerReach& sr = reachStates[slot];
    if (sr.sent != 0)
    {
        sr.clearLeft = 3;
    }
    else if (sr.clearLeft <= 0)
    {
        return; // (idle: no button reached and clears already sent)
    }
    if (msg->cursize + 30 > msg->maxsize)
    {
        return; // (no room this frame: the next one tells again)
    }
    if (sr.sent == 0)
    {
        sr.clearLeft--;
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_FLATPRESS);
    MSG_WriteShort(msg, slot + 1); // (the player's edict, as QVR_SVC_AVATAR's)
    MSG_WriteShort(msg, sr.sent);
    // (flatpressmp) The button's box with it: a func_button is a brush, never replicated to the client, so the message
    // carries the box his hand is posed towards (parseReach reads them back; 0 button: they are 0, unused).
    MSG_WriteFloat(msg, sr.lo.x);
    MSG_WriteFloat(msg, sr.lo.y);
    MSG_WriteFloat(msg, sr.lo.z);
    MSG_WriteFloat(msg, sr.hi.x);
    MSG_WriteFloat(msg, sr.hi.y);
    MSG_WriteFloat(msg, sr.hi.z);
}
