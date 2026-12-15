#include "vr_api_progs.h"
#include "vr_climb.hpp"
#include "vr_clientprefs.hpp"
#include "q_types.h"
#include "vr_avatar.hpp"
#include "vr_modelcollide.hpp"
#include "vr_view.hpp"
#include "vr_bodycal.hpp"
#include "vr_box3d.hpp"
#include "vr_climbrope.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_rope.hpp"
#include "vr_flatplay.hpp"
#include "vr_flattp.hpp"
#include "vr_geom_closest.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_parry.hpp"
#include "tunables/vr_tunables_rope.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Round.hpp"
#include "vr_profile.h"
#include "vr_hands.hpp"
#include "vr_hull.hpp"
#include "vr_ledges.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_physsound.hpp"
#include "vr_pmove.hpp"
#include "vr_protocol.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Hypot.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_geom.hpp"
#include "vr_seat.hpp"
#include "vr_twohand.hpp"
#include "vr_api_host.h"
#include "vr_api_proto.h"
#include "vr_api_phys.h"


#include "vr_climb_stats.hpp"
using namespace qvr;

using namespace qvr::climb::stats;
namespace
{
using geom::vec;
// Client side: each hand's drawn place eased onto its hold, from one hold to the next, and off it again.
struct Pin
{
    float     weight{0.f}; // 0: the tracked hand, 1: on the hold
    int       serial{-1};  // the hold's (a new hold: glide from where the hand is drawn)
    glm::vec3 from{0.f}, to{0.f};
    float     along{1.f};    // from `from` to `to`
    float     inTime{0.06f}; // seconds this hold's ease takes (longer for a hold further from the hand)
    // (climbhands) the hand came onto its first hold off the other hand's weapon's two-handed grip: its ease on, and
    // back off at the end, take vr_climb_2h_release_time (the grip let go and taken again over the same time)
    bool fromGrip{false};
    // (bugsweep) the body (hands::State::playerOrigin) last frame: a fromGrip hand let go carries its hold with the
    // body on its way back to the grip (jumped off a rope, the body flies off: the hold left in the world drew the
    // hand 6 units a frame off the other hand)
    glm::vec3 body{0.f};
    glm::vec3 offset{0.f};                                  // the looks' offset on the hold (vr_climb_hand_*)
    glm::vec3 fromOut{1.f, 0.f, 0.f}, toOut{1.f, 0.f, 0.f}; // the holds' ways out (the hand's turn on them)
    glm::vec3 fromUp{0.f}, toUp{0.f}; // on a rope: its way up at the hold, as drawn (0: a ledge's hold; ropeTurn)
    glm::vec3 axis{0.f};              // (ropes8a) on a rope: its axis's point, less the palm's hold (to), as drawn
    float     thickness{0.f};         // and its thickness (0: a ledge's hold)
    double    last{-1.0};
    // (ropes14) Under a level rope or pole (monkeyGrip, monkeySupport): the grip VR took, the way its thumb's side points
    // along the rope's own way (+1, -1; 0 none: taken at the next hold); the support grip's share (0 under it .. 1 the
    // wrists turned over it), whether it is wanted, and its turn's way round the axis (by the side the body was on).
    float keepSign{0.f};
    float support{0.f};
    bool  supportOn{false};
    float supportSign{1.f};
    // (flatfb1124b) Sliding down a rope or pole (slideStatBit): the grip locked as it was when the slide began, its hold
    // from the body (hands::State::playerOrigin) and its turn (out, up), the hold put on the rope as drawn each frame.
    bool      slideLocked{false};
    glm::vec3 slideFrom{0.f}, slideOut{1.f, 0.f, 0.f}, slideUp{0.f, 0.f, 1.f};
    glm::vec3 slideRope{0.f}; // the rope as drawn from the locked hold, eased (slideRopeEase)
    // (climbfix) how far the locked hold has come down towards the shoulders (vr_flat_rope_slide_hands_in, eased), and
    // the more it was taken down for the arm's reach (the wrist off its arm last frame: avatar::armWristGap)
    float slideIn{0.f}, slideReach{0.f};
    // (tutorial) On a thin round rung (findRung, vr_climb_rung_grip): the holds' turns as a rung's grip (turnOn), from
    // and to; and the last search's hold, its serial and what it found (searched once a hold, again if the hold moves).
    bool      fromRung{false}, toRung{false};
    int       rungSerial{-1};
    glm::vec3 rungAt{0.f};
    bool      rungFound{false};
    glm::vec3 rungAxis{0.f};
    float     rungThick{0.f};
    // (ropeclimb3) Flat-screen play on an upright rope, pole or chain (ropeArmOut): the way out to the palm along the
    // forearm (eased; 0: none yet) and the knuckles' pitch following its rise (degrees; < 0: none, the tunable's); the
    // reach to a new hold arcs off the rope by `arc` units at its middle (0: straight).
    glm::vec3 armOut{0.f};
    float     slant{-1.f};
    float     arc{0.f};
    // (ropeclimb3d) Under a monkey traverse's bar faced along it (barPalmDown): the reach's arc out to the hand's own
    // side and down (unit; 0: toOut's, the upright rope's)
    glm::vec3 arcWay{0.f};
    float barLean{0.f}; // (ropeclimb3d) and the fist's lean along the bar after its forearm (degrees, eased: barLean)
    bool  bar{false};   // (ropeclimb3d) this frame: on a bar faced along it in flat-screen play (climb::flatBarHand)
    bool  under{false}; // (ropeslide) this frame: its rope hold taken as under a monkey traverse's (ropeUnderBelow)
    // (mantleanim) A flatscreen mantle's hand (mantlePlant): its hold's serial, whether it is armed (a weapon in it),
    // the forearm laid on the ledge (planted: the elbow's and the palm's places), the plant's and the push off's shares
    // (0..1, eased), and what this frame made of them (the place's weight, the elbow's pull).
    struct Plant
    {
        int       serial{-1};
        bool      on{false}; // this frame: the hand is a flat mantle's, posed by mantlePlant
        bool      armed{false};
        bool      planted{false};
        bool      released{false};
        float     plant{0.f}, release{0.f};
        glm::vec3 elbow{0.f}, palm{0.f};
        glm::quat turn{1.f, 0.f, 0.f, 0.f}; // the hand's turn planted (palm down, or the weapon level along the ledge)
        float     elbowWeight{0.f};
        float     keep{1.f}; // the hand's weight on the ledge (1 - the push off)
        float     topZ{0.f}; // the ledge's top (the test's elbow check)
        float     flat{0.f}; // (mantle4) an empty hand's palm laid flat on the top (0: gripping the lip, along the arm)
    } plant;
    // (vrfeel2) A headset's hand resting on a ledge's top (restStep): an armed hand on a hold it pushed down on
    // (Automatic Mantling), and any hand that held a ledge through the mantle that follows. The ledge (its hold on the
    // lip and the way out, kept from the last frame it held), the share (0..1, eased), the lift and the way back out
    // that keep it and what it holds out of the level (eased), and this frame's move of the drawn hand.
    struct Rest
    {
        bool      known{false};
        glm::vec3 at{0.f}, out{1.f, 0.f, 0.f};
        float     weight{0.f};
        float     lift{0.f}, back{0.f};
        glm::vec3 shift{0.f};
        double    last{-1.0};
        // Where the hand's controller was drawn by the last call (drawnHandStep's result) and in which frame, and the
        // same of the frame before this one (`prevOk`: there was one): the drawn hand's own surface is from it.
        glm::vec3 drawnAt{0.f}, prevAt{0.f};
        int       drawnFrame{-1};
        bool      prevOk{false};
    } rest;
    // (mantle3) drawnHand's result this frame, for the controller's place and turn it was given: the same asked again
    // (the view's weapon placed in the hand on a flat mantle's ledge before the hand itself, setupWeapon) is the same,
    // the pin not stepped twice.
    struct Drawn
    {
        int       frame{-1};
        glm::vec3 inPos{0.f}, inRot{0.f};
        glm::vec3 pos{0.f}, rot{0.f}, light{0.f};
        float     w{0.f};
    } drawn;
    [[nodiscard]] float eased() const
    {
        return along * along * (3.f - 2.f * along);
    }
    [[nodiscard]] glm::vec3 hold() const
    {
        const glm::vec3 way = glm::length(arcWay) > 0.5f ? arcWay : toOut;
        return glm::mix(from, to, eased()) + way * (arc * 4.f * along * (1.f - along));
    }
};
// Splitscreen (phase 7): each seat's hands drawn on their holds.
struct Pins
{
    Pin       hand[2];
    glm::vec3 lean{0.f}; // (mantleanim) the drawn body's lean in over a flat mantle's ledge (mantleLean), eased
    double    leanLast{-1.0};
    glm::vec3 viewShift{0.f}; // (mantle4) the first-person view's shift with that lean this frame (mantleViewShift)
};
[[nodiscard]] Pin* pins()
{
    return seat::part<Pins>(seat::current(), seat::Part::ClimbPins).hand;
}
// (vrfeel2) restPlace's buffer: what the hand holds, its points (the client's frame: the main thread).
struct RestScratch
{
    za::Vector<glm::vec3> points;
    za::Vector<glm::vec4> surface;
};
RestScratch                restScratchBuffer; // seat-shared: a buffer filled and emptied within one call
[[nodiscard]] RestScratch& restScratch()
{
    return restScratchBuffer;
}

constexpr float pinOutTime    = 0.12f; // and to go back to the tracked hand after letting go
constexpr float slideRopeEase = 0.15f; // (flatfb1124b) seconds a sliding hand takes to follow the rope's sway
constexpr float slideRopeFar = 6.f; // (flatfb1124b) units: the rope further than this from a sliding hand is not followed
constexpr float slideInEase = 0.1f; // (climbfix) seconds the sliding hands take to come down to vr_flat_rope_slide_hands_in
constexpr float slideInStep = 0.6f; // (climbfix) units a frame at most (the palms' move from the body smooth: under 1)
constexpr float slideGapSlack  = 0.02f; // (climbfix) units: a wrist off its arm by less is on it
constexpr float slideReachMost = 24.f;  // (climbfix) units: the most the hands come down more for the arms' reach
constexpr float ropeHoldNear = 12.f; // units: a hold this near a drawn rope is on it (a frame's swing between them and more: ropeHold)
// (ropejitter, his VR note start 2026-11-30 17:04: the hands came off a fast-moving rope or chain) A hand drawn on a rope
// stays on it while its hold is this near it (a fast swing's jerk, a late message): not drawn off at the server's hold.
constexpr float ropeHoldKeep = 32.f;
// (ropeclimb3) Flat-screen play's hand over hand on an upright rope or pole (ropeArmOut, drawnHand): the reach to the
// next hold arcs off the rope by this much at its middle (units); the hand's way out and the forearm's rise followed
// eased by armOutEase (s: the arm is posed after the hand, a frame late).
constexpr float flatReachArc = 3.f;
constexpr float armOutEase   = 0.05f;
constexpr float ropeHandOut = 0.025f; // m: a hand on a rope, its palm's middle from the rope towards the climber (the rope hold's offset)
constexpr float ropeHandSurface = 0.4f; // of its thickness: at least this far (a thick chain's surface, a little in: ropePalm)

// The time the drawn hand takes to ease `dist` units.

// (climbhands) Seconds a hand takes off a two-handed grip onto its hold, and back (vr_climb_2h_release_time).
[[nodiscard]] float climbGripRelease()
{
    return za::clamp(vr_climb_2h_release_time.value, 0.03f, 1.f);
}

// The drawn hand's place on a hold (see the top of the file: vr_climb_hand_*, cm), from the hold's way out (towards the
// drop, horizontal): towards the player, up, and along the edge outwards (away from the other hand).
[[nodiscard]] glm::vec3 handOffset(const glm::vec3& out, int hand)
{
    const float     cm    = 0.01f * units::metresToUnits();
    const bool      right = hand == 1;             // (the main hand, the right controller)
    const glm::vec3 rightward{-out.y, out.x, 0.f}; // facing the ledge (looking along -out), to the right
    return (out * vr_climb_hand_out.value + glm::vec3{0.f, 0.f, vr_climb_hand_up.value} +
            rightward * (right ? vr_climb_hand_side.value : -vr_climb_hand_side.value)) *
           cm;
}

// Quake angles to axes (forward, left, up), and back.
[[nodiscard]] glm::mat3 anglesAxes(const glm::vec3& a)
{
    glm::vec3 f, r, u;
    hands::angleVectors(a, f, r, u);
    return glm::mat3{f, -r, u};
}
[[nodiscard]] glm::vec3 axesAngles(const glm::mat3& m)
{
    return hands::anglesFromVectors(glm::normalize(m[0]), glm::normalize(m[2]));
}

// The drawn hand's turn on a hold whose way out (towards the drop) is `out` (its axes: forward, left, up, as the hand
// model's): facing the ledge, its front (the fist's knuckles) towards it, the palm down on the top, the fingers
// curling over the lip; turned by vr_climb_hand_pitch (the front up), _yaw (the front towards the other hand) and
// _roll (about the front: the thumb's side up), mirrored for the off hand (the left hand's model).
[[nodiscard]] glm::mat3 holdTurn(const glm::vec3& out, bool mirrored)
{
    const float     side = mirrored ? -1.f : 1.f;
    const glm::vec3 up{0.f, 0.f, 1.f};
    glm::vec3       front{-out.x, -out.y, 0.f};
    front                = glm::length(front) > 1e-4f ? glm::normalize(front) : glm::vec3{1.f, 0.f, 0.f};
    front                = glm::angleAxis(glm::radians(vr_climb_hand_yaw.value) * side, up) * front;
    const glm::vec3 left = glm::cross(up, front); // facing the ledge, to the left
    // A right hand's palm faces its model's left (a gun's grip in it): turned a quarter about its front, down; the
    // mirrored left hand's the other way.
    glm::mat3 m{front, -up * side, left * side};
    m = glm::mat3_cast(glm::angleAxis(-glm::radians(vr_climb_hand_pitch.value), left)) * m;
    return m * glm::mat3_cast(glm::angleAxis(glm::radians(vr_climb_hand_roll.value) * side, glm::vec3{1.f, 0.f, 0.f}));
}

// mantleanim (his flat note 2026-12-01, item 6): a flatscreen mantle's hands. "The mantling animation also causes the
// arms to stretch in a very unnatural way ... try designing it around putting the elbows/forearms on the ledge instead
// of grabbing it with the fingers to make it more realistic and also visible when holding weapons." The hand holding a
// weapon or a carried thing (the stats' weapon and carry: held::handEmpty's) is armed.
constexpr float    plantEase      = 0.06f;  // seconds the forearm takes to go down onto the ledge
constexpr float    plantElbowLift = 0.035f; // m (the body's): the elbow joint over the top, its flesh under it
constexpr float    plantPalmLift  = 0.02f;  // m: the palm's middle over the top, laid flat
constexpr float    plantFistLift  = 0.045f; // m: an armed fist's, on its side round the weapon's grip
constexpr float    plantPalmAhead = 0.045f; // m: the palm's middle ahead of the wrist
[[nodiscard]] bool armedHand(int hand)
{
    using namespace protocol;
    const bool main = hand == 1;
    return cl.stats[main ? STAT_QVR_WEAPON : STAT_QVR_WEAPON2] != 0 ||
           cl.stats[main ? STAT_QVR_CARRYMAIN : STAT_QVR_CARRYOFF] != 0;
}
// Whether this frame's flat mantle (the stats' bit) poses its hands so (vr_flat_mantle_arms), and whether an armed hand
// is shown on the ledge (vr_flat_mantle_armed: 1 in third person, 2 always).
[[nodiscard]] bool plantMantle(int bits)
{
    return (bits & mantleStatBit) != 0 && flatplay::active() && vr_flat_mantle_arms.value != 0.f;
}
// (mantle3, his flat note 2026-12-01: "add an option (on by default) to play the mantling animation even in
// first-person") The mantle's body animation drawn as in third person: the body leant in, the forearms down, the armed
// hands on the ledge (vr_flat_mantle_fp: in first person too; the camera stays where it was).
[[nodiscard]] bool plantBodyShown()
{
    return flattp::on() || (flatplay::active() && vr_flat_mantle_fp.value != 0.f);
}
[[nodiscard]] bool plantArmedShown()
{
    const int mode = static_cast<int>(vr_flat_mantle_armed.value);
    return mode >= 2 || (mode == 1 && plantBodyShown());
}

// The palm laid flat on a ledge whose way out is `out`: down on its top, the fingers in along it (holdTurn's without
// its looks' turn: no fingers curled over the lip). Mirrored for the off hand.
[[nodiscard]] glm::mat3 flatPalmTurn(const glm::vec3& out, bool mirrored)
{
    const float     side = mirrored ? -1.f : 1.f;
    const glm::vec3 up{0.f, 0.f, 1.f};
    glm::vec3       front{-out.x, -out.y, 0.f};
    front                = glm::length(front) > 1e-4f ? glm::normalize(front) : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 left = glm::cross(up, front);
    return glm::mat3{front, -up * side, left * side};
}

// The hand on its mantle's hold `at` (on the lip; `out` the way off it), its palm's place (`hold`): reaching, the palm
// flat on the top just in from the lip; once the shoulder (the body as last posed) is vr_flat_mantle_elbow_rise of the
// upper arm over the top, the forearm goes down on the ledge (plantEase): the elbow where the upper arm reaches the top
// from the shoulder (at least vr_flat_mantle_elbow_in in from the lip, under the shoulder along it), the forearm from
// it towards the hold's place on the lip's line, the palm at its end. Planted it stays: the body rising and going over
// pushes up on it, the elbow lifting off, and once the shoulder is vr_flat_mantle_release of the arm's length from the
// wrist the hand pushes off (plantRelease: eased back to its own place). Display only: the mantle's way is the
// server's. False: not a flat mantle's hand, or the body not posed yet (the hand on the lip as before).
bool mantlePlant(Pin& pin, int hand, int bits, int serial, const glm::vec3& at, const glm::vec3& out, float dt, glm::vec3& hold)
{
    Pin::Plant& p = pin.plant;
    p.on          = false;
    avatar::Shoulder sh;
    float            upper = 0.f, fore = 0.f;
    if (!plantMantle(bits) || !avatar::shoulder(hand, sh) || !avatar::armBones(hand, upper, fore) || upper <= 0.f ||
        fore <= 0.f)
    {
        p.serial = -1;
        return false;
    }
    if (serial != p.serial)
    {
        p        = Pin::Plant{};
        p.serial = serial;
        p.armed  = armedHand(hand);
    }
    const glm::vec3 up{0.f, 0.f, 1.f};
    const glm::vec3 in    = qvr::geom::safeNormalize(glm::vec3{-out.x, -out.y, 0.f}, glm::vec3{1.f, 0.f, 0.f});
    const glm::vec3 lip   = glm::cross(up, in); // along the lip
    const float     m     = sh.m2w;
    const float     lift  = (p.armed ? plantFistLift : plantPalmLift) * m;
    const glm::vec3 S     = sh.joint;
    p.topZ                = at.z;
    const float     back  = za::clamp(vr_flat_mantle_hand_back.value, 0.f, 8.f); // (mantlehands: toward the lip's edge)
    const glm::vec3 reach = at + in * (plantPalmAhead * m - back) + up * lift;
    if (!p.planted)
    {
        const float elbowZ  = at.z + plantElbowLift * m;
        const float over    = S.z - elbowZ;
        const float outOf   = glm::dot(S - at, out); // the shoulder out from the lip, towards the drop
        const float across  = glm::sqrt(za::max(0.f, upper * upper - over * over));
        const float leastIn = za::clamp(vr_flat_mantle_elbow_in.value, 0.f, 12.f);
        // (high enough, and near enough for the upper arm to reach the top there -- the body leaning in, mantleLean --
        // or past where it could: the push up on the palms at once)
        if (over >= za::clamp(vr_flat_mantle_elbow_rise.value, 0.f, 1.f) * upper &&
            (across - outOf >= leastIn - 0.5f || over >= 0.95f * upper))
        {
            const float elbowIn = za::max(leastIn, across - outOf);
            p.elbow             = at + lip * glm::dot(S - at, lip) + in * (elbowIn - back);
            p.elbow.z           = elbowZ;
            glm::vec3 way       = at + in * (elbowIn + fore) - p.elbow;
            way.z               = 0.f;
            way                 = qvr::geom::safeNormalize(way, in);
            p.palm              = p.elbow + way * (fore + plantPalmAhead * m);
            p.palm.z            = at.z + lift;
            p.planted           = true;
            if (vr_climb_debug.value >= 2.f)
            {
                Con_Printf("climb: mantle %s forearm down: shoulder %.1f over, %.1f out; elbow %.1f in; arm %.1f+%.1f; lean %.1f\n",
                           handName(hand),
                           over,
                           outOf,
                           elbowIn,
                           upper,
                           fore,
                           glm::length(seat::part<Pins>(seat::current(), seat::Part::ClimbPins).lean));
            }
        }
    }
    if (p.planted)
    {
        p.plant               = za::min(1.f, p.plant + dt / plantEase);
        const glm::vec3 wrist = p.palm - qvr::geom::safeNormalize(p.palm - p.elbow, in) * (plantPalmAhead * m);
        // (mantle4, his flat note 2026-12-01: "when the torso has reached the ledge height we can already start smoothly
        // transitioning the arms back to their original pose to avoid weird unnatural angles") Let go once the shoulder
        // is vr_flat_mantle_release_rise of the upper arm over the top (the torso at the ledge), or straightened.
        const float releaseRise = za::clamp(vr_flat_mantle_release_rise.value, 0.f, 2.f);
        if (!p.released && p.plant >= 1.f &&
            ((releaseRise > 0.f && S.z - at.z >= releaseRise * upper) ||
             glm::distance(S, wrist) > za::clamp(vr_flat_mantle_release.value, 0.7f, 1.2f) * (upper + fore)))
        {
            p.released = true;
            if (vr_climb_debug.value >= 2.f)
            {
                Con_Printf("climb: mantle %s pushes off the ledge\n", handName(hand));
            }
        }
    }
    if (p.released)
    {
        p.release = za::min(1.f, p.release + dt / za::clamp(vr_flat_mantle_release_time.value, 0.05f, 0.6f));
    }
    const float planted = p.plant * p.plant * (3.f - 2.f * p.plant);
    // (mantle4) The wrist turning over the lip as he rises: gripping it along the arm while the shoulder is flatFrom of
    // the upper arm under the top or lower, flat by the time it reaches the top, the palm pushing down as the shoulder
    // goes over it (the wrist's widest bend there 95 degrees, a push up's; half flat 119, gripping 142), never back
    // (the shoulder dips as the body leans in); planted, flat.
    {
        constexpr float flatFrom   = 1.f;
        constexpr float flatTo     = 0.f;
        constexpr float flatRising = 1.f;
        const float     k = za::clamp((S.z - at.z + flatFrom * upper) / ((flatFrom + flatTo) * upper), 0.f, 1.f);
        p.flat            = za::max(p.flat, za::max(planted, flatRising * k * k * (3.f - 2.f * k)));
    }
    p.keep        = 1.f - p.release * p.release * (3.f - 2.f * p.release);
    p.elbowWeight = planted * p.keep;
    hold          = p.planted ? glm::mix(reach, p.palm, planted) : reach;
    p.on          = true;
    return true;
}

// (ropes5) The drawn hand's turn gripping a rope whose way up at the hold is `up` (as drawn), the hold's way out (towards
// the climber) `out`: the rope through the fist as a gun's grip is held (the thumb's side up the rope, the palm against
// it), the front (the knuckles) away from the body; the same for either hand (the left hand's model mirrors it).
[[nodiscard]] glm::mat3 gripAxes(const glm::vec3& out, const glm::vec3& up)
{
    glm::vec3 front = -(out - up * glm::dot(out, up));
    front           = glm::length(front) > 1e-4f ? glm::normalize(front) : glm::vec3{1.f, 0.f, 0.f};
    return glm::mat3{front, glm::cross(up, front), up};
}
// (ropes10, his flat note 2026-11-23: the knuckles exactly level) The turn pitching a hand gripping a rope
// (gripAxes(`out`, `up`)) up by vr_rope_hand_pitch: about the level line square to its front, the front towards the
// world's up (a monkey traverse's knuckles, already up, stay). (ropewrist: vr_view_hands.cpp ropeGrip turns the drawn
// hand by it again, about its fist on the rope, after laying its fist along the rope undid it.) (ropeclimb3) `degrees`
// >= 0: by that instead (flat-screen play's hand following its forearm's rise: Pin::slant).
[[nodiscard]] glm::mat3 ropePitchTurn(const glm::vec3& out, const glm::vec3& up, float degrees = -1.f)
{
    const glm::vec3 front = gripAxes(out, up)[0];
    const glm::vec3 axis  = glm::cross(front, glm::vec3{0.f, 0.f, 1.f});
    const float     lean  = glm::length(axis);
    const float pitch = glm::radians(degrees >= 0.f ? degrees : qvr::climb::ropeHandPitch()) * za::min(1.f, lean / 0.5f);
    return pitch > 1e-4f ? glm::mat3_cast(glm::angleAxis(pitch, axis / lean)) : glm::mat3{1.f};
}
[[nodiscard]] glm::mat3 ropeTurn(const glm::vec3& out, const glm::vec3& up, float degrees = -1.f)
{
    return ropePitchTurn(out, up, degrees) * gripAxes(out, up);
}

constexpr float ropeSideRamp = 3.f; // (ropewrist) units: a shoulder this far to a side of the rope turns its hand all of vr_rope_hand_yaw

// (ropewrist, his note 2026-12-01: "the hands always point exactly forward, but they should actually be rotated a bit
// depending on what side of the rope/pole/chain they sit to relax the wrist angle") The way out from an upright rope's
// axis `axis` (its way up `up`) to a hand's palm, `out` (square to the rope: towards the climber), turned round the rope by
// vr_rope_hand_yaw towards the side the hand's shoulder `shoulder` is on: the hand sits on that side of it, its knuckles
// (gripAxes' front, -out) across towards the other side, in line with the forearm coming in from that shoulder. A shoulder
// nearer the rope's line than ropeSideRamp turns it less (none on the line: no flip as it crosses). (ropeclimb3: `degrees`,
// the turn: VR's vr_rope_hand_yaw, flat-screen play's vr_flat_rope_wrist_yaw, ropeArmOut)
[[nodiscard]] glm::vec3 ropeSideOut(const glm::vec3& out,
                                    const glm::vec3& up,
                                    const glm::vec3& axis,
                                    const glm::vec3& shoulder,
                                    float            degrees)
{
    const glm::vec3 side = glm::cross(up, out); // (the climber's right, facing the rope)
    const float     by   = za::clamp(glm::dot(shoulder - axis, side) / ropeSideRamp, -1.f, 1.f);
    const float yaw = glm::radians(za::clamp(degrees, 0.f, 150.f)) * by; // (ropeclimb3c: past 90 the flat palm_turn's)
    return qvr::geom::safeNormalize(out * za::cos(yaw) + side * za::sin(yaw), out);
}

// (ropeclimb3, his flat note 2026-12-01: "the wrist angle is almost 90 degrees ... Please review everything and start
// over") Flat-screen play's way out from an upright rope's axis to a gripping hand's palm: ropeSideOut's, turned round
// the rope to the hand's own side by vr_flat_rope_wrist_yaw (80: the palm on that side, the knuckles across, the fist
// in line with the forearm coming in from the side, the elbows out; his 30 and 0 left the knuckles forward, the wrist
// bent ~90). The forearm's rise to the grip (the drawn elbow under the wrist, last frame) is the knuckles' pitch
// (pin.slant, ropePitchTurn), up to vr_flat_rope_wrist_slant: the rope slants through the fist as a real grip's, the
// wrist straight. Both eased (armOutEase): the arm is posed after the hand, so its own move must not shake the hand a
// frame later. (Tried first: the way back along the drawn forearm itself; the elbow comes nearer the rope's line than
// the wrist at the bottom of a stroke and it flipped round the rope.)
[[nodiscard]] glm::vec3 ropeArmOut(
    Pin&             pin,
    int              hand,
    float            dt,
    const glm::vec3& out,
    const glm::vec3& up,
    const glm::vec3& axis,
    const glm::vec3& shoulder)
{
    // (ropeclimb3c, his words 2026-12-01: "the palms are not facing the sides ... like 45 degrees" towards the torso)
    const glm::vec3  level = ropeSideOut(out,
                                         up,
                                         axis,
                                         shoulder,
                                         za::clamp(vr_flat_rope_wrist_yaw.value, 0.f, 90.f) +
                                             za::clamp(vr_flat_rope_palm_turn.value, -45.f, 60.f));
    avatar::Skeleton k;
    const bool       posed = avatar::skeleton(k) && k.m2w > 0.f && glm::distance(k.wrist[hand], k.elbow[hand]) > 1e-3f;
    const float rise = posed ? glm::degrees(za::asin(
                                   za::clamp(glm::dot(glm::normalize(k.wrist[hand] - k.elbow[hand]), up), -1.f, 1.f)))
                             : 0.f;
    // (ropeclimb3c: "my hands are a little bit pitched upwards": vr_flat_rope_wrist_pitch more)
    const float slant = za::clamp(za::clamp(rise, 0.f, za::clamp(vr_flat_rope_wrist_slant.value, 0.f, 60.f)) +
                                      za::clamp(vr_flat_rope_wrist_pitch.value, -30.f, 30.f),
                                  0.f,
                                  80.f);
    const bool  fresh = pin.weight <= 0.f || glm::length(pin.armOut) < 0.5f || pin.slant < 0.f;
    const float f     = fresh ? 1.f : 1.f - za::exp(-dt / armOutEase);
    pin.armOut        = qvr::geom::safeNormalize(glm::mix(pin.armOut, level, f), level);
    pin.armOut        = qvr::geom::safeNormalize(pin.armOut - up * glm::dot(pin.armOut, up), level);
    pin.slant         = fresh ? slant : pin.slant + (slant - pin.slant) * f;
    if (vr_climb_debug.value >= 3.f)
    {
        Con_Printf("climb: rope arm %s: the palm out %.2f %.2f, the forearm rises %.0f (%s), slant %.0f (%.0f)\n",
                   handName(hand),
                   pin.armOut.x,
                   pin.armOut.y,
                   rise,
                   posed ? "posed" : "none",
                   pin.slant,
                   slant);
    }
    return pin.armOut;
}

// (ropes8b, his flat note 2026-11-23) Under a monkey traverse's rope (the palm out from it downwards, `out`): which way
// along it `up` (ropeTurn's thumb side) points for `hand`, so that its palm faces forward and in: an overhand grip
// (the palm away from the face, the back of the hand towards him, the knuckles up over the rope) facing across the
// rope; facing along it each palm towards the other side (the rope across the palm either way, never the back of the
// hand on it).
[[nodiscard]] glm::vec3 monkeyRopeUp(int hand, const glm::vec3& out, const glm::vec3& up)
{
    const float     yaw = glm::radians(cl.viewangles[YAW]);
    const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f}, right{za::sin(yaw), -za::cos(yaw), 0.f};
    const glm::vec3 want = fwd + (hand == 1 ? -right : right);
    const glm::mat3 m    = ropeTurn(out, up);
    const glm::vec3 palm = hand == 1 ? m[1] : -m[1]; // (the off hand's model mirrored: drawnBack)
    return glm::dot(palm, want) < 0.f ? -up : up;
}

