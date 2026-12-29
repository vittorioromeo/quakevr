// vr_foegrab.cpp -- holding enemies: see vr_foegrab.hpp.

#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_agpose.hpp"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_disarmhull.hpp"
#include "vr_edictindex.hpp"
#include "vr_entclass.hpp"
#include "vr_entref.hpp"
#include "vr_grunts.hpp"
#include "vr_grip.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_hitmodel.hpp"
#include "vr_meleetell.hpp"
#include "vr_mgroups.hpp"
#include "vr_motion.hpp"
#include "vr_move.hpp"
#include "vr_profile.h"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "vr_timescale.hpp"
#include "vr_units.hpp"
#include "vr_foegrab_internal.hpp"
#include "vr_foegrab.hpp"
#include "vr_mem.hpp"
#include "vr_modelcollide_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_physics.hpp"
#include "vr_ragactive.hpp"
#include "vr_geom.hpp"
#include "cvars/vr_cvars_foegrab.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "cvars/vr_cvars_worn.hpp"
#include "tunables/vr_tunables_foegrab.hpp"
#include "tunables/vr_tunables_misc_l.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_host.h"
#include "vr_api_phys.h"

namespace foegrab::detail
{
namespace
{
constexpr int    grabBit[2]     = {1 << 1, 1 << 3};   // QVR_VRBITS0_*HAND_GRABBING
constexpr int    prevGrabBit[2] = {1 << 2, 1 << 4};   // QVR_VRBITS0_*HAND_PREVGRABBING
constexpr int    climbingBit[2] = {1 << 15, 1 << 16}; // QVR_VRBITS0_*HAND_CLIMBING (vr_climb.cpp, this frame)
constexpr double lateGrab       = 0.2; // s: a grip pressed this long before the fist touches the enemy still takes hold
constexpr float palmRadiusCm = 3.5f; // the palm's sphere (alone where the fist isn't known: another player's, a dedicated server)
constexpr float  maxInsideCm = 25.f; // a fist's sphere at most this deep in the model holds (at the surface nearest it)
constexpr float  searchReach = 96.f; // units a model is found out of its box (hitmodel's VR_HITMODEL_REACH)
constexpr float  teleportStep = 64.f; // units: a held enemy moved further in a frame (teleported) is let go
constexpr double breakGrace   = 0.25; // s: a hand pulled past vr_foegrab_break lets go after this long past it,
constexpr float  breakFar     = 2.f;  // or at once this many times as far
constexpr float packBreakFar = 4.f; // (a hold on a worn backpack: only this many times as far; its tug tears it off first)
constexpr float animTime       = 0.12f; // s: the held spot eases to where the model's animation has it
constexpr float animMaxCm      = 20.f;  // and is at most this far from where the body alone (origin, yaw) carries it
constexpr float followMaxSpeed = 480.f; // units/s: a held enemy follows its hands' own move at most this fast
constexpr double throwSettle = 0.15; // s: both hands on it this long before a turn throws (the reach to take hold is none)
constexpr double throwRetry  = 0.5;  // s: after a turn that didn't throw (too strong, away from you), the next try
constexpr float  throwMinArm = 0.1f; // m: a hand nearer the enemy's middle counts as this far (the turn's measure)
constexpr float throwAwayCos = 0.7071f; // a throw within 45 degrees of straight away from you is a shove's (vr_foegrab_throw_away 0)
constexpr float throwWayTime = 0.04f; // s: the turn's way smoothed over about this long (a frame's jitter doesn't pick the side)
constexpr float softReach = 16.f; // units: a hand holds on to the ragdoll's limb nearest it within this (handOver)
constexpr float softStuck = 72.f; // units: and lets go of it when the limb lags this far off for half a second
constexpr float packLiftReach = 48.f; // units: lifted by its worn backpack, a hand this near the pack holds it (pulled off it)
constexpr float carryGrace  = 0.3f; // s: a ragdoll held on passes through the hands (box3d::ragdollGrace, kept up)
constexpr float liftHertz   = 8.f; // Hz: a lifted one's hold's spring (a ragdoll limb's usual: carried, it sags little)
constexpr float neckMinArm  = 0.04f; // m: hands nearer together count as this far apart (the twist's measure)
constexpr float strokeSlack = 6.f;   // units: and more while a twist is under way (it sweeps the palms round)

// Why a hand let go (QC VR_FoeGrab_Released's xWhy).
enum class Why : int
{
    Released  = 0, // the grip let go
    Pulled    = 1, // the hand pulled too far from the spot
    BrokeFree = 2, // its shove broke the hold (vr_foegrab_shove 1)
    Lost      = 3, // the enemy died, was knocked down, moved away; the option off; the hand took something else
    Thrown    = 4, // both hands threw it down (throwCheck)
    Lifted    = 5, // both hands lifted it off its feet (liftCheck)
    Snapped   = 6, // both hands snapped its neck (neckCheck)
    Limb      = 7, // a hand took it by a limb: an active ragdoll held there (limbGrab, vr_foegrab_ragdoll)
};
constexpr double neckSampleStep = 0.008; // s: samples at most this often

// The held monsters: where each was at the end of the last frame (its own movement since is what is slowed).
struct Foe
{
    int       ent{0};
    glm::vec3 last{0.f};
    float     lastYaw{0.f};
    bool      fresh{true}; // taken this frame: no movement of its own yet
};
constexpr int maxFoes = 2 * MAX_SCOREBOARD;
Foe           foes[maxFoes];
int           numFoes = 0;

// The thrown ragdoll's fall (vr_foegrab_throw_test, vr_foegrab_debug): every 0.1 s for a second, how far its torso
// (pelvis to head) leans from upright, how far its feet moved, where its head went along the throw.
struct ThrowTrace
{
    int         ent{0};
    double      start{0.0};
    int         printed{0};
    glm::vec3   dir{0.f};
    glm::vec3   feet0{0.f};
    float       maxTilt{0.f};
    float       tiltHalf{-1.f};
    float       maxFeet{0.f};
    glm::vec3   pelvis0{0.f};
    const char* kind{"throw"}; // (or "shove": a shove's knockdown, shoveTopple)
    // Its torso's whole turn (degrees, every frame's added: two turns over are 720, where its tilt is at most 180), and
    // when its head first dropped below its pelvis's height at the start and when its feet first moved 8 units along.
    glm::vec3 lastTorso{0.f};
    float     turned{0.f};
    float     headDown{-1.f};
    float     feetGo{-1.f};
    glm::vec3 viewer{0.f}; // the first player's origin at the start: where it lies is told from his side (the tests)
    glm::vec3 facing{1.f, 0.f, 0.f}; // its own facing at the start: where it lies is told by it too
};
ThrowTrace throwTrace;

struct FoeGrabScratch
{
    za::Vector<glm::vec4> fist; // the hand's fist in the world (tryTake)
    auto                  members()
    {
        return qvr::mem::list(fist);
    }
};
mem::Scratch<FoeGrabScratch> foegrabScratch{"foegrab"};
} // namespace

using geom::vec;

// Where `player` faces, level (his yaw).
[[nodiscard]] glm::vec3 forwardFlat(edict_t* player)
{
    const float yaw = glm::radians(player->v.v_angle[1]);
    return glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
}

namespace
{
void setVec(float* out, const glm::vec3& v)
{
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}
} // namespace

[[nodiscard]] const char* handName(int h)
{
    return h == 1 ? "main" : "off";
}
[[nodiscard]] float cm()
{
    return 0.01f * units::metresToUnits();
}

namespace
{
[[nodiscard]] Holder* holderOf(edict_t* ent)
{
    const int client = NUM_FOR_EDICT(ent) - 1;
    if (client < 0 || client >= za::min(svs.maxclients, static_cast<int>(MAX_SCOREBOARD)))
    {
        return nullptr;
    }
    return &holders[client];
}
} // namespace

[[nodiscard]] bool debug(int level)
{
    return vr_foegrab_debug.value >= static_cast<float>(level);
}

// The hands' gestures (the two-hand lift and throw, the neck snap, the limb torn off) are the player's, measured on his
// own clock, the same in slow motion as not (vr_timescale, bullet time): their times (the settle, the retry, the
// window, the break's grace) real seconds (times gameSeconds() in the game's time), their speeds real (the hands'
// velocities times timescale::handScale(): in slow motion they are given in the game's time, 1 over the scale faster;
// Sandevistan's are real). Before, a 0.3 slow motion took the settle 0.5 s of the player's, the snap's twist and the
// lift's pull read 3.3 times as fast.
[[nodiscard]] double gameSeconds(double real)
{
    return real * static_cast<double>(timescale::current());
}

// How many times faster than the world a held enemy follows and is pulled by its hands in slow motion (1 over the time
// scale): at the hands' real pace. A real 3 m/s judo pull moves the slowed hand 8-10 m/s of the game's at a 0.3 scale;
// followed and dragged at the world's pace the spot fell behind and the hold broke (vr_foegrab_break) before the
// throw's turn was measured.
[[nodiscard]] float gestureQuick()
{
    return 1.f / za::max(timescale::current(), 0.05f);
}

// This frame's real length (`dt` the game's).
[[nodiscard]] float realFrame(float dt)
{
    return dt / za::max(timescale::current(), 0.01f);
}

// A hand's velocity (the move's) in real metres a second.
[[nodiscard]] glm::vec3 realVel(const glm::vec3& v)
{
    return v * timescale::handScale();
}

// Hand `h`'s gesture velocity in real metres a second: its controller's own (VrHandMove::ownVel; in slow motion the
// slowed hand lags it, capped at vr_timescale_hand_speed of the game's time: a judo throw's 3 m/s pull read 2.4 at a
// 0.3 scale, 1.6 in bullet time's, and never threw), so the same real motion throws, lifts and pulls as at full speed.
[[nodiscard]] glm::vec3 gestureVel(const VrMove& move, int h)
{
    return realVel(move.hands[h].ownVel);
}

namespace
{

// `m`'s body: its origin and its axes turned with its yaw (the server's: what the model as drawn eases to, the client's
// lerp of a walking monster's steps lagging a step at most; the animation's ease takes up the difference).
bool bodyFrame(edict_t* m, glm::vec3& origin, glm::mat3& axes)
{
    origin = vec(m->v.origin);
    const float yaw[3]{0.f, m->v.angles[1], 0.f};
    axes = held::axesFromAngles(yaw, false);
    return true;
}

// The palm's middle of `ent`'s hand `h` (the move's place and turn, the hand's measured frame: grip::handFrame).
[[nodiscard]] glm::vec3 palmOf(edict_t* ent, const VrMove& move, int h)
{
    const grip::HandFrame f = grip::handFrameOf(ent, h, h == 0); // (each player's own: B3d)
    return move.hands[h].pos + held::axesFromAngles(&move.hands[h].rot[0], true) * f.palm;
}
} // namespace

// The same from the controller's own point (VrHandMove::tracked: before the level held the drawn hand out of it).
[[nodiscard]] glm::vec3 trackedPalmOf(edict_t* ent, const VrMove& move, int h)
{
    const grip::HandFrame f = grip::handFrameOf(ent, h, h == 0);
    return move.hands[h].tracked + held::axesFromAngles(&move.hands[h].rot[0], true) * f.palm;
}

namespace
{
// Whether `m` can be held: a living monster, standing in the world (not knocked down: its ragdoll), its model the one
// the hold was taken on (modelindex > 0), the precise hits' target.
[[nodiscard]] bool canHold(edict_t* m, int modelindex = 0)
{
    if (!m || m->free || !(static_cast<int>(m->v.flags) & FL_MONSTER) || m->v.health <= 0.f || m->v.takedamage == 0.f)
    {
        return false;
    }
    const int solid = static_cast<int>(m->v.solid);
    if (solid != SOLID_SLIDEBOX && solid != SOLID_BBOX)
    {
        return false;
    }
    if (modelindex > 0 && static_cast<int>(m->v.modelindex) != modelindex)
    {
        return false;
    }
    return hitmodel::target(m);
}

} // namespace

// A QC function of the monster (with the player as self): its float return (`fallback` without the function); `way`: a
// vector it takes last.
float foegrabCallQc(func_t fn, edict_t* player, edict_t* m, float hand, float extra, float fallback, const glm::vec3* way)
{
    if (!fn)
    {
        return fallback;
    }
    const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
    pr_global_struct->time  = qcvm->time;
    pr_global_struct->self  = EDICT_TO_PROG(player);
    pr_global_struct->other = EDICT_TO_PROG(m);
    G_INT(OFS_PARM0)        = EDICT_TO_PROG(m);
    G_FLOAT(OFS_PARM1)      = hand;
    G_FLOAT(OFS_PARM2)      = extra;
    if (way)
    {
        VectorCopy(&way->x, G_VECTOR(OFS_PARM3));
    }
    PR_ExecuteProgram(fn);
    const float r           = G_FLOAT(OFS_RETURN);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    return r;
}

namespace
{

[[nodiscard]] Foe* foeOf(int ent)
{
    for (int i = 0; i < numFoes; i++)
    {
        if (foes[i].ent == ent)
        {
            return &foes[i];
        }
    }
    return nullptr;
}

void addFoe(edict_t* m)
{
    const int num = NUM_FOR_EDICT(m);
    if (foeOf(num) || numFoes >= maxFoes)
    {
        return;
    }
    foes[numFoes++] = Foe{num, vec(m->v.origin), m->v.angles[1], true};
}

// An enemy breaking free of player `player`'s grasp (a lift timing out: breakFree; a standing one pulled away from its
// hold: release, Why::Pulled): the QC's VR_FoeGrab_BreakFree shoves him back vr_foegrab_free_push metres and plays the
// shove sound (vr_foegrab_free_sound). (An enemy's own shove that breaks the hold, Why::BrokeFree, did both already.)
// (`metres`: the push's own length, a shove-off's: foeshove2; < 0: vr_foegrab_free_push.)
void breakFreeEffects(edict_t* player, edict_t* m, float metres = -1.f)
{
    const float shove = (metres >= 0.f ? metres : za::clamp(vr_foegrab_free_push.value, 0.f, 3.f)) * units::metresToUnits();
    const float sound = vr_foegrab_free_sound.value != 0.f ? 1.f : 0.f;
    (void)foegrabCallQc(bindings().foegrab.BreakFree, player, m, shove, sound, 0.f);
    if (debug())
    {
        Con_Printf("foegrab: %s breaks free: pushes you back %.0f units (sound %d)\n",
                   PR_GetString(m->v.classname),
                   shove,
                   static_cast<int>(sound));
    }
}

void release(edict_t* player, int h, Why why, const char* text)
{
    Holder* hp = holderOf(player);
    if (!hp || !hp->holds[h].active)
    {
        return;
    }
    Hold& g    = hp->holds[h];
    g.active   = false;
    edict_t* m = g.ent > 0 && g.ent < qcvm->num_edicts ? EDICT_NUM(g.ent) : nullptr;
    if (debug())
    {
        Con_Printf("foegrab: %s hand lets go of %s (%d): %s (held %.2f s, stretch %.1f cm)\n",
                   handName(h),
                   m && !m->free ? PR_GetString(m->v.classname) : "?",
                   g.ent,
                   text,
                   qcvm->time - g.since,
                   g.stretch / cm());
    }
    if (m && !m->free && bindings().isVrProgs)
    {
        (void)foegrabCallQc(bindings().foegrab.Released, player, m, static_cast<float>(h), static_cast<float>(why), 0.f);
        if (why == Why::Pulled)
        {
            breakFreeEffects(player, m);
        }
    }
}

// What a grip's search found (search()).
struct Search
{
    edict_t*      best{nullptr}; // the living monster the fist touches with the least gap (null: none)
    hitmodel::Hit hit;           // where (its point nearest the sphere with that gap)
    float         bestGap{1e30f};
    // (The debug's: the nearest model's gap, taken or not, among the spheres searched, and the least the spheres passed
    // over could have: nearestGap is the nearest of all when no more than nearestOver.)
    float nearestGap{1e30f};
    float nearestOver{1e30f};
    int   searched{0}; // (the debug's: the models searched)
};

// The living monster the fist's spheres (`fist`, their bounds lo, hi) touch with the least gap (no more than `lenient`)
// and where. Each model near is posed once for all the spheres (hitmodel::pose), and a sphere too far from its bounds
// to touch it is passed over (archive/ROUND22.md, "The grip's search").
[[nodiscard]] Search search(const za::Vector<glm::vec4>& fist, const glm::vec3& lo, const glm::vec3& hi, float lenient)
{
    const float maxInside = maxInsideCm * cm();
    Search      r;
    for (int num = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); num > 0;
         num     = edictindex::nextFlagged(num, FL_MONSTER))
    {
        edict_t* m = EDICT_NUM(num);
        if (!canHold(m))
        {
            continue;
        }
        bool close = true;
        for (int k = 0; k < 3; k++)
        {
            close = close && lo[k] <= m->v.absmax[k] + searchReach && hi[k] >= m->v.absmin[k] - searchReach;
        }
        if (!close)
        {
            continue;
        }
        r.searched++;
        if (!hitmodel::pose(m))
        {
            continue;
        }
        for (const glm::vec4& s : fist)
        {
            const glm::vec3 c{s};
            hitmodel::Hit   hit;
            float           dist = 0.f;
            // A sphere farther than this can neither be inside (no deeper than maxInside) nor within `lenient`.
            if (!hitmodel::nearestPosed(c, za::max(maxInside, lenient + s.w), hit, dist))
            {
                r.nearestOver = za::min(r.nearestOver, dist - s.w);
                continue;
            }
            const bool inside = glm::dot(c - hit.surface, hit.normal) < 0.f;
            if (inside && dist > maxInside)
            {
                continue;
            }
            const float gap = (inside ? -dist : dist) - s.w;
            r.nearestGap    = za::min(r.nearestGap, gap);
            if (gap <= lenient && gap < r.bestGap)
            {
                r.bestGap = gap;
                r.best    = m;
                r.hit     = hit;
            }
        }
    }
    return r;
}

// Whether `m` wears its backpack now (QC vr_wornpack.qc: .vr_wp_worn 1).
[[nodiscard]] bool wearsPack(edict_t* m)
{
    return m && !m->free && fieldFloatOr(m, fields().vr_wp_worn, 0.f) == 1.f;
}

// The living wearer whose worn backpack the fist's spheres (`fist`, their bounds lo, hi) touch with the least gap (no
// more than `lenient`): null none.
struct PackFound
{
    edict_t* m{nullptr};
    float    gap{1e30f};
};

[[nodiscard]] PackFound packSearch(const za::Vector<glm::vec4>& fist, const glm::vec3& lo, const glm::vec3& hi, float lenient)
{
    PackFound r;
    for (int num = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); num > 0;
         num     = edictindex::nextFlagged(num, FL_MONSTER))
    {
        edict_t*  m = EDICT_NUM(num);
        glm::vec3 mid{0.f}, half{0.f};
        glm::mat3 axes{1.f};
        if (!wearsPack(m) || !canHold(m) || !box3d::wornPackBox(m, mid, axes, half))
        {
            continue;
        }
        const float reach = glm::length(half) + lenient;
        bool        close = true;
        for (int k = 0; k < 3; k++)
        {
            close = close && lo[k] <= mid[k] + reach && hi[k] >= mid[k] - reach;
        }
        if (!close)
        {
            continue;
        }
        const glm::mat3 in = glm::transpose(axes);
        for (const glm::vec4& s : fist)
        {
            const glm::vec3 local = glm::abs(in * (glm::vec3{s} - mid)) - half;
            const float     out   = glm::length(glm::max(local, glm::vec3{0.f}));
            const float     gap   = (out > 0.f ? out : za::max(local.x, za::max(local.y, local.z))) - s.w;
            if (gap <= lenient && gap < r.gap)
            {
                r.gap = gap;
                r.m   = m;
            }
        }
    }
    return r;
}

// Hand `h` takes hold of `m`'s worn backpack (QC vr_wornpack.qc's tug: its pull read by VR_WP_Tug, packStretch): the
// palm put on the pack's surface where it gripped (the face nearest it, the palm's middle a palm's sphere off it), so
// the drawn hand lies on the pack rather than over it, carried with the pack as the body is posed.
bool takePack(edict_t* player, Holder& hd, int h, edict_t* m, const glm::vec3& palm, float gap)
{
    glm::vec3 mid{0.f}, half{0.f}, origin{0.f};
    glm::mat3 axes{1.f}, body{1.f};
    if (!box3d::wornPackBox(m, mid, axes, half) || !bodyFrame(m, origin, body))
    {
        return false;
    }
    const glm::vec3 local   = glm::transpose(axes) * (palm - mid);
    glm::vec3       surface = glm::clamp(local, -half, half);
    glm::vec3       n{0.f};
    if (surface == local)
    {
        int   k     = 0; // (inside it: out through its nearest face)
        float least = 1e30f;
        for (int j = 0; j < 3; j++)
        {
            const float d = half[j] - za::abs(local[j]);
            k             = d < least ? j : k;
            least         = za::min(least, d);
        }
        surface[k] = local[k] < 0.f ? -half[k] : half[k];
        n[k]       = local[k] < 0.f ? -1.f : 1.f;
    }
    else
    {
        n = glm::normalize(local - surface);
    }
    const glm::vec3 palmLocal = surface + n * (palmRadiusCm * cm());
    const glm::vec3 spot      = mid + axes * surface;
    const glm::vec3 palmAt    = mid + axes * palmLocal;
    Hold&           g         = hd.holds[h];
    g                         = Hold{};
    g.active                  = true;
    g.ent                     = NUM_FOR_EDICT(m);
    g.modelindex              = static_cast<int>(m->v.modelindex);
    g.pack                    = true;
    g.packLocal               = palmLocal;
    g.local                   = glm::transpose(body) * (spot - origin);
    g.palmOff                 = glm::transpose(body) * (palmAt - spot);
    g.palmAt                  = palmAt;
    g.lastPalm                = palm;
    g.since                   = qcvm->time;
    g.strength = za::clamp(foegrabCallQc(bindings().foegrab.Strength, player, m, static_cast<float>(h), 0.f, 0.5f), 0.f, 1.f);
    setFieldFloat(m, fields().vr_foegrab_letgo, 0.f);
    addFoe(m);
    if (debug() || vr_worn_backpack_debug.value)
    {
        Con_Printf(
            "foegrab: %s hand takes hold of %s (%d)'s worn backpack, %.1f cm from its fist, the palm moved %.1f units "
            "onto it\n",
            handName(h),
            PR_GetString(m->v.classname),
            g.ent,
            gap / cm(),
            glm::distance(palm, palmAt));
    }
    (void)foegrabCallQc(bindings().foegrab.Taken, player, m, static_cast<float>(h), 0.f, 0.f); // (it spots you: awake, hostile)
    return true;
}

// Whether hand `h` holds a blade stuck in a body (QC's VR_HOLD_EMBED: .vr_embed_main / _off). embedfix: the press that
// took the blade was still within lateGrab as the pull began, and the hand, its fist off the handle, took the body.
[[nodiscard]] bool holdsStuckBlade(edict_t* player, int h)
{
    const int ofs = h == 1 ? fields().vr_embed_main : fields().vr_embed_off;
    const int v   = ofs >= 0 ? fieldInt(player, ofs) : 0;
    return v != 0 && !PROG_TO_EDICT(v)->free;
}

