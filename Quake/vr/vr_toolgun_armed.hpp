#pragma once
#include <glm/vec3.hpp>
#include "progs.h"
namespace qvr::toolgun
{
// The Armed Humanoid page (the panel's; QC vr_armedmon_ui.qc; docs/vr-port/ARMED_MONSTERS.md): the armed monsters'
// table's rows (the kinds) and the weapons they may hold, asked of QC once a map (refresh: the host frame); the choice
// is vr_toolgun_armed_kind, _weapon (0 random from the pool, -1 unarmed, else a weapon's "weapon" code) and _weapon2
// (its left hand's: 0 none).
namespace armed
{
void                      refresh();
[[nodiscard]] int         generation(); // counts the lists' rebuilds
[[nodiscard]] int         kindCount();
[[nodiscard]] const char* kindName(int k);
[[nodiscard]] const char* kindModel(int k);
[[nodiscard]] const char* kindSpawn(int k); // its spawn function (classname: monster_vr_grunt)
[[nodiscard]] int         weaponCount();    // every kind's weapons (melee first)
[[nodiscard]] int         weaponCode(int i);
[[nodiscard]] const char* codeName(int code);       // "Random from Pool", "Unarmed", a weapon's name
[[nodiscard]] int         fits(int kind, int code); // 0: not held by that kind; else 1, + 2 it pairs, + 4 * its class
[[nodiscard]] const char* weaponModel(int code);    // the model it is drawn with in a hand ("": none; QC asked once)
[[nodiscard]] bool        oneHanded(int kind, int code); // it pairs (a one-handed melee weapon, a gun not too big)
[[nodiscard]] bool pairs(int kind, int code, int code2); // the two held one in each hand (both melee or both guns)
[[nodiscard]] int  infectCount(); // what it may be infected with (QC VR_INFECT_ROWS' rows: 0 none)
[[nodiscard]] const char* infectName(int row);
[[nodiscard]] bool        chosen(); // the spawn tool's choice is the page's
void                      choose(); // the page's choice made the spawn tool's (the cvars made valid for the kind first)
[[nodiscard]] const char* ghostModel(int hand); // the choice's held weapons' models (0 right, 1 left; "": none)
// An armed monster of kind `kind` holding `code` (0: its own or the pool's; -1 unarmed) and `code2` in its left hand (0
// none; dropped if the two don't pair), standing at `feet` facing `yaw`, made as the spawn tool makes the page's choice
// but with no armour (the Death Studio's subject); null if it could not be made.
edict_t* spawnAt(int kind, int code, int code2, const glm::vec3& feet, float yaw);
} // namespace armed
} // namespace qvr::toolgun
