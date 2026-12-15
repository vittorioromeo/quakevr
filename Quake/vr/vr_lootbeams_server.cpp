#include "vr_geom.hpp"
#include "vr_lootbeams_hosted.hpp"
#include "vr_seat_observations.hpp"
#include "vr_box3d.hpp"
#include "vr_progs.hpp"
#include "vr_weapon_ids.h"
#include "vr_toolgun_catalog.hpp"
#include "cmd.h"
#include "console.h"
#include "common.h"
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::lootbeams
{
namespace
{

// What vr_lootbeam_test lays out, in turn: weapon props, magazines (full, nearly empty), boxes, armour, a power-up.
struct TestThing
{
    const char* classname; // nullptr: a magazine (QC VR_Reload_MakeRound)
    const char* key;
    float       value; // the key's (a magazine: its rounds of the nailgun's 24)
    float       lift;
};
constexpr TestThing testThings[] = {
    {"func_weapon_grabbable", "weapon", 4.f, 8.f}, // shotgun
    {nullptr, nullptr, 24.f, 4.f},                 // a full nailgun magazine
    {"func_weapon_grabbable", "weapon", 6.f, 8.f}, // nailgun
    {"item_shells", nullptr, 0.f, 0.f},
    {"func_weapon_grabbable", "weapon", 10.f, 8.f}, // rocket launcher
    {nullptr, nullptr, 2.f, 4.f},                   // a nearly empty one (no beam at vr_lootbeam_mag_min 0.25)
    {"item_health", nullptr, 0.f, 0.f},
    {"func_weapon_grabbable", "weapon", 7.f, 8.f}, // super nailgun
    {"item_armor1", nullptr, 0.f, 0.f},
    {"func_weapon_grabbable", "weapon", 11.f, 8.f}, // thunderbolt
    {"item_artifact_super_damage", nullptr, 0.f, 24.f},
    {"func_weapon_grabbable", "weapon", 5.f, 8.f}, // super shotgun
};

// vr_lootbeam_test [count] [gibs]: `count` things to pick up (12) laid out in rows ahead of the player, 40 units apart,
// in turn weapon props, nailgun magazines (full, nearly empty), ammo, health, armour, quad damage; with `gibs` (0..),
// that many gibs thrown among them (the look among the gore; the cost with Performance Profile); with `toolgun` (1), a
// toolgun too, nearer (its own hue and taller beam).
void lootbeamsTest_f()
{
    auto* player = progs::loopbackPlayer(seatobs::commandSeat());
    if (!player)
    {
        Con_Printf("vr_lootbeam_test: no game running\n");
        return;
    }
    const int count = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 12, 1, 256);
    const int gibs  = za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0, 0, 256);
    glm::vec3 feet{0.f};
    float     yaw = 0.f;
    {
        progs::ServerVm vm;
        feet = glm::vec3{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.mins[2]};
        yaw  = player->v.angles[1];
    }
    const float     a = glm::radians(yaw);
    const glm::vec3 fwd{za::cos(a), za::sin(a), 0.f};
    const glm::vec3 side{-fwd.y, fwd.x, 0.f};
    constexpr int   perRow  = 8;
    constexpr float spacing = 40.f;
    int             made = 0, mags = 0;
    for (int i = 0; i < count; i++)
    {
        const TestThing& thing = testThings[i % static_cast<int>(sizeof(testThings) / sizeof(testThings[0]))];
        const int        row   = i / perRow;
        const int        col   = i % perRow;
        const glm::vec3  at    = feet + fwd * (96.f + spacing * static_cast<float>(row)) +
                                 side * (spacing * (static_cast<float>(col) - (perRow - 1) * 0.5f)) +
                                 glm::vec3{0.f, 0.f, thing.lift + 1.f};
        const glm::vec3  angles{0.f, yaw + 180.f + 37.f * static_cast<float>(i), 0.f};
        if (thing.classname)
        {
            made += box3d::spawnClass(thing.classname, at, angles, nullptr, thing.key, thing.value) != nullptr;
            continue;
        }
        progs::ServerVm vm;
        const func_t    fn = progs::findFunction("VR_Reload_MakeRound");
        if (fn > 0)
        {
            pr_global_struct->time = qcvm->time;
            pr_global_struct->self = EDICT_TO_PROG(player);
            G_FLOAT(OFS_PARM0)     = static_cast<float>(WID_NAILGUN);
            G_FLOAT(OFS_PARM1)     = 2.f; // AID_NAILS
            G_FLOAT(OFS_PARM2)     = thing.value;
            progs::setVecParm(OFS_PARM3, at);
            progs::setVecParm(OFS_PARM4, {0.f, angles.y, 90.f});
            PR_ExecuteProgram(static_cast<func_t>(fn));
            made += PROG_TO_EDICT(G_INT(OFS_RETURN)) != qcvm->edicts;
            mags++;
        }
    }
    int thrown = 0;
    if (gibs > 0)
    {
        progs::ServerVm vm;
        const func_t    fn   = progs::findFunction("ThrowGib");
        edict_t*        from = fn > 0 ? ED_Alloc() : nullptr;
        if (from)
        {
            const char* const gibModels[] = {"progs/gib1.mdl", "progs/gib2.mdl", "progs/gib3.mdl"};
            for (int g = 0; g < gibs; g++)
            {
                const int       row = g % za::max(1, (count + perRow - 1) / perRow);
                const glm::vec3 at  = feet + fwd * (96.f + spacing * static_cast<float>(row)) +
                                      side * (spacing * (static_cast<float>(g % perRow) - (perRow - 1) * 0.5f + 0.5f)) +
                                      glm::vec3{0.f, 0.f, 16.f};
                geom::store(at, from->v.origin);
                pr_global_struct->time = qcvm->time;
                pr_global_struct->self = EDICT_TO_PROG(from);
                G_INT(OFS_PARM0)       = PR_SetEngineString(gibModels[g % 3]);
                G_FLOAT(OFS_PARM1)     = -20.f;
                PR_ExecuteProgram(static_cast<func_t>(fn));
                thrown++;
            }
            ED_Free(from);
        }
    }
    // A toolgun among them (its own hue and a beam twice as high), nearer than the rows.
    const bool toolgunToo  = Cmd_Argc() > 3 && Q_atoi(Cmd_Argv(3)) != 0;
    const bool toolgunMade = toolgunToo &&
                             box3d::spawnClass("func_weapon_grabbable",
                                               feet + fwd * 64.f + glm::vec3{0.f, 0.f, 9.f},
                                               glm::vec3{0.f, yaw + 90.f, 0.f},
                                               nullptr,
                                               "weapon",
                                               static_cast<float>(toolgun::weaponId)) != nullptr;
    Con_Printf("lootbeam test: %d of %d made (%d magazines), %d gibs thrown%s\n",
               made,
               count,
               mags,
               thrown,
               toolgunToo ? (toolgunMade ? ", a toolgun" : ", no toolgun") : "");
}

