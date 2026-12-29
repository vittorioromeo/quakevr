// vr_flatfgrab.cpp -- see vr_flatfgrab.hpp.
//
// Each hand's grab goes Idle -> Turn -> Pull -> Back -> Idle on the game clock (vr_gametime: the same steps whatever the
// frame rate). Turn: the share of the palm pose rises over vr_flat_fg_turn_time (and vr_flat_fg_detach_time more for a
// hand on a gun's grip), the fingers open with it; at its end the grab is asked for (impulse 50 / 51). Pull: the pose
// held, the palm turned to the object as the server reports it (STAT_QVR_FGMAIN / _FGOFF: flying, state 3) until it stops
// flying (caught or missed), the hand holds something, or the server never sent it flying (nothing to take: pullGrace).
// Back: the share falls over vr_flat_fg_release_time.
//
// The pose: the hand out from its shoulder (vr_flat_fg_fwd / _out / _down, shares of the arm's reach, in the frame the
// flat hands are placed in), its palm (grip::handFrame's measured normal: the empty jointed hand as drawn) turned to the
// object (vr_flat_fg_palm_aim of the way from the view's forward), the fingers up, turned vr_flat_fg_finger_tilt degrees
// out about the palm's normal.
//
// vr_flat_fg_report prints each hand's step; vr_flat_fg_press presses E (the tests); vr_flatplay_debug 1 prints each step.

#include "vr_flatfgrab.hpp"
#include "vr_hand.hpp"

#include "vr_api_host.h"
#include "common.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_burn.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "Zancle/Math/Round.hpp"
#include "vr_hands.hpp"
#include "vr_seat.hpp"
#include "vr_seat_observations.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_fgfx.hpp"
#include "vr_foegrab.hpp"
#include "vr_flashlight.hpp"
#include "vr_flatbulk.hpp"
#include "vr_lighter.hpp"
#include "vr_flathand.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatgrenade.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flatreload.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatswap.hpp"
#include "vr_geom.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_limbmodel.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_walltorch.hpp"
#include "vr_selfcollide.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"

#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::flatfgrab
{

namespace
{

enum class Phase : int
{
    Idle,
    Turn,
    Pull,
    Back,
};

constexpr double pullGrace = 0.3;   // s: sent, and the server never had it fly (nothing where he looked): back
constexpr double pullMost  = 5.0;   // s: the longest a pose is held for one pull (a flight is well under it)
constexpr float  farAim    = 256.f; // units: the crosshair's point the palm turns to while no object is known

// Each hand's grab (no function-local statics: a named file-scope struct, CODE_STYLE.md).
struct Grab
{
    Phase     phase{Phase::Idle};
    double    at{-1e9};         // when the step began (vr_gametime)
    float     turnTime{0.f};    // this grab's turn, the detach in it
    float     share{0.f};       // the pose's share this frame, 0..1 (eased)
    float     backFrom{0.f};    // the share the way back started from
    bool      sawFlight{false}; // the server had its object flying
    bool      detached{false};  // it began on a gun's grip
    float     palmOff{0.f};     // the last pose's palm off the way to its object, degrees (vr_flat_fg_report)
    bool      backFirst{false}; // Phase::Back's first frame is next (gripTakesBack's `starting`)
    bool      sent{true};       // it is asked for at the turn's end (E); false: the game sent it already (H's take)
    bool      reaches{false};   // H's: the hand goes to the thing and takes it there (reachPoint)
    int       fromEnt{0};       // the thing `from` is of (noteTarget), 0: none
    bool      foe{false};       // H's: a living enemy; held, the hand stays where in the view it took hold (foeHold)
    double    foeAt{0.0};       // ... when it took hold, 0: not yet
    glm::vec3 foeInView{0.f};   // ... and where that is: ahead, left, up of the eyes
    int       watch{0};         // H's thing (watchThing), 0: none
    glm::vec3 lay{0.f};         // ... where it lay
    glm::vec3 place{0.f};       // ... its origin and turn as drawn last before the hand had it (lay())
    glm::quat placeRot{1.f, 0.f, 0.f, 0.f};
    bool      placed{false};
    double    hadAt{0.0};     // ... when the hand had it
    float     movedMost{0.f}; // ... how far it moved before that, units
    float     seenMost{0.f};  // ... degrees, as seen
    glm::vec3 from{0.f};      // where that lies, or set off from: what the palm turns to all the flight long
};

#ifndef QVR_NO_TESTS
struct TorchNailTest
{
    int            seat{-1};
    int            step{-1}; // -1 not running
    int            frames{0};
    testkit::Tally tally;
    int            torch{0};          // the torch's client entity
    int            lava{0}, plain{0}; // nails seen in flight, frames summed (a lava nail: progs/lspike.mdl)
    float          onShare{-1.f};     // the lava share with the pose on
    bool           shots{false};
    float          was{1.f}; // vr_flat_torchnail before the test
    int            wid{0};   // the nail weapon the right hand is given once the torch is taken (0: the scene's nailgun)
    int            touched{0}; // frames the held flame touched you (walltorch::flameOnYou: vr_burn_self / vr_burn_drop)

    void next()
    {
        ++step;
        frames = lava = plain = 0;
    }
};
#endif

struct GrabState
{
#ifndef QVR_NO_TESTS
    TorchNailTest torchTest;
#endif
    Grab          grab[2];
    float         carry[2]{0.f, 0.f};    // the carry pose's share, before its ease
    float         bulk[2]{0.f, 0.f};     // the big thing's pose's share, before its ease
    flatbulk::Fit fit[2];                // and where that has the hand
    glm::vec3     fitWas[2]{};           // the thing's place in the hand the frame before
    float         fitStill[2]{0.f, 0.f}; // and for how long it has been there: worked out once it is at rest
    float upright[2]{0.f, 0.f}; // a held torch's turn flame up, its share before its ease (vr_flat_torch_upright)
    float torchOff[2]{-1.f, -1.f}; // that torch's stick off upright as drawn, degrees, after the turn (-1: no torch; vr_flat_fg_report)
    float torchNail[2]{0.f, 0.f}; // a lit torch's turn to the other hand's nail weapon's muzzle, its share before its ease (vr_flat_torchnail)
    float torchNailMiss[2]{-1.f, -1.f}; // the flame's point (the game's) off the shot's line after it, units (-1: not posed)
    double        lastTime{-1e9};
    int           presses{0}, sent{0}, refused{0}, doubled{0};
    flathand::Why pickWhy{flathand::Why::None}; // why the last grab's hand was the one (flathand2)
    // The off hand as drawn, off the main hand as drawn (view::drawnHandPose), last frame, and its most in a frame
    // since the last vr_flat_fg_report: a hand that jumps off a two-handed grip shows here (vr_flatitems_test 9).
    glm::vec3 drawnRel{0.f};
    bool      drawnKnown{false};
    float     drawnStep{0.f};
    // The same for the hand the game has (hands::current: the pose sent, the shove's and the grips' places), off the head.
    glm::vec3 gameRel{0.f};
    bool      gameKnown{false};
    // How far the left-hand side's hand is right of the other as drawn, across the view (units; > 0: the wrists cross):
    // now, and the most since the last vr_flat_fg_report (handgrab_test.py).
    float crossNow{-1e9f};
    float crossMost{-1e9f};
    float gameStep{0.f};
};

// splitscreen (SPLITSCREEN.md, phase 4a): the current seat's (seat::Part::FlatGrab)
[[nodiscard]] GrabState& gs()
{
    return seat::part<GrabState>(seat::current(), seat::Part::FlatGrab);
}

[[nodiscard]] const char* handName(int h)
{
    return h == HAND_MAIN ? "main" : "off";
}

[[nodiscard]] const char* phaseName(Phase p)
{
    switch (p)
    {
        case Phase::Turn:
            return "turning";
        case Phase::Pull:
            return "pulling";
        case Phase::Back:
            return "back";
        default:
            return "idle";
    }
}

[[nodiscard]] bool flying(int h)
{
    int       ent = 0, state = 0;
    glm::vec3 at{0.f};
    return fgfx::handTarget(h, ent, state, at) && state == 3;
}

// H's hand on its way to a thing (QC VR_FlatGrab_StartReach).
[[nodiscard]] bool reaching(int h)
{
    int       ent = 0;
    glm::vec3 at{0.f};
    return fgfx::reachTarget(h, ent, at);
}

// H's hand holds the living enemy it reached for, standing or (a limb grab's) as a ragdoll.
[[nodiscard]] bool foeHeld(int h)
{
    return gs().grab[h].foe && !reaching(h) && (foegrab::holding(h) || flatgrenade::grabHas(h));
}

[[nodiscard]] bool torchIn(int h); // (below)

// Whether hand `h` can take E's grab now: empty (as the game's VRIsHandEmpty: no weapon, nothing carried), not holding
// the torch, not on a grab of its own, and nothing still flying to it.
[[nodiscard]] bool canTake(int h)
{
    const Phase p = gs().grab[h].phase;
    return held::handEmpty(h) && !flashlight::holds(h) && !lighter::held(h) && (p == Phase::Idle || p == Phase::Back) &&
           !flying(h) && !reaching(h);
}

// Whether `h` is on, or going to, a held gun's two-handed grip (the grip itself, the ironsight's or the stance's).
[[nodiscard]] bool onGrip(int h)
{
    return twohand::drawnHelping(h) || flatsight::adsHelper(h) || flatsight::lookShare(h) > 0.01f;
}

void send(int h)
{
    Grab& g     = gs().grab[h];
    g.phase     = Phase::Pull;
    g.at        = vr_gametime;
    g.sawFlight = false;
    gs().sent++;
    Cbuf_InsertText(h == HAND_OFF ? "impulse 50\n" : "impulse 51\n"); // QC weapons.qc: VR_Forcegrab_FlatGrab with that hand
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatfgrab: %s hand: palm out, grab sent\n", handName(h));
    }
}

// Where the hand's thing lies (aimed at), or lay as it set off, for its palm (flatgrab). Flying, the palm followed it in, and
// at the catch, a hand's breadth off, that way was any way: the same rock from the same place was held differently each time.
void noteTarget(int h)
{
    Grab&     g   = gs().grab[h];
    int       ent = 0, state = 0;
    glm::vec3 at{0.f};
    if (fgfx::reachTarget(h, ent, at))
    {
        g.from    = at;
        g.fromEnt = ent;
        return;
    }
    if (!fgfx::handTarget(h, ent, state, at))
    {
        g.fromEnt = g.phase == Phase::Idle ? 0 : g.fromEnt; // (caught: kept as the pose eases back)
        return;
    }
    if (state != 3)
    {
        g.from = at;
    }
    else if (g.fromEnt != ent)
    {
        // H's, first seen in the air: where either hand's aim had it lying.
        const Grab& other = gs().grab[h == HAND_OFF ? HAND_MAIN : HAND_OFF];
        g.from            = other.fromEnt == ent ? other.from : fgfx::setOffFrom(ent);
    }
    g.fromEnt = ent;
}

// The hand begins to turn its palm out, off a gun's grip first where it is on one: to ask for a grab at its end
// (`asks`), or, H's, on its way to the thing it takes (QC VR_FlatGrab_StartReach: there after vr_flat_grab_reach_time).
void startTurn(int h, bool offGrip, bool asks)
{
    Grab& g     = gs().grab[h];
    g.detached  = offGrip;
    g.turnTime  = za::max(0.f, asks ? vr_flat_fg_turn_time.value : vr_flat_grab_reach_time.value) +
                  (offGrip ? za::max(0.f, vr_flat_fg_detach_time.value) : 0.f);
    g.phase     = Phase::Turn;
    g.at        = vr_gametime;
    g.sawFlight = !asks;
    g.sent      = asks;
    g.reaches   = !asks;
    glm::vec3 spot{0.f};
    g.foe   = g.reaches && fgfx::reachSpot(h, spot);
    g.foeAt = 0.0;
    if (g.reaches)
    {
        g.watch  = g.foe ? 0 : g.fromEnt;
        g.lay    = g.watch != 0 ? held::drawnCentre(g.watch) : g.from;
        g.placed = false;
        g.hadAt = g.movedMost = g.seenMost = 0.f;
    }
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatfgrab: %s hand: %s over %.2f s%s\n",
                   handName(h),
                   asks ? "turning its palm out" : "reaching for it (H)",
                   g.turnTime,
                   offGrip ? " (off the gun's grip first)" : "");
    }
}

