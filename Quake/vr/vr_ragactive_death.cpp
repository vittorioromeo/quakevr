// vr_ragactive_death.cpp -- procedural active deaths (deathproc; archive/ROUND26.md, "deathproc"): his baked death animation
// played only by vr_ragdoll_active_baked's chance; else the frame he went limp in held and the reel his own, from the
// killing blow (combat.cpp VR_Ragdoll_NoteDeathBlow: its kind, damage and way): pushed the way it drove him (his chest
// more than his pelvis: he topples), stumbling steps after it (a light blow's several, a heavy one's none), a hand or
// two on the wound, his knees giving, then down. Over every active death: the airborne flail falling from a height or
// blown up, a few weakening twitches once he lies still; burnt to death a frantic flailing and patting, then rolling on
// the floor; poisoned, doubling over clutching his throat and stomach, convulsing. What it shares with vr_ragactive.cpp
// is vr_ragactive_internal.hpp. deaths2 (archive/ROUND26.md, "deaths2"): the steps (a blow's, a burning or poisoned one's) are
// a shove's stagger's balance steps (beginDyingStagger: no support holding him up as his feet leave the floor), his
// arms flailing; he gives way after them (staggerDies) and his legs give; a beheaded or popped one twitches once down.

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
constexpr float fireRollTime = 3.f; // s: then rolls on the floor this long (deaths2: 2.5 before)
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

// A dying stagger (deaths2, his words 2026-12-04: "replacing the sort of like floating behavior with ... the steps for
// the balance that are used for the shoving and kicking impacts"): a shove's stagger (vr_ragactive.cpp beginStagger:
// its pin carried along `dir` and following the floor under his planted feet, his legs bearing his weight, capture
// steps backpedalling or sidestepping) over `travel` m and `time` s, beaten: he gives way after `steps` steps, `dieBy`
// s from now at the latest (staggerDies: no knockdown's fall, his death's collapse). `balance` (0..1) holds him up and
// his torso firm; `push` his top's shove. His arms are his death's (staggerFlail, fireFrame, poisonFrame). False (none
// begun: the old stumble's) with vr_ragdoll_active_proc_stagger 0, no steps, a leg gone, or swimming.
bool beginDyingStagger(
    State&           s,
    const Parts&     p,
    const DeathInfo& di,
    const glm::vec3& dir,
    int              steps,
    float            travel,
    float            time,
    float            balance,
    float            push,
    float            dieBy,
    double           now)
{
    if (vr_ragdoll_active_proc_stagger.value == 0.f || steps <= 0 || s.mode == Mode::Swimming || !limbWhole(s, p, 2) ||
        !limbWhole(s, p, 3))
    {
        return false;
    }
    Death& d    = s.death;
    d.clipFrame = s.clip.first;
    StaggerInfo si;
    si.dir     = dir;
    si.travel  = za::max(travel, 0.1f);
    si.time    = za::max(time, 0.3f);
    si.balance = za::clamp(balance, 0.f, 0.45f); // (under half: beaten)
    si.push    = push;
    si.first = si.last = 0; // (his standing frame: a shove's stance)
    si.boxFloor        = di.boxFloor;
    si.floorBelow      = di.floorBelow;
    beginStagger(s, p, si, now);
    Stagger&    g = s.stagger;
    const float t = static_cast<float>(now - s.begun);
    g.dying       = true;
    g.giveAfter   = steps;
    g.stepsMost   = za::max(g.stepsMost, steps);
    g.dieBy       = t + za::max(dieBy, 0.4f);
    d.staggered   = true;
    d.stumble     = false;
    d.stepLeg     = -1;
    d.stepsLeft   = 0;
    d.woundArm2   = -1;            // (a hand on his wound, if any, stays there; the other flails: staggerFlail)
    d.length      = g.dieBy + 3.f; // (until he gives way: staggerDies)
    s.fade[static_cast<za::SizeT>(Channel::Arms)] = Fade{1.f, 1.f, 0.f, 0.f};
    for (Reach& r : s.reach)
    {
        r.weight = 0.f;
    }
    return true;
}

