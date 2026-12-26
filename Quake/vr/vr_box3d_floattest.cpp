// vr_box3d_floattest.cpp -- vr_box3d_float_test: props made asleep don't hang in the air (ROUND28 "floatcrate"), one
// verdict line ("floatprops: N passed, M failed"). On vrteleporters (a flat room): a crate made asleep in the air
// falls; a stack's upper crate falls when the lower one goes, and when it is moved from under it; a stack left alone
// stays asleep where it was made. On any other map: no prop is asleep with nothing under it (a seed's crates, a saved
// game's). vr_physics_unsupported lists such props.

#include "vr_api_progs.h"
#include <glm/vec3.hpp>
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "console.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_box3d_internal.hpp"
#include "vr_progs.hpp"
#include "vr_shared_world.hpp"
#include "vr_testkit.hpp"

namespace box3d::detail
{
namespace
{
constexpr const char* floatTestName = "floatprops";

constexpr int   floatMadeFrames   = 5;    // the bodies made, the support looked at
constexpr int   floatSettleFrames = 720;  // 10 s at 72 Hz: the longest a fall and its settling may take
constexpr float floatCrate        = 32.f; // a small crate's side
constexpr float floatAir          = 60.f; // how far up the lone crate is made

struct FloatTest
{
    bool           on{false};
    int            phase{0}; // 0 the bodies made, 1 the supports gone, settling
    int            frames{0};
    int            goneTop{0}, goneBase{0};   // the lower one goes
    int            movedTop{0}, movedBase{0}; // the lower one is moved away
    int            keptTop{0}, keptBase{0};   // left alone
    int            air{0};                    // made asleep in the air
    float          goneZ{0.f}, movedZ{0.f}, keptZ{0.f}, airZ{0.f};
    testkit::Tally tally;
};
// (edict numbers of the server's map: gone with it)
qvr::seat::SharedWorld<FloatTest, qvr::seat::Replication::Authoritative> floatTestState{"box3d float test"};

[[nodiscard]] FloatTest& floatTestNow()
{
    return floatTestState.get();
}

[[nodiscard]] const char* mapName()
{
    return PR_GetString(pr_global_struct->mapname);
}

void floatCheck(bool ok, const char* what)
{
    floatTestNow().tally.check(ok);
    Con_Printf("%s: %s %s\n", floatTestName, ok ? "PASS" : "FAIL", what);
}

void floatFinish()
{
    floatTestNow().tally.verdict(floatTestName);
    floatTestNow().on = false;
}

[[nodiscard]] Slot* floatSlot(int num)
{
    const edict_t* e = num > 0 && num < static_cast<int>(world->slots.size()) ? qvr::progs::edictAt(num) : nullptr;
    if (!e || e->free)
    {
        return nullptr;
    }
    Slot& s = world->slots[static_cast<za::SizeT>(num)];
    return s.kind == Kind::Prop && B3_IS_NON_NULL(s.body) && b3Body_IsValid(s.body) ? &s : nullptr;
}

[[nodiscard]] float heightOf(int num)
{
    return EDICT_NUM(num)->v.origin[2];
}

// The props asleep with nothing under them, each printed; `props` and `awake`: how many there are in all.
[[nodiscard]] int countUnsupported(int& props, int& awake)
{
    int found = 0;
    props = awake = 0;
    for (int num = 1; num < static_cast<int>(world->slots.size()); num++)
    {
        const Slot* s = floatSlot(num);
        if (!s)
        {
            continue;
        }
        props++;
        if (b3Body_IsAwake(s->body))
        {
            awake++;
            continue;
        }
        float      gap  = 0.f;
        const Hang hang = s->wet ? Hang::No : hangs(num, *s, gap);
        if (hang == Hang::No)
        {
            continue;
        }
        found += hang == Hang::Falls ? 1 : 0;
        const edict_t* e = EDICT_NUM(num);
        Con_Printf("unsupported: %d %s %s at %.1f %.1f %.1f, %.1f units up%s\n",
                   num,
                   PR_GetString(e->v.classname),
                   PR_GetString(e->v.model),
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2],
                   gap,
                   hang == Hang::Falls ? "" : " (left there)");
    }
    return found;
}
} // namespace

