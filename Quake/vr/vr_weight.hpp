// vr_weight.hpp -- how heavy what the hands hold feels (docs/vr-port/archive/ROUND21.md, "Weight: spring model, stamina, held
// object offsets; explosive boxes" and "Spring only; Weapon Weights and Held Object Weights; weight and damage").
//
// What a hand holds (a weapon, a carried prop, the flashlight) is a rigid body pulled to the tracked hand by a damped
// spring on its place and on its turn, with its mass, its centre of mass off the grip and its inertia about the grip (a
// weapon's Mass, Balance and Length, Weapon Weights; a prop's from its model and Held Object Weights). The arm's
// stiffness is the same for everything, so a heavier thing is slower to follow (it lags, overshoots a little and
// settles), a longer one slower to turn; the arm's force and the wrist's torque are limited, so a heavy thing can't be
// swung as fast as the hand goes. Gravity makes it droop a little (more at arm's length), a hand's acceleration swings
// its centre of mass. Two hands on it are much stiffer and stronger. The drawn hand stays on it: the whole hand moves
// (what it holds, the aim, the melee's points, the arm's IK). Each setting of the spring (Aiming: Spring) is multiplied
// by the thing's own (Weapon Weights, Held Object Weights: 1 by default).
//
// Tired, things weigh more (vr_weight_stamina): below vr_weight_stamina_from of the parry stamina the weight grows
// smoothly to vr_weight_stamina_max times, and vr_weight_stamina_add kg more, at none; an empty hand weighs up to
// vr_weight_stamina_empty kg (a fist: it lags its controller as a held thing does; not on a hold or steadying a weapon).
// See vr_fatigue.hpp for the tired arms' shake.
//
// The mass also changes the melee's and the throws' damage (damageMultiplier) and, for heavy things, lowers their speed
// thresholds (leniency): the QC reads both (weightdamage, weightleniency builtins).

#pragma once

#include <glm/vec3.hpp>
namespace qvr
{
class SeatCtx;
}

namespace qvr::hands
{
struct State;
}

#include "Zancle/Base/IntTypes.hpp"