// A dying stagger's arms (deaths2; vr_ragdoll_active_death_flail): flung up and out, wheeling wildly about his shoulders,
// each at its own pace, jerked aside now and then; on a little as he goes down (flailArmsUntil), then let go.
void staggerFlail(State& s, const Parts& p, const Context& c, float t)
{
    Death&      d = s.death;
    const float k = za::clamp(vr_ragdoll_active_death_flail.value, 0.f, 2.f);
    float       ease{1.f};
    if (!staggeringToDeath(s))
    {
        if (d.gaveAt < 0.0 || d.flailArmsUntil < 0.0)
        {
            return;
        }
        if (c.now >= d.flailArmsUntil)
        {
            d.flailArmsUntil = -1.0; // (done: his arms let go, once)
            for (int arm = 0; arm < 2; arm++)
            {
                s.reach[static_cast<za::SizeT>(arm)].weight = arm == d.woundArm ? s.reach[static_cast<za::SizeT>(arm)].weight
                                                                                : 0.f;
            }
            return;
        }
        ease = 1.f - smooth01(static_cast<float>((c.now - d.gaveAt) / za::max(d.flailArmsUntil - d.gaveAt, 0.05)));
    }
    if (k <= 0.f)
    {
        return;
    }
    const int       chest = chestOf(p);
    const glm::quat qc    = bodyRot(p, chest);
    const glm::vec3 front = qc * glm::vec3{1.f, 0.f, 0.f}, side = qc * glm::vec3{0.f, 1.f, 0.f},
                    up   = qc * glm::vec3{0.f, 0.f, 1.f};
    const float     wide = za::min(k, 1.5f);
    for (int arm = 0; arm < 2; arm++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(arm)];
        if (arm == d.woundArm)
        {
            continue; // (his hand on the wound: deathWound's)
        }
        if (!limbWhole(s, p, arm))
        {
            r.weight = 0.f;
            continue;
        }
        const float     len  = limbLength(s, p, arm);
        const float     sgn  = arm == 0 ? 1.f : -1.f;
        const glm::vec3 root = shoulderOf(s, p, arm);
        const float     ph = twoPi * (1.8f + 0.55f * static_cast<float>(arm)) * k * t + static_cast<float>(arm) * 2.1f;
        // (A jerk every fifth of a second, its own way: a hand flung aside.)
        const za::U32   beat = hash(static_cast<za::U32>(c.num),
                                    static_cast<za::U32>(t * 5.f) * 2u + static_cast<za::U32>(arm));
        const glm::vec3 jerk = side * (roll(beat, 1u) - 0.5f) + up * (roll(beat, 2u) - 0.3f) +
                               front * (roll(beat, 3u) - 0.5f);
        r.goal = root + (side * (sgn * (0.45f + 0.15f * za::sin(0.6f * ph))) + up * (0.2f + 0.45f * za::cos(ph) * wide) +
                         front * (0.25f + 0.35f * za::sin(ph) * wide) + jerk * (0.35f * wide)) *
                            len;
        r.weight   = ease * smooth01(t / 0.12f) * za::min(k, 1.f);
        r.strength = za::clamp(0.55f + 0.25f * k, 0.f, 1.f);
    }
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
    // (deaths2: away from the flames on a stagger's balance steps, his feet on the floor: no support floating him.)
    if (beginDyingStagger(s, p, di, dir, 4, 1.5f, run, 0.25f, 0.4f, run + 0.3f, now))
    {
        d.collapseTime = 0.6f;
        d.length       = run + fireRollTime * k;
        return;
    }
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
void beginPoison(State& s, const Parts& p, const DeathInfo& di, double now)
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
    const glm::vec3 way      = glm::length(ahead) > 1e-3f ? glm::normalize(ahead) : d.blowDir;
    // (deaths2: staggering on a few slow balance steps, doubled over, then his knees give: no support floating him.)
    if (beginDyingStagger(s, p, di, way, 3, 0.5f, 0.55f * span, 0.1f, 0.3f, 0.6f * span + 0.3f, now))
    {
        d.collapseTime = 0.75f * span;
        d.length       = span;
        return;
    }
    startSteps(s, p, way, 2, 0.45f, 0.5f);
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
    const bool      going  = d.staggered && d.gaveAt >= 0.0; // (deaths2: given way, on his way down)
    if (!staggeringToDeath(s) && c.now >= d.sufferUntil && (down || c.now >= d.sufferUntil + 0.8))
    {
        const float k = d.sufferK;
        d.flailFrom   = c.now;
        d.flailUntil  = c.now + fireRollTime * k;
        d.flailVigour = 1.f + 3.5f * k * za::clamp(vr_ragdoll_active_death_flail.value, 0.5f, 2.f); // (deaths2: wilder)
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
    const float age = static_cast<float>(c.now - d.sufferFrom);
    const float fk  = za::clamp(vr_ragdoll_active_death_flail.value, 0.f, 2.f);
    if (going && !down)
    {
        // (Given way, going down: every limb flailing, his legs kicking (deaths2, "a lot more flailing of the arms and
        // legs"), until the floor and the roll.)
        deathFlailLimbs(s, p, za::min(1.5f, (0.8f + 0.4f * d.sufferK) * za::max(fk, 0.3f)), age);
        return;
    }
    // His arms: wheeling wide and fast, slapping in at his chest and head every half beat, jerked (deaths2: wilder).
    const glm::quat qc    = bodyRot(p, chest);
    const glm::vec3 front = qc * glm::vec3{1.f, 0.f, 0.f}, side = qc * glm::vec3{0.f, 1.f, 0.f},
                    up      = qc * glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 chestAt = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const float     wild    = za::min(fk, 1.5f);
    for (int arm = 0; arm < 2; arm++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(arm)];
        if (!limbWhole(s, p, arm))
        {
            continue;
        }
        const float     len  = limbLength(s, p, arm);
        const float     sgn  = arm == 0 ? 1.f : -1.f;
        const float     ph   = twoPi * (2.3f + 0.9f * wild) * age + static_cast<float>(arm) * 2.6f;
        const glm::vec3 root = shoulderOf(s, p, arm);
        const za::U32   beat = hash(static_cast<za::U32>(c.num),
                                    static_cast<za::U32>(age * 6.f) * 2u + static_cast<za::U32>(arm));
        const glm::vec3 jerk = side * (roll(beat, 1u) - 0.5f) + up * (roll(beat, 2u) - 0.4f) +
                               front * (roll(beat, 3u) - 0.5f);
        const glm::vec3 wide = root + (front * (0.3f + (0.3f + 0.15f * wild) * za::sin(ph)) +
                                       up * ((0.5f + 0.2f * wild) * za::cos(ph * 0.7f)) + side * (sgn * 0.5f) +
                                       jerk * (0.4f * wild)) *
                                          len;
        const glm::vec3 pat = chestAt + front * (0.12f) + up * (arm == 0 ? 0.15f : -0.05f) * len + side * (-sgn * 0.05f);
        const float slap = za::max(za::sin(ph * 0.5f), 0.f);
        r.goal           = glm::mix(wide, pat, slap * slap);
        r.weight         = za::min(1.f, age / 0.15f);
        r.strength       = za::clamp(0.7f + 0.3f * d.sufferK, 0.f, 1.f);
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
        if (d.sufferK > 0.f)
        {
            d.sufferK         = 0.f; // (done: his hands let go, once)
            s.reach[0].weight = s.reach[1].weight = 0.f;
        }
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
    torquePart(p, chest, tq);
    torquePart(p, 0, -tq);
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
    if (s.mode == Mode::Swimming || d.flailFrom >= 0.0)
    {
        d.airFrom = -1.0; // the new action owns the reaches
        return;
    }
    if (on <= 0.f && d.airFrom < 0.0)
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
    if (on > 0.f && air)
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
        for (Reach& r : s.reach)
        {
            if (d.limp && r.weight > 0.f)
            {
                r.strength *= r.weight; // (eased in by strength: by weight, half of it was his standing pose)
                r.weight = 1.f;
            }
        }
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
// The floating measure (deaths2; his note 2026-12-04: "their legs don't seem like they are supporting their body ...
// floating a bit and toppling while their legs are floating off the floor"): over his first 4 s, the time his pelvis
// is up (over uprightLegs of its height as he died: not down yet) and of that the time both his feet are off the
// floor (each foot's end footGapUnits over the floor there, past its sole as he died). vr_debug_ragdoll: a `deathfeet:`
// line once he is down (or at 4 s); the ragtest's procedural rows check it.
constexpr float uprightLegs = 0.65f; // (his pelvis this share of its height as he died: not down yet; lying is about half)
constexpr float footGapUnits = 3.f;
constexpr float footMeasured = 4.f; // s

void footMeasure(State& s, const Parts& p, const Context& c, float t)
{
    Death& d = s.death;
    if (!d.proc || s.mode == Mode::Swimming)
    {
        return;
    }
    // (rvrag L3: collapseSupport reads the feet's gaps while his knees give: kept fresh for it past the measure's 4.5 s
    // and with a leg lost (no foot there: off the floor); the measure itself as before, both legs whole.)
    const bool whole[2] = {limbWhole(s, p, 2), limbWhole(s, p, 3)};
    const bool measure  = t <= footMeasured + 0.5f && whole[0] && whole[1];
    const bool support  = d.staggered && d.gaveAt >= 0.0 && d.giveSupport > 0.f && s.mode == Mode::Dying;
    if (!measure && !support)
    {
        return;
    }
    za::Array<float, 2> gap{};
    float               lenSum = 0.f;
    for (int leg = 2; leg < 4; leg++)
    {
        const auto i = static_cast<za::SizeT>(leg - 2);
        if (!whole[i])
        {
            gap[i] = 1e6f; // (m: no foot)
            continue;
        }
        const float     len  = limbLength(s, p, leg);
        const glm::vec3 foot = limbEnd(s, p, leg);
        gap[i]               = foot.z - floorAt(c, foot, 0.5f * len, foot.z - len);
        lenSum += len;
    }
    if (!measure)
    {
        d.gapNow[0] = gap[0] - d.sole[0];
        d.gapNow[1] = gap[1] - d.sole[1];
        return;
    }
    if (!d.soleSet)
    {
        d.soleSet = true;
        for (za::SizeT i = 0; i < 2; i++)
        {
            d.sole[i] = za::clamp(gap[i], -0.15f * lenSum, 0.12f * lenSum);
        }
    }
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
    const float     legLen = 0.5f * lenSum;
    const float     floor  = c.floorBelow ? c.floorBelow(pelvis, airProbe) : -1e30f;
    const float     height = floor > -1e29f ? pelvis.z - floor : legLen;
    d.up0                  = d.up0 > 0.f ? d.up0 : za::max(height, 0.1f); // (as he died: his first frame's)
    d.upNow                = height / d.up0;
    (void)legLen;
    const bool  upright = d.upNow > uprightLegs;
    const float off     = footGapUnits / p.m2u;
    d.gapNow[0]         = gap[0] - d.sole[0];
    d.gapNow[1]         = gap[1] - d.sole[1];
    if (upright && t <= footMeasured)
    {
        d.uprightTime += c.dt;
        d.floatTime += gap[0] - d.sole[0] > off && gap[1] - d.sole[1] > off ? c.dt : 0.f;
    }
    else if (!d.footLine && (t > footMeasured || (t > 0.3f && !upright)) && vr_debug_ragdoll.value)
    {
        d.footLine = true;
        Con_Printf("deathfeet: %d a %s death (%s): upright %.2f s, both feet off the floor %.2f s of it (%.0f%%)\n",
                   c.num,
                   deathBlowName(static_cast<DeathBlow>(d.blow)),
                   d.staggered ? "a dying stagger" : "the old stumble",
                   d.uprightTime,
                   d.floatTime,
                   d.uprightTime > 0.f ? 100.f * d.floatTime / d.uprightTime : 0.f);
    }
}
// After a dying stagger gives way (deaths2): his weight held up by his legs only while a foot is on the floor (the
// lower foot within footGapUnits of it, eased out by 3 units more), the stagger's support as he gave way eased off over
// 0.7 of his collapse: his knees give, he sinks onto his feet and topples; with both feet off the floor nothing holds
// him up (the old stumble's support floated him).
void collapseSupport(State& s, const Parts& p, const Context& c, float t)
{
    Death& d = s.death;
    if (!d.staggered || d.gaveAt < 0.0 || d.giveSupport <= 0.f || s.mode != Mode::Dying)
    {
        return;
    }
    const float since = static_cast<float>(c.now - d.gaveAt);
    const float span  = 0.7f * za::max(d.collapseTime, 0.2f);
    if (since > span)
    {
        d.giveSupport = 0.f;
        s.support     = Fade{0.f, 0.f, 0.f, 0.f};
        return;
    }
    const float lower   = za::min(d.gapNow[0], d.gapNow[1]) * p.m2u;
    const float contact = 1.f - smooth01((lower - footGapUnits) / 3.f);
    const float up      = d.giveSupport * (1.f - smooth01(since / span)) * contact;
    s.support           = Fade{up, up, t, t};
}
} // namespace

