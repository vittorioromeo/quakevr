// vr_box3d_diag_perf.cpp -- the physics timing commands: the step's and the frame's times, the multithreaded
// bench. Moved out of vr_box3d_diag.cpp; what they share with it is vr_box3d_diag_internal.hpp.

#include "q_defs.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/UpperBound.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "vr_jobs.hpp"
#include "vr_ragactive.hpp"
#include "vr_stats.hpp"
#include "vr_testkit.hpp"

#include "vr_box3d_diag_internal.hpp"
#include "vr_box3d_internal.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace box3d::detail
{

#ifndef QVR_NO_TESTS
// A single spherical part without contacts lets us check the integrated force and torque against
// F/m and torque/I. A hit is an impulse, so only the sustained drive should be repeated.
void driveCheck_f()
{
    testkit::Tally tally;
    for (const int hz : {10, 20, 30, 45, 72, 90, 120})
    {
        b3WorldDef wd      = b3DefaultWorldDef();
        wd.gravity         = b3Vec3_zero;
        const b3WorldId id = b3CreateWorld(&wd);
        const auto      r  = za::makeUnique<RagdollBodies>();
        r->num = r->count     = 1;
        b3BodyDef bd          = b3DefaultBodyDef();
        bd.type               = b3_dynamicBody;
        const b3BodyId   body = r->body[0] = b3CreateBody(id, &bd);
        const b3ShapeDef shape             = b3DefaultShapeDef();
        const b3Sphere   sphere{b3Vec3_zero, 0.5f};
        b3CreateSphereShape(body, &shape, &sphere);
        const float      mass    = b3Body_GetMass(body);
        const float      inertia = 0.4f * mass * sphere.radius * sphere.radius;
        const float      dt      = 1.f / static_cast<float>(hz);
        const int        pieces  = stepPieces(dt);
        ragactive::Parts part;
        part.body   = r->body.data();
        part.count  = 1;
        part.force  = r->driveForce.data();
        part.torque = r->driveTorque.data();
        b3Body_ApplyLinearImpulseToCenter(body, b3Vec3{0.f, mass, 0.f}, true);
        for (int tick = 0; tick < hz; tick++)
        {
            r->driveForce[0] = r->driveTorque[0] = {};
            r->driveForceAt                      = tick;
            ragactive::detail::pushPart(part, 0, {mass, 0.f, 0.f});
            ragactive::detail::pushPart(part, 0, {2.f * mass, 0.f, 0.f});
            ragactive::detail::torquePart(part, 0, {0.f, 0.f, 2.f * inertia});
            for (int i = 0; i < pieces; i++)
            {
                if (i)
                    repeatRagdollForces(*r, tick);
                b3World_Step(id, dt / static_cast<float>(pieces), 2);
            }
        }
        // A later frame with no drive must not inherit the previous frame's forces.
        repeatRagdollForces(*r, hz);
        b3World_Step(id, dt, 2);
        const float linear  = glm::length(glmv(b3Body_GetLinearVelocity(body)) - glm::vec3{3.f, 1.f, 0.f});
        const float angular = glm::length(glmv(b3Body_GetAngularVelocity(body)) - glm::vec3{0.f, 0.f, 2.f});
        const bool  ok      = tally.check(linear < 0.0001f && angular < 0.0001f);
        Con_Printf("drivecheck: %d Hz, %d pieces, errors %.7f m/s %.7f rad/s %s\n", hz, pieces, linear, angular, ok ? "PASS" : "FAIL");
        b3DestroyWorld(id);
    }
    tally.verdict("vr_ragdrive_test");
}
#endif


namespace
{

// The q quantile (0..1) of sorted samples (0: none).
[[nodiscard]] double quantile(const za::Vector<float>& sorted, double q)
{
    return static_cast<double>(vrstats::quantileSorted(sorted.data(), sorted.size(), q, vrstats::Rank::Count));
}

} // namespace

// vr_physics_steptime [bins]: Box3D's step time a frame since it last printed (the average, the median, the 95th
// percentile and the worst, ms), the awake bodies on average, and its workers (vr_box3d_threads); then starts counting
// again. A bench: run it, play, run it again (Misc/quakevr/box3dmt/pilebench.py). `bins`: also the frames by the awake
// bodies as their step began (what Physics Threads From compares), each range's frames, median and 95th percentile; and
// Box3D's own profile (ms a frame: where the step went). The first call starts keeping each frame's sample: its median
// and percentiles are 0 (its means, worst and counts are the frames' since the world was made, as before).
void steptime_f()
{
    stepTiming = true;
    if (!world)
    {
        Con_Printf("vr_physics_steptime: no physics world\n");
        return;
    }
    const int         n = za::max(world->stepFrames, 1);
    za::Vector<float> ms;
    ms.reserve(world->stepSamples.size());
    for (const World::StepSample& x : world->stepSamples)
    {
        ms.pushBack(x.ms);
    }
    za::quickSort(ms.begin(), ms.end());
    const za::SizeT over = static_cast<za::SizeT>(ms.end() - za::upperBound(ms.begin(), ms.end(), 2.f));
    Con_Printf(
        "vr_physics_steptime: %d frames, step %.3f ms (median %.3f, p95 %.3f, p99 %.3f, worst %.3f; %d over 2 ms), "
        "%.1f bodies awake, %d bodies, %d workers, %d new props put off (vr_box3d_new_props_ms)\n",
        world->stepFrames,
        world->stepTime * 1000.0 / n,
        quantile(ms, 0.5),
        quantile(ms, 0.95),
        quantile(ms, 0.99),
        world->stepTimeMax * 1000.0,
        static_cast<int>(over),
        static_cast<double>(world->stepAwake) / n,
        b3World_GetCounters(world->id).bodyCount,
        world->tasks.workers,
        world->newPropsHeld);
    Con_Printf("vr_physics_steptime gibs: %d awake at most, %d settled (vr_box3d_gibs_awake_max %g, gib bullets %g, gib sleep %g)\n",
               world->gibsAwakeMost,
               world->gibsSettled,
               static_cast<double>(vr_box3d_gibs_awake_max.value),
               static_cast<double>(vr_box3d_gib_bullets.value),
               static_cast<double>(vr_box3d_gib_sleep.value));
    world->gibsAwakeMost = 0;
    world->gibsSettled   = 0;
    {
        // (questspikes3) the bodies awake now, by what they are
        int gibs = 0, gibsFast = 0, props = 0, corpses = 0, others = 0, parts = 0;
        for (za::SizeT num = 1; num < world->slots.size(); num++)
        {
            const Slot& s = world->slots[num];
            if (s.kind == Kind::None || B3_IS_NULL(s.body) || !b3Body_IsValid(s.body) || !b3Body_IsAwake(s.body))
            {
                continue;
            }
            if (s.kind == Kind::Prop && s.gib)
            {
                gibs++;
                gibsFast += b3Length(b3Body_GetLinearVelocity(s.body)) >= vr_box3d_gibs_awake_speed.value ? 1 : 0;
            }
            else if (s.kind == Kind::Prop)
            {
                props++;
            }
            else if (s.kind == Kind::Corpse)
            {
                corpses++;
            }
            else
            {
                others++;
            }
        }
        for (const RagdollBodies& r : world->ragdolls)
        {
            for (int p = 0; p < r.count; p++)
            {
                const b3BodyId body = r.body[static_cast<za::SizeT>(p)];
                parts += r.num != 0 && B3_IS_NON_NULL(body) && b3Body_IsValid(body) && b3Body_IsAwake(body) ? 1 : 0;
            }
        }
        Con_Printf("vr_physics_steptime awake now: gibs %d (%d fast), other props %d, corpses %d, ragdoll parts %d, others %d\n",
                   gibs,
                   gibsFast,
                   props,
                   corpses,
                   parts,
                   others);
    }
    {
        // (box3dpre) before the step: beforeStep (the props' hit boxes and water) and ragdollsInLiquids, a tick
        const World::PreStats& p = world->pre;
        const double           k = 1.0 / za::max(p.ticks, 1);
        Con_Printf(
            "vr_physics_steptime pre: %d ticks, before %.4f ms (touch %.4f, axe %.4f, water %.4f), liquids %.4f ms a "
            "tick\n",
            p.ticks,
            p.beforeS * 1000.0 * k,
            p.touchS * 1000.0 * k,
            p.axeS * 1000.0 * k,
            p.waterS * 1000.0 * k,
            p.liquidsS * 1000.0 * k);
        Con_Printf(
            "vr_physics_steptime pre props: %.1f awake, %.1f moving, %.1f touchNearby, %.2f SV_Move, %.1f water "
            "tests (%.1f kept), %.1f wet, %.1f sleepless, %.1f floating (%.1f gibs), %.1f calmed a tick\n",
            static_cast<double>(p.awakeProps) * k,
            static_cast<double>(p.moving) * k,
            static_cast<double>(p.touchCalls) * k,
            static_cast<double>(p.svMoves) * k,
            static_cast<double>(p.waterCalls) * k,
            static_cast<double>(p.waterKept) * k,
            static_cast<double>(p.wet) * k,
            static_cast<double>(p.sleepless) * k,
            static_cast<double>(p.floating) * k,
            static_cast<double>(p.floatingGibs) * k,
            static_cast<double>(p.calmed) * k);
        Con_Printf(
            "vr_physics_steptime pre ragdolls: %.1f with awake parts (%.1f dry by their box), %.1f parts tested, "
            "%.1f wet, %.1f corpses a tick\n",
            static_cast<double>(p.ragdolls) * k,
            static_cast<double>(p.ragdollsDry) * k,
            static_cast<double>(p.bones) * k,
            static_cast<double>(p.bonesWet) * k,
            static_cast<double>(p.corpses) * k);
        Con_Printf("vr_physics_steptime pre water: %.2f tests over 5 us a tick, the slowest %.1f us at (%.0f %.0f %.0f)\n",
                   static_cast<double>(p.waterSlow) * k,
                   p.waterWorstS * 1e6,
                   static_cast<double>(p.waterWorstAt.x),
                   static_cast<double>(p.waterWorstAt.y),
                   static_cast<double>(p.waterWorstAt.z));
        world->pre = World::PreStats{};
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "props"))
    {
        // (box3dpre) the awake props now by class: how many, wet, kept awake in water, moving (over 1 u/s)
        struct ClassCount
        {
            const char* name;
            int         awake, wet, sleepless, moving;
        };
        za::Vector<ClassCount> classes;
        const progs::ServerVm  vm;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            const za::SizeT num = static_cast<za::SizeT>(NUM_FOR_EDICT(e));
            if (num >= world->slots.size())
            {
                return;
            }
            const Slot& s = world->slots[num];
            if (s.kind != Kind::Prop || B3_IS_NULL(s.body) || !b3Body_IsValid(s.body) || !b3Body_IsAwake(s.body))
            {
                return;
            }
            const char* name = PR_GetString(e->v.classname);
            ClassCount* c    = nullptr;
            for (ClassCount& x : classes)
            {
                if (!ZA_STRCMP(x.name, name))
                {
                    c = &x;
                    break;
                }
            }
            if (!c)
            {
                classes.pushBack(ClassCount{name, 0, 0, 0, 0});
                c = &classes.back();
            }
            c->awake++;
            c->wet += s.wet ? 1 : 0;
            c->sleepless += s.sleepless ? 1 : 0;
            c->moving += b3Length(b3Body_GetLinearVelocity(s.body)) * world->m2u > 1.f ? 1 : 0;
        });
        for (const ClassCount& c : classes)
        {
            Con_Printf("vr_physics_steptime awake %s: %d, %d wet, %d sleepless, %d moving\n",
                       c.name,
                       c.awake,
                       c.wet,
                       c.sleepless,
                       c.moving);
        }
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "bins"))
    {
        constexpr int edges[] = {0, 10, 25, 50, 75, 100, 125, 150, 200, 300, 500, 1000, 100000};
        for (za::SizeT b = 0; b + 1 < sizeof(edges) / sizeof(edges[0]); b++)
        {
            ms.clear();
            for (const World::StepSample& x : world->stepSamples)
            {
                if (x.awake >= edges[b] && x.awake < edges[b + 1])
                {
                    ms.pushBack(x.ms);
                }
            }
            if (ms.empty())
            {
                continue;
            }
            za::quickSort(ms.begin(), ms.end());
            Con_Printf("vr_physics_steptime bin %d %d: %d frames, median %.4f, p95 %.4f\n",
                       edges[b],
                       edges[b + 1],
                       static_cast<int>(ms.size()),
                       quantile(ms, 0.5),
                       quantile(ms, 0.95));
        }
        const b3Profile& p = world->stepProfile;
        const float      k = 1.f / static_cast<float>(n);
        Con_Printf(
            "vr_physics_steptime profile: step %.3f pairs %.3f collide %.3f solve %.3f (setup %.3f constraints %.3f "
            "[prepare %.3f intvel %.3f warm %.3f impulses %.3f intpos %.3f relax %.3f restitution %.3f store %.3f] "
            "transforms %.3f split %.3f refit %.3f bullets %.3f sleep %.3f)\n",
            p.step * k,
            p.pairs * k,
            p.collide * k,
            p.solve * k,
            p.solverSetup * k,
            p.constraints * k,
            p.prepareConstraints * k,
            p.integrateVelocities * k,
            p.warmStart * k,
            p.solveImpulses * k,
            p.integratePositions * k,
            p.relaxImpulses * k,
            p.restitution * k,
            p.storeImpulses * k,
            p.transforms * k,
            p.splitIslands * k,
            p.refit * k,
            p.bullets * k,
            p.sleepIslands * k);
        // (worldcells: the level's chunks against the whole mesh -- more contacts with the same bodies is the seams'
        // cost, the same contacts and more pair time the broadphase's)
        const b3Counters c = b3World_GetCounters(world->id);
        Con_Printf("vr_physics_steptime counters: shapes %d contacts %d (awake %d) static tree height %d tree height %d\n",
                   c.shapeCount,
                   c.contactCount,
                   c.awakeContactCount,
                   c.staticTreeHeight,
                   c.treeHeight);
    }
    world->stepProfile = b3Profile{};
    world->stepSamples.clear();
    world->stepTime    = 0.0;
    world->stepTimeMax = 0.0;
    world->stepFrames  = 0;
    world->stepAwake   = 0;
}

