#include "vr_actor_tools.hpp"
#include "vr_pose_hosts.hpp"
// vr_meleeroom.cpp -- the melee practice room's panel: see vr_meleeroom.hpp.

#include "vr_meleeroom.hpp"
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "console.h"
#include "client.h"
#include "cvars/vr_cvars_melee.hpp"
#include "vr_agpose_shared.h"
#include "vr_client.hpp"
#include "vr_meleeroom_internal.hpp"
#include "vr_svstatus.hpp"
namespace qvr::meleeroom
{
namespace
{

struct PageState
{
    int builtCount{-1}, builtGeneration{-1}, builtKind{-1}; // the panel's page as built last (pageStale)
};
PageState state; // One menu page is built for all views.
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

[[nodiscard]] int chosenKind()
{
    const int n = kindCount();
    const int k = static_cast<int>(vr_melee_room_enemy.value);
    return n > 0 && armed::listed(k) ? k : 0;
}

[[nodiscard]] int chosenWeapon()
{
    return validWeapon(chosenKind(), static_cast<int>(vr_melee_room_weapon.value));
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
        kind = nextKind(kind);
        code = validWeapon(kind, code);
    }
    Cvar_SetValueQuick(&vr_melee_room_enemy, static_cast<float>(kind));
    Cvar_SetValueQuick(&vr_melee_room_weapon, static_cast<float>(code));
    Con_Printf("meleeroom: Enemy: %s; Weapon: %s\n", armed::kindName(kind), weaponName(code));
}

// vr_melee_room_info: the choice and the lists (the tests').
void info_f()
{
    const auto host = svstatus::local();
    if (!host.active)
    {
        Con_Printf("meleeroom: no game running here\n");
        return;
    }
    const int    rows   = kindCount();
    const Report report = localpose::host().actors.roomReport();
    int          n      = 0;
    for (int k = 0; k < rows; k++)
    {
        n += armed::listed(k) ? 1 : 0;
    }
    Con_Printf("meleeroom: %d monsters alive in %s\n", report.monsters, host.mapName);
    Con_Printf("meleeroom: %d enemies; chosen %s with %s; random enemy %d, random weapon %d; enemy edict %d\n",
               n,
               n > 0 ? armed::kindName(chosenKind()) : "none",
               n > 0 ? weaponName(chosenWeapon()) : "none",
               vr_melee_room_random_enemy.value != 0.f,
               vr_melee_room_random_weapon.value != 0.f,
               report.enemy);
    for (int k = 0; k < rows; k++)
    {
        if (!armed::listed(k))
        {
            continue;
        }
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
    return armed::listed(k) ? armed::kindName(k) : nullptr;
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
    Cmd_AddCommand("vr_melee_spawn", spawn_f);
    Cmd_AddCommand("vr_melee_clear", clear_f);
    Cmd_AddCommand("vr_melee_heal", heal_f);
    Cmd_AddCommand("vr_melee_room_info", info_f);
    Cmd_AddCommand("vr_melee_room_next", next_f);
}

} // namespace qvr::meleeroom