// The turn's end: the grab asked for, or the flight under way waited for.
void turned(int h)
{
    Grab& g = gs().grab[h];
    g.share = 1.f;
    if (g.sent)
    {
        send(h);
        return;
    }
    g.phase = Phase::Pull;
    g.at    = vr_gametime;
}

// H's thing on its way into the hand: how far it has gone from where it lay as H was pressed, in the world and as the eyes
// see it, by the frame the hand has it (vr_flat_fg_report; handgrab_test.py: it lies still until the fingers close on it).
void watchThing(int h, const hands::State& s)
{
    Grab&            g       = gs().grab[h];
    constexpr double watched = 0.4; // s after the hand has it
    if (g.watch == 0 || (g.hadAt > 0.0 && vr_gametime > g.hadAt + watched))
    {
        g.watch = 0;
        return;
    }
    glm::vec3 handAt{0.f}, handRot{0.f};
    (void)view::drawnHandPose(h, handAt, handRot);
    const glm::vec3 at    = held::drawnCentre(g.watch);
    const bool      had   = held::heldEntity(h) == g.watch;
    const float     moved = glm::distance(at, g.lay);
    const auto      apart = [&](const glm::vec3& a, const glm::vec3& b)
    {
        const float c = glm::dot(glm::normalize(a - s.head), glm::normalize(b - s.head));
        return glm::degrees(za::acos(za::clamp(c, -1.f, 1.f)));
    };
    const float seen = apart(at, g.lay), fromHand = apart(at, handAt);
    if (reaching(h))
    {
        g.placed = fgfx::placeOf(g.watch, g.place, g.placeRot);
    }
    if (had && g.hadAt <= 0.0)
    {
        g.hadAt = vr_gametime;
    }
    if (!had)
    {
        g.movedMost = za::max(g.movedMost, moved);
        g.seenMost  = za::max(g.seenMost, seen);
    }
    if (vr_flatplay_debug.value >= 2.f)
    {
        Con_Printf("flatfgrab: thing %d: %.3f s, moved %.1f units, %.1f deg as seen; %.1f units, %.1f deg off the hand; held %d\n",
                   g.watch,
                   vr_gametime - g.at,
                   moved,
                   seen,
                   glm::distance(at, handAt),
                   fromHand,
                   had ? 1 : 0);
    }
}

void startBack(int h, const char* why)
{
    Grab& g     = gs().grab[h];
    g.phase     = Phase::Back;
    g.at        = vr_gametime;
    g.backFrom  = g.share;
    g.backFirst = true;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatfgrab: %s hand: back to its pose (%s)\n", handName(h), why);
    }
}

