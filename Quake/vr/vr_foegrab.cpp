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
#include "vr_shared_world.hpp"
#include "vr_mem.hpp"
#include "vr_modelcollide_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_physics.hpp"
#include "vr_ragactive.hpp"
#include "vr_geom.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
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
constexpr int    climbingBit[2] = {1 << 15, 1 << 16}; // QVR_VRBITS0_*HAND_CLIMBING (vr_climb.cpp, this frame)
constexpr double lateGrab       = 0.2; // s: a grip pressed this long before the fist touches the enemy still takes hold
constexpr float palmRadiusCm = 3.5f; // the palm's sphere (alone where the fist isn't known: another player's, a dedicated server)
constexpr float  maxInsideCm = 25.f; // a fist's sphere at most this deep in the model holds (at the surface nearest it)
constexpr float  searchReach = 96.f; // units a model is found out of its box (hitmodel's VR_HITMODEL_REACH)
constexpr double neckRetry   = 0.5;
constexpr float  softReach   = 16.f;  // units: a hand holds on to the ragdoll's limb nearest it within this (handOver)
constexpr float  softStuck   = 72.f;  // units: and lets go of it when the limb lags this far off for half a second
constexpr float  carryGrace  = 0.3f;  // s: a ragdoll held on passes through the hands (box3d::ragdollGrace, kept up)
constexpr float  neckMinArm  = 0.04f; // m: hands nearer together count as this far apart (the twist's measure)
constexpr float  strokeSlack = 6.f;   // units: and more while a twist is under way (it sweeps the palms round)
constexpr double neckSampleStep = 0.008; // s: samples at most this often

// A single balance solver and break-free clock per body, independent of how
// many players or hands hold it. The physical grips themselves live in Box3D.
struct LimbCarry
{
    EntRef foe;
    int    owner{0}; // client slot, for aiming the shove
    double carriedSince{0.0};
    double breakAt{0.0};
    bool   shoveLeant{false};
};
constexpr int maxFoes = 2 * MAX_SCOREBOARD;
struct LimbCarries
{
    LimbCarry bodies[maxFoes];
    int       count{0};
};
qvr::seat::SharedWorld<LimbCarries, qvr::seat::Replication::Authoritative> carries{"enemy grips"};

LimbCarry* carryOf(edict_t* m)
{
    auto& grips = carries.get();
    for (int i = 0; i < grips.count; ++i)
        if (grips.bodies[i].foe.get() == m)
            return &grips.bodies[i];
    return nullptr;
}

// Shove and leg sweep diagnostics.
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

