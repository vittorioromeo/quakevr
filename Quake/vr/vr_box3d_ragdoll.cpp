#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_ad_monsters.hpp"
#include "vr_convex.hpp"
#include "vr_edictindex.hpp"
#include "vr_held.hpp"
#include "vr_jobs.hpp"
#include "vr_ledges.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_progs.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragdoll_server.hpp"
#include "vr_ragpose.hpp"
#include "vr_ragtest.hpp"
#include "vr_tracy.h"
#include "vr_trace_server.hpp"
// vr_box3d_ragdoll.cpp -- ragdolls: made (deaths, active deaths, cuts), driven (shoves, swimming, climbing, active),
// shocked and written back.
// Split from vr_box3d.cpp (see its comment for the whole); the shared declarations are in
// vr_box3d_internal.hpp.

#include "vr_box3d_internal.hpp"
#include "vr_ragdoll_settings.hpp"
#include "vr_agarms.hpp"
#include "vr_mpavatar.hpp"
#include "vr_rig2.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "tunables/vr_tunables_knockdown.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_runtime.h"

namespace box3d::detail
{
using qvr::box3d::detail::Tune;

namespace
{
// ----------------------------------------------------------------------------
// Ragdolls (vr_ragdoll; experimental, the monsters with a rig: vr_ragdoll.cpp seedTables; archive/ROUND21.md, "Ragdolls" to
// "Ragdolls 4"). A dying grunt (dead, not solid: his
// death code's third frame on), once his death animation is vr_ragdoll_start of the way through, becomes a ragdoll: one
// dynamic body per bone of his rig (vr_ragdoll.cpp: derived from his model's animation), made where his drawn frame has
// each bone and moving as the animation moved it, jointed at the rig's pivots (balls with cone and twist limits, hinges
// with a range; a motor holding each still up to vr_ragdoll_joint_friction: joint friction), a loose piece (his
// shotgun) a body of its own. A corpse's kind, categories, mask and passes (Kind::Corpse, catCorpse, corpseMask,
// shouldCollide, noteCorpseInside), its own parts not meeting each other (its group). Its entity follows its pelvis
// (writeRagdoll: origin, its box round all the parts), touchable and not solid as before: shots, blows, flames, gibbing
// and corpse damage are the QC's; a shot's push (physicspush), a blast (physicsblast) and a QC knock move the parts.
// The client draws its mesh skinned to the parts (vr_ragdoll.cpp: published after each step). At most vr_ragdoll_max:
// more dead grunts lie as corpses. A loaded game's: made again from the frame he lies in.

constexpr double recentBlastTime = 0.6; // s: a blast this recent throws a ragdoll made now (createRagdoll)
} // namespace

// The setting `t` for `ent`'s ragdoll: its class's own, else the global one.
[[nodiscard]] float tune(const edict_t* ent, Tune t)
{
    return qvr::box3d::detail::classSetting(PR_GetString(ent->v.classname), t);
}

namespace
{
// One that rolls over about its trunk to get up (ActiveClass::rolls): the knight and the enforcer, whose rises broke
// the limits as the ogres' did (rise_test.sh), and the ogres, about its own line too. The others' were clean, and stay.
[[nodiscard]] constexpr ActiveClass trunkRoller(const char* classname, ragactive::RollOver rolls = ragactive::RollOver::Trunk)
{
    ActiveClass c{classname, true};
    c.rolls = rolls;
    return c;
}
[[nodiscard]] constexpr ActiveClass ogre(const char* classname)
{
    return trunkRoller(classname, ragactive::RollOver::TrunkLine);
}

// AD support: AD's humanoids (vr_ad_rigs.inc: each rig a pelvis, chest, head and two-bone arms and legs; their get-ups
// their deaths backwards, the zombie knight's and the mummy's their own falls; archive/ROUND22.md, "Active rigs for
// AD's humanoids"); AD's own grunt, enforcer, point knight and zombie share Quake VR's classnames. Not the centurion
// (on its hover board: never knocked down nor lifted, its right leg no shin) nor the skull wizard (a robe: one leg
// bone, nothing to stand or stagger on).
constexpr ActiveClass activeClasses[] =
    {trunkRoller("monster_army"),
     trunkRoller("monster_enforcer"),
     // painb9 through painb11. In painb10 the hips are already up but the sword is still down.
     {.classname = "monster_knight", .crawls = true, .rolls = ragactive::RollOver::Trunk, .riseSteps = 2},
     // clang-format off
    {.classname = "monster_hell_knight", .crawls = true, .rolls = ragactive::RollOver::TrunkLine, .groundedRise = true}, ogre("monster_ogre"), ogre("monster_ogre_marksman"),
    {"monster_zombie", false},
    {"monster_army_grenade", true}, {"monster_army_plasma", true}, {"monster_army_rocket", true},
    {"monster_defender", true}, {"monster_eliminator", true}, {"monster_pyro", true}, {"monster_fumigator", true},
    {"monster_dcrossbow", true}, {"monster_dfury", true}, {"monster_dguard", true}, {"monster_dknight", true},
    {"monster_dsergeant", true}, {"monster_zombiek", false}, {"monster_mummy", false}, {"monster_death_lord", true},
    {"monster_death_guard", true}, {"monster_deflector", true}, ogre("monster_ogre_flak"),
    {"monster_dprince", true}, // (the Dark Prince: the death knight's mesh and rig, AdDprince)
             // clang-format on
             // The other Mini Bosses (Monster Groups): the minotaur (its rig a spine between pelvis and chest, AdMinotaur) and
             // the justice knight (AdJustice; the baron its old classname), the stone golem (AdGolem: a humanoid's rig, 105
             // units tall; its get-up blended: its body lagged its death backwards 30 units, or lost it twice of three) and the
             // drole (AdDrole: two legs, two raised scythes, two lower claws from its hips).
     {"monster_minotaur", true},
     {"monster_justice", true},
     {"monster_baron", true},
     {"monster_golem", true, true},
     {"monster_drole", true},
     // Held by a limb only (ActiveClass::grabOnly; foerigs, archive/ROUND28.md): the fiend (demonSeeds: two-bone arms
     // and legs, hunched on its hind legs). Its stance's own lean (hunch): measured held still, 27 degrees.
     {"monster_demon1", false, false, true, 27.f, true},
     {"monster_dog", false, false, true},
     {.classname = "monster_wizard", .crawls = false, .grabOnly = true, .flies = true}};

// A joint's limits' share by its group (vr_ragdoll_limits_legs ...; the ragdoll tool's Joint Groups): times the global
// one and its class's.
const Tunable* const groupLimitCvars[ragactive::channelCount] =
    {&vr_ragdoll_limits_legs, &vr_ragdoll_limits_torso, &vr_ragdoll_limits_arms, &vr_ragdoll_limits_head};

[[nodiscard]] float groupLimits(const ragdoll::Bone& bone)
{
    return za::clamp(groupLimitCvars[static_cast<int>(ragactive::channelOf(bone))]->value, 0.05f, 3.f);
}
} // namespace

bool activeClassNamed(const char* classname)
{
    for (const ActiveClass& c : activeClasses)
    {
        if (!ZA_STRCMP(classname, c.classname))
        {
            return !c.grabOnly;
        }
    }
    return false;
}

[[nodiscard]] const ActiveClass* limbClassOf(const edict_t* ent)
{
    const char* classname = PR_GetString(ent->v.classname);
    for (const ActiveClass& c : activeClasses)
    {
        if (!ZA_STRCMP(classname, c.classname))
        {
            return &c;
        }
    }
    return nullptr;
}

[[nodiscard]] const ActiveClass* activeClassOf(const edict_t* ent)
{
    const ActiveClass* c = limbClassOf(ent);
    return c && !c->grabOnly ? c : nullptr;
}

namespace
{
// Whether `ent`'s ragdoll is an active death now: vr_ragdoll_active, his class's, dead in a death animation (`progress`:
// deathProgress) whose frames are seen changing (not a loaded game's: that one is limp, made at Go Limp At).
[[nodiscard]] bool activeDeath(edict_t* ent, int num, float progress)
{
    return vr_ragdoll_active.value != 0.f && progress >= 0.f && ent->v.health <= 0.f && activeClassOf(ent) &&
           num < static_cast<int>(world->corpseWatch.size()) &&
           world->corpseWatch[static_cast<za::SizeT>(num)].changed >= 0.0;
}
} // namespace

[[nodiscard]] int ragdollCount()
{
    return world ? world->liveRagdolls : 0;
}

// Killed (or dying) inside a blast's reach that went off within recentBlastTime (its damage + 40, T_RadiusDamage's): his
// ragdoll at once, so the blast throws his body (createRagdoll's recentBlasts, its falloff) instead of his death animation
// playing first and the body being made after the blast is over (the author, 2026-11-10: "Yes, fling them"; always
// since 2026-11-11). A gibbed kill has no rig left to make; a corpse already a ragdoll is pushed by the blast as before, once.
[[nodiscard]] bool blastKilled(const edict_t* ent)
{
    const glm::vec3 mid{(ent->v.absmin[0] + ent->v.absmax[0]) * 0.5f,
                        (ent->v.absmin[1] + ent->v.absmax[1]) * 0.5f,
                        (ent->v.absmin[2] + ent->v.absmax[2]) * 0.5f};
    for (const World::RecentBlast& rb : world->recentBlasts)
    {
        if (rb.damage > 0.f && qcvm->time - rb.time < recentBlastTime && glm::distance(mid, rb.at) < rb.damage + 40.f)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool wantsRagdoll(edict_t* ent, int num)
{
    const bool knocked = knockedDown(ent);
    if (vr_ragdoll.value < 1.f || num <= svs.maxclients || !(knocked || deadMonster(ent)) || hasFlag(ent, FL_SWIM))
    {
        return false;
    }
    qmodel_t* model = modelOf(ent);
    if (!ragdoll::eligible(model))
    {
        return false;
    }
    if (fieldFloatOr(ent, fields().vr_corpse_placed, 0.f) == 1.f)
    {
        return false; // (a mapper's corpse asleep: a corpse as placed till a player comes near, settleCorpses)
    }
    if (num < static_cast<int>(world->slots.size()) && world->slots[num].ragdoll >= 0)
    {
        return true; // (already one: its model is checked by stale)
    }
    const ragdoll::Rig* rig = ragdoll::rigFor(model);
    if (!rig)
    {
        return false;
    }
    if (knocked)
    {
        return true; // (knocked down: at once, whatever Most Ragdolls: the QC made room, vr_knockdown.qc)
    }
    const float progress = ragdoll::deathProgress(*rig, static_cast<int>(ent->v.frame));
    // Beheaded: its ragdoll at once; a saved game's is made again so too.
    const bool headless = (fieldFloatOr(ent, fields().vr_headless, 0.f) != 0.f && rig->head >= 0) ||
                          fieldFloatOr(ent, fields().vr_limbcut, 0.f) != 0.f; // (a limb cut off: Limb gore)
    // (An active death: at once, from his first frame not solid, his death animation played by his body.)
    const bool limp = progress >= za::clamp(tune(ent, Tune::Start), 0.f, 1.f) ||
                      fieldFloatOr(ent, fields().vr_corpse, 0.f) >= 2.f || (progress < 0.f && isCorpse(ent, num)) ||
                      headless || activeDeath(ent, num, progress) || blastKilled(ent);
    return limp && vr_ragdoll_max.value >= 1.f;
}

// A rotation that takes +z to `d` (unit).
[[nodiscard]] glm::quat zTo(const glm::vec3& d)
{
    const glm::vec3 z{0.f, 0.f, 1.f};
    const float     c = glm::dot(z, d);
    if (c < -0.9999f)
    {
        return glm::quat{0.f, 1.f, 0.f, 0.f};
    }
    const glm::vec3 axis = glm::cross(z, d);
    return glm::normalize(glm::quat{1.f + c, axis.x, axis.y, axis.z});
}
[[nodiscard]] bool isRagdollSlot(int num)
{
    return num < static_cast<int>(world->slots.size()) && world->slots[num].ragdoll >= 0;
}

namespace
{
// A query of the corpse shapes a ragdoll's part is in (partIn): every edict's once, into `in` (corpsesIn), or those of
// edict `a`'s pairs marked as met until `left` of them are (pruneRagdollsInside).
struct PartsQuery
{
    za::Vector<int>* in   = nullptr;
    int              a    = 0;
    int              part = 0;
    int              left = 0;
};

// The corpse shapes part `b` of ragdoll `r` is in (their shapes, a centimetre less: parts only touching are not in each
// other), for `q`.
void partIn(const RagdollBodies& r, int b, PartsQuery& q)
{
    b3QueryFilter filter                     = b3DefaultQueryFilter();
    filter.categoryBits                      = catCorpse;
    filter.maskBits                          = catCorpse;
    constexpr float                     sink = 0.01f; // m
    const b3BodyId                      body = r.body[static_cast<za::SizeT>(b)];
    za::Array<b3ShapeId, maxBodyShapes> shapes{};
    const int                           count = b3Body_GetShapes(body, shapes.data(), static_cast<int>(shapes.size()));
    const b3WorldTransform              xf    = b3Body_GetTransform(body);
    for (int k = 0; k < count && (q.in || q.left > 0); k++)
    {
        za::Array<b3Vec3, B3_MAX_SHAPE_CAST_POINTS> points{};
        int                                         n      = 0;
        float                                       radius = 0.f;
        if (b3Shape_GetType(shapes[k]) == b3_hullShape)
        {
            const b3HullData* hull = b3Shape_GetHull(shapes[k]);
            const b3Vec3*     p    = b3GetHullPoints(hull);
            const b3Vec3      c    = hull->center;
            n                      = za::min(hull->vertexCount, static_cast<int>(points.size()));
            for (int v = 0; v < n; v++)
            {
                b3Vec3 o                          = p[v];
                o.x                               = o.x > c.x ? za::max(c.x, o.x - sink) : za::min(c.x, o.x + sink);
                o.y                               = o.y > c.y ? za::max(c.y, o.y - sink) : za::min(c.y, o.y + sink);
                o.z                               = o.z > c.z ? za::max(c.z, o.z - sink) : za::min(c.z, o.z + sink);
                points[static_cast<za::SizeT>(v)] = b3RotateVector(xf.q, o);
            }
        }
        else if (b3Shape_GetType(shapes[k]) == b3_capsuleShape)
        {
            const b3Capsule cap = b3Shape_GetCapsule(shapes[k]);
            points[0]           = b3RotateVector(xf.q, cap.center1);
            points[1]           = b3RotateVector(xf.q, cap.center2);
            n                   = 2;
            radius              = za::max(cap.radius - sink, 0.f);
        }
        if (n == 0)
        {
            continue;
        }
        const b3ShapeProxy proxy{points.data(), n, radius};
        b3World_OverlapShape(world->id,
                             xf.p,
                             &proxy,
                             filter,
                             [](b3ShapeId shape, void* raw)
        {
            auto&     qq = *static_cast<PartsQuery*>(raw);
            const int n  = numOf(shape);
            if (qq.in)
            {
                if (!za::anyOf(qq.in->begin(), qq.in->end(), [n](int f) { return f == n; }))
                {
                    qq.in->pushBack(n);
                }
                return true;
            }
            for (World::RagdollPair& p : world->ragdollsInside)
            {
                if (p.a == qq.a && p.b == n && !p.met && ragdollOf(n))
                {
                    p.met  = true;
                    p.part = qq.part;
                    qq.left--;
                }
            }
            return qq.left > 0;
        },
                             &q);
    }
}

// The edicts whose corpse shapes a part of ragdoll `r` is in, each once, into `in`. (perf2: one pass for all the other
// ragdolls, not a pass of every part's queries for each of them: a pile's 20th ragdoll made 19 passes, 1.7-2.7 ms of
// its 2-3 ms; the same pairs found.)
void corpsesIn(const RagdollBodies& r, za::Vector<int>& in)
{
    PartsQuery q;
    q.in = &in;
    for (int b = 0; b < r.count; b++)
    {
        if (!partCut(r, b)) // (a cut part's body is the one it was cut from: looked at as that one's)
        {
            partIn(r, b, q);
        }
    }
}
} // namespace

// Whether edicts `a` and `b` are ragdolls made in each other (they pass through each other: shouldCollide).
[[nodiscard]] bool ragdollsInside(int a, int b)
{
    return za::anyOf(world->ragdollsInside.begin(), world->ragdollsInside.end(), [a, b](const World::RagdollPair& p) {
        return (p.a == a && p.b == b) || (p.a == b && p.b == a);
    });
}

// Once a frame: the ragdolls made in each other that are clear of each other now (or gone) meet again. One pass of a
// ragdoll's parts for all its pairs, first those that were found last time, only until every pair is met: each pair
// with a pass of its own, from the first part on, took 1 to 4 ms a tick beside a pile of bodies (perfopt2_a).
void pruneRagdollsInside()
{
    za::Vector<World::RagdollPair>& pairs = world->ragdollsInside;
    for (World::RagdollPair& p : pairs)
    {
        p.met = false;
    }
    for (za::SizeT i = 0; i < pairs.size(); i++)
    {
        PartsQuery q;
        q.a = pairs[i].a;
        if (za::anyOf(pairs.begin(), pairs.begin() + i, [&q](const World::RagdollPair& p) { return p.a == q.a; }))
        {
            continue; // (looked at with the first of its pairs)
        }
        const RagdollBodies* const r = ragdollOf(q.a);
        if (!r)
        {
            continue;
        }
        za::U32 first = 0, looked = 0;
        for (za::SizeT k = i; k < pairs.size(); k++)
        {
            if (pairs[k].a == q.a && ragdollOf(pairs[k].b))
            {
                q.left++;
                first |= 1u << pairs[k].part;
            }
        }
        for (const bool last : {true, false})
        {
            for (int b = 0; b < r->count && q.left > 0; b++)
            {
                const za::U32 bit = 1u << b;
                if ((last && !(first & bit)) || (looked & bit) || partCut(*r, b))
                {
                    continue; // (a cut part's body is the one it was cut from)
                }
                looked |= bit;
                q.part = b;
                partIn(*r, b, q);
            }
        }
    }
    za::vectorEraseIf(pairs, [](const World::RagdollPair& p) { return !p.met; });
}

[[nodiscard]] bool roomRefused(int num)
{
    return za::anyOf(world->roomRefused.begin(), world->roomRefused.end(), [&](int n) { return n == num; });
}

// Every player's weapons in its hands and holsters (seats, remote clients and bots alike, not only player 1's), as one
// number (a change: prepareHeldGuns again, which collects every player's guns: VR_GunPrep_Collect).
[[nodiscard]] int heldLoadout()
{
    const FieldOffsets& f   = fields();
    unsigned            key = 0; // (unsigned: wraps without overflow)
    for (int n = 1; n <= svs.maxclients; n++)
    {
        edict_t* player = EDICT_NUM(n);
        if (player->free)
        {
            continue;
        }
        const int ids[] = {static_cast<int>(player->v.weapon),
                           static_cast<int>(fieldFloatOr(player, f.weapon2, 0.f)),
                           static_cast<int>(fieldFloatOr(player, f.holsterweapon0, 0.f)),
                           static_cast<int>(fieldFloatOr(player, f.holsterweapon1, 0.f)),
                           static_cast<int>(fieldFloatOr(player, f.holsterweapon2, 0.f)),
                           static_cast<int>(fieldFloatOr(player, f.holsterweapon3, 0.f)),
                           static_cast<int>(fieldFloatOr(player, f.holsterweapon4, 0.f)),
                           static_cast<int>(fieldFloatOr(player, f.holsterweapon5, 0.f))};
        for (const int id : ids)
        {
            key = key * 31u + static_cast<unsigned>(id + 1);
        }
    }
    return static_cast<int>(key);
}

namespace
{
jobs::Site gunPrepSite{"box3d gun pieces ahead"}; // (prepareHeldGuns' parallelFor: vr_jobs_sites)

struct GunPrepWork
{
    const qmodel_t*           model{nullptr};
    char                      name[MAX_QPATH]{}; // its name as posted (the commit skips a model slot reused since)
    za::Vector<glm::vec3>     triangles;         // the model's own (held::modelTriangles: a held gun's key, -2)
    za::Vector<convex::Piece> pieces;
    convex::Report            report;
    bool                      fromDisk{false};
};

// A held gun cut on the pool while the game goes on (prepareHeldGuns), one job a gun: `work` is the
// job's alone from the post until `done` is waited for; the main thread then adds it to gunShapes (commitGunPrep).
struct GunPrepJob
{
    za::UniquePtr<za::Vector<GunPrepWork>> work; // (one gun)
    int                                    most{0};
    double                                 posted{0.0};
    jobs::Future<void>                     done;
};
za::Vector<GunPrepJob> gunPrepPending; // main thread only

void cutGunPrep(za::Vector<GunPrepWork>& work, const convex::Settings& settings)
{
    const auto cutOne = [&](za::SizeT i)
    { work[i].fromDisk = cutGun(work[i].triangles, settings, work[i].pieces, work[i].report, work[i].name); };
    if (vr_gun_pieces_cache.value >= 2.f) // (Check: it prints on a difference)
    {
        for (za::SizeT i = 0; i < work.size(); i++)
        {
            cutOne(i);
        }
    }
    else
    {
        jobs::parallelFor(gunPrepSite,
                          work.size(),
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT i = begin; i < end; i++)
            {
                cutOne(i);
            }
        });
    }
}

// The cut guns into gunShapes under the key a hand holding one asks for (main thread). A model already there (cut at a
// pickup that did not wait: none, gunPieces joins first) or whose slot now holds another model is skipped.
void commitGunPrep(za::Vector<GunPrepWork>& work, int most, const char* list, double ms)
{
    int read = 0;
    for (GunPrepWork& w : work)
    {
        const PropHullKey key{w.model, -2, {}};
        if (ZA_STRCMP(w.model->name, w.name) != 0 ||
            za::anyOf(gunShapes.entries.begin(), gunShapes.entries.end(), [&](const GunShapeCache::Entry& e) {
            return e.key == key && e.most == most;
        }))
        {
            continue;
        }
        GunShapeCache::Entry entry{key, most, static_cast<int>(gunShapes.pieceEnds.size()), 0, {}};
        for (const convex::Piece& piece : w.pieces)
        {
            gunShapes.points.emplaceBackRange(piece.points.data(), piece.points.size());
            gunShapes.pieceEnds.pushBack(static_cast<int>(gunShapes.points.size()));
        }
        entry.pieces = static_cast<int>(w.pieces.size());
        entry.report = w.report;
        gunShapes.entries.pushBack(entry);
        read += w.fromDisk ? 1 : 0;
        if (developer.value) // (its pieces' points as one number)
        {
            za::U64 hash = 0xcbf29ce484222325ull;
            for (const convex::Piece& piece : w.pieces)
            {
                const auto* bytes = reinterpret_cast<const unsigned char*>(piece.points.data());
                for (za::SizeT k = 0; k < piece.points.size() * sizeof(glm::vec3); k++)
                {
                    hash = (hash ^ bytes[k]) * 0x100000001b3ull;
                }
            }
            Con_DPrintf("box3d: held gun %s: %d pieces, points hash %016llx\n",
                        w.name,
                        static_cast<int>(w.pieces.size()),
                        static_cast<unsigned long long>(hash));
        }
    }
    Con_DPrintf("box3d: %d held guns' pieces ready in %.1f ms (%d read from the disk, %d cut):%s\n",
                static_cast<int>(work.size()),
                ms,
                read,
                static_cast<int>(work.size()) - read,
                list);
}
} // namespace

// The held guns cut on the pool (prepareHeldGuns) added to gunShapes: those done, and `model`'s (or
// every one: `all`) waited for (each world step: none waited for; a gun's pieces asked for, gunPieces: its own; the
// world's end: all).
void joinHeldGuns(const qmodel_t* model, bool all)
{
    for (za::SizeT i = 0; i < gunPrepPending.size();)
    {
        GunPrepJob& j    = gunPrepPending[i];
        const bool  mine = all || (model && (*j.work)[0].model == model);
        if (!mine && !j.done.ready())
        {
            i++;
            continue;
        }
        const double t0 = Sys_DoubleTime();
        j.done.wait();
        VR_TimeAdd("box3d: held guns' pieces cut on the pool, waited for", Sys_DoubleTime() - t0); // (load timing)
        const GunPrepWork& w = (*j.work)[0];
        char               list[MAX_QPATH + 2];
        q_snprintf(list, sizeof(list), " %s", w.name);
        commitGunPrep(*j.work, j.most, list, (Sys_DoubleTime() - j.posted) * 1000.0);
        gunPrepPending.erase(gunPrepPending.begin() + i);
    }
}

// The held guns of every weapon the map can give made at its load (QC's VR_GunPrep_Models lists their models: the
// weapons lying about, its monsters' drops, backpacks, the players' hands and holsters): each one's convex pieces read
// from the disk or cut (cutGun) on the pool, kept in gunShapes under the key a hand holding it asks for (makeReach), so
// a first pickup in play finds them made (the cut was 35-60 ms, at the pickup, when the disk lacked it). Models the
// server has not precached are skipped (their weapons cannot be held here). Once a world.
void prepareHeldGuns()
{
    const int    most    = za::min(static_cast<int>(vr_box3d_gun_pieces.value), maxGunPieces);
    const func_t collect = qvr::progs::findFunction("VR_GunPrep_Collect");
    const func_t modelOf = qvr::progs::findFunction("VR_GunPrep_Model");
    if (most < 2 || !collect || !modelOf)
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    char list[2048]{}; // " name name ..." (QC returns a string per call: a tempstring does not outlive the next)
    {
        QcCallGuard guard;
        PR_ExecuteProgram(collect);
        const int count = static_cast<int>(G_FLOAT(OFS_RETURN));
        za::SizeT used  = 0;
        for (int k = 0; k < count * 2 && k < 64; k++)
        {
            G_FLOAT(OFS_PARM0) = static_cast<float>(k);
            PR_ExecuteProgram(modelOf);
            const char*     name   = PR_GetString(G_INT(OFS_RETURN));
            const za::SizeT length = ZA_STRLEN(name);
            if (length && used + length + 2 < sizeof(list))
            {
                list[used++] = ' ';
                ZA_MEMCPY(list + used, name, length + 1);
                used += length;
            }
        }
    }
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: held guns the map can give:%s\n", list);
    }
    za::Vector<GunPrepWork> work;
    for (const char* p = list; *p;)
    {
        while (*p == ' ')
        {
            p++;
        }
        const char* end = p;
        while (*end && *end != ' ')
        {
            end++;
        }
        char            name[MAX_QPATH];
        const za::SizeT n = za::min(static_cast<za::SizeT>(end - p), sizeof(name) - 1);
        ZA_MEMCPY(name, p, n);
        name[n]         = 0;
        p               = end;
        qmodel_t* model = nullptr;
        for (int i = 1; n && i < MAX_MODELS && sv.models[i]; i++)
        {
            if (!ZA_STRCMP(sv.models[i]->name, name))
            {
                model = sv.models[i];
                break;
            }
        }
        if (!model || model->type != mod_alias)
        {
            continue;
        }
        const PropHullKey key{model, -2, {}};
        const bool made = za::anyOf(gunShapes.entries.begin(), gunShapes.entries.end(), [&](const GunShapeCache::Entry& e) {
            return e.key == key && e.most == most;
        });
        const bool queued = za::anyOf(work.begin(), work.end(), [&](const GunPrepWork& w) { return w.model == model; });
        const bool posted = za::anyOf(gunPrepPending.begin(), gunPrepPending.end(), [&](const GunPrepJob& j) {
            return j.most == most && (*j.work)[0].model == model;
        });
        if (made || queued || posted)
        {
            continue;
        }
        GunPrepWork one;
        one.model = model;
        q_strlcpy(one.name, model->name, sizeof(one.name));
        if (held::modelTriangles(model, false, one.triangles)) // (the main thread: it reads the model's cache)
        {
            work.pushBack(ZA_MOVE(one));
        }
    }
    if (work.empty())
    {
        return;
    }
    convex::Settings settings;
    settings.maxPieces = most;
    // Each gun cut on the pool while the first frames go on (vrfiringrange's first load waited ~0.5 s here), added at a
    // later world step once done, or when a hand asks for that gun (joinHeldGuns: it waits for that one alone): the
    // same pieces. The Check mode (vr_gun_pieces_cache 2) cuts them here, as before.
    if (vr_gun_pieces_cache.value < 2.f && jobs::pool())
    {
        for (GunPrepWork& w : work)
        {
            GunPrepJob j;
            j.work = za::makeUnique<za::Vector<GunPrepWork>>();
            j.work->pushBack(ZA_MOVE(w));
            j.most                       = most;
            j.posted                     = Sys_DoubleTime();
            za::Vector<GunPrepWork>* raw = j.work.get();
            j.done                       = jobs::async([raw, settings] { cutGunPrep(*raw, settings); });
            gunPrepPending.pushBack(ZA_MOVE(j));
        }
        VR_TimeAdd("box3d: the map's held guns' pieces (prepareHeldGuns)",
                   Sys_DoubleTime() - t0); // load timing (vr_startup_times)
        return;
    }
    cutGunPrep(work, settings);
    const double ms = (Sys_DoubleTime() - t0) * 1000.0;
    commitGunPrep(work, most, list, ms);
    VR_TimeAdd("box3d: the map's held guns' pieces (prepareHeldGuns)", ms / 1000.0); // load timing (vr_startup_times)
}

