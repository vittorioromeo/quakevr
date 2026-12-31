// vr_box3d_doortest.cpp -- vr_box3d_door_test (vrfiringrange): brush entities at rest are solid to fast bodies, and
// what rests on one goes with it. One verdict line ("solidmovers: N passed, M failed"). On any other map: its closed
// doors without openings (nextDoor) instead of the slabs, no platform.
// - A dead grunt's ragdoll thrown square at standing slabs 4, 8 and 16 units thick, at 300 to 1200 units/s: no part of
//   it beyond them (Box3D sweeps a ragdoll's parts against static bodies only: follow, vr_box3d_props.cpp).
// - Two crates and the ragdoll asleep on a platform that starts, rises and stops: awake in the tick it starts, carried
//   without a jolt, no new touch as the platform's body changes type, a crate asleep close beside it left asleep; the
//   platform gone from under them at once, they fall. (developer 1: their heights over it, each tick.)
// A test file: not in a release (QVR_NO_TESTS).

#ifndef QVR_NO_TESTS

    #include "vr_api_progs.h"
    #include <glm/vec3.hpp>
    #include <glm/geometric.hpp>
    #include "q_defs.h"
    #include "common.h"
    #include "cmd.h"
    #include "progs.h"
    #include "server.h"
    #include "world.h"
    #include "console.h"
    #include "Zancle/Base/GetArraySize.hpp"
    #include "Zancle/Base/SizeT.hpp"
    #include "Zancle/Base/Strcmp.hpp"
    #include "Zancle/Base/Strstr.hpp"
    #include "Zancle/Math/Abs.hpp"
    #include "Zancle/Math/MinMax.hpp"
    #include "vr_box3d_internal.hpp"
    #include "vr_brushes.hpp"
    #include "vr_progs.hpp"
    #include "vr_shared_world.hpp"
    #include "vr_testkit.hpp"
    #include "vr_trace_server.hpp"