namespace detail
{
void procBegin(State& s, const Parts& p, const DeathInfo& di, double now)
{
    Death& d = s.death;
    if (d.on && d.collapse && di.headless)
    {
        headLost(s); // (deaths2: beheaded or his head popped as he died: a few spasms once down)
    }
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
        beginPoison(s, p, di, now);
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
        // (Dying on the move (beginDeath's stumble): his own motion carried on with the blow's in the steps he takes. A
        // blow that leaves him none (a blast's, a heavy one's, the world's) stops him: he goes its way, as if he had
        // stood.)
        const glm::vec3 walked = d.stumble ? level(d.walk) : glm::vec3{0.f};
        const glm::vec3 carry  = walked + d.blowDir * (0.6f + 0.8f * za::min(k, 1.5f));
        const glm::vec3 way    = glm::length(carry) > 1e-4f ? glm::normalize(carry) : d.blowDir;
        // (deaths2, his words 2026-12-04: "a few steps taken in the direction opposite to the hit ... trying basically
        // to keep balance": a stagger's balance steps (the shove's), his arms flailing, then his legs give. Farther and
        // quicker the harder the blow; a beaten balance, the steadier the lighter.)
        d.collapseTime     = collapse;
        const float travel = ((0.3f + 0.3f * static_cast<float>(steps)) * (0.8f + 0.6f * za::min(k, 1.f)) +
                              0.3f * glm::length(walked)) *
                             za::clamp(g.force, 0.25f, 4.f);
        const float time   = stepsTime + 0.15f * g.duration;
        if (beginDyingStagger(s, p, di, way, steps, travel, time, 0.2f + 0.25f * (1.f - h), 0.5f + za::min(k, 1.f), time + 0.5f, now))
        {
            if (vr_debug_ragdoll.value)
            {
                Con_Printf(
                    "ragdoll: procedural death, a %s blow (%.0f damage, %.0f units off): force %.2f, a dying stagger "
                    "of %d steps, %.0f units over %.2f s, then his legs give over %.2f s%s\n",
                    deathBlowName(di.blow),
                    di.blowDmg,
                    di.blowDist,
                    k,
                    steps,
                    travel * p.m2u,
                    time,
                    collapse,
                    d.twitchLeft > 0 ? ", to twitch" : "");
            }
            return;
        }
        startSteps(s, p, way, steps, dur, glm::length(carry));
        // (Blown up, the harder the blast or its throw, the limper: nothing of a pose left to hold and nothing to stand
        // on, or he stood up in the air (the author, 2026-12-31: "ragdolling without any baked death animation is
        // fine"); only his arms and legs flail: airFrame.)
        float held = 1.f;
        if (di.blow == DeathBlow::Blast)
        {
            glm::vec3 vel{0.f};
            (void)massCentre(p, &vel);
            // (Thrown at 4 m/s, or about to be: limp.)
            held       = di.torn ? 0.f : (1.f - h) * (1.f - smooth01((glm::length(vel - di.walk) - 1.f) / 3.f));
            d.limp     = held < 0.5f;
            d.woundArm = d.limp ? -1 : d.woundArm;
        }
        const float pin = za::max(vr_ragdoll_active_pin.value, 0.f) * held;
        if (d.stumble)
        {
            // (His weight held up by his muscles while he steps (a stagger's support), giving with his knees.)
            s.pin.force = za::max(pin, held) * (1.f - 0.5f * h);
            s.pin.fade  = Fade{1.f, 0.f, 0.6f * stepsTime, stepsTime + 0.2f};
            s.support   = Fade{0.85f * (1.f - h), 0.f, 0.7f * stepsTime, stepsTime + 0.6f * collapse};
        }
        else
        {
            s.pin.force = pin * (1.f - h);
            s.pin.fade  = Fade{1.f, 0.f, 0.f, 0.15f + 0.25f * (1.f - h)};
        }
        setFades(s,
                 Fade{held, 0.f, stepsTime, D},
                 Fade{held, 0.f, 0.1f + 0.6f * stepsTime * (1.f - h), D + 0.5f},
                 Fade{held, 0.f, stepsTime + 0.2f, D + 1.f},
                 Fade{held, 0.f, 0.1f + 0.6f * stepsTime, D + 0.6f});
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
        twitchFrame(s, p, c, t); // (deaths2: beheaded or popped, his twitches once down: headLost)
        return;
    }
    // (A dying stagger left some other way than giving way (a swim took him): no stagger holding him up.)
    if (d.staggered && d.gaveAt < 0.0 && !(s.mode == Mode::Stagger && s.stagger.dying))
    {
        dyingStaggerEnds(s);
    }
    footMeasure(s, p, c, t);
    collapseSupport(s, p, c, t);
    if (d.sufferFrom < 0.0)
    {
        staggerFlail(s, p, c, t); // (deaths2: his arms flailing as he staggers to his death, then going down)
    }
    // The leg that stepped last stays planted a moment, then lets go (the stumble moves on to the other). After a dying
    // stagger both feet stay planted while he goes down, and let go once his fall is over (d.length): nothing drives him.
    const bool fallen = d.staggered && d.gaveAt >= 0.0 && s.mode == Mode::Dying && !d.crawl && t > d.length;
    if (d.proc && (d.stumble || fallen))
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
            "%d left; %s, support %.2f, pelvis %.2f of its height, feet %.1f %.1f u over the floor\n",
            c.num,
            t,
            c.floorBelow ? mid.z - c.floorBelow(mid, airProbe) : 0.f,
            glm::length(level(vel)),
            vel.z,
            s.pin.force > 0.f ? fadeAt(s.pin.fade, t) * s.pin.force : 0.f,
            fadeAt(s.fade[static_cast<za::SizeT>(Channel::Legs)], t),
            s.fade[static_cast<za::SizeT>(Channel::Legs)].t0,
            s.fade[static_cast<za::SizeT>(Channel::Legs)].t1,
            d.stepLeg,
            d.stepsLeft,
            modeName(s.mode),
            fadeAt(s.support, t),
            d.upNow,
            d.gapNow[0] * p.m2u,
            d.gapNow[1] * p.m2u);
    }
}

