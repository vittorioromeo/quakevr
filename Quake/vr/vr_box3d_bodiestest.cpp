// vr_box3d_bodiestest.cpp -- vr_physbugs_bodies_test [drawn | case] (map vrtesthall; ROUND30 "physbugs"): the bodies' mended
// bugs, a case each, played on the server one after the other; one verdict line ("physbugs_bodies: N passed, M failed").
//   gun_inside  a grunt knocked down with only its gun in another one: thrown at it, it meets it (V02).
//   shoulder    a grunt killed as it lay has the shoulders of one killed standing: no arm pushed off its clavicle (V04).
// And, drawn, at vr_fixed_frames_rate 144, by "vr_physbugs_bodies_test drawn" (the runner reads them off the client's
// own reports):
//   worn_tank   a grunt wearing a flamethrower's tank falls: its body is
//               drawn in even steps, none shown twice (B1-04; vr_drawn_motion_test).
//   claw        a fist finds a dead shambler wherever it is drawn, its stretched claws too (A4-04; vr_model_collide_bench
//               reach).
// A test file: not in a release (QVR_NO_TESTS).

#ifndef QVR_NO_TESTS

    #include <glm/vec3.hpp>
    #include <glm/geometric.hpp>
    #include "q_defs.h"
    #include "common.h"
    #include "cmd.h"
    #include "cvar.h"
    #include "progs.h"
    #include "server.h"
    #include "world.h"
    #include "console.h"
    #include "Zancle/Base/GetArraySize.hpp"
    #include "Zancle/Base/SizeT.hpp"
    #include "Zancle/Base/Strcmp.hpp"
    #include "Zancle/Base/Strncmp.hpp"
    #include "Zancle/Container/Array.hpp"
    #include "Zancle/Math/MinMax.hpp"
    #include "vr_box3d.hpp"
    #include "vr_box3d_internal.hpp"
    #include "vr_progs.hpp"
    #include "vr_shared_world.hpp"
    #include "vr_testkit.hpp"
    #include "vr_weapon_ids.h"

namespace box3d::detail
{
namespace
{
constexpr const char* bodiesTestName = "physbugs_bodies";

struct BodiesTest
{
    bool           on{false};
    int            kase{0};
    bool           alone{false}; // only this case
    bool           drawn{false}; // the drawn cases, not the others
    int            frames{0};    // in this case
    int            player{0};    // the edict number of the player who ran it
    int            a{0}, b{0};   // the case's monsters or things
    int            since{0};     // the frame its next part began
    float          least{1e9f};
    int            counts[2]{};
    testkit::Tally tally;
};
// (edict numbers of the server's map: gone with it)
qvr::seat::SharedWorld<BodiesTest, qvr::seat::Replication::Authoritative> bodiesTestState{"box3d bodies test"};

[[nodiscard]] BodiesTest& now()
{
    return bodiesTestState.get();
}

constexpr glm::vec3 playerAt{-150.f, -250.f, 24.f};
constexpr glm::vec3 middle{-150.f, 10.f, 25.f}; // the hall's floor, before him

void report(bool ok, const char* what)
{
    now().tally.report(ok, bodiesTestName, what);
}

[[nodiscard]] int spawn(const char* classname, const glm::vec3& at, float yaw)
{
    edict_t* e = qvr::box3d::spawnClass(classname, at, glm::vec3{0.f, yaw, 0.f});
    return e ? NUM_FOR_EDICT(e) : 0;
}

// QC test function `name` run by the player on monster `num` alone, its parameter `value`.
void testOn(int num, const char* name, float value)
{
    const func_t only = qvr::progs::findFunction("VR_TestOnly"), fn = qvr::progs::findFunction(name);
    edict_t*     ent = qvr::progs::edictAt(num);
    if (!only || !fn || !ent)
    {
        return;
    }
    const int oldSelf      = pr_global_struct->self;
    pr_global_struct->self = EDICT_TO_PROG(qvr::progs::edictAt(now().player));
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(ent);
    PR_ExecuteProgram(only);
    G_FLOAT(OFS_PARM0) = value;
    PR_ExecuteProgram(fn);
    G_INT(OFS_PARM0) = EDICT_TO_PROG(EDICT_NUM(0));
    PR_ExecuteProgram(only);
    pr_global_struct->self = oldSelf;
}

// QC's VR_Knockdown_Test `mode` (32 knocked down where it stands, 3 killed where it lies).
void knockdownTest(int num, float mode)
{
    testOn(num, "VR_Knockdown_Test", mode);
}

// Shot dead where it stands.
void killStanding(int num)
{
    Cvar_Set("vr_test_kill", "1");
    testOn(num, "VR_TestKill_Frame", 0.f);
    Cvar_Set("vr_test_kill", "0");
}

[[nodiscard]] int partNamed(const RagdollBodies& r, const char* name)
{
    for (int b = 0; b < r.count; b++)
    {
        if (!partCut(r, b) && !ZA_STRNCMP(r.rig->bones[b].name, name, ZA_STRLEN(name)))
        {
            return b;
        }
    }
    return -1;
}

[[nodiscard]] glm::vec3 chestAt(const RagdollBodies& r)
{
    const int chest = partNamed(r, "chest");
    return world->toU(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(za::max(chest, 0))]));
}