void flatfgrabReport_f()
{
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        const Grab& g   = gs().grab[h];
        int         ent = 0, state = 0;
        glm::vec3   at{0.f};
        const bool  known = fgfx::handTarget(h, ent, state, at);
        Con_Printf(
            "flatfgrab: %s hand: %s, share %.2f, open %.2f, carry %.2f, palm off %.1f deg, %s, server %d state %d, "
            "empty %d\n",
            handName(h),
            phaseName(g.phase),
            g.share,
            openShare(h),
            carryShare(h),
            g.palmOff,
            g.detached ? "from the grip" : "free",
            known ? ent : 0,
            known ? state : 0,
            held::handEmpty(h) ? 1 : 0);
        // (Its own short line, the console's width: the tests read it whole.)
        Con_Printf("flatfgrab: %s prop: in fist %d, fist %.2f, torch %d, upright %.2f, off %.1f deg\n",
                   handName(h),
                   flatplay::propInFist(h) ? 1 : 0,
                   flatplay::fistShare(h),
                   torchIn(h) ? 1 : 0,
                   geom::smooth01(gs().upright[h]),
                   gs().torchOff[h]);
        Con_Printf("flatfgrab: %s torch at the nails' muzzle: %.2f, flame off the shot's line %.1f\n",
                   handName(h),
                   geom::smooth01(gs().torchNail[h]),
                   gs().torchNailMiss[h]);
    }
    Con_Printf("flatfgrab: presses %d, sent %d, refused %d (no free hand), second presses on a busy hand %d\n",
               gs().presses,
               gs().sent,
               gs().refused,
               gs().doubled);
    Con_Printf("flatfgrab: the last grab's hand: %s (flathand: held %d)\n",
               flathand::whyName(gs().pickWhy),
               flathand::heldBy(flathand::User::Grab));
    Con_Printf("flatfgrab: drawn off hand: most %.2f units a frame off the main hand since the last report\n",
               gs().drawnStep);
    Con_Printf("flatfgrab: game off hand: most %.2f units a frame off the head since the last report\n", gs().gameStep);
    for (const Grab& g : gs().grab)
    {
        Con_Printf("flatfgrab: %s hand's thing moved %.1f units, %.1f deg as seen, before the hand had it\n",
                   handName(static_cast<int>(&g - gs().grab)),
                   g.movedMost,
                   g.seenMost);
    }
    Con_Printf("flatfgrab: across the view the left hand is %.1f units right of the right one, %.1f at most since the last report\n",
               gs().crossNow,
               gs().crossMost);
    gs().drawnStep = gs().gameStep = 0.f;
    gs().crossMost                 = gs().crossNow;
    // Where the effect starts on each hand (fgfx::palmOrigin), in the hand's frame (forward, left, up), against the
    // palm's middle and the old start (2 units ahead of the hand's point): headset or flat.
    const hands::State& s = hands::current();
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        glm::vec3 f, r, u;
        hands::angleVectors(s.rot[h], f, r, u);
        const auto local = [&](const glm::vec3& p)
        {
            const glm::vec3 d = p - s.pos[h];
            return glm::vec3{glm::dot(d, f), -glm::dot(d, r), glm::dot(d, u)};
        };
        const glm::vec3       palm = local(hands::palmPoint(s, h));
        const glm::vec3       fx   = local(fgfx::palmOrigin(s, h));
        const grip::HandFrame hf   = grip::handFrame(h, h == HAND_OFF, true);
        Con_Printf(
            "flatfgrab: %s hand fx start (fwd left up) %.2f %.2f %.2f; palm middle %.2f %.2f %.2f (known %d, measured %d, "
            "normal %.2f %.2f %.2f); old start 2 0 0\n",
            handName(h),
            fx.x,
            fx.y,
            fx.z,
            palm.x,
            palm.y,
            palm.z,
            s.palmValid[h] ? 1 : 0,
            hf.measured ? 1 : 0,
            hf.palmNormal.x,
            hf.palmNormal.y,
            hf.palmNormal.z);
    }
}

void press_f()
{
    press();
}

// The pose's turn: hand axes (world: forward, left, up as columns) with its palm's normal along `palm` and its fingers
// along `fingers` (both unit, at right angles), for hand `h` as its jointed model is drawn (grip::handFrame: its palm's
// way in the hand's frame).
[[nodiscard]] glm::mat3 palmAxesOf(int h, const glm::vec3& palm, const glm::vec3& fingers)
{
    const grip::HandFrame f = grip::handFrame(h, h == HAND_OFF, true);
    glm::vec3             p = glm::length(f.palmNormal) > 1e-3f ? glm::normalize(f.palmNormal)
                                                                : glm::vec3{0.f, h == HAND_OFF ? -1.f : 1.f, 0.f};
    glm::vec3 x = glm::vec3{1.f, 0.f, 0.f} - p * p.x; // the fingers' way in the hand: its forward, off the palm's normal
    if (glm::length(x) < 1e-3f)
    {
        x = glm::vec3{0.f, 0.f, 1.f} - p * p.z;
    }
    x = glm::normalize(x);
    const glm::mat3 local{p, x, glm::cross(p, x)};
    const glm::mat3 world{palm, fingers, glm::cross(palm, fingers)};
    return world * glm::transpose(local);
}

// `s.pos[h]` / `s.rot[h]` moved `share` of the way to `pos` and the axes `axes`.
void blendTo(hands::State& s, int h, const glm::vec3& pos, const glm::mat3& axes, float share)
{
    glm::vec3 f, r, u;
    hands::angleVectors(s.rot[h], f, r, u);
    const glm::quat from = glm::quat_cast(glm::mat3{f, -r, u});
    const glm::quat to   = glm::quat_cast(axes);
    const glm::mat3 m    = glm::mat3_cast(glm::slerp(from, to, share));
    s.pos[h] += (pos - s.pos[h]) * share;
    s.rot[h] = hands::anglesFromVectors(m[0], m[2]);
}

// The frame the flat hands are placed in (the view's yaw and roll, its pitch held to vr_flat_pose_pitch: poseHands').
void placeFrame(const glm::vec3& aim, glm::vec3& fwd, glm::vec3& right, glm::vec3& up)
{
    const float posePitch = za::clamp(vr_flat_pose_pitch.value, 0.f, 90.f);
    hands::angleVectors(glm::vec3{za::clamp(aim.x, -posePitch, posePitch), aim.y, aim.z}, fwd, right, up);
}

// Where H's hand takes hold of the thing at `at`: its palm (facing along `palm`) on the thing's near side, the body
// leaning after the arm to a thing at the feet (vr_flat_grab_reach_lean); past that too, as far along the line from the
// eyes to it as they go, so the hand is over it as you see it.
[[nodiscard]] glm::vec3 reachPoint(const hands::State& s,
                                   const glm::vec3&    shoulder,
                                   float               span,
                                   const glm::vec3&    at,
                                   const glm::vec3&    palm)
{
    constexpr float palmGap = 2.f; // units from the thing's middle back to the hand
    const glm::vec3 want    = at - palm * palmGap;
    if (glm::distance(want, shoulder) <= span)
    {
        return want;
    }
    const glm::vec3 way  = glm::normalize(at - s.head);
    const glm::vec3 off  = s.head - shoulder;
    const float     b    = glm::dot(off, way);
    const float     disc = b * b - glm::dot(off, off) + span * span;
    return disc > 0.f ? s.head + way * (-b + za::sqrt(disc)) : shoulder + glm::normalize(at - shoulder) * span;
}