namespace
{
// The part of ragdoll `r` that `body` is, or -1.
[[nodiscard]] int partOf(const RagdollBodies& r, b3BodyId body)
{
    for (int p = 0; p < r.count; p++)
    {
        if (!partCut(r, p) && B3_ID_EQUALS(r.body[static_cast<za::SizeT>(p)], body))
        {
            return p;
        }
    }
    return -1;
}
} // namespace

void ragdollContactSplit(int (&out)[contactSplits])
{
    constexpr int most = 64;
    for (const RagdollBodies& r : world->ragdolls)
    {
        if (r.num == 0 || r.count == 0 || B3_IS_NULL(r.body[0]) || !b3Body_IsValid(r.body[0]))
        {
            continue;
        }
        for (int p = 0; p < r.count; p++)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(p)];
            if (partCut(r, p) || !b3Body_IsAwake(body))
            {
                continue;
            }
            za::Array<b3ContactData, most> contacts{};
            const int                      n = b3Body_GetAllContactData(body, contacts.data(), most);
            for (int c = 0; c < n; c++)
            {
                const b3ContactData& d     = contacts[static_cast<za::SizeT>(c)];
                const b3ShapeId      other = B3_ID_EQUALS(b3Shape_GetBody(d.shapeIdA), body) ? d.shapeIdB : d.shapeIdA;
                const b3BodyId       ob    = b3Shape_GetBody(other);
                const za::U64        cat   = b3Shape_GetFilter(other).categoryBits;
                const int            num   = numOf(other);
                const bool ragdoll = (cat & catCorpse) && num > 0 && num < static_cast<int>(world->slots.size()) &&
                                     world->slots[num].ragdoll >= 0;
                if (ragdoll && b3Body_IsAwake(ob) && ob.index1 < body.index1)
                {
                    continue; // (seen from the other part too: counted there)
                }
                int kind = SplitOther;
                if (ragdoll && num == r.num)
                {
                    const int q = partOf(r, ob);
                    kind        = q >= 0 && (r.rig->bones[p].parent == q || r.rig->bones[q].parent == p)
                                      ? SplitSelfJoined
                                      : SplitSelfApart;
                }
                else if (ragdoll)
                {
                    kind = SplitRagdolls;
                }
                else if (cat & (catReach | catHand))
                {
                    kind = SplitHands;
                }
                else if (cat & (catWorld | catMover))
                {
                    kind = SplitWorld;
                }
                out[kind + (d.manifoldCount > 0 ? 0 : 1)]++;
            }
        }
    }
}

