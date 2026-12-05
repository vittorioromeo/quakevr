// vr_flatpress.cpp -- see vr_flatpress.hpp.
//
// Each frame (apply, seat 1's pose): the buttons a hand presses read off the server's edicts; the one looked at (its
// middle nearest the view's middle, inside the cone and the distance, seen from the eye) kept while it stays inside the
// wider keep cone and distance and pressable. The hand from flathand::available (kept while the reach is on: a grip's
// hand that let go stays the one); the share eased up or down on the game clock. The pose: off the shoulder towards the
// face's point nearest it, as far as the arm reaches it (or the face and vr_flat_press_push past it), the palm turned
// into the face and the fingers up.

#include "vr_flatpress.hpp"
#include "vr_hand.hpp"

#include "vr_api_host.h"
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
#include "vr_progs.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_twohand.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

using namespace qvr;

namespace
{

struct Reach
{
    float         share{0.f}; // the pose's share, before its ease
    double        last{-1.0}; // cl.time of its last step
    int           hand{-1};   // the reaching hand (-1: none)
    flathand::Why why{flathand::Why::None};
    int           ent{0};           // the button reached for (its edict; 0: none)
    int           player{0};        // the player's edict reaching (claims)
    bool          want{false};      // a button is wanted this frame
    glm::vec3     lo{0.f}, hi{0.f}; // its box when last seen
    float         dist{0.f};        // the eye's distance to its nearest point
    float         angle{0.f};       // its middle off the view's middle, degrees
    glm::vec3     eye{0.f};         // the eye this frame (which face is the button's front)
    glm::vec3     target{0.f};      // the hand's place in the pose (full share)
    float         faceGap{0.f};     // the hand's place off the face (units; negative: past it)
    // flathandpress2: the palm aimed at the face's middle.
    glm::vec3 centre{0.f};   // the pressable face's middle (the face turned to the eye)
    glm::vec3 normal{0.f};   // ... its outward normal
    float     corr{0.f};     // the automatic correction along the face (units)
    float     autoErr{0.f};  // the palm off the face's middle along the face, before the manual offsets (units)
    float     finalErr{0.f}; // ... with them
    int limited{0}; // the limits that held the pose (bits: 1 the correction's most, 2 the reach, 4 the body's middle, 8 ahead)
    // flathandpress2: from one button to the next, blended (the pose's place off the shoulder and its turn).
    float     switchT{1.f}; // how far from the last button's pose to this one's (1: there)
    glm::vec3 fromRel{0.f}, lastRel{0.f};
    glm::mat3 fromRot{1.f}, lastRot{1.f};
    bool      lastValid{false}; // lastRel / lastRot are a pose's (the hand reaching)
    int       switches{0};      // buttons switched to while reaching
    // flathand3: strafing along a row of buttons (his flat note 2026-12-05).
    int       seen{0};         // the button looked at this frame (lookedAt's; 0: none)
    float     lostFor{0.f};    // seconds the button reached for has not been looked at (vr_flat_press_grace)
    int       graced{0};       // frames the grace kept a button
    bool      graceNow{false}; // the grace keeps it this frame (the pose held in the view)
    glm::vec3 viewRel{0.f};    // lastRel in the view's axes
    glm::mat3 viewRot{1.f};    // lastRot in the view's axes
    int   lostWhy{0}; // why the button reached for was not looked at (bits: 1 distance, 2 cone, 4 pressed, 8 hidden)
    float dt{0.f};    // this frame's step (s)
    float sideBlend{0.f}; // the pose's turn towards the button instead of backing along the face's normal (0..1)
    bool  glideValid{false};
    glm::vec3 glideRel{0.f}, glideVel{0.f}; // the hand's smoothed place off the shoulder, in the view's axes, and its speed
    glm::quat   glideRot{1.f, 0.f, 0.f, 0.f}; // its smoothed turn, in the view's axes
    float       waited{0.f};                  // seconds the last return waited for a two-handed grip (gripTakesBack)
    int         reaches{0};                   // reaches started
    int         presses{0};                   // buttons pressed while reached for
    int         pressHand{-3};                // the touch that fired the last of them (0 off, 1 main, 2 the body's)
    const char* why0{"none"};                 // why the last reach's hand was the one
};
Reach rs; // seat-shared: flat play's button reach is seat 1's (the keyboard and mouse)

// The reach forgotten (its counts kept for vr_flatpress_report) and its hand given back.
void forgetReach()
{
    rs = Reach{.reaches = rs.reaches, .presses = rs.presses, .pressHand = rs.pressHand, .why0 = rs.why0};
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
    fingers           = glm::normalize(fingers);
    glm::mat3 axes    = palmTurn(h, palm, fingers, side);
    rs.limited        = 0;
    rs.sideBlend      = 0.f;
    rs.corr           = 0.f;
    glm::vec3 palmOff = glm::vec3{0.f}; // the palm's middle off the hand's point, turned as the pose has it
    glm::vec3 pos;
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
        if (s.palmValid[h])
        {
            const glm::vec3& l = s.palmLocal[h];
            palmOff            = axes[0] * l.x - axes[1] * l.y + axes[2] * l.z;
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
        if (s.palmValid[h])
        {
            const glm::vec3& l = s.palmLocal[h];
            palmOff            = axes[0] * l.x - axes[1] * l.y + axes[2] * l.z;
        }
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
    pos        = shoulder + rel;
    rs.faceGap = glm::dot(pos + palmOff - face, normal);
    flatfgrab::blendHand(s, h, pos, axes, k);
}

[[nodiscard]] bool running()
{
    return flatplay::active() && !vrActive() && seat::current().index == 0;
}

// The test (vr_flatpress_test): e1m1's hand buttons, each pressed by the hand a case gives: the main hand free (a fist),
// the main hand busy (the axe: one-handed here), the shotgun held in both hands (its grip's hand lets go and presses,
// then takes the grip again); a shot button never reached for. In a headset (the VR mock): nothing reaches at all.
struct PressTest
{
    int            step{-1};
    int            frames{0};
    int            phase{0}; // the case: 0 main free, 1 main busy, 2 two-handed
    int            button{0};
    int            shot{0};
    int            used[8]{};
    int            usedCount{0};
    int            wantHand{-1};
    int            firedHand{-3}; // the touch that fired the test's button (fired)
    float          wasDist{72.f}; // vr_flat_press_dist and _cone before the shot button's case widened them
    float          wasCone{30.f};
    glm::vec3      front{0.f};
    testkit::Tally tally;
};
PressTest pt; // seat-shared, as rs

constexpr const char* testName = "flatpress_test";

void testEnd()
{
    Cbuf_AddText("-forward\n");
    pt.tally.verdict(testName);
    pt.step = -1;
}

// The nearest button (a hand's when `hand`, else a shot one) to the player not used yet; 0: none.
[[nodiscard]] int nearestButton(bool hand, edict_t* player)
{
    int   best = 0;
    float most = 1e9f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), "func_button"))
        {
            continue;
        }
        const bool isHand = progs::handButton(e);
        if (isHand != hand || (hand && !progs::buttonPressable(e)) || (!hand && e->v.health <= 0.f))
        {
            continue;
        }
        bool was = false;
        for (int u = 0; u < pt.usedCount; u++)
        {
            was = was || pt.used[u] == i;
        }
        const float d = glm::distance(geom::vec(player->v.origin), (geom::vec(e->v.absmin) + geom::vec(e->v.absmax)) * 0.5f);
        if (!was && d < most)
        {
            most = d;
            best = i;
        }
    }
    return best;
}

