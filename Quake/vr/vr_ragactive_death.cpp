// vr_ragactive_death.cpp -- procedural active deaths (deathproc; ROUND26.md, "deathproc"): his baked death animation
// played only by vr_ragdoll_active_baked's chance; else the frame he went limp in held and the reel his own, from the
// killing blow (combat.cpp VR_Ragdoll_NoteDeathBlow: its kind, damage and way): pushed the way it drove him (his chest
// more than his pelvis: he topples), stumbling steps after it (a light blow's several, a heavy one's none), a hand or
// two on the wound, his knees giving, then down. Over every active death: the airborne flail falling from a height or
// blown up, a few weakening twitches once he lies still; burnt to death a frantic flailing and patting, then rolling on
// the floor; poisoned, doubling over clutching his throat and stomach, convulsing. What it shares with vr_ragactive.cpp
// is vr_ragactive_internal.hpp.

#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragactive_internal.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::ragactive
{

DeathBlow deathBlowOf(int qcKind)
{
    switch (qcKind)
    {
        case 0:
        case 2:
        case 4:
            return DeathBlow::Light; // other, nails, lightning
        case 1:
            return DeathBlow::Shot;
        case 3:
            return DeathBlow::Blast;
        case 5:
        case 6:
        case 9:
        case 11:
            return DeathBlow::Blunt; // blunt, fists, props, a bash
        case 7:
        case 8:
            return DeathBlow::Blade; // blades, the chainsaw
        case 10:
            return DeathBlow::Fire;
        case 12:
            return DeathBlow::Poison;
        case 13:
            return DeathBlow::World;
        default:
            return DeathBlow::Unknown;
    }
}

const char* deathBlowName(DeathBlow b)
{
    switch (b)
    {
        case DeathBlow::Light:
            return "light";
        case DeathBlow::Shot:
            return "shot";
        case DeathBlow::Blast:
            return "blast";
        case DeathBlow::Blunt:
            return "blunt";
        case DeathBlow::Blade:
            return "blade";
        case DeathBlow::Fire:
            return "fire";
        case DeathBlow::Poison:
            return "poison";
        case DeathBlow::World:
            return "world";
        default:
            return "unknown";
    }
}

namespace
{
constexpr float pointBlank   = 64.f;  // units: a shot from this near is at its full force
constexpr float farShot      = 512.f; // units: ... a quarter of it from this far
constexpr float procStepTime = 0.32f; // s: a stumbling step at a heavy blow's pace (a light one's slower)
constexpr float airGapLegs   = 1.7f;  // his pelvis this many leg lengths over the floor (falling): airborne
constexpr float airFall      = 1.5f;  // m/s: ... falling at least this fast
constexpr float airBlownLegs = 1.2f;  // ... blown up (its first moments): this many, rising or falling
constexpr float airProbe     = 6.f;   // m: the floor looked for this far under him
constexpr float twitchStill  = 0.35f; // m/s: his body's middle slower than this once his strength is gone: settled
constexpr float twitchWindow = 8.f;   // s after his strength's end: no twitch begun later
constexpr float twitchFade   = 0.65f; // each twitch this share of the one before
constexpr float fireRunTime = 1.4f; // s: a burning one staggers flailing this long (times vr_ragdoll_active_fire_death)
constexpr float fireRollTime = 2.5f; // s: then rolls on the floor this long
constexpr float poisonTime   = 2.2f; // s: a poisoned one's struggle (times vr_ragdoll_active_poison_death)
constexpr float poisonFold   = 0.9f; // rad: doubled over this far (52 deg) at strength 1

// The killing blow's force (0 none, 0.3 a nail's, about 1 a point-blank super shotgun's, more a rocket's).
[[nodiscard]] float blowForce(const DeathInfo& di)
{
    const float dmg = za::max(di.blowDmg, 0.f);
    switch (di.blow)
    {
        case DeathBlow::Light:
            return za::max(vr_ragdoll_active_proc_light.value, 0.f) * za::clamp(dmg / 20.f, 0.4f, 1.5f);
        case DeathBlow::Shot:
        {
            const float near = 1.f - 0.75f * smooth01((di.blowDist - pointBlank) / (farShot - pointBlank));
            return za::max(vr_ragdoll_active_proc_shot.value, 0.f) * za::clamp(dmg / 50.f, 0.1f, 1.5f) * near;
        }
        case DeathBlow::Blast:
            return za::max(vr_ragdoll_active_proc_blast.value, 0.f) * za::clamp(dmg / 80.f, 0.2f, 1.5f);
        case DeathBlow::Blunt:
            return za::max(vr_ragdoll_active_proc_melee.value, 0.f) * za::clamp(dmg / 40.f, 0.3f, 1.5f);
        case DeathBlow::Blade:
            return za::max(vr_ragdoll_active_proc_blade.value, 0.f) * za::clamp(dmg / 40.f, 0.3f, 1.5f);
        case DeathBlow::Unknown:
            return 0.35f;
        default:
            return 0.15f; // (fire, poison, the world's: no blow to speak of)
    }
}

void addVel(const Parts& p, int b, const glm::vec3& dv)
{
    b3Body_SetLinearVelocity(p.body[b], b3v(glmv(b3Body_GetLinearVelocity(p.body[b])) + dv));
}

// The leg behind along `dir` (the one that steps first), -1 none whole.
[[nodiscard]] int legBehind(const State& s, const Parts& p, const glm::vec3& dir)
{
    int   leg    = -1;
    float behind = 1e30f;
    for (int l = 2; l < 4; l++)
    {
        if (!limbWhole(s, p, l))
        {
            continue;
        }
        const float along = glm::dot(limbEnd(s, p, l), dir);
        if (along < behind)
        {
            behind = along;
            leg    = l;
        }
    }
    return leg;
}

// Stumbling `steps` steps (the first and that many more) of `dur` s along `dir` at `speed` m/s (the pin's carry).
void startSteps(State& s, const Parts& p, const glm::vec3& dir, int steps, float dur, float speed)
{
    Death& d  = s.death;
    d.stepLeg = steps > 0 ? legBehind(s, p, dir) : -1;
    if (d.stepLeg < 0)
    {
        d.stumble   = false;
        d.stepsLeft = 0;
        return;
    }
    d.stumble   = true;
    d.walk      = dir * speed;
    d.stepDur   = dur;
    d.stepsLeft = steps - 1;
    d.stepAt    = 0.05f;
    d.stepFrom  = glm::vec3{0.f};
    d.carryTau  = za::max(0.5f * static_cast<float>(steps) * dur, 0.2f);
}

// A whole-body spin `w` (rad/s) about its middle, added to every part's motion (a blast's tumble).
void spinWhole(const Parts& p, const glm::vec3& w)
{
    const glm::vec3 mid = massCentre(p);
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b))
        {
            continue;
        }
        const glm::vec3 at = glmv(b3Body_GetWorldCenter(p.body[b]));
        addVel(p, b, glm::cross(w, at - mid));
        b3Body_SetAngularVelocity(p.body[b], b3v(glmv(b3Body_GetAngularVelocity(p.body[b])) + w));
    }
}