// The hand `h` grips: the living monster its fist touches (the least gap), its spot and hold taken. False: none.
bool tryTake(edict_t* player, Holder& hd, int h, const VrMove& move)
{
    // (Not a flat hand's: H aimed at the body beside the weapon; aimed at the weapon, QC VR_FlatGrab_ReachFrame takes it.)
    if (!(move.vrBits0 & protocol::moveFlatplayBit) && physics::fistOnArmedWeapon(player, h))
    {
        // (The fist on an armed monster's weapon: the weapon's grab, its tug-of-war, not its body: QC
        // vr_armedgrunt.qc VR_AG_PropHandTouch.)
        if (debug(ZA_MATH_FABS(qcvm->time - hd.pressedAt[h]) < 1e-6 ? 1 : 3))
        {
            Con_Printf("foegrab: %s hand grips an armed monster's weapon: left to its tug\n", handName(h));
        }
        return false;
    }
    if (physics::fistOnStuckBlade(player, h))
    {
        // (The fist on a blade stuck in it, or in anything near: the blade's grip, held stuck and pulled out (QC
        // VR_Embed_Grip), not the body round it. embedfix: a loose bayonet regripped in a grunt took the grunt's torso.)
        if (debug(ZA_MATH_FABS(qcvm->time - hd.pressedAt[h]) < 1e-6 ? 1 : 3))
        {
            Con_Printf("foegrab: %s hand grips a stuck blade: left to its grip\n", handName(h));
        }
        return false;
    }
    glm::vec3              palm = palmOf(player, move, h);
    za::Vector<glm::vec4>& fist = foegrabScratch.fist;
    held::fistInWorld(player, h, move.hands[h].pos, move.hands[h].rot, fist);
    // (A hand gone into a live monster's body, drawn held out of it by the face it went in by: it takes hold where it
    // is drawn, not through the body (his note 2026-11-01 18:55: the backpack taken through a grunt facing him).)
    glm::vec3  through{0.f}; // (the tracked palm is here from where the hold is taken: a hold's slack, Hold::slack)
    const auto contact      = modelcollide::contactFor(player, h);
    const int  intoBody     = contact.entity;
    constexpr float heldOff = 16.f; // units: a flat hand no further than this off the spot it closed on takes it there
    if ((move.vrBits0 & protocol::moveFlatplayBit) && hd.gripKnown[h] && glm::distance(hd.gripSpot[h], palm) < heldOff)
    {
        through = hd.gripSpot[h] - palm;
        palm    = hd.gripSpot[h];
        for (glm::vec4& s : fist)
        {
            s += glm::vec4{through, 0.f};
        }
    }
    else if (const int in = intoBody; in > 0)
    {
        const glm::vec3 out = contact.offset;
        through             = out;
        palm += out;
        for (glm::vec4& s : fist)
        {
            s += glm::vec4{out, 0.f};
        }
        if (debug(ZA_MATH_FABS(qcvm->time - hd.pressedAt[h]) < 1e-6 ? 1 : 3) || vr_worn_backpack_debug.value)
        {
            Con_Printf("foegrab: %s hand went into %d's body: takes hold where it is drawn, %.1f units out of it\n",
                       handName(h),
                       in,
                       glm::length(out));
        }
    }
    fist.pushBack(glm::vec4{palm, palmRadiusCm * cm()}); // (the palm's middle too: the fist's spheres are its outside)
    glm::vec3 lo{1e30f}, hi{-1e30f};
    for (const glm::vec4& s : fist)
    {
        lo = glm::min(lo, glm::vec3{s} - s.w);
        hi = glm::max(hi, glm::vec3{s} + s.w);
    }
    const float  lenient     = za::max(0.f, vr_foegrab_leniency.value) * cm();
    const auto   searchStart = za::Clock::nowNanoseconds();
    const Search found       = search(fist, lo, hi, lenient);
    if (debug(2))
    {
        // The search's cost and its result.
        const double ms = static_cast<double>(za::Clock::nowNanoseconds() - searchStart) * 1e-6;
        Con_Printf("foegrab: search %s: %d models, %d spheres, %.3f ms: %d tri %d u %.6f v %.6f gap %.4f\n",
                   handName(h),
                   found.searched,
                   static_cast<int>(fist.size()),
                   ms,
                   found.best ? NUM_FOR_EDICT(found.best) : 0,
                   found.best ? found.hit.tri : -1,
                   found.best ? found.hit.u : 0.f,
                   found.best ? found.hit.v : 0.f,
                   found.best ? found.bestGap : 0.f);
    }
    // (A fist on a living wearer's backpack takes the pack, not the back under it.)
    // (Its pack's own box as drawn and the fist's spheres, no leniency: his note, the pack taken with the hand off it.)
    if (const PackFound pack = packSearch(fist, lo, hi, 0.f); pack.m)
    {
        const bool took = takePack(player, hd, h, pack.m, palm, pack.gap);
        if (took)
        {
            hd.holds[h].slack = glm::distance(palm - through, hd.holds[h].palmAt); // (put onto its surface: no pull yet)
            hd.holds[h].lastPalm = palm - through;
        }
        return took;
    }
    // (Held out by its box's face, the hand can be off the skin there, a waist's 8-15 cm: gripping inside the body took
    // nothing. Then that body's skin nearest where the hand really is: never another's, never a pack behind it.)
    Search inside;
    if (!found.best && intoBody > 0)
    {
        for (glm::vec4& s : fist)
        {
            s -= glm::vec4{through, 0.f};
        }
        inside = search(fist, lo - through, hi - through, lenient);
        if (inside.best != EDICT_NUM(intoBody))
        {
            inside = Search{};
        }
    }
    const Search&        chosen  = inside.best ? inside : found;
    edict_t* const       best    = chosen.best;
    const hitmodel::Hit& bestHit = chosen.hit;
    const float          bestGap = chosen.bestGap;
    if (!best)
    {
        if (debug(ZA_MATH_FABS(qcvm->time - hd.pressedAt[h]) < 1e-6 ? 1 : 3))
        {
            const float gap = za::min(found.nearestGap, found.nearestOver);
            Con_Printf("foegrab: %s hand grips at (%.1f %.1f %.1f): no living enemy within %.1f cm of its fist (%d spheres%s)\n",
                       handName(h),
                       palm.x,
                       palm.y,
                       palm.z,
                       lenient / cm(),
                       static_cast<int>(fist.size()),
                       gap < 1e30f
                           ? va("; the nearest %s%.1f cm", found.nearestGap <= found.nearestOver ? "" : "over ", gap / cm())
                           : "");
        }
        return false;
    }
    glm::vec3 point{0.f}, origin{0.f};
    glm::mat3 axes{1.f}, body{1.f};
    if (!hitmodel::anchorFrame(best, bestHit.tri, bestHit.u, bestHit.v, point, axes) || !bodyFrame(best, origin, body))
    {
        return false; // (its triangle squashed flat in this pose: the next frame's press may take it)
    }
    Hold& g      = hd.holds[h];
    g            = Hold{};
    g.active     = true;
    g.ent        = NUM_FOR_EDICT(best);
    g.modelindex = static_cast<int>(best->v.modelindex);
    g.tri        = bestHit.tri;
    g.u          = bestHit.u;
    g.v          = bestHit.v;
    g.local      = glm::transpose(body) * (point - origin);
    g.palmOff    = glm::transpose(body) * (palm - point);
    g.palmAt     = palm;
    g.lastPalm   = palm - through;
    g.slack      = glm::length(through);
    g.since      = qcvm->time;
    g.strength   = za::clamp(foegrabCallQc(bindings().foegrab.Strength, player, best, static_cast<float>(h), 0.f, 0.5f),
                             0.f,
                             1.f);
    setFieldFloat(best, fields().vr_foegrab_letgo, 0.f);
    addFoe(best);
    if (debug())
    {
        Con_Printf("foegrab: %s hand takes hold of %s (%d) at (%.1f %.1f %.1f), %.1f cm from its fist, hold %.2f\n",
                   handName(h),
                   PR_GetString(best->v.classname),
                   g.ent,
                   point.x,
                   point.y,
                   point.z,
                   bestGap / cm(),
                   g.strength);
    }
    (void)foegrabCallQc(bindings().foegrab.Taken, player, best, static_cast<float>(h), 0.f, 0.f);
    return true;
}
} // namespace

bool groupTakes(edict_t* m, mgroups::Param p)
{
    return m && (isTrainingDummy(m) || mgroups::on(m, p));
}

namespace
{
// The throw's kind of `m` (QC VR_FoeGrab_Throw's xTier): 0 always thrown, 1 only when hurt, 2 never (its monster
// group's Two-Hand Throw, vr_mgrp_<group>_throw: 2 always, 1 when hurt, 0 never); -1 by its mass
// (vr_foegrab_throw_by_mass: the QC's).
[[nodiscard]] float throwTier(edict_t* m)
{
    if (vr_foegrab_throw_by_mass.value != 0.f)
    {
        return -1.f;
    }
    const float kind = mgroups::value(m, mgroups::Param::Throw);
    return kind >= 2.f ? 0.f : (kind >= 1.f ? 1.f : 2.f);
}
} // namespace

[[nodiscard]] const char* throwResult(float r)
{
    return r >= 2.f    ? "the training dummy: would be thrown (it stands)"
           : r >= 1.f  ? "thrown down"
           : r >= 0.f  ? "never thrown (its kind)"
           : r >= -1.f ? "not hurt enough"
                       : "can't be knocked down now (no ragdoll or get-up, no room, down already)";
}

namespace
{
// The fall of `m`'s ragdoll, thrown or shoved down towards level `dir`, traced from now (ThrowTrace, `kind` "throw" or
// "shove"). False: no ragdoll.
bool startTrace(edict_t* m, const glm::vec3& dir, const char* kind, const edict_t* viewer)
{
    glm::vec3 pelvis, head, feet;
    if (!box3d::ragdollStance(NUM_FOR_EDICT(m), pelvis, head, feet))
    {
        return false;
    }
    throwTrace           = ThrowTrace{NUM_FOR_EDICT(m), qcvm->time, 0, dir, feet};
    throwTrace.pelvis0   = pelvis;
    throwTrace.lastTorso = head - pelvis;
    throwTrace.kind      = kind;
    throwTrace.viewer    = viewer ? vec(viewer->v.origin) : feet - dir;
    const float yaw      = glm::radians(m->v.angles[1]);
    throwTrace.facing    = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
    return true;
}
} // namespace