namespace box3d::detail
{
namespace
{
constexpr const char* doorTestName = "solidmovers";

constexpr float slabThick[]   = {4.f, 8.f, 16.f};
constexpr float slabSpeed[]   = {300.f, 600.f, 900.f, 1200.f};
constexpr int   slabTries     = 3; // throws of each, a part of a step's way apart
constexpr int   slabSetThrows = static_cast<int>(za::getArraySize(slabSpeed)) * slabTries; // at one slab or door
constexpr int   doorsMost     = 6;                                                         // of a map

constexpr glm::vec3 playerAt{316.f, -556.f, 56.f}; // facing -x along the range
constexpr float     slabX      = 96.f;             // the slab's middle
constexpr float     slabHalf   = 160.f;            // half its width and its height
constexpr float     thrownFrom = 60.f;             // units before the slab
constexpr int       standTicks = 10;               // a slab made, its body too
constexpr int       flyTicks   = 45;               // a throw and its bounce
constexpr int       bodyTicks  = 720;              // the longest the grunt may take to die and be made a ragdoll

constexpr float liftX = 196.f, liftY = -556.f, liftHalf = 80.f, liftThick = 8.f;
constexpr int   restTicks  = 220;  // at 72 Hz: the crates asleep, the platform's body static
constexpr int   sleepTicks = 1440; // the longest the ragdoll may take to fall asleep
constexpr int   rampTicks = 40, riseTicks = 60;
constexpr float riseStep  = 1.f;   // units a tick at full speed
constexpr float jumpAside = 400.f; // units

enum class Phase : za::U8
{
    Body,
    Rest, // the platform's
    Rise,
    Stopped,
    Gone,
    Slab, // the slabs'
    Flight,
};

struct Target // what the body is thrown at: `dir` the way through it
{
    int       num{0};
    glm::vec3 mid{0.f}, dir{0.f}, origin{0.f};
    float     thick{0.f};
};

struct DoorTest
{
    bool           on{false};
    Phase          phase{Phase::Body};
    int            ticks{0};
    int            throwNo{0};
    bool           slabs{true}; // slabs of its own, or the map's doors
    Target         target;
    int            slab{0};                      // brush id
    int            crossed{0}, thrownNow{0};     // throws of this thickness with a part beyond, and all
    int            lift{0};                      // brush id
    int            crate{0}, asleepCrate{0};     // one dropped on the platform, one made asleep on it
    int            beside{0};                    // one made asleep on the floor beside it
    float          floorZ{0.f}, liftZ{0.f};      // liftZ: the platform's way up so far
    float          restGap{0.f}, asleepGap{0.f}; // the crates' heights over the platform at rest
    float          bodyGap{0.f};                 // the ragdoll's pelvis' likewise
    float          worst{0.f}, bodyWorst{0.f};   // the furthest the crates and the pelvis came from it
    int            retouched{0};
    testkit::Tally tally;
};
// (edict numbers and brushes of the server's map: gone with it)
qvr::seat::SharedWorld<DoorTest, qvr::seat::Replication::Authoritative> doorTestState{"box3d door test"};

[[nodiscard]] DoorTest& doorTestNow()
{
    return doorTestState.get();
}

void doorCheck(bool ok, const char* what)
{
    doorTestNow().tally.check(ok);
    Con_Printf("%s: %s %s\n", doorTestName, ok ? "PASS" : "FAIL", what);
}

// Over: what it put into the map goes.
void doorFinish()
{
    DoorTest& t = doorTestNow();
    for (int* crate : {&t.crate, &t.asleepCrate, &t.beside})
    {
        if (*crate && !EDICT_NUM(*crate)->free)
        {
            ED_Free(EDICT_NUM(*crate));
        }
        *crate = 0;
    }
    for (int* brush : {&t.lift, &t.slab})
    {
        if (*brush)
        {
            brushes::remove(*brush);
        }
        *brush = 0;
    }
    t.tally.verdict(doorTestName);
    t.on = false;
}

void doorPhase(Phase p)
{
    doorTestNow().phase = p;
    doorTestNow().ticks = 0;
}

[[nodiscard]] Slot* doorSlot(int num, Kind kind)
{
    const edict_t* e = num > 0 && num < static_cast<int>(world->slots.size()) ? qvr::progs::edictAt(num) : nullptr;
    if (!e || e->free)
    {
        return nullptr;
    }
    Slot& s = world->slots[static_cast<za::SizeT>(num)];
    return s.kind == kind && B3_IS_NON_NULL(s.body) && b3Body_IsValid(s.body) ? &s : nullptr;
}

[[nodiscard]] int makeSlab(const glm::vec3& lo, const glm::vec3& hi)
{
    return brushes::create(brushes::box(glm::dvec3{lo}, glm::dvec3{hi}, brushes::defaultTexture()));
}

// The first ragdoll's parts still on it.
[[nodiscard]] za::Vector<b3BodyId> bodyParts()
{
    za::Vector<b3BodyId> out;
    for (const RagdollBodies& r : world->ragdolls)
    {
        for (int b = 0; r.num > 0 && b < r.count; b++)
        {
            if (!partCut(r, b))
            {
                out.pushBack(r.body[static_cast<za::SizeT>(b)]);
            }
        }
        if (!out.empty())
        {
            break;
        }
    }
    return out;
}

// The ragdoll moved by `by` as it is, at `velocity`.
void shiftBody(const za::Vector<b3BodyId>& parts, const glm::vec3& by, const glm::vec3& velocity)
{
    for (const b3BodyId b : parts)
    {
        const b3WorldTransform xf = b3Body_GetTransform(b);
        b3Body_SetTransform(b, world->toM(world->toU(xf.p) + by), xf.q);
        b3Body_SetAwake(b, true);
        b3Body_SetLinearVelocity(b, world->toM(velocity));
        b3Body_SetAngularVelocity(b, b3Vec3_zero);
    }
}

// The throw under way: throwNo % slabSetThrows picks its speed and its try.
[[nodiscard]] float speedNow()
{
    return slabSpeed[doorTestNow().throwNo / slabTries % static_cast<int>(za::getArraySize(slabSpeed))];
}

void throwBody(const za::Vector<b3BodyId>& parts)
{
    const DoorTest& t = doorTestNow();
    // (the tries: a third of a step's way apart, so that a part meets the slab at another point of its step)
    const float apart = speedNow() / 72.f * static_cast<float>(t.throwNo % slabTries) / static_cast<float>(slabTries);
    const glm::vec3 from = t.target.mid - t.target.dir * (t.target.thick * 0.5f + thrownFrom + apart);
    shiftBody(parts, from - world->toU(b3Body_GetTransform(parts[0]).p), t.target.dir * speedNow());
}

[[nodiscard]] bool clearWay(const glm::vec3& a, const glm::vec3& b)
{
    const trace_t tr = worldtrace::serverLine(a, b);
    return !tr.startsolid && tr.fraction >= 1.f;
}

// Whether nothing gets through door `d` within a body's reach of its middle: lines through it 4 units apart all end on
// it (a barred or a toothed one has openings, and an arm goes through those).
[[nodiscard]] bool solidDoor(const Target& d, const glm::vec3& size)
{
    const glm::vec3 side{d.dir.y, d.dir.x, 0.f};
    const glm::vec3 near  = d.dir * (d.thick * 0.5f + 2.f);
    const float     halfW = glm::dot(size, glm::abs(side)) * 0.5f - 2.f, halfH = size.z * 0.5f - 2.f;
    for (float w = -halfW; w <= halfW; w += 4.f)
    {
        for (float h = -halfH; h <= halfH; h += 4.f)
        {
            const glm::vec3 at = d.mid + side * w + glm::vec3{0.f, 0.f, h};
            if (clearWay(at - near, at + near))
            {
                return false;
            }
        }
    }
    return true;
}

// The next of the map's closed doors (from edict `num` on) a body can be thrown at from one side: without openings,
// open air before it and beyond it. false: none left.
[[nodiscard]] bool nextDoor(int num)
{
    for (; num < static_cast<int>(world->slots.size()); num++)
    {
        const edict_t* e = qvr::progs::edictAt(num);
        if (!e || !doorSlot(num, Kind::Mover) || !ZA_STRSTR(PR_GetString(e->v.classname), "door"))
        {
            continue;
        }
        const glm::vec3 lo = vec(e->v.absmin) + 1.f, hi = vec(e->v.absmax) - 1.f, size = hi - lo;
        const int       axis = size.x < size.y ? 0 : 1;
        if (size[axis] > 40.f || size[1 - axis] < 40.f || size.z < 60.f)
        {
            continue;
        }
        for (const float side : {1.f, -1.f})
        {
            Target d;
            d.num                = num;
            d.mid                = (lo + hi) * 0.5f;
            d.dir[axis]          = side;
            d.thick              = size[axis];
            d.origin             = vec(e->v.origin);
            const glm::vec3 near = d.dir * (d.thick * 0.5f + 1.f), far = d.dir * (d.thick * 0.5f + thrownFrom);
            if (clearWay(d.mid - far, d.mid - near) && clearWay(d.mid + far, d.mid + near) && solidDoor(d, size))
            {
                doorTestNow().target = d;
                return true;
            }
        }
    }
    return false;
}

void countThrow(const za::Vector<b3BodyId>& parts)
{
    DoorTest&     t      = doorTestNow();
    const Target& d      = t.target;
    int           beyond = 0;
    for (const b3BodyId b : parts)
    {
        beyond += glm::dot(world->toU(b3Body_GetWorldCenter(b)) - d.mid, d.dir) > d.thick * 0.5f ? 1 : 0;
    }
    if (const edict_t* e = qvr::progs::edictAt(d.num); e && !e->free && glm::distance(vec(e->v.origin), d.origin) < 1.f)
    {
        if (beyond > 0)
        {
            Con_Printf("%s: %.0f units thick, %.0f units/s: %d of %d parts beyond it\n",
                       doorTestName,
                       d.thick,
                       speedNow(),
                       beyond,
                       static_cast<int>(parts.size()));
        }
        t.crossed += beyond > 0 ? 1 : 0;
        t.thrownNow++;
    }
    if (++t.throwNo % slabSetThrows != 0)
    {
        throwBody(parts);
        doorPhase(Phase::Flight);
        return;
    }
    const int set = t.throwNo / slabSetThrows;
    if (t.thrownNow > 0) // (a door that opened: not judged)
    {
        doorCheck(t.crossed == 0,
                  va("%s %.0f units thick stops a body: %d of %d throws got a part beyond it",
                     t.slabs ? "a slab" : va("door %d,", d.num),
                     d.thick,
                     t.crossed,
                     t.thrownNow));
    }
    t.crossed = t.thrownNow = 0;
    if (t.slabs)
    {
        brushes::remove(t.slab);
        t.slab = 0;
    }
    if (set >= (t.slabs ? static_cast<int>(za::getArraySize(slabThick)) : doorsMost) || (!t.slabs && !nextDoor(d.num + 1)))
    {
        doorFinish();
        return;
    }
    doorPhase(Phase::Slab);
}

void moveLift(const glm::vec3& by)
{
    edict_t* e = EDICT_NUM(brushes::entityOf(doorTestNow().lift));
    for (int i = 0; i < 3; i++)
    {
        e->v.origin[i] += by[i];
    }
    SV_LinkEdict(e, false);
}

[[nodiscard]] float pelvisUp(const za::Vector<b3BodyId>& parts)
{
    const DoorTest& t = doorTestNow();
    return world->toU(b3Body_GetWorldCenter(parts[0])).z - (t.floorZ + liftThick + t.liftZ);
}

// The crates and the ragdoll against the platform: how far from where they rested, and whether the last step touched
// it with them anew.
void watchRiders(const za::Vector<b3BodyId>& parts)
{
    DoorTest&   t      = doorTestNow();
    const float top    = t.floorZ + liftThick + t.liftZ;
    const float gap    = EDICT_NUM(t.crate)->v.origin[2] - top;
    const float asleep = EDICT_NUM(t.asleepCrate)->v.origin[2] - top;
    t.worst            = za::max(t.worst, za::max(za::abs(gap - t.restGap), za::abs(asleep - t.asleepGap)));
    const float body   = pelvisUp(parts);
    t.bodyWorst        = za::max(t.bodyWorst, za::abs(body - t.bodyGap));
    Con_DPrintf("%s: up %.3f: crates %.3f %.3f, pelvis %.3f\n", doorTestName, t.liftZ, gap, asleep, body);
    const int lift = brushes::entityOf(t.lift);
    for (const auto& [a, b] : world->impacts)
    {
        t.retouched += b == lift && a == t.crate ? 1 : 0;
    }
}

void liftFrame(const za::Vector<b3BodyId>& parts)
{
    DoorTest& t = doorTestNow();
    if (t.phase == Phase::Rest && t.ticks == 1)
    {
        t.lift           = makeSlab(glm::vec3{liftX - liftHalf, liftY - liftHalf, t.floorZ},
                                    glm::vec3{liftX + liftHalf, liftY + liftHalf, t.floorZ + liftThick});
        const auto crate = [&](float x, float y, float z)
        {
            edict_t* e = qvr::box3d::spawnClass("vr_crate", glm::vec3{x, y, t.floorZ + z + 17.f}, glm::vec3{0.f});
            return e ? NUM_FOR_EDICT(e) : 0;
        };
        t.crate       = crate(liftX, liftY - 60.f, liftThick);
        t.asleepCrate = crate(liftX, liftY + 60.f, liftThick);
        t.beside      = crate(liftX - liftHalf - 19.f, liftY, 0.f); // (2.6 units from it)
        // (the ragdoll as it lies, onto the platform's middle)
        const glm::vec3 pelvis = world->toU(b3Body_GetTransform(parts[0]).p);
        shiftBody(parts, glm::vec3{liftX - pelvis.x, liftY - pelvis.y, liftThick + 2.f}, glm::vec3{0.f});
        if (t.lift && t.crate && t.asleepCrate)
        {
            // (one falls onto it, so its contact is known; the other stays as it was made)
            edict_t* e = EDICT_NUM(t.crate);
            e->v.origin[2] += 6.f;
            e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) & ~FL_ONGROUND);
            SV_LinkEdict(e, false);
        }
        return;
    }
    bool bodyAsleep = true;
    for (const b3BodyId b : parts)
    {
        bodyAsleep = bodyAsleep && !b3Body_IsAwake(b);
    }
    if (t.phase == Phase::Rest && (t.ticks < restTicks || (!bodyAsleep && t.ticks < sleepTicks)))
    {
        return;
    }
    const Slot* crate  = doorSlot(t.crate, Kind::Prop);
    const Slot* asleep = doorSlot(t.asleepCrate, Kind::Prop);
    const Slot* lift   = t.lift ? doorSlot(brushes::entityOf(t.lift), Kind::Mover) : nullptr;
    const Slot* beside = doorSlot(t.beside, Kind::Prop);
    if (!crate || !asleep || !beside || !lift)
    {
        doorCheck(false, "a platform and three crates with their bodies");
        doorFinish();
        return;
    }
    switch (t.phase)
    {
        case Phase::Rest:
            t.restGap   = EDICT_NUM(t.crate)->v.origin[2] - (t.floorZ + liftThick);
            t.asleepGap = EDICT_NUM(t.asleepCrate)->v.origin[2] - (t.floorZ + liftThick);
            t.bodyGap   = pelvisUp(parts);
            doorCheck(!b3Body_IsAwake(crate->body) && !b3Body_IsAwake(asleep->body) && bodyAsleep,
                      "the crates and the body sleep on the platform");
            doorCheck(b3Body_GetType(lift->body) == b3_staticBody, "the platform at rest is a static body");
            doorPhase(Phase::Rise);
            [[fallthrough]];
        case Phase::Rise:
        {
            if (t.ticks == 1)
            {
                doorCheck(b3Body_IsAwake(crate->body) && b3Body_IsAwake(asleep->body) && !bodyAsleep,
                          "all of them woke in the tick the platform started");
            }
            if (t.ticks > 0)
            {
                watchRiders(parts);
            }
            const int last = 2 * rampTicks + riseTicks;
            const float up = za::min(1.f, static_cast<float>(za::min(t.ticks + 1, last - t.ticks)) / rampTicks) * riseStep;
            if (t.ticks < last)
            {
                moveLift(glm::vec3{0.f, 0.f, up});
                t.liftZ += up;
                return;
            }
            doorPhase(Phase::Stopped);
            return;
        }
        case Phase::Stopped:
            watchRiders(parts);
            if (t.ticks < restTicks)
            {
                return;
            }
            doorCheck(t.liftZ > 90.f && t.worst < 1.f,
                      va("the crates rode it %.0f units up and stood on it after, at most %.2f units off", t.liftZ, t.worst));
            doorCheck(t.bodyWorst < 3.f, va("so did the body, at most %.2f units off", t.bodyWorst));
            doorCheck(t.retouched == 0, va("no new touch as it started and stopped (%d)", t.retouched));
            doorCheck(b3Body_GetType(lift->body) == b3_staticBody && !b3Body_IsAwake(crate->body),
                      "still again, the platform is static and the crates sleep");
            // (woken, it would touch the triggers round a door again and hold the door open)
            doorCheck(beside->untried && !b3Body_IsAwake(beside->body),
                      va("a crate that lies close beside it never woke (%.1f units over the floor)",
                         EDICT_NUM(t.beside)->v.origin[2] - t.floorZ));
            moveLift(glm::vec3{0.f, 0.f, jumpAside});
            doorPhase(Phase::Gone);
            return;
        case Phase::Gone:
        {
            if (t.ticks < restTicks)
            {
                return;
            }
            const float a = EDICT_NUM(t.crate)->v.origin[2] - t.floorZ, b = EDICT_NUM(t.asleepCrate)->v.origin[2] - t.floorZ;
            const float c = world->toU(b3Body_GetWorldCenter(parts[0])).z - t.floorZ;
            doorCheck(a < 40.f && b < 40.f && c < 60.f,
                      va("the platform gone at once, all fell (crates %.0f and %.0f units up, body %.0f)", a, b, c));
            ED_Free(EDICT_NUM(t.crate));
            ED_Free(EDICT_NUM(t.asleepCrate));
            ED_Free(EDICT_NUM(t.beside));
            brushes::remove(t.lift);
            t.crate = t.asleepCrate = t.beside = t.lift = 0;
            doorPhase(Phase::Slab);
            return;
        }
        default:
            return;
    }
}
} // namespace