void unsupported_f()
{
    if (!world)
    {
        Con_Printf("vr_physics_unsupported: no physics world\n");
        return;
    }
    const progs::ServerVm vm;
    int                   props = 0, awake = 0;
    const int             found = countUnsupported(props, awake);
    Con_Printf("unsupported: %s: %d of %d props asleep with nothing under them, %d awake\n", mapName(), found, props, awake);
}

// Exercise both ways a recycled sleeping set is acquired, including a world destroyed with a mix of live and free ids.
[[nodiscard]] bool sleepSetReuse()
{
    const b3WorldDef def = b3DefaultWorldDef();
    const b3WorldId  w   = b3CreateWorld(&def);
    b3BodyDef        bd  = b3DefaultBodyDef();
    bd.type              = b3_dynamicBody;
    b3BodyId ids[32];
    for (auto& id : ids)
        id = b3CreateBody(w, &bd);

    bool ok = true;
    for (int pass = 0; pass < 3; ++pass)
    {
        for (auto id : ids)
        {
            b3Body_SetAwake(id, false);
            ok = ok && !b3Body_IsAwake(id);
        }
        for (auto id : ids)
        {
            b3Body_SetAwake(id, true);
            ok = ok && b3Body_IsAwake(id);
        }
    }
    bd.isAwake        = false;
    const auto asleep = b3CreateBody(w, &bd);
    ok                = ok && !b3Body_IsAwake(asleep);
    b3DestroyWorld(w);
    return ok;
}

// Eight corners fit in the local workspace. Repeating them forces the allocator path
// without changing the order of the distinct vertices or the hull that must result.
[[nodiscard]] bool hullWorkspace()
{
    b3Vec3 points[64];
    for (int i = 0; i < 64; ++i)
        points[i] = {i & 1 ? 1.f : -1.f, i & 2 ? 1.f : -1.f, i & 4 ? 1.f : -1.f};
    b3HullData* box      = b3CreateHull(points, 8, 64);
    b3HullData* repeated = b3CreateHull(points, 64, 64);
    b3HullData* flat     = b3CreateHull(points, 4, 64);
    const bool ok = box && repeated && !flat && box->vertexCount == 8 && box->faceCount == 6 && box->hash == repeated->hash;
    for (auto* hull : {box, repeated, flat})
        if (hull)
            b3DestroyHull(hull);
    return ok;
}

void floatTest_f()
{
    if (!world)
    {
        Con_Printf("%s: FAIL needs a map\n", floatTestName);
        testkit::verdict(floatTestName, 0, 1);
        return;
    }
    const progs::ServerVm vm;
    floatTestNow() = FloatTest{};
    floatCheck(hullWorkspace(), "small and large hull workspaces agree and reject flat inputs");
    floatCheck(sleepSetReuse(), "sleeping sets can be reused by existing and new bodies");
    FloatTest& t = floatTestNow();
    if (ZA_STRCMP(mapName(), "vrteleporters") != 0)
    {
        int       props = 0, awake = 0;
        const int found = countUnsupported(props, awake);
        floatCheck(props > 0, va("%s has props (%d)", mapName(), props));
        floatCheck(found == 0, va("no prop of %s is asleep with nothing under it (%d, %d awake)", mapName(), found, awake));
        floatFinish();
        return;
    }
    Cmd_ExecuteString("setpos -256 336 24 0 90 0", src_command); // (the player out of the way)
    const auto crate = [](float x, float y, float z)
    {
        edict_t* e = qvr::box3d::spawnClass("vr_crate", glm::vec3{x, y, z}, glm::vec3{0.f});
        return e ? NUM_FOR_EDICT(e) : 0;
    };
    // (the second of a pair is put on the first's top: crates::putPlaced)
    t.goneBase  = crate(-96.f, 416.f, 17.f);
    t.goneTop   = crate(-96.f, 416.f, 60.f);
    t.movedBase = crate(0.f, 416.f, 17.f);
    t.movedTop  = crate(0.f, 416.f, 60.f);
    t.keptBase  = crate(96.f, 416.f, 17.f);
    t.keptTop   = crate(96.f, 416.f, 60.f);
    t.air       = crate(192.f, 416.f, 17.f);
    if (!t.goneBase || !t.goneTop || !t.movedBase || !t.movedTop || !t.keptBase || !t.keptTop || !t.air)
    {
        floatCheck(false, "seven crates spawned");
        floatFinish();
        return;
    }
    t.airZ        = heightOf(t.air);
    edict_t* high = EDICT_NUM(t.air);
    high->v.origin[2] += floatAir; // (before its body is made, still on the ground by its flags: a save's floating prop)
    SV_LinkEdict(high, false);
    t.goneZ  = heightOf(t.goneTop);
    t.movedZ = heightOf(t.movedTop);
    t.keptZ  = heightOf(t.keptTop);
    t.on     = true;
}