// `player`'s two-hand throw of `m` towards level `dir` (the QC's VR_FoeGrab_Throw: its result), the hands turning it
// about the vertical at `twist` rad/s. Knocked down (1), its ragdoll is turned over about its feet towards `dir`, a
// sweep (box3d::ragdollTopple: vr_foegrab_throw_topple), its feet swept back (_feet_speed), spun with the hands' twist
// (vr_foegrab_throw_spin); `trace`: its fall printed (ThrowTrace).
float throwDown(edict_t* player, edict_t* m, const glm::vec3& dir, float twist, bool trace, float handSpeed)
{
    const float yaw = glm::degrees(za::atan2(dir.y, dir.x));
    // The hands' speed (m/s) as the QC's 4th parameter (systhrow, sysauditB Thrown 8: the launch takes the hands' speed
    // when faster than vr_foegrab_throw_push); foegrabCallQc sets only the first three.
    G_FLOAT(OFS_PARM3) = za::max(handSpeed, 0.f);
    const float result = foegrabCallQc(bindings().foegrab.Throw, player, m, yaw, throwTier(m), 0.f);
    // His grunt as he throws it (his note vrfiringrange_2026-10-09_10-56; the training dummy's "would be thrown" too).
    const bool grunted = result >= 1.f &&
                         climb::grunt(player, vr_foegrab_throw_grunt_sound.value, vr_foegrab_throw_grunt.value);
    if (grunted && debug())
    {
        Con_Printf("foegrab: throw grunt %s %.2f\n",
                   climb::gruntSample(vr_foegrab_throw_grunt_sound.value),
                   za::clamp(vr_foegrab_throw_grunt.value, 0.f, 1.f));
    }
    if (result != 1.f)
    {
        return result;
    }
    constexpr float maxSpin = 4.f * glm::pi<float>(); // rad/s (720 degrees/s)
    const float     spin    = za::clamp(twist * za::max(vr_foegrab_throw_spin.value, 0.f), -maxSpin, maxSpin);
    const float     topple  = glm::radians(za::clamp(vr_foegrab_throw_topple.value, 0.f, 2000.f));
    const bool toppled = topple > 0.f &&
                         box3d::ragdollTopple(m, dir, topple, spin, za::clamp(vr_foegrab_throw_feet_speed.value, 0.f, 1000.f));
    // Its fall (vr_ragdoll_active_stagger): slack where the hands held it (they let go now; the test's, none: its upper
    // arms, where two hands take an enemy), the rest curling, its arms bracing.
    glm::vec3 palms[2];
    int       held = 0;
    const int c    = NUM_FOR_EDICT(player) - 1;
    for (int h = 0; h < 2 && c >= 0 && c < static_cast<int>(MAX_SCOREBOARD); h++)
    {
        const Hold& g = holders[c].holds[h];
        if (g.active && g.ent == NUM_FOR_EDICT(m))
        {
            palms[held++] = g.palmAt;
        }
    }
    if (held == 0)
    {
        const glm::vec3 lo = vec(m->v.absmin), hi = vec(m->v.absmax);
        const glm::vec3 side = glm::cross(glm::vec3{0.f, 0.f, 1.f}, dir) * (0.3f * (hi.x - lo.x));
        const glm::vec3 chest{(lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f, lo.z + 0.7f * (hi.z - lo.z)};
        palms[held++] = chest + side;
        palms[held++] = chest - side;
    }
    (void)box3d::ragdollThrown(m, dir, palms, held);
    (void)box3d::ragdollMarkThrown(m); // (it strikes the living as it goes: the ragdoll triggers' Thrown Body)
    // The hands that held it are in it as it goes, still moving (the pull's follow-through), and he stands where a
    // throw towards him lands it: they knocked it back up and over the other way. It passes through them a moment.
    (void)box3d::ragdollGrace(m, NUM_FOR_EDICT(player), za::clamp(vr_foegrab_throw_grace.value, 0.f, 5.f));
    if (trace && startTrace(m, dir, "throw", player))
    {
        Con_Printf("throw trace: %s (%d) %s towards yaw %.0f, spin %.0f deg/s (hands' twist %.0f deg/s)\n",
                   PR_GetString(m->v.classname),
                   throwTrace.ent,
                   toppled ? "toppled over its feet" : "pushed whole (no topple)",
                   yaw,
                   toppled ? glm::degrees(spin) : 0.f,
                   glm::degrees(twist));
    }
    return result;
}

namespace
{
// The throw trace's step (after a throw it follows: ThrowTrace).
void throwTraceStep()
{
    ThrowTrace& t = throwTrace;
    if (t.ent <= 0)
    {
        return;
    }
    glm::vec3    pelvis, head, feet;
    const double age = qcvm->time - t.start;
    if (t.ent >= qcvm->num_edicts || EDICT_NUM(t.ent)->free || !box3d::ragdollStance(t.ent, pelvis, head, feet))
    {
        Con_Printf("throw trace: its ragdoll gone at %.2f s\n", age);
        t.ent = 0;
        return;
    }
    const glm::vec3 torso = head - pelvis;
    const float     tilt  = glm::degrees(za::acos(za::clamp(torso.z / za::max(glm::length(torso), 1e-3f), -1.f, 1.f)));
    const float     feetMoved = glm::length(glm::vec2{feet - t.feet0});
    t.maxTilt                 = za::max(t.maxTilt, tilt);
    t.maxFeet                 = za::max(t.maxFeet, feetMoved);
    t.headDown                = t.headDown < 0.f && head.z < t.pelvis0.z ? static_cast<float>(age) : t.headDown;
    t.feetGo = t.feetGo < 0.f && glm::dot(feet - t.feet0, t.dir) > 8.f ? static_cast<float>(age) : t.feetGo;
    if (t.tiltHalf < 0.f && age >= 0.5)
    {
        t.tiltHalf = tilt;
    }
    if (age < 0.1 * (t.printed + 1))
    {
        return;
    }
    t.printed++;
    // (Its turn summed a tenth of a second at a time: a frame's jitter isn't counted; 1800 deg/s is still caught.)
    if (glm::length(torso) > 1e-3f && glm::length(t.lastTorso) > 1e-3f)
    {
        t.turned += glm::degrees(
            za::acos(za::clamp(glm::dot(glm::normalize(t.lastTorso), glm::normalize(torso)), -1.f, 1.f)));
    }
    t.lastTorso          = torso;
    const glm::vec3 side = glm::cross(glm::vec3{0.f, 0.f, 1.f}, t.dir);
    Con_Printf(
        "%s trace: %.2f s tilt %.0f deg (turned %.0f), feet moved %.1f (%.1f along the %s, %.1f up), pelvis "
        "%.1f along, head %.1f along the %s from the feet (%.1f aside), %.1f up; pelvis %.1f up\n",
        t.kind,
        age,
        tilt,
        t.turned,
        feetMoved,
        glm::dot(feet - t.feet0, t.dir),
        t.kind,
        feet.z - t.feet0.z,
        glm::dot(pelvis - t.pelvis0, t.dir),
        glm::dot(head - feet, t.dir),
        t.kind,
        glm::dot(head - feet, side),
        head.z - feet.z,
        pelvis.z - feet.z);
    if (t.printed >= 15)
    {
        Con_Printf(
            "%s trace done: tilt at 0.5 s %.0f deg, most %.0f, turned %.0f in all; feet moved %.1f at most, %.1f at "
            "the end (%.1f along the %s), its pelvis %.1f along it; its head below its pelvis's start at %.2f s, "
            "its feet 8 units on at %.2f s; lies %s (head %.1f along the %s)\n",
            t.kind,
            t.tiltHalf,
            t.maxTilt,
            t.turned,
            t.maxFeet,
            feetMoved,
            glm::dot(feet - t.feet0, t.dir),
            t.kind,
            glm::dot(pelvis - t.pelvis0, t.dir),
            t.headDown,
            t.feetGo,
            glm::dot(head - feet, t.dir) > 0.f ? "towards it" : "against it",
            glm::dot(head - feet, t.dir),
            t.kind);
        // Where it lies from the holder's side (along the push for a shove): its head from its feet (the way it lies: a
        // throw goes over its head and its legs flop on over or back as they land, a low one's head 5 or 20 units on of
        // its feet), and its head from where its feet stood (where the throw took its top: steadier).
        glm::vec3 ahead      = t.feet0 - t.viewer;
        ahead.z              = 0.f;
        ahead                = glm::length(ahead) > 1e-3f ? glm::normalize(ahead) : glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 left = glm::cross(glm::vec3{0.f, 0.f, 1.f}, ahead);
        const glm::vec3 lies = head - feet;
        const glm::vec3 went = head - t.feet0;
        Con_Printf(
            "%s trace done: lies %.1f ahead, %.1f to your left (its head from its feet); its head %.1f ahead, "
            "%.1f to your left of where it stood\n",
            t.kind,
            glm::dot(lies, ahead),
            glm::dot(lies, left),
            glm::dot(went, ahead),
            glm::dot(went, left));
        // And by its own facing as it stood: which way it fell (forward: on its face).
        const glm::vec3 itsLeft = glm::cross(glm::vec3{0.f, 0.f, 1.f}, t.facing);
        const float     fwd = glm::dot(lies, t.facing), side = glm::dot(lies, itsLeft);
        Con_Printf("%s trace done: by its facing, its head %.1f ahead of its feet, %.1f to its left: fell %s\n",
                   t.kind,
                   fwd,
                   side,
                   za::fabs(fwd) >= za::fabs(side) ? (fwd > 0.f ? "forward" : "backward")
                                                   : (side > 0.f ? "to its left" : "to its right"));
        t.ent = 0;
    }
}

// The two-hand throw (vr_foegrab_throw; QC vr_foegrab_throw.qc): both hands of player `c` holding one enemy, turning it
// over. The turn's way: the level way it tips its top (turn x up; the hands' own velocities, not the player's; metres,
// m/s), two parts added:
// - the hands turning it between them as a wheel, by their vertical difference alone: -dv.z d' / |d|^2, d from the off
//   palm to the main one (at least throwMinArm), d' its level part, dv the main hand's velocity less the off hand's
//   (one shoulder pushed down, the other pulled up: it tips towards the lower). (Their level difference with the
//   hands at different heights, a twist's or a pull's unevenness, is no wheel: it picked the side by which hand was
//   higher.)
// - both together toppling it over its feet (a standing body's pivot; about its box's middle, hands held below the
//   middle flipped the side): (r.z v' - v.z r') / (|r| |m|), r from under its middle at its feet to the palms' middle,
//   v their mean velocity, ' the level parts (its top pulled where they pull it; pulled down at its front, towards
//   you), m from its box's middle to the palms' (at least throwMinArm: the lever the turn was measured with before).
// In degrees per second, at vr_foegrab_throw_twist or more with the hands' mean speed at vr_foegrab_throw_speed or more,
// it goes down that way, smoothed over throwWayTime (a reversal: the new way at once): to a side, towards you; straight
// away from you (within 45 degrees) is a shove's, unless vr_foegrab_throw_away. A twist about the vertical is no throw
// (its spin: the old turn's vertical part). The QC decides by its kind and health; thrown, both hands let go.
// `m`, thrown (or lifted: `lift`), its ragdoll just made: each hand of `player` holding it holds on to its ragdoll's limb
// nearest the hand, softly (box3d::ragdollHoldSoft: at most `strength` times its weight per hand at `hertz`, not glued:
// it falls, and the hands steer and drag it; a grunt's ragdoll weighs about 2100 N), as the QC's ragdoll holds are
// (VR_FoeGrab_HandOver: the hand's held field; the QC's VR_Ragdoll_HandFrame lets go of it as any, with the hand's throw),
// the grip passed on to the QC; the holds let go (`why`: Why::Thrown, Why::Lifted, Why::Snapped: its neck snapped, a body
// held by its head: each hand holds its head's part).
// `pack` (lifted by its worn backpack: packLift): the hands holding its pack hold its ragdoll by the pack (the chest
// part carrying it), within packLiftReach.
// How many hands hold on (0: none could, the holds kept).
[[nodiscard]] float liftTime()
{
    return za::clamp(vr_foegrab_lift_time.value, 0.1f, 60.f);
}

// The carry's entry and exit work: player `c`'s hold on `m` as a ragdoll becomes `to` for `why`. Ended (None) or its
// neck snapped, its flail is over (box3d::ragdollFlail: nothing when it doesn't flail). A new hold (any `why` but Lost:
// the lifted one killed in the hands, still held, as a body) holds `m` from now; lifted, it flails and breaks free
// after vr_foegrab_lift_time (carryStep); a leg drag's hold firms up from now (legDragStep).
void transition(int c, Carry to, Why why, edict_t* m)
{
    Holder&     hd   = holders[c];
    const Carry from = hd.carry;
    if (to == Carry::None || to == Carry::Snapped)
    {
        if (m && !m->free && (to == Carry::Snapped || from == Carry::Lifted || hd.flailing))
        {
            (void)box3d::ragdollFlail(m, false);
        }
        hd.flailing = false;
    }
    hd.carry = to;
    if (to == Carry::None)
    {
        hd.carried = 0;
        return;
    }
    if (why == Why::Lost)
    {
        return;
    }
    const double time = qcvm->time;
    hd.carried        = NUM_FOR_EDICT(m);
    hd.carriedSince   = time;
    hd.breakAt        = -1.0;
    if (to == Carry::Lifted)
    {
        hd.breakAt  = time + liftTime();
        hd.flailing = box3d::ragdollFlail(m, true);
    }
    else if (to == Carry::LegDrag)
    {
        hd.legDragFrom = time;
        hd.legDragFull = false;
    }
}

// The standing hold's entry and exit work: player `c`'s hands on a standing enemy become `to`. Both hands' hold begun:
// its measures from zero; ended: its hardest turn printed. Neither on its legs (Free, OneHand): the leg grip's stroke,
// its log and its held yaw over.
void transition(int c, Phase to)
{
    Holder&     hd   = holders[c];
    const Phase from = hd.phase;
    if (from == to)
    {
        return;
    }
    const bool both = to >= Phase::TwoHands;
    if (hd.twoHands() && !both)
    {
        if (debug())
        {
            Con_Printf(
                "foegrab: both hands' hold ended: its hardest turn %.0f deg/s, the hands at %.2f m/s (throws at %.0f "
                "deg/s, %.2f m/s)\n",
                hd.peakTwist,
                hd.peakSpeed,
                vr_foegrab_throw_twist.value,
                vr_foegrab_throw_speed.value);
        }
        hd.neckWhere = 0;
    }
    else if (!hd.twoHands() && both)
    {
        hd.peakTwist = hd.peakSpeed = 0.f;
        hd.way                      = glm::vec3{0.f};
    }
    if (to == Phase::Free || to == Phase::OneHand)
    {
        hd.legStroke = false;
        hd.legLogged = false;
        hd.legYawEnt = 0;
        hd.legMask   = 0;
    }
    hd.phase = to;
}

int handOver(edict_t* player, edict_t* m, Holder& hd, float strength, float hertz, Why why, bool pack = false)
{
    const bool  lift  = why == Why::Lifted;
    const float force = za::clamp(strength, 0.f, 10.f) * box3d::ragdollWeight(m);
    int         bits  = 0;
    for (int h = 0; h < 2; h++)
    {
        const Hold& g = hd.holds[h];
        if (!g.active || g.ent != NUM_FOR_EDICT(m) || (pack && !g.pack) ||
            !box3d::ragdollHoldSoft(m,
                                    player,
                                    h,
                                    pack ? packLiftReach : softReach,
                                    force,
                                    za::clamp(hertz, 0.5f, 30.f),
                                    softStuck,
                                    why == Why::Snapped,
                                    lift,
                                    pack))
        {
            continue;
        }
        if (foegrabCallQc(bindings().foegrab.HandOver, player, m, static_cast<float>(h), 0.f, 0.f) >= 1.f)
        {
            bits |= 1 << h;
        }
        else
        {
            box3d::ragdollRelease(player, h, glm::vec3{0.f});
        }
    }
    if (bits == 0)
    {
        return 0;
    }
    for (int h = 0; h < 2; h++)
    {
        release(player,
                h,
                why,
                (bits & (1 << h))     ? "held on as a ragdoll"
                : why == Why::Snapped ? "its neck snapped"
                : why == Why::Limb    ? "taken by a limb by the other hand"
                                      : "thrown");
        if (bits & (1 << h))
        {
            hd.owned[h] = hd.ownedLast[h] = false; // (the grip is the QC's ragdoll hold's now)
        }
    }
    transition(NUM_FOR_EDICT(player) - 1,
               lift                  ? Carry::Lifted
               : why == Why::Snapped ? Carry::Snapped
               : why == Why::Limb    ? Carry::Limb
                                     : Carry::Thrown,
               why,
               m);
    const int hands = (bits & 1) + ((bits >> 1) & 1);
    if (debug())
    {
        Con_Printf("foegrab: %s (%d) %s, held on as a ragdoll by %d hand%s (%.0f N each, %.1f Hz; it weighs %.0f N)\n",
                   PR_GetString(m->v.classname),
                   hd.carried,
                   carryName(hd.carry),
                   hands,
                   hands == 1 ? "" : "s",
                   force,
                   hertz,
                   box3d::ragdollWeight(m));
    }
    return hands;
}

// Manhandling (vr_foegrab_manhandle_stagger, _health; QC VR_FoeGrab_Manhandle): hand `h` of `player` just took hold of
// `m`, a humanoid (its monster group's Manhandle) staggered a moment ago or weak: knocked down where it stands, its
// ragdoll held on by that hand as a lifted one's (handOver at vr_foegrab_lift_strength, flailing; it breaks free after
// vr_foegrab_lift_time, carryStep). Not while the hands carry one already.
void manhandle(edict_t* player, Holder& hd, int h, edict_t* m)
{
    if ((vr_foegrab_manhandle_stagger.value <= 0.f && vr_foegrab_manhandle_health.value <= 0.f) ||
        hd.carry != Carry::None || isTrainingDummy(m) || !groupTakes(m, mgroups::Param::Manhandle))
    {
        return;
    }
    const float hold   = liftTime();
    const float result = foegrabCallQc(bindings().foegrab.Manhandle, player, m, static_cast<float>(h), hold + 1.f, 0.f);
    if (result < 1.f)
    {
        return;
    }
    const char* why = result >= 2.f ? "weak" : "staggered";
    if (handOver(player, m, hd, vr_foegrab_lift_strength.value, liftHertz, Why::Lifted) == 0)
    {
        release(player, h, Why::Lifted, "manhandled, nothing to hold on to");
        return;
    }
    if (debug() || vr_knockdown_debug.value != 0.f)
    {
        Con_Printf("manhandle: %s (%d) taken by the %s hand %s: knocked down, held on as a ragdoll, breaks free in %.1f s\n",
                   PR_GetString(m->v.classname),
                   NUM_FOR_EDICT(m),
                   handName(h),
                   why,
                   hold);
    }
}

// A limb grab's group values (raggrab; its monster group's Limb Grab rows): how heavy it feels (the hands' hold divided
// by it, its stance's give too), its balance, how much harder a let-go must push it, its break-free time's factor.
struct LimbGroup
{
    float weight{1.f}, balance{0.5f}, recover{1.f}, free{1.f};
};
// How much of its group's resistance `m` has now, 0.05..1 (foelimbs s3; his wish 2026-12-12: "a fully healthy ogre will
// be very hard to take control of, a low-health ogre grabbed during its pain animation should be much easier"): 1 less
// vr_foegrab_control_hurt times the health it has lost, times 1 less vr_foegrab_control_pain times its pain: all of it
// while its pain animation runs (the QC's .pain_finished) or within the stagger window's start (.vr_kd_shaken), fading
// over vr_foegrab_control_pain_time after. `hurt` and `pain` out: the two shares (0..1).
[[nodiscard]] float limbResist(edict_t* m, float* hurt = nullptr, float* pain = nullptr)
{
    const float full  = m->v.max_health > 0.f ? m->v.max_health : m->v.health;
    const float lost  = full > 0.f ? 1.f - za::clamp(m->v.health / full, 0.f, 1.f) : 0.f;
    const float fade  = za::max(vr_foegrab_control_pain_time.value, 0.f);
    const float now   = static_cast<float>(qcvm->time);
    const float until = za::max(fieldFloatOr(m, fields().pain_finished, -1e9f),
                                fieldFloatOr(m, fields().vr_kd_shaken, -1e9f));
    const float since = now - until; // (< 0: in its pain animation still)
    const float aches = until <= 0.f   ? 0.f
                        : since <= 0.f ? 1.f
                        : fade > 0.f   ? za::clamp(1.f - since / fade, 0.f, 1.f)
                                       : 0.f;
    if (hurt)
    {
        *hurt = lost;
    }
    if (pain)
    {
        *pain = aches;
    }
    return za::max((1.f - za::clamp(vr_foegrab_control_hurt.value, 0.f, 0.95f) * lost) *
                       (1.f - za::clamp(vr_foegrab_control_pain.value, 0.f, 0.95f) * aches),
                   0.05f);
}

// (Its group's values as it is now: its Weight, Balance and Recover times its resistance (limbResist), its Break Free
// time divided by it: the hold's strength, its stance's give, its footing, the lean it goes over at, the let-go's
// speeds and its break-free time all follow.)
[[nodiscard]] LimbGroup limbGroupOf(edict_t* m)
{
    const int   g = mgroups::groupOf(m);
    const float r = limbResist(m);
    LimbGroup   l;
    l.weight  = za::clamp(mgroups::setting(g, mgroups::Param::RagGrabWeight).value, 0.1f, 10.f) * r;
    l.balance = za::clamp(mgroups::setting(g, mgroups::Param::RagGrabBalance).value, 0.f, 1.f) * r;
    l.recover = za::clamp(mgroups::setting(g, mgroups::Param::RagGrabRecover).value, 0.1f, 10.f) * r;
    l.free    = za::clamp(mgroups::setting(g, mgroups::Param::RagGrabFree).value, 0.f, 10.f) / r;
    return l;
}

// Limb grabs (vr_foegrab_ragdoll; archive/ROUND28.md "grabragdoll"): hand `h` of `player` just took hold of `m`, a
// living humanoid of a group whose Limb Grab is on, standing: it becomes an active ragdoll at once (QC
// VR_FoeGrab_RagGrab: its knockdown's ragdoll made from the pose it is drawn in, a stagger begun where it stands, no
// carry), held by that hand at the limb under it (handOver, a soft hold of vr_foegrab_raggrab_hold of its weight over
// its group's Weight). Held, it keeps trying to stand (its stagger's balance: stepping after the hands,
// ragdollLimbHeld), going over when pulled past it; let go of, its motion decides (limbRelease). It breaks free after
// vr_foegrab_raggrab_free s times its group's (carryStep). True: taken so.
bool limbGrab(edict_t* player, Holder& hd, int h, edict_t* m)
{
    const Hold& g = hd.holds[h];
    if (vr_foegrab_ragdoll.value == 0.f || hd.carry != Carry::None || !g.active || g.pack || isTrainingDummy(m) ||
        !mgroups::on(m, mgroups::Param::RagGrab) || !bindings().foegrab.RagGrab || !box3d::ragdollCanLimbGrab(m))
    {
        return false;
    }
    const LimbGroup lg = limbGroupOf(m);
    box3d::ragdollLimbTaking(m);
    const float began = foegrabCallQc(bindings().foegrab.RagGrab, player, m, static_cast<float>(h), lg.balance, 0.f);
    box3d::ragdollLimbTaking(nullptr);
    if (began < 1.f)
    {
        if (debug())
        {
            Con_Printf("foegrab: limb grab: %s (%d) can't be a ragdoll now: held standing\n",
                       PR_GetString(m->v.classname),
                       g.ent);
        }
        return false;
    }
    const float share = za::clamp(vr_foegrab_raggrab_hold.value, 0.f, 10.f) / lg.weight;
    const float hertz = za::clamp(vr_foegrab_raggrab_hertz.value, 0.5f, 30.f);
    const float lean  = za::clamp(vr_foegrab_raggrab_lean.value * (0.4f + lg.balance), 0.2f, 1.f);
    (void)box3d::ragdollLimbGrab(m, share * box3d::ragdollWeight(m), hertz, lean);
    const int num = NUM_FOR_EDICT(m);
    if (handOver(player, m, hd, share, hertz, Why::Limb) == 0)
    {
        release(player, h, Why::Limb, "limb grab: no limb under the hand");
        return true; // (its stagger goes on unheld: it recovers)
    }
    hd.breakAt = qcvm->time + za::max(vr_foegrab_raggrab_free.value, 0.f) * lg.free;
    if (debug() || vr_knockdown_debug.value != 0.f)
    {
        Con_Printf(
            "foegrab: limb grab: %s (%d) taken by the %s hand: an active ragdoll held there (%.0f N a hand, "
            "balance %.2f, weight %.2fx), breaks free in %.1f s\n",
            PR_GetString(m->v.classname),
            num,
            handName(h),
            share * box3d::ragdollWeight(m),
            lg.balance,
            lg.weight,
            hd.breakAt - qcvm->time);
        float       hurt = 0.f, pain = 0.f;
        const float resist = limbResist(m, &hurt, &pain);
        Con_Printf("foegrab: limb grab: its resistance %.2f of its group's (health lost %.2f, pain %.2f)\n", resist, hurt, pain);
    }
    return true;
}

// The other hand of a limb grab (hand `h` of `player`, its grip just closed, nothing living under it: the one it held
// is its ragdoll now) joins the hold on the limb nearest it, as limbGrab's (a two-hand grab whose grips close in one
// frame or a moment apart). True: it holds.
bool limbJoin(edict_t* player, Holder& hd, int h)
{
    if (hd.carry != Carry::Limb || hd.carried <= 0 || hd.carried >= qcvm->num_edicts)
    {
        return false;
    }
    edict_t* m = EDICT_NUM(hd.carried);
    if (m->free || m->v.health <= 0.f || box3d::ragdollHeld(player, h) == 1)
    {
        return false;
    }
    // A second grip normally joins the body immediately, before the game's hand touch.
    // Leave the weapon and its holding arm to the same tug as on a downed enemy.
    if (fields().vr_ag_prop >= 0 && fieldInt(m, fields().vr_ag_prop))
    {
        const glm::vec3 at   = fieldVec(player, h == 0 ? fields().offhandpos : fields().handpos);
        const int       part = box3d::ragdollBone(hd.carried, at, za::max(vr_ragdoll_grab_reach.value, 0.f));
        if (physics::armedWeaponOver(m, player, h, part))
        {
            return false;
        }
    }
    const float share = za::clamp(vr_foegrab_raggrab_hold.value, 0.f, 10.f) / limbGroupOf(m).weight;
    const float hertz = za::clamp(vr_foegrab_raggrab_hertz.value, 0.5f, 30.f);
    if (!box3d::ragdollHoldSoft(m, player, h, softReach, share * box3d::ragdollWeight(m), hertz, softStuck))
    {
        return false;
    }
    if (foegrabCallQc(bindings().foegrab.HandOver, player, m, static_cast<float>(h), 0.f, 0.f) < 1.f)
    {
        box3d::ragdollRelease(player, h, glm::vec3{0.f});
        return false;
    }
    if (debug() || vr_knockdown_debug.value != 0.f)
    {
        Con_Printf("foegrab: limb grab: the %s hand joins the hold on %s (%d): held on as a ragdoll by 2 hands\n",
                   handName(h),
                   PR_GetString(m->v.classname),
                   hd.carried);
    }
    return true;
}

// A limb grab let go of by every hand (carryStep): its body's motion decides (box3d ragdollLimbRelease): under
// vr_foegrab_raggrab_weak m/s it recovers in vr_foegrab_raggrab_quick s; over vr_foegrab_raggrab_topple it goes over;
// between, a shove's stagger along it. Both speeds times its group's Recover.
// (`shoved`, foeshove2 and 3: it shoved its holder off: it recovers, its lean then being its push's own.)
void limbRelease(edict_t* m, const char* why, bool shoved = false)
{
    const LimbGroup    lg = limbGroupOf(m);
    box3d::LimbRelease p;
    p.shoved          = shoved;
    p.weak            = za::max(vr_foegrab_raggrab_weak.value, 0.f) * lg.recover;
    p.topple          = za::max(vr_foegrab_raggrab_topple.value, 0.f) * lg.recover;
    p.quick           = za::max(vr_foegrab_raggrab_quick.value, 0.f);
    p.push            = za::max(vr_foegrab_raggrab_push.value, 0.f) / lg.weight;
    p.balance         = lg.balance;
    p.slipLean        = za::clamp(vr_foegrab_slip_lean.value * (0.4f + lg.balance), 0.1f, 1.f);
    float     speed   = 0.f;
    const int outcome = box3d::ragdollLimbRelease(m, p, speed);
    if (debug() || vr_knockdown_debug.value != 0.f)
    {
        const ragactive::State* a = box3d::activeState(NUM_FOR_EDICT(m));
        if (p.slipped || shoved)
        {
            // (two decimals: the tests judge the outcome by these two, and "leaning 14 (under 14): it goes over" read wrong)
            Con_Printf("foegrab: limb grab %s: %s (%d) leaning %.2f degrees (%s %.2f)\n",
                       shoved ? "shoved off" : "slipped",
                       PR_GetString(m->v.classname),
                       NUM_FOR_EDICT(m),
                       p.lean,
                       shoved ? "its push's own lean: it catches itself; a slip's limit" : "it catches itself under",
                       p.leanMost);
        }
        Con_Printf("foegrab: limb grab over (%s): %s (%d) moving %.2f m/s at %.2f s into its stagger: %s\n",
                   p.slipped ? "slipped" : why,
                   PR_GetString(m->v.classname),
                   NUM_FOR_EDICT(m),
                   speed,
                   a ? qcvm->time - a->begun : 0.0,
                   outcome == 1   ? "it recovers"
                   : outcome == 2 ? "it staggers on"
                   : outcome == 3 ? "it goes over"
                                  : "down already");
    }
}
} // namespace

// The hands of player `c` holding the ragdoll handOver gave them (the QC's held field and the engine's hold), 0: none.
[[nodiscard]] int carryingHands(int c, edict_t* m)
{
    if (!m || m->free || !svs.clients[c].active)
    {
        return 0;
    }
    edict_t* player = EDICT_NUM(c + 1);
    int      hands  = 0;
    for (int h = 0; h < 2; h++)
    {
        const int          heldOfs = progs::handFields(h).held;
        box3d::RagdollHold grip;
        hands += heldOfs >= 0 && fieldInt(player, heldOfs) == EDICT_TO_PROG(m) && box3d::ragdollHold(c + 1, h, grip) &&
                 grip.num == NUM_FOR_EDICT(m) && !grip.tug;
    }
    return hands;
}

namespace
{
// A lifted enemy of player `c` breaking free (vr_foegrab_lift_time): the hands holding it lose it (the engine's holds;
// the QC's held fields), its flail ends, it pushes him back vr_foegrab_free_push metres and gets up as soon as it lies
// (QC VR_FoeGrab_BreakFree).
// (`shoved`, foeshove2: its shove-off landed, shoveOffFrame: it recovers unless it leans too far, and its push is
// vr_foegrab_shove_push metres.)
void breakFree(int c, edict_t* m, bool shoved = false)
{
    Holder&  hd     = holders[c];
    edict_t* player = EDICT_NUM(c + 1);
    for (int h = 0; h < 2; h++)
    {
        const int heldOfs = progs::handFields(h).held;
        if (heldOfs >= 0 && fieldInt(player, heldOfs) == EDICT_TO_PROG(m))
        {
            box3d::ragdollRelease(player, h, glm::vec3{0.f});
        }
    }
    const int   num  = NUM_FOR_EDICT(m);
    const float push = shoved ? za::clamp(vr_foegrab_shove_push.value, 0.f, 3.f) : -1.f;
    // A joining hand can belong to a player whose carry state refers to a different body.
    if (hd.carried != num)
    {
        breakFreeEffects(player, m, push);
        return;
    }
    const bool limb = hd.carry == Carry::Limb;
    if (debug())
    {
        Con_Printf("foegrab: %s (%d) breaks free after %.2f s %s\n",
                   PR_GetString(m->v.classname),
                   num,
                   qcvm->time - hd.carriedSince,
                   shoved ? "held by a limb: it shoved you off"
                   : limb ? "held by a limb"
                          : "lifted");
    }
    if (limb)
    {
        limbRelease(m, shoved ? "it shoved you off" : "it broke free", shoved);
    }
    transition(c, Carry::None, Why::BrokeFree, m);
    breakFreeEffects(player, m, push);
}

// Release ordinary grips before the controlling carry decides how the body recovers.
int breakLimbGrips(int players, edict_t* m, bool shoved)
{
    const int num    = NUM_FOR_EDICT(m);
    int       pushed = 0;
    for (int pass = 0; pass < 2; pass++)
    {
        for (int c = 0; c < players; c++)
        {
            const bool limb = holders[c].carry == Carry::Limb && holders[c].carried == num;
            if (limb == (pass == 1) && (limb || carryingHands(c, m) > 0))
            {
                breakFree(c, m, shoved);
                pushed++;
            }
        }
    }
    return pushed;
}

// It shoves you off (foeshove2; his words 2026-12-13: "enemies who the player is trying to control but hasn't managed
// to after some time should shove away the player and break the connection if they haven't toppled onto the ground.
// If we could procedurally reuse the shove animation keyframes also while they're in the active ragdoll form that'd be
// great"; vr_foegrab_shoveoff). An enemy held by a limb, standing (its limb grab's stagger going), shoves its holder
// off once the hold's time is up (carryStep: vr_foegrab_raggrab_free s times its group's Break Free over its
// resistance: sooner for heavy kinds, later for hurt ones): a wind-up to read (the Shove pose's, times
// vr_foegrab_shove_tell), then the push, which takes it out of every hand of every player holding it, slides each
// back vr_foegrab_shove_push m (QC VR_FoeGrab_BreakFree: the body's slide, the shove's sound and haptics; no damage)
// and lets it catch itself (limbRelease's slip rule: it recovers unless it leans too far). Its arms and torso are the
// Shove pose keys of its kind and weapon (QC VR_FoeGrab_ShoveKeys; agpose::keyAt: each hand's change and the torso's
// turn) played on the ragdoll's muscles from a guard before its chest, towards the holder (box3d ragdollLimbShove,
// ragactive staggerArms); a kind with no keys (a zombie, a mummy, an ogre, a mini boss), or keys that move no hand,
// gets a two-hand push made from its own arms (shares of their length). Never while it is down, or leaning past
// vr_foegrab_shove_lean of the lean it goes over at (yanked hard, too steep): then, and when that happens during the
// wind-up, its time starts again; let go of during the wind-up, nothing lands.
struct ShoveOff
{
    EntRef    foe;                // the enemy
    int       target{0};          // the holder it pushes at (an edict)
    double    from{0.0};          // its wind-up's start
    float     t[4]{};             // s: the wind-up (the tell), the push, the hold, the way back
    int       kind{-1}, klass{0}; // its Shove keys' (kind -1: none, the push made from its own arms)
    bool      mirror{false};      // the keys move its right hand only (its off hand on its gun): its left as its right
    bool      landed{false};
    glm::vec3 at{0.f}; // where the holder was last (units)
    float body{1.f};   // its share of the tell's body motion (shoveBodyKeyed: less the further its keys turn its torso)
    bool  thrash{false}; // a beast's (box3d::ragdollLimbThrashes): its body shaken through the wind-up (shoveOffPose)
};
constexpr int maxShoveOffs = MAX_SCOREBOARD;
ShoveOff      shoveOffs[maxShoveOffs]; // seat-shared: the server's (the enemies shoving their holders off)
int           numShoveOffs = 0;        // seat-shared: the server's (shoveOffs)

[[nodiscard]] ShoveOff* shoveOffOf(int num)
{
    for (int i = 0; i < numShoveOffs; i++)
    {
        if (shoveOffs[i].foe.number() == num)
        {
            return &shoveOffs[i];
        }
    }
    return nullptr;
}

// The hold's time before `m` shoves its holder off (or, with the shove off, breaks free), from now.
[[nodiscard]] double shoveOffTime(edict_t* m)
{
    return static_cast<double>(za::max(vr_foegrab_raggrab_free.value, 0.f) * limbGroupOf(m).free);
}

[[nodiscard]] agpose::ActTimes shoveOffTimes(const ShoveOff& o)
{
    agpose::ActTimes a;
    for (int i = 0; i < 4; i++)
    {
        a.t[i] = o.t[i];
    }
    return a;
}

// The push made from its own arms (no keys): each hand's change from its guard in shares of its arm's length (x
// towards the holder, z up) and its torso's pitch (degrees) at the wind-up's end, the push's and the hold's.
constexpr glm::vec3 ownArmsWind{-0.3f, 0.f, -0.08f}, ownArmsPush{0.62f, 0.f, 0.12f}, ownArmsHold{0.2f, 0.f, 0.05f};
constexpr float     ownArmsPitch[3]{-5.f, 12.f, 4.f};
// (foeshove5) The tell's body, for every kind, keys or not, times vr_foegrab_shove_body: at the wind-up's end, the
// push's and the hold's: its torso's pitch added (degrees: it leans away, then in), its whole body along the push and
// down (shares of its pelvis's height: drawn back and coiled, then thrown in; box3d LimbShove::lunge, sink). Drawn
// back over the first shoveBodySet of the wind-up, set there (planted) until shoveBodyIn of it, then thrown in through
// the push. An armed grunt's keys, its hands about its gun, hardly moved its body, and its pushing arm is behind it
// from the side: held by its gun its wind-up and thrust did not show (qvr-kit/review/repo_review/foeshove/grunt_tell.jpg: before, now).
// clang-format off
constexpr float shoveBodyPitch[3]{-18.f, 20.f, 6.f};
constexpr float shoveBodyLunge[3]{-0.32f, 0.42f, 0.15f};
constexpr float shoveBodySink[3] {0.15f, 0.f, 0.f};
// clang-format on
constexpr float shoveBodyPitchMost = 32.f;
constexpr float shoveBodySet       = 0.45f;
constexpr float shoveBodyIn        = 0.7f;
// (A kind whose keys turn its torso shoveBodyKeyedYaw degrees or more at the push gets shoveBodyKeyed less of it: an
// armed knight's keys sweep its torso 29 degrees and read by themselves; with all of the body's motion on top it
// went down on its heels in the wind-up, leaning 42 of its 25 degrees as the push landed.)
constexpr float shoveBodyKeyed    = 0.6f;
constexpr float shoveBodyKeyedYaw = 30.f;
// (foerigs) A beast's thrash (the fiend: no shove keys, and held it neither leaps nor claws: this is what it does, and
// its sign): through the wind-up its body is shaken from side to side, thrashTurns half-turns of thrashYaw degrees
// each way (eased in over the first of them, still at the push), on top of the tell's body (drawn back, then thrown
// in); then both claws thrown at its holder (the own arms' push).
constexpr float thrashYaw   = 34.f;
constexpr float thrashTurns = 3.f;

// Its hands and torso `s` seconds into its shove (box3d's LimbShove but for `at`).
[[nodiscard]] box3d::LimbShove shoveOffPose(const ShoveOff& o, float s)
{
    box3d::LimbShove out;
    const float      back = o.t[0] + o.t[1] + o.t[2];
    // (Eased in over the wind-up's start from its stagger's wheeling arms, out over the way back.)
    const float in  = o.t[0] > 1e-3f ? za::clamp(s / (0.4f * o.t[0]), 0.f, 1.f) : 1.f;
    const float end = o.t[3] > 1e-3f ? za::clamp((s - back) / o.t[3], 0.f, 1.f) : (s >= back ? 1.f : 0.f);
    out.weight      = in * in * (3.f - 2.f * in) * (1.f - end * end * (3.f - 2.f * end));
    out.strength    = s >= o.t[0] ? 2.f : 1.2f;
    const auto ease = [](float x)
    {
        const float u = za::clamp(x, 0.f, 1.f);
        return u * u * (3.f - 2.f * u);
    };
    const float u0 = o.t[0] > 1e-3f ? ease(s / o.t[0]) : 1.f;
    const float u1 = o.t[1] > 1e-3f ? ease((s - o.t[0]) / o.t[1]) : (s >= o.t[0] ? 1.f : 0.f);
    const float u2 = o.t[2] > 1e-3f ? ease((s - o.t[0] - o.t[1]) / o.t[2]) : (s >= o.t[0] + o.t[1] ? 1.f : 0.f);
    // (foeshove5: the tell's body. Drawn back quick at first, settling: what shows early leaves the time to answer
    // it. Thrown in from shoveBodyIn of the wind-up on, through the push: a body is some 0.15 s behind what it is
    // asked (measured), and begun with the arms' push it was still bent back as the push landed.)
    const float xb   = o.t[0] > 1e-3f ? za::clamp(s / (shoveBodySet * o.t[0]), 0.f, 1.f) : 1.f;
    const float ub   = xb * (2.f - xb);
    const float from = shoveBodyIn * o.t[0], len = o.t[0] - from + o.t[1];
    const float ui   = len > 1e-3f ? ease((s - from) / len) : (s >= o.t[0] ? 1.f : 0.f);
    const float body = za::clamp(vr_foegrab_shove_body.value, 0.f, 2.f) * o.body;
    const auto path = [&](const float (&k)[3]) { return body * (k[0] * ub + (k[1] - k[0]) * ui + (k[2] - k[1]) * u2); };
    out.lunge       = path(shoveBodyLunge);
    out.sink        = path(shoveBodySink);
    if (o.kind >= 0)
    {
        const agpose::Key k = agpose::keyAt(o.kind, o.klass, agpose::Shove, shoveOffTimes(o), s);
        out.hand[0]         = k.v[agpose::RPos];
        out.hand[1]         = o.mirror ? k.v[agpose::RPos] * glm::vec3{1.f, -1.f, 1.f} : k.v[agpose::LPos];
        out.yaw             = k.v[agpose::Torso].x;
        out.pitch = za::clamp(k.v[agpose::Torso].y + path(shoveBodyPitch), -shoveBodyPitchMost, shoveBodyPitchMost);
        return out;
    }
    const glm::vec3 d = ownArmsWind * u0 + (ownArmsPush - ownArmsWind) * u1 + (ownArmsHold - ownArmsPush) * u2;
    out.byArm         = true;
    out.hand[0]       = d;
    out.hand[1]       = d;
    if (o.thrash && o.t[0] > 1e-3f && s < o.t[0])
    {
        const float x = s / o.t[0];
        out.yaw       = thrashYaw * za::sin(3.14159265f * thrashTurns * x) * za::clamp(x * thrashTurns, 0.f, 1.f);
    }
    out.pitch = ownArmsPitch[0] * u0 + (ownArmsPitch[1] - ownArmsPitch[0]) * u1 + (ownArmsPitch[2] - ownArmsPitch[1]) * u2;
    out.pitch = za::clamp(out.pitch + path(shoveBodyPitch), -shoveBodyPitchMost, shoveBodyPitchMost);
    return out;
}

// A hard yank that staggers it: the HAND holding it moving vr_foegrab_shove_yank m/s (box3d LimbStance::hand: its
// speed evened over a tenth of a second) times its group's Recover. The hand's, not its body's: held still a grunt's
// body sways at 0.5 to 1.7 m/s by itself and a crossbow knight's at 2.6 (foeshove3, measured), which read as yanks.
[[nodiscard]] bool shoveOffYanked(edict_t* m, float hand)
{
    return hand >= za::max(vr_foegrab_shove_yank.value, 0.1f) * limbGroupOf(m).recover;
}

// Player `c`'s limb grab on `m`, standing, this frame (carryStep; vr_foegrab_shoveoff on): leaning past
// vr_foegrab_shove_lean of the lean it goes over at (too steep) or yanked hard (shoveOffYanked), its time starts
// again; its time up, its shove begins.
void shoveOffCheck(int c, edict_t* m)
{
    Holder& hd = holders[c];
    if (shoveOffOf(hd.carried))
    {
        return;
    }
    box3d::LimbStance st;
    if (!box3d::ragdollLimbStance(m, st))
    {
        return;
    }
    const float  lean = st.lean, limit = st.limit, speed = st.speed;
    const double time = qcvm->time;
    if (debug(2))
    {
        Con_Printf("shovetrace: %d %.3f held %.2f lean %.1f of %.1f body %.2f hand %.2f\n",
                   hd.carried,
                   time,
                   time - hd.carriedSince,
                   lean,
                   limit,
                   speed,
                   st.hand);
    }
    // (A yank starts its time again. Too steep, its time runs on and its wind-up waits until it stands straighter: a
    // lean that lasts takes it over by its stagger's own rule, and then there is no shove.)
    const bool yank  = shoveOffYanked(m, st.hand);
    const bool steep = lean > za::clamp(vr_foegrab_shove_lean.value, 0.1f, 5.f) * limit;
    const bool log   = debug() || vr_knockdown_debug.value != 0.f;
    if (yank)
    {
        hd.breakAt = time + shoveOffTime(m);
        if (log && !hd.shoveLeant)
        {
            Con_Printf(
                "foegrab: shove-off: %s (%d) yanked (the hand %.2f m/s, its body %.2f, leaning %.0f of %.0f degrees): "
                "its time starts again (%.1f s)\n",
                PR_GetString(m->v.classname),
                hd.carried,
                st.hand,
                speed,
                lean,
                limit,
                hd.breakAt - time);
        }
    }
    else if (steep && time >= hd.breakAt && log && !hd.shoveLeant)
    {
        Con_Printf(
            "foegrab: shove-off: %s (%d) too steep (leaning %.0f of %.0f degrees, the hand %.2f m/s): its wind-up "
            "waits\n",
            PR_GetString(m->v.classname),
            hd.carried,
            lean,
            limit,
            st.hand);
    }
    hd.shoveLeant = yank || (steep && time >= hd.breakAt);
    if (yank || steep || time < hd.breakAt || numShoveOffs >= maxShoveOffs)
    {
        return;
    }
    edict_t* player = EDICT_NUM(c + 1);
    ShoveOff o;
    o.foe    = EntRef{m};
    o.target = c + 1;
    o.from   = time;
    o.at     = vec(player->v.origin);
    float tw = 0.18f, ts = 0.12f, th = 0.1f, tr = 0.16f; // (QC VR_AGP_SHOVE_WIND, _PUSH, _RECOVER, _BACK)
    meleetell::shoveTimes(tw, ts, th, tr);
    o.t[0] = tw * za::clamp(vr_foegrab_shove_tell.value, 0.25f, 10.f);
    o.t[1] = ts;
    o.t[2] = th;
    o.t[3] = tr;
    // (Its Shove keys: its kind's and its weapon's; none that move a hand at the push: its own arms'.)
    const int keys = static_cast<int>(foegrabCallQc(bindings().foegrab.ShoveKeys, player, m, 0.f, 0.f, -1.f));
    if (keys >= 0 && keys / 100 < agpose::numKinds)
    {
        const agpose::Key k = agpose::keyAt(keys / 100, keys % 100, agpose::Shove, shoveOffTimes(o), o.t[0] + o.t[1]);
        const bool        r = glm::length(k.v[agpose::RPos]) > 1.f, l = glm::length(k.v[agpose::LPos]) > 1.f;
        if (r || l)
        {
            o.kind   = keys / 100;
            o.klass  = keys % 100;
            o.mirror = r && !l;
            o.body   = 1.f - shoveBodyKeyed * za::clamp(za::abs(k.v[agpose::Torso].x) / shoveBodyKeyedYaw, 0.f, 1.f);
        }
    }
    o.thrash                  = o.kind < 0 && box3d::ragdollLimbThrashes(m);
    shoveOffs[numShoveOffs++] = o;
    if (log)
    {
        const char* arms = o.thrash ? "its own arms: a thrash, its body shaken, then both claws"
                           : keys < 0
                               ? "its own arms: no armed kind"
                               : va("its own arms: the Shove keys of kind %d, class %d move no hand", keys / 100, keys % 100);
        Con_Printf(
            "foegrab: shove-off: %s (%d) winds up after %.2f s held, leaning %.0f of %.0f degrees: the push in "
            "%.2f s (%s)\n",
            PR_GetString(m->v.classname),
            o.foe.number(),
            time - hd.carriedSince,
            lean,
            limit,
            o.t[0] + o.t[1],
            o.kind < 0
                ? arms
                : va("the Shove keys of kind %d, class %d%s", o.kind, o.klass, o.mirror ? ", its left hand as its right" : ""));
    }
}

// One shove-off's frame (serverFrame, after the holders' carry steps). False: over.
[[nodiscard]] bool shoveOffFrame(ShoveOff& o, int players)
{
    edict_t* const m = o.foe.get();
    if (!m || m->v.health <= 0.f)
    {
        return false;
    }
    const double      time = qcvm->time;
    const float       s    = static_cast<float>(time - o.from);
    const bool        log  = debug() || vr_knockdown_debug.value != 0.f;
    box3d::LimbStance st;
    const bool        going = box3d::ragdollLimbStance(m, st);
    const float       lean = st.lean, limit = st.limit;
    if (s < -0.1f || s >= o.t[0] + o.t[1] + o.t[2] + o.t[3] || !going)
    {
        if (log && !o.landed)
        {
            Con_Printf("foegrab: shove-off: %s (%d) called off %.2f s in: it went over\n",
                       PR_GetString(m->v.classname),
                       o.foe.number(),
                       s);
        }
        return false;
    }
    if (!o.landed)
    {
        int  held   = 0;
        bool target = false;
        for (int c = 0; c < players; c++)
        {
            const bool holds = holders[c].carry == Carry::Limb && holders[c].carried == o.foe.number();
            held += holds;
            target = target || (holds && c + 1 == o.target);
        }
        // (Called off in its wind-up by a hard yank of a hand holding it.)
        const bool leant = s < o.t[0] && shoveOffYanked(m, st.hand);
        if (held == 0 || leant)
        {
            for (int c = 0; c < players; c++)
            {
                if (holders[c].carry == Carry::Limb && holders[c].carried == o.foe.number())
                {
                    holders[c].breakAt    = time + shoveOffTime(m);
                    holders[c].shoveLeant = true;
                }
            }
            if (log)
            {
                Con_Printf("foegrab: shove-off: %s (%d) called off %.2f s in: %s\n",
                           PR_GetString(m->v.classname),
                           o.foe.number(),
                           s,
                           held == 0 ? "let go of" : va("yanked (the hand %.2f m/s): its time starts again", st.hand));
            }
            return false;
        }
        for (int c = 0; c < players && !target; c++)
        {
            if (holders[c].carry == Carry::Limb && holders[c].carried == o.foe.number())
            {
                o.target = c + 1; // (the one it pushed at let go: the next holder)
                target   = true;
            }
        }
        o.at = vec(EDICT_NUM(o.target)->v.origin);
        if (s >= o.t[0] + o.t[1])
        {
            o.landed         = true;
            const int pushed = breakLimbGrips(players, m, true);
            if (log)
            {
                Con_Printf("foegrab: shove-off: %s (%d) lands %.2f s in on %d holder%s, leaning %.0f of %.0f degrees\n",
                           PR_GetString(m->v.classname),
                           o.foe.number(),
                           s,
                           pushed,
                           pushed == 1 ? "" : "s",
                           lean,
                           limit);
            }
        }
    }
    box3d::LimbShove pose = shoveOffPose(o, s);
    pose.at               = o.at;
    return box3d::ragdollLimbShove(m, pose);
}

void shoveOffStep(int players)
{
    for (int i = 0; i < numShoveOffs;)
    {
        if (shoveOffFrame(shoveOffs[i], players))
        {
            i++;
        }
        else
        {
            shoveOffs[i] = shoveOffs[--numShoveOffs];
        }
    }
}

// A leg pull's hold firming up (archive/ROUND22.md "Dragging by the legs"): pulled down, the hands still holding its
// legs hold them softly (Pull Hold Strength, 0.1 of its weight a hand: held harder, it pivoted on its pinned shins and
// fell the wrong way); lying, that soft a hold can't drag it (its weight on the floor holds it more than the hands'
// pull: it lay still, the hold stretching until it let go). From legDragDelay after the hand-over (its fall over: it
// topples in about half a second) the holds firm up over legDragRamp until the hands drag it with Pull Drag Strength of
// its weight (vr_foegrab_legpull_drag_strength) in all, shared by the hands still holding it (one hand alone drags it
// as two do; a grip taken again is the usual one's, left alone). Still let go of when stretched too far (softStuck: run
// from it, or it caught on a step). Its spring stiffens too (Held On Spring, 4 Hz, to legDragHertz): a spring's rate is
// the held part's own, and a death knight's foot of a few kilograms at 4 Hz pulled its 3300 N far under the most force
// before the hold let go (at 12 Hz two hands dragged it).
constexpr double legDragDelay = 0.5;  // s
constexpr double legDragRamp  = 0.5;  // s
constexpr float  legDragHertz = 20.f; // Hz
void             legDragStep(int c, edict_t* m)
{
    Holder&     hd = holders[c];
    const float k = za::clamp(static_cast<float>((qcvm->time - hd.legDragFrom - legDragDelay) / legDragRamp), 0.f, 1.f);
    if (k <= 0.f)
    {
        return;
    }
    edict_t* player = EDICT_NUM(c + 1);
    bool     soft[2]{false, false};
    int      hands = 0;
    for (int h = 0; h < 2; h++)
    {
        const int heldOfs = progs::handFields(h).held;
        soft[h] = heldOfs >= 0 && fieldInt(player, heldOfs) == EDICT_TO_PROG(m) && box3d::ragdollHoldForce(player, h) >= 0.f;
        hands += soft[h];
    }
    if (hands == 0)
    {
        return;
    }
    const float weight = box3d::ragdollWeight(m);
    const float hold   = za::clamp(vr_foegrab_legpull_hold_strength.value, 0.f, 10.f) * weight; // (a hand's, falling)
    const float drag = za::clamp(vr_foegrab_legpull_drag_strength.value, 0.f, 10.f) * weight / static_cast<float>(hands);
    const float force = hold + (drag - hold) * k;
    const float hz0   = za::clamp(vr_foegrab_throw_hold_hertz.value, 0.5f, 30.f);
    const float hertz = hz0 + (za::max(legDragHertz, hz0) - hz0) * k;
    for (int h = 0; h < 2; h++)
    {
        if (soft[h])
        {
            (void)box3d::ragdollHoldForce(player, h, force, hertz);
        }
    }
    if (k >= 1.f && !hd.legDragFull && debug())
    {
        Con_Printf(
            "foegrab: %s (%d) lies held by the legs: the hold firmed up to %.0f N a hand, %d hand%s (Pull Drag "
            "Strength %.2f of its %.0f N)\n",
            PR_GetString(m->v.classname),
            NUM_FOR_EDICT(m),
            force,
            hands,
            hands == 1 ? "" : "s",
            vr_foegrab_legpull_drag_strength.value,
            weight);
    }
    hd.legDragFull = k >= 1.f;
}

// The first player to grab a standing enemy leads its stagger. Other players hold the same
// body through ordinary ragdoll grips. Losing the leader (including a disconnect) must not
// let it stand up through those hands or start its escape timer over.
[[nodiscard]] int passLimbGrab(int c, int players, edict_t* m)
{
    const Holder& from = holders[c];
    for (int next = 0; next < players; next++)
    {
        Holder& to = holders[next];
        if (next == c || to.carry != Carry::None || !carryingHands(next, m))
        {
            continue;
        }
        transition(next, Carry::Limb, Why::Limb, m);
        to.carriedSince = from.carriedSince;
        to.breakAt      = from.breakAt;
        to.shoveLeant   = from.shoveLeant;
        return next + 1;
    }
    return 0;
}

// Each frame, the enemy player `c` holds on as a ragdoll (handOver), while a hand holds it: it passes through his hands
// (carryGrace: they hold it, they don't knock it); lifted, it breaks free at breakAt (breakFree), its flail over once
// let go of or dead. Let go of (the grips, its get-up, a hold left behind): over.
void carryStep(int c, int players)
{
    Holder& hd = holders[c];
    if (hd.carry == Carry::None)
    {
        return;
    }
    edict_t* m = hd.carried < qcvm->num_edicts ? EDICT_NUM(hd.carried) : nullptr;
    if (carryingHands(c, m) == 0)
    {
        const bool limb = hd.carry == Carry::Limb && m && !m->free && m->v.health > 0.f;
        const int  next = limb ? passLimbGrab(c, players, m) : 0;
        if (debug())
        {
            const double held = qcvm->time - hd.carriedSince;
            if (next)
                Con_Printf("foegrab: limb grab %d passed from client %d to %d (%.2f s held)\n", hd.carried, c + 1, next, held);
            else
                Con_Printf("foegrab: %s (%d) let go of after %.2f s held on\n",
                           m && !m->free ? PR_GetString(m->v.classname) : "?",
                           hd.carried,
                           held);
        }
        if (limb && !next)
        {
            limbRelease(m, "let go");
        }
        transition(c, Carry::None, Why::Released, m);
        return;
    }
    (void)box3d::ragdollGrace(m, c + 1, carryGrace);
    switch (hd.carry)
    {
        case Carry::LegDrag:
            legDragStep(c, m);
            break;
        case Carry::Limb:
            if (m->v.health <= 0.f)
            {
                transition(c, Carry::Thrown, Why::Lost, m); // (killed in the hands: a body held)
            }
            else if (vr_foegrab_shoveoff.value == 0.f && qcvm->time >= hd.breakAt)
            {
                (void)breakLimbGrips(players, m, false);
            }
            else
            {
                // (Standing: its stance follows the hands; fallen, a knockdown held as any, struggling. Its footing by its
                // Balance, not its Weight: its pin times its mass would cancel the give over it, a knight led as far as a grunt.)
                const LimbGroup lg   = limbGroupOf(m);
                const float     give = za::max(vr_foegrab_raggrab_give.value, 0.f) / lg.weight;
                const float     pin  = za::clamp(vr_foegrab_raggrab_pin.value * (0.5f + lg.balance), 0.05f, 1.f);
                // (A leg's yank by its weight as it is now (foelimbs s3): a grunt's leg goes with the hand's 25 cm, a
                // healthy ogre's needs 65, a mini boss's more than the hold stretches before it slips.)
                const float yank = za::max(vr_foegrab_raggrab_yank.value, 0.05f) * za::clamp(lg.weight, 0.6f, 6.f);
                // (foeshove s0: a heavy group stands firm against the hand: past vr_foegrab_raggrab_firm of Limb Grab
                // Weight as it is now (a death knight's: lighter ones as before) its pin stiffens by the gain times the
                // excess squared: a healthy mini boss's 11 times, led a hand's width where a grunt comes along; hurt
                // and in pain its weight is a grunt's, and so is its footing.)
                const float over = za::max(lg.weight - za::max(vr_foegrab_raggrab_firm.value, 0.f), 0.f);
                const float firm = 1.f + za::max(vr_foegrab_raggrab_firm_gain.value, 0.f) * over * over;
                // (foeshove2: standing still when its time is up, it shoves you off: shoveOffCheck; down, it stays
                // held as any knockdown.)
                const float reach  = za::clamp(vr_foegrab_raggrab_reach.value, 0.f, 1.f);
                const float pulled = za::max(vr_foegrab_raggrab_pulled.value, 0.05f);
                // (foeshove4: a firm pull takes it off its feet at once: the hand's way in one go and its speed, both
                // times its kind's footing as it is now: its Weight times 0.4 + its Balance, as its lean's rule (a
                // grunt's 1, an enforcer's 1.2, a mummy's 1.4, a knight's 1.9, a death knight's 2.9, an ogre's 3.5, a
                // mini boss's 4.8; hurt and in pain: less).)
                const float           footing = lg.weight * (0.4f + lg.balance);
                const box3d::LimbHold hold{.give      = give,
                                           .pin       = pin,
                                           .yank      = yank,
                                           .firm      = firm,
                                           .reach     = reach,
                                           .pulled    = pulled,
                                           .pull      = za::max(vr_foegrab_raggrab_pull.value, 0.f) * footing,
                                           .pullSpeed = za::max(vr_foegrab_raggrab_pull_speed.value, 0.f) * footing};
                if (box3d::ragdollLimbHeld(m, hold) && vr_foegrab_shoveoff.value != 0.f)
                {
                    shoveOffCheck(c, m);
                }
            }
            break;
        case Carry::Lifted:
            if (m->v.health <= 0.f)
            {
                transition(c, Carry::Thrown, Why::Lost, m); // (killed in the hands: a body held, no break free; its
                                                            // flail ended when let go of)
            }
            else if (qcvm->time >= hd.breakAt)
            {
                breakFree(c, m);
            }
            break;
        default:
            break;
    }
}
} // namespace

[[nodiscard]] const char* zoneName(Zone z)
{
    switch (z)
    {
        case Zone::Head:
            return "head";
        case Zone::Neck:
            return "neck";
        case Zone::Shoulder:
            return "shoulder";
        case Zone::Low:
            return "low";
        default:
            return "out";
    }
}
[[nodiscard]] bool atHead(Zone z)
{
    return z == Zone::Head || z == Zone::Neck;
}

namespace
{
// `m`'s head zone's size (QC VR_FoeGrab_HeadZone: its head sphere, '<forward> <up> <radius>' from its origin standing);
// false: none. `left`: its middle's offset to its left (QC VR_FoeGrab_HeadLeft: AD's zombie knight's; 0 for most).
bool headSphereOf(edict_t* m, glm::vec3& out, float* left = nullptr)
{
    const func_t fn = bindings().foegrab.HeadZone;
    if (!fn)
    {
        return false;
    }
    const func_t leftFn    = left ? bindings().foegrab.HeadLeft : 0;
    const int    oldSelf   = pr_global_struct->self;
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(m);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(m);
    PR_ExecuteProgram(fn);
    out = vec(G_VECTOR(OFS_RETURN));
    if (left)
    {
        *left = 0.f;
        if (leftFn)
        {
            G_INT(OFS_PARM0) = EDICT_TO_PROG(m);
            PR_ExecuteProgram(leftFn);
            *left = G_FLOAT(OFS_RETURN);
        }
    }
    pr_global_struct->self = oldSelf;
    return out.z > 0.f;
}
} // namespace

// A standing `m`'s head zone: on its model standing (hitmodel's rest pose), at its origin, turned with its yaw.
[[nodiscard]] HeadZone headZoneOf(edict_t* m)
{
    HeadZone  z;
    glm::vec3 s{0.f};
    float     left = 0.f;
    if (!headSphereOf(m, s, &left))
    {
        return z;
    }
    const float yaw = glm::radians(m->v.angles[1]);
    z.valid         = true;
    z.centre        = vec(m->v.origin) + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * s.x +
                      glm::vec3{-za::sin(yaw), za::cos(yaw), 0.f} * left + glm::vec3{0.f, 0.f, s.y};
    z.radius        = s.z;
    z.margin        = za::clamp(vr_foegrab_necksnap_margin.value, -8.f, 32.f);
    z.neck          = za::clamp(vr_foegrab_necksnap_neck.value, 0.f, 32.f);
    return z;
}

// A ragdoll's head zone (box3d::ragdollNeck): round its head's middle, along its neck as it lies; `joint` its neck's.
[[nodiscard]] HeadZone ragdollZoneOf(edict_t* m, glm::vec3& joint)
{
    HeadZone  z;
    glm::vec3 s{0.f}, head{0.f}, neck{0.f, 0.f, 1.f};
    if (!box3d::ragdollNeck(NUM_FOR_EDICT(m), joint, neck, head) || !headSphereOf(m, s))
    {
        return z;
    }
    z.valid  = true;
    z.centre = head;
    z.axis   = neck;
    z.radius = s.z;
    z.margin = za::clamp(vr_foegrab_necksnap_margin.value, 0.f, 32.f);
    z.neck   = za::clamp(vr_foegrab_necksnap_neck.value, 0.f, 32.f);
    return z;
}

// `p` on `m`'s model as on its model standing (the head zone's frame; p itself without precise hits).
[[nodiscard]] glm::vec3 restOf(edict_t* m, const glm::vec3& p)
{
    glm::vec3 out = p;
    if (hitmodel::target(m))
    {
        (void)hitmodel::restPoint(m, p, out);
    }
    return out;
}

// The spot hold `g` holds (world): on its model as its body carries it, moved by the animation's eased move of it.
[[nodiscard]] glm::vec3 spotOf(const Hold& g)
{
    glm::vec3 origin{0.f};
    glm::mat3 body{1.f};
    (void)bodyFrame(EDICT_NUM(g.ent), origin, body);
    return origin + body * g.local + g.anim;
}
[[nodiscard]] float neckWindow()
{
    return za::clamp(vr_foegrab_necksnap_window.value, 0.1f, 1.f);
}

namespace
{
// Each frame both hands of player `c` hold `m` by the head, `neck` its neck's line (unit, world: up standing; a
// ragdoll's from its neck's joint to its head, as it lies), `frame` its head's reference frame (world from its body: a
// standing one's yaw, its own turn not counted; a ragdoll's none: it turns whole with the hands): the hands' twist of
// it, the hand line (the author's idea). Each frame the line between the palms `d` (world, metres) is put in the head's
// frame and laid across its neck; the turn of that line about the neck since each sample of the last
// vr_foegrab_necksnap_window seconds (the old samples turned with the stick's turn since: the play space's yaw isn't
// the hands'), the largest, is the twist; so is the wrists' common roll about the neck (each hand's turn since the last
// frame about the neck, the lesser of the two when they turn the same way, else none) added up over the same window.
// Turned vr_foegrab_necksnap_angle either way within the window: a snap (neckSnapDue). Slow shuffles never add up; a
// tilt (one hand up, one down) is not a turn about the neck.
NeckTwist neckStep(int c, edict_t* m, const VrMove& move, const glm::vec3& neck, const glm::mat3& frame)
{
    Holder&      hd     = holders[c];
    edict_t*     player = EDICT_NUM(c + 1);
    const int    ent    = NUM_FOR_EDICT(m);
    const double time   = qcvm->time;
    // (On the player's clock: real seconds; gameSeconds.)
    const float dt       = realFrame(static_cast<float>(za::clamp(host_frametime, 0.0, 0.1)));
    const bool  fresh    = hd.neckEnt != ent || time - hd.neckLast > gameSeconds(0.1);
    const float toMetres = 1.f / units::metresToUnits();
    // (The controllers' own points: the drawn hands, held out of the level or a ragdoll's limbs, kept the line between
    // them short while the controllers moved on.)
    const glm::vec3 d = (trackedPalmOf(player, move, 1) - trackedPalmOf(player, move, 0)) * toMetres;
    const glm::vec3 n = glm::length(neck) > 1e-4f ? glm::normalize(neck) : glm::vec3{0.f, 0.f, 1.f};
    // (Each hand's turn relative to the player: its angles are the world's, the stick's turn (smooth or snap: the play
    // space's yaw, move.vrYaw) in them; taken out here, it would read as both wrists turning the same way about the
    // vertical. The turn since the last frame is measured in play space and put back in the world's axes.)
    const float     playYaw[3]{0.f, move.vrYaw, 0.f};
    const glm::mat3 playTurn = held::axesFromAngles(playYaw, true);
    float           turn[2]{0.f, 0.f}; // each wrist's turn about the neck, rad/s
    for (int h = 0; h < 2; h++)
    {
        const glm::mat3 rot = glm::transpose(playTurn) * held::axesFromAngles(&move.hands[h].rot[0], true);
        if (!fresh && dt > 0.f)
        {
            // (A small turn's axis times its angle: the skew part of the turn since the last frame.)
            const glm::mat3 dr = rot * glm::transpose(hd.neckRot[h]);
            const glm::vec3 w  = playTurn * glm::vec3{dr[1][2] - dr[2][1], dr[2][0] - dr[0][2], dr[0][1] - dr[1][0]} *
                                 (0.5f / dt);
            turn[h]            = glm::dot(w, n);
        }
        hd.neckRot[h] = rot;
    }
    const float  roll       = turn[0] * turn[1] > 0.f ? (za::abs(turn[0]) < za::abs(turn[1]) ? turn[0] : turn[1]) : 0.f;
    const float  window     = neckWindow();
    const double windowGame = gameSeconds(window); // (real seconds, the player's: in slow motion as long)
    if (fresh)
    {
        hd.neckCount   = 0;
        hd.neckRoll    = 0.f;
        hd.neckWinPeak = 0.f;
    }
    hd.neckRoll += roll * dt;
    const glm::mat3 toBody = glm::transpose(frame);
    const glm::vec3 nb     = toBody * n;
    const auto      across = [&](const glm::vec3& v) { return v - nb * glm::dot(nb, v); };
    const glm::vec3 now    = across(toBody * d);
    float           line = 0.f, wrist = 0.f;
    for (int i = 0; i < hd.neckCount; i++)
    {
        const NeckSample& s = hd.neckRing[(hd.neckHead - 1 - i + neckSamples) % neckSamples];
        if (time - s.t > windowGame)
        {
            break;
        }
        // (The old line as the play space is turned now, in the head's frame then.)
        const glm::vec3 then = across(glm::transpose(s.frame) * (playTurn * s.line));
        if (glm::length(then) > neckMinArm * 0.5f && glm::length(now) > neckMinArm * 0.5f)
        {
            const float a = za::atan2(glm::dot(nb, glm::cross(then, now)), glm::dot(then, now));
            line          = za::abs(a) > za::abs(line) ? a : line;
        }
        const float w = hd.neckRoll - s.roll;
        wrist         = za::abs(w) > za::abs(wrist) ? w : wrist;
    }
    if (hd.neckCount == 0 ||
        time - hd.neckRing[(hd.neckHead - 1 + neckSamples) % neckSamples].t >= gameSeconds(neckSampleStep))
    {
        NeckSample& s = hd.neckRing[hd.neckHead];
        s.t           = time;
        s.line        = glm::transpose(playTurn) * d;
        s.frame       = frame;
        s.roll        = hd.neckRoll;
        hd.neckHead   = (hd.neckHead + 1) % neckSamples;
        hd.neckCount  = za::min(hd.neckCount + 1, neckSamples);
    }
    hd.neckEnt  = ent;
    hd.neckLast = time;
    NeckTwist t;
    t.turned = glm::degrees(za::max(za::abs(line), za::abs(wrist)));
    t.line   = glm::degrees(line);
    t.wrist  = glm::degrees(wrist);
    // (A turn under way keeps a ragdoll's hold at its head: ragdollNeckCheck's stroke.)
    hd.neckTurned  = t.turned >= za::max(vr_foegrab_necksnap_angle.value, 1.f) / 3.f ? glm::radians(t.turned) : 0.f;
    hd.neckWinLast = glm::degrees(line);
    hd.neckWinPeak = za::max(hd.neckWinPeak, t.turned);
    if (debug(2))
    {
        Con_Printf(
            "foegrab: both hands on %s (%d)'s head (hand line): turned %.0f deg within %.2f s (the line %.0f, "
            "the wrists %.0f; the line %.2f m across the neck), largest %.0f\n",
            PR_GetString(m->v.classname),
            ent,
            t.turned,
            window,
            t.line,
            t.wrist,
            glm::length(now),
            hd.neckWinPeak);
    }
    return t;
}
} // namespace

// Both hands of player `c` twisted `m`'s head far enough (neckStep): a humanoid's (its monster group's Neck Snap: never
// an ogre, a fiend, a shambler, a vore) neck snaps (QC VR_FoeGrab_NeckSnap: it dies on the spot, killed by him, whole,
// the crack loud; standing, it is knocked down first, its ragdoll made). Its body stays in his hands, limp: standing
// (`ragdoll` false), both holds hand over to its ragdoll (handOver at vr_foegrab_necksnap_strength of its weight a
// hand, a lift's spring: carried until the grips let go); a ragdoll already, the hands' ragdoll holds go on.
void neckSnap(int c, edict_t* m, const NeckTwist& t, bool ragdoll)
{
    Holder&      hd     = holders[c];
    edict_t*     player = EDICT_NUM(c + 1);
    const double time   = qcvm->time;
    hd.neckAgain        = time + gameSeconds(throwRetry);
    hd.neckTurned       = 0.f;
    hd.neckCount        = 0;
    const bool  dummy   = isTrainingDummy(m);
    const char* name    = dummy ? "the training dummy" : PR_GetString(m->v.classname);
    const int   num     = NUM_FOR_EDICT(m);
    if (!groupTakes(m, mgroups::Param::NeckSnap))
    {
        if (debug())
        {
            Con_Printf(
                "foegrab: both hands twist %s (%d)'s head %.0f deg within %.2f s: no neck snap, its monster group "
                "(%s)'s Neck Snap is off\n",
                name,
                num,
                t.turned,
                neckWindow(),
                mgroups::label(mgroups::groupOf(m)));
        }
        return;
    }
    const float result = foegrabCallQc(bindings().foegrab.NeckSnap,
                                       player,
                                       m,
                                       za::clamp(vr_foegrab_necksnap_volume.value, 0.f, 2.f),
                                       ragdoll ? 1.f : 0.f,
                                       0.f);
    if (debug() || dummy)
    {
        Con_Printf("foegrab: both hands snap %s (%d)'s neck, twisted %.0f deg within %.2f s (%s): %s\n",
                   name,
                   num,
                   t.turned,
                   neckWindow(),
                   ragdoll ? "a ragdoll" : "standing",
                   result >= 3.f   ? "killed, no ragdoll to hold"
                   : result >= 2.f ? "it stands (the training dummy, or a tough neck)"
                   : result >= 1.f ? "killed"
                                   : "it can't die now");
    }
    if (c == 0 && result >= 1.f)
    {
        neckDiagEnd(true);
        // The motion recorder's "necksnap" event (a take being recorded or replayed; MOTIONS.md): the twist detector
        // that snapped it (the hand line; "velocity" in older takes), the turn.
        qvr::motion::qcEvent("necksnap",
                             "handline",
                             -1,
                             t.turned,
                             nullptr,
                             m,
                             va("%.0f deg within %.2f s %s", t.turned, neckWindow(), ragdoll ? "ragdoll" : "standing"));
    }
    if (result < 1.f || result == 2.f)
    {
        return;
    }
    // Its ragdoll's neck loose from now (vr_foegrab_necksnap_loose): its head flops on the broken vertebrae.
    (void)box3d::ragdollNeckSnapped(m);
    if (ragdoll)
    {
        transition(c, Carry::Snapped, Why::Snapped, m); // (lifted: limp now)
        return;
    }
    if (result == 1.f &&
        handOver(player, m, hd, vr_foegrab_necksnap_strength.value, vr_foegrab_necksnap_hertz.value, Why::Snapped) > 0)
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        release(player, h, Why::Snapped, "its neck snapped, nothing to hold on to");
    }
}