// The drawn hand's turn on a hold: gripping a rope (`up` set: ropeTurn) where vr_rope_hand_grip has it (1 flat-screen
// play only, 2 VR too: the default since ropes6), else as on a ledge (holdTurn). (tutorial) A thin round rung's
// (`rung`, `up` its way, findRung): the rung through the fist, as a level pole's grip, with no rope's pitch.
[[nodiscard]] glm::mat3 turnOn(const glm::vec3& out, const glm::vec3& up, bool mirrored, bool rung = false, float slant = -1.f)
{
    if (rung && glm::length(up) > 0.5f)
    {
        return gripAxes(out, up);
    }
    const int  grip = static_cast<int>(vr_rope_hand_grip.value);
    const bool rope = glm::length(up) > 0.5f && (grip >= 2 || (grip == 1 && flatplay::active()));
    return rope ? ropeTurn(out, up, slant) : holdTurn(out, mirrored);
}

constexpr float keepTell = 0.3f; // (ropes14) monkeyGrip: the controller's palm at least this square to the rope to tell the grips
constexpr float supportBack = 0.05f; // (ropes14) m: monkeySupport's turn back under the rope this much lower than over it

// (ropes14, NOTES.md vrropes_2026-11-23_22-52-01, 22-52-59: under a level pole the hand jumped round it as his head crossed
// it, monkeyRopeUp following the view's way) Under a monkey traverse's rope (the palm out from it downwards, `palmOut`;
// its own way `up`): which way ropeTurn's thumb side points along it for `hand`. VR (vr_rope_grip_keep): the grip the hand
// took (`fresh`: a new hold), overhand or underhand as the controller (`drawn`: its drawn turn) was turned as it gripped
// (of the two, the one whose palm faces the controller's palm's way; the view's if it can't tell), kept until it lets go.
// Flatscreen play (and vr_rope_grip_keep 0): the view's way each frame (monkeyRopeUp; its keys move him).
[[nodiscard]] glm::vec3 monkeyGrip(int hand, const glm::mat3& drawn, bool fresh, const glm::vec3& palmOut, const glm::vec3& up)
{
    Pin&            pin    = pins()[hand];
    const glm::vec3 byView = monkeyRopeUp(hand, palmOut, up);
    if (flatplay::active() || vr_rope_grip_keep.value == 0.f)
    {
        pin.keepSign = 0.f;
        return byView;
    }
    if (fresh || pin.keepSign == 0.f)
    {
        const float d = glm::dot(drawn[1], turnOn(palmOut, up, hand == 0)[1]);
        pin.keepSign  = za::abs(d) >= keepTell ? (d >= 0.f ? 1.f : -1.f) : (glm::dot(byView, up) >= 0.f ? 1.f : -1.f);
        if (debug())
        {
            Con_Printf("climb: %s hand's grip under the rope kept: %s (the controller's palm %.2f; the view's %s)\n",
                       handName(hand),
                       pin.keepSign > 0.f ? "along" : "against",
                       d,
                       glm::dot(byView, up) >= 0.f ? "along" : "against");
        }
    }
    return up * pin.keepSign;
}

