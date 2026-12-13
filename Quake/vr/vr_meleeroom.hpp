// vr_meleeroom.hpp -- the melee practice room's panel (the map vrmelee; his note vrarena_2026-12-12_21-01-41 and his
// answer "let's give full control to the player"): one enemy at a time and only when the player presses. The panel is a
// world-UI one (func_vr_worldui, page "Melee Practice": vr_menu_pages.inc pageMeleePractice): the enemy (the armed
// humanoids' kinds: toolgun::armed), its melee weapon (those that kind may hold, or its fists), Random Enemy and Random
// Weapon, Spawn, Clear and Refill Health. The choice is the player's own cvars (vr_melee_room_*); the buttons
// send the client command "vr_melee_do" (a guest's too: sv_user.c lets it through), and the server makes the enemy at
// the map's spot (an info_notnull named vr_melee_spot; a map without one: in front of the player who pressed), facing
// him, the one before removed if it still lives. In any map from the console: vr_melee_spawn, vr_melee_clear,
// vr_melee_heal. Tests: Misc/quakevr/vrmelee_test.sh.

#pragma once

namespace qvr::meleeroom
{
void registerCommands();

// The panel's lists (the page's Enemy and Weapon rows' choices): the enemies (none on a guest's machine: the lists are
// the host's game's, and his presses ask for a random one: guestNote), and the weapons the chosen enemy may hold (its
// fists first). The page is built again when they change (pageStale; pageBuilt: the builder's, once it has read them).
[[nodiscard]] int         enemyCount();
[[nodiscard]] const char* enemyName(int k);
[[nodiscard]] int         weaponCount();
[[nodiscard]] int         weaponCode(int i);
[[nodiscard]] const char* weaponLabel(int i);
[[nodiscard]] bool        pageStale();
void                      pageBuilt();
[[nodiscard]] const char* guestNote();

// The panel's buttons, for the player (the seat) who pressed.
void spawnNow();
void clearNow();
void healNow();
} // namespace qvr::meleeroom