// vr_physics_frametime [<label>]: each server frame's physics since it last printed, by phase (framePhaseNames; ms: the
// mean, median, 95th and 99th percentiles and the worst), with the wall-clock time and the host frames between the two
// calls (the whole frame's cost, with vr_fixed_frames: a test run's same frames); then starts counting again (the first
// call starts it: no samples kept before). A bench: Misc/quakevr/physbench/physbench.py.
void frametime_f()
{
    frameTiming             = true;
    const double now        = Sys_DoubleTime();
    const double wall       = frameLastWall > 0.0 ? now - frameLastWall : 0.0;
    const int    hostFrames = host_framecount - frameLastHostFrame;
    frameLastWall           = now;
    frameLastHostFrame      = host_framecount;
    const char* label       = Cmd_Argc() > 1 ? Cmd_Argv(1) : "-";
    if (!world)
    {
        Con_Printf("vr_physics_frametime %s: no physics world\n", label);
        return;
    }
    const za::Vector<World::FrameSample>& samples = world->frameSamples;
    double                                awake = 0.0, contacts = 0.0, islands = 0.0, reach = 0.0;
    for (const World::FrameSample& x : samples)
    {
        awake += x.awake;
        contacts += x.contacts;
        islands += x.islands;
        reach += x.reachTouches;
    }
    const double     per = samples.empty() ? 0.0 : 1.0 / static_cast<double>(samples.size());
    const b3Counters c   = b3World_GetCounters(world->id);
    Con_Printf(
        "vr_physics_frametime %s: %d frames, %d host frames in %.3f s (%.4f ms a host frame), %.1f awake, %d bodies, "
        "%d contacts\n",
        label,
        static_cast<int>(samples.size()),
        hostFrames,
        wall,
        hostFrames > 0 ? wall * 1000.0 / hostFrames : 0.0,
        awake * per,
        c.bodyCount,
        c.contactCount);
    // (counts, not times: the same on any machine under any load)
    Con_Printf(
        "vr_physics_frametime %s counts: a frame %.1f awake bodies, %.1f contacts stepped, %.1f islands, %.2f hand "
        "contacts\n",
        label,
        awake * per,
        contacts * per,
        islands * per,
        reach * per);
    double split[contactSplits]{};
    for (const World::FrameSample& x : samples)
    {
        for (int k = 0; k < contactSplits; k++)
        {
            split[k] += x.split[k];
        }
    }
    // (a line each: the console wraps long lines, and the tests' filters see the first part only)
    for (int k = 0; k < contactSplits; k += 2)
    {
        Con_Printf("vr_physics_frametime %s split: %s %.1f touching, %.1f near (a frame, the awake ragdolls' parts)\n",
                   label,
                   contactSplitNames[k / 2],
                   split[k] * per,
                   split[k + 1] * per);
    }
    za::Vector<float> ms;
    ms.reserve(samples.size());
    for (int p = 0; p < framePhases; p++)
    {
        ms.clear();
        double sum = 0.0;
        for (const World::FrameSample& x : samples)
        {
            ms.pushBack(x.ms[p]);
            sum += x.ms[p];
        }
        za::quickSort(ms.begin(), ms.end());
        Con_Printf("vr_physics_frametime %s %s: mean %.4f median %.4f p95 %.4f p99 %.4f worst %.4f\n",
                   label,
                   framePhaseNames[p],
                   ms.empty() ? 0.0 : sum / static_cast<double>(ms.size()),
                   quantile(ms, 0.5),
                   quantile(ms, 0.95),
                   quantile(ms, 0.99),
                   ms.empty() ? 0.0 : static_cast<double>(ms.back()));
    }
    world->frameSamples.clear();
}