void grabPose(hands::State& s, int h, const glm::vec3& aim)
{
    Grab&       g = gs().grab[h];
    const float k = geom::smooth01(g.share);
    if (k <= 0.f)
    {
        return;
    }
    glm::vec3 fwd, right, up;
    placeFrame(aim, fwd, right, up);
    const float     side     = h == HAND_OFF ? -1.f : 1.f;
    const float     span     = flatplay::armReach();
    const glm::vec3 shoulder = flatplay::shoulderOf(s, h) + flatplay::eyeNudge(aim);
    const glm::vec3 pos = shoulder +
                          (fwd * flatplay::poseNum(vr_flat_fg_fwd) + right * (side * flatplay::poseNum(vr_flat_fg_out)) -
                           up * flatplay::poseNum(vr_flat_fg_down)) *
                              span;

    // What it turns to: its object as the server has it (aimed at, or flying to it), else the crosshair's point far out.
    glm::vec3 org, dir;
    flatplay::crosshairRay(s, aim, org, dir);
    glm::vec3 at = org + dir * farAim;
    if (g.fromEnt != 0)
    {
        at = g.from;
    }
    glm::vec3 viewFwd, viewRight, viewUp;
    hands::angleVectors(aim, viewFwd, viewRight, viewUp);
    if (g.foe && g.phase == Phase::Pull)
    {
        // An enemy in the hand: the hand goes with the view and the body, so the mouse and the steps pull and push it.
        const glm::mat3 view{viewFwd, -viewRight, viewUp};
        if (g.foeAt <= 0.0 && foeHeld(h))
        {
            g.foeAt     = vr_gametime;
            g.foeInView = glm::transpose(view) * (at - s.head);
        }
        if (g.foeAt > 0.0)
        {
            at = g.from = s.head + view * g.foeInView;
        }
    }
    glm::vec3 toward     = at - pos;
    toward               = glm::length(toward) > 1e-3f ? glm::normalize(toward) : viewFwd;
    const float aimShare = za::clamp(vr_flat_fg_palm_aim.value, 0.f, 1.f);
    glm::vec3   palm     = viewFwd + (toward - viewFwd) * aimShare;
    palm                 = glm::length(palm) > 1e-3f ? glm::normalize(palm) : viewFwd;

    // The fingers up (the world's up off the palm's normal; looking straight up or down, the view's up), turned out about it.
    glm::vec3 fingers = glm::vec3{0.f, 0.f, 1.f} - palm * palm.z;
    if (glm::length(fingers) < 0.2f)
    {
        fingers = viewUp - palm * glm::dot(viewUp, palm);
    }
    fingers          = glm::normalize(fingers);
    const float tilt = glm::radians(za::clamp(vr_flat_fg_finger_tilt.value, -90.f, 90.f)) * side;
    fingers          = glm::normalize(glm::angleAxis(-tilt, palm) * fingers);

    // (H's: turned as a force grab's hand, the hold the same; its place on the thing.)
    const glm::mat3 axes = palmAxesOf(h, palm, fingers);
    const float     lean = za::max(0.f, vr_flat_grab_reach_lean.value) * units::metresToUnits();
    const glm::vec3 to   = g.reaches && g.fromEnt != 0 ? reachPoint(s, shoulder, span + lean, g.from, palm) : pos;
    blendTo(s, h, to, axes, k);
    g.palmOff = glm::degrees(za::acos(za::clamp(glm::dot(palm, toward), -1.f, 1.f)));
}

void carryPose(hands::State& s, int h, const glm::vec3& aim)
{
    const float k = carryShare(h);
    if (k <= 0.f)
    {
        return;
    }
    glm::vec3 fwd, right, up;
    placeFrame(aim, fwd, right, up);
    const float     side      = h == HAND_OFF ? -1.f : 1.f;
    const float     span      = flatplay::armReach();
    const glm::vec3 shoulder  = flatplay::shoulderOf(s, h) + flatplay::eyeNudge(aim);
    const glm::vec3 pos       = shoulder + (fwd * flatplay::poseNum(vr_flat_carry_fwd) +
                                            right * (side * flatplay::poseNum(vr_flat_carry_out)) -
                                            up * flatplay::poseNum(vr_flat_carry_down)) *
                                               span;
    const float     posePitch = za::clamp(vr_flat_pose_pitch.value, 0.f, 90.f);
    const glm::vec3 rot{za::clamp(aim.x, -posePitch, posePitch) + za::clamp(vr_flat_carry_pitch.value, -90.f, 90.f),
                        aim.y + side * za::clamp(vr_flat_carry_yaw.value, -90.f, 90.f),
                        aim.z + side * za::clamp(vr_flat_carry_roll.value, -180.f, 180.f)};
    glm::vec3       f, r, u;
    hands::angleVectors(rot, f, r, u);
    blendTo(s, h, pos, glm::mat3{f, -r, u}, k);
}

// The wall torch (our stick, vr_walltorch.cpp) drawn in `h` alone.
[[nodiscard]] bool torchIn(int h)
{
    const int ent = held::heldEntity(h);
    return ent > 0 && ent < cl.num_entities && held::heldEntity(1 - h) != ent && walltorch::isStick(cl_entities[ent]);
}

// Keep bulky body parts low and out of the middle of the view (flatbulk).
[[nodiscard]] bool bulky(int h, float dt)
{
    glm::vec3 origin{0.f}, other{0.f};
    glm::mat3 axes{1.f};
    bool      both = false;
    if (!flatplay::propInFist(h) || torchIn(h) || lighter::busy(h))
    {
        return false;
    }
    flatbulk::Fit&      fit = gs().fit[h];
    const int           ent = held::placeInHand(h, origin, axes, both, other);
    const hands::State& s   = hands::current();
    if (ent == 0 || both || !s.valid)
    {
        return ent == 0 && fit.on && fit.ent == held::heldEntity(h);
    }
    const glm::vec2 lens = flatbulk::viewLens();
    if (lens.x <= 0.f || lens.y <= 0.f)
        return false;
    const bool still = glm::distance(gs().fitWas[h], origin) < 0.02f;
    gs().fitStill[h] = still ? gs().fitStill[h] + dt : 0.f;
    gs().fitWas[h]   = origin;
    held::DrawnAs shape;
    if (gs().fitStill[h] < 0.05f || !held::drawnAs(ent, shape))
        return fit.on && fit.ent == ent;

    // Only heads, gibs and severed limbs need the low pose. An ordinary prop's outline can brush
    // the middle of the view as the shoulders move, flipping even a brick in and out of that pose.
    if (!shape.model || (!modelmeta::get(shape.model).fleshPiece && !ZA_STRSTR(shape.model->name, limbmodel::suffix)))
        return false;

    const glm::vec3 off = flatplay::shoulderOf(s, h) - s.head;
    glm::vec3       fwd, right, up;
    hands::angleVectors({0.f, s.headAngles.y, 0.f}, fwd, right, up);
    const glm::vec3 shoulder{glm::dot(off, fwd), -glm::dot(off, right), glm::dot(off, up)};
    const auto      options = flatbulk::settings();
    if (flatbulk::fits(fit, ent, origin, axes, lens, shape, options, shoulder))
        return fit.on;

    held::Outline outer, inHand;
    held::outerPoints(shape, outer, inHand);
    // Keep the previous target while its weight fades if the new fit is inactive.
    fit.shape    = shape;
    fit.options  = options;
    fit.shoulder = shoulder;
    fit.ent      = ent;
    fit.origin   = origin;
    fit.turn     = axes;
    fit.lens     = lens;
    flatbulk::solve(fit, outer, inHand, h == HAND_OFF ? -1.f : 1.f);
    return fit.on;
}

void bulkPose(hands::State& s, int h, const glm::vec3& aim)
{
    const float k = geom::smooth01(gs().bulk[h]);
    if (k <= 0.f)
    {
        return;
    }
    const flatbulk::Fit& fit = gs().fit[h];
    glm::vec3            fwd, right, up;
    hands::angleVectors(aim, fwd, right, up);
    const glm::mat3 view{fwd, -right, up};
    blendTo(s, h, s.head + flatplay::eyeNudge(aim) + view * fit.at, view * fit.axes, k);
}