void floatTestFrame()
{
    FloatTest& t = floatTestNow();
    if (!t.on || !world)
    {
        return;
    }
    t.frames++;
    const Slot *goneTop = floatSlot(t.goneTop), *movedTop = floatSlot(t.movedTop), *keptTop = floatSlot(t.keptTop),
               *air = floatSlot(t.air);
    if (t.phase == 0)
    {
        if (t.frames < floatMadeFrames)
        {
            return;
        }
        if (!goneTop || !movedTop || !keptTop || !air || !floatSlot(t.goneBase) || !floatSlot(t.movedBase) ||
            !floatSlot(t.keptBase))
        {
            floatCheck(false, "the crates have their bodies");
            floatFinish();
            return;
        }
        floatCheck(!b3Body_IsAwake(goneTop->body) && !b3Body_IsAwake(movedTop->body) && !b3Body_IsAwake(keptTop->body),
                   "the stacks are made asleep and stay so");
        floatCheck(t.goneZ - heightOf(t.goneBase) > floatCrate - 1.f, "the upper crates stand on the lower ones");
        ED_Free(EDICT_NUM(t.goneBase));
        edict_t* moved = EDICT_NUM(t.movedBase);
        moved->v.origin[1] += 96.f;
        SV_LinkEdict(moved, false);
        t.phase  = 1;
        t.frames = 0;
        return;
    }
    if (!goneTop || !movedTop || !keptTop || !air)
    {
        floatCheck(false, "the crates keep their bodies");
        floatFinish();
        return;
    }
    const auto down = [](const Slot* s, int num, float z)
    { return !b3Body_IsAwake(s->body) && za::abs(heightOf(num) - z) < 2.f; };
    const bool goneDown  = down(goneTop, t.goneTop, t.goneZ - floatCrate);
    const bool movedDown = down(movedTop, t.movedTop, t.movedZ - floatCrate);
    const bool airDown   = down(air, t.air, t.airZ);
    if (!(goneDown && movedDown && airDown) && t.frames < floatSettleFrames)
    {
        return;
    }
    floatCheck(goneDown, va("the lower crate gone, the upper one fell (z %.1f to %.1f)", t.goneZ, heightOf(t.goneTop)));
    floatCheck(movedDown,
               va("the lower crate moved away, the upper one fell (z %.1f to %.1f)", t.movedZ, heightOf(t.movedTop)));
    floatCheck(airDown, va("the crate made asleep %.0f units up fell (z %.1f)", floatAir, heightOf(t.air)));
    floatCheck(!b3Body_IsAwake(keptTop->body) && keptTop->untried && heightOf(t.keptTop) == t.keptZ,
               "the stack left alone never woke");
    int       props = 0, awake = 0;
    const int found = countUnsupported(props, awake);
    floatCheck(found == 0, va("no prop is asleep with nothing under it (%d of %d)", found, props));
    floatFinish();
}
} // namespace box3d::detail