bool deathPending(const State& s, double now)
{
    const Death& d = s.death;
    if (!d.on)
    {
        return false;
    }
    const float t = static_cast<float>(now - s.begun);
    if (d.collapse)
    {
        return d.twitchLeft > 0 && t < d.length + twitchWindow; // (deaths2: a beheaded one's twitches)
    }
    return (d.twitchLeft > 0 && t < d.length + twitchWindow) || (d.sufferFrom >= 0.0 && now < d.sufferUntil + 1.5) ||
           (d.flailFrom >= 0.0 && now < d.flailUntil) || d.airFrom >= 0.0 ||
           (t < 3.f && vr_ragdoll_active_death_air.value > 0.f);
}

void dyingStaggerEnds(State& s)
{
    Stagger& g = s.stagger;
    if (!g.dying)
    {
        return;
    }
    g.dying = false;
    if (g.outcome == Outcome::Going)
    {
        g.outcome = Outcome::Fell;
    }
    g.on = false;
    if (s.mode == Mode::Stagger)
    {
        setMode(s, Mode::Dying);
    }
    dropPin(s.pin);
    s.pin.force = 0.f;
    s.support   = Fade{0.f, 0.f, 0.f, 0.f};
    if (s.death.gaveAt < 0.0)
    {
        s.death.gaveAt = s.begun; // (ended, not given way: no collapse of its own; his death's fades as they are)
    }
}