// The player placed `back` units out from button `b`'s face (the side open to the room), on the floor, looking at it.
void standBefore(int b, float back, edict_t* player)
{
    edict_t*        e  = EDICT_NUM(b);
    const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax), mid = (lo + hi) * 0.5f;
    // The open side: the level way out of the box the longest trace from its middle goes (its face is on it).
    glm::vec3 out{1.f, 0.f, 0.f};
    float     longest = -1.f;
    for (const glm::vec3 way :
         {glm::vec3{1.f, 0.f, 0.f}, glm::vec3{-1.f, 0.f, 0.f}, glm::vec3{0.f, 1.f, 0.f}, glm::vec3{0.f, -1.f, 0.f}})
    {
        const float     half = glm::dot(glm::abs(way), (hi - lo) * 0.5f);
        const glm::vec3 from = mid + way * (half + 1.f);
        vec3_t s{from.x, from.y, from.z}, t{from.x + way.x * 128.f, from.y + way.y * 128.f, from.z}, zero{0.f, 0.f, 0.f};
        const trace_t tr   = SV_Move(s, zero, zero, t, MOVE_NOMONSTERS, e);
        const float   free = tr.startsolid || tr.allsolid ? 0.f : tr.fraction; // (from inside the wall: none)
        if (free > longest)
        {
            longest = free;
            out     = way;
        }
    }
    const float   half = glm::dot(glm::abs(out), (hi - lo) * 0.5f);
    glm::vec3     at   = mid + out * (half + back);
    vec3_t        s{at.x, at.y, at.z}, t{at.x, at.y, at.z - 256.f}, zero{0.f, 0.f, 0.f};
    const trace_t down = SV_Move(s, zero, zero, t, MOVE_NOMONSTERS, player);
    at.z               = down.endpos[2] + 24.f + 1.f; // (the player's origin over the floor)
    const glm::vec3 eye{at.x, at.y, at.z + 22.f};
    const glm::vec3 to    = mid - eye;
    const float     yaw   = glm::degrees(za::atan2(to.y, to.x));
    const float     pitch = -glm::degrees(za::atan2(to.z, glm::length(glm::vec2{to.x, to.y})));
    pt.front              = at;
    Cbuf_InsertText(va("setpos %g %g %g %g %g 0\n", at.x, at.y, at.z, pitch, yaw));
}

[[nodiscard]] edict_t* hostPlayer()
{
    const int slot = progs::hostSlot();
    return slot >= 0 ? EDICT_NUM(slot + 1) : nullptr;
}