// QC's VR_Knockdown_MakeRoom for `ent` (a ragdoll retired, a knockdown ended): whether a ragdoll may be made now. Its
// removed edicts' bodies go at once.
bool makeRagdollRoom(edict_t* ent)
{
    const func_t room = qvr::progs::bindings().Knockdown_MakeRoom;
    if (!room)
    {
        return false;
    }
    bool madeRoom = false;
    {
        QcCallGuard guard;
        G_INT(OFS_PARM0) = EDICT_TO_PROG(ent);
        PR_ExecuteProgram(room);
        madeRoom = G_FLOAT(OFS_RETURN) != 0.f;
    }
    for (RagdollBodies& old : world->ragdolls)
    {
        if (old.num > 0 && EDICT_NUM(old.num)->free)
        {
            destroyBody(world->slots[old.num]);
        }
    }
    return madeRoom;
}

[[nodiscard]] static float boneVolume(const ragdoll::Bone& bone, float k, const b3HullData* hull)
{
    float v = hull ? hull->volume : 0.f;
    if (bone.capsule > 0.f)
    {
        const float rad = bone.capsule * k, len = glm::length(bone.end - bone.pivot) * k;
        v += glm::pi<float>() * rad * rad * (len + 4.f / 3.f * rad);
    }
    return v;
}

// Part `bone`'s hull of its vertices (rest units times `k`: metres), simplified to at most 20 corners (Box3D's hulls
// have at most 128 half edges). Fall back to the vertices' box, or null for a bone with no vertices.
static constexpr za::SizeT       bonePointLimit = 128;
[[nodiscard]] static b3HullData* boneHull(const ragdoll::Bone& bone, float k)
{
    QVR_TRACY_SCOPE(tracyScope, "ragdoll bone hull");
    za::Array<b3Vec3, bonePointLimit> pts{};
    const int                         n = za::min(static_cast<int>(bone.points.size()), static_cast<int>(pts.size()));
    glm::vec3                         lo{1e30f}, hi{-1e30f};
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 p              = bone.points[static_cast<za::SizeT>(i)] * k;
        pts[static_cast<za::SizeT>(i)] = b3Vec3{p.x, p.y, p.z};
        lo                             = glm::min(lo, p);
        hi                             = glm::max(hi, p);
    }
    b3HullData* hull = nullptr;
    for (const int corners : {20, 12, 8})
    {
        hull = n >= 4 ? b3CreateHull(pts.data(), n, corners) : nullptr;
        if (hull)
        {
            break;
        }
    }
    if (!hull && n > 0)
    {
        const glm::vec3      c = (lo + hi) * 0.5f, h = glm::max((hi - lo) * 0.5f, glm::vec3{0.01f});
        za::Array<b3Vec3, 8> box{};
        for (int i = 0; i < 8; i++)
        {
            box[static_cast<za::SizeT>(i)] = b3Vec3{c.x + (i & 1 ? h.x : -h.x),
                                                    c.y + (i & 2 ? h.y : -h.y),
                                                    c.z + (i & 4 ? h.z : -h.z)};
        }
        hull = b3CreateHull(box.data(), 8, 8);
    }
    return hull;
}

float restBoneVolume(const ragdoll::Bone& bone)
{
    // Limb mass shares are also queried without a physics world.
    b3HullData* hull   = boneHull(bone, 1.f);
    const float volume = boneVolume(bone, 1.f, hull);
    b3DestroyHull(hull);
    return volume;
}

BoneFit fittedBone(const ragdoll::Rig& rig, int index, float k)
{
    auto&       slot = rig.piece ? world->limbShapes[index] : world->bodyShapes[index];
    const auto& bone = rig.bones[index];
    // Match the actual point cloud. A rebuilt or edited rig can reuse both the model and bone addresses.
    const auto& points = bone.points;
    const auto  n      = za::min(points.size(), bonePointLimit);
    if (!n)
    {
        return {nullptr, boneVolume(bone, k, nullptr)};
    }
    if (!slot.hull || slot.scale != k || slot.points.size() != n ||
        ZA_MEMCMP(slot.points.data(), points.data(), n * sizeof(glm::vec3)) != 0)
    {
        b3DestroyHull(slot.hull);
        slot.hull  = boneHull(bone, k);
        slot.scale = k;
        slot.points.assignRange(points.begin(), points.begin() + n);
    }
    return {slot.hull, boneVolume(bone, k, slot.hull)};
}

// Ragdoll `r`'s neck (bits): its head's bone and those between it and its chest (at most 2), each one's joint to its
// parent; 0 without a head.
[[nodiscard]] za::U32 neckBones(const RagdollBodies& r)
{
    if (!r.rig)
    {
        return 0u;
    }
    const ragdoll::Rig& rig = *r.rig;
    za::U32             out = 0u;
    int                 b   = rig.head;
    for (int n = 0; n < 2 && b > 0 && b < r.count; n++)
    {
        out |= 1u << b;
        const int up = rig.bones[b].parent;
        if (up <= 0 || rig.bones[up].role == modelmeta::BoneRole::Chest)
        {
            break;
        }
        b = up;
    }
    return out;
}

// What the active drive sees of ragdoll `r` (vr_ragactive.hpp).
[[nodiscard]] ragactive::Parts activeParts(const RagdollBodies& r)
{
    ragactive::Parts p;
    p.rig   = r.rig;
    p.body  = r.body.data();
    p.count = r.count;
    p.cut   = r.cut;
    p.loose = r.neckSnapped ? neckBones(r) : 0u;
    p.k     = r.scale / world->m2u;
    p.m2u   = world->m2u;
    p.turn  = r.turn;
    return p;
}

namespace
{
// An active death's roll (its wound's, crawl's and death animation's chances): his entity, the time and
// vr_ragdoll_active_seed.
[[nodiscard]] za::U32 deathSeed(int num)
{
    if (const ragtest::Force* f = ragtest::forced(num); f && f->seeded)
    {
        return f->seed; // (the Death Studio's Replay: the same roll again)
    }
    return static_cast<za::U32>(num) * 2654435761u ^ static_cast<za::U32>(qcvm->time * 72.0) ^
           static_cast<za::U32>(za::max(vr_ragdoll_active_seed.value, 0.f)) * 40503u;
}

// An active death's start (createRagdoll; vr_ragactive.cpp beginDeath): his death animation from `frame` (the one the
// parts were made in), the blow that killed him (QC's .vr_death_hit and .vr_death_hitpos: a headshot or beheading is a
// collapse; the body or a limb, a wound a hand may hold), his motion as he died (a stumble), a roll of his own (the
// wound's and the crawl's chances: his entity and the frame, vr_ragdoll_active_seed).
void startActiveDeath(edict_t*         ent,
                      int              num,
                      RagdollBodies&   r,
                      const b3JointId* joints,
                      const glm::vec3& drawnOrigin,
                      int              frame,
                      float            friction,
                      float            stiffness)
{
    const ragdoll::Rig&    rig   = *r.rig;
    const ragactive::Parts parts = activeParts(r);
    ragactive::begin(r.active, parts, modelOf(ent), glmv(world->toM(drawnOrigin)), joints, friction, stiffness, qcvm->time);
    ragactive::DeathInfo di;
    di.death = -1;
    for (int d = 0; d < rig.deaths; d++)
    {
        di.death = frame >= rig.deathFirst[d] && frame <= rig.deathLast[d] ? d : di.death;
    }
    if (di.death < 0)
    {
        ragactive::end(r.active);
        return;
    }
    di.frame            = static_cast<float>(frame);
    const float hitPart = fieldFloatOr(ent, fields().vr_death_hit, -1.f);
    // (The point from his origin as he died: his body thrown since, vr_kill_push, from where his parts are made now.)
    const glm::vec3 hitAt = fields().vr_death_hitpos >= 0 ? fieldVec(ent, fields().vr_death_hitpos) : glm::vec3{0.f};
    di.collapse           = (fieldFloatOr(ent, fields().vr_headless, 0.f) != 0.f && rig.head >= 0) || hitPart == 1.f;
    di.wound              = !di.collapse && hitPart >= 0.f && hitAt != glm::vec3{0.f} && glm::length(hitAt) < 96.f;
    di.woundAt            = glmv(world->toM(drawnOrigin + hitAt));
    di.walk               = glmv(world->toM(deathMotion(num)));
    di.seed               = deathSeed(num);
    const ActiveClass* ac = activeClassOf(ent);
    di.crawler            = ac && ac->crawls;
    // The killing blow (QC's .vr_death_kind, .vr_death_dmg, .vr_death_from: combat.cpp VR_Ragdoll_NoteDeathBlow), for a
    // procedural death's reel (vr_ragactive_death.cpp).
    int             blowKind = static_cast<int>(fieldFloatOr(ent, fields().vr_death_kind, -1.f));
    float           blowDmg  = fieldFloatOr(ent, fields().vr_death_dmg, 0.f);
    const glm::vec3 from     = fields().vr_death_from >= 0 ? fieldVec(ent, fields().vr_death_from) : glm::vec3{0.f};
    float           blowDist = glm::length(from);
    // A test's (vr_ragdoll_act): the wound's and the crawl's chances sure, or no pin, for this death alone; a blow of its
    // own (its kind, damage and distance, from where the real one came), the death animation sure or none, twitches.
    if (const ragtest::Force* f = ragtest::forced(num))
    {
        di.sureWound  = f->wound;
        di.sureCrawl  = f->crawl;
        di.noPin      = f->noPin;
        di.baked      = f->baked;
        di.sureTwitch = f->twitch;
        if (f->blowKind >= -1)
        {
            blowKind = f->blowKind;
            blowDmg  = f->blowDmg;
            blowDist = f->blowDist;
        }
    }
    di.blow     = ragactive::deathBlowOf(blowKind);
    di.blowDmg  = blowDmg;
    di.blowDist = blowDist;
    di.blowFrom = glm::length(from) > 1e-3f ? glm::normalize(from) * (blowDist / world->m2u) : glm::vec3{0.f};
    // (deaths2: beheaded or his head popped, a collapse that twitches; a dying stagger's footing as a shove's.)
    di.headless   = fieldFloatOr(ent, fields().vr_headless, 0.f) != 0.f && rig.head >= 0;
    di.boxFloor   = (ent->v.origin[2] + ent->v.mins[2]) / world->m2u;
    di.floorBelow = activeFloorBelow;
    ragactive::beginDeath(r.active, parts, di, qcvm->time);
    if (vr_debug_ragdoll.value)
    {
        const ragactive::Death& d = r.active.death;
        Con_Printf(
            "ragdoll: %d active death %d from frame %d (%.2f s): %s%s%s%s, its own motion %.0f u/s; struck %g, %.0f "
            "units from its origin\n",
            num,
            di.death,
            frame,
            d.length,
            di.collapse ? "a collapse (headshot or beheaded)" : "driven",
            d.stumble ? ", stumbling" : "",
            d.woundArm >= 0 ? (d.woundArm == 0 ? ", the left hand on the wound" : ", the right hand on the wound") : "",
            d.crawl ? ", to crawl" : "",
            glm::length(glm::vec2{deathMotion(num)}),
            static_cast<double>(hitPart),
            hitAt != glm::vec3{0.f} ? glm::length(hitAt) : -1.f);
    }
}

// Killed standing by a limb cut (Limb gore's killing blow: his ragdoll made at once from the frame he stood in, before
// his death code ran): a death animation of his (rolled) played by his body from its start, as an active death's, and
// that frame kept for his balance beat (ragactive::cutReaction, once the cut is made). The head's (`head`): a collapse
// (a headshot's), driven only for its twitches once down (deaths2). Not with vr_ragdoll_active_dismember 0.
void startCutDeath(edict_t*         ent,
                   int              num,
                   RagdollBodies&   r,
                   const b3JointId* joints,
                   const glm::vec3& drawnOrigin,
                   int              frame,
                   float            friction,
                   float            stiffness,
                   bool             head)
{
    const ragdoll::Rig&    rig   = *r.rig;
    const ragactive::Parts parts = activeParts(r);
    ragactive::begin(r.active, parts, modelOf(ent), glmv(world->toM(drawnOrigin)), joints, friction, stiffness, qcvm->time);
    ragactive::DeathInfo di;
    di.seed               = deathSeed(num);
    di.death              = static_cast<int>((di.seed >> 8) % static_cast<za::U32>(rig.deaths));
    di.frame              = static_cast<float>(rig.deathFirst[di.death]);
    di.walk               = glmv(world->toM(deathMotion(num)));
    const ActiveClass* ac = activeClassOf(ent);
    di.crawler            = ac && ac->crawls;
    di.collapse           = head;
    di.headless           = head;
    ragactive::beginDeath(r.active, parts, di, qcvm->time);
    r.active.dismember.liveFrame = frame;
    if (vr_debug_ragdoll.value)
    {
        Con_Printf(
            "ragdoll: %d killed by a limb cut standing in frame %d: active death %d from its start (%.2f s), its own "
            "motion %.0f u/s\n",
            num,
            frame,
            di.death,
            r.active.death.length,
            glm::length(glm::vec2{deathMotion(num)}));
    }
}

// Ragdoll `r`'s loose piece `loose` welded where it is now to its part `to` (createRagdoll). `held`:
// `to` is the hand that holds it, and the piece weighs no more than that hand (a 3 kg rifle on a 0.6 kg hand: the weld
// gave under a landing's jolt, the weapon swinging 15 units off the hand a moment).
void weldLoose(RagdollBodies& r, int num, int loose, int to, float looseVolume, float density, bool held)
{
    const b3BodyId a = r.body[static_cast<za::SizeT>(to)], c = r.body[static_cast<za::SizeT>(loose)];
    if (held && b3Body_GetMass(c) > b3Body_GetMass(a) && b3Body_GetMass(c) > 0.f)
    {
        b3MassData  md = b3Body_GetMassData(c);
        const float k  = b3Body_GetMass(a) / md.mass;
        md.mass *= k;
        md.inertia.cx = b3MulSV(k, md.inertia.cx);
        md.inertia.cy = b3MulSV(k, md.inertia.cy);
        md.inertia.cz = b3MulSV(k, md.inertia.cz);
        b3Body_SetMassData(c, md);
    }
    const b3WorldTransform xa = b3Body_GetTransform(a), xc = b3Body_GetTransform(c);
    const glm::quat        qa = fromB3(xa.q), qc = fromB3(xc.q);
    const glm::vec3        pa = glmv(xa.p), pc = glmv(xc.p);
    b3WeldJointDef         jd = b3DefaultWeldJointDef();
    jd.base.bodyIdA           = a;
    jd.base.bodyIdB           = c;
    jd.base.localFrameA = b3Transform{b3v(glm::inverse(qa) * (pc - pa)), toB3(glm::normalize(glm::inverse(qa) * qc))};
    jd.base.localFrameB = b3Transform{b3Vec3_zero, b3Quat_identity};
    jd.base.collideConnected = false;
    (void)b3CreateWeldJoint(world->id, &jd);
    if (vr_knockdown_debug.value >= 2.f)
    {
        Con_Printf("ragdoll: %d its loose piece (%.2f kg, %.2f times its body's density) welded to its %s (%.2f kg)\n",
                   num,
                   b3Body_GetMass(c),
                   b3Body_GetMass(c) / za::max(looseVolume, 1e-6f) / density,
                   r.rig->bones[to].name,
                   b3Body_GetMass(a));
    }
}
} // namespace