void setFades(State& s, const Fade& legs, const Fade& torso, const Fade& arms, const Fade& head)
{
    s.fade[static_cast<za::SizeT>(Channel::Legs)]  = legs;
    s.fade[static_cast<za::SizeT>(Channel::Torso)] = torso;
    s.fade[static_cast<za::SizeT>(Channel::Arms)]  = arms;
    s.fade[static_cast<za::SizeT>(Channel::Head)]  = head;
}

// Burnt to death: staggering about, flailing and patting himself (fireFrame), then rolling on the floor.
void beginFire(State& s, const Parts& p, const DeathInfo& di, double now)
{
    Death&      d   = s.death;
    const float k   = za::clamp(vr_ragdoll_active_fire_death.value, 0.f, 2.f);
    const float run = fireRunTime * za::max(k, 0.3f);
    d.sufferK       = k;
    d.sufferFrom    = now;
    d.sufferUntil   = now + run;
    d.woundArm = d.woundArm2 = -1;
    d.crawl                  = false;
    // (Wandering: off the blow's way by up to 70 degrees, his own roll.)
    const float     a   = (roll(di.seed, 5u) - 0.5f) * 2.4f;
    const glm::vec3 dir = glm::vec3{d.blowDir.x * za::cos(a) - d.blowDir.y * za::sin(a),
                                    d.blowDir.x * za::sin(a) + d.blowDir.y * za::cos(a),
                                    0.f};
    startSteps(s, p, dir, 4, 0.3f, 0.9f);
    s.pin.force = za::max(vr_ragdoll_active_pin.value, 0.9f);
    s.pin.fade  = Fade{1.f, 0.f, 0.7f * run, run + 0.2f};
    s.support   = Fade{0.8f, 0.f, 0.7f * run, run + 0.3f};
    setFades(s,
             Fade{1.f, 0.f, run, run + 0.5f},
             Fade{1.f, 0.f, run, run + 3.f},
             Fade{1.f, 0.f, run, run + fireRollTime * k + 0.5f},
             Fade{1.f, 0.f, run, run + 3.f});
    d.length = run + fireRollTime * k;
}