// A torch held in one hand turned flame up (vr_flat_torch_upright; his note 2026-11-10: flatscreen only): the hand
// turned the short way round until the stick it holds (its place in the hand: held::placeInHand; the stick's +x is its
// head, QC VR_WallTorch_Take) stands upright, by the eased share. The hand's own turn is what the game places the torch
// from, so the torch turns with it. gs.torchOff: how far off upright the stick is after it (vr_flat_fg_report, the
// tests).
void uprightPose(hands::State& s, int h)
{
    gs().torchOff[h] = -1.f;
    glm::vec3 origin{0.f}, other{0.f};
    glm::mat3 axes{1.f};
    bool      both = false;
    if (!torchIn(h) || held::placeInHand(h, origin, axes, both, other) == 0 || both)
    {
        return;
    }
    const glm::mat3 hand  = held::axesFromAngles(&s.rot[h].x, true);
    const glm::vec3 stick = glm::normalize(hand * axes[0]);
    const glm::vec3 up{0.f, 0.f, 1.f};
    const float     k   = geom::smooth01(gs().upright[h]);
    glm::vec3       now = stick;
    if (k > 0.f)
    {
        glm::vec3   axis  = glm::cross(stick, up);
        const float angle = za::acos(za::clamp(glm::dot(stick, up), -1.f, 1.f));
        axis = glm::length(axis) > 1e-4f ? glm::normalize(axis) : hand[0]; // (head straight down: over the hand's forward)
        const glm::quat turn = glm::angleAxis(angle * k, axis);
        const glm::mat3 m    = glm::mat3_cast(turn) * hand;
        s.rot[h]             = hands::anglesFromVectors(glm::normalize(m[0]), glm::normalize(m[2]));
        now                  = glm::normalize(glm::mat3_cast(turn) * stick);

        // At steep pitch the wrist follows the chest and can carry the flame back through the head.
        // Set the clearance on the hot end in the level frame. Move the actual grip with it so the
        // server and the drawn flame agree. The nail pose below can still reach the opposite muzzle.
        glm::vec3 forward, right, vertical;
        hands::angleVectors({0.f, s.headAngles.y, 0.f}, forward, right, vertical);
        const glm::vec3 out   = h == HAND_OFF ? -right : right;
        const glm::vec3 head  = s.pos[h] - s.head + m * origin + now * walltorch::stickHeadX;
        const float     scale = units::metresToUnits() * units::bodyScale();
        s.pos[h] += k * (out * za::max(0.f, 0.34f * scale - glm::dot(head, out)) +
                         forward * za::max(0.f, 0.36f * scale - glm::dot(head, forward)));
    }
    gs().torchOff[h] = glm::degrees(za::acos(za::clamp(glm::dot(now, up), -1.f, 1.f)));
}

// Whether hand `h` holds a weapon that shoots nails (the nailgun, the super nailgun, the nail pistol): its nails
// through a torch's flame come out lava nails (the game's VR_Burn_NailCheck, the same in VR and flat).
[[nodiscard]] bool nailGunIn(int h)
{
    const int wid = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2];
    return wid == WID_NAILGUN || wid == WID_SUPER_NAILGUN || wid == WID_NAILPISTOL;
}

// The torch drawn in `h` alone (torchIn), lit (walltorch::fire: a taken torch with fire left).
[[nodiscard]] bool litTorchIn(int h)
{
    glm::vec3 at{0.f};
    float     level = 0.f;
    return torchIn(h) && walltorch::fire(held::heldEntity(h), at, level) && level > 0.f;
}

// Where the game burns nails at a torch: its head and this far up (QC VR_Burn_NailCheck: VR_WallTorch_Head + '0 0 8').
constexpr float flameUp = 8.f;

// A lit torch in hand `h` and a nail weapon in the other (vr_flat_torchnail; his words 2026-12-01: "the hand holding the
// torch tilts it towards the weapon and puts the fire near the muzzle"): the hand turned the short way round until the stick
// leans in over the gun (vr_flat_torchnail_tilt in from the gun's up, _lean forward along the shot) and moved so the point
// the game burns nails at sits by the muzzle (vr_flat_torchnail_fwd along the shot, _out to the torch's side, _up), by
// the eased share. The game places the torch from the hand, so the nails fired go through its flame and VR's own
// conversion makes them lava nails (VR_Burn_NailCheck): nothing flat-only on the game's side.
// gs.torchNailMiss: how far that point is off the shot's line after it (vr_flat_fg_report, the test).
void torchNailPose(hands::State& s, int h)
{
    gs().torchNailMiss[h] = -1.f;
    const float k         = geom::smooth01(gs().torchNail[h]);
    const int   o         = 1 - h;
    glm::vec3   origin{0.f}, other{0.f}, tip{0.f};
    glm::mat3   axes{1.f};
    bool        both = false;
    if (k <= 0.f || !torchIn(h) || held::placeInHand(h, origin, axes, both, other) == 0 || both ||
        !flatsight::muzzleInHand(o, tip))
    {
        return;
    }
    glm::vec3 f, r, u;
    hands::angleVectors(s.rot[o], f, r, u);
    const glm::vec3 muzzle = s.pos[o] + f * tip.x + r * tip.y + u * tip.z;
    const glm::vec3 shot = glm::normalize(hands::forward(weapons::shotAngles(s.rot[o], flatplay::heldIn(o), o == HAND_OFF)));
    glm::vec3 right       = r - shot * glm::dot(r, shot);
    right                 = glm::length(right) > 1e-3f ? glm::normalize(right) : r;
    const glm::vec3 gunUp = glm::normalize(glm::cross(right, shot));
    const glm::vec3 out   = right * (h == HAND_OFF ? -1.f : 1.f); // to the torch's side
    const glm::vec3 flame = muzzle + shot * za::clamp(vr_flat_torchnail_fwd.value, -32.f, 48.f) +
                            out * za::clamp(vr_flat_torchnail_out.value, -32.f, 32.f) +
                            gunUp * za::clamp(vr_flat_torchnail_up.value, -32.f, 32.f);
    const float     tilt  = glm::radians(za::clamp(vr_flat_torchnail_tilt.value, -90.f, 90.f));
    const float     lean  = glm::radians(za::clamp(vr_flat_torchnail_lean.value, -90.f, 90.f));
    const glm::vec3 want  = glm::normalize(
        (gunUp * za::cos(tilt) - out * za::sin(tilt)) * za::cos(lean) + shot * za::sin(lean));

    const glm::mat3 hand  = held::axesFromAngles(&s.rot[h].x, true);
    const glm::vec3 stick = glm::normalize(hand * axes[0]);
    glm::vec3       axis  = glm::cross(stick, want);
    const float     angle = za::acos(za::clamp(glm::dot(stick, want), -1.f, 1.f));
    axis = glm::length(axis) > 1e-4f ? glm::normalize(axis) : hand[2]; // (the stick the other way: over the hand's up)
    const glm::mat3 m          = glm::mat3_cast(glm::angleAxis(angle, axis)) * hand;
    const glm::vec3 headInHand = origin + axes * glm::vec3{walltorch::stickHeadX, 0.f, 0.f};
    const glm::vec3 pos        = flame - glm::vec3{0.f, 0.f, flameUp} - m * headInHand;
    blendTo(s, h, pos, glm::mat3{glm::normalize(m[0]), glm::normalize(m[1]), glm::normalize(m[2])}, k);

    const glm::vec3 at = s.pos[h] + held::axesFromAngles(&s.rot[h].x, true) * headInHand + glm::vec3{0.f, 0.f, flameUp};
    const glm::vec3 d  = at - muzzle;
    gs().torchNailMiss[h] = glm::length(d - shot * za::max(0.f, glm::dot(d, shot)));
}