namespace
{
// Whether the hands' twist (neckStep) snaps the neck: turned vr_foegrab_necksnap_angle one way within the window, not
// just after a snap.
[[nodiscard]] bool neckSnapDue(const Holder& hd, const NeckTwist& t)
{
    return t.turned >= za::max(vr_foegrab_necksnap_angle.value, 1.f) && qcvm->time >= hd.neckAgain;
}

// Both hands' holds of player `c` on `m` (twoHandCheck): at its head or neck (HeadZone: each hold's spot as on its
// model standing; never its shoulders), the twist measured about its up (neckStep) and its neck snapped (neckSnapDue,
// neckSnap). True: both hands at its head, twisting or not: the neck snap is the only move then (the lift and the throw
// aren't tried; Neck Snap off, they are).
bool neckCheck(int c, edict_t* m, const VrMove& move)
{
    Holder& hd = holders[c];
    if (vr_foegrab_necksnap.value == 0.f)
    {
        return false;
    }
    const HeadZone z = headZoneOf(m);
    glm::vec3      spot[2];
    Zone           where[2]{Zone::Out, Zone::Out};
    for (int h = 0; h < 2; h++)
    {
        spot[h]  = restOf(m, spotOf(hd.holds[h]));
        where[h] = z.where(spot[h]);
    }
    // (Logged as it changes: where each hand holds, unless both at its head.)
    const int whereNow = 1 + static_cast<int>(where[0]) * 8 + static_cast<int>(where[1]);
    if (debug() && whereNow != hd.neckWhere && (!atHead(where[0]) || !atHead(where[1])))
    {
        // (The spots from its head's middle: forward, left, up.)
        glm::vec3 origin{0.f}, s[2];
        glm::mat3 body{1.f};
        (void)bodyFrame(m, origin, body);
        for (int h = 0; h < 2; h++)
        {
            s[h] = glm::transpose(body) * (spot[h] - z.centre);
        }
        Con_Printf(
            "foegrab: both hands on %s (%d): the off hand at its %s, the main at its %s: no neck snap (the spots "
            "%.1f %.1f %.1f and %.1f %.1f %.1f from its head's middle, radius %.1f)\n",
            PR_GetString(m->v.classname),
            NUM_FOR_EDICT(m),
            zoneName(where[0]),
            zoneName(where[1]),
            s[0].x,
            s[0].y,
            s[0].z,
            s[1].x,
            s[1].y,
            s[1].z,
            z.radius);
    }
    hd.neckWhere = whereNow;
    if (!atHead(where[0]) || !atHead(where[1]))
    {
        if (debug(2))
        {
            // (The spots from its head's middle: forward, left, up.)
            glm::vec3 origin{0.f}, s[2];
            glm::mat3 body{1.f};
            (void)bodyFrame(m, origin, body);
            for (int h = 0; h < 2; h++)
            {
                s[h] = glm::transpose(body) * (spot[h] - z.centre);
            }
            Con_Printf(
                "foegrab: both hands on %s (%d), at its head: the off hand %s (%.1f %.1f %.1f), the main %s (%.1f "
                "%.1f %.1f)\n",
                PR_GetString(m->v.classname),
                NUM_FOR_EDICT(m),
                zoneName(where[0]),
                s[0].x,
                s[0].y,
                s[0].z,
                zoneName(where[1]),
                s[1].x,
                s[1].y,
                s[1].z);
        }
        hd.neckCount = 0; // (a hand off its head: the hand line's window starts again)
        return false;
    }
    glm::vec3 origin{0.f};
    glm::mat3 body{1.f};
    (void)bodyFrame(m, origin, body);
    const NeckTwist t = neckStep(c, m, move, glm::vec3{0.f, 0.f, 1.f}, body);
    neckDiagMeasured(c, m, false, z, spot, where, t);
    if (neckSnapDue(hd, t))
    {
        neckSnap(c, m, t, false);
    }
    return true;
}

// Each frame, for player `c` without the foegrab's holds: both his hands holding one living monster's ragdoll (the QC's
// ragdoll holds: VR_Ragdoll_Handtouch's, a knocked-down or staggering one's; handOver's, lifted or thrown and held on)
// by its head or neck (where each hold grips it, box3d::ragdollHoldPoint, in its head zone as it lies, ragdollZoneOf,
// the limb held its head's or the one its head hangs from: never its shoulders or arms, wherever its flailing head
// swings; the palm grown by palmSlack without the hold's point): the twist measured about its neck as it lies
// (box3d::ragdollNeck; neckStep) and its neck snapped (neckSnapDue, neckSnap).
void ragdollNeckCheck(int c)
{
    Holder&       hd     = holders[c];
    edict_t*      player = EDICT_NUM(c + 1);
    const VrMove* move   = server::clientMove(player);
    const int     offOfs = fields().offhand_held, mainOfs = fields().mainhand_held;
    if (vr_foegrab_necksnap.value == 0.f || !move || hd.holds[0].active || hd.holds[1].active || offOfs < 0 || mainOfs < 0)
    {
        return;
    }
    const int held = fieldInt(player, offOfs);
    if (held == 0 || fieldInt(player, mainOfs) != held)
    {
        return;
    }
    edict_t*  m   = PROG_TO_EDICT(held);
    const int num = NUM_FOR_EDICT(m);
    if (m->free || !(static_cast<int>(m->v.flags) & FL_MONSTER) || m->v.health <= 0.f || !box3d::isRagdoll(num))
    {
        return;
    }
    glm::vec3      joint{0.f};
    const HeadZone z = ragdollZoneOf(m, joint);
    if (!z.valid)
    {
        return;
    }
    // (A stroke under way goes on with the zone grown by strokeSlack: the twist itself sweeps a palm held at its neck
    // out of the zone, the stroke cut at 27 of the 30 degrees.)
    const bool    stroking = hd.neckEnt == num && hd.neckTurned > 0.f && qcvm->time - hd.neckLast <= gameSeconds(0.1);
    glm::vec3     palm[2];
    Zone          where[2]{Zone::Out, Zone::Out};
    int           part[2]{-1, -1};
    const za::U32 headBones  = box3d::limbInfo(m, 1, 0);
    const int     neckParent = static_cast<int>(box3d::limbInfo(m, 5, static_cast<int>(box3d::limbInfo(m, 3, 0))));
    for (int h = 0; h < 2; h++)
    {
        box3d::RagdollHold rh;
        if (!box3d::ragdollHold(c + 1, h, rh) || rh.num != num)
        {
            hd.neckCount    = 0; // (a hand off its head: the hand line's window starts again)
            hd.neckRagWhere = 0;
            return;
        }
        part[h] = rh.part;
        // (Where the hold grips it, not the palm: a lifted one flails, its head swinging past palms on its shoulders.)
        const bool anchored = box3d::ragdollHoldPoint(c + 1, h, palm[h]);
        if (!anchored)
        {
            palm[h] = trackedPalmOf(player, *move, h);
        }
        where[h] = z.where(palm[h], (anchored ? 0.f : palmSlack) + (stroking ? strokeSlack : 0.f));
        // (And the limb it holds its head's, or the one its head hangs from (at its neck): never an arm, a hold on its
        // shoulder; a lifted one's are its arms', their anchors swinging round its neck as it flails.)
        const bool headPart = part[h] >= 0 && part[h] < 32 && (headBones & (1u << part[h])) != 0u;
        if (atHead(where[h]) && !headPart && part[h] != neckParent)
        {
            where[h] = Zone::Shoulder;
        }
    }
    // (Logged as it changes: where each palm is, unless both at its head.)
    const int whereNow = 1 + static_cast<int>(where[0]) * 8 + static_cast<int>(where[1]);
    if (debug() && whereNow != hd.neckRagWhere && (!atHead(where[0]) || !atHead(where[1])))
    {
        const glm::vec3 d0 = palm[0] - z.centre, d1 = palm[1] - z.centre;
        Con_Printf(
            "foegrab: both hands on %s (%d)'s ragdoll: the off hand at its %s, the main at its %s: no neck snap "
            "(the holds %.1f and %.1f units along its neck from its head's middle, %.1f and %.1f across; radius "
            "%.1f; parts %d and %d, its head %d)\n",
            PR_GetString(m->v.classname),
            num,
            zoneName(where[0]),
            zoneName(where[1]),
            glm::dot(d0, z.axis),
            glm::dot(d1, z.axis),
            glm::length(d0 - z.axis * glm::dot(d0, z.axis)),
            glm::length(d1 - z.axis * glm::dot(d1, z.axis)),
            z.radius,
            part[0],
            part[1],
            static_cast<int>(box3d::limbInfo(m, 3, 0)));
    }
    hd.neckRagWhere = whereNow;
    if (!atHead(where[0]) || !atHead(where[1]))
    {
        hd.neckCount = 0;
        return;
    }
    // (Not its chest's frame: a ragdoll held by the head turns whole with the hands' twist, its chest with it, the
    // twist read a third of what the hands did; the hands' own line, in play space, is the measure.)
    const NeckTwist t = neckStep(c, m, *move, z.axis, glm::mat3{1.f});
    neckDiagMeasured(c, m, true, z, palm, where, t);
    if (neckSnapDue(hd, t))
    {
        if (debug())
        {
            const glm::vec3 d0 = palm[0] - z.centre, d1 = palm[1] - z.centre;
            Con_Printf(
                "foegrab: both hands on %s (%d)'s ragdoll at its %s and %s (the holds %.1f and %.1f along, %.1f and "
                "%.1f across; parts %d and %d, its head %d)\n",
                PR_GetString(m->v.classname),
                num,
                zoneName(where[0]),
                zoneName(where[1]),
                glm::dot(d0, z.axis),
                glm::dot(d1, z.axis),
                glm::length(d0 - z.axis * glm::dot(d0, z.axis)),
                glm::length(d1 - z.axis * glm::dot(d1, z.axis)),
                part[0],
                part[1],
                static_cast<int>(box3d::limbInfo(m, 3, 0)));
        }
        neckSnap(c, m, t, true);
    }
}
} // namespace