// The part that holds rig `rig`'s loose piece `loose` (a monster's weapon): the part with a vertex nearest the piece's
// middle in the rest pose (the frame its rig was measured in: the weapon in its hands; the enforcer's rifle, held in
// both, his left forearm's). -1: none.
int looseHolder(const ragdoll::Rig& rig, int loose)
{
    const ragdoll::Bone& piece = rig.bones[loose];
    if (piece.points.empty())
    {
        return -1;
    }
    glm::vec3 mid{0.f};
    for (const glm::vec3& p : piece.points)
    {
        mid += p;
    }
    mid /= static_cast<float>(piece.points.size());
    int   best  = -1;
    float bestD = 1e30f;
    for (int o = 0; o < rig.numBones; o++)
    {
        if (rig.bones[o].joint == ragdoll::Joint::Loose ||
            (rig.looseInHands && ZA_STRNCMP(rig.bones[o].name, "forearm", 7) != 0)) // (held in a hand: Rig::looseInHands)
        {
            continue;
        }
        for (const glm::vec3& p : rig.bones[o].points)
        {
            const float d = glm::distance(p, mid);
            if (d < bestD)
            {
                bestD = d;
                best  = o;
            }
        }
    }
    return best;
}

namespace
{

// createRagdoll's working state, from phase to phase (createRagdoll below: its phases in the order they run).
struct CreateWork
{
    qmodel_t*                               model{};
    const ragdoll::Rig*                     rig{};
    RagdollBodies*                          r{nullptr};
    float                                   mass{};
    float                                   friction{};
    int                                     frame{};
    int                                     pose{};
    float                                   progress{};
    int                                     prevPose{};
    int                                     drawnPose{};
    glm::vec3                               drawnOrigin{};
    glm::quat                               turn{};
    glm::vec3                               origin{};
    float                                   k{};
    float                                   inherit{};
    bool                                    own{};
    glm::vec3                               walk{};
    glm::vec3                               entVel{};
    bool                                    headless{};
    za::Array<float, ragdoll::maxBones>     volumes{};
    float                                   volume{};
    float                                   density{};
    bool                                    weld{};
    za::Array<int, ragdoll::maxBones>       heldBy{};
    float                                   jointFriction{};
    float                                   stiffness{};
    za::Array<b3JointId, ragdoll::maxBones> joints{};
};

// Where each bone is drawn now: its frame's, an armed humanoid's arms where its posed arms were drawn (vr_agarms: on
// its weapons, not the frame's arms; a listen server's own drawing): the weapon then stays on its drawn hand as the
// ragdoll takes over (vr_hitreact.cpp ragdollProps), and a tug's hold on it stays under the hand that took it.
auto drawnBoneOf(const CreateWork& w, int num)
{
    return [&w, num](int b, glm::quat& rot, glm::vec3& pos)
    {
        ragdoll::bonePose(*w.rig, w.drawnPose, b, rot, pos);
        if (w.rig->authored && rig2::drawnBone(num, b, rot, pos, true))
        {
            return; // (where the authored rig drew it, its arms on its weapons too: vr_rig2_game.cpp)
        }
        (void)agarms::drawnArmBone(num, w.model, *w.rig, b, rot, pos);
    };
}

// Where the frame has each bone, and how the animation moved it over its last frame (vr_ragdoll_inherit).
void createRagdollPose(CreateWork& w, edict_t* ent, int num, bool now)
{
    qmodel_t*&           model = w.model;
    const ragdoll::Rig*& rig   = w.rig;
    RagdollBodies&       r     = *w.r;
    int&                 frame = w.frame;
    frame                      = static_cast<int>(ent->v.frame);
    int& pose                  = w.pose;
    pose                       = ragdoll::poseOfFrame(model, frame);
    float& progress            = w.progress;
    progress                   = ragdoll::deathProgress(*rig, frame);
    // (A mapper's corpse, or one put at its death's end, lay still: none of its animation's motion.)
    const bool still    = fieldFloatOr(ent, fields().vr_corpse_placed, 0.f) != 0.f ||
                          (num < static_cast<int>(world->corpseWatch.size()) &&
                           world->corpseWatch[static_cast<za::SizeT>(num)].settled);
    int&       prevPose = w.prevPose;
    prevPose            = progress > 0.f && !still ? ragdoll::poseOfFrame(model, frame - 1) : pose;
    // Where the client draws him now: as his frame has just changed (this server frame), still the frame before (its
    // lerp to this one not begun); else this frame. The parts are made there, moving as the animation went on (the
    // switch unseen: the ragdoll's first frame is the animated mesh's last; vr_debug_ragdoll compares them).
    const bool justChanged = num < static_cast<int>(world->corpseWatch.size()) &&
                             world->corpseWatch[static_cast<za::SizeT>(num)].changed >= 0.0 &&
                             qcvm->time - world->corpseWatch[static_cast<za::SizeT>(num)].changed < 1e-6;
    int&       drawnPose   = w.drawnPose;
    drawnPose              = progress > 0.f && justChanged ? prevPose : pose;
    // (And where it was drawn: the frame before's origin, his death code may have moved him with the frame: ai_back.)
    glm::vec3& drawnOrigin = w.drawnOrigin;
    drawnOrigin       = drawnPose != pose ? world->corpseWatch[static_cast<za::SizeT>(num)].last : vec(ent->v.origin);
    glm::quat& turn   = w.turn;
    turn              = glm::angleAxis(glm::radians(ent->v.angles[1]), glm::vec3{0.f, 0.f, 1.f});
    r.turn            = turn;
    glm::vec3& origin = w.origin;
    origin            = vec(ent->v.origin);
    float& k          = w.k;
    k                 = r.scale / world->m2u; // rest units -> body metres
    float& inherit    = w.inherit;
    inherit           = za::clamp(tune(ent, Tune::Inherit), 0.f, 2.f) / 0.1f; // (a frame is 0.1 s)
    // Beheaded (now: ragdollCutLimb): its own motion (its walk, ownMotion: a stepping monster's
    // velocity is none) kept apart from what this frame added to its velocity (the blow's knock), which a head pop scales.
    bool& own         = w.own;
    own               = now && num < static_cast<int>(world->motion.size());
    glm::vec3& walk   = w.walk;
    walk              = own ? ownMotion(num) : glm::vec3{0.f};
    glm::vec3& entVel = w.entVel;
    entVel = own ? walk + vec(ent->v.velocity) - world->motion[static_cast<za::SizeT>(num)].vel : vec(ent->v.velocity);
    // A loose piece the frame hides (all its vertices at one point: the grunt's shotgun in his death frames, dropped as
    // a weapon of its own, vr_monstermods.cpp) gets no body and stays hidden (published collapsed): the last ones. Nor
    // does one nothing ever draws (Rig::undrawn: the armed grunt's, who dropped the gun he held), but in a knocked-down
    // one, whose arms were set with it.
    r.count        = rig->numBones;
    bool& headless = w.headless;
    headless = fieldFloatOr(ent, fields().vr_headless, 0.f) != 0.f || fieldFloatOr(ent, fields().vr_limbcut, 0.f) != 0.f;
    while (r.count > 1 && rig->bones[r.count - 1].joint == ragdoll::Joint::Loose &&
           (now || headless || rig->hideLoose || ragdoll::collapsed(*rig, pose, r.count - 1) ||
            (!knockedDown(ent) && (rig->undrawn & (1u << (r.count - 1))))))
    {
        r.count--;
    }
}

// The parts' shapes and volumes first (their density: vr_ragdoll_mass over the body's; a loose piece weighs
// looseMass): each part's hull of its vertices (boneHull).
void createRagdollParts(CreateWork& w, edict_t* ent, int num, Slot& s, bool now)
{
    const ragdoll::Rig*&                            rig         = w.rig;
    RagdollBodies&                                  r           = *w.r;
    float&                                          mass        = w.mass;
    float&                                          friction    = w.friction;
    int&                                            pose        = w.pose;
    int&                                            prevPose    = w.prevPose;
    glm::vec3&                                      drawnOrigin = w.drawnOrigin;
    glm::quat&                                      turn        = w.turn;
    float&                                          k           = w.k;
    float&                                          inherit     = w.inherit;
    bool&                                           own         = w.own;
    glm::vec3&                                      walk        = w.walk;
    glm::vec3&                                      entVel      = w.entVel;
    za::Array<const b3HullData*, ragdoll::maxBones> hulls{};
    za::Array<float, ragdoll::maxBones>&            volumes = w.volumes;
    float&                                          volume  = w.volume;
    volume                                                  = 0.f;
    for (int b = 0; b < r.count; b++)
    {
        const ragdoll::Bone& bone          = rig->bones[b];
        const auto           fit           = fittedBone(*rig, b, k);
        hulls[static_cast<za::SizeT>(b)]   = fit.hull;
        volumes[static_cast<za::SizeT>(b)] = fit.volume;
        volume += bone.joint == ragdoll::Joint::Loose ? 0.f : fit.volume;
    }
    constexpr float looseMass = 3.f; // kg: a loose piece (his shotgun)
    float&          density   = w.density;
    density                   = mass / za::max(volume, 1e-6f);
    // Knocked down or staggering, alive: its weapon (a loose piece) made in the hand that holds it,
    // where that hand holds it in the rest pose (looseHolder: the part nearest it there), not where its frame has it
    // (a pain frame swings it apart from the hands), and welded to that hand below: it follows the hand through every
    // active-ragdoll state (stagger, knockdown, lift, struggle, get-up) as a dead one's weapon is dropped.
    bool& weld                                = w.weld;
    weld                                      = r.knocked;
    za::Array<int, ragdoll::maxBones>& heldBy = w.heldBy;
    for (int b = 0; b < r.count; b++)
    {
        heldBy[static_cast<za::SizeT>(b)] = weld && rig->bones[b].joint == ragdoll::Joint::Loose ? looseHolder(*rig, b) : -1;
    }

    const auto drawnBone = drawnBoneOf(w, num);
    for (int b = 0; b < r.count; b++)
    {
        const ragdoll::Bone& bone = rig->bones[b];
        const int src = heldBy[static_cast<za::SizeT>(b)] >= 0 ? heldBy[static_cast<za::SizeT>(b)] : b; // (its pose's)
        glm::quat rot, prot;
        glm::vec3 pos, ppos;
        ragdoll::bonePose(*rig, pose, src, rot, pos);
        ragdoll::bonePose(*rig, prevPose, src, prot, ppos);
        glm::quat drot;
        glm::vec3 dpos;
        drawnBone(src, drot, dpos);
        b3BodyDef def      = b3DefaultBodyDef();
        def.userData       = userOf(num);
        def.type           = b3_dynamicBody;
        def.position       = world->toM(drawnOrigin + turn * (dpos * r.scale));
        def.rotation       = toB3(glm::normalize(turn * drot));
        def.linearDamping  = 0.05f;
        def.angularDamping = za::max(tune(ent, Tune::Damping), 0.f);
        // Its motion: the middle of its vertices from the previous frame's place to this one's, and its turn.
        glm::vec3 mid{0.f};
        for (const glm::vec3& p : bone.points)
        {
            mid += p;
        }
        mid /= static_cast<float>(za::max<za::SizeT>(bone.points.size(), 1));
        const glm::vec3 now = turn * ((rot * mid + pos) * r.scale), before = turn * ((prot * mid + ppos) * r.scale);
        def.linearVelocity    = world->toM(entVel + (now - before) * inherit);
        const glm::quat dq    = glm::normalize(turn * (rot * glm::inverse(prot)) * glm::inverse(turn));
        const float     angle = 2.f * za::acos(za::clamp(za::abs(dq.w), 0.f, 1.f));
        const glm::vec3 im{dq.x, dq.y, dq.z};
        const glm::vec3 axis = glm::length(im) > 1e-6f ? glm::normalize(im) * (dq.w < 0.f ? -1.f : 1.f) : glm::vec3{0.f};
        def.angularVelocity = b3v(axis * (angle * inherit));
        if (own)
        {
            r.ownLin[static_cast<za::SizeT>(b)] = glmv(world->toM(walk + (now - before) * inherit));
            r.ownAng[static_cast<za::SizeT>(b)] = axis * (angle * inherit);
        }
        const b3BodyId body               = b3CreateBody(world->id, &def);
        r.body[static_cast<za::SizeT>(b)] = body;

        // (Its own parts meet each other: catCorpse in its mask, no group, shouldCollide's selfMeets deciding which,
        // and whether other ragdolls' parts meet them, vr_ragdoll_collide_each.)
        // (catGun: its own held weapon's shape, vr_box3d_gunbody.cpp.)
        b3ShapeDef sd            = shapeDef(num, catCorpse, s.corpseMask | catCorpse | catGun);
        sd.enableCustomFiltering = true; // (shouldCollide: thrown things, vr_corpse_collide_thrown; what it is made in)
        sd.enablePreSolveEvents  = true;
        sd.enableHitEvents       = true; // (a knocked-down monster's fall damage: touches, callFalls)
        sd.baseMaterial.friction = friction;
        sd.density = bone.joint == ragdoll::Joint::Loose ? looseMass / za::max(volumes[static_cast<za::SizeT>(b)], 1e-6f)
                                                         : density;
        if (const b3HullData* hull = hulls[static_cast<za::SizeT>(b)])
        {
            b3CreateHullShape(body, &sd, hull);
        }
        else if (bone.capsule <= 0.f)
        {
            const b3BoxHull box = b3MakeCubeHull(1.f * k); // (no vertices: never so, but never a part without mass)
            b3CreateHullShape(body, &sd, &box.base);
        }
        if (bone.capsule > 0.f)
        {
            const glm::vec3 a = bone.pivot * k, c = bone.end * k;
            const b3Capsule capsule{b3Vec3{a.x, a.y, a.z}, b3Vec3{c.x, c.y, c.z}, bone.capsule * k};
            b3CreateCapsuleShape(body, &sd, &capsule);
        }
    }
    s.body = r.body[0];
}

// The joints, at the rig's pivots: where the parent and the child have it in this frame (between them: the
// animation's limbs stretch a little), in each one's rest space; their frames' z the bone's rest direction (a
// ball: its cone about it) or the hinge's axis.
void createRagdollJoints(CreateWork& w, edict_t* ent, int num)
{
    const ragdoll::Rig*& rig                           = w.rig;
    RagdollBodies&       r                             = *w.r;
    float&               k                             = w.k;
    const auto           drawnBone                     = drawnBoneOf(w, num);
    float&               jointFriction                 = w.jointFriction;
    jointFriction                                      = za::max(tune(ent, Tune::JointFriction), 0.f);
    float& stiffness                                   = w.stiffness;
    stiffness                                          = za::max(tune(ent, Tune::JointStiffness), 0.f);
    const float                              limitsAll = za::clamp(tune(ent, Tune::Limits), 0.05f, 3.f);
    za::Array<b3JointId, ragdoll::maxBones>& joints    = w.joints;
    za::fill(joints, b3_nullJointId);
    for (int b = 0; b < r.count; b++)
    {
        const ragdoll::Bone& bone = rig->bones[b];
        if (bone.parent < 0 || (bone.joint != ragdoll::Joint::Ball && bone.joint != ragdoll::Joint::Hinge))
        {
            continue;
        }
        glm::quat rp, rc;
        glm::vec3 tp, tc;
        drawnBone(bone.parent, rp, tp);
        drawnBone(b, rc, tc);
        const glm::vec3 at       = ((rp * bone.pivot + tp) + (rc * bone.pivot + tc)) * 0.5f;
        const glm::vec3 inParent = glm::inverse(rp) * (at - tp) * k, inChild = glm::inverse(rc) * (at - tc) * k;
        const glm::quat frameA = ragpose::jointFrameA(bone),
                        frameB = ragpose::jointFrameB(
                            bone); // (a hinge's axis, else the bone's rest direction: z; the authored rig's cone round its middle)
        const float limits  = limitsAll * groupLimits(bone); // (vr_ragdoll_limits_<group>: 1 each by default)
        const auto  setBase = [&](b3JointDef& base)
        {
            base.bodyIdA     = r.body[static_cast<za::SizeT>(bone.parent)];
            base.bodyIdB     = r.body[static_cast<za::SizeT>(b)];
            base.localFrameA = b3Transform{b3v(inParent), toB3(frameA)};
            base.localFrameB = b3Transform{b3v(inChild), toB3(frameB)};
            // Corpses need shoulder contact too: the upper arm is directly jointed to the chest.
            // preSolve exempts the socket itself, so its necessary joint overlap cannot fight the constraint.
            base.collideConnected = !r.knocked &&
                                    !bone.framed && // (the authored rig: on its clavicle, its chest no neighbour)
                                    ZA_STRNCMP(bone.name, "upperarm", 8) == 0;
        };
        if (bone.joint == ragdoll::Joint::Ball)
        {
            b3SphericalJointDef jd = b3DefaultSphericalJointDef();
            setBase(jd.base);
            jd.enableConeLimit                = true;
            jd.coneAngle                      = za::min(bone.cone * limits, 0.5f * glm::pi<float>());
            jd.coneAngleY                     = bone.coneY > 0.f ? za::min(bone.coneY * limits, 0.5f * glm::pi<float>())
                                                                 : 0.f; // (the authored rig's ellipse)
            jd.enableTwistLimit               = true;
            jd.lowerTwistAngle                = -za::min(bone.twist * limits, 0.99f * glm::pi<float>());
            jd.upperTwistAngle                = za::min(bone.twist * limits, 0.99f * glm::pi<float>());
            jd.enableMotor                    = jointFriction > 0.f;
            jd.maxMotorTorque                 = jointFriction;
            jd.enableSpring                   = stiffness > 0.f; // (towards the rest pose: how he stood)
            jd.hertz                          = stiffness;
            jd.dampingRatio                   = 1.f;
            joints[static_cast<za::SizeT>(b)] = b3CreateSphericalJoint(world->id, &jd);
        }
        else
        {
            b3RevoluteJointDef jd = b3DefaultRevoluteJointDef();
            setBase(jd.base);
            jd.enableLimit                    = true;
            jd.lowerAngle                     = za::max(bone.lower * limits, -0.99f * glm::pi<float>());
            jd.upperAngle                     = za::min(bone.upper * limits, 0.99f * glm::pi<float>());
            jd.enableMotor                    = jointFriction > 0.f;
            jd.maxMotorTorque                 = jointFriction;
            jd.enableSpring                   = stiffness > 0.f;
            jd.hertz                          = stiffness;
            jd.dampingRatio                   = 1.f;
            joints[static_cast<za::SizeT>(b)] = b3CreateRevoluteJoint(world->id, &jd);
        }
    }
}

// Knocked down: a loose piece (his gun) welded where it is to the hand that holds it (made there
// above: heldBy); one with no holder found, to the part nearest it.
void createRagdollWeld(CreateWork& w, int num)
{
    const ragdoll::Rig*&                 rig       = w.rig;
    RagdollBodies&                       r         = *w.r;
    int&                                 drawnPose = w.drawnPose;
    za::Array<float, ragdoll::maxBones>& volumes   = w.volumes;
    float&                               density   = w.density;
    bool&                                weld      = w.weld;
    za::Array<int, ragdoll::maxBones>&   heldBy    = w.heldBy;
    if (weld)
    {
        for (int b = 0; b < r.count; b++)
        {
            if (rig->bones[b].joint != ragdoll::Joint::Loose)
            {
                continue;
            }
            if (const int holder = heldBy[static_cast<za::SizeT>(b)]; holder >= 0)
            {
                weldLoose(r, num, b, holder, volumes[static_cast<za::SizeT>(b)], density, true);
                continue;
            }
            glm::quat lr;
            glm::vec3 lt;
            ragdoll::bonePose(*rig, drawnPose, b, lr, lt);
            glm::vec3 mid{0.f};
            for (const glm::vec3& p : rig->bones[b].points)
            {
                mid += p;
            }
            mid         = lr * (mid / static_cast<float>(za::max<za::SizeT>(rig->bones[b].points.size(), 1))) + lt;
            int   best  = -1;
            float bestD = 1e30f;
            for (int o = 0; o < r.count; o++)
            {
                if (rig->bones[o].joint == ragdoll::Joint::Loose)
                {
                    continue;
                }
                glm::quat orot;
                glm::vec3 opos;
                ragdoll::bonePose(*rig, drawnPose, o, orot, opos);
                for (const glm::vec3& p : rig->bones[o].points)
                {
                    const float d = glm::distance(orot * p + opos, mid);
                    if (d < bestD)
                    {
                        bestD = d;
                        best  = o;
                    }
                }
            }
            if (best >= 0)
            {
                weldLoose(r, num, b, best, volumes[static_cast<za::SizeT>(b)], density, false);
            }
        }
    }
}

// Made in another ragdoll: they pass through each other until clear (ragdollsInside).
void createRagdollOverlaps(CreateWork& w, int num, Slot& s)
{
    RagdollBodies& r  = *w.r;
    auto&          in = world->overlapScratch;
    in.clear();
    if (vr_ragdoll_collide_each.value &&
        za::anyOf(world->ragdolls.begin(), world->ragdolls.end(), [num](const RagdollBodies& o) {
        return o.num > 0 && o.num != num;
    }))
    {
        corpsesIn(r, in);
    }
    for (const RagdollBodies& o : world->ragdolls)
    {
        if (vr_ragdoll_collide_each.value && o.num > 0 && o.num != num &&
            za::anyOf(in.begin(), in.end(), [&o](int n) { return n == o.num; }))
        {
            world->ragdollsInside.pushBack(World::RagdollPair{.a = num, .b = o.num});
            if (vr_debug_ragdoll.value)
            {
                Con_Printf("ragdoll: %d made in ragdoll %d: they pass through each other until clear\n", num, o.num);
            }
        }
    }
    for (int b = 0; b < r.count; b++)
    {
        Slot part = s; // (noteCorpseInside reads the slot's body: each part's in turn)
        part.body = r.body[static_cast<za::SizeT>(b)];
        noteCorpseInside(num, part);
    }
    // (A blast that has just killed him throws him at the end of createRagdoll: after his active death has begun, so
    // its muscles are weakened by it and its start doesn't take the throw back.)
}

void createRagdollStart(CreateWork& w, edict_t* ent, int num, Slot& s, bool now)
{
    const ragdoll::Rig*&                     rig           = w.rig;
    RagdollBodies&                           r             = *w.r;
    float&                                   mass          = w.mass;
    int&                                     frame         = w.frame;
    int&                                     pose          = w.pose;
    float&                                   progress      = w.progress;
    int&                                     drawnPose     = w.drawnPose;
    glm::vec3&                               drawnOrigin   = w.drawnOrigin;
    glm::vec3&                               origin        = w.origin;
    bool&                                    headless      = w.headless;
    float&                                   volume        = w.volume;
    float&                                   jointFriction = w.jointFriction;
    float&                                   stiffness     = w.stiffness;
    za::Array<b3JointId, ragdoll::maxBones>& joints        = w.joints;
    ent->v.velocity[0] = ent->v.velocity[1] = ent->v.velocity[2] = 0.f;
    s.origin                                                     = origin;
    s.asleep                                                     = false;
    // Beheaded before (a saved game's): made headless again.
    if (headless)
    {
        // Its limbs cut off before (Limb gore: .vr_limbcut, the bones; read first: each cut writes it): each cut's
        // joint (a cut bone whose parent wasn't).
        const auto limbs = static_cast<za::U32>(za::max(fieldFloatOr(ent, fields().vr_limbcut, 0.f), 0.f));
        if (rig->head >= 0 && fieldFloatOr(ent, fields().vr_headless, 0.f) != 0.f)
        {
            (void)cutLimb(r, ent, rig->head, nullptr);
        }
        for (int b = 1; b < r.count; b++)
        {
            const int parent = rig->bones[b].parent;
            if ((limbs & (1u << b)) && parent >= 0 && !(limbs & (1u << parent)) && !partCut(r, b))
            {
                (void)cutLimb(r, ent, b, nullptr);
            }
        }
    }
    r.joints         = joints;
    r.jointFriction  = jointFriction;
    r.jointStiffness = stiffness;
    // An active death (vr_ragdoll_active): his body plays his death animation from here (startActiveDeath).
    if (activeDeath(ent, num, progress))
    {
        startActiveDeath(ent, num, r, joints.data(), drawnOrigin, drawnPose != pose ? frame - 1 : frame, jointFriction, stiffness);
    }
    // A limb cut off as he dies (ragdollCutLimb, made now): killed standing by it, driven from his death animation's
    // start (startCutDeath); dying already, from the frame he is in, as an active death.
    // (His head cut off or popped (deaths2): a collapse from there that twitches once down; limp as before with
    // vr_ragdoll_active_twitch 0.)
    const bool headCut = cutDeathJoint >= 0 && cutDeathJoint == rig->head;
    if (!r.active.on && now && cutDeathJoint >= 0 && (!headCut || vr_ragdoll_active_twitch.value > 0.f) &&
        progress < 1.f && rig->deaths > 0 && vr_ragdoll_active.value != 0.f &&
        vr_ragdoll_active_dismember.value != 0.f && ent->v.health <= 0.f && activeClassOf(ent))
    {
        if (progress < 0.f || headCut)
        {
            startCutDeath(ent, num, r, joints.data(), drawnOrigin, frame, jointFriction, stiffness, headCut);
        }
        else
        {
            startActiveDeath(ent, num, r, joints.data(), drawnOrigin, drawnPose != pose ? frame - 1 : frame, jointFriction, stiffness);
        }
    }
    // Its neck snapped before (a saved game's): loose again (ragdollNeckSnapped).
    if (fieldFloatOr(ent, fields().vr_necksnapped, 0.f) != 0.f)
    {
        (void)qvr::box3d::loosenNeck(r, ent);
    }
    // Its limbs taken by hand (vr_ragdoll_grab; QC's VR_Ragdoll_Handtouch), unless the QC gave it a hand touch of its own.
    if (const func_t touch = bindings().Ragdoll_Handtouch;
        touch && fields().handtouch >= 0 && !fieldFunc(ent, fields().handtouch))
    {
        fieldInt(ent, fields().handtouch) = static_cast<int>(touch);
        edictindex::fieldStored(ent, fields().handtouch);
    }
    if (vr_debug_ragdoll.value)
    {
        Con_Printf("ragdoll: %d %s limp at frame %d (%.0f%% of its death; made in pose %d%s): %d parts, %.1f kg, %.0f litres, %d ragdolls\n",
                   num,
                   PR_GetString(ent->v.classname),
                   frame,
                   progress * 100.f,
                   drawnPose,
                   drawnPose != pose ? ", the frame before's" : "",
                   r.count,
                   mass,
                   volume * 1e3f,
                   ragdollCount());
    }
}

} // namespace