#ifndef QVR_NO_TESTS
// vr_flat_torchnail_test (flat-screen; the torchnail scene: vrtesthall, the nailgun in the right hand, a wall torch
// ahead): the torch taken by E into the left hand, held at the muzzle (the pose eased in, the flame's point on the
// shot's line), the nailgun fired a second: its nails come out lava nails; then vr_flat_torchnail 0, the torch back up,
// fired again: far fewer. A screenshot of each (his review: the torch at the muzzle, then as before).
// `vr_flat_torchnail_test <wid>`: that nail weapon put in the right hand once the torch is taken (7 the super nailgun,
// 29 the nail pistol). Add "shots" after the weapon id for pictures during the walking pitch sweep.
// Each wait is on its condition, at most `testGiveUp` frames (a FAIL "timed out"). Ends
// "flat_torchnail_test: N passed, M failed".
constexpr int testGiveUp = 600;
constexpr int fireFrames = 72;

// The nails in flight this frame (the client's entities drawn this frame), lava and plain.
void countNails(TorchNailTest& t, const SeatCtx& ctx)
{
    for (int i = 1; i < ctx.client().num_entities; i++)
    {
        const entity_t& e = ctx.entities()[i];
        if (e.model == nullptr)
        {
            continue;
        }
        const char* n = e.model->name;
        if (!q_strcasecmp(n, "progs/lspike.mdl"))
        {
            t.lava++;
        }
        else if (!q_strcasecmp(n, "progs/spike.mdl") || !q_strcasecmp(n, "progs/s_spike.mdl"))
        {
            t.plain++;
        }
    }
}

void tnLookAt(int seat, const glm::vec3& at)
{
    const glm::vec3 d = at - hands::current().head;
    if (glm::length(d) < 1e-3f)
    {
        return;
    }
    const glm::vec3 fwd  = glm::normalize(d);
    glm::vec3       side = glm::cross(fwd, glm::vec3{0.f, 0.f, 1.f});
    side                 = glm::length(side) > 1e-3f ? glm::normalize(side) : glm::vec3{0.f, -1.f, 0.f};
    const glm::vec3 a    = hands::anglesFromVectors(fwd, glm::cross(side, fwd));
    seatobs::aim(seat, a.y, a.x);
}

void tnStep(const SeatCtx& ctx)
{
    TorchNailTest& t = gs().torchTest;
    t.frames++;
    const auto check = [&](bool ok, const char* what)
    {
        // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: a [&] capture/reference seen as unset
        if (t.tally.check(ok, "flat_torchnail_test", what))
        {
            Con_Printf("flat_torchnail_test: PASS %s\n", what);
        }
    };
    const auto timedOut = [&](const char* what)
    {
        // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): analyzer: a [&] capture/reference seen as unset
        if (t.frames < testGiveUp)
        {
            return false;
        }
        check(false, va("timed out: %s", what));
        t.step = 99;
        return true;
    };
    switch (t.step)
    {
        case 0: // the scene placed: the nailgun in the right hand, the torch ahead
        {
            t.torch = 0;
            for (int i = 1; i < ctx.client().num_entities && t.torch == 0; i++)
            {
                if (ctx.entities()[i].model != nullptr && walltorch::isStick(ctx.entities()[i]))
                {
                    t.torch = i;
                }
            }
            if (flatplay::active() && nailGunIn(HAND_MAIN) && t.torch != 0)
            {
                check(true, "the scene: the nailgun in the right hand, a wall torch ahead");
                tnLookAt(t.seat, geom::vec(ctx.entities()[t.torch].origin));
                t.next();
            }
            else
            {
                (void)timedOut("the scene (vr_scenario torchnail; -flatscreenmode)");
            }
            break;
        }
        case 1: // looking at it (a few frames for the server to have the aim), E
            tnLookAt(t.seat, geom::vec(ctx.entities()[t.torch].origin));
            if (t.frames == 4)
            {
                Cbuf_AddText("vr_flat_fg_press\n");
            }
            if (t.frames > 4 && litTorchIn(HAND_OFF))
            {
                check(true, "E took the lit torch into the left hand");
                seatobs::aim(t.seat, ctx.client().viewangles[YAW], 0.f);
                if (t.wid != 0)
                {
                    Cbuf_AddText(va("vr_test_give_wid %d; impulse 149\n", t.wid));
                }
                t.next();
            }
            else
            {
                (void)timedOut("the torch in the left hand");
            }
            break;
        case 2: // the pose eased in
            if ((t.wid == 0 || ctx.client().stats[protocol::STAT_QVR_WEAPON] == t.wid) &&
                geom::smooth01(gs().torchNail[HAND_OFF]) >= 1.f && gs().torchNailMiss[HAND_OFF] >= 0.f)
            {
                const float expected = glm::length(glm::vec2{vr_flat_torchnail_out.value, vr_flat_torchnail_up.value});
                const float miss     = gs().torchNailMiss[HAND_OFF];
                check(miss <= vr_burn_nail_reach.value && za::fabs(miss - expected) < 0.5f,
                      va("flame within ignition reach at the configured offset (%.2f units, expected %.2f)", miss, expected));
                Cbuf_AddText("vr_flat_fg_report\nscreenshot\n+attack\n"); // (his review: the torch at the muzzle)
                t.next();
            }
            else
            {
                (void)timedOut("the torch at the muzzle");
            }
            break;
        case 3: // fired a second (counted frames), the pose on
        case 5: // ... and off
            countNails(t, ctx);
            if (t.step == 3)
            {
                t.touched += walltorch::contact(t.torch, HAND_OFF).parts != 0 ? 1 : 0;
            }
            if (t.frames >= fireFrames)
            {
                Cbuf_AddText("-attack\n");
                const int   all   = t.lava + t.plain;
                const float share = all > 0 ? static_cast<float>(t.lava) / static_cast<float>(all) : 0.f;
                Con_Printf("flat_torchnail_test: torch at the muzzle %s: %d lava, %d plain nail-frames (%.0f%% lava)\n",
                           t.step == 3 ? "on" : "off",
                           t.lava,
                           t.plain,
                           share * 100.f);
                if (t.step == 3)
                {
                    check(all > 0 && share >= 0.8f,
                          va("with the torch at the muzzle the nails come out lava nails (%.0f%%)", share * 100.f));
                    t.onShare = share;
                    check(t.touched == 0, va("the flame at the muzzle never touches you (%d frames)", t.touched));
                    Cbuf_AddText("tune vr_flat_torchnail 0\n");
                }
                else
                {
                    check(all > 0 && share < t.onShare - 0.5f,
                          va("with vr_flat_torchnail 0 far fewer (%.0f%% against %.0f%%)", share * 100.f, t.onShare * 100.f));
                }
                t.next();
            }
            break;
        case 4: // the pose eased out, the nails gone
            countNails(t, ctx);
            if (gs().torchNail[HAND_OFF] <= 0.f && t.lava + t.plain == 0)
            {
                Cbuf_AddText("screenshot\n+attack\n"); // (his review: the torch as before)
                t.next();
            }
            else
            {
                t.lava = t.plain = 0;
                (void)timedOut("the torch back from the muzzle");
            }
            break;
        case 6: // upright, then the nail pose. Hold each extreme long enough for an actual self-burn.
        case 7:
        {
            if (t.frames == 1)
                t.touched = 0;
            const int   f     = t.frames;
            const float pitch = f <= 108   ? za::min(90.f, 2.f * f)
                                : f <= 260 ? za::max(-90.f, 90.f - 2.f * (f - 108))
                                           : za::min(0.f, -90.f + 2.f * (f - 260));
            seatobs::aim(t.seat, ctx.client().viewangles[YAW], flatplay::pitchClamp(pitch));
            if (f == 117 || f == 155)
                Cbuf_AddText(f == 117 ? "+forward\n" : "-forward\n");
            const auto touch = walltorch::contact(t.torch, HAND_OFF);
            t.touched += touch.parts != 0 ? 1 : 0;
            if (t.shots && (f == 70 || f == 145 || f == 230))
                Cbuf_AddText("screenshot\n");
            if (touch.parts && t.touched == 1)
                Con_Printf("flat_torchnail_test: first contact at pitch %.1f (parts %u)\n",
                           ctx.client().viewangles[PITCH],
                           touch.parts);
            if (f == 310)
            {
                check(litTorchIn(HAND_OFF) && t.touched == 0,
                      va("looking down and up, %s: %d frames of body contact",
                         t.step == 6 ? "upright" : "at muzzle",
                         t.touched));
                if (t.step == 6)
                    Cbuf_AddText("tune vr_flat_torchnail 1\n");
                t.next();
            }
            break;
        }
        default:
            Cbuf_AddText(va("-attack\ntune vr_flat_torchnail %g\n", t.was));
            t.tally.verdict("flat_torchnail_test");
            t.step = -1;
            break;
    }
}