// The hands of `player` on `m` measured (twoHandCheck; the diagnostics' grabDiagFrame, held or not): each palm from its
// box's middle (metres) and its velocity (m/s, the player's clock); the hands' turn of it (the wheel: one hand up, the
// other down; the topple: its top pulled over) and its way. `log`: printed (vr_foegrab_debug 2).
TwoHands twoHandsOf(edict_t* player, const VrMove& move, edict_t* m, bool log)
{
    const float     toMetres = 1.f / units::metresToUnits();
    const glm::vec3 middle   = (vec(m->v.absmin) + vec(m->v.absmax)) * 0.5f;
    glm::vec3       r[2];
    for (int h = 0; h < 2; h++)
    {
        r[h] = (palmOf(player, move, h) - middle) * toMetres;
    }
    const glm::vec3 v0 = gestureVel(move, 0), v1 = gestureVel(move, 1); // (the player's clock, the controllers' own)
    const float     speed    = 0.5f * (glm::length(v0) + glm::length(v1));
    const glm::vec3 d        = r[1] - r[0];
    const glm::vec3 wheel    = glm::cross(d, v1 - v0) / za::max(glm::dot(d, d), throwMinArm * throwMinArm);
    const glm::vec3 mid      = 0.5f * (r[0] + r[1]);
    const glm::vec3 vm       = 0.5f * (v0 + v1);
    const glm::vec3 topple   = glm::cross(mid, vm) / za::max(glm::dot(mid, mid), throwMinArm * throwMinArm);
    const glm::vec3 overFeet = mid + glm::vec3{0.f, 0.f, (middle.z - m->v.absmin[2]) * toMetres};
    const float     rise     = za::max(overFeet.z, throwMinArm);
    const glm::vec3 vmLevel{vm.x, vm.y, 0.f}, feetLevel{overFeet.x, overFeet.y, 0.f}, dLevel{d.x, d.y, 0.f};
    const glm::vec3 wayTopple = (rise * vmLevel - vm.z * feetLevel) /
                                (za::max(glm::length(overFeet), throwMinArm) * za::max(glm::length(mid), throwMinArm));
    const glm::vec3 wayWheel  = -(v1.z - v0.z) * dLevel / za::max(glm::dot(d, d), throwMinArm * throwMinArm);
    TwoHands        t;
    t.player = player;
    t.m      = m;
    t.middle = middle;
    t.vm     = vm;
    t.speed  = speed;
    t.way    = wayTopple + wayWheel;
    t.twist  = glm::degrees(glm::length(t.way));
    t.spin   = wheel.z + topple.z;
    if (log)
    {
        Con_Printf(
            "foegrab: both hands on %s (%d): turn %.0f deg/s, hands %.2f m/s (off at %.2f %.2f %.2f m, moving %.2f "
            "%.2f %.2f; main at %.2f %.2f %.2f, moving %.2f %.2f %.2f)\n",
            PR_GetString(m->v.classname),
            NUM_FOR_EDICT(m),
            t.twist,
            speed,
            r[0].x,
            r[0].y,
            r[0].z,
            v0.x,
            v0.y,
            v0.z,
            r[1].x,
            r[1].y,
            r[1].z,
            v1.x,
            v1.y,
            v1.z);
    }
    return t;
}

// Lifted (its monster group's Lift; the training dummy as a humanoid).
[[nodiscard]] bool liftable(edict_t* m)
{
    return groupTakes(m, mgroups::Param::Lift);
}
[[nodiscard]] float liftSpeedNeed()
{
    return za::max(vr_foegrab_lift_speed.value, 0.1f);
}
[[nodiscard]] float liftReach()
{
    return za::max(vr_foegrab_lift_reach.value, 0.f);
}