// The ragdoll's parts made for `ent` where its frame has them; false (nothing made) without a rig. `now`: made at once
// from whatever frame it is in (beheaded: ragdollCutLimb), its loose piece hidden (what it held: its death code drops it).
RagdollResult createRagdoll(edict_t* ent, int num, Slot& s, bool now)
{
    CreateWork w;
    QVR_TRACY_SCOPE(tracyScope, "ragdoll create");
    qmodel_t*& model         = w.model;
    model                    = modelOf(ent);
    const ragdoll::Rig*& rig = w.rig;
    rig                      = ragdoll::rigFor(model);
    if (!rig)
    {
        return RagdollResult::Refused;
    }
    // A dead player's avatar doll: in his own body's proportions (his arms, his shoulders; its owner by its colours).
    rig = qvr::mpavatar::serverDollRig(rig,
                                       static_cast<int>(ent->v.colormap),
                                       za::clamp(1.f + fieldVec(ent, fields().model_scale).x, 0.25f, 4.f));
    // All deaths use the same replacement policy as knockdowns. A full pool must not
    // strand a newly killed monster in its animated death pose.
    if (ragdollCount() >= static_cast<int>(za::max(1.f, vr_ragdoll_max.value)))
    {
        if (roomRefused(num))
        {
            return RagdollResult::Refused; // (refused once: a corpse till it is gone)
        }
        if (world->syncingEntities)
        {
            // In syncEntities' edict loop: QC (which removes and spawns edicts, and kills) runs after it; the ragdoll
            // is made the next frame.
            if (!world->roomWanted)
                world->roomWanted = num;
            return RagdollResult::Pending;
        }
        if (!makeRagdollRoom(ent))
        {
            world->roomRefused.pushBack(num);
            return RagdollResult::Refused;
        }
    }
    // Immediate knockdowns and cuts keep their old collider until admission succeeds.
    if (s.kind != Kind::None)
        destroyBody(s);
    int index = -1;
    for (int i = 0; i < static_cast<int>(world->ragdolls.size()); i++)
    {
        if (world->ragdolls[static_cast<za::SizeT>(i)].num == 0)
        {
            index = i;
            break;
        }
    }
    if (index < 0)
    {
        index = static_cast<int>(world->ragdolls.size());
        world->ragdolls.emplaceBack();
    }
    // Reused slots were already reset by destroyBody.
    w.r              = &world->ragdolls[static_cast<za::SizeT>(index)];
    RagdollBodies& r = *w.r;
    ++world->liveRagdolls;
    r.num = num;
    r.rig = rig;
    // Its model's scale (a mapper's model_scale on the monster; uniform: its x), as it is drawn.
    r.scale         = za::clamp(1.f + fieldVec(ent, fields().model_scale).x, 0.25f, 4.f);
    r.born          = qcvm->time;
    r.knocked       = knockedDown(ent);
    r.standMin      = vec(ent->v.mins);
    r.standMax      = vec(ent->v.maxs);
    float& mass     = w.mass;
    float& friction = w.friction;
    mass            = za::max(tune(ent, Tune::Mass), 1.f);
    friction        = za::max(tune(ent, Tune::Friction), 0.f);

    s.kind = Kind::Corpse;
    markSlotActive(num);
    s.model          = model;
    s.frame          = static_cast<int>(ent->v.frame);
    s.corpseMode     = corpseMode();
    s.corpseMask     = corpseMask();
    s.corpseFitted   = true;
    s.corpseDynamic  = true;
    s.massSetting    = mass;
    s.corpseFriction = friction;
    s.ragdoll        = index;
    s.born           = qcvm->time;
    // (Tracy: each step's share of a rig's making, perf2)
    {
        QVR_TRACY_SCOPE(tracyPose, "ragdoll create: pose");
        createRagdollPose(w, ent, num, now);
    }
    {
        QVR_TRACY_SCOPE(tracyParts, "ragdoll create: parts");
        createRagdollParts(w, ent, num, s, now);
    }
    {
        QVR_TRACY_SCOPE(tracyJoints, "ragdoll create: joints, weld");
        createRagdollJoints(w, ent, num);
        createRagdollWeld(w, num);
    }
    {
        QVR_TRACY_SCOPE(tracyGear, "ragdoll create: pack, guns, blades");
        createRagdollPack(r, ent, num, s); // (its worn backpack on its chest: vr_box3d_wornpack.cpp)
        createRagdollGuns(r, ent, num, s); // (its held weapons on its hands: vr_box3d_gunbody.cpp)
        createRagdollBlades(r);            // (blades stuck in it: added by the server's frame, vr_box3d_bladebody.cpp)
    }
    {
        QVR_TRACY_SCOPE(tracyOverlaps, "ragdoll create: overlaps");
        createRagdollOverlaps(w, num, s);
    }
    {
        QVR_TRACY_SCOPE(tracyStart, "ragdoll create: start");
        createRagdollStart(w, ent, num, s, now);
    }
    // A blast that has just killed him (or hit him as he died) throws him now (blastKilled makes him at once).
    bool blasted = false;
    for (const World::RecentBlast& rb : world->recentBlasts)
    {
        if (rb.damage > 0.f && qcvm->time - rb.time < recentBlastTime)
        {
            blastRagdoll(*w.r, rb.at, rb.damage);
            blasted = true;
        }
    }
    // A mapper's pre-placed corpse (vr_corpse_placed) is converted to a ragdoll when a player approaches, so it must
    // start asleep in its placed pose instead of waking under gravity/floor contacts and visibly jolting. Any shot,
    // blast, grab, kick, or collision wakes the island normally.
    if (!now && !blasted && fieldFloatOr(ent, fields().vr_corpse_placed, 0.f) != 0.f)
    {
        for (int b = 0; b < r.count; b++)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            b3Body_SetLinearVelocity(body, b3Vec3_zero);
            b3Body_SetAngularVelocity(body, b3Vec3_zero);
            b3Body_SetAwake(body, false);
        }
        s.asleep = true;
    }
    return RagdollResult::Created;
}

// A QC's knock (.velocity set: T_Damage, a blast's push) goes to all the parts; a QC's move far away (a teleport) takes
// them along.
// A shove's knockdown, each frame (RagdollBodies::ShoveDrive, set by ragdollShove): its travel and its turn apart.
// - Travel: its middle's level motion along the shove eased to the drive's (speed slowing evenly to none), across it to
//   none (it goes straight away from the shover), every part alike.
// - Turn (until it has turned `angle`, at `time`, and a quarter second more to settle): its parts eased towards turning
//   about its feet (their middle as they are now) at the rate that follows 2u^2 - u^3 of `angle` (u the share of `time`
//   gone: slow to start, fastest past halfway, still turning as it lands), corrected towards that curve by how far its
//   torso (pelvis to head) leans now, never faster than maxSpin; its feet `lag` of the travel behind its middle, its
//   top as far ahead. Their own turning eased to that too (no spin about the vertical, no cartwheels).
// - Over a ledge (until it lands below): its middle kept going along the shove at `speed` (never slower) until it has
//   gone `reach` or dropped below where it stood, and its turn (its parts' about its middle, as one) eased towards
//   `rate` until its torso leans `angle`, then held there, never faster than maxSpin (tipping over the lip flipped it).
// Each part eased a share 1 - e^(-dt / 0.06 s) of the way a frame: driven, not set (its joints still give).
namespace
{
// The level (the world, its doors and walls) pushing back on `body` against `dir` (its faces turned more than 60
// degrees against it) in the last step (`dt` s): N, the sum of its contacts' normal forces. (Also the active drive's,
// ragactive::Context::levelPush: a stagger's carry stopped by a wall.)
[[nodiscard]] float levelPushOn(b3BodyId body, const glm::vec3& dir, float dt)
{
    float                       force = 0.f;
    za::Array<b3ContactData, 8> contacts{};
    const int count = dt > 0.f ? b3Body_GetContactData(body, contacts.data(), static_cast<int>(contacts.size())) : 0;
    for (int i = 0; i < count; i++)
    {
        const b3ContactData& c   = contacts[static_cast<za::SizeT>(i)];
        const bool           isA = B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdA), body);
        if ((b3Shape_GetFilter(isA ? c.shapeIdB : c.shapeIdA).categoryBits & (catWorld | catMover)) == 0u)
        {
            continue;
        }
        for (int k = 0; k < c.manifoldCount; k++)
        {
            const b3Manifold& mf  = c.manifolds[k];
            const glm::vec3   out = isA ? -glmv(mf.normal) : glmv(mf.normal); // (the level's face, out of it)
            if (glm::dot(out, dir) > -0.5f)
            {
                continue;
            }
            for (int q = 0; q < mf.pointCount; q++)
            {
                force += mf.points[q].totalNormalImpulse / dt;
            }
        }
    }
    return force;
}

// ... on all of `r`'s parts.
[[nodiscard]] float levelPushBack(const RagdollBodies& r, const glm::vec3& dir, float dt)
{
    float force = 0.f;
    for (int b = 0; b < r.count; b++)
    {
        force += partCut(r, b) ? 0.f : levelPushOn(r.body[static_cast<za::SizeT>(b)], dir, dt);
    }
    return force;
}
} // namespace