// (ropes14, NOTES.md vrropes_2026-11-23_22-54-18: "when ... I lift myself above it ... the fingers ... should go on the
// bottom ... smooth but fast") Under a monkey traverse's rope (its axis' point `axis`, way `up`): with the eyes
// vr_rope_support_rise over it (back under it supportBack lower), the hand turns round its axis by vr_rope_support_turn
// (the palm over it, the fingers under it: a support grip), over vr_rope_support_time, by the side the body was on as
// it hung (the wrist goes round over the near side); `hold` (the palm's middle) and `palmOut` turned so.
void monkeySupport(const hands::State& s,
                   int                 hand,
                   float               dt,
                   const glm::vec3&    axis,
                   const glm::vec3&    up,
                   glm::vec3&          hold,
                   glm::vec3&          palmOut)
{
    Pin&        pin   = pins()[hand];
    const float rise  = (s.head.z - axis.z) / units::metresToUnits();
    const bool  was   = pin.supportOn;
    pin.supportOn     = rise > vr_rope_support_rise.value - (pin.supportOn ? supportBack : 0.f);
    const glm::vec3 k = glm::normalize(up);
    if (pin.support <= 0.f)
    {
        // Hanging: the side the body is on (towards the head, square to the rope, level).
        glm::vec3 side = s.head - axis;
        side -= k * glm::dot(side, k);
        side.z = 0.f;
        if (glm::length(side) > 1e-3f)
        {
            pin.supportSign = glm::dot(glm::cross(k, glm::vec3{0.f, 0.f, -1.f}), side) >= 0.f ? 1.f : -1.f;
        }
    }
    const float time = za::max(vr_rope_support_time.value, 0.f);
    const float step = time > 0.f ? dt / time : 1.f;
    pin.support      = za::clamp(pin.support + (pin.supportOn ? step : -step), 0.f, 1.f);
    if (debug() && was != pin.supportOn)
    {
        Con_Printf("climb: %s hand's support grip %s (the eyes %.2f m over the rope)\n",
                   handName(hand),
                   pin.supportOn ? "on" : "off",
                   rise);
    }
    if (pin.support <= 0.f)
    {
        return;
    }
    const float e = pin.support * pin.support * (3.f - 2.f * pin.support);
    const glm::quat q = glm::angleAxis(glm::radians(za::clamp(vr_rope_support_turn.value, 0.f, 180.f)) * e * pin.supportSign,
                                       k);
    hold    = axis + q * (hold - axis);
    palmOut = q * palmOut;
}