void torchNailTest_f()
{
    auto& tnTest = gs().torchTest;
    tnTest       = TorchNailTest{};
    tnTest.step  = 0;
    tnTest.seat  = Cmd_LocalSeat();
    tnTest.was   = vr_flat_torchnail.value;
    tnTest.shots = Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "shots");
    tnTest.wid   = Cmd_Argc() >= 2 ? Q_atoi(Cmd_Argv(1)) : 0; // (7 the super nailgun, 29 the nail pistol)
    Cbuf_AddText("tune vr_flat_torchnail 1\n");
    Con_Printf("flat_torchnail_test: started\n");
}
#endif

} // namespace

void init()
{
    Cmd_AddCommand("vr_flat_bulk_test",
                   ([]
    {
        testkit::Tally t;
        flatbulk::Fit  f;
        f.options          = flatbulk::settings();
        f.lens             = {1.f, 1.f};
        f.ent              = 1;
        f.on               = true;
        f.at               = glm::vec3{16.f, 4.f, -8.f};
        const auto matches = [&](const held::DrawnAs& d, const flatbulk::Settings& opt)
        { return flatbulk::fits(f, 1, f.origin, f.turn, f.lens, d, opt, f.shoulder); };
        t.check(matches(f.shape, f.options), "flat_bulk", "stable hold");
        auto d = f.shape;
        d.size *= 2.f;
        t.check(!matches(d, f.options), "flat_bulk", "scale changed");
        d = f.shape;
        ++d.frame;
        t.check(!matches(d, f.options), "flat_bulk", "held part changed");
        auto opt = f.options;
        opt.reach += 1.f;
        t.check(!matches(f.shape, opt), "flat_bulk", "arm reach changed");
        const auto    last = f.at;
        held::Outline points;
        points.pushBack(glm::vec3{0.f});
        flatbulk::solve(f, points, points, 1.f);
        t.check(!f.on && f.at == last, "flat_bulk", "inactive fit retains fade target");
        points.clear();
        for (int i = 0; i < 8; ++i)
            points.pushBack({i & 1 ? 36.f : -36.f, i & 2 ? 36.f : -36.f, i & 4 ? 36.f : -36.f});
        flatbulk::solve(f, points, points, 1.f);
        const auto first = f.at;
        flatbulk::solve(f, points, points, -1.f);
        flatbulk::solve(f, points, points, 1.f);
        t.check(f.on && f.at == first, "flat_bulk", "cached grid survives changing hands");
        t.verdict("flat_bulk");
    }));
    Cmd_AddCommand("vr_flat_fg_report", flatfgrabReport_f);
    Cmd_AddCommand("vr_flat_fg_press", press_f);
#ifndef QVR_NO_TESTS
    Cmd_AddCommand("vr_flat_torchnail_test", torchNailTest_f);
#endif
}

bool lay(int h, int ent, glm::vec3& pos, glm::quat& rot)
{
    const Grab& g = gs().grab[h];
    if (ent == 0 || g.watch != ent || !g.placed)
    {
        return false;
    }
    pos = g.place;
    rot = g.placeRot;
    return true;
}

bool holdsFoe(int h)
{
    return h >= 0 && h < HAND_COUNT && foeHeld(h);
}

bool layTurn(int h, glm::quat& rot)
{
    constexpr double fresh = 0.4; // s since the hand set out and had its reach's time
    const Grab&      g     = gs().grab[h];
    rot                    = g.placeRot;
    return g.watch != 0 && g.placed && vr_gametime - g.at < fresh;
}

float lean(int h)
{
    const Grab& g = gs().grab[h];
    return flatplay::active() && g.reaches && g.phase != Phase::Idle
               ? geom::smooth01(g.share) * za::max(0.f, vr_flat_grab_reach_lean.value) * units::metresToUnits()
               : 0.f;
}

void press()
{
    if (!flatplay::active())
    {
        return;
    }
    gs().presses++;
    if (vr_flat_fg_pose.value == 0.f)
    {
        // The pose off: the grab at once, the game choosing the hand (as before 2026-11-10; it still takes no second
        // object to a hand that is pulling one).
        gs().sent++;
        Cbuf_InsertText("impulse 46\n");
        return;
    }
    // The main hand when it is free (his note 2026-11-08), else the off hand, else a two-handed grip's hand (it lets go
    // first): flathand's pick (flathand2, his answer 2026-12-05: "Yes, route them"), never a hand pointing at a panel
    // or pressing a button. The game is told it (QC VR_Forcegrab_FlatGrab) so it is the hand turned out.
    const flathand::Pick pick = flathand::available(flathand::User::Grab, flathand::Rules{});
    const int            h    = pick.hand >= 0 && canTake(pick.hand) ? pick.hand : -1;
    if (gs().grab[HAND_MAIN].phase == Phase::Turn || gs().grab[HAND_MAIN].phase == Phase::Pull || flying(HAND_MAIN))
    {
        gs().doubled++; // (a press while the main hand is still on its grab: it goes to the off hand, or nowhere)
    }
    if (h < 0)
    {
        gs().refused++;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatfgrab: no free hand for the grab\n");
        }
        return;
    }
    gs().pickWhy = pick.why;
    startTurn(h, pick.why == flathand::Why::TwoHand || onGrip(h), true);
    if (gs().grab[h].turnTime <= 0.f)
    {
        turned(h);
    }
}