void testFrame()
{
    if (pt.step < 0)
    {
        return;
    }
    if (!sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    if (++pt.frames > 900)
    {
        pt.tally.check(false, testName, va("step %d case %d: timed out", pt.step, pt.phase));
        testEnd();
        return;
    }
    const progs::ServerVm vm;
    edict_t* const        player = hostPlayer();
    if (!player)
    {
        return;
    }
    const auto next = []
    {
        pt.step++;
        pt.frames = 0;
    };
    // (A headset: nothing of this runs; one button looked at from near, the hands left as they are.)
    const bool flat = flatplay::active();
    switch (pt.step)
    {
        case 0:
            pt.button = nearestButton(true, player);
            pt.shot   = nearestButton(false, player);
            Con_Printf("%s: hand button %d, shot button %d (%s)\n", testName, pt.button, pt.shot, sv.name);
            if (!pt.tally.check(pt.button > 0, testName, "a button a hand presses on this map"))
            {
                testEnd();
                return;
            }
            if (!flat)
            {
                standBefore(pt.button, 40.f, player);
                pt.step   = 20;
                pt.frames = 0;
                return;
            }
            pt.phase = 0;
            next();
            return;
        case 1:
        {
            // The case's hands: a fist in the main hand (free), the axe (one-handed: the main hand busy), the shotgun
            // (both hands: the off hand on its grip).
            const int wid = pt.phase == 0 ? WID_FIST : pt.phase == 1 ? WID_AXE : WID_SHOTGUN;
            Cbuf_AddText(va("impulse %d\n", 150 + wid));
            pt.wantHand  = pt.phase == 0 ? HAND_MAIN : HAND_OFF;
            pt.firedHand = -3;
            next();
            return;
        }
        case 2:
        {
            const bool fist  = flatplay::heldIn(HAND_MAIN) < 0;
            const bool ready = pt.phase == 0   ? fist && flathand::free(HAND_MAIN)
                               : pt.phase == 1 ? !fist && !flathand::onGrip(HAND_OFF) && flathand::free(HAND_OFF)
                                               : !fist && flathand::onGrip(HAND_OFF);
            if (ready && pt.frames >= 36)
            {
                if (pt.button == 0 || !progs::buttonPressable(EDICT_NUM(pt.button)))
                {
                    pt.button = nearestButton(true, player);
                }
                if (!pt.tally.check(pt.button > 0, testName, va("case %d: a button left to press", pt.phase)))
                {
                    testEnd();
                    return;
                }
                standBefore(pt.button, 56.f, player);
                next();
            }
            else if (pt.frames > 400)
            {
                pt.tally.check(false,
                               testName,
                               va("case %d: the hands set (main held %d, off on grip %d, off free %d)",
                                  pt.phase,
                                  flatplay::heldIn(HAND_MAIN),
                                  flathand::onGrip(HAND_OFF) ? 1 : 0,
                                  flathand::free(HAND_OFF) ? 1 : 0));
                testEnd();
            }
            return;
        }
        case 3:
            // The hand out to the button, all the way.
            if (rs.ent == pt.button && rs.share >= 1.f && pt.frames >= 12)
            {
                const bool right = rs.hand == pt.wantHand;
                pt.tally.check(right,
                               testName,
                               va("case %d: the hand that reaches is %d (wanted %d)", pt.phase, rs.hand, pt.wantHand));
                Con_Printf("%s: case %d reaching: hand %d (%s), %.0f units, %.0f deg off, the hand %.1f off the face\n",
                           testName,
                           pt.phase,
                           rs.hand,
                           flathand::whyName(rs.why),
                           rs.dist,
                           rs.angle,
                           rs.faceGap);
                if (pt.phase == 2)
                {
                    pt.tally.check(!twohand::helping(HAND_OFF) && !flathand::onGrip(HAND_OFF),
                                   testName,
                                   "case 2: the off hand let go of the shotgun's grip");
                }
                pt.tally.check(progs::buttonPressable(EDICT_NUM(pt.button)), testName, "not pressed before the hand touches it");
                Cbuf_AddText("screenshot\n+forward\n");
                next();
            }
            else if (pt.frames > 200)
            {
                pt.tally.check(false,
                               testName,
                               va("case %d: a hand reaches for button %d (ent %d, hand %d, share %.2f, why %s)",
                                  pt.phase,
                                  pt.button,
                                  rs.ent,
                                  rs.hand,
                                  rs.share,
                                  flathand::whyName(rs.why)));
                testEnd();
            }
            return;
        case 4:
        {
            // Walking in: pressed, by the hand.
            edict_t* const b = EDICT_NUM(pt.button);
            if (!progs::buttonPressable(b))
            {
                const int       touching = pt.firedHand;
                const int       h        = pt.wantHand;
                const glm::vec3 hp       = progs::fieldVec(player, progs::bindings().hands[h].pos);
                const glm::vec3 lo = geom::vec(b->v.absmin), hi = geom::vec(b->v.absmax);
                const float     gap  = glm::distance(hp, glm::clamp(hp, lo, hi));
                const glm::vec3 body = geom::vec(player->v.absmin), bodyHi = geom::vec(player->v.absmax);
                const bool      bodyOn = body.x <= hi.x && bodyHi.x >= lo.x && body.y <= hi.y && bodyHi.y >= lo.y &&
                                         body.z <= hi.z && bodyHi.z >= lo.z;
                Con_Printf("%s: case %d pressed: by the touch of hand %d (2 the body), the hand %.1f off the button, the body on it %d\n",
                           testName,
                           pt.phase,
                           touching,
                           gap,
                           bodyOn ? 1 : 0);
                pt.tally.check(touching == h,
                               testName,
                               va("case %d: pressed by hand %d's touch (fired by %d's)", pt.phase, h, touching));
                pt.tally.check(gap < 8.f,
                               testName,
                               va("case %d: the hand on the button as it fired (%.1f off)", pt.phase, gap));
                pt.used[pt.usedCount < 8 ? pt.usedCount++ : 7] = pt.button;
                Cbuf_AddText("-forward\nscreenshot\n");
                next();
            }
            else if (pt.frames > 300)
            {
                pt.tally.check(false, testName, va("case %d: walking in presses the button", pt.phase));
                testEnd();
            }
            return;
        }
        case 5:
            // The hand back (and a two-handed grip's hand on its grip again).
            if (rs.share <= 0.f && rs.hand < 0 && (pt.phase != 2 || flathand::onGrip(HAND_OFF)) && pt.frames >= 24)
            {
                Con_Printf("%s: case %d back: hand free of the reach%s\n",
                           testName,
                           pt.phase,
                           pt.phase == 2 ? ", the off hand on the shotgun's grip again" : "");
                pt.tally.check(!flathand::busy(HAND_OFF) && !flathand::busy(HAND_MAIN),
                               testName,
                               "no hand held after the reach");
                Cbuf_AddText("screenshot\n");
                if (++pt.phase < 3)
                {
                    pt.button = 0;
                    pt.step   = 1;
                    pt.frames = 0;
                    return;
                }
                // (e1m1 has no shot button: e1m2's, its first.)
                Cbuf_AddText(va("impulse %d\n", 150 + WID_FIST));
                if (pt.shot <= 0)
                {
                    Cbuf_AddText("map e1m2\n");
                    pt.step   = 7;
                    pt.frames = 0;
                    return;
                }
                pt.step   = 7;
                pt.frames = 0;
            }
            else if (pt.frames > 300)
            {
                pt.tally.check(false,
                               testName,
                               va("case %d: the hand back (share %.2f, hand %d, off on grip %d)",
                                  pt.phase,
                                  rs.share,
                                  rs.hand,
                                  flathand::onGrip(HAND_OFF) ? 1 : 0));
                testEnd();
            }
            return;
        case 7:
            // The shot button's map up (e1m2 when e1m1 had none): the reach's distance and cone widened (a shot
            // button is often up out of reach: here only what it is keeps the hand off it), stood before it.
            if (pt.frames >= 36)
            {
                pt.shot = pt.shot > 0 ? pt.shot : nearestButton(false, player);
                Con_Printf("%s: shot button %d (%s)\n", testName, pt.shot, sv.name);
                if (!pt.tally.check(pt.shot > 0, testName, "a shot button on e1m2"))
                {
                    testEnd();
                    return;
                }
                pt.wasDist = vr_flat_press_dist.value;
                pt.wasCone = vr_flat_press_cone.value;
                Cbuf_AddText("tune vr_flat_press_dist 256\ntune vr_flat_press_cone 60\n");
                standBefore(pt.shot, 48.f, player);
                pt.step   = 6;
                pt.frames = 0;
            }
            return;
        case 6:
            // A shot button looked at from near: no hand for it (a second: the reach would be out in a fifth of that).
            if (pt.frames >= 72)
            {
                pt.tally.check(rs.ent != pt.shot && rs.share <= 0.f,
                               testName,
                               va("the shot button %d gets no hand (reached for %d, share %.2f)", pt.shot, rs.ent, rs.share));
                Con_Printf("%s: shot button %d looked at from %.0f units: reached for %d, share %.2f\n",
                           testName,
                           pt.shot,
                           glm::distance(geom::vec(player->v.origin),
                                         (geom::vec(EDICT_NUM(pt.shot)->v.absmin) + geom::vec(EDICT_NUM(pt.shot)->v.absmax)) *
                                             0.5f),
                           rs.ent,
                           rs.share);
                Cbuf_AddText(
                    va("screenshot\ntune vr_flat_press_dist %g\ntune vr_flat_press_cone %g\n", pt.wasDist, pt.wasCone));
                testEnd();
            }
            return;
        case 20:
            // A headset: a second in front of a button, nothing reaches, no hand held, the body's touch not held back.
            if (pt.frames >= 72)
            {
                pt.tally.check(rs.share <= 0.f && rs.hand < 0 && !flathand::busy(HAND_OFF) &&
                                   !flathand::busy(HAND_MAIN) && !flatpress::claims(NUM_FOR_EDICT(player), pt.button),
                               testName,
                               va("in a headset no hand reaches for the button (share %.2f, hand %d)", rs.share, rs.hand));
                testEnd();
            }
            return;
        default:
            testEnd();
            return;
    }
}

// flathandpress2's test (vr_flatpress_range_test [step], vrfiringrange's row of buttons, flat): (A) the palm's middle
// off the button face's middle with the old aim (vr_flat_press_center 0) and the new, the manual offsets on and off;
// (B) the view swept along the row: the hand never moves more than `step` units in a frame (the switch blended; a
// near-snap switch time first, for the before); (C) the view held between two buttons, jittered: the choice does not
// flicker; (D) the shotgun in both hands: the off hand reaches, the reach is switched off, and the hand's way back onto
// the grip (off the main hand) gets nearer the grip every frame (vr_flat_regrip_wait 0 first, for the before).
struct RangeTest
{
    int            step{-1};
    int            frames{0};
    int            row[8]{};
    int            rowCount{0};
    glm::vec3      out{0.f};      // the row's open side
    glm::vec3      stand{0.f};    // where the player stands
    float          stepMost{6.f}; // units a frame the hand may move in the sweep
    float          yawFrom{0.f}, yawTo{0.f}, yawMid{0.f}, pitch{0.f};
    float          maxStep{0.f};
    glm::vec3      lastPos{0.f};
    bool           lastOk{false};
    int            switches0{0};
    int            heldSwitches{0}; // the jitter's switches with the margin
    int            gun{0};          // (D)'s weapon: 0 the shotgun, 1 the rocket launcher
    int            pass{0};         // the before / after runs of B and D
    glm::vec3      rel[256]{};
    int            relCount{0};
    int            settled{0};
    float          was[7]{}; // the tunables it changes: center, right, up, fwd, switch_time, switch_margin, regrip_wait
    testkit::Tally tally;
};
RangeTest rt; // seat-shared, as rs

constexpr const char* rangeName = "flatpress_range_test";

[[nodiscard]] glm::vec3 boxMid(int b)
{
    edict_t* e = EDICT_NUM(b);
    return (geom::vec(e->v.absmin) + geom::vec(e->v.absmax)) * 0.5f;
}

// The level way out of button `b`'s box into the room (the longest free trace from its middle), as standBefore finds it.
[[nodiscard]] glm::vec3 openSide(int b)
{
    edict_t*        e  = EDICT_NUM(b);
    const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax), mid = (lo + hi) * 0.5f;
    glm::vec3       out{1.f, 0.f, 0.f};
    float           longest = -1.f;
    for (const glm::vec3 way :
         {glm::vec3{1.f, 0.f, 0.f}, glm::vec3{-1.f, 0.f, 0.f}, glm::vec3{0.f, 1.f, 0.f}, glm::vec3{0.f, -1.f, 0.f}})
    {
        const float     half = glm::dot(glm::abs(way), (hi - lo) * 0.5f);
        const glm::vec3 from = mid + way * (half + 1.f);
        vec3_t s{from.x, from.y, from.z}, t{from.x + way.x * 128.f, from.y + way.y * 128.f, from.z}, zero{0.f, 0.f, 0.f};
        const trace_t tr   = SV_Move(s, zero, zero, t, MOVE_NOMONSTERS, e);
        const float   free = tr.startsolid || tr.allsolid ? 0.f : tr.fraction; // (from inside the wall: none)
        if (free > longest)
        {
            longest = free;
            out     = way;
        }
    }
    return out;
}