// (ropeclimb3d, his review of the monkey bars 2026-12-01: "the wrists have very sharp angles and the hands are too
// close to each other") Flat-screen play's reach along a bar faced along it (hand over hand) arcs this far (units, at
// its middle) out to the hand's own side and down (flatBarArcDown of that down for one out): it passes the other hand
// beside it, never through it.
constexpr float flatBarArc     = 7.f;
constexpr float flatBarArcDown = 0.6f;

// (ropeclimb3d, his words 2026-12-01: "the wrists should have a natural angle by pointing the palms of the hands not
// directly level with the horizon, but a bit towards the floor (make customizable)") Flat-screen play under a monkey
// traverse's bar (its axis' point `axis`, way `up`) faced along it (flatMonkeyAcross's cosine: hand over hand): `hand`
// turned round the bar by vr_flat_rope_bar_palm_down so its palm (facing the other side, monkeyRopeUp) tips towards the
// floor, the knuckles over the top, the fist out to its own side, in line with the forearm coming up from its shoulder;
// `hold` and `palmOut` turned so. Less as the support grip turns it over the bar (pull-ups: its own turn). Facing
// across it (the shuffle's overhand grip) untouched. True when faced along it (`side`: the hand's own side, level,
// square to the bar: its reach's arc).
[[nodiscard]] bool barPalmDown(int hand, const glm::vec3& axis, const glm::vec3& up, glm::vec3& hold, glm::vec3& palmOut, glm::vec3& side)
{
    const float     yaw = glm::radians(cl.viewangles[YAW]);
    const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f}, right{za::sin(yaw), -za::cos(yaw), 0.f};
    if (!flatplay::active() || flatMonkeyAcross(fwd, up))
    {
        return false;
    }
    const glm::vec3 k = glm::normalize(up);
    side              = hand == 1 ? right : -right;
    side              = qvr::geom::safeNormalize(side - k * glm::dot(side, k), side);
    const float deg   = za::clamp(vr_flat_rope_bar_palm_down.value, 0.f, 60.f) * (1.f - pins()[hand].support);
    if (deg <= 0.f)
    {
        return true;
    }
    const glm::vec3 palm = gripAxes(palmOut, up)[1] * (hand == 1 ? 1.f : -1.f); // (monkeyRopeUp's: the off hand mirrored)
    glm::quat q = glm::angleAxis(glm::radians(deg), k);
    if ((q * palm).z > 0.f)
    {
        q = glm::angleAxis(-glm::radians(deg), k);
    }
    hold    = axis + q * (hold - axis);
    palmOut = q * palmOut;
    if (vr_climb_debug.value >= 3.f)
    {
        Con_Printf("climb: bar %s: palm down %.0f, the palm out %.2f %.2f %.2f\n",
                   handName(hand),
                   deg,
                   palmOut.x,
                   palmOut.y,
                   palmOut.z);
    }
    return true;
}

constexpr float flatBarLeanMost = 40.f; // (ropeclimb3d) degrees: barLean's most

// (ropeclimb3d) Flat-screen play on a bar faced along it (barPalmDown): the fist leans along the bar after its forearm
// (the drawn elbow to wrist, last frame: the leading hand's forearm slopes forward to it, the trailing one's back), up
// to flatBarLeanMost, the bar slanting through the fist as an upright rope's does (ropeArmOut's slant): the wrist
// straight, not the knuckles square up off a slanted forearm. Its turn only (`palmOut`, `up`; the hold stays); eased
// (armOutEase: the arm is posed after the hand).
void barLean(Pin& pin, int hand, float dt, glm::vec3& palmOut, glm::vec3& up)
{
    const glm::vec3  k     = glm::normalize(up);
    const glm::vec3  front = gripAxes(palmOut, up)[0];
    avatar::Skeleton sk;
    float            want = 0.f;
    if (avatar::skeleton(sk) && sk.m2w > 0.f && glm::distance(sk.wrist[hand], sk.elbow[hand]) > 1e-3f)
    {
        const glm::vec3 f = glm::normalize(sk.wrist[hand] - sk.elbow[hand]);
        want = za::clamp(glm::degrees(za::atan2(glm::dot(f, k), glm::dot(f, front))), -flatBarLeanMost, flatBarLeanMost);
    }
    const bool fresh     = pin.weight <= 0.f;
    pin.barLean          = fresh ? want : pin.barLean + (want - pin.barLean) * (1.f - za::exp(-dt / armOutEase));
    const glm::vec3 axis = glm::cross(front, k);
    if (glm::length(axis) < 1e-3f || za::abs(pin.barLean) < 1e-2f)
    {
        return;
    }
    const glm::quat q = glm::angleAxis(glm::radians(pin.barLean), glm::normalize(axis));
    palmOut           = q * palmOut;
    up                = q * up;
}

} // namespace
bool qvr::climb::mantling()
{
    return (cl.stats[protocol::STAT_QVR_CLIMB] & mantleStatBit) != 0;
}

bool qvr::climb::ropeHold(const glm::vec3& hold)
{
    return climbrope::clientRopeDistance(hold) <= ropeHoldNear;
}

bool qvr::climb::ropePalm(const glm::vec3& hold,
                          const glm::vec3& out,
                          glm::vec3&       palm,
                          glm::vec3*       up,
                          glm::vec3*       axis,
                          float*           thick,
                          glm::vec3*       usedOut,
                          bool             kept)
{
    glm::vec3   at{0.f};
    glm::vec3   ropeUp{0.f, 0.f, 1.f};
    float       thickness = 0.f;
    const float near      = kept ? ropeHoldKeep : ropeHoldNear;
    if (!climbrope::clientRopeNearest(hold, near, at, ropeUp, thickness))
    {
        return false;
    }
    glm::vec3 o = out - ropeUp * glm::dot(out, ropeUp); // (square to the rope where it is held)
    // (ropes8b, his flat note 2026-11-23: on a level rope the hands were beside it, turned as on an upright one) Under
    // a monkey traverse's rope (or level pole) the body hangs below it: the hand is out from it downwards (square to
    // it), the palm under the rope, the knuckles up over it (turnOn).
    if (climbrope::clientRopeMonkey(hold, near))
    {
        const glm::vec3 down{0.f, 0.f, -1.f};
        o = down - ropeUp * glm::dot(down, ropeUp);
    }
    o    = glm::length(o) > 1e-4f ? glm::normalize(o) : out;
    palm = at + o * za::max(ropeHandOut * units::metresToUnits(), ropeHandSurface * thickness);
    if (usedOut)
    {
        *usedOut = o;
    }
    if (up)
    {
        *up = ropeUp;
    }
    if (axis)
    {
        *axis = at;
    }
    if (thick)
    {
        *thick = thickness;
    }
    return true;
}

namespace
{

constexpr float rungGap = 2.f;         // (tutorial) units: the room behind a round rung for the fingers, at least
constexpr float rungProbe = 1.f / 6.f; // (tutorial) of its thickness: under its top and over its bottom, its front measured

// A line through the level as the hands' (worldtrace: the world and the brush models; a remote client's own map).
[[nodiscard]] za::Optional<trace_t> rungLine(const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 zero{0.f};
    return worldtrace::move(a, zero, zero, b, MOVE_NOMONSTERS);
}

// (tutorial, his VR note 2026-11-26: "if it's a shape like the one in the tutorial ... kind of like a cylinder, and it's
// small enough that the hand can wrap around it, then that should be the place where the player ... holds onto the
// ladder. If it's a bit chunkier, more like a ledge, or a ladder made out of rectangular brushes, then the behavior
// should be the same as today") Whether the hold at `at` (its way out `out`) is on a thin round rung, by its shape alone
// (any map's): a bar under the hold at most vr_climb_rung_max thick and deep, open under it, with rungGap of room behind
// it (not a wall's ledge or trim), its front curving in towards its top and its bottom by vr_climb_rung_round of its
// thickness (a square or a flat bar's doesn't). Its axis at the hold (the middle of its section there) and thickness.
[[nodiscard]] bool findRung(const glm::vec3& at, const glm::vec3& out, glm::vec3& axis, float& thick)
{
    const float most = za::clamp(vr_climb_rung_max.value, 0.f, 12.f);
    glm::vec3   o{out.x, out.y, 0.f};
    if (most <= 0.f || glm::length(o) < 1e-3f)
    {
        return false;
    }
    o = glm::normalize(o);
    const glm::vec3 z{0.f, 0.f, 1.f};
    // Its top over the hold, and its underside under that.
    const za::Optional<trace_t> top = rungLine(at + z * 4.f, at - z * (most + 2.f));
    if (!top || top->startsolid || top->fraction >= 1.f)
    {
        return false;
    }
    const glm::vec3             base{at.x, at.y, top->endpos[2]};
    const za::Optional<trace_t> under = rungLine(base - z * (most + 1.f), base - z * 0.05f);
    if (!under || under->startsolid || under->fraction >= 1.f)
    {
        return false;
    }
    thick = base.z - under->endpos[2];
    if (thick < 0.5f || thick > most)
    {
        return false;
    }
    // Its front at a height (how far out along `o` from the hold), from in front of it.
    const float reach = most + 4.f;
    const auto  front = [&](float dz, float& f)
    {
        const glm::vec3             from = base + z * dz + o * reach;
        const za::Optional<trace_t> tr   = rungLine(from, from - o * (2.f * reach));
        if (!tr || tr->startsolid || tr->fraction >= 1.f)
        {
            return false;
        }
        f = glm::dot(vec(tr->endpos) - base, o);
        return true;
    };
    float mid = 0.f, high = 0.f, low = 0.f;
    if (!front(-0.5f * thick, mid) || !front(-rungProbe * thick, high) || !front(-(1.f - rungProbe) * thick, low))
    {
        return false;
    }
    // Its back, from rungGap past its deepest behind the front: open there (no wall, nothing deeper than `most`).
    const glm::vec3             behind = base - z * (0.5f * thick) + o * (mid - most - rungGap);
    const za::Optional<trace_t> back   = rungLine(behind, base - z * (0.5f * thick) + o * (mid + 0.1f));
    if (!back || back->startsolid || back->fraction >= 1.f)
    {
        return false;
    }
    const float b = glm::dot(vec(back->endpos) - base, o);
    if (mid - b < 0.5f || mid - b > most)
    {
        return false;
    }
    if (za::min(mid - high, mid - low) < za::max(0.f, vr_climb_rung_round.value) * thick)
    {
        return false;
    }
    axis = base - z * (0.5f * thick) + o * (0.5f * (mid + b));
    return true;
}

// The hand's hold at `at` (its serial `serial`) on a thin round rung, with vr_climb_rung_grip on (findRung, searched
// once a hold): its axis and thickness.
[[nodiscard]] bool rungAt(Pin& pin, const glm::vec3& at, const glm::vec3& out, int serial, glm::vec3& axis, float& thick)
{
    if (vr_climb_rung_grip.value == 0.f)
    {
        return false;
    }
    if (serial != pin.rungSerial || glm::distance(at, pin.rungAt) > 0.5f)
    {
        pin.rungSerial = serial;
        pin.rungAt     = at;
        pin.rungFound  = findRung(at, out, pin.rungAxis, pin.rungThick);
        if (vr_climb_debug.value >= 2.f)
        {
            Con_Printf("climb: hold at (%.1f %.1f %.1f): %s\n",
                       at.x,
                       at.y,
                       at.z,
                       pin.rungFound ? va("a round rung %.2f thick, its axis at (%.2f %.2f %.2f)",
                                          pin.rungThick,
                                          pin.rungAxis.x,
                                          pin.rungAxis.y,
                                          pin.rungAxis.z)
                                     : "no round rung");
        }
    }
    else if (pin.rungFound)
    {
        pin.rungAxis += at - pin.rungAt; // (a hold on a moving brush model moves)
        pin.rungAt = at;
    }
    axis  = pin.rungAxis;
    thick = pin.rungThick;
    return pin.rungFound;
}

// The way along a rung (gripAxes' thumb side) for `hand` gripping it with its palm's middle out from the axis `palmOut`
// (the climber's side `o`, under it by `tilt` radians off level): an overhand grip, as on a level pole (monkeyRopeUp:
// the palm away from him, the knuckles over the rung), turned round the rung towards him.
[[nodiscard]] glm::vec3 rungUp(int hand, const glm::vec3& o, const glm::vec3& palmOut, float tilt)
{
    const glm::vec3 along{-o.y, o.x, 0.f};
    const glm::vec3 want = -o * za::cos(tilt) - glm::vec3{0.f, 0.f, 1.f} * za::sin(tilt);
    const glm::mat3 m    = gripAxes(palmOut, along);
    const glm::vec3 palm = hand == 1 ? m[1] : -m[1]; // (the off hand's model mirrored: drawnBack)
    return glm::dot(palm, want) < 0.f ? -along : along;
}

} // namespace

