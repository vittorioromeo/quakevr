#pragma once
#include "Zancle/Math/Sin.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_flatkick.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::flatkick::pose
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

[[nodiscard]] inline Times timing(float speed, bool stomp = false)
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
[[nodiscard]] inline glm::vec3 levelFwdOf(float yawDeg)
{
    const float y = glm::radians(yawDeg);
    return {za::cos(y), za::sin(y), 0.f};
}
constexpr int testGiveUp = 900;

const Kick& drawn(int seat);
void        sampleAim(int seat, float yaw, float pitch, Kick& k);
Contact     hostedContact(int seat, int actor, const glm::vec3& from, const glm::vec3& to, float radius);
bool        ready(int seat);
int         holdMeets(int seat, float yaw, float aimRel);
bool        holdLanding(int seat);
float       groundBelow(int seat, float& fall);
void        testFrame(TestView view);
void        hitTestFrame(TestView view);
void        testShots(int seat);
void        startKickTest(int seat);
void        startHitTest(int seat);
} // namespace qvr::flatkick::pose