// How near (units) the shapes of ragdoll `a` that `catsA` names are to the parts of ragdoll `b`.
[[nodiscard]] float gapOf(const RagdollBodies& a, za::U64 catsA, const RagdollBodies& b)
{
    float                               least = 1e9f;
    za::Array<b3ShapeId, maxBodyShapes> sa{}, sb{};
    for (int i = 0; i < a.count; i++)
    {
        const int na = b3Body_GetShapes(a.body[static_cast<za::SizeT>(i)], sa.data(), static_cast<int>(sa.size()));
        for (int k = 0; k < na; k++)
        {
            if (!(b3Shape_GetFilter(sa[static_cast<za::SizeT>(k)]).categoryBits & catsA))
            {
                continue;
            }
            for (int j = 0; j < b.count; j++)
            {
                const int nb = b3Body_GetShapes(b.body[static_cast<za::SizeT>(j)], sb.data(), static_cast<int>(sb.size()));
                for (int m = 0; m < nb; m++)
                {
                    if (b3Shape_GetFilter(sb[static_cast<za::SizeT>(m)]).categoryBits & catCorpse)
                    {
                        const float gap = shapeGap(sa[static_cast<za::SizeT>(k)], sb[static_cast<za::SizeT>(m)]);
                        least           = za::min(least, gap * world->m2u);
                    }
                }
            }
        }
    }
    return least;
}

// A case's frame: true once it is over.
[[nodiscard]] bool gunInside()
{
    BodiesTest& t = now();
    if (t.frames == 1)
    {
        t.a = spawn("monster_army", middle, 0.f);
        t.b = spawn("monster_army", middle + glm::vec3{30.5f, 0.f, 0.f}, 180.f);
        return false;
    }
    if (t.frames == 60)
    {
        knockdownTest(t.a, 32.f);
    }
    if (t.frames == 61)
    {
        knockdownTest(t.b, 32.f);
    }
    if (t.frames < 62)
    {
        return false;
    }
    RagdollBodies *const a = ragdollOf(t.a), *const b = ragdollOf(t.b);
    if (!a || !b)
    {
        if (t.frames < 80)
        {
            return false;
        }
        report(false, "gun_inside: two grunts knocked down");
        return true;
    }
    if (t.since == 0)
    {
        t.since           = t.frames;
        const float parts = gapOf(*b, catCorpse, *a), gun = gapOf(*b, catGun, *a);
        Con_Printf("%s: gun_inside: the grunt's body %.1f units off the other, its gun %.1f, %s\n",
                   bodiesTestName,
                   parts,
                   gun,
                   ragdollsInside(t.a, t.b) ? "passing through it" : "meeting it");
        report(parts > 0.1f && gun <= 0.1f, "gun_inside: only the grunt's gun is in the other");
    }
    // Thrown at the other: a push of a third of a second, then its own way.
    const glm::vec3 way{-1.f, 0.f, 0.f};
    if (t.frames < t.since + 24)
    {
        for (int i = 0; i < b->count; i++)
        {
            if (!partCut(*b, i))
            {
                b3Body_SetLinearVelocity(b->body[static_cast<za::SizeT>(i)], world->toM(way * 200.f));
            }
        }
    }
    t.least = za::min(t.least, glm::dot(chestAt(*a) - chestAt(*b), way));
    if (t.frames < t.since + 48)
    {
        return false;
    }
    Con_Printf("%s: gun_inside: thrown at it, its chest came to %.1f units before the other's\n", bodiesTestName, t.least);
    report(t.least > 0.f, "gun_inside: thrown at the other, the grunt meets it");
    return true;
}