void staggerDies(State& s, const Parts& p, const Context& c, float t, const char* why)
{
    Death&          d     = s.death;
    const Stagger&  g     = s.stagger;
    const int       steps = g.steps;
    const glm::vec3 dir   = g.dir;
    const float     keep  = fadeAt(s.support, t);
    dyingStaggerEnds(s);
    d.gaveAt = c.now;
    // (His death's first frame held again (the most upright), his legs giving now: his weight held up only through a
    // foot on the floor (collapseSupport: his knees giving over the collapse, never floating him); his arms flailing on
    // a moment as he goes.)
    s.clip           = Clip{d.clipFrame, d.clipFrame, static_cast<float>(d.clipFrame), c.now, 10.f};
    d.giveSupport    = keep;
    s.support        = Fade{0.f, 0.f, 0.f, 0.f};
    const float col  = za::max(d.collapseTime, 0.2f);
    const bool  fire = d.blow == static_cast<za::U8>(DeathBlow::Fire);
    setFades(s,
             Fade{0.85f, 0.f, t, t + col},
             Fade{0.8f, 0.f, t + 0.1f, t + col + 0.5f},
             Fade{1.f, 0.f, t + 0.3f, t + col + (fire ? fireRollTime : 1.f)},
             Fade{0.8f, 0.f, t + 0.1f, t + col + 0.6f});
    d.length         = t + col + 0.6f;
    d.flailArmsUntil = c.now + 0.25 + 0.35 * static_cast<double>(za::min(col, 1.f));
    if (fire)
    {
        d.sufferUntil = za::min(d.sufferUntil, c.now); // (the roll once he is down)
        d.length      = t + col + fireRollTime * d.sufferK;
    }
    // (His topple: his chest on along his way, harder the harder the blow.)
    const int   chest = chestOf(p);
    const float push  = 0.35f * za::max(vr_ragdoll_active_proc_push.value, 0.f) * za::clamp(d.force, 0.2f, 1.f);
    if (chest > 0 && !cut(p, chest) && push > 0.f)
    {
        addVel(p, chest, dir * push);
    }
    if (vr_debug_ragdoll.value)
    {
        Con_Printf("ragdoll: %d staggering to his death gives way at %.2f s (%s) after %d steps: his legs give over %.2f s\n",
                   c.num,
                   t,
                   why,
                   steps,
                   col);
    }
}

void headLost(State& s)
{
    Death& d = s.death;
    if (!d.on || d.twitchLeft > 0 || d.twitched > 0)
    {
        return;
    }
    d.twitchLeft = za::clamp(static_cast<int>(vr_ragdoll_active_twitch.value + 0.5f), 0, 12);
    d.twitchK    = 0.8f * za::clamp(vr_ragdoll_active_twitch_strength.value, 0.f, 3.f);
}
} // namespace detail

} // namespace qvr::ragactive
