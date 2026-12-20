#include "vr_fatigue.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
// Common spring, mass and throw calculations. The caller supplies motion and load.
#include "vr_weight_internal.hpp"
#include "vr_hands.hpp"
#include "vr_props.hpp"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_throw.hpp"
#include "tunables/vr_tunables_weight.hpp"
#include "console.h"
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::weight
{
namespace detail
{
constexpr float armStiffness   = 4000.f; // N/m
constexpr float wristStiffness = 400.f;  // N m/rad
constexpr float gripStiffening = 3.f;    // N m/rad more per N m of the weight's pull about the grip
constexpr float armForce       = 400.f;  // N, beyond holding it up
constexpr float wristTorque    = 100.f;  // N m, beyond holding it level
// A weapon's turn about its barrel (a roll of the wrist, palm up and palm down; NOTES.md
// vrfiringrange_2026-10-02_01-14-49): the forearm's twist turns it, weaker than the wrist's bend and the arm (a share
// of their stiffness and torque), and about the forearm's axis, which runs through the hand below the weapon's body
// (its own girth, 6 cm, and its body 8 cm above that axis). A 7 kg laser cannon: 0.07 kg m^2 against 106 N m/rad, 39
// rad/s (pitch and yaw: 27); 0.025 and 425 before, as quick as the spring goes (120), no weight at all.
constexpr float forearmTwist = 0.25f;
constexpr float gravity      = 9.81f; // m/s^2: the real world's, as the hands are
constexpr float fastest      = 120.f; // rad/s: the quickest a spring follows (and the substeps' stability: 0.12 a step)
constexpr float substep      = 0.001f; // s, at most

[[nodiscard]] glm::quat quatFromAngles(const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    hands::angleVectors(angles, f, r, u);
    return glm::normalize(glm::quat_cast(glm::mat3{f, -r, u}));
}

[[nodiscard]] glm::vec3 anglesFromQuat(const glm::quat& q)
{
    const glm::mat3 m = glm::mat3_cast(q);
    return hands::anglesFromVectors(m[0], m[2]);
}

// The rotation vector (axis times angle, radians) of `q`, the short way round.

[[nodiscard]] glm::vec3 rotationVector(glm::quat q)
{
    if (q.w < 0.f)
    {
        q = -q;
    }
    const glm::vec3 v{q.x, q.y, q.z};
    const float     s = glm::length(v);
    return s < 1e-7f ? v * 2.f : v * (2.f * za::atan2(s, q.w) / s);
}

// The spring's multipliers of a weapon's slot (Weapon Weights) or a prop's (Held Object Weights; slot -1: the defaults, 1).

[[nodiscard]] Tuning weaponTuning(int slot)
{
    using weapons::Key;
    return {weapons::value(slot, Key::SpringStiffness),
            weapons::value(slot, Key::SpringDamping),
            weapons::value(slot, Key::SpringStrength),
            weapons::value(slot, Key::SpringSag),
            weapons::value(slot, Key::SpringSwing),
            weapons::value(slot, Key::SpringTwoHanded),
            weapons::value(slot, Key::SpringSnap),
            weapons::value(slot, Key::SpringRoll)};
}

[[nodiscard]] Tuning propTuning(int slot)
{
    using props::Key;
    return {props::value(slot, Key::SpringStiffness),
            props::value(slot, Key::SpringDamping),
            props::value(slot, Key::SpringStrength),
            props::value(slot, Key::SpringSag),
            props::value(slot, Key::SpringSwing),
            props::value(slot, Key::SpringTwoHanded),
            props::value(slot, Key::SpringSnap)};
}

// A rod along the hand's forward: `length` metres, its centre of mass `balance` ahead of the grip, `radius` round it.

void rodLoad(Load& l, float mass, float balance, float length, float radius)
{
    l.mass             = mass;
    l.com              = {balance, 0.f, 0.f};
    const float across = mass * (length * length / 12.f + balance * balance);
    l.inertia          = {mass * radius * radius, across, across};
}

// A weapon: a rod turned about the forearm's axis by its twist (forearmTwist).

void gunLoad(Load& l, float mass, float balance, float length)
{
    rodLoad(l, mass, balance, length, 0.f);
    l.inertia.x = mass * gunRollRadius2;
    l.twist     = forearmTwist;
}

// Left too far behind the hand (vr_weight_spring_snap: cm, or 3 times as many degrees, checked each frame): put back
// in it at once.

[[nodiscard]] bool putBack(const Body& b, const glm::vec3& xt, const glm::quat& qt, float snapCm)
{
    return glm::distance(b.x, xt) * 100.f > snapCm ||
           glm::degrees(glm::length(rotationVector(qt * glm::conjugate(b.q)))) > 3.f * snapCm;
}

// Turned further than this off the hand part way through a frame (each substep), it is put back in it whatever
// vr_weight_spring_snap says: the spring pulls the short way round, and past half a turn off the short way flips, so it
// would swing on round the other way, a whole turn (a heavy weapon after a fast wrist snap and back). Measured against
// the hand's turn at that moment (not the frame's end: a wiggled shotgun lags up to about 160 degrees on its own).
constexpr float snapTurnMost = 165.f;   // degrees
constexpr float catchFrom = 1.0471976f; // radians (60 degrees): the wrist's catch-up (step) from this far off the hand
constexpr float catchGain = 30.f;       // up to 1 + this times its pull and torque near snapTurnMost
constexpr float leashRad  = 2.6179939f; // radians (150 degrees): the most it lags the hand's turn (step's leash)

// One frame of the spring. True: it was left too far behind the hand's turn part way through (a fast wrist snap and
// back: swinging on past half a turn off, the short way would flip); put it back in the hand.

[[nodiscard]] bool step(
    Body&            b,
    const Load&      l,
    float            m,
    const glm::vec3& xt0,
    const glm::vec3& xt,
    const glm::quat& qt0,
    const glm::quat& qt,
    float            dt,
    float            sag)
{
    const float     snapRad = glm::radians(snapTurnMost);
    const int       n       = za::max(1, static_cast<int>(za::ceil(dt / substep - 1e-4f)));
    const float     h       = dt / static_cast<float>(n);
    const glm::vec3 vt      = (xt - xt0) / dt;
    const glm::vec3 wt      = rotationVector(qt * glm::conjugate(qt0)) / dt;

    // The global settings (Aiming: Spring) times the thing's own (Weapon Weights, Held Object Weights).
    const Tuning& t     = l.tune;
    const float   zeta  = za::max(vr_weight_spring_damping.value * t.damping, 0.f);
    const float   grip2 = 1.f + (za::max(vr_weight_spring_2h.value * t.twoHanded, 1.f) - 1.f) *
                                    l.twoHanded; // two hands: stiffer, stronger
    const float   stiff = za::max(vr_weight_spring_stiffness.value * t.stiffness, 0.01f) * grip2;
    float         k     = armStiffness * stiff;
    k                   = za::min(k, m * fastest * fastest);
    const float c       = 2.f * zeta * za::sqrt(k * m);
    // A heavy thing is gripped harder: the wrist's stiffness grows with the weight's pull about the grip (its own mass,
    // not what tiredness adds: a tired arm droops more).
    // About the forward axis (a roll), the forearm's twist for a weapon (Load::twist).
    // Heavy handling: in one hand a heavy weapon is held less firmly and springier (the struggle), more so just after a
    // shot's kick (heavyWrist).
    float heavyStiff = 1.f, heavyDamp = 1.f;
    heavyWrist(l, heavyStiff, heavyDamp);
    const float kA = (wristStiffness + gripStiffening * l.mass * gravity * glm::length(l.com)) * stiff * heavyStiff;
    // A weapon with a Heft settles: its damping ratio (the struggle's and its own Spring Damping times it) no less than
    // vr_heavy_damping_min (the laser cannon in one hand was at 0.3: a blow stopped dead swung on 54 degrees and back),
    // unless Aiming: Spring's own damping is lower.
    const float     settle = za::min(vr_heavy_damping_min.value, za::max(vr_weight_spring_damping.value, 0.f));
    const float     zetaA  = l.heft > 0.f ? za::max(zeta * heavyDamp, settle) : zeta * heavyDamp;
    const glm::vec3 kAxis{kA * l.twist, kA, kA};
    const float     strength = za::max(vr_weight_spring_strength.value * t.strength, 0.f);
    const float     force    = strength > 0.f ? armForce * strength * grip2 : 0.f;
    const float     torque   = strength > 0.f ? wristTorque * strength * grip2 : 0.f;
    const float     inert    = za::max(vr_weight_spring_inertia.value * t.swing, 0.f);

    // Roll Weight: times the inertia about the forward axis (Aiming: Spring, Weapon Weights).
    const glm::vec3 own{l.inertia.x * za::max(vr_weight_spring_roll.value * t.roll, 0.f), l.inertia.y, l.inertia.z};
    glm::vec3       inertia, damping;
    for (int i = 0; i < 3; i++)
    {
        inertia[i] = za::max(own[i], kAxis[i] / (fastest * fastest));
        damping[i] = 2.f * zetaA * za::sqrt(kAxis[i] * inertia[i]);
    }
    const glm::vec3 sagAccel{0.f, 0.f, -gravity * sag};
    const glm::vec3 holdForce = -m * sagAccel; // holding it up takes this much: the strength is what is left for moving it

    for (int i = 0; i < n; i++)
    {
        const float     a          = static_cast<float>(i + 1) / static_cast<float>(n);
        const glm::vec3 target     = glm::mix(xt0, xt, a);
        const glm::quat targetTurn = glm::slerp(qt0, qt, a);

        // The grip.
        glm::vec3 f = k * (target - b.x) + c * (vt - b.v) - holdForce;
        if (const float len = glm::length(f); force > 0.f && len > force)
        {
            f *= force / len;
        }
        f += holdForce;
        const glm::vec3 before = b.v;
        b.v += (f / m + sagAccel) * h;
        b.x += b.v * h;
        const glm::vec3 gripAccel = (b.v - before) / h;

        // Its turn, in the hand's axes.
        const glm::mat3 rot    = glm::mat3_cast(b.q);
        const glm::mat3 toHand = glm::transpose(rot);
        const glm::vec3 e      = toHand * rotationVector(targetTurn * glm::conjugate(b.q));
        if (glm::length(e) > snapRad)
        {
            return true;
        }
        const glm::vec3 dw           = toHand * (wt - b.w);
        const glm::vec3 weightTorque = glm::cross(l.com, toHand * (m * sagAccel));
        // Far behind the hand (a heavy weapon after a quick turn of the wrist), the wrist works harder to bring it
        // back: its pull and its most torque grow from catchFrom off on, so it lags gradually and stays short of
        // snapTurnMost (put back in the hand at once there: an abrupt jump; the hammer in one hand lagged a 425 deg/s
        // yaw to 165). (Heavy handling's: a weapon with a Heft; everything else as before, put back in the hand.)
        const bool  heavy   = l.heft > 0.f;
        const float behind  = heavy ? za::clamp((glm::length(e) - catchFrom) / (snapRad - catchFrom), 0.f, 1.f) : 0.f;
        const float catchUp = 1.f + catchGain * behind * behind;
        const float most    = torque * catchUp;
        const auto  limit   = [&](glm::vec3 v)
        {
            if (torque > 0.f)
            {
                v.x = za::clamp(v.x, -most * l.twist, most * l.twist); // the forearm's twist is weaker
                if (const float len = glm::length(v); len > most)
                {
                    v *= most / len;
                }
            }
            return v;
        };
        glm::vec3 tau;
        if (heavy)
        {
            // A heavy weapon: its damping grows with the catch-up's pull (the same damping ratio however hard it
            // pulls), and the wrist's torque limits the pull and the damping each on its own: clipped together, a wrist
            // at its limit lost its damping and slung the weapon round (wiggled +-60 degrees at 2 Hz, the hammer in one
            // hand swung +-180 and rang on after the hand was still).
            tau = limit(kAxis * e * catchUp + weightTorque) + damping * dw * za::sqrt(catchUp);
        }
        else
        {
            tau = limit(kAxis * e * catchUp + damping * dw + weightTorque);
        }
        // The centre of mass: its weight (the sag; held up whatever the strength) and its trailing the grip's acceleration.
        tau += -weightTorque + glm::cross(l.com, toHand * (m * (sagAccel - inert * gripAccel)));
        b.w += rot * (tau / inertia) * h;
        const glm::quat spin{0.f, b.w.x, b.w.y, b.w.z};
        b.q = glm::normalize(b.q + (spin * b.q) * (0.5f * h));
        // On a leash: never further than leashTurn off the hand. Past it the hand drags it along (turned back onto the
        // leash, spinning no further away than the hand: smoothly, not put back in the hand at once as at snapTurnMost).
        const glm::vec3 off = heavy ? rotationVector(targetTurn * glm::conjugate(b.q)) : glm::vec3{0.f}; // (the body frame)
        if (const float apart = glm::length(off); apart > leashRad)
        {
            const glm::vec3 axis = off / apart;
            b.q                  = glm::normalize(glm::angleAxis(apart - leashRad, axis) * b.q);
            if (const float away = glm::dot(b.w - wt, axis); away < 0.f)
            {
                b.w -= axis * away;
            }
        }
    }
    return false;
}

void heavyWrist(const Load& l, float& stiffness, float& damping)
{
    const float s = za::clamp(l.struggle, 0.f, 1.f), k = za::clamp(l.kick, 0.f, 1.f);
    stiffness = (1.f + (za::max(vr_heavy_struggle_stiffness.value, 0.01f) - 1.f) * s) *
                (1.f + (za::max(vr_heavy_recoil_recovery.value, 0.01f) - 1.f) * k);
    damping   = 1.f + (za::max(vr_heavy_struggle_damping.value, 0.f) - 1.f) * s;
}

} // namespace detail

// The most a weapon of `mass` kg may turn (degrees a second) before it is wrenched out, `twoHanded` (0..1) held so; 0:
// it never is (off, or lighter than vr_weight_drop_from).
float dropLimit(float mass, float twoHanded)
{
    const float from = za::max(vr_weight_drop_from.value, 0.1f);
    if (!vr_weight_drop.value || !(mass >= from) || vr_weight_drop_speed.value <= 0.f)
    {
        return 0.f;
    }
    const float twoHands = 1.f + (za::max(vr_weight_drop_2h.value, 1.f) - 1.f) * za::clamp(twoHanded, 0.f, 1.f);
    return vr_weight_drop_speed.value * za::pow(from / mass, za::max(vr_weight_drop_curve.value, 0.f)) * twoHands;
}

float staminaShareFor(float left)
{
    return vr_weight_stamina.value ? tiredShare(left) : 0.f;
}

float tiredShare(float left)
{
    const float from = za::clamp(vr_weight_stamina_from.value, 0.01f, 1.f);
    if (left >= from)
    {
        return 0.f;
    }
    const float u = za::clamp((from - left) / from, 0.f, 1.f);
    return za::pow(u, za::max(vr_weight_stamina_curve.value, 0.1f));
}

float staminaCurve(float left)
{
    return 1.f + (za::max(vr_weight_stamina_max.value, 1.f) - 1.f) * staminaShareFor(left);
}

float heft(int slot)
{
    if (!vr_heavy.value || slot < 0 || slot == weapons::fistSlot())
    {
        return 0.f;
    }
    const float own = weapons::value(slot, weapons::Key::Heft);
    if (own >= 0.f)
    {
        return za::clamp(own, 0.f, 1.f);
    }
    // From its mass (a weapon without its own class).
    const float from = vr_heavy_auto_from.value, full = za::max(vr_heavy_auto_full.value, from + 0.1f);
    return za::clamp((weapons::value(slot, weapons::Key::Mass) - from) / (full - from), 0.f, 1.f);
}

float droop(int slot, float twoHanded)
{
    if (!vr_heavy_droop.value)
    {
        return 0.f;
    }
    const float one = 1.f - za::clamp(twoHanded, 0.f, 1.f);
    return vr_heavy_droop_deg.value * heft(slot) * one *
           za::max(slot >= 0 ? weapons::value(slot, weapons::Key::Droop) : 0.f, 0.f);
}

float kickSpeed(int slot, float twoHanded)
{
    if (!vr_heavy_recoil.value || slot < 0)
    {
        return 0.f;
    }
    const float one = 1.f - za::clamp(twoHanded, 0.f, 1.f);
    return za::max(vr_heavy_recoil_kick.value, 0.f) * heft(slot) * one *
           za::max(weapons::value(slot, weapons::Key::HeavyRecoil), 0.f);
}

float damageMultiplier(float mass)
{
    const float k = za::max(vr_weight_damage_exp.value, 0.f);
    if (!(mass > 0.f) || k == 0.f)
    {
        return 1.f;
    }
    const float light = za::max(vr_weight_damage_light.value, 0.01f);
    const float heavy = za::max(vr_weight_damage_heavy.value, light);
    const float ref   = mass > heavy ? heavy : mass < light ? light : mass;
    const float lo = za::min(vr_weight_damage_min.value, 1.f), hi = za::max(vr_weight_damage_max.value, 1.f);
    return za::clamp(za::pow(mass / ref, k), lo, hi);
}

namespace
{

// The gain of a real throw (docs/vr-port/THROWING.md 3.2): speeds up to vr_throw_gain_lo m/s leave the hand as they are
// (drops, passes); above, smoothly more, up to vr_throw_gain_max times at vr_throw_gain_hi. (QC's VRThrowGain before.)
[[nodiscard]] float throwGain(float speed)
{
    const float lo = vr_throw_gain_lo.value, hi = vr_throw_gain_hi.value, most = vr_throw_gain_max.value;
    if (hi <= lo)
    {
        return speed >= hi ? most : 1.f;
    }
    const float t = za::clamp((speed - lo) / (hi - lo), 0.f, 1.f);
    return 1.f + (most - 1.f) * t * t * (3.f - 2.f * t);
}

// As if it weighed this much (two hands: less).
[[nodiscard]] float throwMass(float mass, int hands)
{
    return hands >= 2 ? mass / za::max(vr_throw_2h_strength.value, 0.1f) : mass;
}

// The mass a throw's flick moves (throwMass) and the most a wrist flicks freely (vr_throw_flick_mass): a heavier thing
// keeps free / mass of the flick.
struct Flick
{
    float mass;
    float free;
};
[[nodiscard]] Flick flickOf(float mass, int hands)
{
    return {throwMass(za::max(mass, 0.f), hands), za::max(vr_throw_flick_mass.value, 0.01f)};
}

} // namespace

float throwLimit(float mass, int hands)
{
    const float m     = throwMass(za::max(mass, 0.f), hands);
    const float light = za::max(vr_throw_mass_light.value, 0.01f);
    const float most  = za::max(vr_throw_max_speed.value, 0.1f);
    const float limit = m > light ? most * za::pow(light / m, za::max(vr_throw_mass_exp.value, 0.f)) : most;
    // Two hands heave a heavy thing with the whole body (archive/ROUND22.md, "Prop pushback, heavy throws, light
    // ammo"): at most the speed vr_throw_2h_heave joules give its mass, when that is more (a 40 kg crate 3.5 m/s,
    // not 2.7; the 80 kg explosive box 2.5, not 1.4: it goes a metre or two, a light thing tens).
    const float heave = za::max(vr_throw_2h_heave.value, 0.f);
    if (hands >= 2 && heave > 0.f && mass > 0.f)
    {
        return za::min(most, za::max(limit, za::sqrt(2.f * heave / mass)));
    }
    return limit;
}

namespace
{

// `s` (> 0) eased towards `limit`: as it is up to vr_throw_mass_knee of it, then a tanh towards it (the same slope at
// the knee).
[[nodiscard]] float softLimit(float s, float limit)
{
    const float knee = za::clamp(vr_throw_mass_knee.value, 0.f, 1.f) * limit;
    if (s <= knee)
    {
        return s;
    }
    const float room = limit - knee;
    if (room <= 1e-4f)
    {
        return limit;
    }
    const float x = (s - knee) / room;
    return knee + room * (1.f - 2.f / (za::exp(2.f * x) + 1.f));
}

} // namespace

float spinLimit(float mass, int hands)
{
    const float k = vr_throw_spin_mass_exp.value;
    if (!(k > 0.f))
    {
        return 0.f;
    }
    const Flick fl = flickOf(mass, hands);
    return fl.mass > fl.free ? za::max(vr_throw_spin_max.value, 0.f) * za::pow(fl.free / fl.mass, k) : 0.f;
}

glm::vec3 throwSpin(const glm::vec3& angVel, float mass, int hands)
{
    const float limit = spinLimit(mass, hands);
    const float rate  = glm::length(angVel);
    if (!(limit > 0.f) || rate < 1e-4f)
    {
        return angVel;
    }
    const glm::vec3 out = angVel * (softLimit(rate, limit) / rate);
    if (vr_debug_throw.value)
    {
        Con_Printf("throw spin: %.1f kg %dh %.1f rad/s, limit %.1f: %.1f rad/s\n", mass, hands, rate, limit, glm::length(out));
    }
    return out;
}

float throwScale(float mass)
{
    const float lenient = leniency(mass);
    const float top     = vr_throw_hit_top.value;
    const float limit   = throwLimit(mass, 1);
    if (!(top > 0.f) || !(limit > 0.f) || !(mass > 0.f))
    {
        return lenient;
    }
    const float least = za::clamp(vr_weight_lenient_min.value, 0.01f, 1.f);
    return za::clamp(za::min(lenient, limit / top), za::min(least, lenient), 1.f);
}

float throwHitSpeed(float mass, float minMult)
{
    return za::max(vr_throw_hit_min_speed.value, 0.f) * throwScale(mass) * za::max(minMult, 0.f);
}

float throwDamage(float speed, float fullSpeed, float mass, float minMult, float curveMult)
{
    const float hit = throwHitSpeed(mass, minMult);
    if (!(speed > 0.f) || speed < hit)
    {
        return 0.f;
    }
    const float scale = za::max(throwScale(mass), 0.01f);
    float       f     = speed * za::max(curveMult, 0.f) / (za::max(fullSpeed, 1e-3f) * scale);
    const float ramp  = za::max(vr_throw_hit_ramp.value, 0.f) * hit;
    if (ramp > 1e-3f && speed < hit + ramp)
    {
        const float t     = (speed - hit) / ramp;
        const float floor = za::clamp(vr_throw_hit_ramp_floor.value, 0.f, 1.f);
        f *= floor + (1.f - floor) * t * t * (3.f - 2.f * t);
    }
    return f;
}

ThrowOut throwVelocity(const glm::vec3& vel, const glm::vec3& flick, float mass, int hands)
{
    ThrowOut  out;
    glm::vec3 v = vel;
    // A wrist too weak to flick it: of a heavy thing, only some of the flick's speed.
    const Flick fl = flickOf(mass, hands);
    out.kept       = fl.mass > fl.free ? fl.free / fl.mass : 1.f;
    // No more of it than the throw has along it (a controller turned about its own point, not the wrist).
    if (const float f = glm::length(flick); f > 1e-4f)
    {
        const glm::vec3 along = flick / f;
        v -= along * (za::clamp(glm::dot(v, along), 0.f, f) * (1.f - out.kept));
    }
    out.gain = throwGain(glm::length(v));
    v *= out.gain;

    out.limit         = throwLimit(mass, hands);
    const float speed = glm::length(v);
    if (out.limit > 0.f && speed > 1e-4f)
    {
        // Soft: as it was up to the knee, then easing towards the limit (tanh: the same slope at the knee).
        v *= softLimit(speed, out.limit) / speed;
    }
    out.vel = v;

    if (vr_debug_throw.value)
    {
        // And as it was without the model (the gain only), and how far each would go at 45 degrees on level ground.
        const float off = glm::length(vel) * throwGain(glm::length(vel)), now = glm::length(out.vel);
        const float g = vr_throw_gravity.value > 0.f ? vr_throw_gravity.value : 9.81f;
        Con_Printf("throw weight: %.1f kg %dh %.1f (flick %.1f, %.0f%%) x%.2f lim %.1f: %.1f m/s %.0f m; was %.1f %.0f m\n",
                   mass,
                   hands,
                   glm::length(vel),
                   glm::length(flick),
                   out.kept * 100.f,
                   out.gain,
                   out.limit,
                   now,
                   now * now / g,
                   off,
                   off * off / g);
    }
    return out;
}

float leniency(float mass)
{
    const float j    = za::max(vr_weight_lenient.value, 0.f);
    const float from = za::max(vr_weight_lenient_from.value, 0.01f);
    if (!(mass > from) || j == 0.f)
    {
        return 1.f;
    }
    return za::clamp(za::pow(from / mass, j), za::clamp(vr_weight_lenient_min.value, 0.01f, 1.f), 1.f);
}

} // namespace qvr::weight

namespace qvr::fatigue
{
float speedScaleFor(float left)
{
    if (!vr_stamina_speed.value)
    {
        return 1.f;
    }
    const float least = za::clamp(vr_stamina_speed_min.value, 0.05f, 1.f);
    return 1.f - (1.f - least) * weight::tiredShare(left);
}

} // namespace qvr::fatigue