// Poisoned to death: doubling over, his hands to his throat and stomach, convulsing as his knees slowly give.
void beginPoison(State& s, const Parts& p, double now)
{
    Death&      d    = s.death;
    const float k    = za::clamp(vr_ragdoll_active_poison_death.value, 0.f, 2.f);
    const float span = poisonTime * za::max(k, 0.45f);
    d.sufferK        = k;
    d.sufferFrom     = now;
    d.sufferUntil    = now + span;
    d.convulseNext   = now + 0.5;
    d.woundArm = d.woundArm2 = -1;
    d.crawl                  = false;
    const glm::vec3 ahead    = level(s.turn * glm::vec3{1.f, 0.f, 0.f});
    startSteps(s, p, glm::length(ahead) > 1e-3f ? glm::normalize(ahead) : d.blowDir, 2, 0.45f, 0.5f);
    s.pin.force = za::max(vr_ragdoll_active_pin.value, 0.7f);
    s.pin.fade  = Fade{1.f, 0.f, 0.6f, 0.6f + 0.4f * span};
    s.support   = Fade{0.7f, 0.f, 0.5f, 0.5f + 0.6f * span};
    setFades(s,
             Fade{1.f, 0.f, 0.5f, 0.5f + 0.75f * span},
             Fade{1.f, 0.f, 0.8f, span + 1.f},
             Fade{1.f, 0.f, span, span + 0.8f},
             Fade{1.f, 0.f, 0.8f, span + 1.f});
    d.length = span;
}

// An angular jolt (rad/s about `axis`, its weight's) on part `b`.
void jolt(const Parts& p, int b, const glm::vec3& axis, float spin)
{
    if (b < 0 || cut(p, b))
    {
        return;
    }
    const float m = b3Body_GetMass(p.body[b]);
    b3Body_ApplyAngularImpulse(p.body[b], b3v(axis * (m * 0.02f * spin)), true);
}

// A spasm of strength `k`: a limb jerked about a way across it, the chest shuddering (twitches, convulsions).
void spasm(State& s, const Parts& p, const Context& c, za::U32 seed, float k)
{
    const int chest = chestOf(p);
    for (int tries = 0; tries < 4; tries++)
    {
        const int limb = static_cast<int>((seed + static_cast<za::U32>(tries)) % 4u);
        if (!limbWhole(s, p, limb))
        {
            continue;
        }
        const int       u = s.chain[static_cast<za::SizeT>(limb)][0], lo = s.chain[static_cast<za::SizeT>(limb)][1];
        const glm::vec3 along = glmv(b3Body_GetWorldCenter(p.body[lo])) - glmv(b3Body_GetWorldCenter(p.body[u]));
        glm::vec3       axis  = glm::cross(along, glm::vec3{0.f, 0.f, 1.f});
        axis                  = glm::length(axis) > 1e-4f ? glm::normalize(axis) : glm::vec3{1.f, 0.f, 0.f};
        const float sgn       = (seed >> 3) & 1u ? 1.f : -1.f;
        jolt(p, lo, axis, sgn * 9.f * k);
        jolt(p, u, axis, -sgn * 4.f * k);
        break;
    }
    const glm::vec3 spine = bodyRot(p, chest) * glm::vec3{0.f, 0.f, 1.f};
    jolt(p, chest, spine, ((seed >> 5) & 1u ? 1.f : -1.f) * 3.f * k);
    b3Body_SetAwake(p.body[0], true);
    (void)c;
}