namespace
{
bool liftCheck(int c, const TwoHands& t);
void throwCheck(int c, const TwoHands& t);
bool legCheck(int c, edict_t* player, edict_t* m, const VrMove& move, int mask);

// Each frame, for player `c`: both his hands on one enemy measured (TwoHands), then its two-hand moves tried in turn:
// the neck snap (neckCheck: both hands at its head, the only move there), the lift (liftCheck: an upward pull is never
// a throw), the throw (throwCheck).
void twoHandCheck(int c)
{
    Holder&       hd     = holders[c];
    const Hold&   a      = hd.holds[0];
    const Hold&   b      = hd.holds[1];
    edict_t*      player = EDICT_NUM(c + 1);
    const VrMove* move   = server::clientMove(player);
    if (!move || !a.active || !b.active || a.ent != b.ent)
    {
        // One hand alone on it (the other free, hanging on a ledge, holding a weapon): its leg pull (legCheck), harder.
        const int  one   = move && a.active != b.active ? (a.active ? 0 : 1) : -1;
        const bool tried = one >= 0 && vr_foegrab_legpull_onehand.value > 0.f &&
                           qcvm->time - hd.holds[one].since >= gameSeconds(throwSettle) &&
                           legCheck(c, player, EDICT_NUM(hd.holds[one].ent), *move, 1 << one);
        transition(c, tried ? Phase::OneLeg : a.active || b.active ? Phase::OneHand : Phase::Free);
        return;
    }
    transition(c, Phase::TwoHands); // (settling, or measured below: the move they make)
    const double time = qcvm->time;
    if (time - za::max(a.since, b.since) < gameSeconds(throwSettle))
    {
        return;
    }
    edict_t*       m  = EDICT_NUM(a.ent);
    const TwoHands t  = twoHandsOf(player, *move, m, debug(2));
    const float    dt = realFrame(static_cast<float>(za::clamp(host_frametime, 0.0, 0.1)));
    hd.way            = glm::mix(hd.way, t.way, 1.f - za::exp(-dt / throwWayTime));
    if (t.twist > hd.peakTwist)
    {
        hd.peakTwist = t.twist;
        hd.peakSpeed = t.speed;
    }
    grabDiagMeasured(c, t, hd.way);
    if (neckCheck(c, m, *move))
    {
        transition(c, Phase::Neck);
        liftNote(c, "at its head: neck snap's");
        throwNote(c, "at its head: neck snap's");
        return;
    }
    if (legCheck(c, player, m, *move, 3))
    {
        transition(c, Phase::Legs);
        liftNote(c, "on its legs: the leg grabs'");
        throwNote(c, "on its legs: the leg grabs'");
        return;
    }
    if (liftCheck(c, t))
    {
        throwNote(c, "pulling up: the lift's");
        return;
    }
    throwCheck(c, t);
}

// The lift (vr_foegrab_lift; QC VR_FoeGrab_Lift): both hands pulling the enemy up, their mean velocity up at
// vr_foegrab_lift_speed or more and within 45 degrees of straight up, a humanoid (its monster group's Lift: no ogre,
// fiend, shambler or vore) and the player within vr_foegrab_lift_reach of it (walked up close). It is knocked down (its
// ragdoll launched up at vr_foegrab_lift_up), held on by both hands (handOver at vr_foegrab_lift_strength of its weight
// a hand: carried, thrown down by letting go with a throw), flailing (box3d::ragdollFlail), and breaks free after
// vr_foegrab_lift_time (carryStep: breakFree, you shoved back). True: an upward pull, lifted or not (the throw isn't
// tried then).
bool liftCheck(int c, const TwoHands& t)
{
    Holder&      hd   = holders[c];
    const double time = qcvm->time;
    const float  up   = t.vm.z;
    if (vr_foegrab_lift.value == 0.f || up < liftSpeedNeed() || up < glm::length(glm::vec2{t.vm}))
    {
        liftNote(c,
                 vr_foegrab_lift.value == 0.f ? "Lift off"
                 : up < liftSpeedNeed()       ? "pull up faster"
                                              : "pull straighter up");
        return false;
    }
    if (time < hd.throwAgain)
    {
        liftNote(c, "just tried: wait");
        return true;
    }
    hd.throwAgain        = time + gameSeconds(throwRetry);
    edict_t*    player   = t.player;
    edict_t*    m        = t.m;
    const bool  dummy    = isTrainingDummy(m);
    const char* name     = dummy ? "the training dummy" : PR_GetString(m->v.classname);
    const float off      = glm::length(glm::vec2{vec(m->v.origin) - vec(player->v.origin)});
    const bool  humanoid = liftable(m);
    const char* no       = !humanoid           ? "its monster group's Lift is off (Combat > Monster Groups)"
                           : off > liftReach() ? "too far from you (vr_foegrab_lift_reach)"
                                               : nullptr;
    if (no)
    {
        if (debug() || dummy)
        {
            Con_Printf("foegrab: both hands pull %s (%d) up at %.2f m/s, %.0f units from you: no lift, %s\n",
                       name,
                       NUM_FOR_EDICT(m),
                       up,
                       off,
                       no);
        }
        liftNote(c, humanoid ? "too far: step closer" : "not a humanoid");
        liftTry(c, m, false, humanoid ? "no: too far" : "no: not a humanoid", up, off);
        return true;
    }
    const float hold   = za::clamp(vr_foegrab_lift_time.value, 0.1f, 60.f);
    const float result = foegrabCallQc(bindings().foegrab.Lift,
                                       player,
                                       m,
                                       za::clamp(vr_foegrab_lift_up.value, 0.f, 1000.f),
                                       hold + 1.f,
                                       0.f);
    if (result >= 1.f)
    {
        (void)climb::grunt(player, vr_foegrab_throw_grunt_sound.value, vr_foegrab_throw_grunt.value);
    }
    if (debug() || dummy)
    {
        Con_Printf("foegrab: both hands lift %s (%d) at %.2f m/s up, %.0f units from you: %s\n",
                   name,
                   NUM_FOR_EDICT(m),
                   up,
                   off,
                   result >= 2.f   ? "would be lifted (it stands)"
                   : result >= 1.f ? "lifted"
                                   : "it can't be knocked down now");
    }
    liftNote(c, result >= 1.f ? "lifted" : "can't knock it down now");
    liftTry(c,
            m,
            result >= 1.f,
            result >= 2.f   ? "dummy: would lift"
            : result >= 1.f ? "LIFTED"
                            : "no: can't knock it down",
            up,
            off);
    if (result >= 1.f)
    {
        // The motion recorder's "lift" event (MOTIONS.md, "Lift and judo throw takes"): the hands' pull up; sub says
        // whether it was knocked down or the training dummy would have been (it stands).
        qvr::motion::qcEvent("lift",
                             result >= 2.f ? "standing" : "knocked_down",
                             -1,
                             up,
                             nullptr,
                             m,
                             va("%.2f m/s up, %.0f units from you", up, off));
    }
    if (result != 1.f)
    {
        return true;
    }
    if (handOver(player, m, hd, vr_foegrab_lift_strength.value, liftHertz, Why::Lifted) == 0)
    {
        for (int h = 0; h < 2; h++)
        {
            release(player, h, Why::Lifted, "lifted, nothing to hold on to");
        }
        return true;
    }
    const bool flails = hd.flailing;
    if (debug())
    {
        Con_Printf("foegrab: %s (%d) lifted, %s, breaks free in %.1f s\n",
                   name,
                   NUM_FOR_EDICT(m),
                   flails ? "flailing" : "not flailing (not driven alive)",
                   hold);
    }
    return true;
}

// A leg sweep's (and a leg pull's) level way `level` (unit) within vr_legsweep_align of one of `m`'s own axes (its
// facing, its back, its sides): that axis, so that from its side it falls cleanly forward or backward, not diagonally
// (a side sweep's line is never quite along its facing: the swing's arc). Else `level`.
[[nodiscard]] glm::vec3 alignToFacing(edict_t* m, const glm::vec3& level)
{
    const float align = za::clamp(vr_legsweep_align.value, 0.f, 45.f);
    if (align <= 0.f)
    {
        return level;
    }
    const float     yaw = glm::radians(m->v.angles[1]);
    const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f};
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const float     f = glm::dot(level, fwd), s = glm::dot(level, left);
    const glm::vec3 axis = za::fabs(f) >= za::fabs(s) ? fwd * (f >= 0.f ? 1.f : -1.f) : left * (s >= 0.f ? 1.f : -1.f);
    return glm::dot(level, axis) >= za::cos(glm::radians(align)) - 1e-4f ? axis : level;
}
} // namespace

[[nodiscard]] const char* legPartName(int p)
{
    return p == static_cast<int>(LegPart::Lower) ? "below the knee"
           : p == static_cast<int>(LegPart::Thigh)
               ? "thigh"
               : "not a leg";
}

namespace
{
constexpr float legLowShare = 0.27f; // no rig (or a rig's one-bone legs): under this share of its height, below the knee
constexpr float legHighShare = 0.48f; // and under this, its thigh
constexpr float kneeSlack = 1.f; // units: a hold on a thigh's vertices this little over its knee's joint is at the knee
constexpr float legStrokeShare = 0.5f; // the pull's stroke: the hands towards you at this share of Pull Speed or more
} // namespace

// The part of `m`'s legs at `at` (world): its rig's bone nearest (box3d::boneAt: shin_*, foot_*, calf below the knee,
// thigh_* above), else by height; `bone` the rig's name ("" none: by height).
[[nodiscard]] LegPart legPartAt(edict_t* m, const glm::vec3& at, const char** bone)
{
    const char* name = "";
    glm::vec3   end{0.f};
    const int   b = box3d::boneAt(m, at, &name, &end);
    *bone         = b >= 0 ? name : "";
    const float h = (at.z - m->v.absmin[2]) / za::max(m->v.absmax[2] - m->v.absmin[2], 1.f);
    if (b >= 0)
    {
        if (!q_strncasecmp(name, "shin", 4) || !q_strncasecmp(name, "foot", 4) || !q_strncasecmp(name, "calf", 4))
        {
            return LegPart::Lower;
        }
        if (!q_strncasecmp(name, "thigh", 5))
        {
            // (A thigh's vertices wrap its knee: a hand at the knee's bottom, no higher than its joint, is below it. A
            // hand as low as a shin's (legLowShare of its height) is too: AD's long-coated knights' rigs put the knee
            // low, their shins short, and a hand on the shin took the thigh: no leg pull.)
            return at.z <= end.z + kneeSlack || h < legLowShare ? LegPart::Lower : LegPart::Thigh;
        }
        if (q_strncasecmp(name, "leg", 3))
        {
            return LegPart::None;
        }
    }
    return h < legLowShare ? LegPart::Lower : h < legHighShare && b < 0 ? LegPart::Thigh : LegPart::None;
}

// How much a hand on `p` counts (below the knee 1, a thigh vr_foegrab_leggrab_thigh, else 0).
[[nodiscard]] float legWeight(LegPart p)
{
    return p == LegPart::Lower ? 1.f : p == LegPart::Thigh ? za::clamp(vr_foegrab_leggrab_thigh.value, 0.f, 1.f) : 0.f;
}

// A heavy humanoid's need (the leg sweep's rule): times the cube root of its mass over vr_foegrab_leggrab_heavy.
[[nodiscard]] float legMassFactor(float mass)
{
    const float heavy = vr_foegrab_leggrab_heavy.value;
    return heavy > 0.f && mass > heavy ? za::pow(mass / heavy, 1.f / 3.f) : 1.f;
}

// The one-hand drag (the author, 2026-10-20: one hand on a shin dragged the grunt along instead of pulling its legs
// out): one hand alone on a standing enemy drags it (the follow and the pull, serverFrame) only by its torso and
// shoulders (vr_foegrab_drag_onehand 1): on its legs (legPartAt) the hand is the one-hand leg pull's (legCheck), at its
// head or neck (its head zone, as the neck snap's) the head hold's (2: that drags too), on a forearm or a hand (the
// rig's bone) neither; elsewhere (its chest, its belly, its shoulders, an upper arm) it drags.
// Both his hands on it: they drag, as ever (the two-hand moves are theirs).
bool oneHandDrags(int c, int h, edict_t* m, const char** where)
{
    const Holder& hd = holders[c];
    const Hold&   g  = hd.holds[h];
    if (g.pack)
    {
        if (where)
        {
            *where = "its worn backpack (a tug: it stands its ground)";
        }
        return false;
    }
    const Hold& other = hd.holds[1 - h];
    const float mode  = vr_foegrab_drag_onehand.value;
    const char* name  = "both hands";
    bool        drags = true;
    const bool  alone = !other.active || other.ent != g.ent;
    if (alone)
    {
        const glm::vec3 spot = spotOf(g);
        const char*     bone = "";
        if (legPartAt(m, spot, &bone) != LegPart::None)
        {
            name  = "its leg";
            drags = false;
        }
        else if (atHead(headZoneOf(m).where(restOf(m, spot))))
        {
            name  = "its head";
            drags = mode >= 2.f;
        }
        else if (bone[0] && (!q_strncasecmp(bone, "forearm", 7) || !q_strncasecmp(bone, "hand", 4)))
        {
            name  = "its forearm or hand";
            drags = false;
        }
        else
        {
            name = "its torso or shoulders";
        }
    }
    if (where)
    {
        *where = name;
    }
    return drags;
}

namespace
{
void legNote(int c, const char* why)
{
    if (c == 0)
    {
        grabDiag.legNow = why;
    }
}

// The first player's leg grab tried on `m` (`what`: "pull", "lift"): `last` the panel's result; printed with the
// diagnostic or the log on.
void legTry(int c, edict_t* m, const char* what, const char* last, float speed, float need)
{
    if (c == 0)
    {
        GrabDiag& g = grabDiag;
        g.legTried  = true;
        g.tryEnt    = NUM_FOR_EDICT(m);
        g.legAt     = qcvm->time;
        q_strlcpy(g.legLast, last, sizeof(g.legLast));
    }
    if (legDiagOn() || debug())
    {
        const GrabDiag& g = grabDiag;
        Con_Printf(
            "leg diag: %s (%d) %s: %.2f m/s (needs %.2f: %.0f kg, x%.2f; grip %.2f), the hands on %s and %s, "
            "came %.1f cm towards you (needs %.0f): %s\n",
            isTrainingDummy(m) ? "the training dummy" : PR_GetString(m->v.classname),
            NUM_FOR_EDICT(m),
            what,
            speed,
            need,
            g.legMass,
            g.legFactor,
            g.legWeight,
            g.legBone[0][0] ? g.legBone[0] : legPartName(g.legPart[0]),
            g.legBone[1][0] ? g.legBone[1] : legPartName(g.legPart[1]),
            g.legDrawn,
            vr_foegrab_legpull_distance.value,
            last);
    }
}

// legCheck's phases: its first-frame log line.
void legLog(Holder& hd, edict_t* m, int mask, bool both, const LegPart (&parts)[2], const char* const (&bones)[2], float weight)
{
    if (debug() && !hd.legLogged && !both)
    {
        hd.legLogged = true;
        const int h  = mask == 1 ? 0 : 1;
        Con_Printf("foegrab: the %s hand alone on %s (%d)'s leg, on %s (%s): grip %.2f, one-hand pull x%.2f\n",
                   handName(h),
                   PR_GetString(m->v.classname),
                   NUM_FOR_EDICT(m),
                   bones[h][0] ? bones[h] : "-",
                   legPartName(static_cast<int>(parts[h])),
                   weight,
                   vr_foegrab_legpull_onehand.value);
    }
    if (debug() && !hd.legLogged)
    {
        hd.legLogged         = true;
        const float     tall = za::max(m->v.absmax[2] - m->v.absmin[2], 1.f);
        const glm::vec3 s0 = spotOf(hd.holds[0]), s1 = spotOf(hd.holds[1]);
        Con_Printf(
            "foegrab: both hands on %s (%d)'s body: the off hand %.1f units over its feet (%.2f of its height) on %s "
            "(%s), the main %.1f (%.2f) on %s (%s): grip %.2f\n",
            PR_GetString(m->v.classname),
            NUM_FOR_EDICT(m),
            s0.z - m->v.absmin[2],
            (s0.z - m->v.absmin[2]) / tall,
            bones[0][0] ? bones[0] : "-",
            legPartName(static_cast<int>(parts[0])),
            s1.z - m->v.absmin[2],
            (s1.z - m->v.absmin[2]) / tall,
            bones[1][0] ? bones[1] : "-",
            legPartName(static_cast<int>(parts[1])),
            weight);
    }
}

// legCheck's pull or lift, tried: what they need from it.
struct LegTry
{
    int         c;
    edict_t*    player;
    edict_t*    m;
    Holder&     hd;
    int         mask;
    glm::vec3   you;
    glm::vec3   vmLevel;
    float       level;
    float       up;
    float       toward;
    float       pullNeed;
    float       liftNeed;
    double      time;
    const char* name;
};

// The leg pull: knocked down, its feet towards you.
void legPull(const LegTry& lt)
{
    const int         c        = lt.c;
    edict_t* const    player   = lt.player;
    edict_t* const    m        = lt.m;
    Holder&           hd       = lt.hd;
    const int         mask     = lt.mask;
    const glm::vec3&  you      = lt.you;
    const glm::vec3&  vmLevel  = lt.vmLevel;
    const float       level    = lt.level;
    const float       toward   = lt.toward;
    const float       pullNeed = lt.pullNeed;
    const char* const name     = lt.name;
    // Its feet come the hands' way (towards you, within 60 degrees of it), its body falls the other.
    const glm::vec3 way  = level > 1e-3f && glm::dot(vmLevel / level, you) >= 0.5f ? vmLevel / level : you;
    const float     yaw0 = glm::radians(m->v.angles[1]); // (its facing as it stood: the trace's)
    const float result = qvr::foegrab::sweepDown(player,
                                                 m,
                                                 way,
                                                 glm::radians(za::clamp(vr_foegrab_legpull_topple.value, 0.f, 2000.f)),
                                                 za::clamp(vr_foegrab_legpull_feet.value, 0.f, 500.f),
                                                 0.f);
    legNote(c, result >= 1.f ? "pulled down" : "can't knock it down now");
    legTry(c,
           m,
           "pull",
           result >= 2.f   ? "dummy: would pull down"
           : result >= 1.f ? "PULLED DOWN"
                           : "no: can't knock it down",
           toward,
           pullNeed);
    if (result != 1.f)
    {
        return;
    }
    (void)climb::grunt(player, vr_foegrab_throw_grunt_sound.value, vr_foegrab_throw_grunt.value);
    if ((debug() || legDiagOn()) && startTrace(m, alignToFacing(m, way), "legpull", player))
    {
        throwTrace.facing = glm::vec3{za::cos(yaw0), za::sin(yaw0), 0.f};
        Con_Printf("legpull trace: its yaw %.0f as it stood, %.0f now\n", glm::degrees(yaw0), m->v.angles[1]);
        Con_Printf("legpull trace: %s (%d) pulled down by the legs towards yaw %.0f (its feet to you)\n",
                   name,
                   throwTrace.ent,
                   glm::degrees(za::atan2(way.y, way.x)));
    }
    // (Held on softer than a throw's: its shins pinned in the hands, it pivoted on them and fell the wrong way.)
    if (vr_foegrab_throw_hold.value == 0.f ||
        handOver(player, m, hd, vr_foegrab_legpull_hold_strength.value, vr_foegrab_throw_hold_hertz.value, Why::Thrown) == 0)
    {
        for (int h = 0; h < 2; h++)
        {
            if (mask & (1 << h))
            {
                release(player, h, Why::Thrown, "pulled down by the legs");
            }
        }
    }
    else
    {
        transition(c, Carry::LegDrag, Why::Thrown, m); // (soft while it falls; firmed up to drag it once it lies)
    }
}

// The leg lift: lifted by the legs, head down, held on.
void legLift(const LegTry& lt)
{
    const int         c        = lt.c;
    edict_t* const    player   = lt.player;
    edict_t* const    m        = lt.m;
    Holder&           hd       = lt.hd;
    const glm::vec3&  you      = lt.you;
    const float       up       = lt.up;
    const float       liftNeed = lt.liftNeed;
    const char* const name     = lt.name;
    const float       off      = glm::length(glm::vec2{vec(m->v.origin) - vec(player->v.origin)});
    if (off > liftReach())
    {
        legNote(c, "too far: step closer");
        legTry(c, m, "lift", "no: too far", up, liftNeed);
        return;
    }
    const float hold = za::clamp(vr_foegrab_lift_time.value, 0.1f, 60.f);
    const float result = foegrabCallQc(bindings().foegrab.Lift, player, m, 0.f, hold + 1.f, 0.f); // (no hop: the hands lift its legs)
    legNote(c, result >= 1.f ? "lifted by the legs" : "can't knock it down now");
    legTry(c,
           m,
           "lift",
           result >= 2.f   ? "dummy: would lift"
           : result >= 1.f ? "LIFTED BY THE LEGS"
                           : "no: can't knock it down",
           up,
           liftNeed);
    if (result != 1.f)
    {
        return;
    }
    (void)climb::grunt(player, vr_foegrab_throw_grunt_sound.value, vr_foegrab_throw_grunt.value);
    // Its body swings over away from you about its feet as the hands take its legs up: it hangs head down.
    const float topple = glm::radians(za::clamp(vr_foegrab_leglift_topple.value, 0.f, 2000.f));
    if (topple > 0.f)
    {
        (void)box3d::ragdollTopple(m, -you, topple, 0.f, 0.f, 0.f);
    }
    const int hands = handOver(player, m, hd, vr_foegrab_lift_strength.value, liftHertz, Why::Lifted);
    if (hands == 0)
    {
        for (int h = 0; h < 2; h++)
        {
            release(player, h, Why::Lifted, "lifted by the legs, nothing to hold on to");
        }
        return;
    }
    if ((debug() || legDiagOn()) && startTrace(m, -you, "leglift", player))
    {
        Con_Printf("leglift trace: %s (%d) lifted by the legs, held by %d hand%s, %s, breaks free in %.1f s\n",
                   name,
                   throwTrace.ent,
                   hands,
                   hands == 1 ? "" : "s",
                   hd.flailing ? "flailing" : "not flailing",
                   hold);
    }
}

// legCheck's phases: the hands of `mask` on `m`: where each holds it (its leg's part, its bone; "free" a hand not on
// it), the grip's weight (the weakest part's), their mean velocity and their tracked palms' middle.
struct LegHands
{
    LegPart     parts[2]{LegPart::None, LegPart::None};
    const char* bones[2]{"", ""};
    float       weight{1.f};
    glm::vec3   vm{0.f};
    glm::vec3   mid{0.f};
};

[[nodiscard]] LegHands legHandsOf(const Holder& hd, edict_t* player, edict_t* m, const VrMove& move, int mask)
{
    LegHands r;
    int      holding = 0;
    for (int h = 0; h < 2; h++)
    {
        if (!(mask & (1 << h)))
        {
            r.bones[h] = "free"; // (the diagnostic's: that hand isn't on it)
            continue;
        }
        r.parts[h] = legPartAt(m, spotOf(hd.holds[h]), &r.bones[h]);
        r.weight   = za::min(r.weight, legWeight(r.parts[h]));
        r.vm += gestureVel(move, h);
        r.mid += trackedPalmOf(player, move, h);
        holding++;
    }
    r.vm /= static_cast<float>(za::max(holding, 1));
    r.mid /= static_cast<float>(za::max(holding, 1));
    return r;
}

// legCheck's phases: its feet in your hands, it can't turn on them: its yaw stays as it was when the leg grip began
// (the grab wakes its AI, which would turn it to face you: pulled from its back, it then fell as if pulled from its
// front). No leg grip (`weight` 0): none held.
void legHoldYaw(Holder& hd, edict_t* m, float weight)
{
    if (weight <= 0.f)
    {
        hd.legYawEnt = 0;
    }
    else if (hd.legYawEnt != NUM_FOR_EDICT(m))
    {
        hd.legYawEnt = NUM_FOR_EDICT(m);
        hd.legYaw    = m->v.angles[1];
    }
    else
    {
        m->v.angles[1] = hd.legYaw;
    }
}

// legCheck's phases: the pull's stroke, from where the hands were (their middle `mid`) as they started coming towards
// you (`you`, at half the pull's speed): how far they came since (cm; 0 none under way).
[[nodiscard]] float legStrokeDrawn(Holder& hd, float toward, float pullNeed, float weight, const glm::vec3& mid, const glm::vec3& you)
{
    if (toward < legStrokeShare * pullNeed || weight <= 0.f)
    {
        hd.legStroke = false;
    }
    else if (!hd.legStroke)
    {
        hd.legStroke = true;
        hd.legFrom   = mid;
    }
    return hd.legStroke ? glm::dot(mid - hd.legFrom, you) / cm() : 0.f;
}

// The leg grabs (vr_foegrab_leggrab): both hands of player `c` holding a humanoid (the lift's classes) by its legs, one
// leg with both or one each, below the knees (its rig's shin and foot bones; a thigh counts vr_foegrab_leggrab_thigh,
// the speeds needed over that). Its needs grow with its mass (legMassFactor).
// - The leg pull: the hands' mean velocity towards you (level, from it to you) at vr_foegrab_legpull_speed or more, more
//   towards you than up, the stroke (since they came at half that) vr_foegrab_legpull_distance cm long: knocked down as
//   the leg sweep's (foegrab::sweepDown: its feet slide towards you at vr_foegrab_legpull_feet, its body turns over away
//   at vr_foegrab_legpull_topple, along its own axes: vr_legsweep_align), held on as a thrown one (vr_foegrab_throw_hold).
// - The leg lift: their mean velocity up at vr_foegrab_leglift_speed or more, within 45 degrees of straight up, you
//   within Lift Reach: lifted as the lift's (QC VR_FoeGrab_Lift, no hop), held on by the legs (handOver at Lift
//   Strength: the limbs nearest the hands, its shins), its body swung over head down away from you
//   (vr_foegrab_leglift_topple), flailing; carried, thrown, it breaks free after Lift Time.
// - One hand alone on a leg (`mask` that hand's bit; the other free, hanging on a ledge, holding a weapon: the author,
//   2026-10-19): the leg pull only, that hand's velocity, at vr_foegrab_legpull_onehand times the speed (no lift).
// The velocities are the controllers' own (gestureVel: in bullet time as at full speed). True: a leg grip (the lift and
// the throw aren't tried then).
bool legCheck(int c, edict_t* player, edict_t* m, const VrMove& move, int mask)
{
    Holder&    hd   = holders[c];
    GrabDiag&  g    = grabDiag;
    const bool both = mask == 3;
    if (mask != hd.legMask)
    {
        hd.legMask   = mask;
        hd.legStroke = false;
        hd.legLogged = false;
        hd.legYawEnt = 0;
    }
    if (vr_foegrab_leggrab.value == 0.f || !groupTakes(m, mgroups::Param::LegGrab))
    {
        legNote(c, vr_foegrab_leggrab.value == 0.f ? "Leg Grabs off" : "not a humanoid (its monster group's Leg Grabs off)");
        hd.legStroke = false;
        return false;
    }
    const LegHands lh            = legHandsOf(hd, player, m, move, mask);
    const LegPart(&parts)[2]     = lh.parts;
    const char* const(&bones)[2] = lh.bones;
    const float     weight       = lh.weight;
    const glm::vec3 vm = lh.vm, mid = lh.mid;
    if (!both && weight <= 0.f)
    {
        return false; // (one hand elsewhere on it: no leg grip, nothing to say)
    }
    legHoldYaw(hd, m, weight);
    legLog(hd, m, mask, both, parts, bones, weight);
    const float mass   = qvr::foegrab::monsterMass(player, m);
    const float factor = legMassFactor(mass);
    glm::vec3   you    = vec(player->v.origin) - vec(m->v.origin);
    you.z              = 0.f;
    you                = glm::length(you) > 1e-3f ? glm::normalize(you) : -forwardFlat(player);
    const glm::vec3 vmLevel{vm.x, vm.y, 0.f};
    const float     toward = glm::dot(vmLevel, you), level = glm::length(vmLevel), up = vm.z;
    const float     pullNeed = za::max(vr_foegrab_legpull_speed.value, 0.1f) * factor / za::max(weight, 0.05f) *
                               (both ? 1.f : za::max(vr_foegrab_legpull_onehand.value, 0.1f));
    const float     liftNeed = za::max(vr_foegrab_leglift_speed.value, 0.1f) * factor / za::max(weight, 0.05f);
    const float     drawn    = legStrokeDrawn(hd, toward, pullNeed, weight, mid, you);
    if (c == 0)
    {
        for (int h = 0; h < 2; h++)
        {
            g.legBone[h] = bones[h];
            g.legPart[h] = static_cast<int>(parts[h]);
        }
        g.legWeight   = weight;
        g.legMass     = mass;
        g.legFactor   = factor;
        g.legToward   = toward;
        g.legDrawn    = drawn;
        g.legPullNeed = pullNeed;
        g.legLiftNeed = liftNeed;
        g.legYou      = you;
        if (weight > 0.f)
        {
            g.legPullBest = za::max(g.legPullBest, toward);
            g.legUpBest   = za::max(g.legUpBest, up);
        }
    }
    if (weight <= 0.f)
    {
        const bool thigh = parts[0] == LegPart::Thigh || parts[1] == LegPart::Thigh;
        const bool legs  = parts[0] != LegPart::None && parts[1] != LegPart::None;
        legNote(c, legs && thigh ? "above the knee (Thigh Grip 0)" : "both hands on its legs");
        return false;
    }
    const double time    = qcvm->time;
    const bool   lifting = both && up >= liftNeed && up >= level;
    const bool pulling = toward >= pullNeed && toward >= up && drawn >= za::max(vr_foegrab_legpull_distance.value, 0.f);
    if (!lifting && !pulling)
    {
        legNote(c,
                !both && up >= level && up > toward ? "one hand: pull towards you (the lift takes both)"
                : up >= level && up > toward        ? (up >= liftNeed ? "pull straighter up" : "lift faster")
                                                    :
                                                    // clang-format off
                   toward < pullNeed                ? "pull towards you faster" :
                   toward < up                      ? "pull level" :
                          // clang-format on
                    "pull further");
        return true;
    }
    if (time < hd.throwAgain)
    {
        legNote(c, "just tried: wait");
        return true;
    }
    hd.throwAgain      = time + gameSeconds(throwRetry);
    const bool   dummy = isTrainingDummy(m);
    const char*  name  = dummy ? "the training dummy" : PR_GetString(m->v.classname);
    const LegTry lt{c, player, m, hd, mask, you, vmLevel, level, up, toward, pullNeed, liftNeed, time, name};
    if (pulling)
    {
        legPull(lt);
        return true;
    }
    legLift(lt);
    return true;
}
} // namespace

