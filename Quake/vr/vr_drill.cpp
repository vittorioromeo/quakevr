// vr_drill.cpp -- the drill's bit in the world (vr_drill.hpp).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "sys.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_drill.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "vr_mem.hpp"
#include "vr_blastcarve.hpp"
#include "vr_blastkinds.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_mpavatar.hpp"
#include "vr_particles.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_rubble.hpp"
#include "vr_trace.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_misc_d.hpp"

namespace qvr::drill
{
namespace
{

constexpr int   widChainsaw     = 14;    // QC WID_CHAINSAW: the drill is it with ...
constexpr int   flagDrill       = 1;     // ... QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr int   flagChain       = 8;     // QVR_WPNFLAG_SAW_CHAIN: the trigger runs the bit
constexpr int   flagBore        = 16384; // QVR_WPNFLAG_DRILL_BORE: the bit grinds a wall (Quake/game/vr_chainsaw.cpp)
constexpr int   flagMetal       = 32768; // QVR_WPNFLAG_DRILL_METAL: ... a metal one
constexpr int   maxPlayers      = 64;    // the bores kept (players past it grind, never bore)
constexpr float lineMostMetres  = 4.f;   // a hand's muzzle never farther (vr_physics.cpp weaponLineMaxMetres)
constexpr float newBoreDot      = 0.94f; // the bit turned further than this off a hole's axis: a new hole
constexpr float holeMouthBehind = 1.f;   // units the carve starts out of the wall (a clean mouth)
constexpr float rimSlack = 0.5f; // units past the hole's widest ring a bit's line still meets its rim (else: a new hole)
constexpr float boreLatch = 0.5f; // bitInHole: seconds the bit stays let into its hole after it last bored (a let-up)
// The model's bit (models_src/drill/README.md): its axis at z -3, from the sleeve at x 40.4 to the tip at 69.4.
constexpr glm::vec3 modelBitRoot{40.4f, 0.f, -3.f};
constexpr glm::vec3 modelBitTip{69.4f, 0.f, -3.f};
// The bit's steps as the model has them, back from the pilot's tip (x 69.4), in the model's units: measured from
// progs/v_drill.mdl by Misc/quakevr/models_src/drill/drill_measure.py (--check holds this table to the model). The
// pilot (its cone and its round shank), then the five steps narrowest first: each from its round face's front ring
// (its bevel and the next one's groove ahead of it) back to the next step's.
// clang-format off
constexpr BitStep steps[] = {
    {0.00f,  7.54f,  1.53f}, // the pilot: x 61.86 .. 69.4
    {7.54f,  10.61f, 2.61f}, // x 58.79 .. 61.86
    {10.61f, 14.24f, 3.46f}, // x 55.16 .. 58.79
    {14.24f, 17.59f, 4.23f}, // x 51.81 .. 55.16
    {17.59f, 21.49f, 5.03f}, // x 47.91 .. 51.81
    {21.49f, 24.28f, 5.82f}, // x 45.12 .. 47.91 (the widest)
};
// clang-format on
constexpr int   stepCount   = static_cast<int>(sizeof(steps) / sizeof(steps[0]));
constexpr float modelTipLen = 69.47f; // the model's grip (its origin) to the pilot's tip (69.4, 0, -3)

struct Bore
{
    bool      active{false};
    glm::vec3 entry{0.f}; // where the bit first met the wall
    glm::vec3 dir{0.f};   // the hole's axis
    float     acc{0.f};   // units bored since the last carve
    float     depth{0.f}; // how deep it is bored (the pilot's tip's deepest, from the entry along the axis)
};
Bore   bores[maxPlayers][2];          // seat-shared: the server's, per player and hand (0 main, 1 off)
double lastServerTime = 0.0;          // seat-shared: the server's clock (a new map or a load: the bores forgotten)
float  debrisDue[2]{0.f, 0.f};        // seat-shared: the local player's hands' debris owed (fractions carried)
float  remoteDue[maxPlayers][2]{};    // seat-shared: the other players' drills' debris owed (multiplayer: their copies)
double debrisTime          = -1.0;    // seat-shared: the client time of the last debris frame
const qmodel_t* drillModel = nullptr; // seat-shared: progs/v_drill.mdl, looked up once (the model table keeps it)
Stats           counts;               // seat-shared: the bores' and grinds' counts (vr_drill_test)
double boreSeen[2]{-1e9, -1e9}; // seat-shared: the client time the local hands' drills were last seen boring (bitInHole)

[[nodiscard]] bool metalAt(const glm::vec3& at, const glm::vec3& normal, char (&tex)[16])
{
    tex[0] = 0;
    if (!geomod::textureAt(glm::dvec3{at}, glm::dvec3{normal}, tex))
    {
        return false;
    }
    return blastcarve::materialOf(tex) == blastcarve::Material::Metal;
}

// A bore step's work, one a server frame (drill5, 2026-12-11: a step's six rings and its merge in one frame took
// 39.8 ms on the PC): a ring's carve, or the step's merge after its last ring, itself over mergeFrames frames (its
// pieces gathered and solved on the job pool, then made: blastcarve::mergeBegin / mergeFinish; in one frame it took
// 19 ms, its solve alone 23 ms on the pool). Queued in the order the grinds ran (players, then hands) and done first
// in, first out, one a frame while the world runs: the same carves in the same order and frames on the host, and on
// the clients that replay its records (vr_geomod_net). A new map or a load drops what is left (as the bores themselves).
enum class JobKind : za::U8
{
    Ring,        // a ring carved
    MergeBegin,  // the step's slivers gathered, their merge solved on the pool
    MergeSettle, // ... a frame its solve has (nothing else carved meanwhile: it would be solved again)
    MergeFinish  // ... and made (waited for if not done)
};
constexpr int mergeSettles = 3; // the frames between a merge's begin and its finish (72 Hz: 42 ms for the pool's solve)
struct Job
{
    deform::Carve shape; // the ring (merge: the step's whole hole, for its bounds)
    JobKind       kind{JobKind::Ring};
    int           owner{0};         // the bore's player * 2 + hand (its jobs counted in `queued`)
    float         z0{0.f}, z1{0.f}; // the ring's span, units deep (the debug line's)
    char          tex[16]{};        // the wall's texture (the debug line's)
};
struct JobQueue
{
    za::Vector<Job> jobs;
    za::SizeT       head{0};
    auto            members()
    {
        return qvr::mem::list(jobs, head);
    }
};
mem::Cache<JobQueue> jobQueue{"drill", mem::MapChange}; // seat-shared: the bores' work to do (a map change drops it)
int queued[maxPlayers * 2]{}; // seat-shared: each bore's jobs not yet done (a bore goes deeper only once it has none)

// One carve of the hole: the ring `s` (a cylinder along its axis from `z0` to `z1` units deep).
void carveSpan(const deform::Carve& s, float z0, float z1, int hand, const char* tex)
{
    const float             radius = static_cast<float>(s.radius);
    deform::WorldCarveStats st;
    const double            t0 = Sys_DoubleTime();
    const bool              ok = deform::carveWorld(s, radius > 3.f ? 3 : 2, st) && st.made >= 0;
    const double            ms = (Sys_DoubleTime() - t0) * 1000.0;
    (ok ? counts.carves : counts.refused)++;
    counts.worstMs = za::max(counts.worstMs, ms);
    counts.widest  = za::max(counts.widest, radius);
    if (vr_debug_chainsaw.value)
    {
        Con_Printf("drill: %s hand bores %s: %.1f..%.1f deep, radius %.2f: %s (%d cut, %d made, %.2f ms)\n",
                   hand == 0 ? "main" : "off",
                   tex[0] ? tex : "?",
                   z0,
                   z1,
                   radius,
                   ok ? "carved" : "refused",
                   st.cut,
                   st.made,
                   ms);
    }
}

// The next job of the queue done (one a server frame): a ring carved, or a step's slivers merged back.
void runJob()
{
    JobQueue& q = jobQueue;
    if (q.head >= q.jobs.size())
    {
        q.jobs.clear();
        q.head = 0;
        for (int& n : queued)
        {
            n = 0; // (none left: a map change's release took any a bore still counted)
        }
        return;
    }
    const Job& j    = q.jobs[q.head++];
    queued[j.owner] = za::max(0, queued[j.owner] - 1);
    if (j.kind == JobKind::MergeBegin)
    {
        // The cut's slivers merged back (as a crater's are after its cut, vr_blastcarve.cpp): a round cut leaves the
        // wall round it in long thin wedges, whose faces on the wall were not drawn (2026-12-11: a slot the hole's
        // width up and down the wall in the eye shot, the collision whole). The remote clients replay the merge.
        glm::dvec3 lo, hi;
        deform::shapeBounds(j.shape, lo, hi);
        blastcarve::mergeBegin(lo - glm::dvec3{1.0}, hi + glm::dvec3{1.0});
    }
    else if (j.kind == JobKind::MergeFinish)
    {
        counts.merged += blastcarve::mergeFinish();
    }
    else if (j.kind == JobKind::Ring)
    {
        carveSpan(j.shape, j.z0, j.z1, j.owner % 2, j.tex);
    }
    if (q.head >= q.jobs.size())
    {
        q.jobs.clear();
        q.head = 0;
    }
}

// One hand's running drill against the world (player `player`): its flags' bore bits (in `flags`), and the hole
// bored deeper (its rings and merge queued: runJob).
void grind(edict_t* ent, int player, int hand, Bore& b, int& flags)
{
    const auto&     f    = progs::fields();
    const glm::vec3 from = progs::fieldVec(ent, hand == 0 ? f.handpos : f.offhandpos);
    const glm::vec3 tip  = progs::fieldVec(ent, hand == 0 ? f.muzzlepos : f.offmuzzlepos);
    const float     len  = glm::distance(from, tip);
    if (len < 1.f || len > lineMostMetres * units::metresToUnits())
    {
        b.active = false;
        return;
    }
    const glm::vec3 dir   = (tip - from) / len;
    const float     k     = unitsPerModelUnit(len);
    const float     bit   = za::min(steps[stepCount - 1].to * k, len); // the bit's length (the widest step's back)
    const glm::vec3 root  = tip - dir * bit;
    float           reach = za::max(0.f, vr_drill_reach.value);
    if (b.active && glm::dot(dir, b.dir) >= newBoreDot)
    {
        // Held at its own hole: the level holds a held weapon out of the walls (vr_gun_wall_max), so the drawn tip
        // stays at the mouth as the hand presses on; the bit is in the hole, its tip at the bottom (2026-12-11: the
        // holes stopped 6 units deep, the tip held 1.5 short of the mouth).
        const glm::vec3 rel   = tip - b.entry;
        const float     along = glm::dot(rel, b.dir);
        const float     off   = glm::length(rel - b.dir * along);
        if (along > -2.f * reach - 1.f && off < steps[stepCount - 1].radius * k * za::max(0.1f, vr_drill_bore_scale.value))
        {
            reach = za::max(reach, b.depth - along + reach);
        }
    }
    const glm::vec3 end = tip + dir * reach;
    const trace_t   tr  = worldtrace::serverLine(root, end, ent, MOVE_NOMONSTERS);
    if (tr.fraction >= 1.f || tr.allsolid)
    {
        if (vr_debug_chainsaw.value && b.active)
        {
            Con_Printf("drill: the bit meets nothing (%s; the tip %.1f deep in the hole)\n",
                       tr.allsolid ? "all solid" : "clear",
                       glm::dot(tip - b.entry, b.dir));
        }
        return; // (in the air, or back in its hole short of the bottom: the hole kept, the bit going on in it)
    }
    edict_t*   hit    = tr.ent;
    const int  mi     = hit ? static_cast<int>(hit->v.modelindex) : 0;
    const bool world  = !hit || hit == qcvm->edicts ||
                        (mi > 0 && mi < MAX_MODELS && sv.models[mi] && brushes::isRuntime(sv.models[mi]));
    const bool brushy = world || (hit && static_cast<int>(hit->v.solid) == SOLID_BSP);
    if (!brushy)
    {
        return; // (a thing, not a wall: the game's grind)
    }
    const glm::vec3 at     = geom::vec(tr.endpos);
    const glm::vec3 normal = geom::vec(tr.plane.normal);
    char            tex[16];
    flags |= flagBore | (metalAt(at, normal, tex) ? flagMetal : 0);
    if (!world || !geomod::enabled())
    {
        if (vr_debug_chainsaw.value)
        {
            Con_Printf("drill: grinds %s, no hole (%s)\n",
                       hit ? PR_GetString(hit->v.classname) : "the world",
                       world ? "the destructible world off" : "not the world");
        }
        b.active = false; // (a door, a lift; or the world whole: ground, sparks, no hole)
        return;
    }
    geomod::prepare(); // (the map's classification on the pool before the first carve needs it)
    const float     scale   = za::max(0.1f, vr_drill_bore_scale.value);
    const float     widest  = steps[stepCount - 1].radius * k * scale;
    const float     along   = b.active ? glm::dot(at - b.entry, b.dir) : 0.f;
    const glm::vec3 offAxis = b.active ? (at - b.entry) - b.dir * along : glm::vec3{0.f};
    // (Off the axis past the widest ring, the line meets the wall beside the hole, not in it: a new hole where the bit
    // is. With 2 units of slack, a flat drill eased 5 units aside as it neared the wall bored the hole beside it
    // deeper and deeper, never in it, 2026-12-11. While only the pilot has cut, the hole follows the bit off the
    // pilot's ring: a flat drill settling as it bores (the walls' hold let go, bitInHole) left its hole's axis 2.7
    // units off the bit, which went through the narrower steps' wall.)
    const float pilot   = steps[0].radius * k * scale;
    const bool  shallow = b.depth < steps[1].from * k;
    const float off     = glm::length(offAxis);
    if (!b.active || glm::dot(dir, b.dir) < newBoreDot || off > widest + rimSlack ||
        (shallow && off > pilot + rimSlack) || along < -2.f)
    {
        if (vr_debug_chainsaw.value)
        {
            Con_Printf("drill: %s hand starts a hole at %.1f %.1f %.1f (was %s: along %.1f, off its axis %.1f)\n",
                       hand == 0 ? "main" : "off",
                       at.x,
                       at.y,
                       at.z,
                       b.active ? "boring" : "idle",
                       along,
                       glm::length(offAxis));
        }
        b        = Bore{};
        b.active = true;
        b.entry  = at;
        b.dir    = dir;
    }
    b.acc += za::max(0.f, vr_drill_bore_rate.value) * static_cast<float>(host_frametime);
    const float step  = za::max(0.5f, vr_drill_bore_step.value);
    const int   owner = player * 2 + hand;
    if (b.acc < step || geomod::staging() || blastcarve::pending() > 0 || queued[owner] > 0)
    {
        if (vr_debug_chainsaw.value && b.acc >= step)
        {
            Con_Printf("drill: the hole waits (staging %d, %d blasts pending, %d of its jobs queued)\n",
                       geomod::staging() ? 1 : 0,
                       blastcarve::pending(),
                       queued[owner]);
        }
        return;
    }
    // (no deeper than the bit is long, to the widest step's back: the collar and the housing stop at the wall)
    const float was   = b.depth;
    const float most  = steps[stepCount - 1].to * k;
    const float depth = za::min(most, za::max(was, za::max(0.f, glm::dot(at - b.entry, b.dir))) + step);
    b.acc             = 0.f;
    if (depth <= was + 0.01f)
    {
        return; // (bored as deep as the bit goes: it only grinds)
    }
    b.depth        = depth;
    counts.deepest = za::max(counts.deepest, depth);
    // Each step of the bit cuts its own ring as its front edge goes deeper (the narrower ones ahead of it): the hole
    // is the bit's own stepped shape, the pilot's at the bottom, the widest step's at the mouth. Queued, one a frame
    // (runJob), the pilot's first; then the step's merge.
    JobQueue& q = jobQueue;
    for (int i = 0; i < stepCount; i++)
    {
        const float front = depth - steps[i].from * k; // this step's front edge, units deep
        if (front <= 0.f)
        {
            break; // (not in the hole yet, nor any wider one)
        }
        Job j;
        j.z0           = za::max(-holeMouthBehind, za::min(was - steps[i].from * k, front - step) - 0.25f);
        j.z1           = front;
        j.shape.kind   = deform::ShapeKind::Cylinder;
        j.shape.a      = glm::dvec3{b.entry + b.dir * j.z0};
        j.shape.b      = glm::dvec3{b.entry + b.dir * j.z1};
        j.shape.radius = steps[i].radius * k * scale;
        j.owner        = owner;
        q_strlcpy(j.tex, tex, sizeof(j.tex));
        q.jobs.pushBack(j);
        queued[owner]++;
    }
    Job m;
    m.kind         = JobKind::MergeBegin;
    m.owner        = owner;
    m.shape.kind   = deform::ShapeKind::Cylinder;
    m.shape.a      = glm::dvec3{b.entry - b.dir * holeMouthBehind};
    m.shape.b      = glm::dvec3{b.entry + b.dir * depth};
    m.shape.radius = steps[stepCount - 1].radius * k * scale;
    q.jobs.pushBack(m);
    m.kind = JobKind::MergeSettle; // (its pair after it in the queue, mergeSettles frames on)
    for (int i = 0; i < mergeSettles; i++)
    {
        q.jobs.pushBack(m);
    }
    m.kind = JobKind::MergeFinish;
    q.jobs.pushBack(m);
    queued[owner] += mergeSettles + 2;
}

// Debris out of a hole a drill drawn as `ve` grinds (its weapon flags `flags`): `due` the fraction owed;
// the pieces thrown.
int debrisOf(const view::ViewEntity& ve, int flags, float& due, float dt, za::U32 salt)
{
    due += vr_drill_debris.value * dt;
    const int n = static_cast<int>(due);
    if (n <= 0)
    {
        return 0;
    }
    due -= static_cast<float>(n);
    const glm::vec3 root = view::modelPoint(ve, modelBitRoot);
    const glm::vec3 tip  = view::modelPoint(ve, modelBitTip);
    const glm::vec3 axis = tip - root;
    const float     len  = glm::length(axis);
    if (len < 0.01f)
    {
        return 0;
    }
    const glm::vec3 dir = axis / len;
    const trace_t   tr  = worldtrace::world(root, tip + dir * (za::max(0.f, vr_drill_reach.value) + 1.f));
    const glm::vec3 at  = tr.fraction < 1.f ? geom::vec(tr.endpos) : tip;
    const glm::vec3 nrm = tr.fraction < 1.f ? geom::vec(tr.plane.normal) : -dir;
    char            tex[16];
    if ((flags & flagMetal) || (!metalAt(at, nrm, tex) && !tex[0]))
    {
        particles::contactSparks(at + nrm * 0.5f, 4 * n); // metal (or no texture known): sparks off the bit
        return n;
    }
    const auto seed = static_cast<za::U32>(cl.time * 1000.0) * 2u + salt;
    rubble::spawn(tex, at + nrm * 0.5f, nrm, 1.5f, n, seed); // chips of the wall and dust out of the hole
    return n;
}

} // namespace

const BitStep* bitSteps(int& count)
{
    count = stepCount;
    return steps;
}

float unitsPerModelUnit(float handToTip)
{
    if (!drillModel)
    {
        drillModel = Mod_ForName("progs/v_drill.mdl", false);
    }
    const weapons::ModelTransform t = drillModel ? weapons::modelTransform(drillModel) : weapons::ModelTransform{};
    if (t.active && t.scale.x > 0.f && t.k > 0.f)
    {
        return t.scale.x * t.k; // (the drawn drill's: its Scale times the guns' scale, as the client draws it)
    }
    return handToTip > 0.f ? handToTip / modelTipLen : 0.38f; // (no slot: the hand to the tip as the model's)
}

float bitRadius(float handToTip)
{
    return steps[stepCount - 1].radius * unitsPerModelUnit(handToTip);
}

float bitInHole(int hand, float handToTip)
{
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    const view::ViewEntity* ve = view::heldWeapon(hand);
    if (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
    {
        boreSeen[hand] = -1e9;
        return 0.f;
    }
    const double now   = cl.time;
    const int    flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    if (flags & flagBore)
    {
        boreSeen[hand] = now;
    }
    else if (now < boreSeen[hand] || now - boreSeen[hand] > static_cast<double>(boreLatch))
    {
        boreSeen[hand] = -1e9; // (a map's or a load's clock gone back: forgotten)
        return 0.f;
    }
    return za::min(steps[stepCount - 1].to * unitsPerModelUnit(handToTip), handToTip);
}

Stats& stats()
{
    return counts;
}

void noteGrind(float hurt, bool bled, bool bound)
{
    counts.grinds++;
    counts.damage += hurt;
    counts.bled += bled ? 1 : 0;
    counts.binds += bound ? 1 : 0;
}

void serverFrame(bool ran)
{
    if (!sv.active || !sv.worldmodel)
    {
        return;
    }
    if (qcvm->time < lastServerTime)
    {
        for (auto& p : bores)
        {
            p[0] = Bore{};
            p[1] = Bore{};
        }
        counts = Stats{};
        jobQueue.jobs.clear(); // (a map's or a load's world: the queued rings were the old one's)
        jobQueue.head = 0;
        blastcarve::mergeCancel(); // (a merge begun: the old world's)
        for (int& n : queued)
        {
            n = 0;
        }
    }
    lastServerTime = qcvm->time;
    const progs::ServerVm vm;
    const auto&           f = progs::fields();
    if (f.weaponflags < 0 || f.weaponflags2 < 0 || f.weapon2 < 0 || f.muzzlepos < 0 || f.offmuzzlepos < 0)
    {
        return;
    }
    for (int i = 0; i < svs.maxclients && i < maxPlayers; i++)
    {
        client_t& c = svs.clients[i];
        if (!c.active || !c.edict || c.edict->free)
        {
            continue;
        }
        edict_t* ent = c.edict;
        for (int hand = 0; hand < 2; hand++)
        {
            const float w     = hand == 0 ? ent->v.weapon : progs::fieldFloat(ent, f.weapon2);
            float&      field = progs::fieldFloat(ent, hand == 0 ? f.weaponflags : f.weaponflags2);
            const int   was   = static_cast<int>(field);
            Bore&       b     = bores[i][hand];
            if (static_cast<int>(w) != widChainsaw || !(was & flagDrill))
            {
                b.active = false;
                continue;
            }
            int flags = was & ~(flagBore | flagMetal);
            if (ran && (was & flagChain) && ent->v.health > 0.f)
            {
                grind(ent, i, hand, b, flags);
            }
            if (flags != was)
            {
                field = static_cast<float>(flags);
            }
        }
    }
    if (ran)
    {
        runJob(); // (one a frame: a ring, or a step's merge)
    }
}

void viewFrame()
{
    const double now = cl.time;
    const float  dt  = debrisTime < 0.0 ? 0.f : static_cast<float>(za::clamp(now - debrisTime, 0.0, 0.1));
    debrisTime       = now;
    for (int h = 0; h < 2; h++)
    {
        const view::ViewEntity* ve = view::heldWeapon(h);
        const int flags = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
        if (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill) || !(flags & flagBore) ||
            vr_drill_debris.value <= 0.f)
        {
            debrisDue[h] = 0.f;
            continue;
        }
        (void)debrisOf(*ve, flags, debrisDue[h], dt, static_cast<za::U32>(h));
    }
    // The other players' drills (multiplayer): their copies' bits, their flags as the server sends them (his avatar's
    // guns' looks), so the chips and sparks fly out of the holes they bore here too.
    for (int e = 1; e <= cl.maxclients && e <= maxPlayers; e++)
    {
        const mpavatar::Avatar* av = e != cl.viewentity ? mpavatar::of(e) : nullptr;
        for (int h = 0; h < 2; h++)
        {
            const view::ViewEntity* ve    = av && av->valid ? mpavatar::drawnWeapon(e, h) : nullptr;
            const int               flags = av ? static_cast<int>(av->look[h].flags) : 0;
            if (av && av->valid && av->look[h].has(VrGunLook::gunBit) && (flags & flagDrill) && (flags & flagBore))
            {
                counts.remoteBoring++; // (vr_drill_test remote)
            }
            if (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill) || !(flags & flagBore) ||
                vr_drill_debris.value <= 0.f)
            {
                remoteDue[e - 1][h] = 0.f;
                continue;
            }
            counts.remoteDebris += debrisOf(*ve, flags, remoteDue[e - 1][h], dt, static_cast<za::U32>(e * 2 + h + 2));
        }
    }
}

} // namespace qvr::drill