// Burning: staggering about with his arms flailing and slapping at himself; once down (or a moment after his legs
// gave), rolling on the floor (the cockroach's flail, rocking far harder), weakening.
void fireFrame(State& s, const Parts& p, const Context& c, float t)
{
    Death& d = s.death;
    if (d.flailFrom >= 0.0)
    {
        if (c.now < d.flailUntil)
        {
            deathBackFlail(s, p, c);
        }
        else if (d.sufferK > 0.f)
        {
            d.sufferK = 0.f; // (done: his limbs let go, once)
            for (Reach& r : s.reach)
            {
                r.weight = 0.f;
            }
        }
        return;
    }
    const int       chest  = chestOf(p);
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
    const float     legLen = limbWhole(s, p, 2) ? limbLength(s, p, 2) : 0.45f;
    const float     floor  = floorAt(c, pelvis, 0.3f, pelvis.z - legLen);
    const bool      down   = pelvis.z - floor < 0.5f * legLen;
    if (c.now >= d.sufferUntil && (down || c.now >= d.sufferUntil + 0.8))
    {
        const float k = d.sufferK;
        d.flailFrom   = c.now;
        d.flailUntil  = c.now + fireRollTime * k;
        d.flailVigour = 1.f + 2.5f * k;
        setFades(s,
                 Fade{0.8f, 0.f, t, t + fireRollTime * k},
                 Fade{0.6f, 0.f, t, t + fireRollTime * k},
                 Fade{0.9f, 0.f, t, t + fireRollTime * k},
                 Fade{0.5f, 0.f, t, t + fireRollTime * k});
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragdoll: %d burning, down: rolls on the floor %.1f s\n", c.num, d.flailUntil - d.flailFrom);
        }
        return;
    }
    // His arms: wheeling wide, slapping in at his chest and head every half beat.
    const glm::quat qc    = bodyRot(p, chest);
    const glm::vec3 front = qc * glm::vec3{1.f, 0.f, 0.f}, side = qc * glm::vec3{0.f, 1.f, 0.f},
                    up      = qc * glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 chestAt = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const float     age     = static_cast<float>(c.now - d.sufferFrom);
    for (int arm = 0; arm < 2; arm++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(arm)];
        if (!limbWhole(s, p, arm))
        {
            continue;
        }
        const float     len  = limbLength(s, p, arm);
        const float     sgn  = arm == 0 ? 1.f : -1.f;
        const float     ph   = twoPi * 2.3f * age + static_cast<float>(arm) * 2.6f;
        const glm::vec3 root = shoulderOf(s, p, arm);
        const glm::vec3 wide = root + (front * (0.3f + 0.3f * za::sin(ph)) + up * (0.5f * za::cos(ph * 0.7f)) +
                                       side * (sgn * 0.45f)) *
                                          len;
        const glm::vec3 pat = chestAt + front * (0.12f) + up * (arm == 0 ? 0.15f : -0.05f) * len + side * (-sgn * 0.05f);
        const float slap = za::max(za::sin(ph * 0.5f), 0.f);
        r.goal           = glm::mix(wide, pat, slap * slap);
        r.weight         = za::min(1.f, age / 0.15f);
        r.strength       = za::clamp(0.6f + 0.3f * d.sufferK, 0.f, 1.f);
    }
}