bool qvr::climb::rungHeld(int hand, glm::vec3& axis, glm::vec3& along, float& thickness, float& weight)
{
    if (hand < 0 || hand > 1 || pins()[hand].weight <= 0.f || !pins()[hand].toRung || pins()[hand].thickness <= 0.f)
    {
        return false;
    }
    const Pin& pin = pins()[hand];
    axis           = pin.hold() + pin.axis;
    along          = glm::normalize(pin.toUp);
    thickness      = pin.thickness;
    weight         = pin.weight * pin.weight * (3.f - 2.f * pin.weight);
    return true;
}

namespace qvr::climb
{
float drawnHandStep(const hands::State& s, int hand, const glm::mat3& handTurn, glm::vec3& pos, glm::vec3& rot, glm::vec3& lightShift);
} // namespace qvr::climb

namespace
{
// (vrfeel2: defined below, with the rest)
float restStep(Pin& pin, int hand, int bits, glm::vec3& pos, const glm::vec3& rot);
} // namespace

float qvr::climb::drawnHand(const hands::State& s, int hand, const glm::mat3& handTurn, glm::vec3& pos, glm::vec3& rot, glm::vec3& lightShift)
{
    lightShift = glm::vec3{0.f};
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    // (mantle3) Asked again this frame for the same controller: the same (the pin stepped once a frame).
    Pin::Drawn& d = pins()[hand].drawn;
    if (d.frame == host_framecount && d.inPos == pos && d.inRot == rot)
    {
        pos        = d.pos;
        rot        = d.rot;
        lightShift = d.light;
        return d.w;
    }
    d.frame = host_framecount;
    d.inPos = pos;
    d.inRot = rot;
    d.w     = drawnHandStep(s, hand, handTurn, pos, rot, lightShift);
    // (vrfeel2) A headset's hand resting on its ledge's top: the last word on its place (a hand easing off its hold on
    // the lip as the mantle begins is kept out of the ledge on the way, not a share of the way).
    // (what it holds is drawn by the hand's visual turn, the weight's spring in it: its shape by that)
    d.w = za::max(d.w, restStep(pins()[hand], hand, cl.stats[protocol::STAT_QVR_CLIMB], pos, s.visualRot[hand]));
    // (vrfeel2: where its controller is drawn, for the rest's look at the hand's own surface next frame)
    pins()[hand].rest.drawnAt    = pos;
    pins()[hand].rest.drawnFrame = host_framecount;
    d.pos                        = pos;
    d.rot                        = rot;
    d.light                      = lightShift;
    return d.w;
}

namespace
{

// vrfeel2 (his VR notes vrmantle 2026-12-12 23:27 and 23:28: with Automatic Mantling "the hands and the weapons very
// easily penetrate the geometry that you're mantling on ... almost my entire arm and almost the entirety of the shotgun
// is inside the wall"). A weapon's hand on a hold it pushed down on was drawn at its controller (climbmomentum: the
// stop it had as it took hold, kept; handpose), the weapon as the controller turned: hanging from it for seconds, the
// hand a little under the top and well in from the lip, the wrist turning the gun down into the block and the forearm
// coming up to it through the block's corner (his take: the shotgun 34 cm, the fist 9 cm and the forearm 19 cm deep).
// And once the mantle began, every hand was let go to its controller, which the body carries through the ledge as it
// goes up and over. Now such a hand rests on the top (display only: the hold, the lift and the mantle are the server's,
// by the controllers):
//   - its wrist no further in from the lip than vr_climbrest_in while the shoulder is under the top (the forearm comes
//     up outside the face), as far in as the controller by the time the shoulder is an upper arm over it;
//   - lifted on the top there (vr_climbrest_lift over it), and as far again as what it holds needs to lie on the top
//     (its model's points, turned as the controller has it: the aim is the player's own; never turned for him);
//   - what is still in the level then (a wall over the top) back out the way the ledge faces.
// Eased in as it takes hold (pinInTime) and back to the tracked hand once the mantle is over (pinOutTime); the lift and
// the way back themselves eased (restEase: a point of the weapon coming in over the lip is no pop).
constexpr float restProbe  = 24.f;  // units: how far over a point the top is looked for, and how far back out a way out
constexpr float restEase   = 0.03f; // seconds (time constant) the lift and the way back out follow what is needed
constexpr float restEaseUp = 0.012f; // ... the lift going up
constexpr float restClear  = 0.4f;   // units what the hand holds is kept off a surface (handpose's gunMargin)

// How far the point `q` has to rise to be `clear` over the level's surface over it (0: nothing over it within
// restProbe, or all of it solid: no way up).
[[nodiscard]] float restLiftOf(const glm::vec3& q, float top, float clear)
{
    const glm::vec3 from{q.x, q.y, za::max(q.z, top) + restProbe};
    const glm::vec3 to{q.x, q.y, q.z - clear};
    const trace_t   tr = worldtrace::world(from, to);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
    {
        return 0.f;
    }
    return za::max(0.f, from.z + (to.z - from.z) * tr.fraction + clear - q.z);
}

// The drawn hand's place resting on its ledge's top, from its controller's (`pos`, turned `rot`).
[[nodiscard]] glm::vec3 restPlace(Pin::Rest& r, int hand, const glm::vec3& pos, const glm::vec3& rot, float dt, bool fresh, float pinned)
{
    const glm::vec3 in  = qvr::geom::safeNormalize(glm::vec3{-r.out.x, -r.out.y, 0.f}, glm::vec3{1.f, 0.f, 0.f});
    const float     top = r.at.z;
    glm::vec3       p   = pos;
    // The wrist by the lip while the shoulder is under the top.
    float free = 1.f;
    {
        avatar::Shoulder sh;
        float            upper = 0.f, fore = 0.f;
        if (avatar::shoulderLastPosed(hand, sh) && avatar::armBones(hand, upper, fore) && upper > 0.f)
        {
            const float k = za::clamp((sh.joint.z - top) / upper, 0.f, 1.f);
            free          = k * k * (3.f - 2.f * k);
        }
    }
    const float near = za::clamp(vr_climbrest_in.value, -8.f, 32.f);
    if (const float over = glm::dot(p - r.at, in); over > near)
    {
        // (not a hand its pin has on the lip, an empty hand's hold: `pinned`, its share; the pin's place is the lip's)
        p -= in * ((over - near) * (1.f - free) * (1.f - pinned));
    }
    // On the top, with what it holds.
    float                  lift = restLiftOf(p, top, za::clamp(vr_climbrest_lift.value, 0.f, 8.f));
    za::Vector<glm::vec3>& pts  = restScratch().points;
    // (Its shape in the hand, turned as the controller is now; a weapon the shape knows nothing of -- the nailgun: its
    // drawn model is not the held one's -- as it was drawn last frame, from the hand as drawn then.)
    if (glm::vec3 from{0.f}; !qvr::modelcollide::weaponShape(hand, rot, pts) && armedHand(hand) &&
                             qvr::modelcollide::drawnWeaponPoints(hand, pts, from))
    {
        for (glm::vec3& o : pts)
        {
            o -= from;
        }
    }
    for (const glm::vec3& o : pts)
    {
        lift = za::max(lift, restLiftOf(p + o, top, restClear));
    }
    // And the hand itself: its mesh as last drawn (a closed fist's fingers hang 4 units under its controller's point,
    // its wrist end is where the forearm meets the lip), from where its controller was drawn then; every third vertex.
    if (za::Vector<glm::vec4>& surface = restScratch().surface;
        r.prevOk && qvr::view::drawnHandSurface(hand, surface, nullptr, 3))
    {
        // A ledge's top starts at its lip, not necessarily at the controller.
        // In each height band keep the point furthest over the lip. Also keep
        // the lowest point on either side of the palm for sloping tops.
        const glm::vec2 along{-in.y, in.x};
        glm::vec3       support[18];
        float           score[18];
        unsigned        used = 0;
        const auto      keep = [&](int i, const glm::vec3& q, float value)
        {
            if (!(used & (1u << i)) || value > score[i])
            {
                used |= 1u << i;
                score[i]   = value;
                support[i] = q;
            }
        };
        for (const glm::vec4& v : surface)
        {
            const glm::vec3 d    = glm::vec3{v} - r.prevAt;
            const int       band = static_cast<int>(za::clamp(2.f * d.z + 12.f, 0.f, 15.f));
            keep(band, p + d, glm::dot(d, in));
            keep(glm::dot(glm::vec2{d}, along) < 0.f ? 16 : 17, p + d, -d.z);
        }
        for (int i = 0; i < 18; ++i)
        {
            if (used & (1u << i))
            {
                lift = za::max(lift, restLiftOf(support[i], top, restClear));
            }
        }
        surface.clear();
    }
    const float follow = fresh ? 1.f : dt > 0.f ? 1.f - za::exp(-dt / restEase) : 0.f;
    // (up, sooner: a hand still coming down as it takes hold is not left in the top behind the ease)
    r.lift += (lift - r.lift) * (fresh ? 1.f : lift > r.lift && dt > 0.f ? 1.f - za::exp(-dt / restEaseUp) : follow);
    // Out of what is over the top: what is still in the level lifted all the way (not as far as the lift has eased:
    // the way back answered the lift's lag, 8 units out and in again as his wrist turned the gun down).
    float           back = 0.f;
    const glm::vec3 lifted{p.x, p.y, p.z + lift};
    for (const glm::vec3& o : pts)
    {
        const glm::vec3 q = lifted + o;
        // A world trace ignores brushes containing its start. Test the same map
        // solid (including carves) directly. The back-out sweep still meets movers.
        if (worldtrace::clientContents(q) != CONTENTS_SOLID)
        {
            continue;
        }
        const glm::vec3 from = q - in * restProbe;
        if (const trace_t tr = worldtrace::world(from, q); !tr.startsolid && !tr.allsolid && tr.fraction < 1.f)
        {
            back = za::max(back, (1.f - tr.fraction) * restProbe + restClear);
        }
    }
    r.back += (back - r.back) * follow;
    pts.clear();
    p.z += r.lift;
    return p - in * r.back;
}

// The rest's step for `hand` (headset play): the drawn hand's place moved onto its ledge's top; its share (0: not
// resting, `pos` as it was).
float restStep(Pin& pin, int hand, int bits, glm::vec3& pos, const glm::vec3& rot)
{
    using namespace protocol;
    Pin::Rest&  r  = pin.rest;
    const float dt = r.last >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - r.last, 0.1)) : 0.f;
    r.last         = vr_gametime;
    r.shift        = glm::vec3{0.f};
    if (r.drawnFrame != host_framecount) // (this frame's first call: the last call's place is the frame before's)
    {
        r.prevOk = r.drawnFrame == host_framecount - 1;
        r.prevAt = r.drawnAt;
    }
