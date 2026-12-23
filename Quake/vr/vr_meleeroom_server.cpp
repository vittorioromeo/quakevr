#include "vr_meleeroom_internal.hpp"
#include "vr_agpose.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "vr_shared_world.hpp"
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "vr_progs.hpp"
#include "vr_toolact.hpp"
#include "vr_toolgun_server.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/glm.hpp>

namespace qvr::meleeroom
{
namespace

{
constexpr float ahead = 160.f; // (a map without a spot: this far in front of the player who pressed)

// The server's: the enemy the room made last (one at a time), and its draws.
struct State
{
    int      enemy{0}; // its edict (0: none)
    unsigned draws{0}; // the random draws so far
};
seat::SharedWorld<State, seat::Replication::Authoritative> room{"melee room"};

// A draw 0..n-1 (the server's time and the draws so far: the same in a fixed-frame run).
[[nodiscard]] int draw(int n)
{
    unsigned x = static_cast<unsigned>(sv.qcvm.time * 1000.0) + 0x9e3779b9u * ++room.get().draws;
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return n > 0 ? static_cast<int>(x % static_cast<unsigned>(n)) : 0;
}

// The room's enemy, if it is still the one made (null: none, freed, or another map's).
[[nodiscard]] edict_t* enemy()
{
    if (room.get().enemy <= 0 || !sv.active || room.get().enemy >= sv.qcvm.num_edicts)
    {
        room.get().enemy = 0;
        return nullptr;
    }
    edict_t* e = progs::edictAt(room.get().enemy);
    if (!e || e->free || q_strncasecmp(PR_GetString(e->v.classname), "monster_", 8) != 0)
    {
        room.get().enemy = 0;
        return nullptr;
    }
    return e;
}

[[nodiscard]] bool removeEnemy(edict_t* player)
{
    if (enemy())
    {
        toolact::Action a;
        a.op  = toolact::Op::Remove;
        a.num = room.get().enemy;
        (void)toolact::submitFor(player, a);
        // A refused removal must leave the room tracking its existing opponent.
        if (enemy())
        {
            SV_ClientPrintf("Melee practice: could not remove the previous opponent\n");
            return false;
        }
    }
    return true;
}

// Where the enemy stands: the map's spot (an info_notnull named vr_melee_spot), else in front of `player`.
[[nodiscard]] glm::vec3 spotFor(const edict_t* player)
{
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts; i++)
    {
        const edict_t* e = progs::edictAt(i);
        if (e && !e->free && e->v.targetname && !ZA_STRCMP(PR_GetString(e->v.targetname), "vr_melee_spot"))
        {
            return glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        }
    }
    const float yaw = glm::radians(player->v.angles[1]);
    return glm::vec3{player->v.origin[0] + za::cos(yaw) * ahead,
                     player->v.origin[1] + za::sin(yaw) * ahead,
                     player->v.origin[2] + player->v.mins[2]};
}

// The server's: an enemy of `kind` (randomAny: drawn) holding `code` (randomAny: drawn of what it may hold, its fists
// one of them) for `player`, the one before removed.
void serverSpawn(edict_t* player, int kind, int code)
{
    const int n = kindCount();
    if (n <= 0)
    {
        SV_ClientPrintf("Melee practice: no armed enemies in this game\n");
        return;
    }
    if (kind == randomAny)
    {
        // (an armed ogre by chance only where a map's are armed too: vr_agogre)
        const auto drawn = [](int k) { return armed::listed(k) && (k != agpose::ogre || vr_agogre.value != 0.f); };
        int        count = 0;
        for (int k = 0; k < n; k++)
        {
            count += drawn(k) ? 1 : 0;
        }
        int pick = count > 0 ? draw(count) : 0;
        kind     = 0;
        for (int k = 0; k < n; k++)
        {
            if (drawn(k) && pick-- == 0)
            {
                kind = k;
            }
        }
    }
    else if (!armed::listed(kind))
    {
        kind = 0;
    }
    if (code == randomAny)
    {
        int count = 1; // (its fists)
        for (int c = 1; c < mostCodes; c++)
        {
            count += meleeWeapon(kind, c) ? 1 : 0;
        }
        int pick = draw(count);
        code     = unarmed;
        for (int c = 1; c < mostCodes && pick > 0; c++)
        {
            if (meleeWeapon(kind, c) && --pick == 0)
            {
                code = c;
            }
        }
    }
    code = validWeapon(kind, code);
    if (!removeEnemy(player))
        return;
    const glm::vec3 at  = spotFor(player);
    const float     yaw = glm::degrees(za::atan2(player->v.origin[1] - at.y, player->v.origin[0] - at.x));
    edict_t*        e   = armed::spawnAt(player, kind, code, 0, at, yaw);
    if (!e)
    {
        SV_ClientPrintf("Melee practice: no room for the enemy there\n");
        Con_Printf("meleeroom: %s with %s could not be made\n", armed::kindName(kind), weaponName(code));
        return;
    }
    room.get().enemy = NUM_FOR_EDICT(e);
    Con_Printf("meleeroom: spawned %s with %s (kind %d, weapon %d) at %.0f %.0f %.0f, edict %d\n",
               armed::kindName(kind),
               weaponName(code),
               kind,
               code,
               at.x,
               at.y,
               at.z,
               room.get().enemy);
}

// "vr_melee_do spawn <kind> <weapon> | clear | heal": a player's press, on the server (host_client: who pressed).
void serverDo_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || !host_client->edict || Cmd_Argc() < 2)
    {
        return;
    }
    if (pr_global_struct->deathmatch)
    {
        SV_ClientPrintf("Melee practice: not in deathmatch\n");
        return;
    }
    edict_t*    player = host_client->edict;
    const char* what   = Cmd_Argv(1);
    if (!q_strcasecmp(what, "spawn") && Cmd_Argc() >= 4)
    {
        serverSpawn(player, Q_atoi(Cmd_Argv(2)), Q_atoi(Cmd_Argv(3)));
    }
    else if (!q_strcasecmp(what, "clear"))
    {
        const bool had = enemy() != nullptr;
        if (!removeEnemy(player))
            return;
        Con_Printf("meleeroom: cleared (%s)\n", had ? "its enemy removed" : "no enemy");
    }
    else if (!q_strcasecmp(what, "heal"))
    {
        const float was = player->v.health;
        if (was > 0.f && was < 100.f)
        {
            player->v.health = 100.f;
        }
        Con_Printf("meleeroom: health %.0f (was %.0f)\n", player->v.health, was);
    }
}
// The monsters alive in the game now (the tests': none until a press, one after).
[[nodiscard]] int livingMonsters()
{
    int n = 0;
    for (int i = svs.maxclients + 1; sv.active && i < sv.qcvm.num_edicts; i++)
    {
        const edict_t* e = progs::edictAt(i);
        n += e && !e->free && e->v.health > 0.f && !q_strncasecmp(PR_GetString(e->v.classname), "monster_", 8) ? 1 : 0;
    }
    return n;
}
} // namespace
Report roomReport()
{
    const progs::ServerVm vm;
    return {livingMonsters(), enemy() ? room.get().enemy : 0};
}
void registerServerCommands()
{
    Cmd_AddCommand_ClientCommand("vr_melee_do", serverDo_f);
}
} // namespace qvr::meleeroom