[[nodiscard]] float yawTo(const glm::vec3& from, const glm::vec3& to)
{
    return glm::degrees(za::atan2(to.y - from.y, to.x - from.x));
}

void rangeEnd()
{
    Cbuf_AddText(
        va("vr_flat_press 1\ntune vr_flat_press_center %g\ntune vr_flat_press_right %g\ntune vr_flat_press_up "
           "%g\ntune vr_flat_press_fwd %g\ntune vr_flat_press_switch_time %g\ntune vr_flat_press_switch_margin "
           "%g\ntune vr_flat_regrip_wait %g\n",
           rt.was[0],
           rt.was[1],
           rt.was[2],
           rt.was[3],
           rt.was[4],
           rt.was[5],
           rt.was[6]));
    rt.tally.verdict(rangeName);
    rt.step = -1;
}

// The view's yaw this frame (the client's: the test turns the view itself, the player stands).
void lookYaw(float yaw)
{
    cl.viewangles[PITCH] = rt.pitch;
    cl.viewangles[YAW]   = yaw;
    cl.viewangles[ROLL]  = 0.f;
}

void rangeFrame()
{
    if (rt.step < 0 || !sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    if (++rt.frames > 900)
    {
        rt.tally.check(false,
                       rangeName,
                       va("step %d pass %d: timed out (button %d, hand %d, share %.2f, %.0f units, %.0f deg; main held %d, "
                          "free main %d off %d, on grip off %d)",
                          rt.step,
                          rt.pass,
                          rs.ent,
                          rs.hand,
                          rs.share,
                          rs.dist,
                          rs.angle,
                          flatplay::heldIn(HAND_MAIN),
                          flathand::free(HAND_MAIN) ? 1 : 0,
                          flathand::free(HAND_OFF) ? 1 : 0,
                          flathand::onGrip(HAND_OFF) ? 1 : 0));
        rangeEnd();
        return;
    }
    const progs::ServerVm vm;
    edict_t* const        player = hostPlayer();
    if (!player)
    {
        return;
    }
    const auto next = []
    {
        rt.step++;
        rt.frames = 0;
    };
    const hands::State& hs = hands::current();
    switch (rt.step)
    {
        case 0:
        {
            // The row: the hand buttons nearest the player's start, on one wall at one height, in order along it.
            if (!rt.tally.check(flatplay::active(), rangeName, "flat play (-flatscreenmode)"))
            {
                rangeEnd();
                return;
            }
            pt.usedCount   = 0;
            const int near = nearestButton(true, player);
            if (!rt.tally.check(near > 0, rangeName, "a hand button on this map"))
            {
                rangeEnd();
                return;
            }
            rt.out                 = openSide(near);
            const glm::vec3 along  = glm::cross(rt.out, glm::vec3{0.f, 0.f, 1.f});
            const glm::vec3 m0     = boxMid(near);
            float           key[8] = {};
            rt.rowCount            = 0;
            for (int i = 1; i < qcvm->num_edicts && rt.rowCount < 8; i++)
            {
                edict_t* e = EDICT_NUM(i);
                if (e->free || !progs::handButton(e) || !progs::buttonPressable(e))
                {
                    continue;
                }
                const glm::vec3 d = boxMid(i) - m0;
                if (za::fabs(d.z) > 12.f || za::fabs(glm::dot(d, rt.out)) > 4.f ||
                    za::fabs(glm::dot(d, along)) > 72.f || glm::dot(openSide(i), rt.out) < 0.9f)
                {
                    continue;
                }
                // (In order along the wall.)
                const float k = glm::dot(d, along);
                int         j = rt.rowCount++;
                for (; j > 0 && key[j - 1] > k; j--)
                {
                    key[j]    = key[j - 1];
                    rt.row[j] = rt.row[j - 1];
                }
                key[j]    = k;
                rt.row[j] = i;
            }
            Con_Printf("%s: %d buttons in the row by button %d (%s), open side %.0f %.0f\n",
                       rangeName,
                       rt.rowCount,
                       near,
                       sv.name,
                       rt.out.x,
                       rt.out.y);
            if (!rt.tally.check(rt.rowCount >= 3, rangeName, "a row of 3 buttons or more"))
            {
                for (int i = 1; i < qcvm->num_edicts; i++)
                {
                    if (edict_t* e = EDICT_NUM(i); !e->free && progs::handButton(e))
                    {
                        const glm::vec3 m = boxMid(i), o = openSide(i);
                        Con_Printf("%s: hand button %d at %.0f %.0f %.0f, size %.0f %.0f %.0f, open side %.0f %.0f\n",
                                   rangeName,
                                   i,
                                   m.x,
                                   m.y,
                                   m.z,
                                   e->v.size[0],
                                   e->v.size[1],
                                   e->v.size[2],
                                   o.x,
                                   o.y);
                    }
                }
                rangeEnd();
                return;
            }
            Cbuf_AddText(va("impulse %d\ntune vr_flat_press_center 0\n", 150 + WID_FIST));
            standBefore(rt.row[rt.rowCount / 2], 36.f, player);
            rt.stand = pt.front;
            next();
            return;
        }
        case 1:
        case 2:
        case 3:
        {
            // (A) the palm on the face's middle: the old aim (1), the new (2), the new without the manual offsets (3).
            const int b = rt.row[rt.rowCount / 2];
            if (rs.ent == b && rs.share >= 1.f && rt.frames >= 24)
            {
                const float drawn = flatpress::palmError();
                const char* what  = rt.step == 1   ? "the old aim (nearest point)"
                                    : rt.step == 2 ? "auto centre, his offsets on top"
                                                   : "auto centre, no manual offsets";
                Con_Printf(
                    "%s: palm off the face's middle, %s: aimed %.2f before the offsets, %.2f with them, drawn "
                    "%.2f; correction %.2f, limits %d, hand %d\n",
                    rangeName,
                    what,
                    rs.autoErr,
                    rs.finalErr,
                    drawn,
                    rs.corr,
                    rs.limited,
                    rs.hand);
                if (rt.step == 1)
                {
                    rt.lastPos.x = drawn; // (kept: the before)
                    Cbuf_AddText("screenshot\ntune vr_flat_press_center 1\n");
                }
                else if (rt.step == 2)
                {
                    rt.tally.check(rs.autoErr < 0.5f || (rs.limited & 1) != 0,
                                   rangeName,
                                   va("the aim puts the palm's middle on the face's middle (%.2f off)", rs.autoErr));
                    rt.tally.check(za::fabs(drawn - rs.finalErr) < 1.f,
                                   rangeName,
                                   va("the drawn palm where the pose puts it (%.2f, aimed %.2f)", drawn, rs.finalErr));
                    Cbuf_AddText(
                        "screenshot\ntune vr_flat_press_right 0\ntune vr_flat_press_up 0\ntune vr_flat_press_fwd 0\n");
                }
                else
                {
                    rt.tally.check(drawn >= 0.f && drawn < 1.f && drawn < rt.lastPos.x,
                                   rangeName,
                                   va("no manual offsets: the drawn palm on the face's middle (%.2f off; the old aim %.2f)",
                                      drawn,
                                      rt.lastPos.x));
                    Cbuf_AddText(
                        va("screenshot\ntune vr_flat_press_right %g\ntune vr_flat_press_up %g\ntune "
                           "vr_flat_press_fwd %g\ntune vr_flat_press_switch_time 0.02\n",
                           rt.was[1],
                           rt.was[2],
                           rt.was[3]));
                    // The sweep's ends: from before the row's first button to past its last, from further back.
                    standBefore(rt.row[rt.rowCount / 2], 36.f, player);
                    rt.stand = pt.front;
                    const glm::vec3 eye{rt.stand.x, rt.stand.y, rt.stand.z + 22.f};
                    const glm::vec3 first = boxMid(rt.row[0]), last = boxMid(rt.row[rt.rowCount - 1]);
                    const float     y0 = yawTo(eye, first), y1 = yawTo(eye, last);
                    const float     dir = za::fabs(y1 - y0) < 180.f ? (y1 > y0 ? 1.f : -1.f) : (y1 > y0 ? -1.f : 1.f);
                    rt.yawFrom          = y0 - dir * 4.f;
                    rt.yawTo            = y1 + dir * 4.f;
                    rt.pitch            = -glm::degrees(
                        za::atan2(first.z - eye.z, glm::length(glm::vec2{first.x - eye.x, first.y - eye.y})));
                    rt.pass = 0;
                }
                next();
            }
            return;
        }
        case 4:
            // (B) the sweep's start: looking at the first button, reached.
            lookYaw(rt.yawFrom);
            if (rs.ent > 0 && rs.share >= 1.f && rt.frames >= 24)
            {
                rt.maxStep   = 0.f;
                rt.lastOk    = false;
                rt.switches0 = rs.switches;
                next();
            }
            return;
        case 5:
        {
            // Along the row at half a degree a frame.
            float d       = rt.yawTo - rt.yawFrom;
            d             = d > 180.f ? d - 360.f : d < -180.f ? d + 360.f : d;
            const float t = za::min(1.f, static_cast<float>(rt.frames) * 0.5f / za::max(1.f, za::fabs(d)));
            lookYaw(rt.yawFrom + d * t);
            if (rs.hand >= 0 && hs.valid)
            {
                const glm::vec3 p = hs.pos[rs.hand];
                if (rt.lastOk)
                {
                    rt.maxStep = za::max(rt.maxStep, glm::distance(p, rt.lastPos));
                }
                rt.lastPos = p;
                rt.lastOk  = true;
            }
            if (t >= 1.f)
            {
                const int sw = rs.switches - rt.switches0;
                Con_Printf("%s: sweep %s: %d switches, the hand moved %.2f units in a frame at most\n",
                           rangeName,
                           rt.pass == 0 ? "with a near-snap switch (0.02 s, the before)" : "with the blend",
                           sw,
                           rt.maxStep);
                rt.tally.check(sw >= rt.rowCount - 1, rangeName, va("sweep %d: each button taken (%d switches)", rt.pass, sw));
                if (rt.pass == 0)
                {
                    rt.pass = 1;
                    Cbuf_AddText(va("tune vr_flat_press_switch_time %g\n", rt.was[4]));
                    rt.step   = 4;
                    rt.frames = 0;
                    return;
                }
                rt.tally.check(rt.maxStep <= rt.stepMost,
                               rangeName,
                               va("sweep: no jump (%.2f units in a frame at most, %.1f allowed)", rt.maxStep, rt.stepMost));
                Cbuf_AddText("screenshot\n");
                // (C) between the middle two buttons.
                // (The way between them: the bisector of the eye's ways to their middles, as lookedAt measures.)
                const glm::vec3 a = boxMid(rt.row[rt.rowCount / 2 - 1]), b = boxMid(rt.row[rt.rowCount / 2]);
                const glm::vec3 w = glm::normalize(a - rs.eye) + glm::normalize(b - rs.eye);
                rt.yawMid         = glm::degrees(za::atan2(w.y, w.x));
                rt.pitch          = -glm::degrees(za::atan2(w.z, glm::length(glm::vec2{w.x, w.y})));
                rt.pass           = 0;
                next();
            }
            return;
        }
        case 6:
            lookYaw(rt.yawMid);
            if (rs.ent > 0 && rs.share >= 1.f && rt.frames >= 24)
            {
                rt.switches0 = rs.switches;
                next();
            }
            return;
        case 7:
            // Jittered two and a half degrees either way, every 6 frames, for 2 seconds.
            lookYaw(rt.yawMid + ((rt.frames / 6) % 2 == 0 ? 2.5f : -2.5f));
            if (rt.frames >= 144)
            {
                const int sw = rs.switches - rt.switches0;
                Con_Printf("%s: between two buttons, jittered: %d switches (margin %g deg)\n",
                           rangeName,
                           sw,
                           vr_flat_press_switch_margin.value);
                if (rt.pass == 0)
                {
                    rt.tally.check(sw <= 1, rangeName, va("between two buttons the choice holds (%d switches)", sw));
                    rt.heldSwitches = sw; // (kept: the margin's)
                    rt.pass         = 1;
                    Cbuf_AddText("tune vr_flat_press_switch_margin 0\n");
                    rt.step   = 6;
                    rt.frames = 0;
                    return;
                }
                rt.tally.check(sw > rt.heldSwitches,
                               rangeName,
                               va("the jitter flips the choice without the margin (%d switches, %d with it)",
                                  sw,
                                  rt.heldSwitches));
                // (D) the shotgun in both hands.
                Cbuf_AddText(
                    va("tune vr_flat_press_switch_margin %g\nimpulse %d\ntune vr_flat_regrip_wait -1\nvr_flat_press 0\n",
                       rt.was[5],
                       150 + WID_SHOTGUN));
                rt.pass = 0;
                next();
            }
            return;
        case 8:
            lookYaw(rt.yawMid);
            if (flatplay::heldIn(HAND_MAIN) >= 0 && flathand::onGrip(HAND_OFF) && rs.share <= 0.f && rt.frames >= 48)
            {
                Cbuf_AddText("vr_flat_press 1\n");
                standBefore(rt.row[rt.rowCount / 2], 36.f, player);
                next();
            }
            return;
        case 9:
            if (rs.hand == HAND_OFF && rs.share >= 1.f && rt.frames >= 24)
            {
                Cbuf_AddText("vr_flat_press 0\n");
                rt.relCount = 0;
                rt.settled  = 0;
                next();
            }
            return;
        case 10:
        {
            // The way back, off the head (as the view sees it), each frame until the hand is on the grip and still.
            if (hs.valid && rt.relCount < 256)
            {
                rt.rel[rt.relCount++] = hands::palmPoint(hs, HAND_OFF) - hs.head; // (as seen: off the head, the view still)
            }
            bool       w  = false;
            float      sh = 0.f, tg = 1.f;
            const bool coming = flatsight::regrip(HAND_OFF, w, sh, tg) && sh < tg - 0.001f;
            const bool on     = rs.share <= 0.f && flathand::onGrip(HAND_OFF) && !coming;
            rt.settled        = on ? rt.settled + 1 : 0;
            if (rt.settled >= 12 || rt.relCount >= 256)
            {
                const glm::vec3 end   = rt.rel[rt.relCount - 1];
                const float     start = glm::distance(rt.rel[0], end);
                float           rise = 0.f, most = 0.f, path = 0.f;
                for (int i = 1; i < rt.relCount; i++)
                {
                    rise = za::max(rise, glm::distance(rt.rel[i], end) - glm::distance(rt.rel[i - 1], end));
                    most = za::max(most, glm::distance(rt.rel[i], end));
                    path += glm::distance(rt.rel[i], rt.rel[i - 1]);
                }
                const float ratio = path / za::max(1e-3f, start); // (1: a straight line)
                Con_Printf(
                    "%s: %s two-handed regrip %s: %.1f units from the grip, %d frames, the distance rose %.2f in a "
                    "frame at most, %.1f the furthest (a detour of %.1f), its way %.2f times the straight line, on the "
                    "grip %d\n",
                    rangeName,
                    rt.gun == 0 ? "shotgun" : "rocket launcher",
                    rt.pass == 0   ? "the old way (vr_flat_regrip_wait -1: out to the side, then the grip)"
                    : rt.pass == 1 ? "handed back, no wait (vr_flat_regrip_wait 0)"
                                   : "handed back with the wait",
                    start,
                    rt.relCount,
                    rise,
                    most,
                    most - start,
                    ratio,
                    rt.settled >= 12 ? 1 : 0);
                Cbuf_AddText("vr_flat_press 1\n");
                if (rt.pass < 2)
                {
                    rt.pass++;
                    Cbuf_AddText(
                        rt.pass == 1 ? "tune vr_flat_regrip_wait 0\n" : va("tune vr_flat_regrip_wait %g\n", rt.was[6]));
                    rt.step   = 9;
                    rt.frames = 0;
                    return;
                }
                rt.tally.check(rt.settled >= 12, rangeName, va("gun %d: the off hand back on the grip", rt.gun));
                rt.tally.check(rise <= 0.25f && most - start <= 0.5f && ratio <= 1.15f,
                               rangeName,
                               va("gun %d: straight back to the grip: nearer every frame (rose %.2f at most, detour %.1f, "
                                  "the way %.2f times the line)",
                                  rt.gun,
                                  rise,
                                  most - start,
                                  ratio));
                Cbuf_AddText("screenshot\n");
                if (rt.gun == 0)
                {
                    // (Again with the rocket launcher: its free hand on a grip the pose carries it to, flatsight's pin.)
                    rt.gun  = 1;
                    rt.pass = 0;
                    Cbuf_AddText(
                        va("impulse %d\ntune vr_flat_regrip_wait -1\nvr_flat_press 0\n", 150 + WID_ROCKET_LAUNCHER));
                    rt.step   = 8;
                    rt.frames = 0;
                    return;
                }
                Cbuf_AddText(va("impulse %d\n", 150 + WID_FIST));
                rangeEnd();
            }
            return;
        }
        default:
            rangeEnd();
            return;
    }
}

void rangeTest_f()
{
    rt      = RangeTest{};
    rt.step = 0;
    if (Cmd_Argc() > 1)
    {
        rt.stepMost = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(1))), 0.5f, 64.f);
    }
    rt.was[0] = vr_flat_press_center.value;
    rt.was[1] = vr_flat_press_right.value;
    rt.was[2] = vr_flat_press_up.value;
    rt.was[3] = vr_flat_press_fwd.value;
    rt.was[4] = vr_flat_press_switch_time.value;
    rt.was[5] = vr_flat_press_switch_margin.value;
    rt.was[6] = vr_flat_regrip_wait.value;
    Con_Printf("%s: started (%s)\n", rangeName, flatplay::active() ? "flat" : "headset");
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