// Measure neck twists and limb pulls in real time, including in slow motion.
[[nodiscard]] double gameSeconds(double real)
{
    return real * static_cast<double>(timescale::current());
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

// Use the hand's tracked velocity before in-game speed limits.
[[nodiscard]] glm::vec3 gestureVel(const VrMove& move, int h)
{
    return realVel(move.hands[h].ownVel);
}

namespace
{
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
// A first grip needs a living monster with a supported rig. Existing ragdolls
// are handled by the physics grab path.
[[nodiscard]] bool canHold(edict_t* m)
{
    if (!m || m->free || m->v.health <= 0.f || m->v.takedamage == 0.f || isTrainingDummy(m))
        return false;
    const int solid = static_cast<int>(m->v.solid);
    const int flags = static_cast<int>(m->v.flags);
    return (solid == SOLID_SLIDEBOX || solid == SOLID_BBOX) && (flags & FL_MONSTER) && hitmodel::target(m) &&
           mgroups::on(m, mgroups::Param::RagGrab) && box3d::ragdollCanLimbGrab(m);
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
[[nodiscard]] Search search(const za::Vector<glm::vec4>& fist, const glm::vec3& lo, const glm::vec3& hi, float lenient, int target)
{
    const float maxInside = maxInsideCm * cm();
    Search      r;
    for (int num = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); num > 0;
         num     = edictindex::nextFlagged(num, FL_MONSTER))
    {
        if (target && target != num)
            continue;
        edict_t* m     = EDICT_NUM(num);
        bool     close = true;
        for (int k = 0; k < 3; k++)
        {
            close = close && lo[k] <= m->v.absmax[k] + searchReach && hi[k] >= m->v.absmin[k] - searchReach;
        }
        if (!close || !canHold(m))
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
        if (!wearsPack(m) || glm::distance(vec(m->v.origin), lo) > searchReach * 2.f || !canHold(m) ||
            !box3d::wornPackBox(m, mid, axes, half))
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

bool limbGrab(edict_t* player, int h, edict_t* m, bool pack);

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
    glm::vec3       through{0.f};
    const auto      contact  = modelcollide::contactFor(player, h);
    const int       intoBody = contact.entity;
    constexpr float heldOff  = 16.f; // units: a flat hand no further than this off the spot it closed on takes it there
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
    const int    target      = (move.vrBits0 & protocol::moveFlatplayBit) ? hd.pairEnt : 0;
    const Search found       = search(fist, lo, hi, lenient, target);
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
    if (const PackFound pack = packSearch(fist, lo, hi, 0.f); pack.m && (!target || target == NUM_FOR_EDICT(pack.m)))
    {

        return limbGrab(player, h, pack.m, true);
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
        inside = search(fist, lo - through, hi - through, lenient, target);
        if (inside.best != EDICT_NUM(intoBody))
        {
            inside = Search{};
        }
    }
    const Search& chosen = inside.best ? inside : found;

    if (!chosen.best)
        return false;
    return limbGrab(player, h, chosen.best, false);
}
} // namespace

bool groupTakes(edict_t* m, mgroups::Param p)
{
    return m && (isTrainingDummy(m) || mgroups::on(m, p));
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

// The initial grip, joining with the other hand and taking a pack use the
// same spring. A pack anchors to its actual surface on the chest body.
bool closeGrip(edict_t* player, edict_t* m, int h, float force, float hertz, bool pack)
{
    if (!box3d::ragdollHoldSoft(m, player, h, softReach, force, hertz, softStuck, pack))
        return false;
    if (foegrabCallQc(bindings().foegrab.HandOver, player, m, static_cast<float>(h), 0.f, 0.f) < 1.f)
    {
        box3d::ragdollRelease(player, h, glm::vec3{0.f});
        return false;
    }
    return true;
}

bool limbGrab(edict_t* player, int h, edict_t* m, bool pack)
{
    auto& grips = carries.get();
    if (grips.count >= maxFoes || !bindings().foegrab.RagGrab || !bindings().foegrab.HandOver)
        return false;
    const int num = NUM_FOR_EDICT(m);
    // Wake a sleeping monster before it switches from walking to the ragdoll.
    (void)foegrabCallQc(bindings().foegrab.Taken, player, m, static_cast<float>(h), 0.f, 0.f);
    const LimbGroup lg = limbGroupOf(m);
    box3d::ragdollLimbTaking(m);
    const float began = foegrabCallQc(bindings().foegrab.RagGrab, player, m, static_cast<float>(h), lg.balance, 0.f);
    box3d::ragdollLimbTaking(nullptr);
    if (began < 1.f)
    {
        if (debug())
            Con_Printf("foegrab: limb grab: %s (%d) unavailable\n", PR_GetString(m->v.classname), num);
        return false;
    }
    const float share = za::clamp(vr_foegrab_raggrab_hold.value, 0.f, 10.f) / lg.weight;
    const float hertz = za::clamp(vr_foegrab_raggrab_hertz.value, 0.5f, 30.f);
    const float lean  = za::clamp(vr_foegrab_raggrab_lean.value * (0.4f + lg.balance), 0.2f, 1.f);

    if (!closeGrip(player, m, h, share * box3d::ragdollWeight(m), hertz, pack))
        return false; // no grip, so never pin its stagger to a hand
    (void)box3d::ragdollLimbGrab(m, share * box3d::ragdollWeight(m), hertz, lean);
    LimbCarry& hd = grips.bodies[grips.count++];
    hd            = LimbCarry{EntRef{m}, NUM_FOR_EDICT(player) - 1, qcvm->time};
    if (pack && (debug() || vr_worn_backpack_debug.value))
        Con_Printf("foegrab: %s hand takes hold of %s (%d)'s worn backpack\n", handName(h), PR_GetString(m->v.classname), num);
    hd.breakAt = qcvm->time + za::max(vr_foegrab_raggrab_free.value, 0.f) * lg.free;
    if (debug() || vr_knockdown_debug.value != 0.f)
    {
        Con_Printf(
            "foegrab: limb grab: %s (%d) taken by the %s hand: an active ragdoll held there (%.0f N a hand, "
            "balance %.2f, weight %.2fx)%s\n",
            PR_GetString(m->v.classname),
            num,
            handName(h),
            share * box3d::ragdollWeight(m),
            lg.balance,
            lg.weight,
            began >= 2.f ? ", free of its footing" : va(", breaks free in %.1f s", hd.breakAt - qcvm->time));
        float       hurt = 0.f, pain = 0.f;
        const float resist = limbResist(m, &hurt, &pain);
        Con_Printf("foegrab: limb grab: its resistance %.2f of its group's (health lost %.2f, pain %.2f)\n", resist, hurt, pain);
    }
    return true;
}

// A second grip can land on the newly created ragdoll in the same frame.
bool limbJoin(edict_t* player, int h, int target)
{
    box3d::RagdollHold other;
    if (!box3d::ragdollHold(NUM_FOR_EDICT(player), 1 - h, other) || other.tug || other.num <= 0 ||
        other.num >= qcvm->num_edicts)
        return false;
    edict_t* m = EDICT_NUM(other.num);
    if ((target && target != other.num) || !carryOf(m) || m->free || m->v.health <= 0.f ||
        box3d::ragdollHeld(player, h) == 1)
        return false;
    // A second grip normally joins the body immediately, before the game's hand touch.
    // Leave the weapon and its holding arm to the same tug as on a downed enemy.
    // Paired flat reaches have already tested the crosshair against the weapon.
    if (!target && fields().vr_ag_prop >= 0 && fieldInt(m, fields().vr_ag_prop))
    {
        const glm::vec3 at   = fieldVec(player, h == 0 ? fields().offhandpos : fields().handpos);
        const int       part = box3d::ragdollBone(other.num, at, za::max(vr_ragdoll_grab_reach.value, 0.f));
        if (physics::armedWeaponOver(m, player, h, part))
        {
            return false;
        }
    }
    const float share = za::clamp(vr_foegrab_raggrab_hold.value, 0.f, 10.f) / limbGroupOf(m).weight;
    const float hertz = za::clamp(vr_foegrab_raggrab_hertz.value, 0.5f, 30.f);

    const glm::vec3 at = fieldVec(player, h == 0 ? fields().offhandpos : fields().handpos);
    glm::vec3       mid, half;
    glm::mat3       axes;
    const bool      pack = wearsPack(m) && box3d::wornPackBox(m, mid, axes, half) &&
                           glm::length(glm::max(glm::abs(glm::transpose(axes) * (at - mid)) - half, glm::vec3{0.f})) <=
                               palmRadiusCm * cm();
    if (!closeGrip(player, m, h, share * box3d::ragdollWeight(m), hertz, pack))
        return false;
    if (debug() || vr_knockdown_debug.value != 0.f)
    {
        Con_Printf("foegrab: limb grab: the %s hand joins the hold on %s (%d): held on as a ragdoll by 2 hands\n",
                   handName(h),
                   PR_GetString(m->v.classname),
                   other.num);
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

// Only release hands on this enemy. Another grip on the same player may
// be holding an entirely different enemy, a weapon, or a ledge.
int breakLimbGrips(int players, edict_t* m, bool shoved)
{
    LimbCarry* carry = carryOf(m);
    if (!carry)
        return 0;
    int pushed = 0;
    for (int c = 0; c < players; ++c)
    {
        if (!carryingHands(c, m))
            continue;
        edict_t* player = EDICT_NUM(c + 1);
        for (int h = 0; h < 2; ++h)
        {
            box3d::RagdollHold grip;
            if (box3d::ragdollHold(c + 1, h, grip) && grip.num == NUM_FOR_EDICT(m) && !grip.tug)
                box3d::ragdollRelease(player, h, glm::vec3{0.f});
        }
        breakFreeEffects(player, m, shoved ? za::clamp(vr_foegrab_shove_push.value, 0.f, 3.f) : -1.f);
        ++pushed;
    }
    if (debug())
        Con_Printf("foegrab: %s (%d) breaks free after %.2f s held by a limb%s\n",
                   PR_GetString(m->v.classname),
                   NUM_FOR_EDICT(m),
                   qcvm->time - carry->carriedSince,
                   shoved ? ": it shoved you off" : "");
    limbRelease(m, shoved ? "it shoved you off" : "it broke free", shoved);
    carry->foe = EntRef{};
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
constexpr int maxShoveOffs = maxFoes;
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

void shoveOffCheck(LimbCarry& hd, edict_t* m)
{
    const int c = hd.owner;
    if (shoveOffOf(hd.foe.number()))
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
                   hd.foe.number(),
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
                hd.foe.number(),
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
            hd.foe.number(),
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

            const bool holds = carryingHands(c, m) > 0;
            held += holds;
            target = target || (holds && c + 1 == o.target);
        }
        // (Called off in its wind-up by a hard yank of a hand holding it.)
        const bool leant = s < o.t[0] && shoveOffYanked(m, st.hand);
        if (held == 0 || leant)
        {

            if (LimbCarry* carry = carryOf(m))
            {
                carry->breakAt    = time + shoveOffTime(m);
                carry->shoveLeant = true;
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

            if (carryingHands(c, m))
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

// Drive a body once, including when a second hand or a co-op player joins it.
// Changing the last remaining holder never resets the enemy's break-free time.
bool carryStep(LimbCarry& hd, int players)
{
    edict_t* m = hd.foe.get();
    if (!m || m->v.health <= 0.f)
        return false;
    int owner = -1;
    for (int c = 0; c < players; c++)
    {
        if (!carryingHands(c, m))
            continue;
        (void)box3d::ragdollGrace(m, c + 1, carryGrace);
        if (owner < 0 || c == hd.owner)
            owner = c;
    }
    if (owner < 0)
    {
        limbRelease(m, "let go");
        return false;
    }
    if (owner != hd.owner)
    {
        if (debug())
            Con_Printf("foegrab: limb grab %d passed from client %d to %d (%.2f s held)\n",
                       hd.foe.number(),
                       hd.owner + 1,
                       owner + 1,
                       qcvm->time - hd.carriedSince);
        hd.owner = owner;
    }
    if (vr_foegrab_shoveoff.value == 0.f && qcvm->time >= hd.breakAt)
    {
        (void)breakLimbGrips(players, m, false);
        return false;
    }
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
        shoveOffCheck(hd, m);
    }

    return true;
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

// Both hands have twisted the head far enough. The same grips remain on
// the body after the snap. The diagnostic command can also target a walking enemy.
void neckSnap(int c, edict_t* m, const NeckTwist& t, bool ragdoll)
{
    Holder&      hd     = holders[c];
    edict_t*     player = EDICT_NUM(c + 1);
    const double time   = qcvm->time;
    hd.neckAgain        = time + gameSeconds(neckRetry);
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
}

namespace
{
// Whether the hands' twist (neckStep) snaps the neck: turned vr_foegrab_necksnap_angle one way within the window, not
// just after a snap.
[[nodiscard]] bool neckSnapDue(const Holder& hd, const NeckTwist& t)
{
    return t.turned >= za::max(vr_foegrab_necksnap_angle.value, 1.f) && qcvm->time >= hd.neckAgain;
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
    if (vr_foegrab_necksnap.value == 0.f || !move || offOfs < 0 || mainOfs < 0)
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

namespace
{
[[nodiscard]] bool enabledFor(edict_t* ent, const VrMove* move)
{
    return vr_foegrab_ragdoll.value != 0.f && bindings().isVrProgs && move &&
           (move->buttons & protocol::QVR_BUTTON_HANDSTRACKED) && static_cast<int>(ent->v.movetype) == MOVETYPE_WALK &&
           ent->v.health > 0.f;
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

    carries.get().count = 0;
    numShoveOffs        = 0;
    throwTrace          = ThrowTrace{};
    neckDiag            = NeckDiag{};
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

float qvr::foegrab::flatReach(
    edict_t*         player,
    int              hand,
    const glm::vec3& from,
    const glm::vec3& to,
    float            most,
    edict_t*&        foe,
    bool             weapons,
    glm::vec3        mainOffset)
{
    Holder*         hd    = holderOf(player);
    constexpr float thick = 1.f; // units round the line
    float           best  = -1.f;
    hitmodel::Hit   at;
    foe = nullptr;
    if (!hd || vr_foegrab_ragdoll.value == 0.f)
    {
        return best;
    }
    for (int num = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); num > 0;
         num     = edictindex::nextFlagged(num, FL_MONSTER))
    {
        edict_t*      m = EDICT_NUM(num);
        hitmodel::Hit hit;
        if (glm::distance(vec(m->v.origin), from) < searchReach * 2.f && canHold(m) &&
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
        const bool pair = at.tri >= 0 && glm::length(mainOffset) > 0.f;
        hd->pairEnt     = pair ? NUM_FOR_EDICT(foe) : 0;
        for (int h = 0; h < 2; ++h)
        {
            if (!pair && h != hand)
                continue;
            // Straddle the crosshair on the same animated surface. On a
            // narrow limb keep the original contact if the side ray misses.
            hitmodel::Hit contact = at;
            if (pair)
            {
                const glm::vec3 offset = h ? mainOffset : -mainOffset;
                hitmodel::Hit   side;
                if (hitmodel::segment(foe, from + offset, to + offset, thick, most, hitmodel::Class::Melee, side) &&
                    side.tri >= 0 && za::abs(side.t - best) * glm::length(to - from) < 6.f)
                    contact = side;
            }
            hd->reachOn[h]  = onWeapon;
            hd->reachEnt[h] = NUM_FOR_EDICT(foe);
            hd->reachTri[h] = contact.tri;
            hd->reachU[h]   = contact.u;
            hd->reachV[h]   = contact.v;
        }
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
        hd->openUntil[hand] = -1.0;
        hd->pressedAt[hand] = qcvm->time;
    }
}

bool qvr::foegrab::flatHolds(edict_t* player, int hand)
{
    const Holder* hd = holderOf(player);
    return hd && (heldBy(player, hand) || (hd->pressedAt[hand] >= 0.0 && qcvm->time - hd->pressedAt[hand] <= lateGrab));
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
    return heldBy(player, hand) != 0;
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
            if (vrbits >= 0)
                setFieldFloat(ent, vrbits, static_cast<float>(bits));
        }
        if (pressed && !hd.pressedLast[h] && !flat)
        {
            hd.pressedAt[h] = time;
            if (debug() && (!enabled || !climb::handFree(ent, h)))
            {
                Con_Printf("foegrab: %s hand grips: %s\n",
                           handName(h),
                           vr_foegrab_ragdoll.value == 0.f                        ? "off"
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

        if (!enabled || !pressed || (bits & climbingBit[h]) || hd.pressedAt[h] < 0.0 ||
            time - hd.pressedAt[h] > lateGrab || !climb::handFree(ent, h) || holdsStuckBlade(ent, h))
            continue;
        if (tryTake(ent, hd, h, *move) || limbJoin(ent, h, flat ? hd.pairEnt : 0))
            hd.pressedAt[h] = -1.0;
    }
}

void qvr::foegrab::serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    VR_ProfileBegin("foegrab");
    const float dt = static_cast<float>(za::clamp(host_frametime, 0.0, 0.1));
    throwTraceStep();

    const int players = za::min(svs.maxclients, static_cast<int>(MAX_SCOREBOARD));

    for (int c = 0; c < players; c++)
    {
        ragdollNeckCheck(c);
        limbRipCheck(c, dt);
    }
    auto& grips = carries.get();
    for (int i = 0; i < grips.count;)
    {
        if (carryStep(grips.bodies[i], players))
            ++i;
        else
            grips.bodies[i] = grips.bodies[--grips.count];
    }
    shoveOffStep(players);
    neckDiagFrame();
    VR_ProfileEnd();
}

void qvr::foegrab::calcStats(edict_t* ent, int* statsi)
{
    using namespace protocol;
    const Holder* hd = holderOf(ent);
    for (int h = 0; h < 2; h++)
    {
        const int first = h ? STAT_QVR_FOEGRABMAINX : STAT_QVR_FOEGRABOFFX;
        glm::vec3 at{0.f};

        if (hd && !flatSpot(ent, h, at))
            at = glm::vec3{0.f};
        for (int i = 0; i < 3; i++)
        {
            statsi[first + i] = static_cast<int>(za::lround(at[i] * statScale));
        }
    }

    const int off = heldBy(ent, 0), main = heldBy(ent, 1);
    statsi[STAT_QVR_FOEGRAB] = (off ? 1 : 0) | (main ? 2 : 0) | (off && off == main ? foeGrabSameEnemy : 0);
}

bool qvr::foegrab::holds(const edict_t* player, const edict_t* m)
{
    if (!player || !m)
        return false;
    const int num = NUM_FOR_EDICT(const_cast<edict_t*>(m));
    return heldBy(player, 0) == num || heldBy(player, 1) == num;
}

int qvr::foegrab::heldBy(const edict_t* player, int hand)
{
    if (!player || hand < 0 || hand > 1)
        return 0;
    box3d::RagdollHold grip;
    if (!box3d::ragdollHold(NUM_FOR_EDICT(const_cast<edict_t*>(player)), hand, grip) || grip.tug || grip.num <= 0 ||
        grip.num >= qcvm->num_edicts)
        return 0;
    edict_t* m = EDICT_NUM(grip.num);
    return !m->free && m->v.health > 0.f ? grip.num : 0;
}

bool qvr::foegrab::headZoneCentre(edict_t* m, glm::vec3& centre)
{
    glm::vec3      joint{0.f};
    const HeadZone z = box3d::isRagdoll(NUM_FOR_EDICT(m)) ? ragdollZoneOf(m, joint) : headZoneOf(m);
    centre           = z.centre;
    return z.valid;
}