// Poisoned: his chest folded down over his pelvis (a turn on it, the pelvis taking it back), a hand at his throat and
// one at his stomach, convulsing now and then.
void poisonFrame(State& s, const Parts& p, const Context& c)
{
    Death&      d    = s.death;
    const float age  = static_cast<float>(c.now - d.sufferFrom);
    const float span = static_cast<float>(d.sufferUntil - d.sufferFrom);
    if (age > span + 1.f)
    {
        return;
    }
    const float     ease  = smooth01(age / 0.5f) * (1.f - smooth01((age - span) / 1.f));
    const int       chest = chestOf(p);
    const glm::quat qp    = bodyRot(p, 0);
    const glm::vec3 pUp = qp * glm::vec3{0.f, 0.f, 1.f}, pFront = qp * glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 pelvis  = glmv(b3Body_GetWorldCenter(p.body[0]));
    const glm::vec3 chestAt = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const glm::vec3 spineV  = chestAt - pelvis;
    const glm::vec3 spine   = glm::length(spineV) > 1e-4f ? glm::normalize(spineV) : pUp;
    const float     a       = poisonFold * d.sufferK * ease;
    const glm::vec3 want    = glm::normalize(pUp * za::cos(a) + pFront * za::sin(a));
    const glm::vec3 relSpin = glmv(b3Body_GetAngularVelocity(p.body[chest])) - glmv(b3Body_GetAngularVelocity(p.body[0]));
    const float m    = b3Body_GetMass(p.body[chest]);
    const float most = 0.1f * s.totalMass * c.gravity * 0.25f; // N m
    glm::vec3   tq   = (glm::cross(spine, want) * 30.f - relSpin * 6.f) * (m * 0.06f);
    if (glm::length(tq) > most)
    {
        tq *= most / glm::length(tq);
    }
    b3Body_ApplyTorque(p.body[chest], b3v(tq), true);
    b3Body_ApplyTorque(p.body[0], b3v(-tq), true);
    // His hands: the throat (his head's pivot, the neck) and the stomach (low on his front).
    const int head = p.rig->head;
    for (int arm = 0; arm < 2; arm++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(arm)];
        if (!limbWhole(s, p, arm))
        {
            continue;
        }
        const glm::vec3 front  = bodyRot(p, chest) * glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 throat = head >= 0 && !cut(p, head)
                                     ? worldPoint(p, head, p.rig->bones[head].pivot) + front * (2.f * handThick / p.m2u)
                                     : chestAt + spine * 0.15f + front * 0.1f;
        const glm::vec3 stomach = pelvis + spineV * 0.45f + pFront * 0.13f;
        r.goal                  = arm == 0 ? throat : stomach;
        r.weight                = smooth01((age - 0.1f * static_cast<float>(arm)) / 0.35f) * ease;
        r.strength              = 0.8f;
    }
    // A convulsion now and then (three, more for a strong poison), its fold jerked deeper.
    const int most2 = 3 + static_cast<int>(2.f * d.sufferK);
    if (c.now >= d.convulseNext && d.convulsed < most2 && age < span)
    {
        const glm::vec3 axis = glm::cross(pUp, pFront);
        jolt(p, chest, axis, 6.f * d.sufferK);
        spasm(s, p, c, hash(static_cast<za::U32>(c.num), 100u + static_cast<za::U32>(d.convulsed)), 0.6f * d.sufferK);
        d.convulsed++;
        d.convulseNext = c.now + 0.45 + 0.3 * roll(static_cast<za::U32>(c.num), 200u + static_cast<za::U32>(d.convulsed));
    }
}

// Falling from a height or blown up: his limbs flailing (ragflail's) until he is near the floor again.
void airFrame(State& s, const Parts& p, const Context& c, float t)
{
    Death&      d  = s.death;
    const float on = za::clamp(vr_ragdoll_active_death_air.value, 0.f, 2.f) *
                     za::clamp(vr_ragdoll_active_air_flail.value, 0.f, 3.f);
    if (on <= 0.f || s.mode == Mode::Swimming || d.flailFrom >= 0.0)
    {
        return;
    }
    glm::vec3       vel{0.f};
    const glm::vec3 mid    = massCentre(p, &vel);
    const float     legLen = limbWhole(s, p, 2) ? limbLength(s, p, 2) : 0.45f;
    const float     floor  = c.floorBelow ? c.floorBelow(mid, airProbe) : -1e30f;
    const float     gap    = floor > -1e29f ? mid.z - floor : airProbe;
    const bool      blown  = d.blow == static_cast<za::U8>(DeathBlow::Blast) && d.proc && t < 1.2f;
    const bool      air    = (blown && gap > airBlownLegs * legLen) || (gap > airGapLegs * legLen && vel.z < -airFall);
    if (air)
    {
        if (d.airFrom < 0.0)
        {
            d.airFrom = c.now;
            if (vr_debug_ragdoll.value)
            {
                Con_Printf("ragdoll: %d airborne dying (%.1f m over the floor, falling %.1f m/s): flails\n",
                           c.num,
                           gap,
                           -vel.z);
            }
        }
        const float since = static_cast<float>(c.now - d.airFrom);
        const float k     = za::min(1.5f, on * (0.5f + 0.5f * smooth01(since / 0.4f)));
        deathFlailLimbs(s, p, k, since);
        d.airMost = za::max(d.airMost, k);
    }
    else if (d.airFrom >= 0.0)
    {
        d.airFrom = -1.0; // (landed: the limbs to whatever leads them next frame)
        for (Reach& r : s.reach)
        {
            r.weight = 0.f;
        }
    }
}