void test_f()
{
    pt      = PressTest{};
    pt.step = 0;
    Con_Printf("%s: started (%s)\n", testName, flatplay::active() ? "flat" : "headset");
}

// flathand3 (his flat note 2026-12-05: strafing along vrstart's campaign row, "the hand will appear a bit jittery ...
// when the crosshair is exactly between two buttons, the hand is placed very close to the player's chest"):
// vr_flatpress_strafe_test [back] [old]: the longest row of hand buttons on the map, the player `back` units (36) out
// from it, the view held square to the wall; strafed along the row and back with the strafe keys walking, running
// (both 320 u/s: Quake's strafe speed, 350, is over the most either way) and slow (cl_sidespeed 120, a stick part
// tilted: the crosshair longer between two buttons). Each frame logged ("flatpress_strafe_log", in qconsole.log); from
// the first full reach to the row's last button: the frames the hand was not all the way out (the reach's share under
// 1), its least reach forward of the eye, its largest move in a frame against the eye and the largest change of that
// move from one frame to the next (a snap). `old` 1: the grace, the side depth, the wide switch and the glide off (the before), no checks.
struct StrafeTest
{
    int       step{-1};
    int       frames{0};
    int       row[16]{};
    int       rowCount{0};
    glm::vec3 out{0.f};  // the row's open side
    glm::vec3 axis{0.f}; // along the row, first to last
    float     k0{0.f}, k1{0.f}, gap{64.f};
    float     back{36.f};
    bool      old{false};
    int       pass{0}; // 0 walking, 1 running, 2 slow
    float     yaw{0.f}, pitch{0.f};
    glm::vec3 stand{0.f};
    // This pass's numbers over the row's span.
    int            spanFrames{0}, drops{0}, switches0{0}, graced0{0};
    float          minExt{1e9f}, maxStep{0.f}, maxJolt{0.f}, speed{0.f};
    glm::vec3      lastRel{0.f}, lastMove{0.f};
    int            lastOk{0};      // frames of rel in a row (2: lastMove too)
    bool           reached{false}; // this leg's hand all the way out once
    double         t0{0.0};
    float          al0{0.f};
    float          was[6]{}; // what it changes: grace, cl_alwaysrun, glide, depth, cl_sidespeed, switch_wide
    testkit::Tally tally;
};
StrafeTest st; // seat-shared, as rs