void driveShove(RagdollBodies& r, float dt)
{
    RagdollBodies::ShoveDrive& d = r.shove;
    if (!d.on || dt <= 0.f)
    {
        return;
    }
    // Stopped by a wall (wallglue; his note 2026-11-24: "shoved hard into a wall, they get stuck to it for 1-2 s"): the
    // drive went on driving it along the shove, into the wall, every frame (its travel's catch-up growing the more the
    // wall held it back; its turn about its feet, blocked, held its parts' fall to the turn's), tens of kN against the
    // wall: that much friction held it up off the floor, glued, until the drive gave up (its time and a second more).
    // Once the level pushes back against the shove more than its weight, the drive ends: a ragdoll, it slumps down.
    {
        float weight = 0.f;
        for (int b = 0; b < r.count; b++)
        {
            weight += partCut(r, b) ? 0.f : b3Body_GetMass(r.body[static_cast<za::SizeT>(b)]);
        }
        weight *= world->gravity / world->m2u;
        const float back = levelPushBack(r, d.dir, dt);
        if (weight > 0.f && back > weight)
        {
            d.on = false;
            if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
            {
                Con_Printf("ragdoll: shoved into a wall %.2f s in (it pushed back %.0f N, its weight %.0f N): its drive ended\n",
                           qcvm->time - d.start,
                           back,
                           weight);
            }
            return;
        }
    }
    const float t       = static_cast<float>(qcvm->time - d.start);
    const auto  counted = [&](int b) { return !partCut(r, b) && r.rig->bones[b].joint != ragdoll::Joint::Loose; };
    // Its head (its rig's, else its highest part), for its torso's lean (pelvis to head).
    const auto leanHead = [&]()
    {
        if (r.rig->head >= 0 && r.rig->head < r.count && !partCut(r, r.rig->head))
        {
            return glmv(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(r.rig->head)]));
        }
        glm::vec3 top = glmv(b3Body_GetWorldCenter(r.body[0]));
        for (int b = 0; b < r.count; b++)
        {
            const glm::vec3 p = glmv(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(b)]));
            top               = counted(b) && p.z > top.z ? p : top;
        }
        return top;
    };
    float     mass = 0.f;
    glm::vec3 com{0.f}, vcom{0.f}, feet{0.f}, feetVel{0.f};
    int       nFeet = 0;
    for (int b = 0; b < r.count; b++)
    {
        if (!counted(b))
        {
            continue;
        }
        const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
        const float     m    = b3Body_GetMass(body);
        const glm::vec3 p    = glmv(b3Body_GetWorldCenter(body));
        mass += m;
        com += p * m;
        vcom += glmv(b3Body_GetLinearVelocity(body)) * m;
        if ((r.feet & (1u << b)) != 0u)
        {
            feet += p;
            feetVel += glmv(b3Body_GetLinearVelocity(body));
            nFeet++;
        }
    }
    if (mass <= 0.f)
    {
        d.on = false;
        return;
    }
    com /= mass;
    vcom /= mass;
    const float     g = 1.f - za::exp(-dt / 0.06f);
    const glm::vec3 level{vcom.x, vcom.y, 0.f};
    if (d.ledge)
    {
        // Until it lands below (or 2.5 s): kept going until past the edge, and its turn about the level axis across
        // the shove (its parts' turn about its middle, as one) never faster than maxSpin (tipping over the lip flips it).
        const float gone    = glm::dot(com - d.from, d.dir);
        const bool  dropped = com.z < d.floor - 0.25f;
        if (t > 2.5f || (dropped && za::abs(vcom.z) < 0.3f))
        {
            d.on = false;
            return;
        }
        const float along = glm::dot(level, d.dir);
        // Past the edge (vr_knockdown_shove_ledge_over): its speed along the shove eased down to `over` of the kept
        // speed, so it tips over the lip and drops near the ledge's foot rather than flying on.
        const float cap = d.speed * d.over;
        glm::vec3 add = gone < d.reach && !dropped && along < d.speed ? d.dir * ((d.speed - along) * g) : glm::vec3{0.f};
        if (gone >= d.reach && d.over < 1.f && along > cap)
        {
            add = d.dir * ((cap - along) * g);
        }
        const glm::vec3 axis    = glm::normalize(glm::cross(glm::vec3{0.f, 0.f, 1.f}, d.dir));
        float           spinNum = 0.f, spinDen = 0.f;
        for (int b = 0; b < r.count; b++)
        {
            if (!counted(b))
            {
                continue;
            }
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            glm::vec3      rel  = glmv(b3Body_GetWorldCenter(body)) - com;
            rel -= axis * glm::dot(rel, axis);
            const float m = b3Body_GetMass(body);
            spinNum += m * glm::dot(glm::cross(rel, glmv(b3Body_GetLinearVelocity(body)) - vcom), axis);
            spinDen += m * glm::dot(rel, rel);
        }
        const float spin = spinDen > 1e-6f ? spinNum / spinDen : 0.f;
        // Its torso's lean along the shove turned towards `rate` until it reaches `angle` (then held there), and no
        // faster than maxSpin: eased a share g of the way a frame.
        const glm::vec3 torso    = leanHead() - glmv(b3Body_GetWorldCenter(r.body[0]));
        const float     lean     = za::atan2(glm::dot(torso, d.dir), torso.z);
        const float     want     = za::min(d.rate * t, d.angle);
        const float     wantRate = want < d.angle ? d.rate : 0.f;
        // (ragflail: once it leans its angle its turn is its own, no faster than maxSpin: held there, it flew stiff.)
        d.freed = d.freed || (vr_ragdoll_active_launch_spin.value > 0.f && want >= d.angle && lean >= d.angle - 0.05f);
        const float aimed = d.freed ? za::clamp(spin, -d.maxSpin, d.maxSpin)
                                    : za::clamp(wantRate + 8.f * (want - lean), -d.maxSpin, d.maxSpin);
        const float cut   = d.carryOnly ? 0.f : (aimed - spin) * g;
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b) || (cut == 0.f && add == glm::vec3{0.f}))
            {
                continue;
            }
            const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
            const glm::vec3 p    = glmv(b3Body_GetWorldCenter(body));
            b3Body_SetLinearVelocity(body,
                                     b3v(glmv(b3Body_GetLinearVelocity(body)) + add + glm::cross(axis * cut, p - com)));
            b3Body_SetAngularVelocity(body, b3v(glmv(b3Body_GetAngularVelocity(body)) + axis * cut));
            b3Body_SetAwake(body, true);
        }
        return;
    }
    // How far its torso leans along dir now (rad: 0 upright, a quarter flat, head ahead).
    const glm::vec3 head   = leanHead();
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(r.body[0]));
    const glm::vec3 torso  = head - pelvis;
    const float     lean   = za::atan2(glm::dot(torso, d.dir), torso.z);
    // The travel: the drive's (`speed` slowing evenly over `duration`), plus a pull towards where its pelvis should be by
    // now (the drive's way so far and what its lean has carried it about its feet; friction otherwise keeps it short).
    const float settle = 0.25f;
    const float tt     = za::min(t, d.duration);
    const float planned = d.speed * tt - 0.5f * d.decel * tt * tt + d.pelvisUp * za::sin(za::clamp(lean, 0.f, 1.5707963f));
    const float off     = planned - glm::dot(pelvis - d.pelvis0, d.dir);
    const float travel  = za::clamp(za::max(d.speed - d.decel * t, 0.f) + 4.f * off, 0.f, za::max(d.speed, 1.f) * 1.5f);
    const bool  turning = d.time > 0.f && t < d.time + settle;
    if (!turning && ((t > d.duration && za::abs(off) < 0.05f) || t > d.duration + 1.f))
    {
        d.on = false;
        return;
    }
    if (!turning)
    {
        // (Lying: its middle's level motion eased to `travel` along dir, every part alike.)
        const glm::vec3 shift = d.dir * travel - level;
        for (int b = 0; b < r.count; b++)
        {
            if (!partCut(r, b))
            {
                const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
                b3Body_SetLinearVelocity(body, b3v(glmv(b3Body_GetLinearVelocity(body)) + shift * g));
                b3Body_SetAwake(body, true);
            }
        }
        return;
    }
    // The turn: the curve's lean and rate now.
    const float     u    = za::clamp(t / d.time, 0.f, 1.f);
    const float     want = d.angle * u * u * (2.f - u);
    const float     rate = t < d.time ? d.angle * (4.f * u - 3.f * u * u) / d.time : 0.f;
    const float     gain = 8.f; // 1/s: how hard a lean off the curve is pulled back to it
    const float     spin = za::clamp(rate + gain * (want - lean), -d.maxSpin, d.maxSpin);
    const glm::vec3 axis = glm::normalize(glm::cross(glm::vec3{0.f, 0.f, 1.f}, d.dir)); // (spin > 0: its top along dir)
    const glm::vec3 pivot   = nFeet > 0 ? feet / static_cast<float>(nFeet) : com;
    const float     pivotUp = nFeet > 0 ? feetVel.z / static_cast<float>(nFeet) : 0.f;
    const float     lagNow  = d.lag * (1.f - u);
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId  body   = r.body[static_cast<za::SizeT>(b)];
        const glm::vec3 p      = glmv(b3Body_GetWorldCenter(body));
        const float     share  = d.share[static_cast<za::SizeT>(b)];
        const glm::vec3 target = d.dir * (travel * (1.f + lagNow * (share - d.meanShare) * 2.f)) +
                                 glm::vec3{0.f, 0.f, pivotUp} + glm::cross(axis * spin, p - pivot);
        const glm::vec3 lin    = glmv(b3Body_GetLinearVelocity(body));
        const glm::vec3 ang    = glmv(b3Body_GetAngularVelocity(body));
        b3Body_SetLinearVelocity(body, b3v(lin + (target - lin) * g));
        b3Body_SetAngularVelocity(body, b3v(ang + (axis * spin - ang) * g));
        b3Body_SetAwake(body, true);
    }
}

// vr_debug_ragdoll_wall (wallglue, archive/ROUND25.md): each living knocked-down ragdoll, each frame before its drives:
// what holds it (its shove's drive and phase, its active drive, the throw's pinned feet), its pelvis and head, its
// middle's velocity, its contacts with the level as walls and floors (the force, N, and the friction's), its parts
// awake, and the entity's origin. 2: each part's too.
void traceWallGlue(edict_t* ent, const RagdollBodies& r, float dt)
{
    const float level = vr_debug_ragdoll_wall.value;
    if (level <= 0.f || !knockedDown(ent) || ent->v.health <= 0.f || dt <= 0.f)
    {
        return;
    }
    float     mass = 0.f;
    glm::vec3 vcom{0.f};
    int       awake = 0, parts = 0, nWall = 0, nFloor = 0;
    float     wallForce = 0.f, wallFriction = 0.f, floorForce = 0.f, otherForce = 0.f;
    za::U64   otherCats = 0u;
    int       foreign = 0, nonDynamic = 0; // (joints to a body not its own; parts not dynamic)
    za::Array<float, ragdoll::maxBones> partWall{}, partFloor{};
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
        parts++;
        awake += b3Body_IsAwake(body) ? 1 : 0;
        nonDynamic += b3Body_GetType(body) != b3_dynamicBody ? 1 : 0;
        za::Array<b3JointId, 16> joints{};
        const int                nj = b3Body_GetJoints(body, joints.data(), static_cast<int>(joints.size()));
        for (int j = 0; j < nj; j++)
        {
            const b3JointId jid = joints[static_cast<za::SizeT>(j)];
            const b3BodyId  a = b3Joint_GetBodyA(jid), bb = b3Joint_GetBodyB(jid);
            const b3BodyId  other = B3_ID_EQUALS(a, body) ? bb : a;
            bool            own   = false;
            for (int o = 0; o < r.count && !own; o++)
            {
                own = !partCut(r, o) && B3_ID_EQUALS(r.body[static_cast<za::SizeT>(o)], other);
            }
            foreign += own ? 0 : 1;
        }
        const float m = b3Body_GetMass(body);
        mass += m;
        vcom += glmv(b3Body_GetLinearVelocity(body)) * m;
        za::Array<b3ContactData, 8> contacts{};
        const int count = b3Body_GetContactData(body, contacts.data(), static_cast<int>(contacts.size()));
        for (int i = 0; i < count; i++)
        {
            const b3ContactData& c   = contacts[static_cast<za::SizeT>(i)];
            const bool           isA = B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdA), body);
            const za::U64        cat = b3Shape_GetFilter(isA ? c.shapeIdB : c.shapeIdA).categoryBits;
            if ((cat & (catWorld | catMover)) == 0u) // (the level: the world, its doors and walls)
            {
                for (int k = 0; k < c.manifoldCount; k++)
                {
                    for (int q = 0; q < c.manifolds[k].pointCount; q++)
                    {
                        otherForce += c.manifolds[k].points[q].totalNormalImpulse / dt;
                    }
                }
                otherCats |= cat;
                continue;
            }
            for (int k = 0; k < c.manifoldCount; k++)
            {
                const b3Manifold& mf      = c.manifolds[k];
                float             impulse = 0.f;
                for (int q = 0; q < mf.pointCount; q++)
                {
                    impulse += mf.points[q].totalNormalImpulse;
                }
                if (impulse <= 0.f)
                {
                    continue;
                }
                const float up    = isA ? -mf.normal.z : mf.normal.z; // (the level's face, pointing out of it)
                const float force = impulse / dt;
                if (up > 0.7f)
                {
                    nFloor++;
                    floorForce += force;
                    partFloor[static_cast<za::SizeT>(b)] += force;
                }
                else
                {
                    nWall++;
                    wallForce += force;
                    wallFriction += glm::length(glmv(mf.frictionImpulse)) / dt;
                    partWall[static_cast<za::SizeT>(b)] += force;
                }
            }
        }
    }
    vcom                   = mass > 0.f ? vcom / mass * world->m2u : vcom;
    const glm::vec3 pelvis = world->toU(b3Body_GetWorldCenter(r.body[0]));
    const glm::vec3 head   = r.rig->head >= 0 && r.rig->head < r.count && !partCut(r, r.rig->head)
                                 ? world->toU(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(r.rig->head)]))
                                 : pelvis;
    const float     floor  = ent->v.absmin[2];
    const float     t      = static_cast<float>(qcvm->time - r.born);
    const RagdollBodies::ShoveDrive& d  = r.shove;
    const float                      st = static_cast<float>(qcvm->time - d.start);
    const char* phase = !d.on ? "off" : d.ledge ? "ledge" : (d.time > 0.f && st < d.time + 0.25f) ? "turn" : "travel";
    float       strength = 0.f;
    for (int b = 0; b < r.count && r.active.on; b++)
    {
        strength = za::max(strength, r.active.strength[static_cast<za::SizeT>(b)]);
    }
    Con_Printf(
        "wglue %d t%.3f kd%g shove %s %.2f act %d %s fall%d rise%d stg%d str%.2f pin%x | pelvis %.1f head %.1f up | "
        "v %.0f %.0f %.0f | wall %d %.0f N fric %.0f N | floor %d %.0f N | awake %d/%d | org %.0f %.0f %.0f | other %.0f N "
        "cats %llx joints out %d static %d pelvis at %.1f %.1f %.1f\n",
        NUM_FOR_EDICT(ent),
        t,
        fieldFloatOr(ent, fields().vr_knockdown, 0.f),
        phase,
        d.on ? st : 0.f,
        r.active.on ? 1 : 0,
        r.active.on ? ragactive::modeName(r.active.mode) : "-",
        r.active.fall.on ? 1 : 0,
        r.active.rise.on ? 1 : 0,
        r.active.stagger.on ? 1 : 0,
        strength,
        r.pinned,
        pelvis.z - floor,
        head.z - floor,
        vcom.x,
        vcom.y,
        vcom.z,
        nWall,
        wallForce,
        wallFriction,
        nFloor,
        floorForce,
        awake,
        parts,
        ent->v.origin[0],
        ent->v.origin[1],
        ent->v.origin[2],
        otherForce,
        static_cast<unsigned long long>(otherCats),
        foreign,
        nonDynamic,
        pelvis.x,
        pelvis.y,
        pelvis.z);
    for (int b = 0; b < r.count && level >= 2.f; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
        const glm::vec3 p    = world->toU(b3Body_GetWorldCenter(body));
        const glm::vec3 v    = glmv(b3Body_GetLinearVelocity(body)) * world->m2u;
        Con_Printf("wglue %d   %-10s %.1f up, v %.0f %.0f %.0f, wall %.0f N, floor %.0f N%s\n",
                   NUM_FOR_EDICT(ent),
                   r.rig->bones[b].name,
                   p.z - floor,
                   v.x,
                   v.y,
                   v.z,
                   partWall[static_cast<za::SizeT>(b)],
                   partFloor[static_cast<za::SizeT>(b)],
                   b3Body_IsAwake(body) ? "" : ", asleep");
    }
}
// ---- Concussed stirring (vr_knockdown_stir; his notes 2026-11-13: shoved down they lie almost static, read as dead; then
// "can't see any difference": one small slow move came at most before the get-up) ----
// Lying down alive, from as its fall lands: slow moves on a few joints at once (vr_knockdown_stir_joints), each a turn of one
// joint about where it lay and back (a head turn, a hand's twitch, an arm or a leg drawn in), then a pause; its parts picked
// by weight (vr_knockdown_stir_head, _arms, _legs). Purely visual: the knockdown's timer, get-up and AI are the QC's.
namespace
{
// [0, 1) from `s` (xorshift: each ragdoll its own sequence).
[[nodiscard]] float stirRandom(za::U32& s)
{
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return static_cast<float>(s & 0xFFFFFFu) / 16777216.f;
}

[[nodiscard]] bool boneLeaf(const ragdoll::Rig& rig, int count, int b)
{
    for (int c = 0; c < count; ++c)
    {
        if (rig.bones[c].parent == b)
        {
            return false;
        }
    }
    return true;
}

// The way a bone turns across itself (the struggle's): a hinge about its axis, a ball across its bone.
[[nodiscard]] glm::vec3 acrossAxis(const ragdoll::Bone& bone, int b)
{
    if (bone.joint != ragdoll::Joint::Ball)
    {
        return bone.hinge;
    }
    const glm::vec3 across = glm::cross(bone.end - bone.pivot, (b & 1) ? glm::vec3{0.f, 1.f, 0.f} : glm::vec3{1.f, 0.f, 0.f});
    return glm::length(across) > 1e-4f ? glm::normalize(across) : glm::vec3{0.f, 1.f, 0.f};
}

// Bone `b` one of an armed one's aimed gun arm (vr_agrunt_ragfire: its upper arm, forearm or hand): the aim's, never
// the stirring's (ragfire2: a stirred hand went limp under the wrist's drive, a stirred arm pulled the aim 45 degrees off).
// Its torso, neck and head turned to its target as it lies too (ragfire3, aimBody: a stirred head turn would undo it).
[[nodiscard]] bool aimedArm(const RagdollBodies& r, int b)
{
    const ragactive::Aim& a = r.active.aim;
    if (r.active.on && b >= 0 && b < 32 &&
        ((a.on && (a.bodyBones & (1u << b)) != 0u) || (r.active.goals.owned & (1u << b)) != 0u))
    {
        return true;
    }
    if (!r.active.on || !a.on || a.arm < 0 || a.arm > 1)
    {
        return false;
    }
    const auto& ch = r.active.chain[static_cast<za::SizeT>(a.arm)];
    return b == ch[0] || b == ch[1] || b == a.hand || (ch[1] >= 0 && r.rig->bones[b].parent == ch[1]);
}

// Bone `b`'s stirring kind (0 a head turn, 1 a hand's twitch, 2 an arm, 3 a leg; -1 none: no joint to turn, its chest).
[[nodiscard]] int stirKind(const RagdollBodies& r, int b)
{
    const ragdoll::Bone& bone = r.rig->bones[b];
    if (partCut(r, b) || bone.parent < 0 || partCut(r, bone.parent) ||
        (bone.joint != ragdoll::Joint::Ball && bone.joint != ragdoll::Joint::Hinge))
    {
        return -1;
    }
    if (bone.role == modelmeta::BoneRole::Head)
    {
        return 0;
    }
    const ragactive::Channel channel = ragactive::channelOf(bone);
    const bool               leaf    = boneLeaf(*r.rig, r.count, b);
    if (channel == ragactive::Channel::Arms)
    {
        return leaf ? 1 : 2;
    }
    if (channel == ragactive::Channel::Legs && (bone.joint == ragdoll::Joint::Hinge || !leaf))
    {
        return 3;
    }
    return -1;
}

// A move's turn achieved along the one it asks (deg): its joint now against where it lay, about the move's axis.
[[nodiscard]] float stirAchieved(const RagdollBodies& r, const RagdollBodies::StirMove& m)
{
    const ragdoll::Bone& bone = r.rig->bones[m.bone];
    const glm::quat      qp   = fromB3(b3Body_GetTransform(r.body[static_cast<za::SizeT>(bone.parent)]).q);
    const glm::quat      qb   = fromB3(b3Body_GetTransform(r.body[static_cast<za::SizeT>(m.bone)]).q);
    glm::quat d = glm::normalize(glm::inverse(m.rest) * glm::inverse(qp) * qb); // (its own space, as the turn is)
    if (d.w < 0.f)
    {
        d = -d;
    }
    const float along = glm::degrees(2.f * za::atan2(glm::dot(glm::vec3{d.x, d.y, d.z}, m.axis), d.w));
    return m.angle < 0.f ? -along : along;
}

// How far (rad, up to `want`) bone `bone`'s joint, at `rel` (its turn in its parent; identity its bind pose), may turn
// about `axis` (its own space) `way`: within 90% of its limits (a hinge's range; a ball's cone about its bone and its
// twist), or, lying past that already, no further out. In 2 degree steps.
[[nodiscard]] float stirRoom(const ragdoll::Bone& bone, const glm::quat& rel, const glm::vec3& axis, float way, float want)
{
    const glm::vec3 along = glm::length(bone.end - bone.pivot) > 1e-4f ? glm::normalize(bone.end - bone.pivot)
                                                                       : glm::vec3{0.f, 0.f, 1.f};
    // Its limits' measures at `q`: how far past each it is (rad; <= 0 within).
    const auto over = [&](const glm::quat& q, float& a, float& c)
    {
        if (bone.joint == ragdoll::Joint::Hinge)
        {
            const float bent = 2.f * za::atan2(glm::dot(glm::vec3{q.x, q.y, q.z}, bone.hinge), q.w);
            const float lo = za::min(bone.lower, bone.upper), hi = za::max(bone.lower, bone.upper);
            a = za::max(bent - hi * 0.9f, lo * 0.9f - bent);
            c = -1.f;
            return;
        }
        const glm::vec3 dir = q * along;
        a = bone.cone > 0.f ? za::acos(za::clamp(glm::dot(dir, along), -1.f, 1.f)) - bone.cone * 0.9f : -1.f;
        const float twist = 2.f * za::atan2(glm::dot(glm::vec3{q.x, q.y, q.z}, along), q.w);
        c                 = bone.twist > 0.f ? za::abs(twist) - bone.twist * 0.9f : -1.f;
    };
    float a0 = 0.f, c0 = 0.f;
    over(rel, a0, c0);
    constexpr float step = 0.034906585f; // 2 deg
    float           got  = 0.f;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float t = step; t <= want + 1e-4f; t += step)
    {
        glm::quat q = glm::normalize(rel * glm::angleAxis(way * t, axis));
        if (q.w < 0.f)
        {
            q = -q;
        }
        float a = 0.f, c = 0.f;
        over(q, a, c);
        if ((a > 0.f && a > a0 - 1e-4f) || (c > 0.f && c > c0 - 1e-4f))
        {
            break;
        }
        got = t;
    }
    return got;
}