void doorTest_f()
{
    const progs::ServerVm vm;
    if (!world)
    {
        Con_Printf("%s: FAIL needs a map\n", doorTestName);
        testkit::verdict(doorTestName, 0, 1);
        return;
    }
    doorTestNow() = DoorTest{};
    DoorTest& t   = doorTestNow();
    t.on          = true;
    t.slabs       = ZA_STRCMP(PR_GetString(pr_global_struct->mapname), "vrfiringrange") == 0;
    if (!t.slabs)
    {
        Cbuf_AddText("god;notarget;vr_test_spawn_dist 90;vr_test_spawn 0\n");
        return;
    }
    const glm::vec3 above{liftX, liftY, playerAt.z}; // (he stands on a step)
    t.floorZ = worldtrace::serverLine(above, above - glm::vec3{0.f, 0.f, 200.f}).endpos[2];
    Cbuf_AddText(va("god;notarget;setpos %g %g %g 0 180 0;vr_test_spawn_dist 120;vr_test_spawn 0\n",
                    playerAt.x,
                    playerAt.y,
                    playerAt.z));
}

void doorTestFrame()
{
    DoorTest& t = doorTestNow();
    if (!t.on || !world)
    {
        return;
    }
    t.ticks++;
    const za::Vector<b3BodyId> parts = bodyParts();
    if (t.phase == Phase::Body)
    {
        if (t.ticks == 10)
        {
            Cbuf_AddText("impulse 241\n");
        }
        else if (t.ticks == 50)
        {
            Cbuf_AddText("vr_test_kill 1\n");
        }
        else if (t.ticks > 250 && !parts.empty())
        {
            if (!t.slabs && !nextDoor(1))
            {
                doorCheck(false, "a closed door to throw it at");
                doorFinish();
                return;
            }
            doorPhase(t.slabs ? Phase::Rest : Phase::Slab);
        }
        else if (t.ticks > bodyTicks)
        {
            doorCheck(false, "a dead grunt's ragdoll to throw");
            doorFinish();
        }
        return;
    }
    if (parts.empty())
    {
        doorCheck(false, "the ragdoll stays");
        doorFinish();
        return;
    }
    if (t.phase < Phase::Slab)
    {
        liftFrame(parts);
        return;
    }
    if (t.phase == Phase::Slab)
    {
        if (t.slabs && t.ticks == 1)
        {
            const float thick = slabThick[t.throwNo / slabSetThrows], half = thick * 0.5f;
            t.target = Target{0, glm::vec3{slabX, playerAt.y, t.floorZ + 60.f}, glm::vec3{-1.f, 0.f, 0.f}, glm::vec3{0.f}, thick};
            t.slab = makeSlab(glm::vec3{slabX - half, playerAt.y - slabHalf, t.floorZ},
                              glm::vec3{slabX + half, playerAt.y + slabHalf, t.floorZ + 2.f * slabHalf});
        }
        else if (t.ticks > standTicks)
        {
            if (t.slabs && t.slab)
            {
                t.target.num    = brushes::entityOf(t.slab);
                t.target.origin = vec(EDICT_NUM(t.target.num)->v.origin);
            }
            if (!doorSlot(t.target.num, Kind::Mover))
            {
                doorCheck(false, "a slab with its body");
                doorFinish();
                return;
            }
            throwBody(parts);
            doorPhase(Phase::Flight);
        }
        return;
    }
    if (t.ticks > flyTicks)
    {
        countThrow(parts);
    }
}
} // namespace box3d::detail

#endif // QVR_NO_TESTS