#ifndef QVR_NO_TESTS
    // (vr_climb_debug_drawn 3: the log with the hands as they were drawn before, at their controllers: its "before")
    if (flatplay::active() || vr_climb_debug_drawn.value >= 3.f)
#else
    if (flatplay::active())
#endif
    {
        r = Pin::Rest{};
        return 0.f;
    }
    const bool holds   = (bits & (1 << hand)) != 0;
    const bool pushed  = holds && ((bits >> (2 + 6 * hand)) & supportSerialBit) != 0;
    const bool mantles = (bits & mantleStatBit) != 0;
    if (pushed || (holds && pin.thickness <= 0.f && pin.weight > 0.f)) // (a ledge's hold: no rope's, no rung's)
    {
        const int   first = hand ? STAT_QVR_CLIMBMAINX : STAT_QVR_CLIMBOFFX;
        const float yaw   = static_cast<float>((bits >> (14 + 8 * hand)) & 255) / yawSteps * glm::two_pi<float>();
        r.known           = true;
        r.out             = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
        r.at              = glm::vec3{static_cast<float>(cl.stats[first]),
                                      static_cast<float>(cl.stats[first + 1]),
                                      static_cast<float>(cl.stats[first + 2])} /
                            statScale;
    }
    else if (holds || (!mantles && r.weight <= 0.f))
    {
        r.known = false;
    }
    const bool on    = r.known &&
                       (pushed || (mantles && !holds)); // (an empty hand pushing too: its fist on the top, not in it)
    const bool fresh = r.weight <= 0.f;
    r.weight         = on ? za::min(1.f, r.weight + dt / pinInTime) : za::max(0.f, r.weight - dt / pinOutTime);
    if (!r.known || (r.weight <= 0.f && !on))
    {
        r.weight = r.lift = r.back = 0.f;
        return 0.f;
    }
    // (The way up comes in three times as fast as the way along the top: a hand that took hold already in the top, a
    // weapon slammed down on it, is out of it in a frame or two; the 8 units to the lip are no pop.)
    const float w  = r.weight * r.weight * (3.f - 2.f * r.weight);
    const float up = za::min(1.f, r.weight * 3.f);
    // (an empty hand taking its hold is its pin's all the way to the lip, at the pin's pace)
    const float held = holds && !armedHand(hand)
                           ? 1.f
                           : pin.weight * pin.weight * (3.f - 2.f * pin.weight) * (pin.plant.on ? pin.plant.keep : 1.f);
    const glm::vec3 move = restPlace(r, hand, pos, rot, dt, fresh, held) - pos;
    r.shift              = glm::vec3{move.x * w, move.y * w, move.z * (on ? up * up * (3.f - 2.f * up) : w)};
    pos += r.shift;
    return w;
}

} // namespace

bool qvr::climb::mantleArmedHand(int hand)
{
    if (hand < 0 || hand > 1 || !armedHand(hand))
    {
        return false;
    }
    const int  bits = cl.stats[protocol::STAT_QVR_CLIMB];
    const Pin& pin  = pins()[hand];
    return ((bits & (1 << hand)) != 0 && plantMantle(bits) && plantArmedShown()) ||
           (pin.plant.on && pin.weight > 0.f) || pin.rest.weight > 0.f; // (vrfeel2: a headset's, resting on the top)
}

glm::vec3 qvr::climb::restShift(int hand)
{
    return hand == 0 || hand == 1 ? pins()[hand].rest.shift : glm::vec3{0.f};
}