// Move `i` now: the one going on until its end, then a pause, then the next (its bone by its part's weight, its turn).
void stirPick(RagdollBodies& r, int i, double now, float strength)
{
    RagdollBodies::Stir&     s     = r.stir;
    RagdollBodies::StirMove& m     = s.move[static_cast<za::SizeT>(i)];
    const float              rate  = za::clamp(vr_knockdown_stir_rate.value, 0.1f, 12.f);
    const float              pause = za::clamp(vr_knockdown_stir_pause.value, 0.f, 5.f);
    if (m.next < 0.0)
    {
        m.next = now + (0.05 + 0.25 * static_cast<double>(i) + 0.15 * stirRandom(s.seed)) / rate;
    }
    if (m.bone >= 0)
    {
        if (now < m.from + m.length)
        {
            return;
        }
        const float asked = za::abs(glm::degrees(m.angle));
        s.done++;
        s.reachedSum += asked > 0.f ? m.reached / asked : 1.f;
        if (vr_knockdown_debug.value != 0.f)
        {
            Con_Printf("knockdown: %d stirred: %s turned %.1f of %.0f deg (%.2f s after it lay)\n",
                       r.num,
                       r.rig->bones[m.bone].name,
                       m.reached,
                       asked,
                       now - r.born - s.lying);
        }
        m.bone = -1;
        m.next = now + pause * (0.5f + stirRandom(s.seed)) / rate;
    }
    if (now < m.next)
    {
        return;
    }
    // Its part by weight (the head, the arms with their hands, the legs), a joint of it not moving already.
    const float                         weight[] = {za::max(0.f, vr_knockdown_stir_head.value),
                                                    za::max(0.f, vr_knockdown_stir_arms.value),
                                                    za::max(0.f, vr_knockdown_stir_arms.value),
                                                    za::max(0.f, vr_knockdown_stir_legs.value)};
    za::Array<int, ragdoll::maxBones>   pick{};
    za::Array<int, ragdoll::maxBones>   pickKind{};
    za::Array<float, ragdoll::maxBones> pickWeight{};
    int                                 n     = 0;
    float                               total = 0.f;
    for (int b = 1; b < r.count; ++b)
    {
        const int kind = stirKind(r, b);
        if (kind < 0 || weight[kind] <= 0.f || aimedArm(r, b))
        {
            continue;
        }
        bool taken = false;
        for (const RagdollBodies::StirMove& other : s.move)
        {
            taken = taken || other.bone == b;
        }
        if (taken)
        {
            continue;
        }
        // (Each part weighs the same whatever its joints: two arms of two joints each against one head.)
        int same = 0;
        for (int c = 1; c < r.count; ++c)
        {
            same += stirKind(r, c) == kind ? 1 : 0;
        }
        const float w = weight[kind] / static_cast<float>(za::max(same, 1)) * (kind == 1 || kind == 2 ? 0.5f : 1.f);
        pick[static_cast<za::SizeT>(n)]         = b;
        pickKind[static_cast<za::SizeT>(n)]     = kind;
        pickWeight[static_cast<za::SizeT>(n++)] = w;
        total += w;
    }
    if (n == 0 || total <= 0.f)
    {
        m.next = now + 0.3; // (nothing to move on this body: look again soon)
        return;
    }
    float roll = stirRandom(s.seed) * total;
    int   j    = 0;
    while (j < n - 1 && roll >= pickWeight[static_cast<za::SizeT>(j)])
    {
        roll -= pickWeight[static_cast<za::SizeT>(j++)];
    }
    const int            b     = pick[static_cast<za::SizeT>(j)];
    const int            kind  = pickKind[static_cast<za::SizeT>(j)];
    const ragdoll::Bone& bone  = r.rig->bones[b];
    const glm::quat      qp    = fromB3(b3Body_GetTransform(r.body[static_cast<za::SizeT>(bone.parent)]).q);
    const glm::quat      qb    = fromB3(b3Body_GetTransform(r.body[static_cast<za::SizeT>(b)]).q);
    const glm::vec3      along = glm::length(bone.end - bone.pivot) > 1e-4f ? glm::normalize(bone.end - bone.pivot)
                                                                            : glm::vec3{0.f, 0.f, 1.f};
    glm::quat            rel   = glm::normalize(glm::inverse(qp) * qb);
    if (rel.w < 0.f)
    {
        rel = -rel;
    }
    // Its turn at its most (vr_knockdown_stir_deg, 0.6..1 of it): a head turn about its own length (a turn, not a nod), a
    // hand's quick twitch (twice over, a little less), an arm or a leg drawn in (a leg less: heavy, a kick otherwise).
    constexpr float share[] = {1.f, 0.8f, 1.f, 0.7f};
    const float     degrees = za::clamp(vr_knockdown_stir_deg.value, 0.f, 90.f);
    const float     time    = za::clamp(vr_knockdown_stir_time.value, 0.1f, 5.f);
    const float want = glm::radians(za::min(degrees * share[kind] * (0.6f + 0.4f * stirRandom(s.seed)) * strength, 150.f));
    // Its way, within its joint's limits (measured: a head's twist is 20 deg either way, a hand's cone 30: asked blindly,
    // half the turn went into a stop): of a few axes either way, the one with the most room for the turn (at most 90% of
    // the limits), a limb's lifting off the floor rather than pressing into it (measured: those got nothing) when it has
    // room enough. A head turns about its own length (a nod across it if its twist has no room left).
    const glm::vec3 other  = glm::cross(along, acrossAxis(bone, b));
    const glm::vec3 inward = glm::cross(along, glm::inverse(rel) * along); // (towards its bind pose's direction)
    const glm::vec3 axes[] = {along,
                              acrossAxis(bone, b),
                              glm::length(other) > 1e-4f ? glm::normalize(other) : along,
                              glm::length(inward) > 1e-3f ? glm::normalize(inward) : along};
    float           best   = -1.f;
    m.axis                 = acrossAxis(bone, b);
    float sign = 1.f, room = 0.f;
    for (int c = 0; c < 4; ++c)
    {
        if ((c == 0) != (kind == 0) && !(kind == 0 && best < glm::radians(12.f)))
        {
            continue;
        } // (a head: its twist first)
        if (bone.joint == ragdoll::Joint::Hinge && c != 1)
        {
            continue;
        } // (a hinge: only about its axis)
        for (const float way : {1.f, -1.f})
        {
            const float got   = stirRoom(bone, rel, axes[c], way, want);
            const float lift  = way * glm::cross(qb * axes[c], qb * along).z;
            const float score = got + (kind != 0 && lift > 0.2f && got >= want * 0.6f ? want * 0.3f : 0.f) +
                                stirRandom(s.seed) * glm::radians(2.f); // (a tie either way)
            if (score > best)
            {
                best   = score;
                m.axis = axes[c];
                sign   = way;
                room   = got;
            }
        }
    }
    if (room < glm::radians(6.f))
    {
        m.next = now + 0.1; // (at its stops every way: another joint soon)
        return;
    }
    m.angle   = sign * room;
    m.length  = time * (0.7f + 0.6f * stirRandom(s.seed)) * (kind == 1 ? 1.2f : 1.f);
    m.rest    = glm::inverse(qp) * qb;
    m.bone    = b;
    m.kind    = kind;
    m.from    = now;
    m.reached = 0.f;
    s.count++;
    if (s.first < 0.0)
    {
        s.first = now - r.born - s.lying;
    }
    if (vr_knockdown_debug.value != 0.f)
    {
        glm::quat bind = glm::normalize(m.rest);
        if (bind.w < 0.f)
        {
            bind = -bind;
        }
        Con_Printf(
            "knockdown: %d stirs: %s %s, %.0f deg over %.2f s (%.2f s after it lay; %s cone %.0f twist %.0f range "
            "%.0f..%.0f, off its bind pose %.0f deg, framed %d)\n",
            r.num,
            kind == 0   ? "a head turn"
            : kind == 1 ? "a hand's twitch"
            : kind == 2 ? "an arm"
                        : "a leg",
            bone.name,
            glm::degrees(m.angle),
            m.length,
            now - r.born - s.lying,
            bone.joint == ragdoll::Joint::Hinge ? "hinge" : "ball",
            glm::degrees(bone.cone),
            glm::degrees(bone.twist),
            glm::degrees(bone.lower),
            glm::degrees(bone.upper),
            glm::degrees(2.f * za::acos(za::clamp(bind.w, 0.f, 1.f))),
            bone.framed ? 1 : 0);
    }
}

// Move `m`'s turn now (its bone's own space): out and back, eased (a twitch: twice, quick).
[[nodiscard]] glm::quat stirTurn(RagdollBodies::Stir& s, const RagdollBodies::StirMove& m, double now)
{
    const float u     = za::clamp(static_cast<float>((now - m.from) / static_cast<double>(m.length)), 0.f, 1.f);
    const float bump  = za::sin(u * 3.1415927f);
    const float share = m.kind == 1 ? za::abs(za::sin(u * 6.2831853f)) : bump * bump;
    s.most            = za::max(s.most, za::abs(glm::degrees(m.angle * share)));
    return glm::angleAxis(m.angle * share, m.axis);
}

constexpr float stirAfterLanding = 0.15f; // s after its fall lands (the flinch's start) it may stir,
constexpr float stirAfterFall    = 0.7f;  // or this long after its fall began, its pelvis slower than
constexpr float stirStill        = 0.3f;  // this (m/s)

// Each frame: lying down alive (limp, or its fall landed; not shoved along, rising, held, swimming), its moves driven:
// each joint turned towards where it lay times its move's turn, by a torque (a stiff spring near critically damped, the
// joint's friction fed forward and enough of its weight's lever to lift it off the floor, vr_knockdown_stir_force), the
// parent taking the opposite. Not for a corpse, nor one getting up: its moves end at once.
void stirFrame(edict_t* ent, RagdollBodies& r)
{
    RagdollBodies::Stir&    s        = r.stir;
    const float             strength = za::clamp(vr_knockdown_stir.value, 0.f, 10.f);
    const double            now      = qcvm->time;
    const ragactive::State& a        = r.active;
    // (A fall: landed a moment ago, or down and still -- its pelvis slow -- before its landing is told.)
    const bool settled = a.on && a.mode == ragactive::Mode::Falling && now > a.begun + a.fall.since + stirAfterFall &&
                         glm::length(glmv(b3Body_GetLinearVelocity(r.body[0]))) < stirStill;
    const bool lying   = !a.on || a.mode == ragactive::Mode::Limp || settled ||
                         (a.mode == ragactive::Mode::Falling && a.fall.landed >= 0.f &&
                          now > a.begun + a.fall.landed + stirAfterLanding);
    const int  joints  = za::clamp(static_cast<int>(vr_knockdown_stir_joints.value), 1, RagdollBodies::stirMoves);
    if (strength <= 0.f || !knockedDown(ent) || ent->v.health <= 0.f || r.shove.on || !lying ||
        now < r.born + (a.on ? 0.0 : 0.5)) // (limp from its birth, no fall told: a moment for it to land)
    {
        for (RagdollBodies::StirMove& m : s.move)
        {
            m.bone = -1;
            m.next = -1.0; // (again from when it lies)
        }
        s.lying        = -1.0;
        r.active.yield = 0u;
        return;
    }
    za::U32 yield = 0u;
    if (s.seed == 0u)
    {
        s.seed = (static_cast<za::U32>(r.num) * 2654435761u) ^ static_cast<za::U32>(r.born * 977.0) ^ 0x9E3779B9u;
        s.seed = s.seed ? s.seed : 1u;
    }
    if (s.lying < 0.0)
    {
        s.lying = now - r.born;
    }
    const float k        = r.scale / world->m2u; // rest units -> metres
    const float friction = tune(ent, Tune::JointFriction);
    const float force    = za::clamp(vr_knockdown_stir_force.value, 0.f, 10.f);
    for (int i = 0; i < RagdollBodies::stirMoves; ++i)
    {
        RagdollBodies::StirMove& m = s.move[static_cast<za::SizeT>(i)];
        if (i >= joints)
        {
            m.bone = -1;
            continue;
        }
        stirPick(r, i, now, strength);
        const int b = m.bone;
        if (b < 0)
        {
            continue;
        }
        const ragdoll::Bone& bone = r.rig->bones[b];
        if (partCut(r, b) || partCut(r, bone.parent) || aimedArm(r, b)) // (an aim begun on it: the aim's now)
        {
            m.bone = -1;
            continue;
        }
        yield |= 1u << b;
        const b3BodyId  body   = r.body[static_cast<za::SizeT>(b)];
        const b3BodyId  parent = r.body[static_cast<za::SizeT>(bone.parent)];
        const glm::quat qp = fromB3(b3Body_GetTransform(parent).q), qb = fromB3(b3Body_GetTransform(body).q);
        const glm::quat target = qp * m.rest * stirTurn(s, m, now);
        m.reached              = za::max(m.reached, stirAchieved(r, m));
        s.reachedMost          = za::max(s.reachedMost, m.reached);
        glm::quat delta        = glm::normalize(target * glm::inverse(qb));
        if (delta.w < 0.f)
        {
            delta = -delta;
        }
        const glm::vec3 error{delta.x * 2.f, delta.y * 2.f, delta.z * 2.f};
        const float     miss = glm::length(error);
        // What it moves: its body and all that hangs off it (an upper arm's forearm and hand, a thigh's shin and foot),
        // their mass and its lever from the joint (its own middle half its length out; measured: its own mass alone, a
        // limb on the floor got a third of its turn, gravity and the floor's drag outweighing the spring).
        const float     length = za::max(glm::length(bone.end - bone.pivot) * k, 0.05f);
        const glm::vec3 centre = glmv(b3Body_GetWorldCenter(body));
        float           mass   = b3Body_GetMass(body);
        glm::vec3       moment = centre * mass;
        for (int c = b + 1; c < r.count; ++c)
        {
            int up = r.rig->bones[c].parent;
            while (up > b)
            {
                up = r.rig->bones[up].parent;
            }
            if (up != b || partCut(r, c))
            {
                continue;
            }
            const float mc = b3Body_GetMass(r.body[static_cast<za::SizeT>(c)]);
            mass += mc;
            moment += glmv(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(c)])) * mc;
        }
        const float lever   = length * 0.5f + glm::length(moment / za::max(mass, 1e-4f) - centre);
        const float inertia = mass * lever * lever + b3Body_GetMass(body) * length * length / 12.f;
        // A spring of 5 Hz times the force's root (measured: at the old 3 Hz a limb got half its turn, gravity and the
        // floor's drag against it; 3x the stiffness got most of it), damped near critically, at most what one 60 Hz
        // frame takes stably (the torque is held through the frame).
        constexpr float omega  = 6.2831853f * 5.f;
        const float     stiff  = 3.f * za::max(force, 0.1f);
        const float     kp     = inertia * omega * omega * stiff,
                        kd     = inertia * za::min(1.6f * omega * za::sqrt(stiff), 0.9f * 60.f);
        const glm::vec3 speed  = glmv(b3Body_GetAngularVelocity(body)) - glmv(b3Body_GetAngularVelocity(parent));
        glm::vec3       torque = error * kp - speed * kd;
        if (miss > 1e-4f)
        {
            torque += error / miss * (friction * za::min(1.f, miss / glm::radians(4.f)));
        }
        // At most its friction and that weight's lever a few times over: it lifts off the floor, it does not fling.
        const float limit     = friction * 1.5f + mass * 9.8f * lever * 4.f * force * za::max(strength, 1.f);
        const float magnitude = glm::length(torque);
        if (magnitude > limit)
        {
            torque *= limit / magnitude;
        }
        b3Body_ApplyTorque(body, b3v(torque), true);
        b3Body_ApplyTorque(parent, b3v(-torque), true);
    }
    r.active.yield = yield; // (its landed fall's fading drive leaves these joints to it)
}

// Bone `b` moved by the stirring now (the struggle leaves it to it).
[[nodiscard]] bool stirring(const RagdollBodies& r, int b)
{
    for (const RagdollBodies::StirMove& m : r.stir.move)
    {
        if (m.bone == b)
        {
            return true;
        }
    }
    return false;
}
} // namespace

void feedRagdoll(edict_t* ent, Slot& s)
{
    RagdollBodies& r = world->ragdolls[static_cast<za::SizeT>(s.ragdoll)];
    // Living and down, it struggles (vr_knockdown_wiggle; his note 2026-10-09: "knocked-down ragdolls don't move"): each
    // joint driven about the pose it settled in, its chest curling, its head nodding, its arms and legs kicking (a hinge
    // about its axis, a ball across its bone), each at its own pace. A drive strong enough to lift a limb lying on the
    // floor against gravity and the joints' friction (a torque of its inertia times a stiff spring, at most its weight's
    // lever a few times over); the parent takes the opposite (the body jerks with the kicks). A pose far off its rest (a
    // throw, a hand) is its new rest.
    // (Not while its own drive moves it: a stagger, a fall, a get-up; vr_ragactive.hpp. It struggles once it lies limp.)
    // Its concussed stirring (vr_knockdown_stir: stirFrame), from as its fall lands.
    stirFrame(ent, r);
    if (knockedDown(ent) && ent->v.health > 0.f && vr_knockdown_wiggle.value > 0.f && qcvm->time > r.born + 0.6 &&
        !r.shove.on && !r.active.on)
    {
        const float t         = static_cast<float>(qcvm->time - r.born);
        const float frequency = za::clamp(vr_knockdown_wiggle_frequency.value, 0.1f, 5.f);
        const float strength  = za::clamp(vr_knockdown_wiggle.value, 0.f, 3.f);
        const float pause     = za::clamp(vr_knockdown_wiggle_pause.value, 0.f, 5.f);
        const float burst     = pause == 0.f ? 1.f : za::max(0.f, za::sin(t * 6.2831853f / (pause + 1.f)));
        const float k         = r.scale / world->m2u;           // rest units -> metres
        const float friction  = tune(ent, Tune::JointFriction); // (one class lookup, not one per bone)
        for (int b = 1; b < r.count; ++b)
        {
            const ragdoll::Bone& bone = r.rig->bones[b];
            if (partCut(r, b) || bone.parent < 0 || partCut(r, bone.parent) ||
                (bone.joint != ragdoll::Joint::Ball && bone.joint != ragdoll::Joint::Hinge))
            {
                continue;
            }
            const b3BodyId  body   = r.body[static_cast<za::SizeT>(b)];
            const b3BodyId  parent = r.body[static_cast<za::SizeT>(bone.parent)];
            const glm::quat qp = fromB3(b3Body_GetTransform(parent).q), qb = fromB3(b3Body_GetTransform(body).q);
            const glm::quat relative = glm::inverse(qp) * qb;
            if (!r.struggleReady || stirring(r, b))
            {
                // (A joint the stirring moves is its own: the struggle takes it up again from where it ends.)
                r.struggleRest[static_cast<za::SizeT>(b)] = relative;
                if (r.struggleReady)
                {
                    continue;
                }
            }
            // Its swing (rest space): a hinge about its axis, a ball across its bone; how far by its kind.
            const glm::vec3 along  = bone.end - bone.pivot;
            const glm::vec3 axis   = acrossAxis(bone, b);
            const float     reach  = bone.role == modelmeta::BoneRole::Chest  ? 12.f
                                     : bone.role == modelmeta::BoneRole::Head ? 18.f
                                                                              : 30.f;
            const float     pace   = frequency * (0.75f + 0.5f * (static_cast<float>(b) * 0.618034f -
                                                                  static_cast<float>(b * 618034 / 1000000)));
            const float     angle  = glm::radians(reach) * strength * burst * burst *
                                     za::sin(t * pace * 6.2831853f + static_cast<float>(b) * 2.39996f);
            const glm::quat target = qp * r.struggleRest[static_cast<za::SizeT>(b)] * glm::angleAxis(angle, axis);
            glm::quat       delta  = glm::normalize(target * glm::inverse(qb));
            if (delta.w < 0.f)
            {
                delta = -delta;
            }
            const glm::vec3 error{delta.x * 2.f, delta.y * 2.f, delta.z * 2.f};
            // A throw or grab must not pull it back to an obsolete resting pose.
            if (glm::length(error) > glm::radians(reach * strength + 25.f))
            {
                r.struggleRest[static_cast<za::SizeT>(b)] = relative;
                continue;
            }
            const float     m = b3Body_GetMass(body), length = za::max(glm::length(along) * k, 0.05f);
            const float     inertia   = m * length * length / 3.f; // (a rod about its end)
            constexpr float omega     = 6.2831853f * 3.f;          // the drive's own pace: 3 Hz, damped near critically
            const glm::vec3 speed     = glmv(b3Body_GetAngularVelocity(body)) - glmv(b3Body_GetAngularVelocity(parent));
            glm::vec3       torque    = inertia * (error * (omega * omega) - speed * (1.6f * omega));
            const float     magnitude = glm::length(torque);
            const float     limit     = friction * 1.8f + m * 9.8f * length * 1.5f * strength;
            if (magnitude > limit)
            {
                torque *= limit / magnitude;
            }
            b3Body_ApplyTorque(body, b3v(torque), true);
            b3Body_ApplyTorque(parent, b3v(-torque), true);
        }
        r.struggleReady = true;
    }
    const glm::vec3 origin = vec(ent->v.origin);
    const glm::vec3 moved  = origin - s.origin;
    if (glm::length(moved) > 32.f)
    {
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b))
            {
                continue;
            }
            const b3BodyId         body = r.body[static_cast<za::SizeT>(b)];
            const b3WorldTransform xf   = b3Body_GetTransform(body);
            b3Body_SetTransform(body, b3v(glmv(xf.p) + glmv(world->toM(moved))), xf.q);
            b3Body_SetAwake(body, true);
        }
        s.origin = origin;
    }
    const glm::vec3 v = vec(ent->v.velocity);
    if (glm::length(v) > 1.f)
    {
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b))
            {
                continue;
            }
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            b3Body_SetLinearVelocity(body, b3v(glmv(b3Body_GetLinearVelocity(body)) + glmv(world->toM(v))));
            b3Body_SetAwake(body, true);
        }
        if (r.active.on && r.active.stagger.on)
        {
            ragactive::weaken(r.active, 0.5f); // (knocked again as it staggers: its balance half gone)
        }
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragdoll: %d knocked by QC: %.0f u/s\n", NUM_FOR_EDICT(ent), glm::length(v));
        }
        ent->v.velocity[0] = ent->v.velocity[1] = ent->v.velocity[2] = 0.f;
    }
    if (r.pinned != 0u)
    {
        // (Thrown: its feet held where they stand, or swept back, the pivot it topples over; they may still rise and
        // fall.)
        const bool hold = qcvm->time < r.pinUntil;
        for (int b = 0; b < r.count && hold; b++)
        {
            if ((r.pinned & (1u << b)) == 0u || partCut(r, b))
            {
                continue;
            }
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            const b3Vec3   lin  = b3Body_GetLinearVelocity(body);
            b3Body_SetLinearVelocity(body, b3Vec3{r.pinVel.x, r.pinVel.y, lin.z});
        }
        r.pinned = hold ? r.pinned : 0u;
    }
    if (r.settle != 1.f)
    {
        // (A head pop: the blast's knock and pushes, all of this frame's, in; the body keeps only this share of them,
        // and its own motion, ownLin, in full.)
        const float k      = za::max(r.settle, 0.f);
        float       before = 0.f, after = 0.f;
        glm::vec3   pelvisOwn{0.f}, pelvisAfter{0.f};
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b))
            {
                continue;
            }
            const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
            const glm::vec3 lin  = glmv(b3Body_GetLinearVelocity(body));
            const glm::vec3 own = r.ownLin[static_cast<za::SizeT>(b)], ownAng = r.ownAng[static_cast<za::SizeT>(b)];
            const glm::vec3 kept = own + (lin - own) * k;
            before               = za::max(before, glm::length(lin) * world->m2u);
            after                = za::max(after, glm::length(kept) * world->m2u);
            if (b == 0)
            {
                pelvisOwn   = own * world->m2u;
                pelvisAfter = kept * world->m2u;
            }
            b3Body_SetLinearVelocity(body, b3v(kept));
            b3Body_SetAngularVelocity(body, b3v(ownAng + (glmv(b3Body_GetAngularVelocity(body)) - ownAng) * k));
        }
        if (vr_debug_ragdoll.value)
        {
            Con_Printf(
                "ragdoll: %d settled after its head popped: fastest part %.0f -> %.0f u/s; pelvis %.0f u/s (its own "
                "motion %.0f u/s, %.0f level)\n",
                NUM_FOR_EDICT(ent),
                before,
                after,
                glm::length(pelvisAfter),
                glm::length(pelvisOwn),
                glm::length(glm::vec2{pelvisOwn}));
        }
        r.settle = 1.f;
    }
}