constexpr const char* strafeName = "flatpress_strafe_test";
constexpr float       stExtLeast = 14.f; // units forward of the eye the reaching hand stays at least (rest: about 10)
constexpr float       stJoltMost = 2.f;  // units the hand's move in a frame may change from one frame to the next

[[nodiscard]] const char* strafePass()
{
    return st.pass == 0 ? "walking" : st.pass == 1 ? "running" : "slow";
}

void strafeEnd()
{
    Cbuf_AddText(
        va("-moveright\n-moveleft\ntune vr_flat_press_grace %g\ncl_alwaysrun %g\ntune vr_flat_press_glide "
           "%g\ntune vr_flat_press_depth %g\ncl_sidespeed %g\ntune vr_flat_press_switch_wide %g\n",
           st.was[0],
           st.was[1],
           st.was[2],
           st.was[3],
           st.was[4],
           st.was[5]));
    st.tally.verdict(strafeName);
    st.step = -1;
}

void strafeFrame()
{
    if (st.step < 0 || !sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    if (++st.frames > 1500)
    {
        st.tally.check(false, strafeName, va("step %d, %s: timed out", st.step, strafePass()));
        strafeEnd();
        return;
    }
    const progs::ServerVm vm;
    edict_t* const        player = hostPlayer();
    if (!player)
    {
        return;
    }
    const auto next = []
    {
        st.step++;
        st.frames = 0;
    };
    if (st.step == 0)
    {
        if (!st.tally.check(flatplay::active(), strafeName, "flat play (-flatscreenmode)"))
        {
            strafeEnd();
            return;
        }
        // The longest row: hand buttons at one height on one wall (the same open side), in order along it.
        st.rowCount = 0;
        for (int i = 1; i < qcvm->num_edicts; i++)
        {
            edict_t* e = EDICT_NUM(i);
            if (e->free || !progs::handButton(e) || !progs::buttonPressable(e))
            {
                continue;
            }
            const glm::vec3 o = openSide(i), along = glm::cross(o, glm::vec3{0.f, 0.f, 1.f}), m0 = boxMid(i);
            int             row[16], count = 0;
            float           key[16] = {};
            for (int j = 1; j < qcvm->num_edicts && count < 16; j++)
            {
                edict_t* f = EDICT_NUM(j);
                if (f->free || !progs::handButton(f) || !progs::buttonPressable(f))
                {
                    continue;
                }
                const glm::vec3 d = boxMid(j) - m0;
                if (za::fabs(d.z) > 12.f || za::fabs(glm::dot(d, o)) > 4.f || glm::dot(openSide(j), o) < 0.9f)
                {
                    continue;
                }
                const float k = glm::dot(d, along);
                int         n = count++;
                for (; n > 0 && key[n - 1] > k; n--)
                {
                    key[n] = key[n - 1];
                    row[n] = row[n - 1];
                }
                key[n] = k;
                row[n] = j;
            }
            if (count > st.rowCount)
            {
                st.rowCount = count;
                for (int n = 0; n < count; n++)
                {
                    st.row[n] = row[n];
                }
                st.out = o;
            }
        }
        if (!st.tally.check(st.rowCount >= 3, strafeName, va("a row of 3 hand buttons or more (%d)", st.rowCount)))
        {
            strafeEnd();
            return;
        }
        const glm::vec3 first = boxMid(st.row[0]), last = boxMid(st.row[st.rowCount - 1]);
        st.axis = glm::normalize(glm::vec3{last.x - first.x, last.y - first.y, 0.f});
        st.k0   = glm::dot(first, st.axis);
        st.k1   = glm::dot(last, st.axis);
        st.gap  = (st.k1 - st.k0) / static_cast<float>(st.rowCount - 1);
        Con_Printf("%s: %s: %d buttons in the row (%d..%d), %.0f apart, open side %.0f %.0f, standing %.0f out%s\n",
                   strafeName,
                   sv.name,
                   st.rowCount,
                   st.row[0],
                   st.row[st.rowCount - 1],
                   st.gap,
                   st.out.x,
                   st.out.y,
                   st.back,
                   st.old ? " (the old way: no grace, side depth, wide switch or glide)" : "");
        if (st.old)
        {
            Cbuf_AddText(
                "tune vr_flat_press_grace 0\ntune vr_flat_press_glide 0\ntune vr_flat_press_depth 0\ntune "
                "vr_flat_press_switch_wide 0\n");
        }
        next();
        return;
    }
    if (st.step == 1)
    {
        // Before the row's first button, `back` out from its face, square to the wall, looking at the row's height.
        standBefore(st.row[0], st.back, player);
        st.stand = pt.front - st.axis * (st.gap * 0.75f);
        st.yaw   = glm::degrees(za::atan2(-st.out.y, -st.out.x));
        const glm::vec3 eye{st.stand.x, st.stand.y, st.stand.z + 22.f};
        const glm::vec3 m = boxMid(st.row[0]);
        st.pitch          = -glm::degrees(za::atan2(m.z - eye.z, glm::length(glm::vec2{m.x - eye.x, m.y - eye.y})));
        Con_Printf("%s: %s from %.0f %.0f %.0f, yaw %.0f\n", strafeName, strafePass(), st.stand.x, st.stand.y, st.stand.z, st.yaw);
        Cbuf_AddText(va("cl_alwaysrun %d\ncl_sidespeed %g\nsetpos %g %g %g %g %g 0\n",
                        st.pass == 1 ? 1 : 0,
                        st.pass == 2 ? 120.f : st.was[4],
                        st.stand.x,
                        st.stand.y,
                        st.stand.z,
                        st.pitch,
                        st.yaw));
        next();
        return;
    }
    cl.viewangles[PITCH] = st.pitch;
    cl.viewangles[YAW]   = st.yaw;
    cl.viewangles[ROLL]  = 0.f;
    const float al       = glm::dot(geom::vec(player->v.origin), st.axis);
    // Which strafe key goes along the axis (the view square to the wall).
    const glm::vec3 right{za::sin(glm::radians(st.yaw)), -za::cos(glm::radians(st.yaw)), 0.f};
    const bool      rightGoes = glm::dot(right, st.axis) > 0.f;
    if (st.step == 2)
    {
        // (The setpos taken and the view settled: a counted wait.)
        if (st.frames >= 30)
        {
            st.spanFrames = st.drops = 0;
            st.minExt                = 1e9f;
            st.maxStep = st.maxJolt = 0.f;
            st.lastOk               = 0;
            st.reached              = false;
            st.switches0            = rs.switches;
            st.graced0              = rs.graced;
            st.t0                   = cl.time;
            st.al0                  = al;
            Cbuf_AddText(rightGoes ? "+moveright\n" : "+moveleft\n");
            next();
        }
        return;
    }
    // Steps 3 (along) and 4 (back): each frame logged and measured.
    const hands::State& hs   = hands::current();
    const glm::vec3     fwd  = glm::vec3{za::cos(glm::radians(st.yaw)), za::sin(glm::radians(st.yaw)), 0.f};
    const int           h    = rs.hand >= 0 ? rs.hand : HAND_MAIN;
    const glm::vec3     rel  = hs.pos[h] - hs.head;
    const float         ext  = glm::dot(rel, fwd);
    const float         text = glm::dot(rs.target - hs.head, fwd);
    // (Over the row: from this leg's first full reach to its last button's middle.)
    st.reached           = st.reached || (rs.share >= 1.f && rs.hand >= 0);
    const bool      span = st.reached && (st.step == 3 ? al < st.k1 : al > st.k0);
    const glm::vec3 move = rel - st.lastRel;
    const float     step = st.lastOk >= 1 ? glm::length(move) : 0.f;
    const float     jolt = st.lastOk >= 2 ? glm::distance(move, st.lastMove) : 0.f;
    st.lastMove          = st.lastOk >= 1 ? move : glm::vec3{0.f};
    st.lastRel           = rel;
    st.lastOk            = hs.valid ? st.lastOk + 1 : 0;
    if (span)
    {
        st.spanFrames++;
        st.drops += rs.share < 1.f || rs.hand < 0 ? 1 : 0;
        st.minExt  = za::min(st.minExt, ext);
        st.maxStep = za::max(st.maxStep, step);
        st.maxJolt = za::max(st.maxJolt, jolt);
    }
    Con_Printf(
        "flatpress_strafe_log %d %d %d al %.1f seen %d ent %d lost %d want %d share %.2f hand %d ext %.1f target "
        "%.1f step %.2f jolt %.2f lim %d side %.2f sw %.2f\n",
        st.pass,
        st.step,
        st.frames,
        al - st.k0,
        rs.seen,
        rs.ent,
        rs.lostWhy,
        rs.want ? 1 : 0,
        rs.share,
        rs.hand,
        ext,
        text,
        step,
        jolt,
        rs.limited,
        rs.sideBlend,
        rs.switchT);
    const bool along = st.step == 3;
    if (along ? al > st.k1 + st.gap * 0.75f : al < st.k0 - st.gap * 0.75f)
    {
        Cbuf_AddText(along == rightGoes ? "-moveright\n" : "-moveleft\n");
        if (along)
        {
            st.speed = za::fabs(al - st.al0) / za::max(0.01f, static_cast<float>(cl.time - st.t0));
            Cbuf_AddText(rightGoes ? "+moveleft\n" : "+moveright\n");
            st.reached = false;
            next();
            return;
        }
        Con_Printf(
            "%s: %s (%.0f u/s): over the row %d frames, the hand short of all the way out in %d, its reach "
            "forward of the eye %.1f at least, its move against the eye %.2f units in a frame at most, that "
            "move's change %.2f at most; %d switches, %d frames kept by the grace\n",
            strafeName,
            strafePass(),
            st.speed,
            st.spanFrames,
            st.drops,
            st.minExt,
            st.maxStep,
            st.maxJolt,
            rs.switches - st.switches0,
            rs.graced - st.graced0);
        if (!st.old)
        {
            st.tally.check(st.spanFrames > 0 && st.drops == 0,
                           strafeName,
                           va("%s: the hand all the way out over the row (%d of %d frames short)",
                              strafePass(),
                              st.drops,
                              st.spanFrames));
            st.tally.check(st.minExt >= stExtLeast,
                           strafeName,
                           va("%s: never back by the chest (%.1f forward of the eye at least, %.0f wanted)",
                              strafePass(),
                              st.minExt,
                              stExtLeast));
            st.tally.check(st.maxJolt <= stJoltMost,
                           strafeName,
                           va("%s: no snap (the hand's move changed %.2f units from a frame to the next at most, "
                              "%.1f allowed; its move %.2f at most)",
                              strafePass(),
                              st.maxJolt,
                              stJoltMost,
                              st.maxStep));
        }
        if (st.pass < 2)
        {
            st.pass++;
            st.step   = 1;
            st.frames = 0;
            return;
        }
        strafeEnd();
    }
}

void strafeTest_f()
{
    st      = StrafeTest{};
    st.step = 0;
    if (Cmd_Argc() > 1)
    {
        st.back = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(1))), 8.f, 64.f);
    }
    st.old    = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) != 0;
    st.was[0] = vr_flat_press_grace.value;
    st.was[1] = Cvar_VariableValue("cl_alwaysrun");
    st.was[2] = vr_flat_press_glide.value;
    st.was[3] = vr_flat_press_depth.value;
    st.was[4] = Cvar_VariableValue("cl_sidespeed");
    st.was[5] = vr_flat_press_switch_wide.value;
    Con_Printf("%s: started (%s)\n", strafeName, flatplay::active() ? "flat" : "headset");
}

} // namespace

