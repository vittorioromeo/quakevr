// vr_box3d_watertest.cpp -- vr_box3d_water_test (map vrliquidtest, vr_geomod 1; ROUND28 "box3dpre2"): what the kept
// water columns and the resting floaters (box3dpre: submergedKept, vr_box3d_float_rest, vr_box3d_touch_speed) must
// leave as it was, each with its own check, one verdict line ("box3dwater: N passed, M failed"):
//   a crate dropped and a crate thrown (QC VR_Carry_Throw) into bay 1's pool float and bob with the player near, never
//   asleep; with him far (over vr_box3d_float_rest) they go still and fall asleep; they wake when he comes near, when
//   another crate is dropped on one and when the floods change (a wall of bay 6's tank blasted, far from them);
//   an axe thrown by the tests' throw (impulse 209, vr_test_axe_at 1) and a crate thrown hard (VR_Carry_Throw) hurt
//   a grunt standing on
//   land (the corridor) and one standing in water (bay 8's pool, thrown from above its surface).
// Its frames are the server's (72 a second in the tests); the shared declarations are in vr_box3d_internal.hpp.

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "console.h"
#include "vr_box3d.hpp"
#include "vr_box3d_internal.hpp"
#include "vr_progs.hpp"
#include "vr_shared_world.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace box3d::detail
{
namespace
{
constexpr const char* waterTestName = "box3dwater";

enum class WaterPhase : int
{
    Settle,   // the two crates into the pool
    NearBob,  // the player near: they float and bob, never asleep
    FarRest,  // the player far: they rest asleep
    FarStill, // ... and stay still
    WakeNear, // the player near again: they wake
    BobAgain, // ... and bob
    FarRest2, // far again: asleep
    Touch,    // a crate dropped on one: it wakes
    FarRest3, // all three asleep
    Water,    // the floods change: they wake
    Spawn,    // a damage case: its grunt
    Throw,    // ... the throw
    Hurt      // ... the grunt hurt
};

// The test under way.
struct WaterTest
{
    bool           on{false};
    WaterPhase     phase{WaterPhase::Settle};
    int            frames{0};             // in this phase
    int            dropped{0}, thrown{0}; // the two floaters (edict numbers)
    int            third{0};              // the crate dropped on the first
    float          zLo[2]{}, zHi[2]{};    // their centres' heights in this phase
    bool           held{true};            // this phase's state kept in every frame
    za::U32        epoch{0};              // the floods before the blast
    int            blasts{0};
    int            changedAt{0}; // the frame the floods changed in
    int            kase{0};      // the damage case: 0 axe, 1 crate on land; 2, 3 the same in water
    int            monster{0};
    int            player{0}; // the player's edict number (the one who ran the command)
    float          health{0.f};
    testkit::Tally tally;
};
// (edict numbers of the server's map: gone with it)
qvr::seat::SharedWorld<WaterTest, qvr::seat::Replication::Authoritative> waterTestState{"box3d water test"};

[[nodiscard]] WaterTest& waterTestNow()
{
    return waterTestState.get();
}

[[nodiscard]] edict_t* testPlayer()
{
    return qvr::progs::edictAt(waterTestNow().player);
}

constexpr float     poolSurface = 96.f;              // bay 1's water: x -1200..-968, y 352..672, z 0..96
constexpr glm::vec3 nearPool{-1000.f, 280.f, 200.f}; // over bay 1's deck: about 250 units from the floaters
constexpr glm::vec3 farAway{1200.f, 0.f, 40.f};      // the corridor's east end: over 2000 units from them
constexpr int       damageCases = 4; // an axe, then a crate: at a grunt on land, then at one standing in water
// Each case's grunt and where the player throws from: the corridor's floor (two places 120 apart), bay 8's pool (water
// z 0..48 over its floor, x 736..1072, y -672..-352; thrown from over its surface).
// clang-format off
constexpr glm::vec3 gruntAt[damageCases]   = {{1100.f, -60.f, 25.f}, {1100.f, 60.f, 25.f}, {840.f, -512.f, 25.f}, {980.f, -512.f, 25.f}};
constexpr glm::vec3 throwFrom[damageCases] = {{940.f, -60.f, 25.f},  {940.f, 60.f, 25.f},  {840.f, -390.f, 80.f}, {980.f, -390.f, 80.f}};
// clang-format on

[[nodiscard]] Slot* floater(int num)
{
    if (!qvr::progs::edictAt(num) || num >= static_cast<int>(world->slots.size()))
    {
        return nullptr;
    }
    Slot& s = world->slots[static_cast<za::SizeT>(num)];
    return s.kind == Kind::Prop && B3_IS_NON_NULL(s.body) && b3Body_IsValid(s.body) ? &s : nullptr;
}

[[nodiscard]] glm::vec3 centre(const Slot& s)
{
    return world->toU(b3Body_GetWorldCenter(s.body));
}

// At rest as box3dpre's far floaters are: marked resting and asleep in Box3D.
[[nodiscard]] bool rested(const Slot* s)
{
    return s && s->resting && !b3Body_IsAwake(s->body);
}

// Floating as near a player: wet, kept awake, not resting.
[[nodiscard]] bool afloat(const Slot* s)
{
    return s && s->wet && s->sleepless && !s->resting && b3Body_IsAwake(s->body);
}

void waterCheck(bool ok, const char* what)
{
    waterTestNow().tally.check(ok);
    Con_Printf("%s: %s %s\n", waterTestName, ok ? "PASS" : "FAIL", what);
}

void waterFinish()
{
    Cvar_Set("vr_test_axe_at", "0");
    Cvar_Set("vr_test_axe_dist", "0");
    Cvar_Set("vr_test_axe_up", "0");
    waterTestNow().tally.verdict(waterTestName);
    waterTestNow().on = false;
}

// The first player put at `at`, hanging there (no clipping, no gravity), unhurt and unseen by the grunts.
void placePlayer(const glm::vec3& at)
{
    edict_t* p = testPlayer();
    if (!p)
    {
        return;
    }
    store(at, p->v.origin);
    store(glm::vec3{0.f}, p->v.velocity);
    p->v.movetype = MOVETYPE_NOCLIP;
    p->v.flags    = static_cast<float>(static_cast<int>(p->v.flags) | FL_GODMODE | FL_NOTARGET);
    SV_LinkEdict(p, false);
}

void toPhase(WaterPhase phase)
{
    WaterTest& t = waterTestNow();
    t.phase      = phase;
    t.frames     = 0;
    t.held       = true;
    for (int i = 0; i < 2; i++)
    {
        t.zLo[i] = 1e9f;
        t.zHi[i] = -1e9f;
    }
}

void trackHeights(const Slot& a, const Slot& b)
{
    WaterTest&  t    = waterTestNow();
    const float z[2] = {centre(a).z, centre(b).z};
    for (int i = 0; i < 2; i++)
    {
        t.zLo[i] = za::min(t.zLo[i], z[i]);
        t.zHi[i] = za::max(t.zHi[i], z[i]);
    }
}

[[nodiscard]] int spawnCrate(const glm::vec3& at)
{
    edict_t* e = qvr::box3d::spawnClass("vr_crate", at, glm::vec3{0.f});
    return e ? NUM_FOR_EDICT(e) : 0;
}

// QC VR_Carry_Throw(box, velocity) by the first player: a carried prop let go of in a throw.
[[nodiscard]] bool throwProp(int num, const glm::vec3& velocity)
{
    const func_t fn  = qvr::progs::findFunction("VR_Carry_Throw");
    edict_t*     p   = testPlayer();
    edict_t*     box = qvr::progs::edictAt(num);
    if (!fn || !p || !box)
    {
        return false;
    }
    const int oldSelf      = pr_global_struct->self;
    pr_global_struct->self = EDICT_TO_PROG(p);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(box);
    store(velocity, G_VECTOR(OFS_PARM1));
    PR_ExecuteProgram(fn);
    pr_global_struct->self = oldSelf;
    return true;
}

void nextDamageCase()
{
    WaterTest& t = waterTestNow();
    if (t.kase >= damageCases)
    {
        waterFinish();
        return;
    }
    placePlayer(throwFrom[t.kase]);
    edict_t* m = qvr::box3d::spawnClass("monster_army", gruntAt[t.kase], glm::vec3{0.f, t.kase >= 2 ? 90.f : 180.f, 0.f});
    t.monster = m ? NUM_FOR_EDICT(m) : 0;
    toPhase(WaterPhase::Spawn);
}

[[nodiscard]] const char* damageCaseName(int kase)
{
    constexpr const char* names[damageCases] = {"an axe thrown at a grunt on land hurts it",
                                                "a crate thrown at a grunt on land hurts it",
                                                "an axe thrown at a grunt standing in water hurts it",
                                                "a crate thrown at a grunt standing in water hurts it"};
    return names[kase];
}

void damageFrame()
{
    WaterTest& t = waterTestNow();
    edict_t*   m = qvr::progs::edictAt(t.monster);
    if (t.phase == WaterPhase::Spawn)
    {
        if (t.frames < 54) // (its spawn's own thinks, on the floor)
        {
            return;
        }
        const bool alive = m && !m->free && m->v.health > 0.f;
        if (!alive)
        {
            waterCheck(false, "a live grunt spawned for the throw");
            t.kase++;
            nextDamageCase();
            return;
        }
        // The previous axe strike can alert the next target. Keep the grunt at its mark for
        // the throw so this tests contact in water, independent of which dodge the AI chooses.
        store(gruntAt[t.kase], m->v.origin);
        store(glm::vec3{0.f}, m->v.velocity);
        if (m->v.nextthink > 0.f)
            m->v.nextthink += 1.f;
        SV_LinkEdict(m, false);
        const bool wet = SV_PointContents(m->v.origin) == CONTENTS_WATER;
        Con_Printf("%s: case %d: grunt %d at %.0f %.0f %.0f, health %g, %s\n",
                   waterTestName,
                   t.kase,
                   t.monster,
                   m->v.origin[0],
                   m->v.origin[1],
                   m->v.origin[2],
                   m->v.health,
                   wet ? "in water" : "on land");
        waterCheck(wet == (t.kase >= 2), t.kase >= 2 ? "the grunt stands in water" : "the grunt stands on land");
        t.health = m->v.health;
        Cvar_Set("vr_test_axe", "0");
        Cvar_Set("vr_test_axe_at", "1");
        Cvar_Set("vr_test_axe_dist", "90");
        Cvar_Set("vr_test_axe_up", "14"); // (its chest: level with its middle the handle's end strikes the floor first)
        Cvar_Set("vr_test_axe_damage", "1");
        Cvar_Set("vr_test_axe_what", "0");
        toPhase(WaterPhase::Throw);
        return;
    }
    if (t.phase == WaterPhase::Throw)
    {
        edict_t* p = testPlayer();
        if (t.kase % 2 == 0)
        {
            Cbuf_AddText("impulse 209\n"); // (QC VR_AxeStick_TestThrow: at the nearest live monster, from 90 units)
        }
        else if (p && m)
        {
            // A crate let go of in a hard throw (QC VR_Carry_Throw) from before the player's chest at the grunt's.
            const glm::vec3 from = vec(p->v.origin) + glm::vec3{0.f, 0.f, 22.f};
            const glm::vec3 dir  = glm::normalize(vec(m->v.origin) + glm::vec3{0.f, 0.f, 8.f} - from);
            const int       box  = spawnCrate(from + dir * 44.f);
            if (!box || !throwProp(box, dir * 700.f))
            {
                Con_Printf("%s: case %d: no crate thrown\n", waterTestName, t.kase);
            }
        }
        toPhase(WaterPhase::Hurt);
        return;
    }
    const bool gone = !m || m->free || ZA_STRCMP(PR_GetString(m->v.classname), "monster_army") != 0;
    const bool hurt = gone || m->v.health < t.health;
    if (!hurt && t.frames < 216) // (3 s)
    {
        return;
    }
    Con_Printf("%s: case %d: health %g -> %g after %d frames%s\n",
               waterTestName,
               t.kase,
               t.health,
               gone ? 0.f : m->v.health,
               t.frames,
               gone ? " (the grunt gone)" : "");
    waterCheck(hurt, damageCaseName(t.kase));
    t.kase++;
    nextDamageCase();
}
} // namespace

void waterTest_f()
{
    const progs::ServerVm vm;
    edict_t*              player = world && svs.maxclients >= 1 ? progs::placementPlayer(Cmd_LocalSeat()) : nullptr;
    if (!player || ZA_STRCMP(PR_GetString(pr_global_struct->mapname), "vrliquidtest") != 0 || vr_geomod.value == 0.f)
    {
        Con_Printf("%s: FAIL needs map vrliquidtest with vr_geomod 1\n", waterTestName);
        testkit::verdict(waterTestName, 0, 1);
        return;
    }
    waterTestNow() = WaterTest{};
    WaterTest& t   = waterTestNow();
    t.player       = NUM_FOR_EDICT(player);
    placePlayer(nearPool);
    t.dropped = spawnCrate(glm::vec3{-1084.f, 580.f, 150.f});
    t.thrown  = spawnCrate(glm::vec3{-1130.f, 300.f, 200.f});
    if (!t.dropped || !t.thrown || !throwProp(t.thrown, glm::vec3{0.f, 250.f, 50.f}))
    {
        waterCheck(false, "two crates spawned, one thrown (VR_Carry_Throw)");
        waterFinish();
        return;
    }
    t.on = true;
    toPhase(WaterPhase::Settle);
    Con_Printf("%s: crates %d (dropped), %d (thrown); the floaters rest beyond %g units\n",
               waterTestName,
               t.dropped,
               t.thrown,
               static_cast<double>(vr_box3d_float_rest.value));
}

// Each server frame, before the step: what the last step left, the next phase.
void waterTestFrame()
{
    WaterTest& t = waterTestNow();
    if (!t.on || !world)
    {
        return;
    }
    t.frames++;
    if (t.phase >= WaterPhase::Spawn)
    {
        damageFrame();
        return;
    }
    Slot* a = floater(t.dropped);
    Slot* b = floater(t.thrown);
    if (!a || !b)
    {
        if (t.phase == WaterPhase::Settle && t.frames < 30)
        {
            return; // (their bodies made at the next sync)
        }
        waterCheck(false, "the two crates have and keep their bodies");
        waterFinish();
        return;
    }
    const auto ranges = [&](const char* what)
    {
        Con_Printf("%s: %s: dropped z %.2f..%.2f (%.3f), thrown z %.2f..%.2f (%.3f)\n",
                   waterTestName,
                   what,
                   t.zLo[0],
                   t.zHi[0],
                   t.zHi[0] - t.zLo[0],
                   t.zLo[1],
                   t.zHi[1],
                   t.zHi[1] - t.zLo[1]);
    };
    const auto floats = [&](const Slot& s) { return za::fabs(centre(s).z - poolSurface) < 24.f; };
    switch (t.phase)
    {
        case WaterPhase::Settle:
        {
            const bool calm = a->wet && b->wet && glm::length(world->toU(b3Body_GetLinearVelocity(a->body))) < 8.f &&
                              glm::length(world->toU(b3Body_GetLinearVelocity(b->body))) < 8.f;
            if ((t.frames < 144 || !calm) && t.frames < 72 * 12)
            {
                return;
            }
            Con_Printf("%s: in the pool after %d frames: dropped at z %.1f, thrown at z %.1f (surface %.0f)\n",
                       waterTestName,
                       t.frames,
                       centre(*a).z,
                       centre(*b).z,
                       poolSurface);
            waterCheck(a->wet && floats(*a), "the dropped crate floats at the pool's surface");
            waterCheck(b->wet && floats(*b), "the thrown crate floats at the pool's surface");
            toPhase(WaterPhase::NearBob);
            return;
        }
        case WaterPhase::NearBob:
        case WaterPhase::BobAgain:
        {
            trackHeights(*a, *b);
            t.held &= afloat(a) && afloat(b);
            if (t.frames < 72 * 6)
            {
                return;
            }
            const bool again = t.phase == WaterPhase::BobAgain;
            ranges(again ? "near again, 6 s" : "near, 6 s");
            waterCheck(t.held,
                       again ? "woken, both stay awake and floating" : "near the player both are never asleep nor resting");
            waterCheck(t.zHi[0] - t.zLo[0] > 0.05f && t.zHi[1] - t.zLo[1] > 0.05f,
                       again ? "woken, both bob again" : "near the player both bob");
            waterCheck(floats(*a) && floats(*b), again ? "... still at the surface" : "... at the surface");
            placePlayer(farAway);
            toPhase(again ? WaterPhase::FarRest2 : WaterPhase::FarRest);
            return;
        }
        case WaterPhase::FarRest:
        case WaterPhase::FarRest2:
        case WaterPhase::FarRest3:
        {
            // (the third crate may lie on the first, out of the water: asleep, not a resting floater)
            Slot*      c   = t.phase == WaterPhase::FarRest3 ? floater(t.third) : nullptr;
            const bool all = rested(a) && rested(b) && (!c || !b3Body_IsAwake(c->body));
            if (!all && t.frames < 72 * 25)
            {
                return;
            }
            Con_Printf("%s: far from the player (%.0f units): at rest after %.1f s\n",
                       waterTestName,
                       testPlayer() ? glm::distance(vec(testPlayer()->v.origin), centre(*a)) : 0.f,
                       t.frames / 72.0);
            waterCheck(all,
                       t.phase == WaterPhase::FarRest    ? "far from the player both floaters rest asleep"
                       : t.phase == WaterPhase::FarRest2 ? "far again, both rest asleep again"
                                                         : "far, the touched floater and the others rest asleep again");
            if (t.phase == WaterPhase::FarRest)
            {
                toPhase(WaterPhase::FarStill);
            }
            else if (t.phase == WaterPhase::FarRest2)
            {
                // (sent down as vr_physics_fling does, no throw: a thrown crate breaks the one it hits; one only made
                // there, far from every player, did not fall in 4 s)
                t.third = spawnCrate(centre(*a) + glm::vec3{4.f, 4.f, 56.f});
                if (edict_t* e = qvr::progs::edictAt(t.third))
                {
                    store(glm::vec3{0.f, 0.f, -100.f}, e->v.velocity);
                    setFlag(e, FL_ONGROUND, false);
                }
                toPhase(WaterPhase::Touch);
            }
            else
            {
                t.epoch  = world->floodEpoch;
                t.blasts = 0;
                toPhase(WaterPhase::Water);
            }
            return;
        }
        case WaterPhase::FarStill:
        {
            trackHeights(*a, *b);
            t.held &= rested(a) && rested(b);
            if (t.frames < 72 * 3)
            {
                return;
            }
            ranges("far, 3 s at rest");
            waterCheck(t.held, "at rest they stay asleep");
            waterCheck(t.zHi[0] - t.zLo[0] < 0.01f && t.zHi[1] - t.zLo[1] < 0.01f, "at rest they are still (no bob)");
            waterCheck(floats(*a) && floats(*b), "at rest they stay at the surface");
            placePlayer(nearPool);
            toPhase(WaterPhase::WakeNear);
            return;
        }
        case WaterPhase::WakeNear:
        {
            const bool woke = afloat(a) && afloat(b);
            if (!woke && t.frames < 72 * 2)
            {
                return;
            }
            Con_Printf("%s: the player near again: awake after %d frames\n", waterTestName, t.frames);
            waterCheck(woke, "the player near again, both wake within a second");
            toPhase(WaterPhase::BobAgain);
            return;
        }
        case WaterPhase::Touch:
        {
            const bool woke = b3Body_IsAwake(a->body); // (Box3D's own waking: the touch moves it)
            if (!woke && t.frames < 72 * 4)
            {
                return;
            }
            Slot* c = floater(t.third);
            Con_Printf("%s: crate %d dropped on the resting floater: awake after %d frames (the other %s; the crate %s at z %.1f)\n",
                       waterTestName,
                       t.third,
                       t.frames,
                       rested(b) ? "still at rest" : "awake too",
                       !c                        ? "has no body"
                       : b3Body_IsAwake(c->body) ? "awake"
                                                 : "asleep",
                       c ? centre(*c).z : 0.f);
            waterCheck(t.third != 0 && woke, "a crate dropped on a resting floater wakes it");
            toPhase(WaterPhase::FarRest3);
            return;
        }
        case WaterPhase::Water:
        {
            if (world->floodEpoch == t.epoch)
            {
                // (bay 6's tank wall, its low band, from the dry side: over 1200 units from the floaters)
                if (t.frames % 48 == 1 && t.blasts < 6)
                {
                    t.blasts++;
                    Cbuf_AddText("vr_physics_blast -312 -512 24 240\n");
                }
                if (t.frames >= 72 * 15)
                {
                    waterCheck(false, "the blasts at bay 6's tank changed the floods");
                    t.kase = 0;
                    nextDamageCase();
                }
                return;
            }
            if (t.changedAt == 0)
            {
                t.changedAt = t.frames;
            }
            const bool woke = b3Body_IsAwake(a->body) && !a->resting && b3Body_IsAwake(b->body) && !b->resting;
            if (!woke && t.frames - t.changedAt < 4)
            {
                return;
            }
            Con_Printf("%s: the floods changed after %d blasts (frame %d): the floaters awake %d frames later\n",
                       waterTestName,
                       t.blasts,
                       t.changedAt,
                       t.frames - t.changedAt);
            waterCheck(woke, "the resting floaters wake when the floods change");
            t.kase = 0;
            nextDamageCase();
            return;
        }
        default:
            return;
    }
}
} // namespace box3d::detail