// ---- Active ragdolls (vr_ragdoll_active; vr_ragactive.hpp) ----
// Each frame before the step, a driven ragdoll's joints set (vr_ragactive.cpp drive): its parts a hand holds (and a
// throw's pinned feet) given no strength, the floor below for a step's or a crawl's hand. vr_ragdoll_active 0 makes a
// driven one limp at once.

// The floor's height (metres) below `at` (metres) within `depth`: the world's and the movers' (-1e30 none).
float activeFloorBelow(const glm::vec3& at, float depth)
{
    struct Hit
    {
        float z{-1e30f};
    } hit;
    b3QueryFilter filter = b3DefaultQueryFilter();
    filter.maskBits      = catWorld | catMover;
    b3World_CastRay(world->id,
                    b3v(at),
                    b3Vec3{0.f, 0.f, -za::max(depth, 0.01f)},
                    filter,
                    [](b3ShapeId, b3Pos point, b3Vec3, float fraction, za::U64, int, int, void* context) -> float
    {
        static_cast<Hit*>(context)->z = point.z;
        return fraction;
    },
                    &hit);
    return hit.z;
}

// Whether `body` lies on the floor: a contact of its with the world or a mover pushing it up (its normal within 60
// degrees of up), whatever its shape's height over it (a bulky part, a pack, lies on it with its middle high).
bool activeOnFloor(b3BodyId body)
{
    za::Array<b3ContactData, 8> contacts{};
    const int                   count = b3Body_GetContactData(body, contacts.data(), static_cast<int>(contacts.size()));
    for (int i = 0; i < count; i++)
    {
        const b3ContactData& d     = contacts[static_cast<za::SizeT>(i)];
        const bool           isA   = B3_ID_EQUALS(b3Shape_GetBody(d.shapeIdA), body);
        const b3ShapeId      other = isA ? d.shapeIdB : d.shapeIdA;
        if ((b3Shape_GetFilter(other).categoryBits & (catWorld | catMover)) == 0)
        {
            continue;
        }
        for (int m = 0; m < d.manifoldCount; m++)
        {
            // (The normal points from A to B: the floor pushes its part up.)
            const float up = isA ? -d.manifolds[m].normal.z : d.manifolds[m].normal.z;
            if (d.manifolds[m].pointCount > 0 && up > 0.5f)
            {
                return true;
            }
        }
    }
    return false;
}

namespace
{
// The liquid at `at` (metres), for a dying body's swim (vr_ragactive.cpp, "Liquids").
ragactive::Liquid activeLiquidAt(const glm::vec3& at)
{
    switch (worldtrace::serverLiquidContents(at * world->m2u))
    {
        case CONTENTS_WATER:
            return ragactive::Liquid::Water;
        case CONTENTS_SLIME:
            return ragactive::Liquid::Slime;
        case CONTENTS_LAVA:
            return ragactive::Liquid::Lava;
        default:
            return ragactive::Liquid::None;
    }
}

// The world and the movers along `from` -> `to` (metres): the share of the way to the first hit (1 none), its point
// and normal.
float activeRayHit(const glm::vec3& from, const glm::vec3& to, glm::vec3& at, glm::vec3& normal)
{
    struct Hit
    {
        float     fraction{1.f};
        glm::vec3 at{0.f}, normal{0.f};
    } hit;
    b3QueryFilter filter = b3DefaultQueryFilter();
    filter.maskBits      = catWorld | catMover;
    b3World_CastRay(world->id,
                    b3v(from),
                    b3v(to - from),
                    filter,
                    [](b3ShapeId, b3Pos point, b3Vec3 n, float fraction, za::U64, int, int, void* context) -> float
    {
        Hit& h     = *static_cast<Hit*>(context);
        h.fraction = fraction;
        h.at       = glm::vec3{point.x, point.y, point.z};
        h.normal   = glm::vec3{n.x, n.y, n.z};
        return fraction;
    },
                    &hit);
    at     = hit.at;
    normal = hit.normal;
    return hit.fraction;
}
} // namespace

[[nodiscard]] LiquidFn liquidFor(int num)
{
    if (const ragtest::Force* f = ragtest::forced(num); f && f->liquid != ragactive::Liquid::None)
    {
        constexpr LiquidFn forcedLiquid[] = {nullptr, [](const glm::vec3&) {
            return ragactive::Liquid::Water;
        }, [](const glm::vec3&) { return ragactive::Liquid::Slime; }, [](const glm::vec3&) {
            return ragactive::Liquid::Lava;
        }};
        return forcedLiquid[static_cast<int>(f->liquid)];
    }
    return activeLiquidAt;
}

namespace
{
// Whether entity `num` is one a falling body grabs at (vr_ragdoll_active_grab): a monster, standing (its box) or its
// ragdoll (knocked down or dead); not a fish, nor a flyer.
bool activeGraspable(int num)
{
    if (num <= 0 || num >= qcvm->num_edicts)
    {
        return false;
    }
    const edict_t* e     = EDICT_NUM(num);
    const int      flags = static_cast<int>(e->v.flags);
    return !e->free && (flags & FL_MONSTER) != 0 && (flags & (FL_SWIM | FL_FLY)) == 0;
}
constexpr double swimGoalEvery = 1.0; // s: a living swimmer's goal looked for again

// A living knockdown (of the active classes) lying in a liquid deep enough (vr_ragdoll_active_liquids;
// archive/ROUND22.md, "Living knockdowns swim"): its drive begun as a living swim (ragactive::beginLivingSwim: it
// paddles, or flails, at full strength, its head up), its goal where it can stand (standSpot's liquid search: the
// shallows, the bank), looked for again every swimGoalEvery; killed, its swim a dying one's.
void livingSwim(RagdollBodies& r)
{
    edict_t*          ent = EDICT_NUM(r.num);
    ragactive::State& a   = r.active;
    if (ragactive::swimming(a))
    {
        if (!a.swim.living)
        {
            return;
        }
        if (ent->v.health <= 0.f)
        {
            ragactive::swimDies(a, qcvm->time);
            return;
        }
        if (ragactive::flailing(a))
        {
            return; // (lifted, flailing in the air: no shore to make for)
        }
        if (r.shoreCursor || qcvm->time - r.swimGoalAt >= swimGoalEvery || r.swimGoalAt < 0.0)
        {
            r.swimGoalAt           = qcvm->time;
            const glm::vec3 pelvis = world->toU(b3Body_GetPosition(r.body[0]));
            glm::vec3       spot{0.f};
            const bool      found = standSpot(ent,
                                              pelvis,
                                              pelvis,
                                              r.standMin,
                                              r.standMax,
                                              vr_knockdown_water_search.value,
                                              spot,
                                              StandQuery::Shore,
                                              &r.shoreCursor);
            if (r.shoreCursor)
                return; // resume next frame with the previous goal still valid
            ragactive::swimGoal(a, found, glmv(world->toM(spot)));
        }
        return;
    }
    // (Not while its drive leads it otherwise, but a fall: a stagger, a get-up; nor while the shove's topple carries
    // it.) (Its kind driven alive: box3d's activeLiving.)
    if (!knockedDown(ent) || ent->v.health <= 0.f || !activeClassOf(ent) || r.shove.on || (a.on && !a.fall.on) ||
        vr_ragdoll_active_liquids.value == 0.f)
    {
        return;
    }
    const glm::vec3 pelvis = glmv(b3Body_GetPosition(r.body[0]));
    const LiquidFn  liquid = liquidFor(r.num);
    if (liquid(pelvis) == ragactive::Liquid::None &&
        liquid(pelvis + glm::vec3{0.f, 0.f, 8.f / world->m2u}) == ragactive::Liquid::None)
    {
        return;
    }
    const bool fresh = !a.on;
    if (fresh)
    {
        // (box3d's beginLiving)
        ragactive::begin(a,
                         activeParts(r),
                         modelOf(ent),
                         glmv(world->toM(vec(ent->v.origin))),
                         r.joints.data(),
                         r.jointFriction,
                         r.jointStiffness,
                         qcvm->time);
    }
    ragactive::Context c; // (what beginLivingSwim reads)
    c.world    = world->id;
    c.now      = qcvm->time;
    c.gravity  = za::max(-b3World_GetGravity(world->id).z, 0.f);
    c.liquidAt = liquid;
    c.num      = r.num;
    c.born     = r.born;
    if (ragactive::beginLivingSwim(a, activeParts(r), c))
    {
        r.shoreCursor = 0;
        r.swimGoalAt  = -1.0;
        if (r.drowning)
        {
            a.swim.panic = 1.f; // (drowning: frantic strokes at first)
            r.drowning   = false;
        }
        return;
    }
    if (fresh)
    {
        ragactive::end(a);
    }
}

// A living knockdown (of the active classes) not driven, falling past a ledge's lip near a hand (dropped from a hand,
// toppled off a lip; vr_ragdoll_active_pullup; archive/ROUND22.md, "Ledge pull-ups"): its drive begun holding the frame
// it went down in, a climb (ragactive::beginClimb: it grabs the lip, hangs, pulls itself up). A driven one's fall asks
// drive()'s own. Looked at every third frame while it falls (every frame past 2.5 m/s: past the lip in a moment).
void livingClimb(RagdollBodies& r, float dt)
{
    edict_t*          ent = EDICT_NUM(r.num);
    ragactive::State& a   = r.active;
    if (a.on || r.shove.on || vr_ragdoll_active_pullup.value <= 0.f || vr_ragdoll_active_env.value == 0.f ||
        vr_ragdoll_active_env_ledge.value == 0.f || !knockedDown(ent) || ent->v.health <= 0.f || !activeClassOf(ent) ||
        !sv.worldmodel || b3Body_GetLinearVelocity(r.body[0]).z > -0.8f ||
        (b3Body_GetLinearVelocity(r.body[0]).z > -2.5f &&
         static_cast<int>(qcvm->time * 72.0 + 0.5) % 3 != 0)) // (falling fast: every frame)
    {
        return;
    }
    const glm::vec3 pelvis = glmv(b3Body_GetPosition(r.body[0]));
    if (activeLiquidAt(pelvis) != ragactive::Liquid::None)
    {
        return;
    }
    ragactive::begin(a,
                     activeParts(r),
                     modelOf(ent),
                     glmv(world->toM(vec(ent->v.origin))),
                     r.joints.data(),
                     r.jointFriction,
                     r.jointStiffness,
                     qcvm->time);
    const int frame = static_cast<int>(ent->v.frame); // (the pose it went down in: its tone holds it)
    a.clip          = ragactive::Clip{frame, frame, static_cast<float>(frame), qcvm->time, 10.f};
    ragactive::Context c;
    c.world      = world->id;
    c.now        = qcvm->time;
    c.dt         = dt;
    c.gravity    = za::max(-b3World_GetGravity(world->id).z, 0.f);
    c.floorBelow = activeFloorBelow;
    c.onFloor    = activeOnFloor;
    c.rayHit     = activeRayHit;
    c.levelPush  = levelPushOn;
    c.num        = r.num;
    c.born       = r.born;
    c.envMask    = catWorld | catMover | catProp | catSolid | catFixture;
    c.ledges     = ledges::of(sv.worldmodel);
    if (!ragactive::beginClimb(a, activeParts(r), c))
    {
        ragactive::end(a);
    }
}
} // namespace

void driveActive(Slot& s, float dt)
{
    QVR_TRACY_SCOPE(tracyScope, "ragdoll active update");
    RagdollBodies& r     = world->ragdolls[static_cast<za::SizeT>(s.ragdoll)];
    const int      every = static_cast<int>(vr_ragdoll_active_trace.value);
    const bool     trace = every > 0 && static_cast<int>(qcvm->time * 72.0 + 0.5) % every == 0;
    // Its struggle in a player's hands (its monster group's Struggle): what holds it, its drive begun (c.struggle below).
    ragactive::StruggleInput struggleIn;
    // No held-only collision or panic behaviour for a downed actor without a grasp.
    const bool heldGun = r.knocked && hasGuns(r) && qvr::box3d::ragdollHolder(r.num);
    if (heldGun && !r.manhandled)
        r.nextPanic = qcvm->time + 1.55 + 0.09 * static_cast<double>(r.num % 9);
    r.manhandled = heldGun;
    // A flyer has no stance or legs. Drive its arms while the player holds
    // any part of it, including a re-grab after it has landed.
    edict_t* actor = EDICT_NUM(r.num);
    if (r.knocked && hasFlag(actor, FL_FLY) && actor->v.health > 0.f)
    {
        r.limbAlive     = true;
        const bool held = qvr::box3d::ragdollHolder(r.num) != nullptr;
        // A live grab leaves the flyer supporting its own weight. Restore each
        // part towards its upright height, leaving lateral motion to the hands.
        // The airborne flail also uses the swim drive.
        if (r.hovering && ragactive::swimming(r.active) && !ragactive::flailing(r.active))
            r.hovering = false;
        if (r.hovering)
        {
            const float gravity = za::max(-b3World_GetGravity(world->id).z, 0.f);
            for (int b = 0; b < r.count; ++b)
            {
                if (partCut(r, b))
                    continue;
                const b3BodyId body   = r.body[static_cast<za::SizeT>(b)];
                const b3Vec3   centre = b3Body_GetWorldCenter(body);
                const float    target = r.hoverZ + b3Body_GetLocalCenter(body).z;
                const float    lift   = 64.f * (target - centre.z) - 12.f * b3Body_GetLinearVelocity(body).z;
                const float    accel  = gravity + za::clamp(lift, -gravity, gravity);
                b3Body_ApplyLinearImpulseToCenter(body, {0.f, 0.f, b3Body_GetMass(body) * accel * dt}, true);
            }
        }
        if (held != ragactive::flailing(r.active) && (!held || !ragactive::swimming(r.active)))
            qvr::box3d::ragdollFlail(actor, held);
    }
    const bool driveLiving = vr_ragdoll_active.value != 0.f || (r.limbAlive && actor->v.health > 0.f);
    if (driveLiving)
    {
        livingSwim(r);
        livingClimb(r, dt);
        livingStruggle(r, struggleIn);
    }
    if (!r.active.on && !trace && !ragactive::liquidPending(r.active, qcvm->time))
    {
        return;
    }
    const ragactive::Parts parts = activeParts(r);
    if (!driveLiving && r.active.on)
    {
        ragactive::release(r.active, parts);
    }
    if (r.active.on)
    {
        r.struggleReady = false; // (its struggle's rest: the pose it is left in)
        // A living one's drive (a stagger, a get-up) let go: killed (its body goes limp as it lies), or a get-up the QC
        // stopped asking for (hit or held down meanwhile: it slumps, and gets up again later).
        const edict_t*          ent = EDICT_NUM(r.num);
        const ragactive::State& a   = r.active;
        if ((a.stagger.on || a.rise.on || a.fall.on || a.climb.on) && !a.death.on && ent->v.health <= 0.f)
        {
            ragactive::release(r.active, parts);
        }
        else if (a.rise.on && qcvm->time - a.rise.polled > 0.35)
        {
            if (vr_knockdown_debug.value)
            {
                Con_Printf("getup: %d lapsed (its get-up not asked for since %.2f s): it slumps\n",
                           r.num,
                           qcvm->time - a.rise.polled);
            }
            ragactive::lapse(r.active, parts, qcvm->time);
            r.riseAsked = false; // (the QC already waits: not one of its lapses)
        }
        else if (a.rise.on)
        {
            followRiseFloor(r);
            // Carried off (archive/ROUND22.md, "Carried into water: no snap back"): its pelvis in a liquid (it swims,
            // and gets up there later), or a player's hand holding it far from its get-up's spot: it slumps (one of its
            // lapses), its spot forgotten, never pinned back to where it lay.
            const b3Vec3 p    = b3Body_GetPosition(r.body[0]);
            bool         held = false;
            for (const World::RagdollGrab& g : world->ragdollGrabs)
            {
                held = held || g.num == r.num;
            }
            constexpr float carriedOff = 64.f; // units, level, from the get-up's spot
            const bool      wet        = liquidFor(r.num)(glmv(p)) != ragactive::Liquid::None;
            if (wet || (held && glm::length(glm::vec2{world->toU(p) - r.riseSpot}) > carriedOff))
            {
                if (vr_knockdown_debug.value)
                {
                    Con_Printf("getup: %d carried off its get-up (%s): it slumps\n",
                               r.num,
                               wet ? "into a liquid" : "held far from its spot");
                }
                ragactive::lapse(r.active, parts, qcvm->time);
            }
        }
    }
    ragactive::Context c;
    c.world   = world->id;
    c.now     = qcvm->time;
    c.dt      = dt;
    c.gravity = za::max(-b3World_GetGravity(world->id).z, 0.f);
    c.held    = r.pinned;
    for (const World::RagdollGrab& g : world->ragdollGrabs)
    {
        c.held |= g.num == r.num && g.part >= 0 && g.part < r.count ? (1u << g.part) : 0u;
    }
    c.floorBelow = activeFloorBelow;
    c.onFloor    = activeOnFloor;
    c.liquidAt   = liquidFor(r.num); // (a test's swim on dry land: that liquid everywhere for its drive)
    c.rayHit     = activeRayHit;
    c.levelPush  = levelPushOn;
    c.num        = r.num;
    c.born       = r.born;
    c.trace      = trace;
    // What is round him (vr_ragdoll_active_env): the world, the movers and the props his probes see; the world's ledges.
    c.envMask = catWorld | catMover | catProp | catSolid | catFixture;
    // (Looked up only for a drive whose env is on, or not started yet: not every frame for every collapse or swim.)
    const ragactive::Env& env = r.active.env;
    // (And a living one's fall or climb: vr_ragdoll_active_pullup.)
    const bool climbs = vr_ragdoll_active_pullup.value > 0.f && !r.active.death.on &&
                        (r.active.fall.on || r.active.climb.on);
    c.ledges          = vr_ragdoll_active_env.value != 0.f && vr_ragdoll_active_env_ledge.value != 0.f && r.active.on &&
                                ((r.active.death.on && (!env.started || env.on)) || climbs) && sv.worldmodel
                            ? ledges::of(sv.worldmodel)
                            : nullptr;
    c.carried         = r.shove.on;
    // Others to grab falling (vr_ragdoll_active_grab): monsters' boxes, ragdolls' and corpses' parts.
    c.othersMask = vr_ragdoll_active_grab.value > 0.f ? catActor | catCorpse : 0u;
    c.graspable  = activeGraspable;
    c.struggle   = &struggleIn;
    // (A staggering one's two-handed gun: its off hand letting go and regripping its second grip.)
    if (r.active.on && r.active.stagger.on && vr_ragdoll_active_stagger_regrip.value > 0.f)
    {
        c.secondGrip = ragdollSecondGrip(r, c.gunPart, c.secondGripAt);
    }
    if (r.active.on && r.active.aim.on)
    {
        c.gunHand  = ragdollGunBox(r, c.gunMid, c.gunHalf, c.gunTurn);
        c.gunGive  = gunGive(r);
        c.gunGraze = gunGraze(r);
    }
    if (const ragtest::Force* f = ragtest::forced(r.num); f && f->grab)
    {
        c.grabSure = true; // (a test's: its chance made sure)
    }
    // Its forces this frame, kept for the step's later pieces (liftAgain).
    r.driveForce            = {};
    r.driveTorque           = {};
    r.driveForceAt          = qcvm->time;
    ragactive::Parts driven = parts;
    driven.force            = r.driveForce.data();
    driven.torque           = r.driveTorque.data();
    ragactive::drive(r.active, driven, c);
    // A hand holding a stump: its palm bloodied (a light melee wound on the model where the hand is: vr_wounds.cpp).
    glm::vec3 at{0.f}, dir{0.f};
    while (ragactive::takeHandBlood(r.active, parts, at, dir))
    {
        constexpr int   woundMelee = 3; // (QC QVR_WOUND_MELEE)
        const glm::vec3 u          = at * world->m2u;
        const float     org[3]{u.x, u.y, u.z}, way[3]{dir.x, dir.y, dir.z};
        progs::sendWound(r.num, org, way, woundMelee, 20, 0);
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragdoll: %d its hand on the stump bloodied at %.0f %.0f %.0f\n", r.num, u.x, u.y, u.z);
        }
    }
}