float qvr::climb::drawnHandStep(const hands::State& s,
                                int                 hand,
                                const glm::mat3&    handTurn,
                                glm::vec3&          pos,
                                glm::vec3&          rot,
                                glm::vec3&          lightShift)
{
    using namespace protocol;
    Pin&        pin = pins()[hand];
    const float dt  = pin.last >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - pin.last, 0.1)) : 0.f;
    pin.last        = vr_gametime;
    const int bits  = cl.stats[STAT_QVR_CLIMB];
    // (mantleanim) An armed hand on a flat mantle's ledge is drawn there only where vr_flat_mantle_armed says (in first
    // person it keeps its weapon where it was).
    // (pin.plant kept as it was while the hand eases off after the mantle: mantlePlant sets it again on a ledge's hold.
    // ropefix5, his flat notes 2026-12-02: kept on, it was never cleared after the ease, and a rope's or a rung's hold
    // never calls mantlePlant: the next rope's hands were drawn at the push off's keep (0: their own places, off the
    // rope, the arms posed to them), until another ledge. Now cleared on those holds and once the hand is back.)
    const bool armedHidden = (plantMantle(bits) && armedHand(hand) && !plantArmedShown()) ||
                             (((bits >> (2 + 6 * hand)) & supportSerialBit) && armedHand(hand)); // (climbmomentum: a
                                                                                                 // weapon pushed on a top)
    if ((bits & (1 << hand)) && !armedHidden)
    {
        const int       first = hand ? STAT_QVR_CLIMBMAINX : STAT_QVR_CLIMBOFFX;
        const float     yaw   = static_cast<float>((bits >> (14 + 8 * hand)) & 255) / yawSteps * glm::two_pi<float>();
        const glm::vec3 out{za::cos(yaw), za::sin(yaw), 0.f};
        const glm::vec3 at = glm::vec3{static_cast<float>(cl.stats[first]),
                                       static_cast<float>(cl.stats[first + 1]),
                                       static_cast<float>(cl.stats[first + 2])} /
                             statScale;
        // (ropes4: a rope's, on it; ropes5: on the rope as drawn this frame, not the server's hold a tick old: no
        // step a server frame in the hand, no gap where the drawn rope is between messages or bent off the line)
        glm::vec3 hold{0.f};
        glm::vec3 ropeUp{0.f};
        glm::vec3 axis{0.f};
        float     thick         = 0.f;
        glm::vec3 palmOut       = out;
        bool      onUprightRope = false; // (ropeclimb2) on a rope or pole, not under a monkey traverse's
        bool      rung          = false; // (tutorial) on a thin round rung (rungAt)
        bool      onBar         = false; // (ropeclimb3d) flat-screen play under a monkey traverse's bar faced along it
        glm::vec3 barSide{0.f};          // (ropeclimb3d) its hand's own side (barPalmDown)
        const int holdSerial = (bits >> (2 + 6 * hand)) & 63;
        // (ropejitter) The same hold drawn on a rope last frame: kept on it further off (ropeHoldKeep), not dropped to
        // the server's hold a moment and back (the hand off the rope and on again).
        const bool keptOnRope = pin.weight > 0.f && holdSerial == pin.serial && pin.thickness > 0.f && !pin.toRung;
        if (ropePalm(at, out, hold, &ropeUp, &axis, &thick, &palmOut, keptOnRope))
        {
            // (ropeslide) Under a monkey traverse's rope or on an upright one: by the palm's way out from the rope
            // here (ropeUnderBelow), which follows the rope's line at the hold. Sliding down a swaying rope that line
            // kinks up to ~70 degrees for a frame or two as the hold passes a bend, and the hand was taken as under a
            // bar a frame in six (the elbow's pole flipped from the rope's wide flare to the bar's: a 3-unit pop, the
            // hand regripped). A hold the hand has come onto keeps the way it was taken with.
            if (!keptOnRope || pin.along < 1.f)
            {
                pin.under = palmOut.z < ropeUnderBelow;
            }
            if (pin.under)
            {
                // (ropes8b: under a monkey traverse's rope) (ropes14: VR keeps the grip it took; the support grip over it)
                const bool fresh = pin.weight <= 0.f || holdSerial != pin.serial;
                ropeUp           = monkeyGrip(hand, anglesAxes(rot) * handTurn, fresh, palmOut, ropeUp);
                onBar            = barPalmDown(hand, axis, ropeUp, hold, palmOut, barSide); // (ropeclimb3d)
                monkeySupport(s, hand, dt, axis, ropeUp, hold, palmOut);
                if (onBar)
                {
                    barLean(pin, hand, dt, palmOut, ropeUp);
                }
                else
                {
                    pin.barLean = 0.f;
                }
            }
            else
            {
                pin.keepSign  = 0.f;
                pin.support   = 0.f;
                pin.supportOn = false;
                // (ropewrist) On an upright one: the hand round it on its shoulder's side (ropeSideOut), as far from
                // its axis. (ropeclimb3: flat-screen play's along its forearm, ropeArmOut)
                glm::vec3 shoulders[2];
                avatar::restShoulders(s, shoulders);
                const float reach = glm::length(hold - axis);
                palmOut           = flatplay::active()
                                        ? ropeArmOut(pin, hand, dt, palmOut, ropeUp, axis, shoulders[hand])
                                        : ropeSideOut(palmOut, ropeUp, axis, shoulders[hand], vr_rope_hand_yaw.value);
                hold              = axis + palmOut * reach;
                onUprightRope     = true;
            }
            pin.offset    = hold - at;
            pin.axis      = axis - hold;
            pin.thickness = thick;
            pin.plant     = Pin::Plant{}; // (ropefix5: no mantle's plant on a rope)
        }
        else if (rungAt(pin, at, out, holdSerial, axis, thick))
        {
            pin.plant = Pin::Plant{}; // (ropefix5: nor on a rung)
            // (tutorial) On a thin round rung: gripped round it as a level pole is (the rung through the fist, the
            // knuckles over it, the palm away from him), the palm's middle out from its axis as on a rope, under it
            // turned vr_climb_rung_tilt towards him. (Display only: the hold, the pull and the climb are the ledge's.)
            const float tilt = glm::radians(za::clamp(vr_climb_rung_tilt.value, 0.f, 135.f));
            palmOut          = out * za::sin(tilt) - glm::vec3{0.f, 0.f, za::cos(tilt)};
            ropeUp           = rungUp(hand, out, palmOut, tilt);
            hold             = axis + palmOut * za::max(ropeHandOut * units::metresToUnits(), ropeHandSurface * thick);
            pin.keepSign     = 0.f;
            pin.support      = 0.f;
            pin.supportOn    = false;
            pin.offset       = hold - at;
            pin.axis         = axis - hold;
            pin.thickness    = thick;
            rung             = true;
        }
        else
        {
            pin.thickness = 0.f;
            pin.offset    = handOffset(out, hand);
            hold          = at + pin.offset;
            if (mantlePlant(pin, hand, bits, holdSerial, at, out, dt, hold))
            {
                pin.offset = hold - at;
            }
        }
        // (flatfb1124b, his flat note 2026-11-24: "the arms/IK jitter" sliding down) Sliding: the grip kept as it was when
        // the slide began, sliding down with him (its place from the body, its turn), not the server's hold, a tick's step
        // a frame against the body's smooth fall, put each frame on the rope as drawn (the nearest point of it there): the
        // rope sways a few units a frame under the sliding holds, so the hand only follows its sway eased (slideRopeEase),
        // never shaking with it. Let go of the slide, the hand glides back onto its hold (as onto a new one).
        // (Begun on a hold on an upright or slanted rope; kept while the slide lasts on the same hold, wherever the server's
        // hold is meanwhile: a frame it is off the drawn rope (ropeHoldNear) must not let go of the lock.)
        const bool lockSlide = (bits & slideStatBit) != 0 && pin.weight >= 1.f && holdSerial == pin.serial && !rung &&
                               (pin.slideLocked || (pin.thickness > 0.f && palmOut.z >= -0.5f));
        if (vr_climb_debug.value >= 2.f && pin.slideLocked && !lockSlide)
        {
            Con_Printf("climb: slide lock %s let go: slide %d, weight %.2f, serial %d (was %d)\n",
                       handName(hand),
                       (bits & slideStatBit) != 0 ? 1 : 0,
                       pin.weight,
                       holdSerial,
                       pin.serial);
        }
        if (lockSlide)
        {
            if (!pin.slideLocked)
            {
                pin.slideLocked = true;
                pin.slideFrom   = pin.hold() - s.playerOrigin;
                pin.slideOut    = pin.toOut;
                pin.slideUp     = pin.toUp;
                pin.slideRope   = glm::vec3{0.f};
                pin.slideIn = pin.slideReach = 0.f;
            }
            // (climbfix, his flat note 2026-11-25: "the hand sometimes visually detaches from the wrist" in a quick
            // slide) The crouch lowers the shoulders under the locked hands: the hands come down the rope by
            // vr_flat_rope_slide_hands_in (eased in, slideInEase), and on by as much as the arm fell short of the wrist
            // last frame, so it never does for long; each at most slideInStep a frame (the palm's move smooth).
            {
                const float want = za::clamp(vr_flat_rope_slide_hands_in.value, 0.f, 24.f);
                const float gap  = avatar::armWristGap(hand);
                // (0: off, the hands where they were locked, as before)
                pin.slideReach = want <= 0.f ? 0.f
                                             : za::min(pin.slideReach + (gap > slideGapSlack && dt > 0.f ? gap : 0.f),
                                                       slideReachMost);
                const float target = want + pin.slideReach;
                const float step   = (target - pin.slideIn) * za::min(1.f, dt / slideInEase);
                pin.slideIn += za::clamp(step, -slideInStep, slideInStep);
            }
            const glm::vec3 locked = s.playerOrigin + pin.slideFrom - glm::vec3{0.f, 0.f, pin.slideIn};
            glm::vec3       onRope{0.f};
            glm::vec3       ropeAxis{0.f};
            float           ropeThick = 0.f;
            // (Far from the rope there, as by its free end swinging out below the holds: the hand stays where it was on it.)
            if (ropePalm(locked, pin.slideOut, onRope, nullptr, &ropeAxis, &ropeThick, nullptr) &&
                glm::distance(onRope, locked + pin.slideRope) <= slideRopeFar)
            {
                pin.slideRope += (onRope - locked - pin.slideRope) * za::min(1.f, dt / slideRopeEase);
                hold          = locked + pin.slideRope;
                pin.axis      = ropeAxis - onRope; // (the rope's axis from the palm, as it is drawn there)
                pin.thickness = ropeThick;
            }
            else
            {
                hold = locked + pin.slideRope;
            }
            pin.offset = hold - at;
            palmOut    = pin.slideOut;
            ropeUp     = pin.slideUp;
            if (vr_climb_debug.value >= 2.f)
            {
                const glm::vec3 l = locked - s.playerOrigin, r = onRope - s.playerOrigin, d = hold - s.playerOrigin;
                Con_Printf("climb: slide lock %s: locked %.2f %.2f %.2f, the rope there %.2f %.2f %.2f, drawn %.2f %.2f %.2f (from the body)\n",
                           handName(hand),
                           l.x,
                           l.y,
                           l.z,
                           r.x,
                           r.y,
                           r.z,
                           d.x,
                           d.y,
                           d.z);
            }
        }
        else if (pin.slideLocked)
        {
            pin.slideLocked = false;
            pin.from        = pin.hold();
            pin.along       = 0.f;
            pin.inTime      = easeTime(glm::distance(hold, pin.from));
        }
        const int serial = holdSerial;
        pin.bar          = onBar; // (ropeclimb3d)
        if (!onUprightRope || !flatplay::active())
        {
            // (ropeclimb3: ropeArmOut's only; ropeclimb3d: on a bar faced along it none, vr_flat_rope_bar_palm_down's
            // turn all of it: vr_rope_hand_pitch would turn the knuckles back up over it)
            pin.slant  = onBar ? 0.f : -1.f;
            pin.armOut = glm::vec3{0.f};
        }
        if (pin.weight <= 0.f || !(onUprightRope || onBar) || !flatplay::active())
        {
            pin.arc    = 0.f;
            pin.arcWay = glm::vec3{0.f};
        }
        if (pin.weight <= 0.f)
        {
            pin.from = pin.to = hold;
            pin.fromOut       = palmOut;
            pin.fromUp        = ropeUp;
            pin.fromRung      = rung;
            pin.along         = 1.f;
            const float dist  = glm::distance(hold, hands::palmPoint(s, hand));
            pin.inTime        = easeTime(dist);
            // (climbhands, his flat note 2026-12-03: "smoothly but quickly make the off-hand leave the weapon and grab
            // the rope") A hand drawn on the other hand's weapon's grip (a weapon held in both hands, or flat play's
            // stance on its hotspot; the grip lets go as the server's hold arrives, vr_held.cpp handEmpty) comes off it
            // onto the hold over vr_climb_2h_release_time, and back after (below): flat and VR alike.
            pin.fromGrip = twohand::drawnTransition(1 - hand) > 0.f;
            if (pin.fromGrip)
            {
                pin.inTime = za::max(pin.inTime, climbGripRelease());
            }
            if (vr_climb_debug.value >= 3.f)
            {
                Con_Printf("climb: drawn %s hand eases onto its hold in %.3f s (%.1f cm)\n",
                           handName(hand),
                           pin.inTime,
                           dist / units::metresToUnits() * 100.f);
            }
        }
        else if (serial != pin.serial)
        {
            pin.from     = pin.hold(); // taken again before the hand was back: on to the new hold
            pin.fromOut  = glm::normalize(glm::mix(pin.fromOut, pin.toOut, pin.eased()) + glm::vec3{1e-4f, 0.f, 0.f});
            pin.fromUp   = pin.toUp;
            pin.fromRung = pin.toRung;
            pin.along    = 0.f;
            pin.inTime   = easeTime(glm::distance(hold, pin.from));
            // (ropeclimb2) Flat-screen hand over hand up or down an upright rope or pole: on to the new hold within
            // vr_flat_rope_reach_time (ropeclimb3; was 0.08), so the hand is there, over (or under) the other, before
            // the other moves on; arcing off the rope on the way (flatReachArc), not sliding up it.
            if (onUprightRope && flatplay::active())
            {
                pin.inTime = za::min(pin.inTime, za::clamp(vr_flat_rope_reach_time.value, 0.03f, 0.3f));
                pin.arc    = flatReachArc;
                pin.arcWay = glm::vec3{0.f};
            }
            else if (onBar)
            {
                // (ropeclimb3d) along a bar: past the other hand beside it, out to its own side and down
                pin.arc    = flatBarArc;
                pin.arcWay = qvr::geom::safeNormalize(barSide + glm::vec3{0.f, 0.f, -flatBarArcDown}, barSide);
            }
        }
        pin.to     = hold; // (a hold on a moving brush model moves)
        pin.toOut  = palmOut;
        pin.toUp   = ropeUp;
        pin.toRung = rung;
        pin.serial = serial;
        pin.along  = za::min(1.f, pin.along + dt / pin.inTime);
        pin.weight = za::min(1.f, pin.weight + dt / pin.inTime);
        pin.body   = s.playerOrigin;
    }
    else
    {
        // (climbhands: a hand that came off a two-handed grip goes back to it over vr_climb_2h_release_time)
        if (pin.fromGrip && pin.weight > 0.f)
        {
            // (bugsweep) the hold let go goes with the body, not left in the world: off the grip's way back only the
            // ease moves the hand against the other hand (a jump off a rope moved it 6 units a frame; the ladder's 2)
            const glm::vec3 moved = s.playerOrigin - pin.body;
            pin.from += moved;
            pin.to += moved;
        }
        pin.body   = s.playerOrigin;
        pin.weight = za::max(0.f, pin.weight - dt / (pin.fromGrip ? climbGripRelease() : pinOutTime));
        pin.along  = za::min(1.f, pin.along + dt / pinInTime);
    }
    if (pin.weight <= 0.f)
    {
        // (ropefix5) Back at its own place: the mantle's plant is over (kept, it took the next hold's share away)
        pin.plant = Pin::Plant{};
        return 0.f;
    }
    // (mantleanim: a flat mantle's hand pushing off the ledge eases back to its own place by the plant's keep)
    const float w = pin.weight * pin.weight * (3.f - 2.f * pin.weight) * (pin.plant.on ? pin.plant.keep : 1.f);

    // The hand's turn: the hold's (facing it), blended towards the controller's by vr_climb_hand_turn_blend (1: the
    // controller's, as it was), eased in and out with the hand's place.
    const glm::mat3 drawn    = anglesAxes(rot) * handTurn;
    const bool      mirrored = hand == 0; // (the off hand: the left hand's model, as vr_view.cpp draws it)
    const glm::quat onFrom   = glm::quat_cast(turnOn(pin.fromOut, pin.fromUp, mirrored, pin.fromRung, pin.slant)),
                    onTo     = glm::quat_cast(turnOn(pin.toOut, pin.toUp, mirrored, pin.toRung, pin.slant));
    const glm::quat qDrawn   = glm::normalize(glm::quat_cast(drawn));
    const glm::quat qHold    = glm::normalize(glm::slerp(onFrom, onTo, pin.eased()));
    glm::quat       qBlend   = glm::slerp(qHold, qDrawn, CLAMP(0.f, vr_climb_hand_turn_blend.value, 1.f));
    if (pin.plant.on)
    {
        // (mantleanim) The palm laid flat on the top; an armed hand's weapon level along the ledge, held as aimed there
        // (its controller turned to look along it: the hand's own turn on it).
        const glm::vec3 up{0.f, 0.f, 1.f};
        const glm::vec3 in = qvr::geom::safeNormalize(glm::vec3{-pin.toOut.x, -pin.toOut.y, 0.f}, glm::vec3{1.f, 0.f, 0.f});
        const glm::quat onLedge = glm::normalize(glm::quat_cast(
            pin.plant.armed ? glm::mat3{in, glm::cross(up, in), up} * handTurn : flatPalmTurn(pin.toOut, mirrored)));
        // (mantle4: "the elbows/wrists still bend very unnaturally") An empty hand reaching up onto the lip grips it as
        // a hold (the fingers over it, the hand along the arm reaching up: the palm laid flat on the top there bent the
        // wrist 110 degrees), turned flat as he rises over it (mantlePlant's flat).
        qBlend = pin.plant.armed ? onLedge : glm::normalize(glm::slerp(qBlend, onLedge, pin.plant.flat));
    }
    rot = axesAngles(glm::mat3_cast(glm::normalize(glm::slerp(qDrawn, qBlend, w))) * glm::transpose(handTurn));

    // The palm's middle on the hold (the palm where the hand, so turned, has it).
    const glm::vec3 palm   = s.palmValid[hand] ? hands::redirect(s.palmLocal[hand], rot) : glm::vec3{0.f};
    const glm::vec3 pinned = pin.hold() - palm;
    // (mantle4, his flat note 2026-12-01: "the elbows/wrists still bend very unnaturally") The hand's own place goes in
    // with the body leant over a flat mantle's ledge (mantleLean; none otherwise): easing onto the ledge or back off
    // it, the arm keeps its shape against the leant shoulders. (Before, the shoulders went up to 23 units in past the
    // hand's own place: the elbow folded to 11 degrees and the wrist bent 125 as the hand came on and went back.)
    const glm::vec3 lean = seat::part<Pins>(seat::current(), seat::Part::ClimbPins).lean;
    pos                  = glm::mix(pos + lean, pinned, w);
    if (vr_climb_debug.value >= 3.f)
    {
        // The drawn arm's shoulder (last frame's pose) against the server's estimate ("climbshoulder").
        avatar::Shoulder sh;
        if (avatar::shoulder(hand, sh))
        {
            Con_Printf("climbarm %s shoulder %.1f %.1f %.1f palm %.1f %.1f %.1f: %.1f units\n",
                       handName(hand),
                       sh.joint.x,
                       sh.joint.y,
                       sh.joint.z,
                       pin.hold().x,
                       pin.hold().y,
                       pin.hold().z,
                       glm::distance(sh.joint, pin.hold()));
        }
    }
    lightShift = -w * pin.offset;
    return w;
}

bool qvr::climb::flatBarHand(int hand)
{
    return hand >= 0 && hand <= 1 && pins()[hand].weight > 0.f && pins()[hand].bar;
}

bool qvr::climb::ropeLine(int hand, glm::vec3& at, glm::vec3& up, float& thickness, float& weight)
{
    // (a round rung's grip is no rope's: rungHeld, gripLine)
    return hand >= 0 && hand <= 1 && !pins()[hand].toRung && gripLine(hand, at, up, thickness, weight);
}