namespace qvr::flatpress
{

void init()
{
    Cmd_AddCommand("vr_flatpress_report", report_f);
    Cmd_AddCommand("vr_flatpress_test", test_f);
    Cmd_AddCommand("vr_flatpress_range_test", rangeTest_f);
    Cmd_AddCommand("vr_flatpress_strafe_test", strafeTest_f);
}

void frame()
{
    testFrame();
    rangeFrame();
    strafeFrame();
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
        const int             slot   = progs::hostSlot();
        edict_t* const        player = slot >= 0 ? EDICT_NUM(slot + 1) : nullptr;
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

    // The hand: kept while the reach is on, else the one free now.
    const flathand::Rules rules{.offHand = vr_flat_press_off.value != 0.f, .twoHand = vr_flat_press_2h.value != 0.f};
    const flathand::Pick  pick = flathand::available(flathand::User::Button, rules, rs.share > 0.f ? rs.hand : -1);
    bool                  want = ent > 0 && pick.hand >= 0;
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
    return buttonNum > 0 && (buttonNum == rs.ent || (pt.step >= 0 && (buttonNum == pt.button || buttonNum == pt.shot)));
}

void fired(int buttonNum, int hand)
{
    if (buttonNum == rs.ent)
    {
        rs.presses++;
        rs.pressHand = hand;
    }
    if (pt.step >= 0 && buttonNum == pt.button)
    {
        pt.firedHand = hand;
    }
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
    return vr_flat_press_hand_only.value != 0.f && buttonNum > 0 && buttonNum == rs.ent && playerNum == rs.player &&
           rs.hand >= 0 && rs.want && flatplay::active() && !vrActive();
}

} // namespace qvr::flatpress