// Ragdoll `r`'s upper arms: how many are pushed off what they hang from (a contact with its parent's part, with points).
[[nodiscard]] int armsOffShoulders(const RagdollBodies& r)
{
    int n = 0;
    for (int b = 0; b < r.count; b++)
    {
        const ragdoll::Bone& bone = r.rig->bones[b];
        if (partCut(r, b) || bone.parent < 0 || ZA_STRNCMP(bone.name, "upperarm", 8) != 0)
        {
            continue;
        }
        za::Array<b3ContactData, 32> contacts{};
        const b3BodyId               arm = r.body[static_cast<za::SizeT>(b)];
        const b3BodyId               on  = r.body[static_cast<za::SizeT>(bone.parent)];
        const int count = b3Body_GetContactData(arm, contacts.data(), static_cast<int>(contacts.size()));
        for (int k = 0; k < count; k++)
        {
            const b3ContactData& c = contacts[static_cast<za::SizeT>(k)];
            n += c.manifoldCount > 0 &&
                 (B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdA), on) || B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdB), on));
        }
    }
    return n;
}

[[nodiscard]] bool shoulder()
{
    BodiesTest& t = now();
    if (t.frames == 1)
    {
        t.a = spawn("monster_army", middle - glm::vec3{60.f, 0.f, 0.f}, 270.f);
        t.b = spawn("monster_army", middle + glm::vec3{60.f, 0.f, 0.f}, 270.f);
    }
    if (t.frames == 60)
    {
        killStanding(t.a);
        knockdownTest(t.b, 32.f);
    }
    if (t.frames == 90)
    {
        knockdownTest(t.b, 3.f);
    }
    if (t.frames < 100)
    {
        return false;
    }
    const RagdollBodies *const a = ragdollOf(t.a), *const b = ragdollOf(t.b);
    if (!a || !b || a->knocked || b->knocked)
    {
        report(false, "shoulder: a grunt killed standing and one killed as it lay");
        return true;
    }
    t.counts[0] += armsOffShoulders(*a);
    t.counts[1] += armsOffShoulders(*b);
    if (t.frames < 100 + 216)
    {
        return false;
    }
    Con_Printf("%s: shoulder: 3 s of an arm pushed off its shoulder: killed standing %d frames, killed as it lay %d\n",
               bodiesTestName,
               t.counts[0],
               t.counts[1]);
    report(t.counts[0] == 0 && t.counts[1] == 0, "shoulder: no arm pushed off its shoulder, however the grunt died");
    return true;
}

// A grunt with a flamethrower's tank on its back (QC places it on the body as drawn, each think) knocked down; its fall
// recorded as drawn (vr_drawn_motion_test's report is the check: physbugs_bodies_test.sh).
[[nodiscard]] bool wornTank()
{
    BodiesTest& t = now();
    if (t.frames == 1)
    {
        const func_t fn = qvr::progs::findFunction("VR_FuelTank_TestWearer");
        if (!fn)
        {
            report(false, "worn_tank: VR_FuelTank_TestWearer in the progs");
            return true;
        }
        G_INT(OFS_PARM0)   = EDICT_TO_PROG(qvr::progs::edictAt(t.player));
        G_FLOAT(OFS_PARM1) = static_cast<float>(WID_ADPYRO);
        G_FLOAT(OFS_PARM2) = 200.f;
        PR_ExecuteProgram(fn);
        t.a = NUM_FOR_EDICT(PROG_TO_EDICT(G_INT(OFS_RETURN)));
    }
    if (t.frames == 90)
    {
        knockdownTest(t.a, 0.f);
    }
    if (t.frames == 96)
    {
        report(ragdollOf(t.a) != nullptr, "worn_tank: the tank's wearer falls");
        Cbuf_AddText("vr_drawn_motion_test 60\n");
    }
    return t.frames >= 150;
}

