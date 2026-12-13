// vr_meleeroom.cpp -- the melee practice room's panel: see vr_meleeroom.hpp.

#include "vr_meleeroom.hpp"
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "cvars/vr_cvars_melee.hpp"
#include "vr_agpose_shared.h"
#include "vr_client.hpp"
#include "vr_progs.hpp"
#include "vr_toolact.hpp"
#include "vr_toolgun.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/glm.hpp>

namespace qvr::meleeroom
{
namespace
{

namespace armed = toolgun::armed;

constexpr int   unarmed   = -1;    // (the armed monsters' "weapon" code for bare fists)
constexpr int   randomAny = -2;    // (vr_melee_do spawn's kind or weapon: the server draws one)
constexpr int   mostCodes = 128;   // (the weapon codes asked: 1..127, as the toolgun's catalogue)
constexpr float ahead     = 160.f; // (a map without a spot: this far in front of the player who pressed)

// The server's: the enemy the room made last (one at a time), and its draws.
struct State
{
    int      enemy{0};    // its edict (0: none)
    float    madeAt{0.f}; // the server's time then (a new map starts before it: the edict is another's)
    char     map[64]{};   // ... and its map
    unsigned draws{0};    // the random draws so far
    int      builtCount{-1}, builtGeneration{-1}, builtKind{-1}; // the panel's page as built last (pageStale)
};

State state; // seat-shared: the server's one enemy of the room, whoever pressed; the panel's page is one for every seat

[[nodiscard]] bool meleeWeapon(int kind, int code)
{
    const int f = armed::fits(kind, code);
    return f != 0 && (f >> 2) == VR_AG_CLASS_MELEE;
}

// The kinds that fight hand to hand (every armed humanoid may: its fists; listed as the toolgun lists them).
[[nodiscard]] int kindCount()
{
    armed::refresh();
    return armed::kindCount();
}

// The next weapon of `kind` after `code` in the room's order: its fists, then its melee weapons by code (wrapping).
[[nodiscard]] int nextWeapon(int kind, int code)
{
    for (int c = (code < 1 ? 1 : code + 1); c < mostCodes; c++)
    {
        if (meleeWeapon(kind, c))
        {
            return c;
        }
    }
    return unarmed;
}

// `code` made one `kind` may hold in the room (else its fists).
[[nodiscard]] int validWeapon(int kind, int code)
{
    return code > 0 && meleeWeapon(kind, code) ? code : unarmed;
}

[[nodiscard]] int chosenKind()
{
    const int n = kindCount();
    const int k = static_cast<int>(vr_melee_room_enemy.value);
    return n <= 0 ? 0 : (k < 0 ? 0 : (k >= n ? n - 1 : k));
}

[[nodiscard]] int chosenWeapon()
{
    return validWeapon(chosenKind(), static_cast<int>(vr_melee_room_weapon.value));
}

[[nodiscard]] const char* weaponName(int code)
{
    return code == unarmed ? "Fists" : armed::codeName(code);
}

// A draw 0..n-1 (the server's time and the draws so far: the same in a fixed-frame run).
[[nodiscard]] int draw(int n)
{
    unsigned x = static_cast<unsigned>(sv.qcvm.time * 1000.0) + 0x9e3779b9u * ++state.draws;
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
    if (state.enemy <= 0 || !sv.active || ZA_STRCMP(state.map, sv.name) != 0 || sv.qcvm.time < state.madeAt ||
        state.enemy >= sv.qcvm.num_edicts)
    {
        state.enemy = 0;
        return nullptr;
    }
    edict_t* e = progs::edictAt(state.enemy);
    if (!e || e->free || q_strncasecmp(PR_GetString(e->v.classname), "monster_", 8) != 0)
    {
        state.enemy = 0;
        return nullptr;
    }
    return e;
}

void removeEnemy()
{
    if (enemy())
    {
        toolact::Action a;
        a.op  = toolact::Op::Remove;
        a.num = state.enemy;
        (void)toolact::submitHost(a);
    }
    state.enemy = 0;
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
    kind = kind == randomAny ? draw(n) : (kind < 0 ? 0 : (kind >= n ? n - 1 : kind));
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
    removeEnemy();
    const glm::vec3 at  = spotFor(player);
    const float     yaw = glm::degrees(za::atan2(player->v.origin[1] - at.y, player->v.origin[0] - at.x));
    edict_t*        e   = armed::spawnAt(kind, code, 0, at, yaw);
    if (!e)
    {
        SV_ClientPrintf("Melee practice: no room for the enemy there\n");
        Con_Printf("meleeroom: %s with %s could not be made\n", armed::kindName(kind), weaponName(code));
        return;
    }
    state.enemy  = NUM_FOR_EDICT(e);
    state.madeAt = static_cast<float>(sv.qcvm.time);
    q_strlcpy(state.map, sv.name, sizeof(state.map));
    Con_Printf("meleeroom: spawned %s with %s (kind %d, weapon %d) at %.0f %.0f %.0f, edict %d\n",
               armed::kindName(kind),
               weaponName(code),
               kind,
               code,
               at.x,
               at.y,
               at.z,
               state.enemy);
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
        removeEnemy();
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

void spawn_f()
{
    spawnNow();
}

void clear_f()
{
    clearNow();
}

void heal_f()
{
    healNow();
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

// vr_melee_room_next <enemy | weapon>: the panel's Enemy or Weapon row moved on by one (the tests').
void next_f()
{
    const int n = kindCount();
    if (n <= 0)
    {
        return;
    }
    int kind = chosenKind();
    int code = chosenWeapon();
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "weapon"))
    {
        code = nextWeapon(kind, code);
    }
    else
    {
        kind = (kind + 1) % n;
        code = validWeapon(kind, code);
    }
    Cvar_SetValueQuick(&vr_melee_room_enemy, static_cast<float>(kind));
    Cvar_SetValueQuick(&vr_melee_room_weapon, static_cast<float>(code));
    Con_Printf("meleeroom: Enemy: %s; Weapon: %s\n", armed::kindName(kind), weaponName(code));
}

// vr_melee_room_info: the choice and the lists (the tests').
void info_f()
{
    if (!sv.active)
    {
        Con_Printf("meleeroom: no game running here\n");
        return;
    }
    const int             n = kindCount();
    const progs::ServerVm vm; // (the console's: the edicts' strings are the server's)
    Con_Printf("meleeroom: %d monsters alive in %s\n", livingMonsters(), sv.name);
    Con_Printf("meleeroom: %d enemies; chosen %s with %s; random enemy %d, random weapon %d; enemy edict %d\n",
               n,
               n > 0 ? armed::kindName(chosenKind()) : "none",
               n > 0 ? weaponName(chosenWeapon()) : "none",
               vr_melee_room_random_enemy.value != 0.f,
               vr_melee_room_random_weapon.value != 0.f,
               enemy() ? state.enemy : 0);
    for (int k = 0; k < n; k++)
    {
        char list[512] = "Fists";
        for (int c = 1; c < mostCodes; c++)
        {
            if (meleeWeapon(k, c))
            {
                q_strlcat(list, ", ", sizeof(list));
                q_strlcat(list, weaponName(c), sizeof(list));
            }
        }
        Con_Printf("meleeroom: enemy %d %s: %s\n", k, armed::kindName(k), list);
    }
}

} // namespace

int enemyCount()
{
    return kindCount();
}

const char* enemyName(int k)
{
    return armed::kindName(k);
}

int weaponCount()
{
    if (kindCount() <= 0)
    {
        return 0;
    }
    int n = 1; // (its fists)
    for (int c = 1; c < mostCodes; c++)
    {
        n += meleeWeapon(chosenKind(), c) ? 1 : 0;
    }
    return n;
}

int weaponCode(int i)
{
    int code = unarmed;
    for (; i > 0; i--)
    {
        code = nextWeapon(chosenKind(), code);
    }
    return code;
}

const char* weaponLabel(int i)
{
    return weaponName(weaponCode(i));
}

bool pageStale()
{
    const int n = kindCount();
    if (n > 0 && static_cast<int>(vr_melee_room_weapon.value) != chosenWeapon())
    {
        Cvar_SetValueQuick(&vr_melee_room_weapon, static_cast<float>(chosenWeapon())); // (not this enemy's: its fists)
    }
    return state.builtCount != n || state.builtGeneration != armed::generation() ||
           (n > 0 && state.builtKind != chosenKind());
}

void pageBuilt()
{
    state.builtCount      = kindCount();
    state.builtGeneration = armed::generation();
    state.builtKind       = chosenKind();
}

const char* guestNote()
{
    return "The enemy and its weapon are picked at random here: only the player hosting the game has the lists.";
}

void spawnNow()
{
    const bool lists = kindCount() > 0;
    const int  kind  = !lists || vr_melee_room_random_enemy.value != 0.f ? randomAny : chosenKind();
    // (a random enemy with a weapon picked: the weapon if that enemy may hold it, else its fists: the server's check)
    const int code = !lists || vr_melee_room_random_weapon.value != 0.f ? randomAny : chosenWeapon();
    client::forwardCommand(va("vr_melee_do spawn %d %d", kind, code));
}

void clearNow()
{
    client::forwardCommand("vr_melee_do clear");
    client::forwardCommand("vr_scene_clean gibs corpses props"); // (the bodies, and the weapons they dropped)
}

void healNow()
{
    client::forwardCommand("vr_melee_do heal");
}

void registerCommands()
{
    Cmd_AddCommand_ClientCommand("vr_melee_do", serverDo_f);
    Cmd_AddCommand("vr_melee_spawn", spawn_f);
    Cmd_AddCommand("vr_melee_clear", clear_f);
    Cmd_AddCommand("vr_melee_heal", heal_f);
    Cmd_AddCommand("vr_melee_room_info", info_f);
    Cmd_AddCommand("vr_melee_room_next", next_f);
}

} // namespace qvr::meleeroom