// Where a level way `dir` points, seen from `player` facing the enemy at `middle` (the judo throw's; its log's, the
// motion recorder's): away from you, towards you, to your left or right; `sub` the short word.
const char* throwWayName(const glm::vec3& dir, const glm::vec3& middle, const glm::vec3& you, const char** sub)
{
    glm::vec3 away    = middle - you;
    away.z            = 0.f;
    away              = glm::length(away) > 1e-3f ? glm::normalize(away) : dir;
    const float along = glm::dot(dir, away);
    const bool  left  = glm::cross(away, dir).z > 0.f;
    if (sub)
    {
        *sub = along > throwAwayCos ? "away" : along < -throwAwayCos ? "towards" : left ? "left" : "right";
    }
    return along > throwAwayCos    ? "away from you"
           : along < -throwAwayCos ? "towards you"
           : left                  ? "to your left"
                                   : "to your right";
}

namespace
{
// The two-hand throw (see above twoHandCheck): `t` measured.
void throwCheck(int c, const TwoHands& t)
{
    Holder&          hd     = holders[c];
    const double     time   = qcvm->time;
    edict_t*         player = t.player;
    edict_t*         m      = t.m;
    const float      twist = t.twist, speed = t.speed;
    const glm::vec3& way = t.way;
    if (vr_foegrab_throw.value == 0.f || time < hd.throwAgain || twist < vr_foegrab_throw_twist.value ||
        speed < vr_foegrab_throw_speed.value)
    {
        // clang-format off
        throwNote(c, vr_foegrab_throw.value == 0.f            ? "Two-Hand Throw off" :
                     time < hd.throwAgain                     ? "just tried: wait" :
                     twist < vr_foegrab_throw_twist.value      ? "turn it over faster" :
                      // clang-format on
                      "hands too slow");
        return;
    }
    hd.throwAgain                = time + gameSeconds(throwRetry);
    const glm::vec3  dir         = glm::normalize(glm::dot(hd.way, way) > 0.f ? hd.way : way);
    const glm::vec3& middle      = t.middle;
    const char*      sub         = "";
    const char*      wayName     = throwWayName(dir, middle, vec(player->v.origin), &sub);
    const bool       awayFromYou = sub[0] == 'a';
    const bool       dummy       = isTrainingDummy(m);
    const char*      name        = dummy ? "the training dummy" : PR_GetString(m->v.classname);
    if (awayFromYou && vr_foegrab_throw_away.value == 0.f)
    {
        if (debug() || dummy)
        {
            Con_Printf(
                "foegrab: both hands turn %s %.0f deg/s at %.2f m/s, away from you: no throw (a shove's: "
                "vr_foegrab_throw_away)\n",
                name,
                twist,
                speed);
        }
        throwNote(c, "away from you: a shove's");
        throwTry(c, m, false, "no: away (a shove's)", twist, speed, wayName);
        return;
    }
    const float yaw    = glm::degrees(za::atan2(dir.y, dir.x));
    const float result = throwDown(player, m, dir, t.spin, debug(), speed);
    if (debug() || dummy)
    {
        Con_Printf("foegrab: both hands turn %s (%d) %.0f deg/s at %.2f m/s, %s (yaw %.0f): %s\n",
                   name,
                   NUM_FOR_EDICT(m),
                   twist,
                   speed,
                   wayName,
                   yaw,
                   throwResult(result));
    }
    throwNote(c,
              result >= 1.f    ? "thrown"
              : result >= 0.f  ? "never thrown: its kind"
              : result >= -1.f ? "not hurt enough"
                               : "can't knock it down now");
    throwTry(c,
             m,
             result >= 1.f,
             result >= 2.f    ? "dummy: would throw"
             : result >= 1.f  ? va("THROWN %s", sub)
             : result >= 0.f  ? "no: its kind"
             : result >= -1.f ? "no: not hurt enough"
                              : "no: can't knock it down",
             twist,
             speed,
             wayName);
    if (result >= 1.f)
    {
        // The motion recorder's "judothrow" event: the two-hand throw's way (sub), the turn.
        qvr::motion::qcEvent("judothrow", sub, -1, twist, nullptr, m, va("%.0f deg/s at %.2f m/s, %s", twist, speed, wayName));
        // Held on (vr_foegrab_throw_hold): its ragdoll stays in the hands, softly (it falls, toppled, and the hands
        // steer and drag it); else let go.
        if (vr_foegrab_throw_hold.value == 0.f ||
            handOver(player, m, hd, vr_foegrab_throw_hold_strength.value, vr_foegrab_throw_hold_hertz.value, Why::Thrown) == 0)
        {
            for (int h = 0; h < 2; h++)
            {
                release(player, h, Why::Thrown, "thrown");
            }
        }
    }
}

// Where the palm held by `g` is now: on its spot as the body carries it (its drawn origin and yaw), moved by the
// animation's eased move of it (g.anim). With `dt` > 0 the ease steps on towards where the model as drawn has the spot
// now: a limb's swing is followed, a jump of a pose (or a triangle thrown about) glides, at most animMax from the body's.
bool spotNow(Hold& g, float dt, glm::vec3& palmAt)
{
    edict_t* m = EDICT_NUM(g.ent);
    if (g.pack)
    {
        // (On its worn backpack: the palm on the pack's surface as the pack sits on the posed body now.)
        glm::vec3 mid{0.f}, half{0.f};
        glm::mat3 axes{1.f};
        if (!box3d::wornPackBox(m, mid, axes, half))
        {
            return false;
        }
        palmAt = mid + axes * g.packLocal;
        return true;
    }
    glm::vec3 origin{0.f};
    glm::mat3 body{1.f};
    if (!bodyFrame(m, origin, body))
    {
        return false;
    }
    const glm::vec3 rigid = origin + body * g.local;
    glm::vec3       point{0.f};
    glm::mat3       axes{1.f};
    if (dt > 0.f && hitmodel::anchorFrame(m, g.tri, g.u, g.v, point, axes))
    {
        g.anim += (point - rigid - g.anim) * (1.f - za::exp(-dt / animTime));
        const float most = animMaxCm * cm();
        if (glm::length(g.anim) > most)
        {
            g.anim *= most / glm::length(g.anim);
        }
    }
    palmAt = rigid + g.anim + body * g.palmOff;
    return true;
}
} // namespace

// `m` moved flat towards `to` as a monster steps (the engine's SV_movestep: up a step, down onto the floor, not off a
// ledge), linked; blocked, half the way. False: it couldn't move at all.
bool moveFlat(edict_t* m, const glm::vec3& to)
{
    glm::vec3 d = to - vec(m->v.origin);
    d.z         = 0.f;
    for (int tries = 0; tries < 2; tries++, d *= 0.5f)
    {
        vec3_t move;
        setVec(move, d);
        if (SV_movestep(m, move, true))
        {
            return true;
        }
    }
    if (debug(3))
    {
        Con_Printf("foegrab: %s (%d) can't move %.2f units\n",
                   PR_GetString(m->v.classname),
                   NUM_FOR_EDICT(m),
                   2.f * glm::length(d));
    }
    return false;
}

namespace
{
[[nodiscard]] bool enabledFor(edict_t* ent, const VrMove* move)
{
    return vr_foegrab.value != 0.f && bindings().isVrProgs && move && (move->buttons & protocol::QVR_BUTTON_HANDSTRACKED) &&
           static_cast<int>(ent->v.movetype) == MOVETYPE_WALK && ent->v.health > 0.f;
}
} // namespace

} // namespace foegrab::detail

bool qvr::foegrab::shoveTopple(edict_t* m, const glm::vec3& dir, float strength, bool ledge, float reach)
{
    glm::vec3 level{dir.x, dir.y, 0.f};
    if (!m || glm::length(level) < 1e-3f)
    {
        return false;
    }
    level                 = glm::normalize(level);
    const float         k = za::clamp(strength, 0.f, 3.f);
    box3d::RagdollShove p;
    p.ledge   = ledge;
    p.maxSpin = glm::radians(za::clamp(vr_knockdown_shove_max_spin.value, 10.f, 2000.f));
    p.angle   = glm::radians(za::clamp(vr_knockdown_shove_topple_angle.value, 0.f, 180.f));
    if (ledge)
    {
        p.topple = glm::radians(za::clamp(vr_knockdown_shove_ledge_topple.value, 0.f, 2000.f)) * k;
        p.keep   = za::clamp(vr_knockdown_shove_ledge_push.value, 0.f, 3.f);
        p.over   = za::clamp(vr_knockdown_shove_ledge_over.value, 0.f, 1.f);
        p.reach  = za::max(reach, 0.f);
    }
    else
    {
        p.travel = za::max(reach, 0.f) * za::clamp(vr_knockdown_shove_travel.value, 0.f, 3.f);
        p.time   = za::clamp(vr_knockdown_shove_topple_time.value, 0.05f, 3.f);
        p.lag    = za::clamp(vr_knockdown_shove_feet_lag.value, 0.f, 1.f);
    }
    const bool driven = box3d::ragdollShove(m, level, p);
    if ((vr_knockdown_debug.value != 0.f || debug()) && startTrace(m, level, "shove", nullptr))
    {
        Con_Printf("shove trace: %s (%d) %s%s towards yaw %.0f, strength %.2f, a standing one's shove %.0f units\n",
                   PR_GetString(m->v.classname),
                   throwTrace.ent,
                   driven ? "driven" : "not driven (no ragdoll)",
                   ledge ? " over a ledge" : "",
                   glm::degrees(za::atan2(level.y, level.x)),
                   k,
                   reach);
    }
    return driven;
}

bool qvr::foegrab::humanoid(edict_t* m)
{
    return groupTakes(m, mgroups::Param::Sweep);
}

float qvr::foegrab::monsterMass(edict_t* player, edict_t* m)
{
    return foegrabCallQc(bindings().foegrab.MonsterMass, player, m, 0.f, 0.f, 80.f);
}