namespace
{
// ---- Shocked ragdolls (vr_shock_seizure; QC vr_shock.qc) ----
// A dead body the lightning struck (alive or dead: its shock goes on through its death) convulses while it is shocked
// (.vr_shock_until, over .vr_shock_len), as long as its arcs crawl over it (vr_shock.cpp drawBodyDeath): each
// limb is driven, relative to the part it hangs from, towards a turning speed that jerks one way then back (shockPulse
// a second), about an axis of its own that changes every few jerks, the chest now and then bucking up. Driven as a
// speed (not a force) and shared between the two parts by their masses, it is bounded (never faster than shockLimbSpeed
// times vr_shock_seizure), it pushes the body nowhere as a whole (what turns a limb turns its parent back) and it eases
// off as the arcs thin out, letting go over the last moment: the body falls still as the arcs end.

constexpr float shockPulse      = 9.f;   // jerks a second
constexpr float shockLimbSpeed  = 14.f;  // rad/s: a limb's turning speed at vr_shock_seizure 1, the shock fresh
constexpr float shockGrip       = 25.f;  // 1/s: how fast a limb takes that speed
constexpr float shockBuck       = 0.9f;  // m/s: the chest's buck up at vr_shock_seizure 1, fresh
constexpr float shockBuckChance = 0.2f;  // a jerk's chance to buck
constexpr float shockFlop       = 3.f;   // m/s: a limb's flop up off the floor at vr_shock_seizure 1, fresh
constexpr float shockFlopChance = 0.45f; // a limb's chance to flop at each jerk
constexpr float shockLetGo      = 0.4f;  // s: the convulsions let go over the shock's last moment

[[nodiscard]] float shockHash(za::U32 a, za::U32 b, za::U32 c)
{
    za::U32 h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u ^ (c + 0x165667B1u) * 0xC2B2AE3Du;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return static_cast<float>(h >> 8) / static_cast<float>(1u << 24);
}
} // namespace

// How shocked `ent` is now: 1 fresh .. 0 over (0: not).
[[nodiscard]] float shockLeft(edict_t* ent)
{
    if (fields().vr_shock_until < 0)
    {
        return 0.f;
    }
    const double until = fieldFloat(ent, fields().vr_shock_until);
    if (until <= qcvm->time)
    {
        return 0.f;
    }
    const double len = za::max(0.1, static_cast<double>(fieldFloatOr(ent, fields().vr_shock_len, 1.f)));
    return static_cast<float>(za::clamp((until - qcvm->time) / len, 0.0, 1.0));
}

namespace
{
// A part's turning inertia (kg m^2, as a ball's) about a point `lever` metres off its middle.
[[nodiscard]] float shockInertia(b3BodyId body, float lever)
{
    const b3Matrix3 i = b3Body_GetLocalRotationalInertia(body);
    return (i.cx.x + i.cy.y + i.cz.z) / 3.f + b3Body_GetMass(body) * lever * lever;
}
} // namespace

void shockRagdoll(edict_t* ent, Slot& s, float dt)
{
    const float left     = shockLeft(ent);
    const float strength = za::clamp(vr_shock_seizure.value, 0.f, 3.f);
    if (left <= 0.f || strength <= 0.f || dt <= 0.f)
    {
        return;
    }
    RagdollBodies& r = world->ragdolls[static_cast<za::SizeT>(s.ragdoll)];
    // Easing off as the arcs do (1 fresh .. 0.45 worn off), let go over the last shockLetGo seconds: still as they end.
    const float   t           = static_cast<float>(qcvm->time);
    const float   secondsLeft = static_cast<float>(fieldFloat(ent, fields().vr_shock_until) - qcvm->time);
    const float   x           = za::clamp(secondsLeft / shockLetGo, 0.f, 1.f);
    const float   fade        = (0.45f + 0.55f * left) * x * x * (3.f - 2.f * x);
    const float   amp         = shockLimbSpeed * strength * fade;
    const float   release     = za::min(1.f, fade * 4.f); // (letting go as it ends)
    const float   friction    = za::max(tune(ent, Tune::JointFriction), 0.f);
    float         spun = 0.f, pushed = 0.f;
    int           driven = 0, awakeParts = 0;
    const za::U32 num  = static_cast<za::U32>(r.num);
    const za::U32 jerk = static_cast<za::U32>(za::max(0.f, t * shockPulse));
    for (int b = 1; b < r.count; ++b)
    {
        const ragdoll::Bone& bone = r.rig->bones[b];
        if (partCut(r, b) || bone.parent < 0 || partCut(r, bone.parent) || bone.joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        const za::U32 ub = static_cast<za::U32>(b);
        // An axis of its own for three jerks at a time, back and forth along it (each limb out of step with the next).
        const za::U32   phase = jerk + static_cast<za::U32>(shockHash(num, ub, 7u) * 3.f);
        const glm::vec3 axis  = glm::normalize(
            glm::vec3{shockHash(num, ub, phase / 3u * 3u + 1u) - 0.5f,
                      shockHash(num, ub, phase / 3u * 3u + 2u) - 0.5f,
                      shockHash(num, ub, phase / 3u * 3u + 3u) - 0.5f} +
            1e-3f);
        const float     sign   = (phase & 1u) ? 1.f : -1.f;
        const float     size   = (0.45f + 0.55f * shockHash(num, ub, phase * 5u + 11u)) *
                                 (bone.role == modelmeta::BoneRole::Chest ? 0.5f : 1.f);
        const b3BodyId  body   = r.body[static_cast<za::SizeT>(b)];
        const b3BodyId  parent = r.body[static_cast<za::SizeT>(bone.parent)];
        const glm::vec3 rel    = glmv(b3Body_GetAngularVelocity(body)) - glmv(b3Body_GetAngularVelocity(parent));
        const glm::vec3 error  = axis * (sign * size * amp) - rel;
        // The pair's inertia about the joint (each part's own, and its mass half the way between their middles off it).
        const float half = 0.5f * glm::length(glmv(b3Body_GetWorldCenter(body)) - glmv(b3Body_GetWorldCenter(parent)));
        const float ib = shockInertia(body, half), ip = shockInertia(parent, half);
        const float pair   = ib * ip / za::max(ib + ip, 1e-6f);
        glm::vec3   torque = error * (pair * shockGrip);
        const float miss   = glm::length(error);
        if (miss > 1e-4f)
        {
            torque += error / miss * (friction * za::min(1.f, miss / 0.5f)); // (the joint's friction overcome)
        }
        torque *= release;
        const float most = (pair * shockGrip * amp * 2.f + friction * 1.5f) * release;
        if (const float m = glm::length(torque); m > most)
        {
            torque *= most / m;
        }
        b3Body_ApplyTorque(body, b3v(torque), true);
        b3Body_ApplyTorque(parent, b3v(-torque), true);
        spun += glm::length(rel);
        pushed += glm::length(torque);
        awakeParts += b3Body_IsAwake(body) ? 1 : 0;
        ++driven;
    }
    if (vr_debug_ragdoll.value >= 2.f && (jerk % 9u) == 0u && static_cast<int>(jerk) != r.shockJerk)
    {
        Con_Printf("ragdoll: %d shocked: left %.2f, speed %.1f rad/s wanted, %.1f mean; torque %.2f N m mean (friction %.2f), %d of %d awake, dt %.4f\n",
                   r.num,
                   left,
                   amp,
                   driven ? spun / static_cast<float>(driven) : 0.f,
                   driven ? pushed / static_cast<float>(driven) : 0.f,
                   friction,
                   awakeParts,
                   driven,
                   dt);
    }
    // Each jerk, as it starts: some limbs flop up off the floor (a lying limb's own drive can't overcome the floor's
    // grip on it), the part they hang from pushed the other way (the floor takes it: the body as a whole stays where it
    // lies); now and then the chest bucks up.
    if (static_cast<int>(jerk) != r.shockJerk)
    {
        r.shockJerk     = static_cast<int>(jerk);
        const bool buck = shockHash(num, 99u, jerk) < shockBuckChance;
        for (int b = 1; b < r.count; ++b)
        {
            const ragdoll::Bone& bone = r.rig->bones[b];
            if (partCut(r, b) || bone.parent < 0 || partCut(r, bone.parent) || bone.joint == ragdoll::Joint::Loose)
            {
                continue;
            }
            const za::U32 ub    = static_cast<za::U32>(b);
            const bool    chest = bone.role == modelmeta::BoneRole::Chest;
            if (chest ? !buck : shockHash(num, ub, jerk * 7u + 3u) >= shockFlopChance)
            {
                continue;
            }
            const float     speed = (chest ? shockBuck : shockFlop) * strength * fade *
                                    (0.6f + 0.4f * shockHash(num, ub, jerk * 7u + 4u));
            const glm::vec3 kick{(shockHash(num, ub, jerk * 7u + 5u) - 0.5f) * 0.6f * speed,
                                 (shockHash(num, ub, jerk * 7u + 6u) - 0.5f) * 0.6f * speed,
                                 speed};
            const b3BodyId  body   = r.body[static_cast<za::SizeT>(b)];
            const b3BodyId  parent = r.body[static_cast<za::SizeT>(bone.parent)];
            const float     mb = b3Body_GetMass(body), mp = za::max(b3Body_GetMass(parent), 1e-4f);
            b3Body_SetLinearVelocity(body, b3v(glmv(b3Body_GetLinearVelocity(body)) + kick));
            b3Body_SetLinearVelocity(parent, b3v(glmv(b3Body_GetLinearVelocity(parent)) - kick * za::min(1.f, mb / mp)));
            b3Body_SetAwake(body, true);
            if (vr_debug_ragdoll.value >= 3.f)
            {
                Con_Printf("ragdoll: %d part %d (mass %.1f, parent's %.1f) flops %.2f m/s, now %.2f\n",
                           r.num,
                           b,
                           mb,
                           mp,
                           glm::length(kick),
                           glm::length(glmv(b3Body_GetLinearVelocity(body))));
            }
        }
    }
}

bool limbsBleed(edict_t* ent, double since)
{
    // Alive: knocked down (vr_knockdown 1, 2 getting up; Killed clears it), or a monster with health left (its get-up's
    // last blend, after QC has stood it up). A corpse's limbs always bleed, as before.
    const bool alive = fieldFloatOr(ent, fields().vr_knockdown, 0.f) != 0.f ||
                       (ent->v.health > 0.f && (static_cast<int>(ent->v.flags) & FL_MONSTER) != 0);
    if (!alive)
    {
        return true;
    }
    if (fields().vr_bled_at < 0)
    {
        return fieldFloatOr(ent, fields().vr_bloodied, 1.f) != 0.f; // (a progs without it: once it ever bled)
    }
    const float bledAt = fieldFloat(ent, fields().vr_bled_at);
    return bledAt > 0.f && static_cast<double>(bledAt) >= since - bledGrace;
}

// After the step: the entity where its frame would have its pelvis where the ragdoll has it (a saved game's ragdoll is
// made again from its frame there: lying where it lay), its box round its parts (shots and blows meet the ragdoll's
// box, then its mesh: vr_hitmodel.cpp; then the QC's corpse damage), on the ground and still to Quake; the parts
// published for the client.
void writeRagdoll(edict_t* ent, Slot& s)
{
    QVR_TRACY_SCOPE(tracyScope, "ragdoll publish");
    RagdollBodies&      r   = world->ragdolls[static_cast<za::SizeT>(s.ragdoll)];
    const ragdoll::Rig& rig = *r.rig;
    // Any player's grip keeps the pose current. Loopback seat bits only select local hand follow.
    bool held       = false;
    int  localHands = 0;
    for (const World::RagdollGrab& g : world->ragdollGrabs)
    {
        if (g.num == r.num && g.player > 0 && g.player <= svs.maxclients && g.player < qcvm->num_edicts &&
            (g.hand == 0 || g.hand == 1))
        {
            held           = true;
            const int seat = progs::loopbackSeat(EDICT_NUM(g.player));
            if (seat >= 0)
                localHands |= ragdoll::localHandMask(seat, g.hand);
        }
    }
    // Asleep since its last write, every part still asleep where it was, its entity as written: nothing to write again
    // (the step's message time moves on: ragdoll::server::republish). A wake, a cut, a grab, a new frame, the QC moving
    // its entity or its fields write it in full as before.
    if (vr_ragdoll_sleep_skip.value != 0.f && s.asleep && r.written.valid && !held && !r.written.held &&
        !(r.knocked && ent->v.health <= 0.f) && r.count == r.written.count && r.cut == r.written.cut &&
        ent->v.frame == r.written.frame && vec(ent->v.origin) == r.written.origin &&
        vec(ent->v.mins) == r.written.mins && vec(ent->v.maxs) == r.written.maxs && ent->v.velocity[0] == 0.f &&
        ent->v.velocity[1] == 0.f && ent->v.velocity[2] == 0.f && (static_cast<int>(ent->v.flags) & FL_ONGROUND) &&
        limbsBleed(ent, r.born) == r.written.bleeds)
    {
        bool still = true;
        for (int b = 0; b < r.count && still; b++)
        {
            still = !b3Body_IsAwake(r.body[static_cast<za::SizeT>(b)]);
        }
        if (still)
        {
            const b3WorldTransform xf = b3Body_GetTransform(r.body[0]);
            still                     = world->toU(xf.p) == r.written.rootPos && fromB3(xf.q) == r.written.rootRot;
        }
        if (still && ragdoll::server::republish(r.num, r.rig, qcvm->time + host_frametime))
        {
            return;
        }
    }
    {
        // (vr_ragdoll_speeds: how fast it goes after this step.)
        glm::vec3 momentum{0.f};
        float     mass = 0.f;
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b))
            {
                continue;
            }
            const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
            const glm::vec3 v    = glmv(b3Body_GetLinearVelocity(body));
            const float     m    = b3Body_GetMass(body);
            momentum += v * m;
            mass += m;
            r.peakPart = za::max(r.peakPart, glm::length(v));
        }
        r.peakMiddle = za::max(r.peakMiddle, mass > 0.f ? glm::length(momentum) / mass : 0.f);
    }
    // Its held weapons' shapes off when they leave its hands, it dies or gets up (vr_box3d_gunbody.cpp).
    updateRagdollGuns(r, ent);
    // Its stuck blades' capsules off when they come out or their part is cut off (vr_box3d_bladebody.cpp).
    updateRagdollBlades(r, ent);
    // Knocked down, then killed where it lay ("Knockdowns"): its loose pieces (its weapon, welded) go, as a dead one's
    // death frames hide them (the QC drops the weapon itself: vr_enemyguns.qc and the like).
    if (r.knocked && ent->v.health <= 0.f)
    {
        r.knocked = false;
        // A body killed while down keeps its original living joints; enable its shoulder contact now too.
        for (int b = 0; b < r.count; b++)
        {
            const ragdoll::Bone& bone = rig.bones[b];
            if (partCut(r, b) || bone.parent < 0 || ZA_STRNCMP(bone.name, "upperarm", 8) != 0)
            {
                continue;
            }
            const b3BodyId                          parent = r.body[static_cast<za::SizeT>(bone.parent)];
            za::Array<b3JointId, ragdoll::maxBones> attached{};
            const int count = b3Body_GetJoints(r.body[static_cast<za::SizeT>(b)], attached.data(), ragdoll::maxBones);
            for (int j = 0; j < count; j++)
            {
                const b3JointId joint = attached[static_cast<za::SizeT>(j)];
                if (B3_ID_EQUALS(b3Joint_GetBodyA(joint), parent) || B3_ID_EQUALS(b3Joint_GetBodyB(joint), parent))
                {
                    b3Joint_SetCollideConnected(joint, true);
                }
            }
        }
        while (r.count > 1 && rig.bones[r.count - 1].joint == ragdoll::Joint::Loose)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(r.count - 1)];
            if (B3_IS_NON_NULL(body) && b3Body_IsValid(body))
            {
                b3DestroyBody(body);
            }
            r.body[static_cast<za::SizeT>(r.count - 1)] = b3_nullBodyId;
            r.count--;
        }
    }
    za::Array<glm::quat, ragdoll::maxBones> rot{};
    za::Array<glm::vec3, ragdoll::maxBones> pos{};
    glm::vec3                               lo{1e30f}, hi{-1e30f};
    bool                                    awake = false;
    for (int b = 0; b < r.count; b++)
    {
        const b3BodyId         body    = r.body[static_cast<za::SizeT>(b)];
        const b3WorldTransform xf      = b3Body_GetTransform(body);
        rot[static_cast<za::SizeT>(b)] = fromB3(xf.q);
        pos[static_cast<za::SizeT>(b)] = world->toU(xf.p);
        awake                          = awake || b3Body_IsAwake(body);
        if (rig.bones[b].joint == ragdoll::Joint::Loose || partCut(r, b))
        {
            continue; // (his shotgun lying apart: not in his box)
        }
        const b3AABB box = partBox(r, b); // (not its held weapon's shape)
        lo               = glm::min(lo, world->toU(box.lowerBound));
        hi               = glm::max(hi, world->toU(box.upperBound));
    }
    holdWeldPoses(r, rot.data(), pos.data()); // (corpsegun: a gun hand's welded wrist drawn as welded)
    glm::quat frameRot;
    glm::vec3 framePos;
    ragdoll::bonePose(rig, ragdoll::poseOfFrame(r.rig->model, static_cast<int>(ent->v.frame)), 0, frameRot, framePos);
    const glm::vec3 origin = pos[0] - r.turn * (framePos * r.scale);
    if (origin.z < world->map->mins[2] - 1024.f)
    {
        // (Fallen out of the world: it stops there, as a prop.)
        for (int b = 0; b < r.count; b++)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            b3Body_SetLinearVelocity(body, b3Vec3_zero);
            b3Body_SetAngularVelocity(body, b3Vec3_zero);
            b3Body_SetAwake(body, false);
        }
    }
    store(origin, ent->v.origin);
    if (lo.x < hi.x)
    {
        const glm::vec3 mins = lo - origin, maxs = hi - origin;
        if (glm::any(glm::greaterThan(glm::abs(mins - vec(ent->v.mins)), glm::vec3{0.5f})) ||
            glm::any(glm::greaterThan(glm::abs(maxs - vec(ent->v.maxs)), glm::vec3{0.5f})))
        {
            store(mins, ent->v.mins);
            store(maxs, ent->v.maxs);
            store(maxs - mins, ent->v.size);
        }
    }
    ent->v.velocity[0] = ent->v.velocity[1] = ent->v.velocity[2] = 0.f;
    setFlag(ent, FL_ONGROUND, true);
    SV_LinkEdict(ent, false);
    s.origin = origin;
    s.asleep = !awake;
    // (The time of the message after this step: qcvm->time is advanced after the physics, SV_Physics.)
    const bool bleeds = limbsBleed(ent, r.born);
    ragdoll::server::publish(r.num,
                             r.rig,
                             r.count,
                             rot.data(),
                             pos.data(),
                             r.scale,
                             qcvm->time + host_frametime,
                             localHands,
                             r.cut,
                             bleeds,
                             !held && ent->v.health <= 0.f);
    fitRagdollGuns(r, ent, s); // (its gun shapes on its hands as drawn from this pose: vr_box3d_gunbody.cpp)
    RagdollBodies::Written& w = r.written;
    w.valid                   = r.count > 0;
    w.count                   = r.count;
    w.held                    = held;
    w.cut                     = r.cut;
    w.frame                   = ent->v.frame;
    w.bleeds                  = bleeds;
    w.origin                  = vec(ent->v.origin);
    w.mins                    = vec(ent->v.mins);
    w.maxs                    = vec(ent->v.maxs);
    w.rootPos                 = pos[0];
    w.rootRot                 = rot[0];
}
} // namespace box3d::detail