bool qvr::climb::gripLine(int hand, glm::vec3& at, glm::vec3& up, float& thickness, float& weight)
{
    if (hand < 0 || hand > 1 || pins()[hand].weight <= 0.f || pins()[hand].thickness <= 0.f ||
        glm::length(pins()[hand].toUp) < 0.5f)
    {
        return false;
    }
    const Pin& pin = pins()[hand];
    at             = pin.hold() + pin.axis;
    up             = glm::normalize(pin.toUp);
    thickness      = pin.thickness;
    weight         = pin.weight * pin.weight * (3.f - 2.f * pin.weight);
    return true;
}

float qvr::climb::ropeHandPitch(int hand)
{
    // (ropeclimb3: flat-screen play's follows the forearm, Pin::slant; vr_flat_rope_wrist_slant at most)
    if (hand >= 0 && hand <= 1 && pins()[hand].slant >= 0.f)
    {
        return pins()[hand].slant;
    }
    return flatplay::active() ? za::clamp(vr_flat_rope_wrist_slant.value, 0.f, 60.f)
                              : za::clamp(vr_rope_hand_pitch.value, 0.f, 45.f);
}

bool qvr::climb::ropePitch(int hand, glm::mat3& turn)
{
    glm::vec3 at, up;
    float     thick = 0.f, weight = 0.f;
    const int grip = static_cast<int>(vr_rope_hand_grip.value);
    if (!ropeLine(hand, at, up, thick, weight) || !(grip >= 2 || (grip == 1 && flatplay::active())))
    {
        return false;
    }
    const Pin&      pin = pins()[hand];
    const glm::vec3 out = qvr::geom::safeNormalize(glm::mix(pin.fromOut, pin.toOut, pin.eased()), pin.toOut);
    turn                = ropePitchTurn(out, up, pin.slant);
    // (ropeclimb2, his flat note 2026-12-01: "what I really wanted was a roll variable so that the wrist is more
    // relaxed") Then rolled by vr_rope_hand_roll about the fist's front (the knuckles' way, in line with the forearm:
    // the forearm's twist), the thumb's side up the rope tipped out towards the hand's own side (the main hand's right,
    // the off hand's left; < 0 in, towards the body's middle).
    if (const float roll = glm::radians(ropeHandRoll());
        za::abs(roll) > 1e-4f && out.z > -0.5f) // (not under a monkey traverse's)
    {
        const glm::vec3 front = turn * gripAxes(out, up)[0];
        turn                  = glm::mat3_cast(glm::angleAxis(hand == 1 ? roll : -roll, front)) * turn;
    }
    return true;
}

float qvr::climb::ropeHandRoll()
{
    return flatplay::active() ? za::clamp(vr_flat_rope_wrist_roll.value, -45.f, 45.f)
                              : za::clamp(vr_rope_hand_roll.value, -60.f, 60.f);
}

float qvr::climb::drawnShare(int hand)
{
    if (hand < 0 || hand > 1 || pins()[hand].weight <= 0.f)
    {
        return 0.f;
    }
    const Pin&  p = pins()[hand];
    const float w = p.weight;
    return w * w * (3.f - 2.f * w) * (p.plant.on ? p.plant.keep : 1.f);
}

float qvr::climb::drawnAlong(int hand)
{
    return hand < 0 || hand > 1 ? 1.f : pins()[hand].along;
}

float qvr::climb::mantleArms(int hand)
{
    if (hand < 0 || hand > 1 || !pins()[hand].plant.on)
    {
        return 0.f;
    }
    return drawnShare(hand);
}

float qvr::climb::mantleElbow(int hand, glm::vec3& elbow)
{
    if (hand < 0 || hand > 1 || !pins()[hand].plant.on || !pins()[hand].plant.planted)
    {
        return 0.f;
    }
    elbow = pins()[hand].plant.elbow;
    return drawnShare(hand) * pins()[hand].plant.elbowWeight;
}

glm::vec3 qvr::climb::mantleLean(const glm::vec3& head)
{
    using namespace protocol;
    Pins&       all = seat::part<Pins>(seat::current(), seat::Part::ClimbPins);
    const float dt  = all.leanLast >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - all.leanLast, 0.1)) : 0.f;
    all.leanLast    = vr_gametime;
    const int bits  = cl.stats[STAT_QVR_CLIMB];
    glm::vec3 want{0.f};
    const int h = (bits & 2) ? 1 : 0;
    if (plantMantle(bits) && plantBodyShown() && (bits & 3) != 0)
    {
        const int       first = h ? STAT_QVR_CLIMBMAINX : STAT_QVR_CLIMBOFFX;
        const float     yaw   = static_cast<float>((bits >> (14 + 8 * h)) & 255) / yawSteps * glm::two_pi<float>();
        const glm::vec3 out{za::cos(yaw), za::sin(yaw), 0.f};
        const glm::vec3 at = glm::vec3{static_cast<float>(cl.stats[first]),
                                       static_cast<float>(cl.stats[first + 1]),
                                       static_cast<float>(cl.stats[first + 2])} /
                             statScale;
        // (the shoulders, as last posed less the lean they had, out from the lip: to leanShoulders out of it, near
        // enough for the elbows to go down on the top, the trunk bent forward over it (vr_flat_mantle_pitch) and the
        // hips back off the face; going over, less and less. The head's place before the body was first posed.)
        // (mantleelbow: last frame's shoulders -- called from pose(), after this frame's hide(), avatar::shoulder had
        // none and the head stood in for them always: in first person the body is drawn 5 units behind the eye, the
        // shoulders stayed 7 out of the lip and the planted elbows 4 over their place on the top, out of reach)
        constexpr float leanShoulders = 2.f;
        glm::vec3       from          = head;
        if (avatar::Shoulder s0, s1; avatar::shoulderLastPosed(0, s0) && avatar::shoulderLastPosed(1, s1))
        {
            from = (s0.joint + s1.joint) * 0.5f - all.lean;
        }
        // (mantle4, his flat note 2026-12-01: the elbows bend very unnaturally) Under the top the shoulders stay
        // leanBelow out from the lip, the chest against the face, so the arms fold with room as he rises past the hands
        // there (2 out, the elbows folded to 22 degrees and the wrists bent 110 as the shoulders passed the lip); in to
        // leanShoulders as they rise over it towards vr_flat_mantle_elbow_rise of the upper arm (the forearms go down).
        constexpr float leanBelow = 11.f;
        float           keepOut   = leanShoulders;
        if (float upper = 0.f, fore = 0.f; avatar::armBones(h, upper, fore) && upper > 0.f)
        {
            const float rise = za::clamp(vr_flat_mantle_elbow_rise.value, 0.f, 1.f) * upper;
            const float k    = za::clamp((from.z - at.z - rise + 0.5f * upper) / (0.5f * upper), 0.f, 1.f);
            keepOut          = glm::mix(leanBelow, leanShoulders, k * k * (3.f - 2.f * k));
        }
        const float outOf = glm::dot(from - at, out) - keepOut;
        want              = -out * za::clamp(outOf, 0.f, za::clamp(vr_flat_mantle_lean.value, 0.f, 32.f));
    }
    constexpr float leanEase = 0.035f; // seconds (time constant): no pop as the mantle starts or ends, in before the shoulders are up
    all.lean += (want - all.lean) * (dt > 0.f ? za::min(1.f, dt / leanEase) : 0.f);
    return all.lean;
}

glm::vec3 qvr::climb::mantleLeanPosed()
{
    return seat::part<Pins>(seat::current(), seat::Part::ClimbPins).lean;
}

glm::vec3 qvr::climb::mantleViewShift(const glm::vec3& eye)
{
    // (The lean stepped here, before this frame's body is posed: pose()'s own call the same frame finds it stepped.)
    const glm::vec3 lean  = mantleLean(eye);
    glm::vec3&      shift = seat::part<Pins>(seat::current(), seat::Part::ClimbPins).viewShift;
    shift                 = glm::vec3{0.f};
    // (Under a hundredth of a unit, none: the lean eases out towards 0 without reaching it, and a trace along a
    // vanishing one divided by its length went to NaN and hung the run.)
    if (glm::length(lean) < 0.01f || flattp::on() || !flatplay::active() || vr_flat_mantle_fp.value == 0.f)
    {
        return shift;
    }
    // (Short of a wall in the way by the near plane's margin and a little: the body's head may lean in against the
    // ledge's face below its top, the eye never through it.)
    constexpr float wallMargin = 6.f;
    const float     len        = glm::length(lean);
    const trace_t   tr         = worldtrace::world(eye, eye + lean * ((len + wallMargin) / len));
    const float     most       = za::max(0.f, tr.fraction * (len + wallMargin) - wallMargin);
    if (vr_climb_debug.value >= 3.f)
    {
        Con_Printf("climb: mantle view lean %.1f, shifted %.1f (eye %.1f %.1f %.1f)\n",
                   len,
                   za::min(len, most),
                   eye.x,
                   eye.y,
                   eye.z);
    }
    shift = lean * (za::min(len, most) / len);
    return shift;
}

glm::vec3 qvr::climb::mantleViewShifted()
{
    return seat::part<Pins>(seat::current(), seat::Part::ClimbPins).viewShift;
}

float qvr::climb::mantleLeanShare()
{
    const Pins& all = seat::part<Pins>(seat::current(), seat::Part::ClimbPins);
    return za::min(1.f, glm::length(all.lean) / za::max(1.f, za::clamp(vr_flat_mantle_lean.value, 0.f, 32.f)));
}

bool qvr::climb::mantlePlanted(int hand, glm::vec3& elbow, float& top, float& share)
{
    if (hand < 0 || hand > 1 || !pins()[hand].plant.on || !pins()[hand].plant.planted)
    {
        return false;
    }
    const Pin::Plant& p = pins()[hand].plant;
    elbow               = p.elbow;
    top                 = p.topZ;
    share               = p.plant * p.keep;
    return true;
}

bool qvr::climb::drawnPalm(int hand, glm::vec3& palm)
{
    if (hand < 0 || hand > 1 || pins()[hand].weight <= 0.f)
    {
        return false;
    }
    palm = pins()[hand].hold();
    return true;
}

bool qvr::climb::drawnBack(int hand, glm::vec3& back, glm::vec3* front)
{
    if (hand < 0 || hand > 1 || pins()[hand].weight <= 0.f)
    {
        return false;
    }
    // (The hand model's left is a right hand's palm side; the off hand's mirrored model has it the other way.)
    const glm::mat3 m = turnOn(pins()[hand].toOut, pins()[hand].toUp, hand == 0, pins()[hand].toRung, pins()[hand].slant);
    back = hand == 0 ? m[1] : -m[1];
    if (front)
    {
        *front = m[0];
    }
    return true;
}

bool qvr::climb::holding(int hand)
{
    return hand >= 0 && hand <= 1 && (cl.stats[protocol::STAT_QVR_CLIMB] & (1 << hand)) != 0;
}

bool qvr::climb::pushHolding(int hand)
{
    return holding(hand) && ((cl.stats[protocol::STAT_QVR_CLIMB] >> (2 + 6 * hand)) & supportSerialBit) != 0;
}

bool qvr::climb::heldAt(int hand, glm::vec3& at, glm::vec3& out)
{
    using namespace protocol;
    if (!holding(hand))
    {
        return false;
    }
    const int   bits  = cl.stats[STAT_QVR_CLIMB];
    const int   first = hand ? STAT_QVR_CLIMBMAINX : STAT_QVR_CLIMBOFFX;
    const float yaw   = static_cast<float>((bits >> (14 + 8 * hand)) & 255) / yawSteps * glm::two_pi<float>();
    out               = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
    at                = glm::vec3{static_cast<float>(cl.stats[first]),
                                  static_cast<float>(cl.stats[first + 1]),
                                  static_cast<float>(cl.stats[first + 2])} /
                        statScale;
    return true;
}

void qvr::climb::stats::registerViewCommands()
{
    Cmd_AddCommand("vr_climb_probe", []() { probeCommand(CL_SeatIndex()); });
    Cmd_AddCommand("vr_climb_try", []() { tryHoldCommand(CL_SeatIndex()); });
}