// Lying still: a few weakening spasms (not a headshot's).
void twitchFrame(State& s, const Parts& p, const Context& c, float t)
{
    Death& d = s.death;
    if (d.twitchLeft <= 0 || s.mode == Mode::Swimming || d.crawl || d.airFrom >= 0.0 ||
        (d.sufferFrom >= 0.0 && c.now < d.sufferUntil + 1.0) || (d.flailFrom >= 0.0 && c.now < d.flailUntil))
    {
        return;
    }
    if (d.twitchNext < 0.0)
    {
        glm::vec3 vel{0.f};
        (void)massCentre(p, &vel);
        if (t > d.length + 0.3f && glm::length(vel) < twitchStill)
        {
            d.twitchNext = c.now + 0.3 + 0.5 * roll(static_cast<za::U32>(c.num), 300u);
        }
        else if (t > d.length + twitchWindow)
        {
            d.twitchLeft = 0; // (never settled: no twitches)
        }
        return;
    }
    if (c.now < d.twitchNext)
    {
        return;
    }
    float k = d.twitchK;
    for (int i = 0; i < d.twitched; i++)
    {
        k *= twitchFade;
    }
    spasm(s, p, c, hash(static_cast<za::U32>(c.num), static_cast<za::U32>(d.twitched)), k);
    d.twitched++;
    d.twitchLeft--;
    d.twitchNext = c.now + 0.35 + 0.6 * roll(static_cast<za::U32>(c.num), 310u + static_cast<za::U32>(d.twitched));
    if (vr_debug_ragdoll.value)
    {
        Con_Printf("ragdoll: %d twitches (%d, strength %.2f)\n", c.num, d.twitched, k);
    }
}
} // namespace