namespace qvr::weight
{

// The stamina's weight multiplier (1 at or above the threshold, vr_weight_stamina_max with none left), eased over
// a quarter of a second (the stamina is sent in whole percent).
[[nodiscard]] float staminaMultiplier();
// The multiplier for a stamina left of `left` (0..1), as the settings are: the curve itself.
[[nodiscard]] float staminaCurve(float left);
// The curve's share, 0 (at or above the threshold, or off) .. 1 (none left): for a stamina left of `left`, and now (eased).
[[nodiscard]] float staminaShareFor(float left);
// The curve itself (vr_weight_stamina_from, vr_weight_stamina_curve), on or off: 0 at or above the threshold .. 1 with
// none left. The tired run takes it too (vr_stamina_speed, vr_fatigue.cpp).
[[nodiscard]] float tiredShare(float left);
[[nodiscard]] float staminaShare();

// After the two-handed aim (vr_handpose.cpp), each hand holding something with a mass moved and turned to
// where its spring has it (in the body's frame: walking and turning are not the hand's motion). `dt`: the frame's real
// time; `newFrame`: false when the hands are worked out again within a frame (the spring advances once a frame).
void spring(hands::State& s, float turnYaw, float dt, bool newFrame);

// The spring's multipliers of the global settings for one thing (Weapon Weights, Held Object Weights).
struct Tuning
{
    float stiffness{1.f}, damping{1.f}, strength{1.f}, sag{1.f}, swing{1.f}, twoHanded{1.f}, snap{1.f};
    float roll{1.f}; // times the inertia about the forward axis (Roll Weight; a prop's: 1)
};

// What a hand holds, as the weight sees it (the menu's readout, the trace).
struct Load
{
    bool        valid{false};
    bool        prop{false}; // a carried thing (else a weapon or the flashlight)
    int         entity{0};   // the prop's client entity
    const char* model{""};
    float       mass{0.f}; // kg, before the stamina
    float       staminaMult{1.f};
    float       staminaAdd{0.f}; // kg
    bool        empty{false};    // an empty hand, tired (its mass is the stamina's: vr_weight_stamina_empty)
    float       twoHanded{0.f};  // 0..1: a two-handed grip (a weapon's transition; a prop in both hands: 1)
    glm::vec3   com{0.f};        // metres from the grip, in the hand's frame (forward, left, up)
    glm::vec3   inertia{0.f};    // kg m^2 about the grip, the hand's axes (forward: roll; left: pitch; up: yaw)
    float twist{1.f}; // the wrist's stiffness and torque about the forward axis, a share (a weapon: the forearm's twist)
    Tuning tune;
    int    slot{-1};      // a weapon's slot (else -1)
    float  heft{0.f};     // heavy handling: its weight class, 0..1 (heft; a prop's and the flashlight's 0)
    float  struggle{0.f}; // the one-handed struggle's share now: heft x (1 - twoHanded) x vr_heavy_struggle
    float  kick{0.f};     // a recovering one-handed shot's share now (vr_heavy_recoil_recovery, fading)
};
[[nodiscard]] Load load(int hand);
// The mass the spring moves: with the stamina's.
[[nodiscard]] float effectiveMass(const Load& l);

// The spring's state of a hand last frame: how far the held thing was off the tracked hand (cm, degrees).
struct Offset
{
    bool  active{false};
    float distance{0.f};
    float angle{0.f};
};
[[nodiscard]] Offset offset(int hand);

void reset(const SeatCtx& ctx);

// Weight and damage: a melee blow's or a throw's damage multiplier for a thing of `mass` kg (vr_weight_damage_*: 1
// between the light and heavy masses and for no mass; more for heavier, less for lighter, sublinear, clamped).
[[nodiscard]] float damageMultiplier(float mass);
// Heavy leniency: the factor on the speed thresholds of a melee strike and a throw's hit for a thing of `mass` kg
// (vr_weight_lenient*: 1 up to vr_weight_lenient_from, lower for heavier things, at least vr_weight_lenient_min).
[[nodiscard]] float leniency(float mass);

// Throws by weight (archive/ROUND21.md, "Throws by weight"): the velocity (m/s) a thing of `mass` kg
// thrown with `hands` hands (1 or 2) leaves them at, from the hand's estimate `vel` (m/s) and the part of it the
// wrist's flick gives, `flick`: the flick kept by its mass (vr_throw_flick_mass), the gain of a real throw
// (vr_throw_gain_*), and the speed limited by its mass (vr_throw_max_speed, _mass_light, _mass_exp, _mass_knee; two
// hands: vr_throw_2h_strength). `mass` 0: a light thing's.
struct ThrowOut
{
    glm::vec3 vel{0.f};
    float     kept{1.f}; // of the flick
    float     gain{1.f};
    float     limit{0.f}; // m/s (0: none)
};
[[nodiscard]] ThrowOut throwVelocity(const glm::vec3& vel, const glm::vec3& flick, float mass, int hands);
// The speed limit alone (m/s): a thing of `mass` kg thrown with `hands` hands.
[[nodiscard]] float throwLimit(float mass, int hands);
// The spin limit by mass (rad/s): a thing of `mass` kg turned by `hands` hands (vr_throw_spin_mass_exp; 0: none beyond
// vr_throw_spin_max), and a throw's spin `angVel` (rad/s) limited by it (soft, as the speed: vr_throw_mass_knee).
[[nodiscard]] float     spinLimit(float mass, int hands);
[[nodiscard]] glm::vec3 throwSpin(const glm::vec3& angVel, float mass, int hands);

// Throws' hits by weight (vr_throw_hit_*): the factor on a thrown thing's speed thresholds and damage speed (its heavy
// leniency, lower still for a thing too heavy to be thrown vr_throw_hit_top m/s), the least speed (units/s) it hurts at
// (vr_throw_hit_min_speed times that and the weapon's own `minMult`), and its damage factor hitting at `speed` units/s
// (0 under it): speed over `fullSpeed` (units/s: the base damage's) times that factor, times `curveMult`, eased in just
// over the hit speed (vr_throw_hit_ramp*).
[[nodiscard]] float throwScale(float mass);
[[nodiscard]] float throwHitSpeed(float mass, float minMult);
[[nodiscard]] float throwDamage(float speed, float fullSpeed, float mass, float minMult, float curveMult);

// Wrenched out (experimental, vr_weight_drop*): a weapon at least vr_weight_drop_from kg falls out of a hand whose
// controller turns faster than its limit (a snap or a twist of the wrist; the controller as tracked: turning with the
// stick and walking don't count). The move's bits (QC .handdrop, VR_HANDDROP_*: 1 the off hand, 2 the main hand), each
// for a moment after it; the server drops the weapon. Also 4 (the off hand) and 8 (the main hand): the spring put what
// it holds back in the hand at once, a moment ago (QC VR_HANDJUMP_*: the melee takes it for a jump, not a swing).
[[nodiscard]] za::U8 dropBits();
// The limit of a weapon of `mass` kg held `twoHanded` (0..1): degrees a second (0: it never falls). The menu's readout.
[[nodiscard]] float dropLimit(float mass, float twoHanded);

// Heavy handling (vr_heavy*; archive/ROUND22.md, "Heavy weapons: struggle, droop, recoil, two-handed swings"): a weapon
// slot's weight class, 0 (light, or vr_heavy 0) .. 1 (Weapon Weights' Heft; -1 there: from its mass, vr_heavy_auto_*).
[[nodiscard]] float heft(int slot);
// The degrees a weapon of `slot` held `twoHanded` (0..1) droops (its barrel down about the grip; 0: vr_heavy_droop off).
[[nodiscard]] float droop(int slot, float twoHanded);
// Hand `hand`'s weapon fired (vr_weaponfx.cpp playerFired): a heavy one held in one hand kicks up (the spring's turn).
void heavyKick(int hand);
// The kick's angular speed (deg/s) for a weapon of `slot` held `twoHanded` (0: none).
[[nodiscard]] float kickSpeed(int slot, float twoHanded);

// vr_throw_table, vr_weight_test (vr_weight_diag.cpp).
void registerDiagCommands();
void registerCommands();

} // namespace qvr::weight