float qvr::foegrab::sweepDown(edict_t* player, edict_t* m, const glm::vec3& sweep, float topple, float feet, float damage)
{
    glm::vec3 level{sweep.x, sweep.y, 0.f};
    if (!m || glm::length(level) < 1e-3f)
    {
        return -2.f;
    }
    level                  = alignToFacing(m, glm::normalize(level));
    const glm::vec3 fall   = -level; // (its feet go with the sweep: its top over the other way)
    const float     result = foegrabCallQc(bindings().foegrab.LegSweepDown,
                                           player,
                                           m,
                                           glm::degrees(za::atan2(fall.y, fall.x)),
                                           damage,
                                           -2.f);
    if (result != 1.f)
    {
        return result;
    }
    if (topple > 0.f)
    {
        (void)box3d::ragdollTopple(m, fall, topple, 0.f, feet);
    }
    // Its arms brace as it goes (the throw's fall, no hands on it), and the thing that swept it passes through its legs
    // a moment (not caught on the gun as they go).
    const glm::vec3 lo = vec(m->v.absmin), hi = vec(m->v.absmax);
    const glm::vec3 side = glm::cross(glm::vec3{0.f, 0.f, 1.f}, fall) * (0.3f * (hi.x - lo.x));
    const glm::vec3 chest{(lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f, lo.z + 0.7f * (hi.z - lo.z)};
    const glm::vec3 palms[2]{chest + side, chest - side};
    // Falling backward its legs keep their stance a moment (vr_legsweep_legs): limp at once, its knees folded under it
    // as it sat down and its feet slid back to its pelvis. (Forward, its knees can't fold; sideways, stiff legs in its
    // staggered stance turned it.)
    const float yaw      = glm::radians(m->v.angles[1]);
    const bool  backward = glm::dot(fall, glm::vec3{za::cos(yaw), za::sin(yaw), 0.f}) < -0.5f;
    (void)box3d::ragdollThrown(m, fall, palms, 2, backward ? za::clamp(vr_legsweep_legs.value, 0.f, 3.f) : 0.f);
    (void)box3d::ragdollGrace(m, NUM_FOR_EDICT(player), 0.4f);
    return result;
}

extern "C" void VR_FoeGrabPreThink(edict_t* ent)
{
    VR_ProfileBegin("foegrab");
    qvr::foegrab::preThink(ent);
    VR_ProfileEnd();
}

void qvr::foegrab::reset()
{
    for (Holder& h : holders)
    {
        h = Holder{};
    }
    numFoes      = 0;
    numShoveOffs = 0;
    walkTest     = WalkTest{};
    throwTrace   = ThrowTrace{};
    neckDiag     = NeckDiag{};
    grabDiag     = GrabDiag{};
    // A game saved while hands held: its monsters held and players holding no more.
    if (sv.active && qcvm == &sv.qcvm && bindings().isVrProgs)
    {
        qvr::progs::forEachEdict(1,
                                 [&](edict_t* e)
        {
            setFieldFloat(e, fields().vr_foegrab_hold, 0.f);
            setFieldFloat(e, fields().vr_foegrab_letgo, 0.f);
            setFieldFloat(e, fields().vr_foegrab_hands, 0.f);
        });
    }
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the holders (a saved game's held monsters let go).
qvr::mem::Reset serverWorldReset{"foegrab", qvr::mem::ResetEvent::ServerWorld, qvr::mem::ResetPhase::State, &qvr::foegrab::reset};
// The weapon `e` in a living enemy's hands as drawn now (its hull, `out`). False: `e` is none.
[[nodiscard]] bool weaponInHands(edict_t* e, disarmhull::Placed& out)
{
    return !e->free && entclass::is(e, entclass::Kind::AgWeapon) && e->v.owner &&
           PROG_TO_EDICT(e->v.owner)->v.health > 0.f && disarmhull::weapon(e, out) && out.hull;
}
} // namespace

float qvr::foegrab::flatReach(edict_t* player, int hand, const glm::vec3& from, const glm::vec3& to, float most, edict_t*& foe, bool weapons)
{
    Holder*         hd    = holderOf(player);
    constexpr float thick = 1.f; // units round the line
    float           best  = -1.f;
    hitmodel::Hit   at;
    foe = nullptr;
    if (!hd || vr_foegrab.value == 0.f)
    {
        return best;
    }
    for (int num = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); num > 0;
         num     = edictindex::nextFlagged(num, FL_MONSTER))
    {
        edict_t*      m = EDICT_NUM(num);
        hitmodel::Hit hit;
        if (canHold(m) && glm::distance(vec(m->v.origin), from) < searchReach * 2.f &&
            hitmodel::segment(m, from, to, thick, best < 0.f ? most : best, hitmodel::Class::Melee, hit) && hit.tri >= 0)
        {
            best = hit.t;
            at   = hit;
            foe  = m;
        }
    }
    glm::vec3 onWeapon{0.f};
    if (weapons)
    {
        progs::forEachEdict(svs.maxclients + 1,
                            [&](edict_t* e)
        {
            disarmhull::Placed w;
            float              along = 0.f;
            if (weaponInHands(e, w) && disarmhull::gap(w, from, to, 0.f, &along) <= 0.f &&
                along <= (best < 0.f ? most : best))
            {
                best     = along;
                foe      = e;
                at.tri   = -1;
                onWeapon = glm::transpose(w.axes) * (from + (to - from) * along - w.origin);
            }
        });
    }
    if (foe && hand >= 0 && hand < 2)
    {
        hd->reachOn[hand]  = onWeapon;
        hd->reachEnt[hand] = NUM_FOR_EDICT(foe);
        hd->reachTri[hand] = at.tri;
        hd->reachU[hand]   = at.u;
        hd->reachV[hand]   = at.v;
    }
    return best;
}

bool qvr::foegrab::flatSpot(edict_t* player, int hand, glm::vec3& at)
{
    const Holder* hd = holderOf(player);
    glm::mat3     axes{1.f};
    if (!hd || hd->reachEnt[hand] <= 0)
    {
        return false;
    }
    edict_t* m = EDICT_NUM(hd->reachEnt[hand]);
    if (hd->reachTri[hand] < 0)
    {
        disarmhull::Placed w;
        const bool         there = weaponInHands(m, w);
        at                       = there ? w.origin + w.axes * hd->reachOn[hand] : at;
        return there;
    }
    return canHold(m) && hitmodel::anchorFrame(m, hd->reachTri[hand], hd->reachU[hand], hd->reachV[hand], at, axes);
}

void qvr::foegrab::flatGrip(edict_t* player, int hand)
{
    if (Holder* hd = holderOf(player))
    {
        hd->gripKnown[hand] = flatSpot(player, hand, hd->gripSpot[hand]);
        hd->reachEnt[hand]  = 0;
        hd->owned[hand]     = false;
        hd->openUntil[hand] = -1.0;
        hd->pressedAt[hand] = qcvm->time;
    }
}

bool qvr::foegrab::flatHolds(edict_t* player, int hand)
{
    const Holder* hd = holderOf(player);
    return hd && (hd->holds[hand].active || (hd->pressedAt[hand] >= 0.0 && qcvm->time - hd->pressedAt[hand] <= lateGrab));
}

bool qvr::foegrab::flatLetGo(edict_t* player, int hand)
{
    constexpr double open = 0.1; // s
    Holder*          hd   = holderOf(player);
    if (!hd)
    {
        return false;
    }
    hd->reachEnt[hand]  = 0;
    hd->pressedAt[hand] = -1.0;
    hd->openUntil[hand] = qcvm->time + open;
    return hd->holds[hand].active;
}

void qvr::foegrab::preThink(edict_t* ent)
{
    Holder* hp = holderOf(ent);
    if (!hp)
    {
        return;
    }
    Holder&      hd   = *hp;
    const double time = qcvm->time;
    if (hd.lastTime < 0.0 || za::abs(time - hd.lastTime) > 1.0) // a new map, a loaded game
    {
        hd = Holder{};
    }
    hd.lastTime = time;

    const VrMove* move    = server::clientMove(ent);
    const bool    enabled = enabledFor(ent, move);
    const int     vrbits  = fields().vrbits0;
    int           bits = vrbits >= 0 ? static_cast<int>(fieldFloat(ent, vrbits)) : 0; // (the climb's holds already in)
    for (int h = 0; h < 2; h++)
    {
        // (A flat hand's grip is always closed: H presses it, flatGrip, and opens it, flatLetGo.)
        const bool flat    = move && (move->vrBits0 & protocol::moveFlatplayBit);
        const bool opened  = flat && time < hd.openUntil[h];
        const bool pressed = move && (move->vrBits0 & grabBit[h]) && !opened;
        if (opened)
        {
            bits &= ~grabBit[h];
        }
        if (pressed && !hd.pressedLast[h] && !flat)
        {
            hd.pressedAt[h] = time;
            if (debug() && (!enabled || !climb::handFree(ent, h)))
            {
                Con_Printf("foegrab: %s hand grips: %s\n",
                           handName(h),
                           vr_foegrab.value == 0.f                                ? "off"
                           : !(move->buttons & protocol::QVR_BUTTON_HANDSTRACKED) ? "hands not tracked"
                           : !enabled ? "the player can't (dead, noclip, other progs)"
                                      : "the hand isn't free");
            }
        }
        if (!pressed)
        {
            hd.pressedAt[h] = -1.0;
        }
        hd.pressedLast[h] = pressed;
        hd.ownedLast[h]   = hd.owned[h];
        if (!pressed)
        {
            hd.owned[h] = false;
        }
        const bool climbing = (bits & climbingBit[h]) != 0;

        Hold& g = hd.holds[h];
        if (g.active)
        {
            if (!pressed)
            {
                release(ent, h, Why::Released, "the grip let go");
            }
            else if (!enabled)
            {
                release(ent, h, Why::Lost, "off (or the player can't)");
            }
            else if (climbing || !climb::handFree(ent, h, false))
            {
                release(ent, h, Why::Lost, "the hand holds something else");
            }
            else if (!canHold(EDICT_NUM(g.ent), g.modelindex))
            {
                release(ent, h, Why::Lost, "the enemy can't be held now");
            }
            else if (g.pack && !wearsPack(EDICT_NUM(g.ent)))
            {
                release(ent, h, Why::Lost, "its backpack is off");
            }
        }
        if (!enabled || !pressed || g.active || hd.owned[h] || climbing || hd.pressedAt[h] < 0.0 ||
            time - hd.pressedAt[h] > lateGrab || !climb::handFree(ent, h) || holdsStuckBlade(ent, h))
        {
            continue;
        }
        if (tryTake(ent, hd, h, *move))
        {
            hd.owned[h]  = true;
            edict_t* foe = EDICT_NUM(hd.holds[h].ent);
            if (!limbGrab(ent, hd, h, foe)) // (handed over: the grip the QC's again)
            {
                manhandle(ent, hd, h, foe);
            }
        }
        else
        {
            (void)limbJoin(ent, hd, h);
        }
    }

    // The QC: the holding hands' grips hidden; which hands hold.
    if (vrbits >= 0)
    {
        int handBits = 0;
        for (int h = 0; h < 2; h++)
        {
            if (hd.owned[h])
            {
                bits &= ~grabBit[h];
            }
            if (hd.owned[h] || hd.ownedLast[h])
            {
                bits &= ~prevGrabBit[h];
            }
            handBits |= hd.holds[h].active ? (1 << h) : 0;
        }
        fieldFloat(ent, vrbits) = static_cast<float>(bits);
        setFieldFloat(ent, fields().vr_foegrab_hands, static_cast<float>(handBits)); // bit 1 the off hand, 2 the main
    }
}

namespace foegrab::detail
{
namespace
{
// serverFrame's phases: holds that can't go on let go.
void releaseBroken(int players)
{
    for (int c = 0; c < players; c++)
    {
        edict_t* player = EDICT_NUM(c + 1);
        for (int h = 0; h < 2; h++)
        {
            const Hold& g = holders[c].holds[h];
            if (!g.active)
            {
                continue;
            }
            edict_t* m = EDICT_NUM(g.ent);
            if (!svs.clients[c].active)
            {
                release(player, h, Why::Lost, "its holder left the game"); // (no preThink of his lets go of it)
            }
            else if (!canHold(m, g.modelindex))
            {
                release(player, h, Why::Lost, "the enemy can't be held now");
            }
            else if (fieldFloatOr(m, fields().vr_foegrab_letgo, 0.f) != 0.f)
            {
                release(player, h, Why::BrokeFree, "it broke free");
            }
        }
    }
}

// A held foe carried along by its holder's slide from a shove.
void shoveCarry(const Foe& foe, int players, float hold, float follow, glm::vec3& target)
{
    glm::vec3 carry{0.f};
    int       carriers = 0;
    for (int c = 0; c < players; c++)
    {
        edict_t* p = EDICT_NUM(c + 1);
        if (!holders[c].originKnown || fieldFloatOr(p, fields().vr_eshove_speed, 0.f) <= 0.f)
        {
            continue;
        }
        for (int h = 0; h < 2; h++)
        {
            if (holders[c].holds[h].active && holders[c].holds[h].ent == foe.ent)
            {
                carry += vec(p->v.origin) - holders[c].lastOrigin;
                carriers++;
                break;
            }
        }
    }
    if (carriers > 0)
    {
        carry.z = 0.f;
        target += carry / static_cast<float>(carriers) * hold * (1.f - follow); // (the hands' follow below carries the rest)
    }
}

// The hands that drag it, each printed as that changes.
void markDragging(const Foe& foe, edict_t* m, int players, bool (&dragging)[MAX_SCOREBOARD][2])
{
    for (int c = 0; c < players; c++)
    {
        for (int h = 0; h < 2; h++)
        {
            Hold& g = holders[c].holds[h];
            if (!g.active || g.ent != foe.ent)
            {
                continue;
            }
            const char* where  = "";
            dragging[c][h]     = oneHandDrags(c, h, m, &where);
            const int whereNow = dragging[c][h] ? 1 : 0;
            if (debug() && whereNow != g.dragWhere)
            {
                Con_Printf("foegrab: the %s hand holds %s (%d) by %s: %s\n",
                           handName(h),
                           PR_GetString(m->v.classname),
                           foe.ent,
                           where,
                           dragging[c][h] ? "drags it" : "doesn't drag it");
            }
            g.dragWhere = whereNow;
        }
    }
}

// It follows its dragging hands' own move.
void followHands(const Foe& foe,
                 int        players,
                 float      hold,
                 float      follow,
                 float      dt,
                 const bool (&dragging)[MAX_SCOREBOARD][2],
                 glm::vec3& target)
{
    glm::vec3 handMove{0.f};
    int       moving = 0;
    for (int c = 0; c < players && follow > 0.f; c++)
    {
        const VrMove* move = server::clientMove(EDICT_NUM(c + 1));
        for (int h = 0; h < 2 && move; h++)
        {
            const Hold& g = holders[c].holds[h];
            if (!g.active || g.ent != foe.ent || qcvm->time - g.since < 1e-6 || !dragging[c][h])
            {
                continue;
            }
            glm::vec3 d = palmOf(EDICT_NUM(c + 1), *move, h) - g.lastPalm;
            d.z         = 0.f;
            if (glm::length(d) < teleportStep)
            {
                handMove += d;
                moving++;
            }
        }
    }
    if (moving > 0)
    {
        glm::vec3   step = handMove / static_cast<float>(moving) * (follow * hold);
        const float most = followMaxSpeed * gestureQuick() * dt;
        if (glm::length(step) > most)
        {
            step *= most / glm::length(step);
        }
        target += step;
    }
}

// The hands pull their spots to them.
void pullToHands(const Foe&       foe,
                 int              players,
                 float            hold,
                 float            dt,
                 const glm::vec3& cur,
                 const bool (&dragging)[MAX_SCOREBOARD][2],
                 glm::vec3& target,
                 glm::vec3& pull)
{
    int pulling = 0;
    for (int c = 0; c < players; c++)
    {
        const VrMove* move = server::clientMove(EDICT_NUM(c + 1));
        for (int h = 0; h < 2 && move; h++)
        {
            const Hold& g = holders[c].holds[h];
            glm::vec3   at{0.f};
            if (!g.active || g.ent != foe.ent || !dragging[c][h] || !spotNow(holders[c].holds[h], 0.f, at))
            {
                continue;
            }
            at += target - cur; // (where the slowing puts it)
            const glm::vec3 toPalm   = palmOf(EDICT_NUM(c + 1), *move, h) - at;
            const float     fromSpot = glm::length(toPalm);
            pull += fromSpot > g.slack ? toPalm * ((fromSpot - g.slack) / fromSpot) : glm::vec3{0.f};
            pulling++;
        }
    }
    if (pulling > 0)
    {
        pull /= static_cast<float>(pulling);
        pull.z           = 0.f;
        glm::vec3   step = pull * (1.f - za::exp(-za::max(0.f, vr_foegrab_drag.value) * hold * gestureQuick() * dt));
        const float most = za::max(0.f, vr_foegrab_drag_speed.value) * gestureQuick() * dt;
        if (glm::length(step) > most)
        {
            step *= most / glm::length(step);
        }
        target += step;
    }
}

// The holders' places and palms remembered for the next frame.
void rememberPalms(int players)
{
    for (int c = 0; c < players; c++)
    {
        edict_t* player        = EDICT_NUM(c + 1);
        holders[c].lastOrigin  = vec(player->v.origin);
        holders[c].originKnown = true;
        const VrMove* move     = server::clientMove(player);
        for (int h = 0; h < 2 && move; h++)
        {
            if (holders[c].holds[h].active)
            {
                holders[c].holds[h].lastPalm = palmOf(player, *move, h);
            }
        }
    }
}

// The hands on a held foe's worn backpack: the mean of the points they hold and of their palms, flat.
struct PackGrip
{
    int hands{0};
    glm::vec2 spot{0.f}; // where the poses last had it (Hold::palmAt): the foe where it was at the end of the last frame
    glm::vec2 palm{0.f};
};

[[nodiscard]] PackGrip packGripOn(const Foe& foe, int players)
{
    PackGrip grip;
    for (int c = 0; c < players; c++)
    {
        edict_t*      player = EDICT_NUM(c + 1);
        const VrMove* move   = server::clientMove(player);
        for (int h = 0; h < 2 && move; h++)
        {
            const Hold& g = holders[c].holds[h];
            if (g.active && g.pack && g.ent == foe.ent)
            {
                grip.spot += glm::vec2{g.palmAt};
                grip.palm += glm::vec2{palmOf(player, *move, h)};
                grip.hands++;
            }
        }
    }
    if (grip.hands > 0)
    {
        grip.spot /= static_cast<float>(grip.hands);
        grip.palm /= static_cast<float>(grip.hands);
    }
    return grip;
}

// serverFrame's phases: one held foe's frame: its hold, slowed, carried, dragged and pulled by the hands that
// hold it. False: no hand holds it now (dropped from the list).
bool foeStep(Foe& foe, int players, float dt)
{
    edict_t* m = foe.ent < qcvm->num_edicts ? EDICT_NUM(foe.ent) : nullptr;
    // Its hold: every hand's on it together.
    float free  = 1.f;
    int   hands = 0;
    for (int c = 0; c < players; c++)
    {
        for (int h = 0; h < 2; h++)
        {
            const Hold& g = holders[c].holds[h];
            if (g.active && g.ent == foe.ent)
            {
                free *= 1.f - g.strength;
                hands++;
            }
        }
    }
    if (m && !m->free)
    {
        setFieldFloat(m, fields().vr_foegrab_letgo, 0.f);
    }
    if (hands == 0 || !m || m->free)
    {
        if (m && !m->free)
        {
            setFieldFloat(m, fields().vr_foegrab_hold, 0.f);
        }
        return false;
    }
    const float hold = 1.f - free;
    setFieldFloat(m, fields().vr_foegrab_hold, hold);
    if (isTrainingDummy(m))
    {
        // The training dummy stands on its spot (QC vr_dummy_think puts it back there): held, never moved.
        foe.fresh   = false;
        foe.last    = vec(m->v.origin);
        foe.lastYaw = m->v.angles[1];
        return true;
    }

    const glm::vec3 cur     = vec(m->v.origin);
    const glm::vec3 last    = foe.fresh ? cur : foe.last;
    const float     lastYaw = foe.fresh ? m->v.angles[1] : foe.lastYaw;
    foe.fresh               = false;
    const glm::vec3 moved   = cur - last;
    if (glm::length(glm::vec2{moved}) > teleportStep)
    {
        for (int c = 0; c < players; c++)
        {
            for (int h = 0; h < 2; h++)
            {
                if (holders[c].holds[h].active && holders[c].holds[h].ent == foe.ent)
                {
                    release(EDICT_NUM(c + 1), h, Why::Lost, "it was moved away");
                }
            }
        }
        foe.last = cur;
        return true;
    }
    // Its own movement since the last frame, flat, cut by its hold.
    const float keep   = 1.f - za::clamp(vr_foegrab_slow.value, 0.f, 1.f) * hold;
    glm::vec3   target = last + glm::vec3{moved.x * keep, moved.y * keep, moved.z};
    // Held by its worn backpack, by hands stronger than it: it stands its ground. Its own step or turn that would take
    // the pack farther from them isn't taken (VR_WP_Tug reads the pack's way from the hand as the hand's pull: running
    // off or turning round, it lifted itself off its feet). One stronger than the hands (an ogre) walks on.
    const PackGrip grip     = packGripOn(foe, players);
    const bool     rooted   = grip.hands > 0 && hold > free;
    const auto     fromPalm = [&](const glm::vec2& at) { return glm::distance(at, grip.palm); };
    if (rooted && fromPalm(grip.spot + glm::vec2{target - last}) > fromPalm(grip.spot))
    {
        target.x = last.x;
        target.y = last.y;
    }
    // A player sliding from an enemy's shove (QC .vr_eshove_speed, a resisted one: vr_foegrab_shove 0) carries what he
    // holds along by the hold (the shove drags it with him rather than tearing it from his hand).
    const float follow = za::clamp(vr_foegrab_follow.value, 0.f, 1.f);
    shoveCarry(foe, players, hold, follow, target);
    // The hands that drag it (oneHandDrags: one alone by its torso or shoulders only), each printed as that changes.
    bool dragging[MAX_SCOREBOARD][2]{};
    markDragging(foe, m, players, dragging);
    // It follows its hands' own move since the last frame (flat; a step, a pull, the player walking off with it), by
    // vr_foegrab_follow times its hold: a grunt comes along, an ogre a little, a shambler hardly.
    followHands(foe, players, hold, follow, dt, dragging, target);
    // The hands pull their spots to them (flat): the mean of their stretches, eased by the hold.
    glm::vec3 pull{0.f};
    pullToHands(foe, players, hold, dt, cur, dragging, target, pull);
    if (glm::length(glm::vec2{target - cur}) > 0.01f)
    {
        (void)moveFlat(m, target);
    }
    if (debug(2))
    {
        Con_Printf("foegrab: %s (%d) hold %.2f: moved %.2f, kept %.2f, pulled %.2f units\n",
                   PR_GetString(m->v.classname),
                   foe.ent,
                   hold,
                   glm::length(glm::vec2{moved}),
                   glm::length(glm::vec2{vec(m->v.origin) - last}),
                   glm::length(pull));
    }
    // Its turning, cut as its movement (held, it can't turn round easily: the spot held stays nearer the hand).
    float turned = m->v.angles[1] - lastYaw;
    turned -= 360.f * za::round(turned / 360.f);
    if (za::abs(turned) < 90.f) // (more in a frame: set, not turned)
    {
        turned *= keep;
        const glm::vec2 arm = grip.spot - glm::vec2{last};
        const float     by  = glm::radians(turned);
        const glm::vec2 armTurned{arm.x * za::cos(by) - arm.y * za::sin(by), arm.x * za::sin(by) + arm.y * za::cos(by)};
        const glm::vec2 stands{vec(m->v.origin)};
        m->v.angles[1] = rooted && fromPalm(stands + armTurned) > fromPalm(stands + arm) ? lastYaw : lastYaw + turned;
    }
    foe.last    = vec(m->v.origin);
    foe.lastYaw = m->v.angles[1];
    return true;
}
} // namespace
} // namespace foegrab::detail

void qvr::foegrab::serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    VR_ProfileBegin("foegrab");
    const float dt = static_cast<float>(za::clamp(host_frametime, 0.0, 0.1));
    walkTestStep(dt);
    throwTraceStep();

    const int players = za::min(svs.maxclients, static_cast<int>(MAX_SCOREBOARD));
    // Holds that can't go on: the monster dead, knocked down, gone; one that broke free (the QC's .vr_foegrab_letgo).
    releaseBroken(players);

    for (int c = 0; c < players; c++)
    {
        twoHandCheck(c);
        ragdollNeckCheck(c);
        limbRipCheck(c, dt);
        carryStep(c, players);
    }
    shoveOffStep(players);
    neckDiagFrame();
    grabDiagFrame();

    for (int i = 0; i < numFoes;)
    {
        if (foeStep(foes[i], players, dt))
        {
            i++;
        }
        else
        {
            foes[i] = foes[--numFoes];
        }
    }
    rememberPalms(players);
    VR_ProfileEnd();
}

void qvr::foegrab::afterPoses()
{
    if (!sv.active)
    {
        return;
    }
    const float dt      = static_cast<float>(za::clamp(host_frametime, 0.0, 0.1));
    const float breakAt = za::max(0.f, vr_foegrab_break.value) * cm();
    const int   players = za::min(svs.maxclients, static_cast<int>(MAX_SCOREBOARD));
    for (int c = 0; c < players; c++)
    {
        edict_t*      player = EDICT_NUM(c + 1);
        const VrMove* move   = server::clientMove(player);
        for (int h = 0; h < 2; h++)
        {
            Hold& g = holders[c].holds[h];
            if (!g.active || !move)
            {
                continue;
            }
            glm::vec3 at{0.f};
            if (spotNow(g, dt, at))
            {
                g.palmAt = at;
            }
            // (A hand that took hold from inside its body: that far is no stretch, until it has come out to the spot.)
            const float fromSpot = glm::distance(palmOf(player, *move, h), g.palmAt);
            g.slack              = za::min(g.slack, fromSpot);
            g.stretch            = fromSpot - g.slack;
            if (debug(2))
            {
                edict_t*        m = EDICT_NUM(g.ent);
                const glm::vec3 p = palmOf(player, *move, h);
                Con_Printf(
                    "foegrab: %s hand on %s: stretch %.1f cm, its yaw %.0f, frame %.0f, origin (%.1f %.1f %.1f), "
                    "spot (%.1f %.1f %.1f), palm (%.1f %.1f %.1f)\n",
                    handName(h),
                    PR_GetString(m->v.classname),
                    g.stretch / cm(),
                    m->v.angles[1],
                    m->v.frame,
                    m->v.origin[0],
                    m->v.origin[1],
                    m->v.origin[2],
                    g.palmAt.x,
                    g.palmAt.y,
                    g.palmAt.z,
                    p.x,
                    p.y,
                    p.z);
            }
            // Past the break for a moment (a step up a stair, a lurch: the drag may bring it back), or far past it.
            g.overSince = g.stretch <= breakAt ? -1.0 : g.overSince < 0.0 ? qcvm->time : g.overSince;
            // (Never on a worn backpack: pulled, its wearer is lifted instead, the QC's tug reading the stretch:
            // VR_WP_Tug.) (Only very far off: a lift that can't happen now.)
            if ((!g.pack && g.overSince >= 0.0 &&
                 (qcvm->time - g.overSince >= gameSeconds(breakGrace) || g.stretch > breakAt * breakFar)) ||
                (g.pack && g.stretch > breakAt * packBreakFar))
            {
                release(player, h, Why::Pulled, "pulled too far from the spot");
            }
        }
    }
}

void qvr::foegrab::calcStats(edict_t* ent, int* statsi)
{
    using namespace protocol;
    const Holder* hd   = holderOf(ent);
    int           bits = 0;
    for (int h = 0; h < 2; h++)
    {
        const int first = h ? STAT_QVR_FOEGRABMAINX : STAT_QVR_FOEGRABOFFX;
        glm::vec3 at{0.f};
        if (hd && hd->holds[h].active)
        {
            bits |= 1 << h;
            at = hd->holds[h].palmAt;
        }
        else if (hd && !flatSpot(ent, h, at))
        {
            at = glm::vec3{0.f};
        }
        for (int i = 0; i < 3; i++)
        {
            statsi[first + i] = static_cast<int>(za::lround(at[i] * statScale));
        }
    }
    if (bits == 3 && hd->holds[0].ent > 0 && hd->holds[0].ent == hd->holds[1].ent)
        bits |= foeGrabSameEnemy;
    statsi[STAT_QVR_FOEGRAB] = bits;
}

float qvr::foegrab::packStretch(edict_t* player, int hand, edict_t* m)
{
    const Holder* hd = holderOf(player);
    if (!hd || !m || hand < 0 || hand > 1)
    {
        return -1.f;
    }
    const Hold& g = hd->holds[hand];
    return g.active && g.pack && g.ent == NUM_FOR_EDICT(m) ? g.stretch : -1.f;
}

float qvr::foegrab::packPalmGap(edict_t* player, int hand, edict_t* m)
{
    glm::vec3 mid{0.f}, half{0.f};
    glm::mat3 axes{1.f};
    if (packStretch(player, hand, m) < 0.f || !box3d::wornPackBox(m, mid, axes, half))
    {
        return -1.f;
    }
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): packStretch >= 0: hand is 0..1
    const glm::vec3 local = glm::abs(glm::transpose(axes) * (holderOf(player)->holds[hand].palmAt - mid)) - half;
    return glm::length(glm::max(local, glm::vec3{0.f})) / cm();
}

int qvr::foegrab::packLift(edict_t* player, edict_t* m)
{
    Holder* hp = holderOf(player);
    if (!hp || !m || m->free || m->v.health <= 0.f || hp->carry != Carry::None || !bindings().isVrProgs)
    {
        return 0;
    }
    Holder&     hd       = *hp;
    const int   c        = NUM_FOR_EDICT(player) - 1;
    const int   e        = NUM_FOR_EDICT(m);
    const float hold     = za::clamp(vr_foegrab_lift_time.value, 0.1f, 60.f);
    const bool  standing = (hd.holds[0].active && hd.holds[0].pack && hd.holds[0].ent == e) ||
                           (hd.holds[1].active && hd.holds[1].pack && hd.holds[1].ent == e);
    int         hands    = 0;
    if (standing)
    {
        // (Knocked down as a lift knocks it, its get-up held off; the pack holds become ragdoll holds on the pack.)
        const float result = foegrabCallQc(bindings().foegrab.Lift,
                                           player,
                                           m,
                                           za::clamp(vr_foegrab_lift_up.value, 0.f, 1000.f),
                                           hold + 1.f,
                                           0.f);
        if (result != 1.f)
        {
            return 0; // (it can't be knocked down now, or the training dummy: it stands, the tug goes on)
        }
        hands = handOver(player, m, hd, vr_foegrab_lift_strength.value, liftHertz, Why::Lifted, true);
        if (hands == 0)
        {
            for (int h = 0; h < 2; h++)
            {
                release(player, h, Why::Lifted, "lifted by its pack, nothing to hold on to");
            }
            return 0;
        }
        (void)climb::grunt(player, vr_foegrab_throw_grunt_sound.value, vr_foegrab_throw_grunt.value);
    }
    else
    {
        // (A ragdoll held by the pack by his hands already: the QC's ragdoll holds go on, now a lift's.)
        hands = carryingHands(c, m);
        if (hands == 0)
        {
            return 0;
        }
        transition(c, Carry::Lifted, Why::Lifted, m);
    }
    if (debug() || vr_worn_backpack_debug.value)
    {
        Con_Printf("foegrab: %s (%d) lifted by its backpack (%s) by %d hand%s, %s, breaks free in %.1f s\n",
                   PR_GetString(m->v.classname),
                   e,
                   standing ? "standing" : "a ragdoll",
                   hands,
                   hands == 1 ? "" : "s",
                   hd.flailing ? "flailing" : "not flailing",
                   hold);
    }
    return hands;
}

bool qvr::foegrab::holds(const edict_t* player, const edict_t* m)
{
    const Holder* hd = holderOf(const_cast<edict_t*>(player));
    if (!hd || !m)
    {
        return false;
    }
    const int e = NUM_FOR_EDICT(const_cast<edict_t*>(m));
    return (hd->holds[0].active && hd->holds[0].ent == e) || (hd->holds[1].active && hd->holds[1].ent == e);
}

int qvr::foegrab::heldBy(const edict_t* player, int hand)
{
    const Holder* hd = player && hand >= 0 && hand <= 1 ? holderOf(const_cast<edict_t*>(player)) : nullptr;
    return hd && hd->holds[hand].active ? hd->holds[hand].ent : 0;
}

bool qvr::foegrab::headZoneCentre(edict_t* m, glm::vec3& centre)
{
    glm::vec3      joint{0.f};
    const HeadZone z = box3d::isRagdoll(NUM_FOR_EDICT(m)) ? ragdollZoneOf(m, joint) : headZoneOf(m);
    centre           = z.centre;
    return z.valid;
}