namespace detail
{
void procBegin(State& s, const Parts& p, const DeathInfo& di, double now)
{
    Death& d = s.death;
    if (!d.on || d.collapse)
    {
        return;
    }
    d.blow                = static_cast<za::U8>(di.blow);
    const float twitchHas = di.sureTwitch ? 1.f : za::clamp(vr_ragdoll_active_twitch_chance.value, 0.f, 1.f);
    if (roll(di.seed, 4u) < twitchHas)
    {
        d.twitchLeft = za::clamp(static_cast<int>(vr_ragdoll_active_twitch.value + 0.5f), 0, 12) +
                       (di.blow == DeathBlow::Poison ? 3 : 0);
        d.twitchK    = za::clamp(vr_ragdoll_active_twitch_strength.value, 0.f, 3.f);
    }
    if (!d.proc)
    {
        return;
    }
    // The way the blow drove him: from where it came, level (none known: backwards from his facing).
    glm::vec3 dir = level(-di.blowFrom);
    if (glm::length(dir) < 1e-4f)
    {
        dir = level(s.turn * glm::vec3{-1.f, 0.f, 0.f});
    }
    d.blowDir          = glm::length(dir) > 1e-4f ? glm::normalize(dir) : glm::vec3{1.f, 0.f, 0.f};
    const DeathGains g = deathGains(); // (the Death Studio's Force and Duration; 1: as shipped)
    const float      k = blowForce(di) * g.force;
    d.force            = k;
    // The kill's knock (vr_kill_push: his parts' motion past his own) kept by the blow's force (a nail's barely: he
    // stumbles; none for a burn or a poison: he struggles where he stood).
    const bool  suffers = di.blow == DeathBlow::Fire || di.blow == DeathBlow::Poison;
    const float keep    = suffers ? 0.f : za::clamp(k, 0.15f, 1.f);
    for (int b = 0; b < p.count; b++)
    {
        if (!cut(p, b))
        {
            const glm::vec3 v = glmv(b3Body_GetLinearVelocity(p.body[b]));
            b3Body_SetLinearVelocity(p.body[b], b3v(di.walk + (v - di.walk) * keep));
        }
    }
    if (di.blow == DeathBlow::Fire && vr_ragdoll_active_fire_death.value > 0.f)
    {
        beginFire(s, p, di, now);
    }
    else if (di.blow == DeathBlow::Poison && vr_ragdoll_active_poison_death.value > 0.f)
    {
        beginPoison(s, p, now);
    }
    else
    {
        // A heavy blow (h: 0 a nail's .. 1 a point-blank super shotgun's): no steps, his knees gone at once.
        const float h     = smooth01((k - 0.35f) / 0.65f);
        const int   most  = za::clamp(static_cast<int>(vr_ragdoll_active_proc_steps.value + 0.5f), 0, 6);
        int         steps = static_cast<int>(static_cast<float>(most) * (1.f - h) + 0.5f);
        steps += di.blow == DeathBlow::Blade && steps > 0 ? 1 : 0;
        steps                 = di.blow == DeathBlow::Blast || di.blow == DeathBlow::World ? 0 : steps;
        const float dur       = procStepTime * (1.f + 0.35f * (1.f - h)) * g.duration;
        const float stepsTime = steps > 0 ? static_cast<float>(steps) * dur : 0.f;
        const float collapse = (0.3f + 0.9f * (1.f - h)) * za::clamp(vr_ragdoll_active_proc_collapse.value, 0.2f, 3.f) *
                               g.duration;
        const float D        = stepsTime + collapse;
        // (Dying on the move (beginDeath's stumble): his own motion carried on with the blow's.)
        const glm::vec3 walked = d.stumble ? level(d.walk) : glm::vec3{0.f};
        const glm::vec3 carry  = walked + d.blowDir * (0.6f + 0.8f * za::min(k, 1.5f));
        steps                  = glm::length(walked) > 1e-3f ? za::max(steps, 1) : steps;
        startSteps(s, p, glm::length(carry) > 1e-4f ? glm::normalize(carry) : d.blowDir, steps, dur, glm::length(carry));
        const float pin = za::max(vr_ragdoll_active_pin.value, 0.f);
        if (d.stumble)
        {
            // (His weight held up by his muscles while he steps (a stagger's support), giving with his knees.)
            s.pin.force = za::max(pin, 1.f) * (1.f - 0.5f * h);
            s.pin.fade  = Fade{1.f, 0.f, 0.6f * stepsTime, stepsTime + 0.2f};
            s.support   = Fade{0.85f * (1.f - h), 0.f, 0.7f * stepsTime, stepsTime + 0.6f * collapse};
        }
        else
        {
            s.pin.force = pin * (1.f - h);
            s.pin.fade  = Fade{1.f, 0.f, 0.f, 0.15f + 0.25f * (1.f - h)};
        }
        setFades(s,
                 Fade{1.f, 0.f, stepsTime, D},
                 Fade{1.f, 0.f, 0.1f + 0.6f * stepsTime * (1.f - h), D + 0.5f},
                 Fade{1.f, 0.f, stepsTime + 0.2f, D + 1.f},
                 Fade{1.f, 0.f, 0.1f + 0.6f * stepsTime, D + 0.6f});
        d.length = za::max(D + 0.6f, 0.8f);
        // A light blow: his other hand to the wound in his body too.
        if (d.woundArm >= 0 && d.woundPart >= 0 && h < 0.5f && channelOf(p.rig->bones[d.woundPart]) == Channel::Torso)
        {
            const int other = 1 - d.woundArm;
            if (limbWhole(s, p, other) && !onBone(*p.rig, d.woundPart, s.chain[static_cast<za::SizeT>(other)][0]))
            {
                d.woundArm2 = other;
            }
        }
        // The topple: his chest pushed along the blow, his pelvis a third, his arms between; his legs not.
        const float push = za::max(vr_ragdoll_active_proc_push.value, 0.f) * za::min(k, 2.f);
        for (int b = 0; b < p.count; b++)
        {
            if (cut(p, b))
            {
                continue;
            }
            const Channel ch    = channelOf(p.rig->bones[b]);
            const float   share = b == 0 ? 0.35f : ch == Channel::Legs ? 0.f : ch == Channel::Arms ? 0.6f : 1.f;
            addVel(p, b, d.blowDir * (push * share));
        }
        // A blast: launched (unless the blast's own push threw him already) and tumbling.
        if (di.blow == DeathBlow::Blast)
        {
            glm::vec3 vel{0.f};
            (void)massCentre(p, &vel);
            const glm::vec3 out  = glm::length(level(vel)) < 3.f ? d.blowDir * (2.5f * k) : glm::vec3{0.f};
            const float     lift = za::max(2.f * k - za::max(vel.z, 0.f), 0.f);
            for (int b = 0; b < p.count; b++)
            {
                if (!cut(p, b))
                {
                    addVel(p, b, out + glm::vec3{0.f, 0.f, lift});
                }
            }
            const glm::vec3 axis = glm::cross(glm::vec3{0.f, 0.f, 1.f}, d.blowDir);
            spinWhole(p, axis * (5.f * za::clamp(vr_ragdoll_active_launch_spin.value, 0.f, 3.f) * za::min(k, 1.5f)));
        }
    }
    if (vr_debug_ragdoll.value)
    {
        Con_Printf("ragdoll: procedural death, a %s blow (%.0f damage, %.0f units off): force %.2f, %d steps, %.2f s%s%s\n",
                   deathBlowName(di.blow),
                   di.blowDmg,
                   di.blowDist,
                   k,
                   d.stumble ? d.stepsLeft + 1 : 0,
                   d.length,
                   d.woundArm2 >= 0 ? ", both hands on the wound" : "",
                   d.twitchLeft > 0 ? ", to twitch" : "");
    }
}

void procFrame(State& s, const Parts& p, const Context& c, float t)
{
    Death& d = s.death;
    if (d.collapse)
    {
        return;
    }
    // The leg that stepped last stays planted a moment, then lets go (the stumble moves on to the other).
    if (d.proc && d.stumble)
    {
        for (int leg = 2; leg < 4; leg++)
        {
            Reach& r = s.reach[static_cast<za::SizeT>(leg)];
            if (leg != d.stepLeg && r.weight > 0.f && d.flailFrom < 0.0 && d.airFrom < 0.0)
            {
                r.weight = za::max(0.f, r.weight - c.dt * 2.5f);
            }
        }
    }
    if (d.sufferFrom >= 0.0 && d.blow == static_cast<za::U8>(DeathBlow::Fire))
    {
        fireFrame(s, p, c, t);
    }
    else if (d.sufferFrom >= 0.0 && d.blow == static_cast<za::U8>(DeathBlow::Poison))
    {
        poisonFrame(s, p, c);
    }
    airFrame(s, p, c, t);
    twitchFrame(s, p, c, t);
    // (vr_debug_ragdoll 2: its reel each tenth of a second: its middle's height and motion, the pin, the legs.)
    if (vr_debug_ragdoll.value >= 2.f && d.proc && t < 4.f &&
        static_cast<int>(t * 10.f) != static_cast<int>((t - c.dt) * 10.f))
    {
        glm::vec3       vel{0.f};
        const glm::vec3 mid = massCentre(p, &vel);
        Con_Printf(
            "deathproc: %d t %.2f middle %.2f m up, %.2f m/s level %.2f up; pin %.2f; legs %.2f (%.2f..%.2f); step %d, "
            "%d left\n",
            c.num,
            t,
            mid.z - floorAt(c, mid, 0.3f, mid.z),
            glm::length(level(vel)),
            vel.z,
            s.pin.force > 0.f ? fadeAt(s.pin.fade, t) * s.pin.force : 0.f,
            fadeAt(s.fade[static_cast<za::SizeT>(Channel::Legs)], t),
            s.fade[static_cast<za::SizeT>(Channel::Legs)].t0,
            s.fade[static_cast<za::SizeT>(Channel::Legs)].t1,
            d.stepLeg,
            d.stepsLeft);
    }
}

bool deathPending(const State& s, double now)
{
    const Death& d = s.death;
    if (!d.on || d.collapse)
    {
        return false;
    }
    const float t = static_cast<float>(now - s.begun);
    return (d.twitchLeft > 0 && t < d.length + twitchWindow) || (d.sufferFrom >= 0.0 && now < d.sufferUntil + 1.5) ||
           (d.flailFrom >= 0.0 && now < d.flailUntil) || d.airFrom >= 0.0 ||
           (t < 3.f && vr_ragdoll_active_death_air.value > 0.f);
}
} // namespace detail

} // namespace qvr::ragactive
