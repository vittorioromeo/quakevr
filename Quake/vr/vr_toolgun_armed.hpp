#pragma once
struct sizebuf_s;
namespace qvr::toolact
{
struct Action;
}
namespace qvr::toolgun
{
// The Armed Humanoid page (the panel's; QC vr_armedmon_ui.qc; docs/vr-port/ARMED_MONSTERS.md): the armed monsters'
// table's rows (the kinds) and the weapons they may hold, asked of QC once a map (refresh: the host frame); the choice
// is vr_toolgun_armed_kind, _weapon (0 random from the pool, -1 unarmed, else a weapon's "weapon" code) and _weapon2
// (its left hand's: 0 none).
namespace armed
{
void parseCatalogue();
#ifdef QVR_SERVER_TU
bool respond(const toolact::Action& a, sizebuf_s& msg, int slot);
#endif
void                      refresh();
[[nodiscard]] int         generation();  // counts the lists' rebuilds
[[nodiscard]] int         kindCount();   // the table's rows, by number; the ones not `listed` are not offered
[[nodiscard]] bool        listed(int k); // offered now (it may hold something): a list of kinds skips the others
[[nodiscard]] const char* kindName(int k);
[[nodiscard]] const char* kindModel(int k);
[[nodiscard]] const char* kindSpawn(int k); // its spawn function (classname: monster_vr_grunt)
[[nodiscard]] int         weaponCount();    // every kind's weapons (melee first)
[[nodiscard]] int         weaponCode(int i);
[[nodiscard]] const char* codeName(int code,
                                   int kind = -1); // "Random from Pool" (the ogre's: its own two), "Unarmed", a weapon's name
[[nodiscard]] int         fits(int kind, int code); // 0: not held by that kind; else 1, + 2 it pairs, + 4 * its class
[[nodiscard]] const char* weaponModel(int code);    // the model it is drawn with in a hand ("": none; QC asked once)
[[nodiscard]] bool        oneHanded(int kind, int code); // it pairs (a one-handed melee weapon, a gun not too big)
[[nodiscard]] bool pairs(int kind, int code, int code2); // the two held one in each hand (both melee or both guns)
[[nodiscard]] int  infectCount(); // what it may be infected with (QC VR_INFECT_ROWS' rows: 0 none)
[[nodiscard]] const char* infectName(int row);
[[nodiscard]] bool        chosen(); // the spawn tool's choice is the page's
void                      choose(); // the page's choice made the spawn tool's (the cvars made valid for the kind first)
[[nodiscard]] const char* ghostModel(int hand); // the choice's held weapons' models (0 right, 1 left; "": none)
} // namespace armed
} // namespace qvr::toolgun
