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
#include "vr_flatswim.hpp"
#include "vr_geom.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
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
    glm::vec3     target{0.f};      // the hand's place in the pose (full share)
    float         faceGap{0.f};     // the hand's place off the face (units; negative: past it)
    int           reaches{0};       // reaches started
    int           presses{0};       // buttons pressed while reached for
    int           pressHand{-3};    // the touch that fired the last of them (0 off, 1 main, 2 the body's)
    const char*   why0{"none"};     // why the last reach's hand was the one
};
Reach rs; // seat-shared: flat play's button reach is seat 1's (the keyboard and mouse)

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

// The button looked at (0: none), on the server's VM. `keep`: the one reached for now (looser limits).
[[nodiscard]] int lookedAt(const glm::vec3& eye, const glm::vec3& dir, int keep, edict_t* player)
{
    const float distMost = za::clamp(vr_flat_press_dist.value, 8.f, 256.f);
    const float coneMost = za::clamp(vr_flat_press_cone.value, 1.f, 120.f);
    const float keepDist = za::clamp(vr_flat_press_keep_dist.value, 0.f, 128.f);
    const float keepCone = za::clamp(vr_flat_press_keep_cone.value, 0.f, 90.f);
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
        const float d   = glm::distance(eye, point);
        const float off = degreesBetween(dir, (lo + hi) * 0.5f - eye);
        const bool  had = i == keep;
        if (d > distMost + (had ? keepDist : 0.f) || off > coneMost + (had ? keepCone : 0.f) || off >= bestOff)
        {
            continue;
        }
        if (!progs::buttonPressable(e) || !seen(e, eye, (lo + hi) * 0.5f, player))
        {
            continue;
        }
        best     = i;
        bestOff  = off;
        rs.dist  = d;
        rs.angle = off;
        rs.lo    = lo;
        rs.hi    = hi;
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
    glm::vec3       face, normal;
    nearestFace(rs.lo, rs.hi, shoulder, face, normal);
    glm::vec3   toward = face - shoulder;
    const float far    = glm::length(toward);
    toward             = far > 1e-3f ? toward / far : fwd;
    if (glm::length(normal) < 0.5f)
    {
        normal = -toward;
    }
    // Out to the face (and a little past it, so that it touches), no further than the arm reaches.
    const float     reach = flatplay::armReach() * za::clamp(vr_flat_press_reach.value, 0.1f, 1.5f);
    const float     push  = za::clamp(vr_flat_press_push.value, -16.f, 16.f);
    const float     go    = za::min(reach, za::max(0.f, far + push * za::max(0.f, -glm::dot(toward, normal))));
    const glm::vec3 pos   = shoulder + toward * go + fwd * za::clamp(vr_flat_press_fwd.value, -30.f, 30.f) +
                            right * (side * za::clamp(vr_flat_press_right.value, -30.f, 30.f)) +
                            up * za::clamp(vr_flat_press_up.value, -30.f, 30.f);
    rs.target             = pos;
    rs.faceGap            = glm::dot(pos - face, normal);
    // The palm into the face, the fingers up (the world's up off it; a floor or ceiling button: the view's forward).
    const glm::vec3 palm    = -normal;
    glm::vec3       fingers = glm::vec3{0.f, 0.f, 1.f} - palm * palm.z;
    if (glm::length(fingers) < 0.2f)
    {
        fingers = fwd - palm * glm::dot(fwd, palm);
    }
    fingers = glm::normalize(fingers);
    flatfgrab::blendHand(s, h, pos, palmTurn(h, palm, fingers, side), k);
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
        const trace_t tr = SV_Move(s, zero, zero, t, MOVE_NOMONSTERS, e);
        if (tr.fraction > longest)
        {
            longest = tr.fraction;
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

} // namespace

namespace qvr::flatpress
{

void init()
{
    Cmd_AddCommand("vr_flatpress_report", report_f);
    Cmd_AddCommand("vr_flatpress_test", test_f);
}

void frame()
{
    testFrame();
}

void apply(hands::State& s, const glm::vec3& aim)
{
    if (!running())
    {
        if (rs.hand >= 0 || rs.share > 0.f)
        {
            rs = Reach{.reaches = rs.reaches, .presses = rs.presses, .pressHand = rs.pressHand, .why0 = rs.why0};
            flathand::hold(flathand::User::Button, -1);
        }
        return;
    }
    const double dt = rs.last >= 0.0 ? za::clamp(cl.time - rs.last, 0.0, 0.1) : 0.0;
    rs.last         = cl.time;

    // The button looked at (the server's: single player and the host).
    int       ent = 0;
    glm::vec3 eye, dir;
    flatplay::crosshairRay(s, aim, eye, dir);
    if (vr_flat_press.value != 0.f && sv.active && cls.signon == SIGNONS && !flatswim::swimming())
    {
        const progs::ServerVm vm;
        const int             slot   = progs::hostSlot();
        edict_t* const        player = slot >= 0 ? EDICT_NUM(slot + 1) : nullptr;
        if (player && progs::bindings().Button_Handtouch)
        {
            ent       = lookedAt(eye, dir, rs.share > 0.f ? rs.ent : 0, player);
            rs.player = NUM_FOR_EDICT(player);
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
        rs.ent = ent;
    }
    rs.want         = want;
    const float in  = za::clamp(vr_flat_press_in_time.value, 0.02f, 2.f);
    const float out = za::clamp(vr_flat_press_out_time.value, 0.02f, 2.f);
    rs.share        = za::clamp(rs.share + static_cast<float>(dt) * (want ? 1.f / in : -1.f / out), 0.f, 1.f);
    if (rs.share <= 0.f && !want)
    {
        rs.hand = -1;
        rs.ent  = 0;
        rs.why  = flathand::Why::None;
    }
    flathand::hold(flathand::User::Button, rs.hand);
    const float k = geom::smooth01(rs.share);
    if (k > 0.f && rs.hand >= 0)
    {
        pose(s, aim, k);
    }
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
                   hand == 2           ? "the body"
                   : hand == HAND_MAIN ? "the main hand"
                                       : "the off hand");
    }
}

bool claims(int playerNum, int buttonNum)
{
    return vr_flat_press_hand_only.value != 0.f && buttonNum > 0 && buttonNum == rs.ent && playerNum == rs.player &&
           rs.hand >= 0 && rs.want && flatplay::active() && !vrActive();
}

} // namespace qvr::flatpress