// vr_physics_mtbench [<bodies> [<steps> [chains]]]: Box3D on the pool, alone (archive/ROUND21.md, "Box3D on the pool").
// A world of its own: a floor, `bodies` boxes (60 cm and 90 cm cubes: a small explosive box, a crate; 200) in leaning
// columns of 10 that topple into a pile, stepped `steps` times (300) at 1/72 s with vr_box3d_substeps, from the same
// start with each worker count (1, 2, 3, 4, 6, 8, 16 and all the pool's, as far as the pool goes): each count's step
// time, its awake bodies and a hash of every body's place, turn and velocities after, which must be the same for every
// count. `chains`: every third column a ragdoll's chain instead (capsules jointed as the ragdolls' limbs: ball and
// hinge joints with limits, friction and springs), so the joints' solver is in the proof too.
void mtbench_f()
{
    const int       bodies   = Cmd_Argc() > 1 ? CLAMP(1, Q_atoi(Cmd_Argv(1)), 5000) : 200;
    const int       steps    = Cmd_Argc() > 2 ? CLAMP(1, Q_atoi(Cmd_Argv(2)), 100000) : 300;
    const bool      chains   = Cmd_Argc() > 3 && !q_strcasecmp(Cmd_Argv(3), "chains");
    const int       substeps = CLAMP(1, static_cast<int>(vr_box3d_substeps.value), 8);
    const int       most     = jobs::pool() ? za::min(jobs::workers() + 1, B3_MAX_WORKERS) : 1;
    za::Vector<int> counts;
    for (const int n : {1, 2, 3, 4, 6, 8, 16})
    {
        if (n < most)
        {
            counts.pushBack(n);
        }
    }
    counts.pushBack(most);
    const za::UniquePtr<StepTasks> tasks = za::makeUnique<StepTasks>();
    za::U64                        first = 0;
    bool                           same  = true;
    for (const int workers : counts)
    {
        tasks->workers                = workers;
        b3WorldDef def                = b3DefaultWorldDef();
        def.gravity                   = b3Vec3{0.f, 0.f, -9.81f};
        def.enableSleep               = true;
        def.enableContinuous          = true;
        def.isotropicInertiaTolerance = 0.f; // as the game's world (vr_box3d.cpp)
        def.workerCount               = static_cast<za::U32>(workers);
        def.enqueueTask               = enqueueStepTask;
        def.finishTask                = finishStepTask;
        def.userTaskContext           = tasks.get();
        const b3WorldId id            = b3CreateWorld(&def);
        b3BodyDef       floorDef      = b3DefaultBodyDef();
        floorDef.position             = b3Pos{0.f, 0.f, -0.5f};
        const b3ShapeDef shape        = b3DefaultShapeDef();
        const b3BoxHull  floorHull    = b3MakeBoxHull(100.f, 100.f, 0.5f);
        b3CreateHullShape(b3CreateBody(id, &floorDef), &shape, &floorHull.base);
        const b3BoxHull      small = b3MakeCubeHull(0.3f), crate = b3MakeCubeHull(0.45f);
        za::Vector<b3BodyId> made;
        const int            columns = (bodies + 9) / 10,
                             side    = za::max(1, static_cast<int>(za::ceil(za::sqrt(static_cast<float>(columns)))));
        for (int i = 0; i < bodies; i++)
        {
            const int column = i / 10, level = i % 10;
            if (chains && column % 3 == 2)
            {
                // A ragdoll's limbs: capsules (16 cm thick, 56 cm long) on end, each jointed to the one under it as the
                // ragdolls' are (a ball with cone and twist limits, or a hinge with its limits; joint friction and a
                // spring), each a little further along x: the chain buckles and falls.
                b3BodyDef body    = b3DefaultBodyDef();
                body.type         = b3_dynamicBody;
                body.position     = b3Pos{static_cast<float>(column % side) * 2.5f + static_cast<float>(level) * 0.05f,
                                          static_cast<float>(column / side) * 2.5f,
                                          0.3f + static_cast<float>(level) * 0.58f};
                const b3BodyId  b = b3CreateBody(id, &body);
                const b3Capsule capsule{b3Vec3{0.f, 0.f, -0.2f}, b3Vec3{0.f, 0.f, 0.2f}, 0.08f};
                b3CreateCapsuleShape(b, &shape, &capsule);
                if (level > 0)
                {
                    const auto joint = [&](b3JointDef& base)
                    {
                        base.bodyIdA     = made.back();
                        base.bodyIdB     = b;
                        base.localFrameA = b3Transform{b3Vec3{0.025f, 0.f, 0.29f}, b3Quat_identity};
                        base.localFrameB = b3Transform{b3Vec3{-0.025f, 0.f, -0.29f}, b3Quat_identity};
                    };
                    if (level % 2)
                    {
                        b3SphericalJointDef jd = b3DefaultSphericalJointDef();
                        joint(jd.base);
                        jd.enableConeLimit  = true;
                        jd.coneAngle        = 0.8f;
                        jd.enableTwistLimit = true;
                        jd.lowerTwistAngle  = -0.5f;
                        jd.upperTwistAngle  = 0.5f;
                        jd.enableMotor      = true;
                        jd.maxMotorTorque   = 0.5f;
                        jd.enableSpring     = true;
                        jd.hertz            = 2.f;
                        jd.dampingRatio     = 1.f;
                        b3CreateSphericalJoint(id, &jd);
                    }
                    else
                    {
                        b3RevoluteJointDef jd = b3DefaultRevoluteJointDef();
                        joint(jd.base);
                        jd.enableLimit    = true;
                        jd.lowerAngle     = -1.2f;
                        jd.upperAngle     = 0.2f;
                        jd.enableMotor    = true;
                        jd.maxMotorTorque = 0.5f;
                        b3CreateRevoluteJoint(id, &jd);
                    }
                }
                made.pushBack(b);
                continue;
            }
            const bool  big  = column % 2 == 1;
            const float half = big ? 0.45f : 0.3f;
            b3BodyDef   body = b3DefaultBodyDef();
            body.type        = b3_dynamicBody;
            // Each level 10 cm further along x than the one under it, and turned (as vr_physics_pile): they lean and fall.
            body.position    = b3Pos{static_cast<float>(column % side) * 2.5f + static_cast<float>(level) * 0.1f,
                                     static_cast<float>(column / side) * 2.5f,
                                     0.02f + static_cast<float>(level) * (2.f * half + 0.02f) + half};
            body.rotation    = b3MakeQuatFromAxisAngle(b3Vec3{0.f, 0.f, 1.f},
                                                       static_cast<float>((i * 37) % 90) * (3.14159265f / 180.f));
            const b3BodyId b = b3CreateBody(id, &body);
            b3CreateHullShape(b, &shape, big ? &crate.base : &small.base);
            made.pushBack(b);
        }
        double  time  = 0.0;
        za::U64 awake = 0;
        for (int i = 0; i < steps; i++)
        {
            tasks->next.storeRelaxed(0);
            applySimdWidth(id);
            const double t0 = Sys_DoubleTime();
            b3World_Step(id, 1.f / 72.f, substeps);
            time += Sys_DoubleTime() - t0;
            awake += static_cast<za::U64>(b3World_GetAwakeBodyCount(id));
        }
        za::U64    h   = 1469598103934665603ull;
        const auto mix = [&h](const void* p, za::SizeT n)
        {
            for (za::SizeT k = 0; k < n; k++)
            {
                h = (h ^ static_cast<const unsigned char*>(p)[k]) * 1099511628211ull;
            }
        };
        for (const b3BodyId b : made)
        {
            const b3WorldTransform x    = b3Body_GetTransform(b);
            const b3Vec3           v[2] = {b3Body_GetLinearVelocity(b), b3Body_GetAngularVelocity(b)};
            mix(&x, sizeof(x));
            mix(v, sizeof(v));
        }
        b3DestroyWorld(id);
        if (workers == counts[0])
        {
            first = h;
        }
        same = same && h == first;
        Con_Printf("vr_physics_mtbench: %d bodies, %d steps of %d: %2d workers %.3f ms a step, %.1f awake, hash %016llx\n",
                   bodies,
                   steps,
                   substeps,
                   workers,
                   time * 1000.0 / steps,
                   static_cast<double>(awake) / steps,
                   static_cast<unsigned long long>(h));
    }
    Con_Printf("vr_physics_mtbench: %s\n", same ? "the same with every worker count" : "DIFFERENT between worker counts");
}

} // namespace box3d::detail