// vr_lootbeam_empty_test: every other weapon lying about (a weapon prop with a magazine, not in a hand) has its
// magazine emptied, to see the empty weapons' beams (vr_lootbeam_hue_weapons_empty) beside the loaded ones'.
void emptyTest_f()
{
    if (!sv.active || progs::fields().weaponinst < 0 || progs::fields().wi_clip < 0)
    {
        Con_Printf("vr_lootbeam_empty_test: no game running\n");
        return;
    }
    int seen = 0, emptied = 0;
    {
        progs::ServerVm vm;
        progs::forEachEdict(svs.maxclients + 1,
                            [&](edict_t* ent)
        {
            const int instProg = progs::fieldInt(ent, progs::fields().weaponinst);
            if (instProg <= 0)
            {
                return;
            }
            edict_t* const inst = PROG_TO_EDICT(instProg);
            if (inst == qcvm->edicts || inst->free || progs::fieldFloat(inst, progs::fields().wi_clip) <= 0.f)
            {
                return;
            }
            if (seen++ % 2 == 0)
            {
                progs::setFieldFloat(inst, progs::fields().wi_clip, 0.f);
                emptied++;
            }
        });
    }
    Con_Printf("lootbeam empty test: %d of %d loaded weapons emptied\n", emptied, seen);
}

} // namespace

int carrierOf(int num)
{
    if (!sv.active || num <= 0 || num >= sv.qcvm.num_edicts || progs::fields().carry_player < 0)
        return -1;
    const progs::ServerVm vm;
    const int             carrier = progs::fieldInt(EDICT_NUM(num), progs::fields().carry_player);
    return carrier > 0 ? NUM_FOR_EDICT(PROG_TO_EDICT(carrier)) : 0;
}
void initTests()
{
    Cmd_AddCommand("vr_lootbeam_test", lootbeamsTest_f);
    Cmd_AddCommand("vr_lootbeam_empty_test", emptyTest_f);
}
} // namespace qvr::lootbeams