void frame(bool on)
{
    double dt     = gs().lastTime > -1e8 ? vr_gametime - gs().lastTime : 0.0;
    gs().lastTime = vr_gametime;
    dt            = za::clamp(dt, 0.0, 0.1);
    if (!on)
    {
        const GrabState kept = gs();
        gs()                 = GrabState{};
        gs().presses         = kept.presses;
        gs().sent            = kept.sent;
        gs().refused         = kept.refused;
        gs().doubled         = kept.doubled;
        return;
    }
    {
        glm::vec3 offPos, offRot, mainPos, mainRot;
        if (view::drawnHandPose(HAND_OFF, offPos, offRot) && view::drawnHandPose(HAND_MAIN, mainPos, mainRot))
        {
            const glm::vec3 rel = offPos - mainPos;
            gs().drawnStep = gs().drawnKnown ? za::max(gs().drawnStep, glm::distance(rel, gs().drawnRel)) : gs().drawnStep;
            gs().drawnRel          = rel;
            const hands::State& hs = hands::current();
            glm::vec3           fwd, right, up;
            hands::angleVectors(hs.headAngles, fwd, right, up);
            const float swapped = glm::dot(flatplay::shoulderOf(hs, HAND_OFF) - flatplay::shoulderOf(hs, HAND_MAIN), right);
            gs().crossNow   = glm::dot(rel, right) * (swapped > 0.f ? -1.f : 1.f);
            gs().crossMost  = za::max(gs().crossMost, gs().crossNow);
            gs().drawnKnown = true;
        }
        else
        {
            gs().drawnKnown = false;
        }
        const hands::State& hs   = hands::current();
        const glm::vec3     game = hs.pos[HAND_OFF] - hs.head;
        const float         step = gs().gameKnown ? glm::distance(game, gs().gameRel) : 0.f;
        gs().gameStep            = za::max(gs().gameStep, step);
        if (vr_flatplay_debug.value >= 3.f)
        {
            Con_Printf("flatfgrab: frame: off hand moved %.2f (game, off the head), shoving %d\n",
                       step,
                       flatplay::shoving(HAND_OFF) ? 1 : 0);
        }
        gs().gameRel   = game;
        gs().gameKnown = hs.valid;
    }
    const double now = vr_gametime;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        Grab& g = gs().grab[h];
        noteTarget(h);
        watchThing(h, hands::current());
        // H's take is under way to this hand (one of E's is seen by its own steps).
        if ((g.phase == Phase::Idle || g.phase == Phase::Back) && vr_flat_fg_pose.value != 0.f && reaching(h))
        {
            startTurn(h, onGrip(h), false);
        }
        const double t = now - g.at;
        switch (g.phase)
        {
            case Phase::Turn:
            {
                g.share = g.turnTime > 0.f ? za::clamp(static_cast<float>(t / g.turnTime), 0.f, 1.f) : 1.f;
                if (t >= g.turnTime)
                {
                    turned(h);
                }
                break;
            }
            case Phase::Pull:
            {
                g.share        = 1.f;
                const bool fly = flying(h) || reaching(h) || foeHeld(h);
                g.sawFlight    = g.sawFlight || fly;
                if (reaching(h) || foeHeld(h))
                {
                    g.at = now;
                }
                if (g.foe && !fly && g.foeAt <= 0.0 && t <= pullGrace)
                {
                    break; // (there: the game closes the hand on it)
                }
                if (g.sawFlight && !fly)
                {
                    startBack(h, held::handEmpty(h) ? "missed" : "caught");
                }
                else if (!g.sawFlight && t > pullGrace)
                {
                    startBack(h, "nothing flew");
                }
                else if (t > pullMost)
                {
                    startBack(h, "held too long");
                }
                break;
            }
            case Phase::Back:
            {
                // (flathandpress2: back onto a two-handed grip, the pose held while the grip takes the hand under it,
                // then straight from the grab's pose to the grip: flathand::gripTakesBack. Its `starting` the first
                // frame alone, as the other poses' (gemrev 9: `t < 0.05` with `g.at` reset each waiting frame stayed
                // true, and held the pose the whole vr_flat_regrip_wait for a grip that did not want the hand back).
                const bool starting = g.backFirst;
                g.backFirst         = false;
                if (flathand::gripTakesBack(h, starting))
                {
                    g.at    = now;
                    g.share = g.backFrom;
                    break;
                }
                const float back = za::max(0.01f, vr_flat_fg_release_time.value);
                const float k    = za::clamp(static_cast<float>(t / back), 0.f, 1.f);
                g.share          = g.backFrom * (1.f - k);
                if (k >= 1.f)
                {
                    g.phase = Phase::Idle;
                    g.share = 0.f;
                }
                break;
            }
            default:
                g.share = 0.f;
                break;
        }

        // The carry pose held up in front (vr_flat_carry_pose 1): a prop in this hand alone (not a weapon, not one held in
        // both), eased in and out. (2, the default: the prop in the fist, in the guard: flatplay's empty hand's pose.)
        const int ent = held::heldEntity(h);
        // (Not the procedural reload's round: that hand's own pose stays the empty hand's, as the Reload Studio has it;
        // flatplay::propInFist, reloadstudio6.)
        const bool carrying = za::round(flatplay::poseNum(vr_flat_carry_pose)) == 1.f && ent != 0 &&
                              flatplay::heldIn(h) < 0 &&
                              held::heldEntity(h == HAND_MAIN ? HAND_OFF : HAND_MAIN) != ent && !flatprocreload::busy(h);
        const float ease = static_cast<float>(dt) / za::max(0.02f, vr_flat_carry_time.value);
        gs().carry[h]    = za::clamp(gs().carry[h] + (carrying ? ease : -ease), 0.f, 1.f);
        // A big thing out of the view, as long as the hand does nothing: its blows go from there, and back to it.
        const bool bulk = bulky(h, static_cast<float>(dt)) && !flatplay::punching(h) && !flatplay::shoving(h) &&
                          g.phase != Phase::Turn && g.phase != Phase::Pull;
        gs().bulk[h]    = za::clamp(gs().bulk[h] + (bulk ? ease : -ease), 0.f, 1.f);
        // A torch held in one hand turned flame up (vr_flat_torch_upright), not while it strikes or reaches.
        const bool upright = vr_flat_torch_upright.value != 0.f && torchIn(h) && !flatplay::punching(h) &&
                             !flatplay::shoving(h) && g.phase != Phase::Turn && g.phase != Phase::Pull;
        gs().upright[h]    = za::clamp(gs().upright[h] + (upright ? ease : -ease), 0.f, 1.f);
        // A lit torch in this hand, a nail weapon in the other: the torch to its muzzle (vr_flat_torchnail), not while
        // either hand strikes, reaches, reloads, throws a grenade or the hands swap.
        const int   o         = 1 - h;
        const bool  torchNail = vr_flat_torchnail.value != 0.f && litTorchIn(h) && nailGunIn(o) &&
                                !flatplay::punching(h) && !flatplay::shoving(h) && !flatplay::punching(o) &&
                                !flatplay::shoving(o) && g.phase != Phase::Turn && g.phase != Phase::Pull &&
                                !flatprocreload::busy(h) && !flatprocreload::busy(o) && !flatreload::busy(o) &&
                                !flatgrenade::busy(h) && !flatgrenade::busy(o) && !flatswap::busy();
        const float nailEase  = static_cast<float>(dt) / za::max(0.02f, vr_flat_torchnail_time.value);
        gs().torchNail[h]     = za::clamp(gs().torchNail[h] + (torchNail ? nailEase : -nailEase), 0.f, 1.f);
    }
#ifndef QVR_NO_TESTS
    if (gs().torchTest.step >= 0)
        seat::withLocalSeat(gs().torchTest.seat, tnStep);
#endif
    // (flathand2: the grab's hand is flathand's Grab user's while it turns out and pulls; flat play is seat 1's alone.)
    if (flatplay::active())
    {
        flathand::hold(flathand::User::Grab, busy(HAND_MAIN) ? HAND_MAIN : busy(HAND_OFF) ? HAND_OFF : -1);
    }
}

void apply(hands::State& s, const glm::vec3& aim)
{
    if (!flatplay::active())
    {
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        carryPose(s, h, aim);
        grabPose(s, h, aim);
        bulkPose(s, h, aim);
        uprightPose(s, h);
        torchNailPose(s, h);
    }
}

bool busy(int h)
{
    if (h < 0 || h >= HAND_COUNT || !flatplay::active())
    {
        return false;
    }
    const Phase p = gs().grab[h].phase;
    return p == Phase::Turn || p == Phase::Pull;
}

float openShare(int h)
{
    if (h < 0 || h >= HAND_COUNT || !flatplay::active())
    {
        return 0.f;
    }
    constexpr float closing = 0.1f; // s: the fingers closing on an enemy
    const Grab&     g       = gs().grab[h];
    const float closed = g.foeAt > 0.0 ? za::clamp(static_cast<float>(vr_gametime - g.foeAt) / closing, 0.f, 1.f) : 0.f;
    return geom::smooth01(g.share) * (1.f - closed);
}

float carryShare(int h)
{
    return h >= 0 && h < HAND_COUNT && flatplay::active() ? geom::smooth01(gs().carry[h]) : 0.f;
}

void blendHand(hands::State& s, int h, const glm::vec3& pos, const glm::mat3& axes, float share)
{
    blendTo(s, h, pos, axes, share);
}

glm::mat3 palmAxes(int h, const glm::vec3& palm, const glm::vec3& fingers)
{
    return palmAxesOf(h, palm, fingers);
}

} // namespace qvr::flatfgrab