[[nodiscard]] bool claw()
{
    BodiesTest& t = now();
    if (t.frames == 1)
    {
        t.a = spawn("monster_shambler", middle + glm::vec3{0.f, 40.f, 0.f}, 270.f);
    }
    if (t.frames == 60)
    {
        killStanding(t.a);
    }
    if (t.frames > 80 && t.frames % 12 == 0)
    {
        Cbuf_AddText(va("vr_model_collide_bench reach %d\n", t.a));
    }
    if (t.frames < 300)
    {
        return false;
    }
    report(ragdollOf(t.a) != nullptr, "claw: a dead shambler");
    return true;
}

struct Case
{
    const char* name;
    bool (*frame)();
    bool drawn{false}; // it needs the frames drawn: not with the others
};
constexpr Case cases[] = {{"gun_inside", gunInside}, {"shoulder", shoulder}, {"worn_tank", wornTank, true}, {"claw", claw, true}};

void nextCase(int kase)
{
    BodiesTest& t = now();
    while (!t.alone && kase < static_cast<int>(za::getArraySize(cases)) && cases[kase].drawn != t.drawn)
    {
        kase++;
    }
    t.kase   = kase;
    t.frames = t.since = t.a = t.b = t.counts[0] = t.counts[1] = 0;
    t.least                                                    = 1e9f;
    if (kase >= static_cast<int>(za::getArraySize(cases)))
    {
        t.tally.verdict(bodiesTestName);
        t.on = false;
    }
}
} // namespace

void bodiesTest_f()
{
    const progs::ServerVm vm;
    edict_t*              player = world && svs.maxclients >= 1 ? progs::placementPlayer(Cmd_LocalSeat()) : nullptr;
    if (!player || ZA_STRCMP(PR_GetString(pr_global_struct->mapname), "vrtesthall") != 0)
    {
        Con_Printf("%s: FAIL needs map vrtesthall\n", bodiesTestName);
        testkit::verdict(bodiesTestName, 0, 1);
        return;
    }
    now()         = BodiesTest{};
    BodiesTest& t = now();
    t.on          = true;
    t.player      = NUM_FOR_EDICT(player);
    t.drawn       = Cmd_Argc() >= 2 && !ZA_STRCMP(Cmd_Argv(1), "drawn");
    int first     = 0;
    for (int i = 0; Cmd_Argc() >= 2 && i < static_cast<int>(za::getArraySize(cases)); i++)
    {
        if (!ZA_STRCMP(Cmd_Argv(1), cases[i].name))
        {
            first   = i;
            t.alone = true;
        }
    }
    store(playerAt, player->v.origin);
    store(glm::vec3{0.f}, player->v.velocity);
    player->v.flags = static_cast<float>(static_cast<int>(player->v.flags) | FL_GODMODE | FL_NOTARGET);
    SV_LinkEdict(player, false);
    nextCase(first);
}

void bodiesTestFrame()
{
    BodiesTest& t = now();
    if (!t.on || !world)
    {
        return;
    }
    t.frames++;
    if (cases[t.kase].frame())
    {
        for (const int num : {t.a, t.b})
        {
            if (edict_t* e = qvr::progs::edictAt(num); e && !e->free)
            {
                ED_Free(e);
            }
        }
        nextCase(t.alone ? static_cast<int>(za::getArraySize(cases)) : t.kase + 1);
    }
}
} // namespace box3d::detail

#endif // QVR_NO_TESTS
